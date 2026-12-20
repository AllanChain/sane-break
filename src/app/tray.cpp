// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "tray.h"

#include <qnamespace.h>

#include <QGuiApplication>
#include <QIcon>
#include <QLabel>
#include <QList>
#include <QLocale>
#include <QMessageBox>
#include <QObject>
#include <QPainter>
#include <QPalette>
#include <QPen>
#include <QPixmap>
#include <QPushButton>
#include <QSystemTrayIcon>
#include <QTime>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>
#include <optional>

#include "core/app-data.h"
#include "core/app.h"
#include "core/flags.h"
#include "core/preferences.h"
#include "lib/utils.h"

StatusTrayWindow* StatusTrayWindow::createTrayOrWindow(SanePreferences* preferences,
                                                       QObject* parent) {
  if (QSystemTrayIcon::isSystemTrayAvailable())
    return new StatusTray(preferences, parent);
  return new StatusWindow(preferences, parent);
}

StatusTrayWindow::StatusTrayWindow(SanePreferences* preferences, QObject* parent)
    : QObject(parent), preferences(preferences) {
  menu = new QMenu();
  nextBreakAction = new QAction(this);
  menu->addAction(nextBreakAction);
  connect(nextBreakAction, &QAction::triggered, this,
          &StatusTrayWindow::nextBreakRequested);

  bigBreakAction = new QAction(this);
  menu->addAction(bigBreakAction);
  connect(bigBreakAction, &QAction::triggered, this,
          &StatusTrayWindow::nextBigBreakRequested);

  smallBreakInsteadAction = menu->addAction(tr("Take a small break instead"));
  smallBreakInsteadAction->setVisible(false);
  connect(smallBreakInsteadAction, &QAction::triggered, this,
          &StatusTrayWindow::smallBreakInsteadRequested);

  menu->addSeparator();

  postponeMenu = new QMenu(tr("Postpone"), menu);
  menu->addMenu(postponeMenu);
  connect(preferences->smallEvery, &Setting<int>::changed, this,
          &StatusTrayWindow::buildPostponeMenu);
  connect(preferences->postponeMaxMinutePercent, &Setting<int>::changed, this,
          &StatusTrayWindow::buildPostponeMenu);
  buildPostponeMenu();

  meetingMenu = new QMenu(tr("Meeting Mode"), menu);
  menu->addMenu(meetingMenu);
  buildMeetingMenu();

  focusMenu = new QMenu(tr("Focus Mode"), menu);
  menu->addMenu(focusMenu);
  connect(preferences->focusSmallEvery, &Setting<int>::changed, this,
          &StatusTrayWindow::buildFocusMenu);
  buildFocusMenu();

  endFocusAction = menu->addAction(tr("End Focus && Break"));
  endFocusAction->setVisible(false);
  connect(endFocusAction, &QAction::triggered, this,
          &StatusTrayWindow::endFocusRequested);
  endMeetingAction = menu->addAction("");  // Text is set later
  endMeetingAction->setVisible(false);
  connect(endMeetingAction, &QAction::triggered, this,
          &StatusTrayWindow::endMeetingRequested);
  extendMeetingMenu = menu->addMenu(tr("Extend Meeting"));
  extendMeetingMenu->menuAction()->setVisible(false);
  auto addExtendOpt = [this](const QString& label, int secs) {
    QAction* action = extendMeetingMenu->addAction(label);
    extendOptions.append({action, secs});
    connect(action, &QAction::triggered, this,
            [this, secs]() { emit extendMeetingRequested(secs); });
  };
  addExtendOpt(tr("%n more minutes", "", 15), 15 * 60);
  addExtendOpt(tr("%n more minutes", "", 30), 30 * 60);
  addExtendOpt(tr("%n more hours", "", 1), 60 * 60);
  enableBreak = menu->addAction(tr("Enable Break"));
  enableBreak->setVisible(false);
  connect(enableBreak, &QAction::triggered, this,
          &StatusTrayWindow::enableBreakRequested);

  menu->addSeparator();

  connect(menu->addAction(tr("Preferences")), &QAction::triggered, this,
          &StatusTrayWindow::preferenceWindowRequested);
  connect(menu->addAction(tr("Statistics")), &QAction::triggered, this,
          &StatusTrayWindow::statsRequested);

  quitAction = menu->addAction(tr("Quit"));
  connect(quitAction, &QAction::triggered, this, &StatusTrayWindow::quitRequested);
}

QList<int> StatusTrayWindow::postponePresets(int maxMinutes) {
  QList<int> presets;
  int current = maxMinutes;
  while (current >= 2) {
    presets.append(current);
    current = (current + 1) / 2;
  }
  std::reverse(presets.begin(), presets.end());
  return presets;
}

QList<int> StatusTrayWindow::focusPresets(int focusSmallEveryMinutes) {
  QList<int> presets;
  for (int i = 1; i <= 4; ++i) {
    presets.append(focusSmallEveryMinutes * i);
  }
  return presets;
}

void StatusTrayWindow::buildPostponeMenu() {
  postponeMenu->clear();
  int maxMinutes = PostponeRules::maxPostponeMinutes(preferences);
  QList<int> presets = postponePresets(maxMinutes);
  for (int minutes : presets) {
    QAction* action = postponeMenu->addAction(tr("%n min", "", minutes));
    connect(action, &QAction::triggered, this,
            [this, minutes]() { emit postponePresetRequested(minutes); });
  }
  postponeMenu->addSeparator();
  QAction* customAction = postponeMenu->addAction(tr("Custom…"));
  connect(customAction, &QAction::triggered, this,
          &StatusTrayWindow::postponeRequested);
}

void StatusTrayWindow::buildMeetingMenu() {
  meetingMenu->clear();
  struct Preset {
    int minutes;
    QString label;
  };
  QList<Preset> presets = {
      {30, tr("%n min", "", 30)},
      {60, tr("%n min", "", 60)},
      {120, tr("%n hours", "", 2)},
  };
  for (const auto& preset : presets) {
    QAction* action = meetingMenu->addAction(preset.label);
    connect(action, &QAction::triggered, this, [this, minutes = preset.minutes]() {
      emit meetingPresetRequested(minutes);
    });
  }
  meetingMenu->addSeparator();
  QAction* customAction = meetingMenu->addAction(tr("Custom…"));
  connect(customAction, &QAction::triggered, this, &StatusTrayWindow::meetingRequested);
}

void StatusTrayWindow::buildFocusMenu() {
  focusMenu->clear();
  int focusSmallEveryMinutes = preferences->focusSmallEvery->get() / 60;
  QList<int> presets = focusPresets(focusSmallEveryMinutes);
  for (int minutes : presets) {
    QAction* action = focusMenu->addAction(tr("%n min", "", minutes));
    connect(action, &QAction::triggered, this,
            [this, minutes]() { emit focusPresetRequested(minutes); });
  }
  focusMenu->addSeparator();
  QAction* customAction = focusMenu->addAction(tr("Custom…"));
  connect(customAction, &QAction::triggered, this, &StatusTrayWindow::focusRequested);
}

void StatusTrayWindow::update(TrayData data) {
  nextBreakAction->setText(
      tr("Next break after %1").arg(formatTime(data.secondsToNextBreak)));
  bigBreakAction->setText(
      tr("Next big break after %1").arg(formatTime(data.secondsToNextBigBreak)));

  enableBreak->setVisible(data.pauseReasons);
  nextBreakAction->setVisible(!data.isBreaking && !data.pauseReasons &&
                              !data.isInMeeting);
  bigBreakAction->setVisible(data.bigBreakEnabled && !data.isBreaking &&
                             !data.pauseReasons && !data.isInMeeting);
  smallBreakInsteadAction->setVisible(data.bigBreakEnabled && data.isBreaking &&
                                      data.smallBreaksBeforeBigBreak == 0);
  postponeMenu->menuAction()->setVisible(!data.isInMeeting && !data.pauseReasons &&
                                         !data.isPostponing && !data.isFocusMode);
  meetingMenu->menuAction()->setVisible(!data.isBreaking && !data.isInMeeting &&
                                        !data.pauseReasons && !data.isFocusMode);
  focusMenu->menuAction()->setVisible(!data.isInMeeting && !data.pauseReasons &&
                                      !data.isPostponing && !data.isFocusMode);
  endFocusAction->setVisible(data.isFocusMode && !data.isBreaking);
  endMeetingAction->setVisible(data.isInMeeting);
  extendMeetingMenu->menuAction()->setVisible(data.isInMeeting);

  if (data.isFocusMode && !data.isInMeeting) {
    int cyclesDone = data.focusTotalCycles - data.focusCyclesRemaining;
    //: Tray title in focus mode. %1: break type ("big break"/"small break", or empty
    //: if big breaks are disabled); %2: countdown to next break; %3: completed focus
    //: cycles; %4: total focus cycles
    setTitle(tr("focus: %1 %2 (%3/%4)")
                 .arg(data.bigBreakEnabled ? data.smallBreaksBeforeBigBreak == 0
                                                 ? tr("big break")
                                                 : tr("small break")
                                           : "")
                 .arg(formatTime(data.secondsToNextBreak))
                 .arg(cyclesDone)
                 .arg(data.focusTotalCycles));
  } else if (data.isInMeeting) {
    QTime meetingEndTime = QTime::currentTime().addSecs(data.meetingSecondsRemaining);
    QString endTimeStr = QLocale().toString(meetingEndTime, QLocale::ShortFormat);

    endMeetingAction->setText(tr("Exit meeting (%1)").arg(endTimeStr));
    //: Tray title in meeting mode. %1: scheduled end time; %2: remaining time
    setTitle(tr("Meeting mode — until %1 (%2 left)")
                 .arg(endTimeStr, formatTime(data.meetingSecondsRemaining)));
  } else if (data.pauseReasons) {
    if (data.pauseReasons.testFlag(PauseReason::ScreenLock)) {
      setTitle(tr("Paused on screen lock"));
    } else if (data.pauseReasons.testFlag(PauseReason::OnBattery)) {
      setTitle(tr("Paused on battery"));
    } else if (data.pauseReasons.testFlag(PauseReason::AppOpen)) {
      setTitle(tr("Paused on app running"));
    } else if (data.pauseReasons.testFlag(PauseReason::Idle)) {
      setTitle(tr("Paused on idle"));
    } else if (data.pauseReasons.testFlag(PauseReason::UnknownMonitor)) {
      setTitle(tr("Paused on unknown monitor"));
    } else if (data.pauseReasons.testFlag(PauseReason::ExternalControl)) {
      setTitle(tr("Paused by external control"));
    }
  } else if (data.bigBreakEnabled) {
    setTitle(QString("%1 %2").arg(
        data.smallBreaksBeforeBigBreak == 0 ? tr("big break") : tr("small break"),
        formatTime(data.secondsToNextBreak)));
  } else {
    setTitle(formatTime(data.secondsToNextBreak));
  }
}

namespace {
constexpr float kInactiveOpacity = 0.45f;
constexpr int kMonochromeTrackAlpha = 77;
constexpr int kDotHaloMargin = 8;

struct MonochromePalette {
  QColor foreground;
  bool isMask;
};

std::optional<MonochromePalette> resolveMonochromePalette(TrayIconStyle style) {
  switch (style) {
    case TrayIconStyle::Color:
      return std::nullopt;
    case TrayIconStyle::MonochromeLight:
      return MonochromePalette{QColor(255, 255, 255), false};
    case TrayIconStyle::MonochromeDark:
      return MonochromePalette{QColor(0, 0, 0), false};
    case TrayIconStyle::MonochromeAuto: {
#ifdef Q_OS_MAC
      return MonochromePalette{QColor(0, 0, 0), true};
#else
      bool darkTheme =
          QGuiApplication::palette().color(QPalette::Window).lightness() < 128;
      return MonochromePalette{darkTheme ? QColor(255, 255, 255) : QColor(0, 0, 0),
                               false};
#endif
    }
  }
  return std::nullopt;
}
}  // namespace

TrayIconSpec trayIconSpec(TrayData data, TrayIconStyle style) {
  auto mono = resolveMonochromePalette(style);
  bool inactive = data.pauseReasons || data.isBreaking ||
                  data.secondsToNextBreak > data.secondsFromLastBreakToNext;

  if (inactive) {
    if (mono) {
      QColor tint = mono->foreground;
      tint.setAlphaF(kInactiveOpacity);
      return {
          .baseIcon = ":/images/icon-symbolic.png",
          .tint = tint,
          .isMask = mono->isMask,
      };
    }
    return {.baseIcon = ":/images/icon-pause.png"};
  }

  float arcRatio = 0.0f;
  if (data.isInMeeting) {
    arcRatio = data.meetingTotalSeconds > 0
                   ? float(data.meetingSecondsRemaining) / data.meetingTotalSeconds
                   : 0.0f;
  } else if (data.secondsFromLastBreakToNext > 0) {
    arcRatio = float(data.secondsToNextBreak) / data.secondsFromLastBreakToNext;
  }
  bool showDot = !data.isInMeeting && !data.isFocusMode && data.bigBreakEnabled &&
                 data.smallBreaksBeforeBigBreak == 0;

  if (mono) {
    QColor track = mono->foreground;
    track.setAlpha(kMonochromeTrackAlpha);
    return {
        .baseIcon = ":/images/icon-symbolic.png",
        .tint = mono->foreground,
        .isMask = mono->isMask,
        .arc = TrayArcSpec{track, mono->foreground, arcRatio},
        .dot = showDot ? std::optional(mono->foreground) : std::nullopt,
        .dotHalo = showDot,
    };
  }

  if (data.isInMeeting) {
    return {
        .baseIcon = ":/images/icon-meeting.png",
        .arc = TrayArcSpec{QColor(8, 47, 73), QColor(224, 242, 254), arcRatio},
    };
  }

  if (data.isFocusMode) {
    return {
        .baseIcon = ":/images/icon-focus.png",
        .arc =
            TrayArcSpec{QColor(0x58, 0x1c, 0x87), QColor(0xf3, 0xe8, 0xff), arcRatio},
    };
  }

  return {
      .baseIcon = ":/images/icon.png",
      .arc = TrayArcSpec{QColor(5, 46, 22), QColor(220, 252, 231), arcRatio},
      .dot = showDot ? std::optional(QColor(202, 138, 4)) : std::nullopt,
  };
}

QPixmap renderTrayIcon(TrayIconSpec spec) {
  QPixmap pixmap(spec.baseIcon);
  if (spec.tint) {
    QPixmap tinted(pixmap.size());
    tinted.fill(Qt::transparent);
    QPainter tintPainter(&tinted);
    tintPainter.drawPixmap(0, 0, pixmap);
    tintPainter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    tintPainter.fillRect(tinted.rect(), *spec.tint);
    tintPainter.end();
    pixmap = tinted;
  }

  if (!spec.arc && !spec.dot) return pixmap;

  QPainter painter(&pixmap);
  painter.setRenderHint(QPainter::Antialiasing, true);

  QRect rect = pixmap.rect();
  rect.setSize(QSize(rect.width() - 8, rect.height() - 8));
  rect.setTopLeft(QPoint(8, 8));

  if (spec.arc) {
    int spanAngle = std::clamp(int(360 * 16 * spec.arc->ratio), 0, 360 * 16);
    if (spec.arc->dark.alpha() < 255) {
      QPen pen(spec.arc->dark, 16, Qt::SolidLine, Qt::FlatCap);
      if (spanAngle < 360 * 16) {
        painter.setPen(pen);
        painter.drawArc(rect, 90 * 16 + spanAngle, 360 * 16 - spanAngle);
      }
      if (spanAngle > 0) {
        pen.setColor(spec.arc->light);
        painter.setPen(pen);
        painter.drawArc(rect, 90 * 16, spanAngle);
      }
    } else {
      QPen pen(spec.arc->dark);
      pen.setWidth(16);
      painter.setPen(pen);
      painter.drawArc(rect, 0, 360 * 16);

      pen.setColor(spec.arc->light);
      painter.setPen(pen);
      painter.drawArc(rect, 90 * 16, spanAngle);
    }
  }

  if (spec.dot) {
    int dotSize = 64;
    QRect dotRect(pixmap.width() - 12 - dotSize, 12, dotSize, dotSize);
    if (spec.dotHalo) {
      painter.save();
      painter.setCompositionMode(QPainter::CompositionMode_Clear);
      painter.setBrush(Qt::transparent);
      painter.setPen(Qt::NoPen);
      painter.drawEllipse(dotRect.adjusted(-kDotHaloMargin, -kDotHaloMargin,
                                           kDotHaloMargin, kDotHaloMargin));
      painter.restore();
      painter.setPen(Qt::NoPen);
    } else {
      QPen pen;
      pen.setWidth(0);
      painter.setPen(pen);
    }
    painter.setBrush(QBrush(*spec.dot));
    painter.drawEllipse(dotRect);
  }

  return pixmap;
}

QIcon renderTrayQIcon(TrayIconSpec spec) {
  QIcon icon(renderTrayIcon(spec));
  icon.setIsMask(spec.isMask);
  return icon;
}

StatusTray::StatusTray(SanePreferences* preferences, QObject* parent)
    : StatusTrayWindow(preferences, parent) {
  icon = new QSystemTrayIcon(this);
  icon->setContextMenu(menu);
  connect(icon, &QSystemTrayIcon::activated, this, &StatusTray::onIconTrigger);

  emptyIconPixmap = QPixmap(32, 32);
  emptyIconPixmap.fill(Qt::transparent);

  flashTimer = new QTimer(this);
  connect(flashTimer, &QTimer::timeout, this,
          [this]() { icon->setIcon(emptyIconPixmap); });

  connect(preferences->trayIconStyle, &Setting<QString>::changed, this,
          &StatusTray::refreshIcon);
}
void StatusTray::onIconTrigger(QSystemTrayIcon::ActivationReason reason) {
  switch (reason) {
    case QSystemTrayIcon::DoubleClick:
    case QSystemTrayIcon::MiddleClick:
      if (preferences->quickBreak->get()) emit nextBreakRequested();
      break;
#ifdef Q_OS_WINDOWS
    case QSystemTrayIcon::Trigger:
      icon->contextMenu()->popup(QCursor::pos());
      break;
#endif
    default:
      break;
  }
}
void StatusTray::show() { icon->show(); }
void StatusTray::refreshIcon() {
  if (!lastData) return;
  TrayIconStyle style = trayIconStyleFromId(preferences->trayIconStyle->get());
  icon->setIcon(renderTrayQIcon(trayIconSpec(*lastData, style)));
}
void StatusTray::update(TrayData data) {
  StatusTrayWindow::update(data);
  lastData = data;
  refreshIcon();

  int flashTrayFor = preferences->flashTrayFor->get();
  // Do flash in normal mode if flashing is configured and we are in the time range.
  // We check the remaining seconds to be greater than zero to avoid triggering flash
  // right before the break, for example wehn Action::BreakNow is fired.
  if (flashTrayFor > 0 && data.secondsToNextBreak <= flashTrayFor &&
      data.secondsToNextBreak > 0 && !data.pauseReasons && !data.isBreaking) {
    if (!flashTimer->isActive()) {
      QTimer::singleShot(500, this, [this]() {
        icon->setIcon(emptyIconPixmap);
        flashTimer->start(1000);
      });
    }
  } else if (flashTimer->isActive()) {
    flashTimer->stop();
  }
}
void StatusTray::setTitle(QString str) { icon->setToolTip("Sane Break\n" + str); }

StatusWindowWidget::StatusWindowWidget(QMenu* menu) : menu(menu) {
  setWindowIcon(QIcon(":/images/icon.png"));
  setWindowTitle("Sane Break");
  setWindowFlag(Qt::Dialog);
  QVBoxLayout* layout = new QVBoxLayout();
  layout->setSpacing(12);
  setLayout(layout);

  icon = new QLabel(this);
  icon->setScaledContents(true);
  icon->setMaximumWidth(96);
  icon->setMaximumHeight(96);
  layout->addWidget(icon);
  layout->setAlignment(icon, Qt::AlignHCenter);

  info = new QLabel(this);
  layout->addWidget(info);
  layout->setAlignment(info, Qt::AlignHCenter);
};
void StatusWindowWidget::contextMenuEvent(QContextMenuEvent* event) {
  menu->exec(event->globalPos());
}
StatusWindow::StatusWindow(SanePreferences* preferences, QObject* parent)
    : StatusTrayWindow(preferences, parent) {
  widget = new StatusWindowWidget(menu);
}
StatusWindow::~StatusWindow() { widget->deleteLater(); }
void StatusWindow::show() { widget->show(); }
void StatusWindow::update(TrayData data) {
  StatusTrayWindow::update(data);
  widget->icon->setPixmap(renderTrayIcon(trayIconSpec(data)));
}
void StatusWindow::setTitle(QString str) { widget->info->setText(str); }
