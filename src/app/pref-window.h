// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QIcon>
#include <QList>
#include <QMainWindow>
#include <QPointer>
#include <QString>
#include <functional>
#include <optional>

#include "core/flags.h"
#include "lib/program-monitor.h"

class AutoStart;
class BreakWindows;
class ControllerHolder;
class QCloseEvent;
class QComboBox;
class QEvent;
class QLabel;
class QLineEdit;
class QListWidgetItem;
class QPushButton;
class QShowEvent;
class QTimer;
class QWidget;
class SanePreferences;
class SidebarButton;
class SoundPlayer;
class TextWindow;

namespace Ui {
class PrefWindow;
}

class PreferenceWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit PreferenceWindow(SanePreferences* preferences, QWidget* parent = nullptr);
  ~PreferenceWindow() override;

  void setRunningProcessesProvider(std::function<QList<RunningProcess>()> provider);

 private:
  enum class PreviewStep {
    Idle,
    SmallFullScreen,
    BigPrompt,
    BigFullScreen,
    Finish,
  };

  Ui::PrefWindow* ui;
  SanePreferences* preferences;
  QList<SidebarButton*> tabButtons;
  QList<QLabel*> aboutExternalIndicators;
  QLabel* aboutDialogIndicator = nullptr;
  SoundPlayer* soundPlayer;
  ControllerHolder* controllers;
  AutoStart* autoStart;
  QPointer<TextWindow> openingTextWindow;
  BreakWindows* breakWindows;
  QTimer* previewTimer;
  PreviewStep previewStep = PreviewStep::Idle;
  std::function<QList<RunningProcess>()> runningProcessesProvider =
      RunningProgramsMonitor::runningProcesses;
  QList<RunningProcess> cachedRunningProcesses;
  bool hasCachedRunningProcesses = false;
  QIcon runningDotIcon;
  QIcon emptyDotIcon;
  bool uiReady = false;
  bool updatingTheme = false;
  std::optional<bool> appliedDarkTheme;
  std::optional<bool> appliedRtl;

  void setupTabs();
  void setupScheduleTab();
  void setupReminderTab();
  void setupInterfaceTab();
  void setupPauseTab();
  void setupSoundTab();
  void setupGeneralTab();
  void setupAboutTab();
  void setupControlBar();
  void syncBigBreakEnabled();
  void refreshProgramMatches();
  void updateAllProgramItemMatches();
  void updateProgramItemMatch(QListWidgetItem* item);

  bool confirmLeave();
  void setTab(int tabNum, int totalTabCount);
  void applyThemeStyles();
  void forceThemeUpdate();
  void openNotice();
  void browseForSound(QComboBox* comboBox);
  void browseForBackgroundImage(QLineEdit* target, BreakType type);
  void browseForHookScript();
  // Copies `file` into `<app data>/<subdirectory>` and returns the destination path,
  // or an empty string after warning the user.
  QString importFileToAppData(const QString& file, const QString& subdirectory);
  void openBreakWindowPreview();
  void advanceBreakWindowPreview();
  void stopBreakWindowPreview();
  void closeEvent(QCloseEvent* event) override;
  void showEvent(QShowEvent* event) override;
  void changeEvent(QEvent* event) override;
};
