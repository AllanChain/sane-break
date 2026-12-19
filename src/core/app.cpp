// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/app.h"

#include <QObject>
#include <variant>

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

AbstractApp::AbstractApp(const AppDependencies& deps, QObject* parent)
    : QObject(parent), m_data(deps.preferences) {
  preferences = deps.preferences;
  db = deps.db;

  idleTimer = deps.idleTimer;
  if (!idleTimer->parent()) idleTimer->setParent(this);

  screenLockTimer = deps.screenLockTimer;
  screenLockTimer->setSingleShot(true);
  if (!screenLockTimer->parent()) screenLockTimer->setParent(this);

  breakWindows = deps.breakWindows;
  if (!breakWindows->parent()) breakWindows->setParent(this);

  meetingPrompt = deps.meetingPrompt;
  if (!meetingPrompt->parent()) meetingPrompt->setParent(this);

  m_countDownTimer = deps.countDownTimer;
  m_countDownTimer->setInterval(1000);
  if (!m_countDownTimer->parent()) m_countDownTimer->setParent(this);

  m_systemMonitor = deps.systemMonitor;
  if (!m_systemMonitor->parent()) m_systemMonitor->setParent(this);

  connect(m_systemMonitor, &AbstractSystemMonitor::sleepEnded, this,
          &AbstractApp::onSleepEnd);
  connect(m_systemMonitor, &AbstractSystemMonitor::pauseRequested, this,
          &AbstractApp::onPauseRequest);
  connect(m_systemMonitor, &AbstractSystemMonitor::resumeRequested, this,
          &AbstractApp::onResumeRequest);
  connect(idleTimer, &SystemIdleTime::idleStart, this, &AbstractApp::onIdleStart);
  connect(idleTimer, &SystemIdleTime::idleEnd, this, &AbstractApp::onIdleEnd);
  connect(m_countDownTimer, &AbstractTimer::timeout, this, &AbstractApp::tick);
  connect(screenLockTimer, &AbstractTimer::timeout, this, &AbstractApp::doLockScreen);

  connect(breakWindows, &AbstractBreakWindows::lockScreenRequested, this,
          &AbstractApp::doLockScreen);
  connect(breakWindows, &AbstractBreakWindows::pauseMediaRequested, this,
          &AbstractApp::doPauseMedia);
  connect(breakWindows, &AbstractBreakWindows::exitForceBreakRequested, this,
          &AbstractApp::exitForceBreak);
  connect(breakWindows, &AbstractBreakWindows::startBreakRequested, this,
          &AbstractApp::breakNow);

  connect(meetingPrompt, &AbstractMeetingPrompt::breakNowRequested, this,
          &AbstractApp::endMeetingBreakNow);
  connect(meetingPrompt, &AbstractMeetingPrompt::breakLaterRequested, this,
          [this]() { endMeetingBreakLater(preferences->smallEvery->get()); });
  connect(meetingPrompt, &AbstractMeetingPrompt::extendRequested, this,
          &AbstractApp::extendMeeting);

  connect(preferences->pauseOnBattery, &SettingWithSignal::changed, this,
          &AbstractApp::onBatterySettingChange);
  connect(preferences->treatInhibitorAsActivity, &SettingWithSignal::changed, this,
          &AbstractApp::onInhibitorPreferenceChanged);
  connect(preferences->smallEvery, &SettingWithSignal::changed, this, [this]() {
    if (!m_data.focus().isActive()) {
      m_data.schedule().resetSecondsToNextBreak(m_data.currentBreakConfig());
      updateTray();
    }
  });
  connect(preferences->bigBreakEnabled, &SettingWithSignal::changed, this,
          &AbstractApp::updateTray);
  connect(preferences->bigAfter, &SettingWithSignal::changed, this,
          &AbstractApp::updateTray);
  connect(preferences->focusSmallEvery, &SettingWithSignal::changed, this,
          &AbstractApp::updateTray);
  connect(preferences->focusBigBreakEnabled, &SettingWithSignal::changed, this,
          &AbstractApp::updateTray);
  connect(preferences->focusBigAfter, &SettingWithSignal::changed, this,
          &AbstractApp::updateTray);
}

void AbstractApp::start() {
  db->logEvent("app::start");
  TrayUpdateScope scope(this);
  // Entering NormalState applies the preferred idle threshold and mode, so the
  // correct notification request / wrapper is already active before watching.
  transitionTo(NormalState{});
  idleTimer->startWatching();
  m_countDownTimer->start();
  m_systemMonitor->start();
}

void AbstractApp::updateTray() { emit trayDataUpdated(trayDataSnapshot()); }

TrayData AbstractApp::trayDataSnapshot() const {
  BreakConfig config = m_data.currentBreakConfig();
  bool bigEnabled = config.bigEnabled;
  int secondsFromLastBreakToNext = config.smallEvery;
  int secondsToNextBigBreak = 0;
  if (bigEnabled) {
    secondsToNextBigBreak =
        m_data.schedule().secondsToNextBreak() +
        m_data.smallBreaksBeforeBigBreak() * secondsFromLastBreakToNext;
  }

  TrayData trayData = {
      .isBreaking = false,
      .secondsToNextBreak = m_data.schedule().secondsToNextBreak(),
      .secondsToNextBigBreak = secondsToNextBigBreak,
      .secondsFromLastBreakToNext = secondsFromLastBreakToNext,
      .smallBreaksBeforeBigBreak = m_data.smallBreaksBeforeBigBreak(),
      .bigBreakEnabled = bigEnabled,
      .pauseReasons = {},
      .isInMeeting = false,
      .meetingSecondsRemaining = 0,
      .meetingTotalSeconds = 0,
      .isPostponing = m_data.schedule().isPostponing(),
      .isFocusMode = m_data.focus().isActive(),
      .focusCyclesRemaining = m_data.focus().cyclesRemaining(),
      .focusTotalCycles = m_data.focus().totalCycles(),
  };

  if (m_state) {
    std::visit(
        [&](const auto& state) {
          using T = std::decay_t<decltype(state)>;
          if constexpr (std::is_same_v<T, BreakState>) {
            trayData.isBreaking = true;
          } else if constexpr (std::is_same_v<T, PausedState>) {
            trayData.pauseReasons = state.reasons;
          } else if constexpr (std::is_same_v<T, PostBreakIdleState>) {
            trayData.pauseReasons = state.pauseReasons;
          } else if constexpr (std::is_same_v<T, MeetingState>) {
            trayData.isInMeeting = true;
            trayData.meetingSecondsRemaining = state.secondsRemaining;
            trayData.meetingTotalSeconds = state.totalSeconds;
          }
        },
        *m_state);
  }
  return trayData;
}

void AbstractApp::onBatterySettingChange() {
  bool doPause = preferences->pauseOnBattery->get();
  if (!doPause)
    onResumeRequest(PauseReason::OnBattery);
  else if (m_systemMonitor->isOnBattery())
    onPauseRequest(PauseReason::OnBattery);
}

void AbstractApp::onExit() {
  exitCurrentState();
  db->logEvent("app::exit");
}
