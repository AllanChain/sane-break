// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDateTime>
#include <QJsonObject>
#include <QMap>
#include <QObject>
#include <QString>
#include <optional>

#include "core/app-data.h"
#include "core/app-states.h"
#include "core/break-windows.h"
#include "core/db.h"
#include "core/flags.h"
#include "core/idle-time.h"
#include "core/meeting-prompt.h"
#include "core/preferences.h"
#include "core/system-monitor.h"
#include "core/timer.h"

struct AppDependencies {
  SanePreferences* preferences = nullptr;
  BreakDatabase* db = nullptr;
  AbstractTimer* countDownTimer = nullptr;
  AbstractTimer* screenLockTimer = nullptr;
  SystemIdleTime* idleTimer = nullptr;
  AbstractSystemMonitor* systemMonitor = nullptr;
  AbstractBreakWindows* breakWindows = nullptr;
  AbstractMeetingPrompt* meetingPrompt = nullptr;
};

struct TrayData {
  bool isBreaking;
  int secondsToNextBreak;
  int secondsToNextBigBreak;
  int secondsFromLastBreakToNext;
  int smallBreaksBeforeBigBreak;
  bool bigBreakEnabled;
  PauseReasons pauseReasons;
  bool isInMeeting;
  int meetingSecondsRemaining;
  int meetingTotalSeconds;
  bool isPostponing;
  bool isFocusMode;
  int focusCyclesRemaining;
  int focusTotalCycles;
};

enum class CommandError {
  None,
  MeetingAlreadyActive,
  MeetingNotActive,
  FocusAlreadyActive,
  FocusNotActive,
  FocusDuringMeeting,
  FocusEndDuringBreak,
  AlreadyPostponing,
  PostponeDuringFocus,
  PostponeDuringMeeting,
};

class AbstractApp : public QObject {
  Q_OBJECT
 public:
  AbstractApp(const AppDependencies& deps, QObject* parent = nullptr);
  ~AbstractApp() = default;

  virtual void start();

  void breakNow();
  void bigBreakNow();
  // Take a small break when big break is on
  void smallBreakInstead();
  void deferForceBreak();
  CommandError canPostpone() const;
  CommandError postpone(int seconds);
  void enableBreak();
  void pauseByExternalControl();
  void resumeFromExternalControl();

  CommandError startMeeting(int seconds, const QString& reason);
  CommandError endMeetingBreakNow();
  CommandError endMeetingBreakLater(int seconds);
  CommandError extendMeeting(int seconds);

  CommandError startFocus(int totalCycles, const QString& reason);
  CommandError endFocus();

  AppState::StateID currentStateID() const;
  bool isStarted() const { return m_state.has_value(); }
  TrayData trayDataSnapshot() const;

  SanePreferences* preferences;

 signals:
  void trayDataUpdated(TrayData);
  void appStateChanged();

 protected:
  struct TrayUpdateScope {
    explicit TrayUpdateScope(AbstractApp* app) : m_app(app) {
      m_app->m_trayUpdateDepth++;
    }
    ~TrayUpdateScope() {
      m_app->m_trayUpdateDepth--;
      if (m_app->m_trayUpdateDepth == 0 && m_app->m_trayDirty) {
        m_app->m_trayDirty = false;
        m_app->updateTray();
      }
    }
    TrayUpdateScope(const TrayUpdateScope&) = delete;
    TrayUpdateScope& operator=(const TrayUpdateScope&) = delete;

   private:
    AbstractApp* m_app;
  };

  AppData m_data;
  std::optional<AppStateVariant> m_state;

  BreakDatabase* db;
  SystemIdleTime* idleTimer;
  AbstractTimer* screenLockTimer;
  AbstractBreakWindows* breakWindows;
  AbstractMeetingPrompt* meetingPrompt;
  AbstractTimer* m_countDownTimer;
  AbstractSystemMonitor* m_systemMonitor;

  int m_currentSpanId = -1;
  int m_trayUpdateDepth = 0;
  bool m_trayDirty = false;

  // Cross-state event handlers (implemented in app-states.cpp)
  void tick();
  void onIdleStart();
  void onIdleEnd();
  void onSleepEnd(int sleptSeconds);
  void onPauseRequest(PauseReasons reasons);
  void onResumeRequest(PauseReasons reasons);
  void onInhibitorPreferenceChanged();
  void exitForceBreak();

  // State machine lifecycle & shared helpers (implemented in app-states.cpp)
  void transitionTo(AppStateVariant next, bool force = false);
  void exitCurrentState();
  void enterState(AppStateVariant& state);
  void exitState(AppStateVariant& state, const AppStateVariant* next);
  void checkBreakReadiness();
  void applyIdlePolicy(const AppStateVariant& state);
  IdleMode preferredIdleMode() const;
  int openCurrentSpan(const QString& type, const QJsonObject& data = {},
                      const QDateTime& startTime = {});
  void closeCurrentSpan(const QJsonObject& extraData = {},
                        const QDateTime& endTime = {});
  void markTrayDirty();

  // State-specific helpers (implemented in app-states.cpp)
  void syncPauseSpan(PausedState& s);
  void applySleepAsPause(int sleptSeconds);

  void enterBreak(BreakState& b);
  void exitBreak(BreakState& b, const AppStateVariant* next);
  void transitionBreakPhase(BreakState& b, BreakPhase next);
  void enterBreakPhase(BreakState& b);
  void exitBreakPhase(BreakState& b);
  void tickBreak(BreakState& b);
  void onBreakIdleStart(BreakState& b);
  void onBreakIdleEnd(BreakState& b);
  bool canExitOnActivity(const BreakState& b) const;
  void showBreakButtons(const BreakState& b);
  BreakCompletion completeBreak(const BreakState& b);
  int computeBreakFlashFor() const;

  void openPostBreakSpan();
  void finalizePostBreak(PostBreakIdleState& s);

  void openMeetingSpan(const MeetingState& s);

  // Qt wiring helpers (implemented in app.cpp)
  void onBatterySettingChange();
  void onExit();
  void updateTray();

  virtual void doLockScreen() = 0;
  virtual void doPauseMedia() = 0;
  virtual void doRunHook(const QString& event, const QMap<QString, QString>& env = {}) {
    Q_UNUSED(event);
    Q_UNUSED(env);
  }
  virtual QJsonObject doRunCustomizeHook(const QString& event, const QJsonObject& input,
                                         const QMap<QString, QString>& env = {}) {
    Q_UNUSED(event);
    Q_UNUSED(input);
    Q_UNUSED(env);
    return {};
  }
};
