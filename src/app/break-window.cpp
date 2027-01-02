// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2027 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "break-window.h"

#include <qglobal.h>

#include <QApplication>
#include <QColor>
#include <QFile>
#include <QGraphicsOpacityEffect>
#include <QIODevice>
#include <QLabel>
#include <QMainWindow>
#include <QPauseAnimation>
#include <QPixmap>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QRect>
#include <QScreen>
#include <QSequentialAnimationGroup>
#include <QSize>
#include <QString>
#include <QStyle>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>
#include <QWindow>
#include <Qt>
#include <algorithm>

#include "core/break-windows.h"
#include "lib/utils.h"
#include "ui_break-window.h"

#ifdef Q_OS_LINUX
#include "lib/linux/system-check.h"
#endif  // Q_OS_LINUX
#ifdef Q_OS_MACOS
#include "lib/macos/workspace.h"
#endif

const int BreakWindow::SMALL_WINDOW_WIDTH = 400;
const int BreakWindow::SMALL_WINDOW_HEIGHT = 120;

namespace {
// Qt does not automatically re-evaluate dynamic-property stylesheet rules
// (like #BreakReminder[isFullScreen="true"]) on setProperty() alone.
// Repolishing ensures fullscreen sizing applies even when flashSpeed == 0,
// where setColor() early-returns without calling setStyleSheet().
void repolish(QWidget* widget) {
  widget->style()->unpolish(widget);
  widget->style()->polish(widget);
}
}  // namespace

BreakWindow::BreakWindow(BreakWindowData data, QWidget* parent)
    : QMainWindow(parent), m_data(data) {
#ifdef Q_OS_LINUX
  // Positioning windows on Wayland is nearly impossible without layer shell protol.
  // In Wayland workaround mode, the main window is transparent and takes up all
  // available space on the screen (but not the system panels), and the main widget
  // changes size and covers the space.
  m_waylandWorkaround =
      QGuiApplication::platformName() == "wayland" && !LinuxSystemSupport::layerShell;
  // X11 does not support changing WindowTransparentForInput flag afterwards.
  // Therefore, we just don't set the WindowTransparentForInput flag.
  m_supportTransparentInput = QGuiApplication::platformName() == "wayland";
#endif
  setAttribute(Qt::WA_TranslucentBackground);    // transparent window
  setAttribute(Qt::WA_ShowWithoutActivating);    // avoid gaining keyboard focus
  setAttribute(Qt::WA_LayoutOnEntireRect);       // ignore safe zone on macOS
  setAttribute(Qt::WA_MacAlwaysShowToolWindow);  // always show window on macOS
  setWindowFlags(Qt::WindowDoesNotAcceptFocus | Qt::FramelessWindowHint |
                 Qt::WindowStaysOnTopHint);
#ifdef Q_OS_MACOS  // Use Qt::ToolTip on macOS to display above menubars
  setWindowFlag(Qt::ToolTip);
#else  // Use Qt::Tool on other platforms to avoid glitches in #79
  setWindowFlag(Qt::Tool);
#endif
  if (m_supportTransparentInput) setWindowFlag(Qt::WindowTransparentForInput);
  setWindowTitle("Break reminder - Sane Break");

  mainWidget = new QWidget(this);
  if (!m_waylandWorkaround) setCentralWidget(mainWidget);

  ui = new Ui::BreakReminder();
  ui->setupUi(mainWidget);
  mainWidget->resize(0, 0);
  mainWidget->setStyleSheet(
      QString("BreakWindow QLabel { color: %1; }"
              "BreakWindow #countDownLabel { color: %2; }"
              "BreakWindow #breakEndTimeLabel { color: %2; }"
              "BreakWindow QProgressBar::chunk { background: %2; }")
          .arg(data.theme.messageColor.name(QColor::HexArgb),
               data.theme.countDownColor.name(QColor::HexArgb)));
  mainWidget->setProperty("isFullScreen", false);
  mainWidget->setAttribute(Qt::WA_LayoutOnEntireRect);

  QColor hoverColor = data.theme.messageColor;
  hoverColor.setAlpha(40);
  ui->buttons->setStyleSheet(
      ui->buttons->styleSheet().replace("#aaaaaaaa", hoverColor.name(QColor::HexArgb)));
  // The glyphs are rich-text QLabels nested inside the buttons; let clicks and
  // hover fall through to the button underneath.
  ui->lockScreenIcon->setAttribute(Qt::WA_TransparentForMouseEvents);
  ui->exitForceBreakIcon->setAttribute(Qt::WA_TransparentForMouseEvents);
  ui->pauseMediaIcon->setAttribute(Qt::WA_TransparentForMouseEvents);
  ui->lockScreenGroup->setVisible(false);
  ui->exitForceBreakGroup->setVisible(false);
  ui->pauseMediaGroup->setVisible(false);
  connect(ui->lockScreen, &QPushButton::pressed, this,
          &BreakWindow::lockScreenRequested);
  connect(ui->exitForceBreak, &QPushButton::pressed, this,
          &BreakWindow::exitForceBreakRequested);
  connect(ui->pauseMedia, &QPushButton::pressed, this,
          &BreakWindow::pauseMediaRequested);

  ui->postponeLabel->setVisible(false);

  m_progressAnim = new QPropertyAnimation(ui->progressBar, "value", this);
  m_resizeAnim =
      new QPropertyAnimation(m_waylandWorkaround ? mainWidget : this, "geometry", this);
#ifdef Q_OS_WINDOWS
  // A topmost, non-activating window is not treated as a fullscreen window by
  // the shell: once it covers the screen the taskbar re-raises itself above it,
  // which undoes a single raise. Re-assert the z-order a few times while the
  // taskbar settles, then leave it alone.
  connect(m_resizeAnim, &QPropertyAnimation::finished, this, [this] {
    if (!mainWidget->property("isFullScreen").toBool()) return;
    for (int delay : {0, 100, 200, 350, 600, 1000, 1500})
      QTimer::singleShot(delay, this, [this] {
        if (mainWidget->property("isFullScreen").toBool()) raise();
      });
  });
#endif
  m_totalSeconds = data.totalSeconds;

  int baseDuration = data.flashAnimationDuration;
  if (baseDuration <= 0) {
    setColor(data.theme.background);
    return;
  }
  auto* bgAnimGroup = new QSequentialAnimationGroup(this);
  int flashCount = std::max({2, 10000 / baseDuration});

  // Flash burst
  for (int i = 0; i < flashCount; ++i) {
    auto* flash = new QPropertyAnimation(this, "color");
    flash->setStartValue(data.theme.flash);
    flash->setEndValue(data.theme.background);
    flash->setDuration(baseDuration);
    bgAnimGroup->addAnimation(flash);
  }

  // Fade to semi-transparent quiet state
  QColor quietColor = data.theme.background;
  quietColor.setAlphaF(quietColor.alphaF() * 0.5);
  auto* fadeOut = new QPropertyAnimation(this, "color");
  fadeOut->setStartValue(data.theme.background);
  fadeOut->setEndValue(quietColor);
  fadeOut->setDuration(500);
  bgAnimGroup->addAnimation(fadeOut);

  // Hold quiet state
  bgAnimGroup->addAnimation(new QPauseAnimation(6000));

  // Fade back to prepare for next flash burst
  auto* fadeIn = new QPropertyAnimation(this, "color");
  fadeIn->setStartValue(quietColor);
  fadeIn->setEndValue(data.theme.background);
  fadeIn->setDuration(300);
  bgAnimGroup->addAnimation(fadeIn);

  bgAnimGroup->setLoopCount(-1);
  m_bgAnim = bgAnimGroup;
  m_bgAnim->start();
}

QColor BreakWindow::color() const { return backgroundColor; }

void BreakWindow::setColor(const QColor& color) {
  if (backgroundColor == color) return;
  backgroundColor = color;
  setStyleSheet(QString("BreakWindow, BreakWindow #BreakReminder { background: "
                        "rgba(%1, %2, %3, %4); }")
                    .arg(backgroundColor.red())
                    .arg(backgroundColor.green())
                    .arg(backgroundColor.blue())
                    .arg(backgroundColor.alpha()));
}

void BreakWindow::setTime(int remainingTime, QString estimatedEndTime, bool animate) {
  // Drive the progress bar from the authoritative remaining time.  Each call
  // starts a short animation from the bar's current value to the new target,
  // giving smooth sub-second interpolation without a long-running animation
  // whose state can desync from the real countdown (e.g. when the animation
  // reaches its end and stops, after which setCurrentTime no longer updates
  // the property).
  int targetValue =
      m_totalSeconds > 0
          ? static_cast<int>(ui->progressBar->maximum() *
                             static_cast<double>(remainingTime) / m_totalSeconds)
          : 0;
  m_progressAnim->stop();
  m_progressAnim->setStartValue(ui->progressBar->value());
  m_progressAnim->setEndValue(targetValue);
  m_progressAnim->setDuration(animate ? 1000 : 0);
  m_progressAnim->start();
  if (m_totalSeconds <= 60) {
    ui->countDownLabel->setText(QString("%1").arg(remainingTime));
  } else {
    ui->countDownLabel->setText(formatTime(remainingTime));
  }
  if (remainingTime > 0) {
    ui->breakEndTimeLabel->setText(tr("Break will end at: %1").arg(estimatedEndTime));
  } else {
    ui->breakEndTimeLabel->setText(tr("Break has ended"));
  }
}

void BreakWindow::setClock(QString hourMinute) { ui->clock->setText(hourMinute); }

void BreakWindow::showButtons(AbstractBreakWindows::Buttons buttons, bool show) {
  if (buttons.testFlag(AbstractBreakWindows::Button::LockScreen))
    ui->lockScreenGroup->setVisible(show);
  if (buttons.testFlag(AbstractBreakWindows::Button::ExitForceBreak))
    ui->exitForceBreakGroup->setVisible(show);
  if (buttons.testFlag(AbstractBreakWindows::Button::PauseMedia))
    ui->pauseMediaGroup->setVisible(show);
}

void BreakWindow::showFullScreen(bool animate) {
  mainWidget->setProperty("isFullScreen", true);
  repolish(mainWidget);
  repolish(ui->breakLabel);
  repolish(ui->progressBar);
  if (m_supportTransparentInput) {
    // setWindowFlag will reparent the window and do a lot of unnecessary works
    // Instead, we just change the flags of QWindow
    windowHandle()->setFlag(Qt::WindowTransparentForInput, false);
  }
  if (m_bgAnim) m_bgAnim->stop();
  setProperty("color", m_data.theme.background);

  ui->breakLabel->setText(m_data.message.fullScreen);
  ui->progressBar->setVisible(m_data.show.progressBar);
  ui->postponeLabel->setVisible(m_data.isPostponed);
  ui->countDownLabel->setVisible(m_data.show.countdown);
  ui->clock->setVisible(m_data.show.clock);
  if (m_data.show.clock) {
    ui->clock->setStyleSheet(
        QString("QLabel { background: transparent; font-size: %1px; }")
            .arg(m_data.show.countdown ? 50 : 100));
  }
  ui->breakEndTimeLabel->setVisible(m_data.show.endTime);
  ui->buttons->setVisible(m_data.show.buttons);

  m_resizeAnim->stop();
  m_resizeAnim->setStartValue(m_waylandWorkaround ? mainWidget->geometry()
                                                  : geometry());
  // Animate to the screen this window was pinned to (see screenIdentity()) so
  // the overlay always follows the display the window was created for, even if
  // Qt migrates the window after a screen change.
  m_resizeAnim->setEndValue(screenRect(m_screen));
  m_resizeAnim->setDuration(animate ? 300 : 0);
  m_resizeAnim->start();

  if (m_bgImageLabel && m_bgImageAnim) {
    m_bgImageAnim->stop();
    m_bgImageLabel->show();
    m_bgImageAnim->setStartValue(m_bgImageOpacity->opacity());
    m_bgImageAnim->setEndValue(1.0);
    m_bgImageAnim->setDuration(animate ? 800 : 0);
    m_bgImageAnim->start();
  }
}

void BreakWindow::showFlashPrompt() {
  mainWidget->setProperty("isFullScreen", false);
  repolish(mainWidget);
  repolish(ui->breakLabel);
  repolish(ui->progressBar);
  if (m_supportTransparentInput) {
    windowHandle()->setFlag(Qt::WindowTransparentForInput, true);
  }
  if (m_bgImageLabel && m_bgImageAnim) {
    m_bgImageAnim->stop();
    m_bgImageAnim->setStartValue(m_bgImageOpacity->opacity());
    m_bgImageAnim->setEndValue(0.0);
    m_bgImageAnim->setDuration(100);
    m_bgImageAnim->start();
  }
  if (m_bgAnim) {
    m_bgAnim->start();
  } else {
    setColor(m_data.theme.background);
  }

  ui->breakLabel->setText(m_data.message.prompt);
  ui->progressBar->setVisible(m_data.show.progressBar);
  ui->postponeLabel->setVisible(false);
  ui->countDownLabel->setVisible(false);
  ui->clock->setVisible(false);
  ui->breakEndTimeLabel->setVisible(false);
  ui->buttons->setVisible(false);

  m_resizeAnim->stop();
  QRect rect = screenRect(m_screen);
  QRect targetGeometry = QRect(rect.x() + rect.width() / 2 - SMALL_WINDOW_WIDTH / 2,
                               rect.y(), SMALL_WINDOW_WIDTH, SMALL_WINDOW_HEIGHT);
  m_resizeAnim->setStartValue(m_waylandWorkaround ? mainWidget->geometry()
                                                  : geometry());
  m_resizeAnim->setEndValue(targetGeometry);
  m_resizeAnim->setDuration(100);
  m_resizeAnim->start();
}

QRect BreakWindow::screenRect(QScreen* screen) const {
  return m_waylandWorkaround ? screen->availableGeometry() : screen->geometry();
}

void BreakWindow::initSize(QScreen* screen) {
  m_screen = screen;
  m_screenRect = screenRect(screen);
  m_screenDpr = screen->devicePixelRatio();
  m_screenLogicalDpi = screen->logicalDotsPerInch();
  if (m_waylandWorkaround) {
    QRect rect = m_screenRect;
    // Avoid using full height when initializing the main window. GNOME will refuse to
    // make the window always on top (done in custom shell extension) if it is too large
    // See https://askubuntu.com/questions/1122921.
    rect.setHeight(100);
    setGeometry(rect);
    mainWidget->setGeometry(rect.x() + rect.width() / 2 - SMALL_WINDOW_WIDTH / 2,
                            rect.y(), SMALL_WINDOW_WIDTH, SMALL_WINDOW_HEIGHT);
  } else {
    setGeometry(m_screenRect.x() + m_screenRect.width() / 2 - SMALL_WINDOW_WIDTH / 2,
                m_screenRect.y(), SMALL_WINDOW_WIDTH, SMALL_WINDOW_HEIGHT);
  }
  createWinId();
  // Pin the surface to the requested output. On Wayland + layer-shell this makes
  // LayerShellQt place the surface on the right output (it reads QWindow::screen()
  // by default); on other platforms it keeps screen() authoritative after creation.
  // Must come after createWinId() so windowHandle() is valid, and before show() so
  // the surface is created on the right output from the start.
  if (windowHandle() && screen) windowHandle()->setScreen(screen);
#ifdef Q_OS_MACOS
  macSetAllWorkspaces(windowHandle());
#endif

  if (!m_data.theme.backgroundImage.isEmpty()) {
    QUrl url(m_data.theme.backgroundImage);
    QString path = url.isLocalFile() ? url.toLocalFile() : m_data.theme.backgroundImage;
    QPixmap original(path);
    if (!original.isNull()) {
      QSize targetSize = m_screenRect.size();
      QPixmap scaled = original.scaled(targetSize, Qt::KeepAspectRatioByExpanding,
                                       Qt::SmoothTransformation);
      int x = (scaled.width() - targetSize.width()) / 2;
      int y = (scaled.height() - targetSize.height()) / 2;

      m_bgImageLabel = new QLabel(mainWidget);
      m_bgImageLabel->setPixmap(
          scaled.copy(x, y, targetSize.width(), targetSize.height()));
      m_bgImageLabel->setGeometry(0, 0, targetSize.width(), targetSize.height());
      m_bgImageLabel->lower();

      m_bgImageOpacity = new QGraphicsOpacityEffect(m_bgImageLabel);
      m_bgImageOpacity->setOpacity(0);
      m_bgImageLabel->setGraphicsEffect(m_bgImageOpacity);
      m_bgImageLabel->hide();

      m_bgImageAnim = new QPropertyAnimation(m_bgImageOpacity, "opacity", this);
      // Shared between fade-in and fade-out; only hide after a fade-out so
      // re-entering fullscreen can never leave the background image hidden.
      connect(m_bgImageAnim, &QPropertyAnimation::finished, this, [this] {
        if (!mainWidget->property("isFullScreen").toBool() && m_bgImageLabel) {
          m_bgImageLabel->hide();
        }
      });
    }
  }
}

bool BreakWindow::matchesScreenState(QScreen* screen) const {
  if (!screen || m_screen != screen) return false;
  return m_screenRect == screenRect(screen) &&
         qFuzzyCompare(m_screenDpr, screen->devicePixelRatio()) &&
         qFuzzyCompare(m_screenLogicalDpi, screen->logicalDotsPerInch());
}
