// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "pref-window.h"

#include <qglobal.h>

#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QColor>
#include <QComboBox>
#include <QDesktopServices>
#include <QDialog>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMainWindow>
#include <QMessageBox>
#include <QPainter>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSettings>
#include <QShortcut>
#include <QShowEvent>
#include <QSpinBox>
#include <QStandardPaths>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QUrl>
#include <QWidget>
#include <Qt>
#include <optional>
#include <utility>

#include "app/break-windows.h"
#include "app/pref-controller.h"
#include "app/program-picker-dialog.h"
#include "app/sound-player.h"
#include "app/text-window.h"
#include "app/widgets/language-select.h"
#include "config.h"
#include "core/break-windows.h"
#include "core/db.h"
#include "core/flags.h"
#include "core/preferences.h"
#include "lib/auto-start.h"
#include "lib/program-monitor.h"
#include "lib/screen-monitor.h"
#include "ui_pref-window.h"

#ifndef LINUX_DIST_FLATPAK
namespace {

QIcon makeProgramDotIcon(std::optional<QColor> color, qreal dpr) {
  const qreal scale = qMax(1.0, dpr);
  QPixmap pixmap(qRound(10 * scale), qRound(10 * scale));
  pixmap.setDevicePixelRatio(scale);
  pixmap.fill(Qt::transparent);
  if (color.has_value()) {
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(*color);
    painter.drawEllipse(1, 1, 8, 8);
  }
  return QIcon(pixmap);
}

}  // namespace
#endif

PreferenceWindow::PreferenceWindow(SanePreferences* preferences, QWidget* parent)
    : QMainWindow(parent), ui(new Ui::PrefWindow), preferences(preferences) {
  setWindowFlag(Qt::Dialog);
  setWindowIcon(QIcon(":/images/icon.png"));
  connect(new QShortcut(QKeySequence::Close, this), &QShortcut::activated, this,
          &QWidget::close);

  ui->setupUi(this);
  ui->stackedWidget->setFixedHeight(
      ui->stackedWidget->currentWidget()->sizeHint().height());
  soundPlayer = new SoundPlayer(this);
  controllers = new ControllerHolder(this);
  autoStart = new AutoStart(this);
  breakWindows = new BreakWindows(this);
  previewTimer = new QTimer(this);
  previewTimer->setSingleShot(true);
  connect(previewTimer, &QTimer::timeout, this,
          &PreferenceWindow::advanceBreakWindowPreview);

  setupTabs();
  setupScheduleTab();
  setupReminderTab();
  setupInterfaceTab();
  setupPauseTab();
  setupSoundTab();
  setupGeneralTab();
  setupAboutTab();
  setupControlBar();
}

PreferenceWindow::~PreferenceWindow() {
  stopBreakWindowPreview();
  if (openingTextWindow) openingTextWindow->close();
  // Destroy controllers before child widgets tear down and emit signals.
  delete controllers;
  delete ui;
}

void PreferenceWindow::setupTabs() {
  tabButtons = {ui->tabScheduleButton, ui->tabReminderButton, ui->tabInterfaceButton,
                ui->tabPauseButton,    ui->tabSoundButton,    ui->tabGeneralButton,
                ui->tabAboutButton};
  for (int i = 0; i < tabButtons.size(); ++i) {
    connect(tabButtons[i], &QPushButton::released, this,
            [this, i]() { setTab(i, tabButtons.length()); });
  }
  // Qt Designer is having problem setting align center
  ui->sideBar->layout()->setAlignment(ui->sidebarImage, Qt::AlignHCenter);
}

void PreferenceWindow::setupScheduleTab() {
  connect(controllers->add(PrefGroup::Schedule,
                           new PrefController<QSpinBox, int>(
                               ui->smallBreakEveryBox, preferences->smallEvery, 60)),
          &PrefControllerBase::explicitSync, this, [this]() {
            int value = ui->smallBreakEveryBox->value();
            ui->bigBreakAfterBox->setToolTip(
                tr("Every %n min", "", value * ui->bigBreakAfterBox->value()));
            ui->postponeSessionRatioLabel->setArgs({value});
            ui->flashTrayForBox->setMaximum(value * 60);
          });
  controllers->add(
      PrefGroup::Schedule,
      new PrefController<QSpinBox, int>(ui->smallBreakForBox, preferences->smallFor));
  connect(controllers->add(PrefGroup::Schedule,
                           new PrefController<QCheckBox, bool>(
                               ui->bigBreakEnabled, preferences->bigBreakEnabled)),
          &PrefControllerBase::explicitSync, this,
          &PreferenceWindow::syncBigBreakEnabled);
  connect(controllers->add(PrefGroup::Schedule,
                           new PrefController<QSpinBox, int>(ui->bigBreakAfterBox,
                                                             preferences->bigAfter)),
          &PrefControllerBase::explicitSync, this, [this]() {
            int value = ui->bigBreakAfterBox->value();
            ui->bigBreakAfterBox->setToolTip(
                tr("Every %n min", "", value * ui->smallBreakEveryBox->value()));
          });
  controllers->add(
      PrefGroup::Schedule,
      new PrefController<QSpinBox, int>(ui->bigBreakForBox, preferences->bigFor, 60));
  controllers->add(PrefGroup::Schedule, new PrefController<QSpinBox, int>(
                                            ui->postponeMaxMinuteBox,
                                            preferences->postponeMaxMinutePercent));
  controllers->add(PrefGroup::Schedule, new PrefController<QSpinBox, int>(
                                            ui->postponeExtendBreakBox,
                                            preferences->postponeExtendBreakPercent));
  controllers->add(PrefGroup::Schedule,
                   new PrefController<QSpinBox, int>(ui->minReasonLengthBox,
                                                     preferences->minReasonLength));

  // Focus schedule
  controllers->add(PrefGroup::Schedule,
                   new PrefController<QSpinBox, int>(ui->focusSmallBreakEveryBox,
                                                     preferences->focusSmallEvery, 60));
  controllers->add(PrefGroup::Schedule,
                   new PrefController<QSpinBox, int>(ui->focusSmallBreakForBox,
                                                     preferences->focusSmallFor));
  auto syncFocusBigBreakEnabled = [this]() {
    bool enabled = ui->focusBigBreakEnabled->isChecked();
    ui->focusBigBreakAfterBox->setEnabled(enabled);
    ui->focusBigBreakAfterSlider->setEnabled(enabled);
    ui->focusBigBreakForBox->setEnabled(enabled);
    ui->focusBigBreakForSlider->setEnabled(enabled);
  };
  connect(controllers->add(PrefGroup::Schedule, new PrefController<QCheckBox, bool>(
                                                    ui->focusBigBreakEnabled,
                                                    preferences->focusBigBreakEnabled)),
          &PrefControllerBase::explicitSync, this, syncFocusBigBreakEnabled);
  controllers->add(PrefGroup::Schedule,
                   new PrefController<QSpinBox, int>(ui->focusBigBreakAfterBox,
                                                     preferences->focusBigAfter));
  controllers->add(PrefGroup::Schedule,
                   new PrefController<QSpinBox, int>(ui->focusBigBreakForBox,
                                                     preferences->focusBigFor, 60));
}

void PreferenceWindow::syncBigBreakEnabled() {
  bool enabled = ui->bigBreakEnabled->isChecked();
  QWidget* const bigBreakWidgets[] = {
      // Schedule tab
      ui->bigBreakAfterBox,
      ui->bigBreakAfterSlider,
      ui->bigBreakForBox,
      ui->bigBreakForSlider,
      // Reminder tab
      ui->autoCloseWindowAfterBigBreak,
      // Interface tab
      ui->bigBreakMessages,
      ui->bigBackgroundColor,
      ui->bigFlash,
      ui->bigBackgroundImagePath,
      ui->browseBigBackgroundImage,
      ui->clearBigBackgroundImage,
      ui->bigBreakShowProgressBar,
      ui->bigBreakShowCountdown,
      ui->bigBreakShowClock,
      ui->bigBreakShowEndTime,
      ui->bigBreakShowButtons,
      // Sound tab
      ui->bigStartBellSelect,
      ui->bigEndBellSelect,
      ui->playBigStart,
      ui->playBigEnd,
      ui->browseBigStart,
      ui->browseBigEnd,
  };
  for (QWidget* widget : bigBreakWidgets) {
    widget->setEnabled(enabled);
  }
}

void PreferenceWindow::setupReminderTab() {
  connect(controllers->add(PrefGroup::Reminder,
                           new PrefController<QSpinBox, int>(ui->flashForBox,
                                                             preferences->flashFor)),
          &PrefControllerBase::explicitSync, this, [this]() {
            ui->confirmAfterBox->setMaximum(ui->flashForBox->value());
            ui->confirmAfterSlider->setMaximum(ui->flashForBox->value());
            ui->reminderBehaviorLabel->setArgs(
                {ui->flashForBox->value(), ui->confirmAfterBox->value()});
          });
  connect(controllers->add(PrefGroup::Reminder,
                           new PrefController<QSpinBox, int>(
                               ui->confirmAfterBox, preferences->confirmAfter)),
          &PrefControllerBase::explicitSync, this, [this]() {
            ui->reminderBehaviorLabel->setArgs(
                {ui->flashForBox->value(), ui->confirmAfterBox->value()});
          });
  controllers->add(PrefGroup::Reminder,
                   new PrefController<QSpinBox, int>(ui->flashTrayForBox,
                                                     preferences->flashTrayFor));
  controllers->add(
      PrefGroup::Reminder,
      new PrefController<QSpinBox, int>(ui->headsUpForBox, preferences->headsUpFor));
  controllers->add(PrefGroup::Reminder,
                   new PrefController<QSpinBox, int>(ui->maxForceBreakExits,
                                                     preferences->maxForceBreakExits));
  controllers->add(
      PrefGroup::Reminder,
      new PrefController<QCheckBox, bool>(ui->autoCloseWindowAfterSmallBreak,
                                          preferences->autoCloseWindowAfterSmallBreak));
  controllers->add(PrefGroup::Reminder, new PrefController<QCheckBox, bool>(
                                            ui->autoCloseWindowAfterBigBreak,
                                            preferences->autoCloseWindowAfterBigBreak));
}

void PreferenceWindow::setupInterfaceTab() {
  ui->trayIconStyle->addItem(tr("Color"), "color");
#ifdef Q_OS_MAC
  ui->trayIconStyle->addItem(tr("Monochrome"), "monochrome-auto");
#else
  ui->trayIconStyle->addItem(tr("Monochrome (Light)"), "monochrome-light");
  ui->trayIconStyle->addItem(tr("Monochrome (Dark)"), "monochrome-dark");
#endif
  controllers->add(PrefGroup::Interface,
                   new PrefController<QComboBox, QString>(ui->trayIconStyle,
                                                          preferences->trayIconStyle));

  controllers->add(
      PrefGroup::Interface,
      new PrefController<QSpinBox, int>(ui->flashSpeedBox, preferences->flashSpeed));

  controllers->add(PrefGroup::Interface,
                   new PrefController<QLineEdit, QColor>(
                       ui->smallBackgroundColor, preferences->smallBackgroundColor));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QLineEdit, QColor>(
                       ui->bigBackgroundColor, preferences->bigBackgroundColor));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QLineEdit, QColor>(ui->smallFlash,
                                                         preferences->smallFlashColor));
  controllers->add(PrefGroup::Interface, new PrefController<QLineEdit, QColor>(
                                             ui->bigFlash, preferences->bigFlashColor));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QLineEdit, QColor>(ui->messageColor,
                                                         preferences->messageColor));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QLineEdit, QColor>(ui->countDownColor,
                                                         preferences->countDownColor));

  controllers->add(PrefGroup::Interface,
                   new PrefController<QPlainTextEdit, QStringList>(
                       ui->smallBreakMessages, preferences->smallMessages));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QPlainTextEdit, QStringList>(
                       ui->bigBreakMessages, preferences->bigMessages));

  controllers->add(PrefGroup::Interface, new PrefController<QCheckBox, bool>(
                                             ui->smallBreakShowProgressBar,
                                             preferences->smallBreakShowProgressBar));
  controllers->add(PrefGroup::Interface, new PrefController<QCheckBox, bool>(
                                             ui->smallBreakShowCountdown,
                                             preferences->smallBreakShowCountdown));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(
                       ui->smallBreakShowClock, preferences->smallBreakShowClock));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(
                       ui->smallBreakShowEndTime, preferences->smallBreakShowEndTime));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(
                       ui->smallBreakShowButtons, preferences->smallBreakShowButtons));

  controllers->add(PrefGroup::Interface, new PrefController<QCheckBox, bool>(
                                             ui->bigBreakShowProgressBar,
                                             preferences->bigBreakShowProgressBar));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(
                       ui->bigBreakShowCountdown, preferences->bigBreakShowCountdown));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(ui->bigBreakShowClock,
                                                       preferences->bigBreakShowClock));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(
                       ui->bigBreakShowEndTime, preferences->bigBreakShowEndTime));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QCheckBox, bool>(
                       ui->bigBreakShowButtons, preferences->bigBreakShowButtons));

  controllers->add(PrefGroup::Interface, new PrefController<QLineEdit, QString>(
                                             ui->smallBackgroundImagePath,
                                             preferences->smallBackgroundImage));
  controllers->add(PrefGroup::Interface,
                   new PrefController<QLineEdit, QString>(
                       ui->bigBackgroundImagePath, preferences->bigBackgroundImage));
  connect(ui->browseSmallBackgroundImage, &QPushButton::pressed, this, [this]() {
    browseForBackgroundImage(ui->smallBackgroundImagePath, BreakType::Small);
  });
  connect(ui->clearSmallBackgroundImage, &QPushButton::pressed, this,
          [this]() { ui->smallBackgroundImagePath->setText(""); });
  connect(ui->browseBigBackgroundImage, &QPushButton::pressed, this, [this]() {
    browseForBackgroundImage(ui->bigBackgroundImagePath, BreakType::Big);
  });
  connect(ui->clearBigBackgroundImage, &QPushButton::pressed, this,
          [this]() { ui->bigBackgroundImagePath->setText(""); });
}

void PreferenceWindow::setupPauseTab() {
  controllers->add(PrefGroup::Pause,
                   new PrefController<QSpinBox, int>(ui->pauseOnIdleBox,
                                                     preferences->pauseOnIdleFor, 60));
  controllers->add(PrefGroup::Pause, new PrefController<QCheckBox, bool>(
                                         ui->treatInhibitorAsActivityCheck,
                                         preferences->treatInhibitorAsActivity));
  connect(controllers->add(PrefGroup::Pause,
                           new PrefController<QSpinBox, int>(
                               ui->resetBreakBox, preferences->resetAfterPause, 60)),
          &PrefControllerBase::explicitSync, this, [this]() {
            ui->resetCycleBox->setMinimum(ui->resetBreakBox->value());
            ui->resetCycleSlider->setMinimum(ui->resetBreakBox->value());
          });
  connect(
      controllers->add(PrefGroup::Pause,
                       new PrefController<QSpinBox, int>(
                           ui->resetCycleBox, preferences->resetCycleAfterPause, 60)),
      &PrefControllerBase::explicitSync, this, [this]() {
        ui->resetBreakBox->setMaximum(ui->resetCycleBox->value());
        ui->resetBreakSlider->setMaximum(ui->resetCycleBox->value());
      });
  controllers->add(PrefGroup::Pause,
                   new PrefController<QCheckBox, bool>(ui->pauseOnBatteryCheck,
                                                       preferences->pauseOnBattery));
#ifdef LINUX_DIST_FLATPAK
  ui->programPauseSection->setHidden(true);
#else
  runningDotIcon = makeProgramDotIcon(QColor(0x22, 0xc5, 0x5e), devicePixelRatioF());
  emptyDotIcon = makeProgramDotIcon(std::nullopt, devicePixelRatioF());
  auto* programListController = controllers->add(
      PrefGroup::Pause, new PrefController<QListWidget, QStringList>(
                            ui->programList, preferences->programsToMonitor));
  auto hasProgramPattern = [this](const QString& pattern) {
    for (int i = 0; i < ui->programList->count(); ++i) {
      if (QString::compare(ui->programList->item(i)->text(), pattern,
                           Qt::CaseInsensitive) == 0) {
        return true;
      }
    }
    return false;
  };
  auto addProgramItem = [this, hasProgramPattern](const QString& rawPattern) {
    const QString trimmed = rawPattern.trimmed();
    if (trimmed.isEmpty() || hasProgramPattern(trimmed)) return false;
    ui->programList->addItem(trimmed);
    return true;
  };
  auto syncProgramButtons = [this]() {
    ui->addProgramButton->setEnabled(
        !ui->programPatternInput->text().trimmed().isEmpty());
    ui->removeProgramButton->setEnabled(!ui->programList->selectedItems().isEmpty());
  };
  auto addFromInput = [this, addProgramItem, syncProgramButtons]() {
    const QString raw = ui->programPatternInput->text();
    if (raw.trimmed().isEmpty()) return;
    const bool added = addProgramItem(raw);
    ui->programPatternInput->clear();
    if (added) refreshProgramMatches();
    syncProgramButtons();
  };
  connect(ui->programPatternInput, &QLineEdit::textChanged, this, syncProgramButtons);
  connect(ui->programPatternInput, &QLineEdit::returnPressed, this, addFromInput);
  connect(ui->addProgramButton, &QPushButton::clicked, this, addFromInput);
  connect(ui->programList, &QListWidget::itemSelectionChanged, this,
          syncProgramButtons);
  connect(ui->pickRunningProgramButton, &QPushButton::clicked, this,
          [this, addProgramItem, syncProgramButtons]() {
            QStringList existing;
            existing.reserve(ui->programList->count());
            for (int i = 0; i < ui->programList->count(); ++i) {
              existing.append(ui->programList->item(i)->text());
            }
            ProgramPickerDialog dialog(existing, this, runningProcessesProvider);
            if (dialog.exec() == QDialog::Accepted) {
              cachedRunningProcesses = dialog.fetchedProcesses();
              hasCachedRunningProcesses = true;
              for (const QString& pattern : dialog.selectedPatterns()) {
                addProgramItem(pattern);
              }
              updateAllProgramItemMatches();
              syncProgramButtons();
            }
          });
  connect(ui->removeProgramButton, &QPushButton::clicked, this,
          [this, syncProgramButtons]() {
            qDeleteAll(ui->programList->selectedItems());
            syncProgramButtons();
          });
  connect(programListController, &PrefControllerBase::explicitSync, this,
          [this, syncProgramButtons]() {
            if (hasCachedRunningProcesses) {
              for (int i = 0; i < ui->programList->count(); ++i) {
                QListWidgetItem* item = ui->programList->item(i);
                if (!item->data(Qt::UserRole).isValid()) {
                  updateProgramItemMatch(item);
                }
              }
            }
            syncProgramButtons();
          });
  syncProgramButtons();
#endif

  auto pauseOnUnknownMonitorController = controllers->add(
      PrefGroup::Pause,
      new PrefController<QCheckBox, bool>(ui->pauseOnUnknownMonitorCheck,
                                          preferences->pauseOnUnknownMonitor));
  controllers->add(PrefGroup::Pause,
                   new PrefController<QListWidget, QStringList>(
                       ui->knownMonitorsList, preferences->knownMonitors));
  auto syncMonitorWidgets = [this]() {
    bool enabled = ui->pauseOnUnknownMonitorCheck->isChecked();
    ui->knownMonitorsList->setEnabled(enabled);
    ui->markKnownMonitorsButton->setEnabled(enabled);
    ui->removeKnownMonitorButton->setEnabled(
        enabled && !ui->knownMonitorsList->selectedItems().isEmpty());
  };
  connect(pauseOnUnknownMonitorController, &PrefControllerBase::explicitSync, this,
          syncMonitorWidgets);
  connect(ui->knownMonitorsList, &QListWidget::itemSelectionChanged, this,
          syncMonitorWidgets);
  connect(ui->markKnownMonitorsButton, &QPushButton::pressed, this, [this]() {
    QStringList existing;
    for (int i = 0; i < ui->knownMonitorsList->count(); ++i)
      existing.append(ui->knownMonitorsList->item(i)->text());
    for (const QString& id : ScreenMonitor::connectedScreenIds()) {
      if (!existing.contains(id)) ui->knownMonitorsList->addItem(id);
    }
  });
  connect(ui->removeKnownMonitorButton, &QPushButton::pressed, this,
          [this]() { qDeleteAll(ui->knownMonitorsList->selectedItems()); });
}

void PreferenceWindow::setupSoundTab() {
  QStringList soundFiles = {"", "qrc:/sounds/chime.mp3", "qrc:/sounds/ding.mp3",
                            "qrc:/sounds/wood.mp3", "qrc:/sounds/bell.mp3"};
  QList<QComboBox*> soundSelects = {ui->smallStartBellSelect, ui->smallEndBellSelect,
                                    ui->bigStartBellSelect, ui->bigEndBellSelect};
  QList<QPushButton*> soundPlayButtons = {ui->playSmallStart, ui->playSmallEnd,
                                          ui->playBigStart, ui->playBigEnd};
  QList<Setting<QString>*> soundSettings = {
      preferences->smallStartBell, preferences->smallEndBell, preferences->bigStartBell,
      preferences->bigEndBell};
  QList<QPushButton*> soundBrowseButtons = {ui->browseSmallStart, ui->browseSmallEnd,
                                            ui->browseBigStart, ui->browseBigEnd};
  for (int i = 0; i < soundSelects.length(); i++) {
    soundSelects[i]->addItems(soundFiles);
    connect(soundPlayButtons[i], &QPushButton::pressed, soundPlayer,
            [this, soundSelects, i]() {
              soundPlayer->play(soundSelects[i]->currentText());
            });
    connect(soundBrowseButtons[i], &QPushButton::pressed, this,
            [this, soundSelects, i]() { browseForSound(soundSelects[i]); });
    controllers->add(PrefGroup::Sound, new PrefController<QComboBox, QString>(
                                           soundSelects[i], soundSettings[i]));
  }
}

void PreferenceWindow::setupGeneralTab() {
  ui->configFile->setText(preferences->settings->fileName());
  ui->dbFile->setText(BreakDatabase::dbPath());

  auto autoStartController = controllers->add(
      PrefGroup::General,
      new PrefController<QCheckBox, bool>(ui->autoStart, preferences->autoStart));
  connect(autoStartController, &PrefControllerBase::loaded, this, [this]() {
    // Tell the handler to ignore this change
    ui->autoStart->setDisabled(true);
    ui->autoStart->setChecked(autoStart->isEnabled(this->preferences));
    ui->autoStart->setDisabled(false);
  });
  connect(autoStartController, &PrefControllerBase::changed, this, [this]() {
    // Do nothing if the it is disabled to avoid races
    if (!ui->autoStart->isEnabled()) return;
    ui->autoStart->setDisabled(true);
    autoStart->setEnabled(ui->autoStart->isChecked());
  });
  connect(autoStart, &AutoStart::operationResult, this,
          [this](bool succeeded, QString error) {
            ui->autoStart->blockSignals(true);
            bool checked = ui->autoStart->isChecked();
            if (!succeeded) {
              ui->autoStart->setCheckState(!checked ? Qt::Checked : Qt::Unchecked);

              QMessageBox msgBox;
              msgBox.setText(tr("Setting autostart failed"));
              msgBox.setInformativeText(error);
              msgBox.setIcon(QMessageBox::Icon::Warning);
              msgBox.addButton(QMessageBox::Ok);
              msgBox.exec();
            }
            ui->autoStart->blockSignals(false);
            ui->autoStart->setDisabled(false);
          });
#ifdef WITH_TRANSLATIONS
  ui->languageSelect->setSelectedLanguage(preferences->language->get());
  controllers->add(PrefGroup::General, new PrefController<LanguageSelect, QString>(
                                           ui->languageSelect, preferences->language));
#else
  ui->languageLabel->setHidden(true);
  ui->languageSelect->setHidden(true);
  ui->languageHint->setHidden(true);
  ui->languageLink->setHidden(true);
#endif

  ui->autoScreenLock->addItem(tr("Disabled"), 0);
  ui->autoScreenLock->addItem(tr("%n sec", "", 30), 30);
  ui->autoScreenLock->addItem(tr("%n min", "", 1), 60);
  ui->autoScreenLock->addItem(tr("%n min", "", 2), 120);
  ui->autoScreenLock->addItem(tr("%n min", "", 5), 300);
  controllers->add(PrefGroup::General,
                   new PrefController<QComboBox, int>(ui->autoScreenLock,
                                                      preferences->autoScreenLock));

#ifdef Q_OS_LINUX
  ui->quickBreak->setText(tr("Start next break after middle clicking on tray icon"));
  controllers->add(PrefGroup::General, new PrefController<QCheckBox, bool>(
                                           ui->quickBreak, preferences->quickBreak));
#endif
#ifdef Q_OS_WIN
  ui->quickBreak->setText(tr("Start next break after double clicking on tray icon"));
  controllers->add(PrefGroup::General, new PrefController<QCheckBox, bool>(
                                           ui->quickBreak, preferences->quickBreak));
#endif
#ifdef Q_OS_MAC
  ui->quickBreak->setHidden(true);
#endif

#if defined(LINUX_DIST_FLATPAK) || defined(SANE_APP_STORE)
  ui->hookScriptLabel->setHidden(true);
  ui->hookScriptPath->setHidden(true);
  ui->browseHookScript->setHidden(true);
  ui->clearHookScript->setHidden(true);
#else
  controllers->add(PrefGroup::General,
                   new PrefController<QLineEdit, QString>(ui->hookScriptPath,
                                                          preferences->hookScript));
  connect(ui->browseHookScript, &QPushButton::pressed, this,
          &PreferenceWindow::browseForHookScript);
  connect(ui->clearHookScript, &QPushButton::pressed, this,
          [this]() { ui->hookScriptPath->setText(""); });
#endif
}

void PreferenceWindow::setupAboutTab() {
  ui->copyrightLabel->setArgs({PROJECT_VERSION});

  const bool rtl = QApplication::isRightToLeft();
  const QString rowPadding = rtl ? "11px 16px 11px 38px" : "11px 38px 11px 16px";
  const QString textAlign = rtl ? "right" : "left";

  ui->aboutCardsContainer->setStyleSheet(
      QStringLiteral("QFrame#aboutLinksCard, QFrame#aboutLegalCard {"
                     "  background-color: rgba(128, 128, 128, 18);"
                     "  border: 1px solid rgba(128, 128, 128, 45);"
                     "  border-radius: 8px;"
                     "}"
                     "QFrame#aboutDivider1, QFrame#aboutDivider2 {"
                     "  background-color: rgba(128, 128, 128, 40);"
                     "  border: none;"
                     "}"
                     "QPushButton {"
                     "  background-color: transparent;"
                     "  border: none;"
                     "  text-align: %1;"
                     "  padding: %2;"
                     "}"
                     "QPushButton:hover {"
                     "  background-color: rgba(22, 163, 74, 20);"
                     "}"
                     "QPushButton:pressed {"
                     "  background-color: rgba(22, 163, 74, 38);"
                     "}"
                     "QPushButton#websiteButton {"
                     "  border-top-left-radius: 7px;"
                     "  border-top-right-radius: 7px;"
                     "  border-bottom-left-radius: 0px;"
                     "  border-bottom-right-radius: 0px;"
                     "}"
                     "QPushButton#sourceCodeButton {"
                     "  border-radius: 0px;"
                     "}"
                     "QPushButton#helpTranslateButton {"
                     "  border-top-left-radius: 0px;"
                     "  border-top-right-radius: 0px;"
                     "  border-bottom-left-radius: 7px;"
                     "  border-bottom-right-radius: 7px;"
                     "}"
                     "QPushButton#noticeButton {"
                     "  border-radius: 7px;"
                     "}")
          .arg(textAlign, rowPadding));

  auto addRowIndicator = [](QPushButton* button, const QString& glyph, int fontSize) {
    auto* layout = new QHBoxLayout(button);
    layout->setContentsMargins(16, 0, 16, 0);
    layout->addStretch();
    auto* indicator = new QLabel(glyph, button);
    indicator->setAttribute(Qt::WA_TransparentForMouseEvents);
    indicator->setStyleSheet(QStringLiteral("color: rgba(128, 128, 128, 180);"
                                            "background: transparent;"
                                            "border: none;"
                                            "font-size: %1px;")
                                 .arg(fontSize));
    layout->addWidget(indicator);
  };

  const QString externalGlyph = rtl ? QStringLiteral("↖") : QStringLiteral("↗");
  const QString dialogGlyph = rtl ? QStringLiteral("‹") : QStringLiteral("›");
  addRowIndicator(ui->websiteButton, externalGlyph, 14);
  addRowIndicator(ui->sourceCodeButton, externalGlyph, 14);
  addRowIndicator(ui->helpTranslateButton, externalGlyph, 14);
  addRowIndicator(ui->noticeButton, dialogGlyph, 18);

  connect(ui->websiteButton, &QPushButton::clicked, this, []() {
    QDesktopServices::openUrl(QUrl("https://allanchain.github.io/sane-break/"));
  });
  connect(ui->sourceCodeButton, &QPushButton::clicked, this, []() {
    QDesktopServices::openUrl(QUrl("https://github.com/AllanChain/sane-break"));
  });
  connect(ui->helpTranslateButton, &QPushButton::clicked, this, []() {
    QDesktopServices::openUrl(QUrl("https://hosted.weblate.org/engage/sane-break/"));
  });
  connect(ui->noticeButton, &QPushButton::clicked, this, &PreferenceWindow::openNotice);
}

void PreferenceWindow::setupControlBar() {
  connect(ui->resetButton, &QPushButton::pressed, controllers, &ControllerHolder::load);
  connect(ui->saveButton, &QPushButton::pressed, controllers, &ControllerHolder::save);
  connect(ui->defaultsButton, &QPushButton::pressed, this, [this]() {
    this->controllers->setGroupToDefault(
        static_cast<PrefGroup>(this->ui->stackedWidget->currentIndex()));
  });
  connect(ui->previewButton, &QPushButton::pressed, this,
          &PreferenceWindow::openBreakWindowPreview);
  connect(controllers, &ControllerHolder::dirtyChanged, ui->previewButton,
          &QPushButton::setDisabled);
  connect(controllers, &ControllerHolder::dirtyChanged, ui->saveButton,
          &QPushButton::setEnabled);
  connect(controllers, &ControllerHolder::dirtyChanged, ui->resetButton,
          &QPushButton::setEnabled);
}

void PreferenceWindow::closeEvent(QCloseEvent* event) {
  if (!confirmLeave()) return event->ignore();
  stopBreakWindowPreview();
  QMainWindow::closeEvent(event);
}

void PreferenceWindow::showEvent(QShowEvent* event) {
  hasCachedRunningProcesses = false;
  controllers->load();
  forceThemeUpdate();
  if (ui->stackedWidget->currentIndex() == static_cast<int>(PrefGroup::Pause)) {
    refreshProgramMatches();
  }
  QMainWindow::showEvent(event);
}

void PreferenceWindow::changeEvent(QEvent* event) {
  if (event->type() == QEvent::ThemeChange) forceThemeUpdate();
  QMainWindow::changeEvent(event);
}

void PreferenceWindow::setTab(int tabNum, int totalTabCount) {
  if (!confirmLeave()) {
    tabButtons[tabNum]->setChecked(false);
    return;
  }
  ui->stackedWidget->setCurrentIndex(tabNum);
  for (int i = 0; i < tabButtons.size(); ++i) {
    tabButtons[i]->setChecked(i == tabNum);
  }
  ui->controlBar->setHidden(tabNum == totalTabCount - 1);
  ui->stackedWidget->setFixedHeight(
      ui->stackedWidget->currentWidget()->sizeHint().height());
  if (tabNum == static_cast<int>(PrefGroup::Pause)) {
    refreshProgramMatches();
  }
}

bool PreferenceWindow::confirmLeave() {
  if (!controllers->isDirty) return true;

  QMessageBox msgBox;
  msgBox.setText(tr("The preferences have been modified."));
  msgBox.setInformativeText(tr("Do you want to save your changes?"));
  msgBox.setIcon(QMessageBox::Icon::Information);
  msgBox.addButton(QMessageBox::Save)->setText(tr("Save"));
  msgBox.addButton(QMessageBox::Discard)->setText(tr("Discard"));
  msgBox.addButton(QMessageBox::Cancel)->setText(tr("Cancel"));
  msgBox.setDefaultButton(QMessageBox::Save);

  switch (msgBox.exec()) {
    case QMessageBox::Save:
      controllers->save();
      return true;
    case QMessageBox::Discard:
      controllers->reloadDirty();
      return true;
    case QMessageBox::Cancel:
    default:
      return false;
  }
}

void PreferenceWindow::openNotice() {
  if (openingTextWindow) {
    openingTextWindow->close();
  }
  QFile noticeFile(":/NOTICE.md");
  if (noticeFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    openingTextWindow = new TextWindow(noticeFile.readAll());
    openingTextWindow->setAttribute(Qt::WA_DeleteOnClose);
    openingTextWindow->show();
  }
}

QString PreferenceWindow::importFileToAppData(const QString& file,
                                              const QString& subdirectory) {
  QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
                "/" + subdirectory;
  QDir().mkpath(dir);

  QString destPath = dir + "/" + QFileInfo(file).fileName();
  if (QFile::exists(destPath)) QFile::remove(destPath);
  if (!QFile::copy(file, destPath)) {
    QMessageBox::warning(this, tr("Error"),
                         tr("Failed to save a copy of the selected file."));
    return {};
  }
  return destPath;
}

void PreferenceWindow::browseForSound(QComboBox* comboBox) {
  QString file =
      QFileDialog::getOpenFileName(this, tr("Select Sound File"), QString(),
                                   tr("Sound Files (*.mp3 *.wav *.ogg *.flac *.m4a)"));
  if (file.isEmpty()) return;

  QString destPath = importFileToAppData(file, "sounds");
  if (destPath.isEmpty()) return;
  comboBox->setEditText(QUrl::fromLocalFile(destPath).toString());
}

void PreferenceWindow::browseForBackgroundImage(QLineEdit* target, BreakType type) {
  QString file =
      QFileDialog::getOpenFileName(this, tr("Select Background Image"), QString(),
                                   tr("Image Files (*.png *.jpg *.jpeg *.bmp *.webp)"));
  if (file.isEmpty()) return;

  QString destPath =
      importFileToAppData(file, type == BreakType::Big ? "images/big" : "images/small");
  if (destPath.isEmpty()) return;
  target->setText(QUrl::fromLocalFile(destPath).toString());
}

void PreferenceWindow::browseForHookScript() {
  QString file = QFileDialog::getOpenFileName(this, tr("Select Hook Script"));
  if (file.isEmpty()) return;
  ui->hookScriptPath->setText(QDir::toNativeSeparators(file));
}

void PreferenceWindow::openBreakWindowPreview() {
  stopBreakWindowPreview();
  breakWindows->create(BreakType::Small, preferences, preferences->smallFor->get());
  breakWindows->showFlashPrompt();
  previewStep = PreviewStep::SmallFullScreen;
  previewTimer->start(2000);
}

void PreferenceWindow::advanceBreakWindowPreview() {
  constexpr AbstractBreakWindows::Buttons previewButtons =
      AbstractBreakWindows::Button::LockScreen |
      AbstractBreakWindows::Button::ExitForceBreak |
      AbstractBreakWindows::Button::PauseMedia;

  switch (previewStep) {
    case PreviewStep::SmallFullScreen:
      breakWindows->showFullScreen();
      breakWindows->showButtons(previewButtons);
      previewStep = preferences->bigBreakEnabled->get() ? PreviewStep::BigPrompt
                                                        : PreviewStep::Finish;
      previewTimer->start(4000);
      break;
    case PreviewStep::BigPrompt:
      breakWindows->destroy();
      breakWindows->create(BreakType::Big, preferences, preferences->bigFor->get());
      breakWindows->showFlashPrompt();
      previewStep = PreviewStep::BigFullScreen;
      previewTimer->start(2000);
      break;
    case PreviewStep::BigFullScreen:
      breakWindows->showFullScreen();
      breakWindows->showButtons(previewButtons);
      previewStep = PreviewStep::Finish;
      previewTimer->start(4000);
      break;
    case PreviewStep::Finish:
    case PreviewStep::Idle:
      stopBreakWindowPreview();
      break;
  }
}

void PreferenceWindow::stopBreakWindowPreview() {
  previewTimer->stop();
  if (previewStep != PreviewStep::Idle) {
    breakWindows->destroy();
    previewStep = PreviewStep::Idle;
  }
}

void PreferenceWindow::forceThemeUpdate() {
  // Some buttons does not update their color automatically.
  // We perform the update manually here.
  auto buttons = findChildren<QPushButton*>();
  for (auto button : buttons) {
    button->style()->unpolish(button);
    button->style()->polish(button);
    button->update();
  }
}

void PreferenceWindow::refreshProgramMatches() {
#ifdef LINUX_DIST_FLATPAK
  return;
#else
  cachedRunningProcesses =
      runningProcessesProvider ? runningProcessesProvider() : QList<RunningProcess>{};
  hasCachedRunningProcesses = true;
  updateAllProgramItemMatches();
#endif
}

void PreferenceWindow::updateAllProgramItemMatches() {
#ifdef LINUX_DIST_FLATPAK
  return;
#else
  for (int i = 0; i < ui->programList->count(); ++i) {
    updateProgramItemMatch(ui->programList->item(i));
  }
#endif
}

void PreferenceWindow::updateProgramItemMatch(QListWidgetItem* item) {
#ifdef LINUX_DIST_FLATPAK
  Q_UNUSED(item);
#else
  if (!item) return;

  const QStringList matches =
      RunningProgramsMonitor::matchingPrograms(item->text(), cachedRunningProcesses);
  item->setData(Qt::UserRole, matches.size());
  if (matches.isEmpty()) {
    item->setIcon(emptyDotIcon);
    item->setToolTip(tr("Not currently running"));
  } else {
    constexpr int kMaxTooltipLines = 5;
    QStringList shown = matches.mid(0, kMaxTooltipLines);
    if (matches.size() > kMaxTooltipLines) {
      shown.append(tr("… and %n more", "", matches.size() - kMaxTooltipLines));
    }
    item->setIcon(runningDotIcon);
    item->setToolTip(tr("Running:\n%1").arg(shown.join('\n')));
  }
#endif
}

void PreferenceWindow::setRunningProcessesProvider(
    std::function<QList<RunningProcess>()> provider) {
#ifdef LINUX_DIST_FLATPAK
  Q_UNUSED(provider);
#else
  runningProcessesProvider = provider ? std::move(provider)
                                      : std::function<QList<RunningProcess>()>(
                                            RunningProgramsMonitor::runningProcesses);
  hasCachedRunningProcesses = false;
  if (isVisible() &&
      ui->stackedWidget->currentIndex() == static_cast<int>(PrefGroup::Pause)) {
    refreshProgramMatches();
  }
#endif
}
