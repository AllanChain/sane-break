// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2027 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gmock/gmock.h>
#include <qtestcase.h>

#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QSqlQuery>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QUrl>
#include <memory>

#include "core/app.h"
#include "core/break-windows.h"
#include "core/flags.h"
#include "core/idle-time.h"
#include "dummy.h"
#include "gmock/gmock.h"

using testing::AllOf, testing::Field, testing::Mock, testing::NiceMock, testing::Return,
    testing::SaveArg, testing::_;

static int sumTrackedSeconds(BreakDatabase* db, const QDate& from, const QDate& to) {
  int total = 0;
  for (const auto& stats : db->queryDailyUsageStats(from, to)) {
    total += stats.trackedSeconds;
  }
  return total;
}

class TestApp : public QObject {
  Q_OBJECT
 private:
  QObject* depsParent;
  DummyAppDependencies deps;
 private slots:
  void init() {
    QTest::failOnWarning();
    depsParent = new QObject();
    deps = DummyApp::makeDeps(depsParent);
  }
  void cleanup() { delete depsParent; }
  // A corrupt config value (below the setting's valid minimum) must normalize to
  // its default instead of being used as-is. This prevents a division-by-zero
  // crash in breakDuration() when smallEvery is 0, and keeps other break-math
  // settings sane. Each invalid read emits an expected "Invalid value for setting"
  // warning; it's paired with the read that triggers it so the warning/assert
  // coupling stays local and reorder-safe. init()'s failOnWarning() still catches
  // any *unexpected* warning.
  void settings_normalize_invalid_config() {
    const QRegularExpression invalidMsg("Invalid value for setting");

    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());
    QString path = tempFile.fileName();
    tempFile.close();
    {
      QSettings s(path, QSettings::IniFormat);
      s.setValue("break/small-every", 0);
      s.setValue("break/small-for", 5);  // valid
      s.setValue("break/big-after", 0);
      s.setValue("break/flash-for", 0);
      s.setValue("pause/reset-after", 0);
      s.setValue("postpone/max-minute-ratio", -20);
      s.setValue("postpone/shrink-next-session-ratio", -1);
      s.setValue("break/flash-speed", -1);
      s.setValue("break/max-force-break-exits", -1);
      s.setValue("break/auto-screen-lock", -1);
      s.setValue("break/confirm-after", 0);
      s.setValue("break/flash-tray-for", -5);
      s.setValue("pause/on-idle-for", 0);
      s.sync();
    }
    SanePreferences p(new QSettings(path, QSettings::IniFormat));

    // Read a setting and, if it is expected to warn, consume that warning here.
    // The QCOMPARE is the real check; the ignoreMessage merely declares "this
    // warning is expected" so failOnWarning() still guards anything unexpected.
    auto check = [&](Setting<int>* setting, int expected, bool warns) {
      if (warns) QTest::ignoreMessage(QtWarningMsg, invalidMsg);
      QCOMPARE(setting->get(), expected);
    };

    // positiveInt bound -> stored <= 0 normalizes to default
    check(p.smallEvery, 1200, true);      // 0
    check(p.bigAfter, 3, true);           // 0
    check(p.flashFor, 30, true);          // 0
    check(p.resetAfterPause, 120, true);  // 0
    // nonNegativeInt bound -> stored < 0 normalizes to default
    check(p.postponeMaxMinutePercent, 50, true);    // -20
    check(p.postponeShrinkNextPercent, 100, true);  // -1
    check(p.flashSpeed, 120, true);                 // -1
    check(p.maxForceBreakExits, 2, true);           // -1
    check(p.autoScreenLock, 0, true);               // -1
    // a valid stored value is kept as-is (no warning emitted)
    check(p.smallFor, 5, false);
    // more invalid reads across both bounds
    check(p.confirmAfter, 30, true);     // 0
    check(p.flashTrayFor, 30, true);     // -5
    check(p.pauseOnIdleFor, 180, true);  // 0
  }
  void app_initial_state() {
    NiceMock<DummyApp> app(deps);
    app.start();

    QCOMPARE(app.trayData.pauseReasons.toInt(), 0);
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  void tick() {
    NiceMock<DummyApp> app(deps);
    app.start();

    QVERIFY(deps.countDownTimer->isActive());

    emit deps.countDownTimer->timeout();
    // Time has ellapsed
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get() - 1);
  }
  // Simple test if the break window shows after the countdown ends.
  void show_first_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    // Break window will show
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.advance(app.trayData.secondsToNextBreak);
    // Correctly advaces to next break
    QCOMPARE(app.trayData.secondsToNextBreak, 0);

    // Countdown is stopped
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, 0);

    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    // Simulate break window close
    app.advanceToBreakEnd();

    // The remaining time is correct
    int smallEvery = deps.preferences->smallEvery->get();
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);

    // Countdown is stopped
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 1);
  }
  /* For consistency and easy testing, the timer for the break windows is actually
   * managed by the app. Here we test if advancing the app timer is currectly
   * controlling the break windows. We are not emitting idle events and we rely on the
   * force break mechanism.
   */
  void break_tick() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(app.trayData.secondsToNextBreak);
    QCOMPARE(app.trayData.secondsToNextBreak, 0);

    QVERIFY(app.trayData.isBreaking);

    int expectedTimeForBreak =
        deps.preferences->smallFor->get() + deps.preferences->flashFor->get();
    app.advance(expectedTimeForBreak);
    QVERIFY(!app.trayData.isBreaking);

    // The remaining time is correct
    int smallEvery = deps.preferences->smallEvery->get();
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);
  }
  void defer_force_break() {
    NiceMock<DummyApp> app(deps);
    deps.preferences->flashFor->set(30);
    app.start();

    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(app.trayData.isBreaking);

    // Advance 25s into the 30s prompt (5s left before force break)
    app.advance(25);
    app.deferForceBreak();

    // Force break should now be 30s away instead of 5s away
    EXPECT_CALL(*deps.breakWindows, showFullScreen()).Times(0);
    app.advance(29);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    // A second call during the same break is a no-op
    app.deferForceBreak();
    EXPECT_CALL(*deps.breakWindows, showFullScreen()).Times(1);
    app.advance(1);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  // Advance a full cycle of breaks and see if small and big breaks are shown correctly
  void show_big_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int numberOfBreaks = deps.preferences->bigAfter->get();
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(numberOfBreaks - 1);
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Big)))
        .Times(1);
    for (int j = 0; j < numberOfBreaks; j++) {
      QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, numberOfBreaks - j - 1);
      app.advance(app.trayData.secondsToNextBreak);
      app.advanceToBreakEnd();
    }
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  /* If the user is idle after the break finishes, we should not start the countdown
   * until the user comes back. This is important because if we don't do so, we are kind
   * of telling the user to engage in work immediately after the break since the clock
   * is ticking.
   */
  void countdown_pause_if_idle_after_break() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();

    // The remaining time is correct
    int smallEvery = deps.preferences->smallEvery->get();
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);

    // Countdown is paused if user is idle after break
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);

    deps.idleTimer->setIdle(false);

    // Countdown resumed
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 1);
  }
  // See `countdown_pause_if_idle_after_break`
  void countdown_resume_if_not_idle_after_break() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);

    deps.idleTimer->setIdle(true);
    deps.idleTimer->setIdle(false);

    app.advanceToBreakEnd();

    // Countdown resumed
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }
  // Default preference (treatInhibitorAsActivity == true) maps to InhibitorAware.
  void idle_mode_default_is_inhibitor_aware() {
    NiceMock<DummyApp> app(deps);
    QCOMPARE(deps.preferences->treatInhibitorAsActivity->get(), true);
    app.start();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
  }
  // Setting the preference to false before start maps to InputOnly.
  void idle_mode_false_pref_is_input_only() {
    deps.preferences->treatInhibitorAsActivity->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
  }
  // Changing the preference at runtime re-applies the mode live.
  void idle_mode_live_change() {
    NiceMock<DummyApp> app(deps);
    app.start();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
    deps.preferences->treatInhibitorAsActivity->set(false);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
    deps.preferences->treatInhibitorAsActivity->set(true);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
  }
  // During a break, idle must be measured with raw input (InputOnly) regardless of
  // the preference, so phase transitions and force-break escalation correctly detect
  // actual user presence instead of being masked by a background inhibitor.
  void idle_mode_during_break_is_input_only() {
    NiceMock<DummyApp> app(deps);
    app.start();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
  }
  // After a break ends, the preferred mode is restored when returning to normal.
  void idle_mode_restores_after_break() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isBreaking);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
  }
  // State entries apply the idle threshold and mode in one setIdleDetection() call
  // (backends that re-arm their watcher only re-create the request once), with the
  // right values for each state.
  void idle_settings_applied_together_on_state_entries() {
    NiceMock<DummyApp> app(deps);
    app.start();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
    QCOMPARE(deps.idleTimer->recordedMinIdleTime(),
             deps.preferences->pauseOnIdleFor->get() * 1000);

    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
    QCOMPARE(deps.idleTimer->recordedMinIdleTime(), 2000);

    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isBreaking);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
    QCOMPARE(deps.idleTimer->recordedMinIdleTime(),
             deps.preferences->pauseOnIdleFor->get() * 1000);
  }
  // Some backends (InhibitorProxyIdleTime over Wayland) emit idleStart
  // synchronously from setIdleDetection when a break enters while the user is idle
  // and an inhibitor had masked the pause. The phase does not exist yet during
  // enter(); the signal must be dropped and the initial phase picked from
  // idleTimer->isIdle() right after, instead of dereferencing a null phase.
  void idle_start_during_break_entry_is_handled_safely() {
    NiceMock<DummyApp> app(deps);
    app.start();
    deps.idleTimer->setEmitIdleStartOnDetection(true);
    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(app.trayData.isBreaking);
    // The synchronous signal set the idle state, so enter() chose the full-screen
    // phase from idleTimer->isIdle() and the break still completes normally.
    QVERIFY(deps.idleTimer->isIdle());
    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isBreaking);
  }
  // Force break also uses InputOnly — an inhibitor must not prevent force-break
  // escalation when the user is actually active.
  void idle_mode_during_force_break_is_input_only() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);
    // User stays "active" (not idle) so the break escalates to force break.
    app.advanceToForceBreakStart();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
    app.advanceToBreakEnd();
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
  }
  void paused_from_break_restores_normal_idle_policy() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.breakNow();
    QCOMPARE(app.currentState(), AppState::Break);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
    QCOMPARE(deps.idleTimer->recordedMinIdleTime(), 2000);
    QCOMPARE(deps.idleTimer->recordedWatchAccuracy(), 500);

    app.pauseByExternalControl();
    QCOMPARE(app.currentState(), AppState::Paused);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
    QCOMPARE(deps.idleTimer->recordedMinIdleTime(),
             deps.preferences->pauseOnIdleFor->get() * 1000);
    QCOMPARE(deps.idleTimer->recordedWatchAccuracy(), 5000);
  }
  void paused_from_post_break_idle_restores_normal_idle_policy() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.breakNow();
    app.advanceToForceBreakStart();
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);

    app.pauseByExternalControl();
    deps.idleTimer->setIdle(false);
    QCOMPARE(app.currentState(), AppState::Paused);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
    QCOMPARE(deps.idleTimer->recordedMinIdleTime(),
             deps.preferences->pauseOnIdleFor->get() * 1000);
    QCOMPARE(deps.idleTimer->recordedWatchAccuracy(), 5000);
  }
  void idle_mode_live_change_in_paused_state() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.pauseByExternalControl();
    QCOMPARE(app.currentState(), AppState::Paused);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);

    deps.preferences->treatInhibitorAsActivity->set(false);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InputOnly);
    deps.preferences->treatInhibitorAsActivity->set(true);
    QCOMPARE(deps.idleTimer->recordedMode(), IdleMode::InhibitorAware);
  }
  void long_post_break_idle_resets_cycle_data() {
    QTest::addColumn<bool>("autoCloseWindow");
    QTest::newRow("auto-close") << true;
    QTest::newRow("keep-window-open") << false;
  }
  void long_post_break_idle_resets_cycle() {
    QFETCH(bool, autoCloseWindow);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(autoCloseWindow);
    NiceMock<DummyApp> app(deps);
    app.start();

    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);

    app.breakNow();
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 2);

    app.advance(deps.preferences->resetCycleAfterPause->get() + 1);
    deps.idleTimer->setIdle(false);

    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
    QVERIFY(!app.trayData.pauseReasons);
  }
  void short_post_break_idle_does_not_reset_cycle_data() {
    QTest::addColumn<bool>("autoCloseWindow");
    QTest::newRow("auto-close") << true;
    QTest::newRow("keep-window-open") << false;
  }
  void short_post_break_idle_does_not_reset_cycle() {
    QFETCH(bool, autoCloseWindow);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(autoCloseWindow);
    NiceMock<DummyApp> app(deps);
    app.start();
    int threshold = deps.preferences->bigFor->get() - deps.preferences->smallFor->get();

    app.breakNow();
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    app.advance(threshold > 0 ? threshold - 1 : 0);
    deps.idleTimer->setIdle(false);

    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 2);
  }
  void post_break_idle_cycle_reset_uses_big_minus_small() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int threshold = deps.preferences->bigFor->get() - deps.preferences->smallFor->get();
    QVERIFY(threshold < deps.preferences->resetCycleAfterPause->get());

    app.breakNow();
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    app.advance(threshold + 1);
    deps.idleTimer->setIdle(false);

    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  void long_post_break_idle_undoes_postpone_shrink_data() {
    QTest::addColumn<bool>("autoCloseWindow");
    QTest::newRow("auto-close") << true;
    QTest::newRow("keep-window-open") << false;
  }
  void long_post_break_idle_undoes_postpone_shrink() {
    QFETCH(bool, autoCloseWindow);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(autoCloseWindow);
    NiceMock<DummyApp> app(deps);
    app.start();

    int smallEvery = deps.preferences->smallEvery->get();
    app.postpone(100);
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 100);

    app.advance(deps.preferences->resetCycleAfterPause->get() + 1);
    deps.idleTimer->setIdle(false);

    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);
  }
  void short_post_break_idle_keeps_postpone_shrink_data() {
    QTest::addColumn<bool>("autoCloseWindow");
    QTest::newRow("auto-close") << true;
    QTest::newRow("keep-window-open") << false;
  }
  void short_post_break_idle_keeps_postpone_shrink() {
    QFETCH(bool, autoCloseWindow);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(autoCloseWindow);
    NiceMock<DummyApp> app(deps);
    app.start();

    int smallEvery = deps.preferences->smallEvery->get();
    app.postpone(100);
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    app.advance(deps.preferences->resetCycleAfterPause->get() - 1);
    deps.idleTimer->setIdle(false);

    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 100);
  }
  void finalize_pending_post_break_emits_once() {
    deps.preferences->smallEvery->set(500);
    deps.preferences->smallFor->set(10);
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigAfter->set(3);
    deps.preferences->bigFor->set(30);
    deps.preferences->postponeShrinkNextPercent->set(50);
    deps.preferences->resetCycleAfterPause->set(600);

    NiceMock<DummyApp> app(deps);
    app.start();
    app.postpone(200);
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);

    // Past cycleResetThresholdSeconds (30 - 10 = 20), before resetCycleAfterPause.
    app.advance(25);

    QSignalSpy spy(&app, &AbstractApp::trayDataUpdated);
    deps.idleTimer->setIdle(false);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(app.currentState(), AppState::Normal);
    QCOMPARE(app.trayData.secondsToNextBreak, 400);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  // An active inhibitor at break end means the user is still using the machine;
  // resume normal scheduling instead of entering post-break idle.
  void inhibitor_at_break_end_resumes_instead_of_post_break_idle_data() {
    QTest::addColumn<bool>("autoCloseWindow");
    QTest::newRow("auto-close") << true;
    QTest::newRow("keep-window-open") << false;
  }
  void inhibitor_at_break_end_resumes_instead_of_post_break_idle() {
    QFETCH(bool, autoCloseWindow);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(autoCloseWindow);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    // User is idle (no real input) but an inhibitor is holding the display on.
    deps.idleTimer->setIdle(true);
    deps.idleTimer->setInhibited(true);
    app.advanceToBreakEnd();

    QCOMPARE(app.currentState(), AppState::Normal);
    QVERIFY(!app.trayData.pauseReasons);
  }
  // Without an inhibitor, an idle user still enters post-break idle.
  void no_inhibitor_idle_at_break_end_enters_post_break_idle() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    deps.idleTimer->setIdle(true);
    deps.idleTimer->setInhibited(false);
    app.advanceToBreakEnd();

    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(app.trayData.pauseReasons);
  }
  // Opting out of treatInhibitorAsActivity keeps the old pause-on-idle behavior.
  void inhibitor_ignored_when_pref_disabled() {
    deps.preferences->treatInhibitorAsActivity->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    deps.idleTimer->setIdle(true);
    deps.idleTimer->setInhibited(true);
    app.advanceToBreakEnd();

    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(app.trayData.pauseReasons);
  }
  void lock_screen_timer_running() {
    int autoScreenLockSeconds = 20;
    deps.preferences->autoScreenLock->set(autoScreenLockSeconds);

    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);

    EXPECT_CALL(app, doLockScreen()).Times(0);

    // Emitted by window manager when user is idle or force break
    app.advanceToForceBreakStart();

    QVERIFY(deps.screenLockTimer->isActive());
    QVERIFY(deps.screenLockTimer->isSingleShot());

    app.advanceToBreakEnd();

    EXPECT_CALL(app, doLockScreen()).Times(1);
    emit deps.screenLockTimer->timeout();

    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void lock_screen_timer_not_run_if_not_configured() {
    int autoScreenLockSeconds = 0;
    deps.preferences->autoScreenLock->set(autoScreenLockSeconds);

    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);

    EXPECT_CALL(app, doLockScreen()).Times(0);
    app.advanceToForceBreakStart();
    QVERIFY(!deps.screenLockTimer->isActive());
    app.advanceToBreakEnd();

    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void lock_screen_timer_not_running_if_not_idle() {
    int autoScreenLockSeconds = 20;
    deps.preferences->autoScreenLock->set(autoScreenLockSeconds);

    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);

    EXPECT_CALL(app, doLockScreen()).Times(0);
    // Emitted by window manager when user is idle or force break
    app.advanceToForceBreakStart();
    QVERIFY(deps.screenLockTimer->isActive());
    // User is idle during break
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    app.advance(1);
    QVERIFY(deps.screenLockTimer->isActive());
    // But is not idle immediately after break
    deps.idleTimer->setIdle(false);
    QVERIFY(!deps.screenLockTimer->isActive());
    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void lock_screen_timer_stays_active_in_post_break_idle() {
    deps.preferences->autoScreenLock->set(120);
    deps.preferences->smallFor->set(20);

    NiceMock<DummyApp> app(deps);
    app.start();
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToForceBreakStart();
    QVERIFY(deps.screenLockTimer->isActive());

    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(deps.screenLockTimer->isActive());

    EXPECT_CALL(app, doLockScreen()).Times(1);
    emit deps.screenLockTimer->timeout();
    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void lock_screen_timer_stopped_when_break_interrupted() {
    deps.preferences->autoScreenLock->set(20);

    // Postpone
    {
      NiceMock<DummyApp> app(deps);
      app.start();
      app.breakNow();
      app.advanceToForceBreakStart();
      QVERIFY(deps.screenLockTimer->isActive());
      app.postpone(60);
      QCOMPARE(app.currentState(), AppState::Normal);
      QVERIFY(!deps.screenLockTimer->isActive());
    }
    // Start meeting
    {
      NiceMock<DummyApp> app(deps);
      app.start();
      app.breakNow();
      app.advanceToForceBreakStart();
      QVERIFY(deps.screenLockTimer->isActive());
      app.startMeeting(600, "standup");
      QCOMPARE(app.currentState(), AppState::Meeting);
      QVERIFY(!deps.screenLockTimer->isActive());
    }
    // External pause
    {
      NiceMock<DummyApp> app(deps);
      app.start();
      app.breakNow();
      app.advanceToForceBreakStart();
      QVERIFY(deps.screenLockTimer->isActive());
      app.pauseByExternalControl();
      QCOMPARE(app.currentState(), AppState::Paused);
      QVERIFY(!deps.screenLockTimer->isActive());
    }
  }
  // The break window's pause-media button is routed up to the app, mirroring the
  // lock-screen button.
  void pause_media_request_reaches_app() {
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(app, doPauseMedia()).Times(1);
    emit deps.breakWindows->pauseMediaRequested();
    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void max_force_break_exits_enforced() {
    deps.preferences->maxForceBreakExits->set(2);
    NiceMock<DummyApp> app(deps);
    app.start();
    app.breakNow();

    const AbstractBreakWindows::Buttons withExit =
        AbstractBreakWindows::Button::ExitForceBreak |
        AbstractBreakWindows::Button::LockScreen |
        AbstractBreakWindows::Button::PauseMedia;
    const AbstractBreakWindows::Buttons withoutExit =
        AbstractBreakWindows::Button::LockScreen |
        AbstractBreakWindows::Button::PauseMedia;

    for (int i = 0; i < 2; ++i) {
      EXPECT_CALL(*deps.breakWindows, showButtons(withExit, true)).Times(1);
      app.advanceToForceBreakStart();
      QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

      EXPECT_CALL(*deps.breakWindows, showFlashPrompt()).Times(1);
      emit deps.breakWindows->exitForceBreakRequested();
      QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    }

    EXPECT_CALL(*deps.breakWindows, showButtons(withoutExit, true)).Times(1);
    app.advanceToForceBreakStart();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    EXPECT_CALL(*deps.breakWindows, showFlashPrompt()).Times(0);
    emit deps.breakWindows->exitForceBreakRequested();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QCOMPARE(app.currentState(), AppState::Break);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::Normal);
  }
  void postpone_time() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.postpone(100);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak + 100);

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToForceBreakStart();
    app.advance(deps.preferences->smallFor->get() + 1);
    // Break time is extended
    QVERIFY(app.trayData.isBreaking);

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    // Next work session is shortened
    QCOMPARE(app.trayData.secondsToNextBreak,
             deps.preferences->smallEvery->get() - 100);
  }
  // We disallow postponing twice in the same work session
  void cannot_postpone_twice() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.postpone(100);
    app.postpone(100);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak + 100);
  }
  // We allow postponing across different work sessions
  void postpone_again_after_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.postpone(100);

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 100);
    app.postpone(300);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak + 200);
  }
  void early_break_clears_effective_postpone() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(100);
    QVERIFY(app.trayData.isPostponing);

    app.breakNow();

    QVERIFY(app.trayData.isBreaking);
    QVERIFY(!app.trayData.isPostponing);
  }
  void postpone_after_early_break_sets_postponing() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(100);
    app.breakNow();
    QVERIFY(app.trayData.isBreaking);
    QVERIFY(!app.trayData.isPostponing);

    QCOMPARE(app.postpone(100), CommandError::None);
    QVERIFY(app.trayData.isPostponing);
    QCOMPARE(app.postpone(100), CommandError::AlreadyPostponing);

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.secondsToNextBreak,
             deps.preferences->smallEvery->get() - 100);
  }
  // During the pause, the count down should not change, and state should be reflected
  void pause_break_on_idle() {
    NiceMock<DummyApp> app(deps);
    app.start();

    deps.idleTimer->setIdle(true);
    QCOMPARE(app.trayData.pauseReasons, PauseReason::Idle);
    // Countdown stopped
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    deps.idleTimer->setIdle(false);
    QVERIFY(!app.trayData.pauseReasons);
    // Countdown resumed
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }
  // Similar to `pause_break_on_idle`, but for other reasons
  void pause_break_on_request_data() {
    QTest::addColumn<PauseReason>("reason");
    QTest::newRow("battery") << PauseReason::OnBattery;
    QTest::newRow("program") << PauseReason::AppOpen;
  };
  void pause_break_on_request() {
    deps.preferences->pauseOnBattery->set(true);
    NiceMock<DummyApp> app(deps);
    app.start();

    QFETCH(PauseReason, reason);
    emit deps.systemMonitor->pauseRequested(reason);
    QCOMPARE(app.trayData.pauseReasons, reason);
    // Countdown stopped
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    emit deps.systemMonitor->resumeRequested(reason);
    QVERIFY(!app.trayData.pauseReasons);
    // Countdown resumed
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }
  // A program-monitor pause (e.g. a meeting app running) must be honored even
  // while a break is postponed. Otherwise the postponed break fires mid-meeting.
  void pause_request_honored_during_postpone() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(120);
    QVERIFY(app.trayData.isPostponing);

    emit deps.systemMonitor->pauseRequested(PauseReason::AppOpen);
    QCOMPARE(app.trayData.pauseReasons, PauseReason::AppOpen);
    // Countdown frozen while paused: the postponed break must not fire.
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(secondsToNextBreak + 10);
    QVERIFY(!app.trayData.isBreaking);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    // Once the meeting app closes, the countdown resumes and the postponed break
    // fires.
    emit deps.systemMonitor->resumeRequested(PauseReason::AppOpen);
    QVERIFY(!app.trayData.pauseReasons);
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }

  // Postpone keeps its promise: a transient idle right after postponing must
  // not swallow the postponed break (breaks still fire on schedule).
  void idle_ignored_during_postpone() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(120);
    QVERIFY(app.trayData.isPostponing);

    deps.idleTimer->setIdle(true);
    // Idle pause is suppressed during postpone
    QCOMPARE(app.trayData.pauseReasons.toInt(), 0);
    // Countdown keeps running and the postponed break fires
    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(app.trayData.isBreaking);
  }

  // A pause that runs past the end of the would-be (postponed) break fulfills the
  // postpone: the break is considered taken, the postpone is discarded, and the
  // countdown restarts fresh.
  void long_pause_during_postpone_voids_postpone() {
    deps.preferences->pauseOnBattery->set(true);
    deps.preferences->smallEvery->set(100);
    deps.preferences->smallFor->set(10);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(50);  // countdown 150
    QVERIFY(app.trayData.isPostponing);

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    app.advance(200);  // pause covers the break ending at 150 + 10
    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);

    QVERIFY(!app.trayData.isPostponing);
    QCOMPARE(app.trayData.secondsToNextBreak, 100);
  }
  // ...and the postponed break's penalties (extended break, shrunk next session)
  // must not apply to the next cycle.
  void long_pause_during_postpone_clears_penalties() {
    deps.preferences->pauseOnBattery->set(true);
    deps.preferences->smallEvery->set(100);
    deps.preferences->smallFor->set(10);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(50);
    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    app.advance(200);
    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);
    QCOMPARE(app.trayData.secondsToNextBreak, 100);

    // Next break completes with a full session: no shrink from the discarded postpone
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.secondsToNextBreak, 100);
  }
  // A short pause that does not cover the postponed break keeps the postpone intact.
  void short_pause_during_postpone_keeps_postpone() {
    deps.preferences->pauseOnBattery->set(true);
    deps.preferences->smallEvery->set(100);
    deps.preferences->smallFor->set(10);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(50);  // countdown 150
    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    app.advance(100);  // 100 < 150 + 10: break not covered
    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);

    QVERIFY(app.trayData.isPostponing);
    QCOMPARE(app.trayData.secondsToNextBreak, 150);
  }
  // A long sleep during postpone has the same effect as a long pause: the postpone
  // is discarded and the countdown restarts fresh.
  void long_sleep_during_postpone_voids_postpone() {
    deps.preferences->smallEvery->set(100);
    deps.preferences->smallFor->set(10);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(50);                          // countdown 150
    emit deps.systemMonitor->sleepEnded(200);  // covers the break ending at 160

    QVERIFY(!app.trayData.isPostponing);
    QCOMPARE(app.trayData.secondsToNextBreak, 100);
  }

  // If paused for a long time, we consider the user has taken a break and reset timer.
  void reset_countdown_after_pause() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    app.advance(100);

    int smallBreaksBeforeBigBreak = app.trayData.smallBreaksBeforeBigBreak;
    deps.idleTimer->setIdle(true);
    app.advance(deps.preferences->resetAfterPause->get() + 1);
    deps.idleTimer->setIdle(false);

    int smallEvery = deps.preferences->smallEvery->get();
    // Countdown resumed and the time has been reset
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 1);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, smallBreaksBeforeBigBreak);

    // Subsequent short idles should not be affected
    deps.idleTimer->setIdle(true);
    app.advance(1);
    deps.idleTimer->setIdle(false);
    // Since the time ellapsed is in paused state, the time should not change
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 1);
  }
  // If paused for even longer, we also reset the break cycle
  void reset_cycle_after_pause() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(100);
    deps.idleTimer->setIdle(true);
    app.advance(deps.preferences->resetCycleAfterPause->get() + 1);
    deps.idleTimer->setIdle(false);

    int smallEvery = deps.preferences->smallEvery->get();
    // Countdown resumed and the time has been reset
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery - 1);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  /* If the time when the pause starts is close to the next break, and the pause is
  not
   * long enough to reset the break countdown, the break will start very soon after
   the
   * pause ends. Having a break right after coming back from other things can be
   * annoying. Therefore, we consider the case where there were no pauses. If the
   break
   * happens and finishes before the user comes back, we just consider the break
   has
   * ended and starts the next cycle.
   */
  void avoid_immediate_break_after_pause() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int smallEvery = deps.preferences->smallEvery->get();
    app.advance(smallEvery - 30);
    deps.idleTimer->setIdle(true);
    // Enough time paused
    app.advance(30 + deps.preferences->smallFor->get() + 10);
    deps.idleTimer->setIdle(false);
    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);
  }
  /* Similar to the previous `avoid_immediate_break_after_pause`, but if the pause
  is so
   * short that we should not consider that the user has taken the break, we will
   not
   * reset the break cycle.
   */
  void do_not_avoid_immediate_break_after_pause_too_short() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int smallEvery = deps.preferences->smallEvery->get();
    app.advance(smallEvery - 30);
    deps.idleTimer->setIdle(true);
    // Not enough time paused
    app.advance(30 + deps.preferences->smallFor->get() - 10);
    deps.idleTimer->setIdle(false);
    QCOMPARE(app.trayData.secondsToNextBreak, 30);
  }
  /* During a big break, if the user is not ready for a big break, he/she can choose to
   * take a small break instead for now, and the next break is still a big break.
   * Technically, this will close the current big break windows and create new small
   * break windows.
   */
  void take_small_break_instead() {
    deps.preferences->pauseOnBattery->set(true);
    NiceMock<DummyApp> app(deps);
    app.start();

    // Verify we successfully triggered a big break
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Big)))
        .Times(1);
    app.bigBreakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    // Triggering small break instead is deleting previous windows and creating new ones
    QSignalSpy stateSpy(&app, &AbstractApp::appStateChanged);
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    app.smallBreakInstead();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QCOMPARE(stateSpy.count(), 1);
    // We are still in breaking mode. Verify the break has not magically ended.
    QVERIFY(app.trayData.isBreaking);

    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isBreaking);
    // The next break is a big break
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
  }
  // User should be able to postpone the break while its happening
  void postpone_while_break() {
    deps.preferences->pauseOnBattery->set(true);
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    app.postpone(100);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QCOMPARE(app.trayData.secondsToNextBreak, 100);
  }
  // We should end the break if the pause happens during the break
  void pause_while_break() {
    deps.preferences->pauseOnBattery->set(true);
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  // Ignore pauses caused by idles during the break
  void idle_while_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(0);
    deps.idleTimer->setIdle(true);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(app.trayData.secondsToNextBreak, 0);
  }
  // If the system went asleep during the break, after awaken, the break windows should
  // be closed.
  void sleep_end_while_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    emit deps.systemMonitor->sleepEnded(1);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(!app.trayData.isBreaking);
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
  }
  void short_sleep_does_nothing() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(1);
    emit deps.systemMonitor->sleepEnded(1);

    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get() - 1);
  }
  void long_sleep_resets_cycle() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(1);
    emit deps.systemMonitor->sleepEnded(deps.preferences->resetCycleAfterPause->get() +
                                        1);

    // Long sleep should reset both countdown and cycle
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  // Meeting mode: break countdown frozen during meeting
  void meeting_freezes_break_countdown() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.startMeeting(3600, "standup");
    QVERIFY(app.trayData.isInMeeting);

    app.advance(10);
    // Break countdown should not change
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);
  }
  // Meeting countdown ticks and shows end prompt at 60s remaining
  void meeting_countdown_ticks() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(65, "standup");
    QCOMPARE(app.trayData.meetingSecondsRemaining, 65);

    app.advance(3);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 62);

    // No prompt yet (remaining > 60)
    EXPECT_CALL(*deps.meetingPrompt, showEndPrompt()).Times(0);
    app.advance(1);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.meetingPrompt));

    // Prompt appears when remaining <= 60
    EXPECT_CALL(*deps.meetingPrompt, showEndPrompt()).Times(1);
    app.advance(1);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.meetingPrompt));
    QCOMPARE(app.trayData.meetingSecondsRemaining, 60);
    QVERIFY(app.trayData.isInMeeting);
  }
  // Meeting auto-exits to normal when time runs out
  void meeting_prompt_timeout() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(5, "standup");
    app.advance(4);  // remaining = 1, prompt showing
    QVERIFY(app.trayData.isInMeeting);

    app.advance(1);  // remaining = 0, auto-exit to normal
    QVERIFY(!app.trayData.isInMeeting);
    QVERIFY(!app.trayData.isBreaking);
    QCOMPARE(app.currentState(), AppState::Normal);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);  // next break is big
  }
  // Idle during meeting stays in Normal
  void meeting_blocks_idle_pause() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(3600, "standup");
    deps.idleTimer->setIdle(true);

    QCOMPARE(app.currentState(), AppState::Meeting);
    QVERIFY(!app.trayData.pauseReasons);
  }
  // System pause during meeting stays in Meeting and leaves no stale pause reasons
  void meeting_blocks_system_pause() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(3600, "standup");
    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);

    QCOMPARE(app.currentState(), AppState::Meeting);
    QVERIFY(!app.trayData.pauseReasons);

    app.endMeetingBreakLater(300);
    QCOMPARE(app.currentState(), AppState::Normal);
    QVERIFY(!app.trayData.pauseReasons);
  }
  // endMeetingBreakLater sets 5min countdown and big break
  void meeting_end_break_soon() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(5, "standup");
    app.advance(4);  // remaining = 1, prompt showing
    app.endMeetingBreakLater(300);

    QVERIFY(!app.trayData.isInMeeting);
    QCOMPARE(app.trayData.secondsToNextBreak, 300);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);  // next is big
  }
  // endMeetingBreakNow triggers immediate big break
  void meeting_end_break_now() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(5, "standup");
    app.advance(4);  // remaining = 1, prompt showing
    app.endMeetingBreakNow();

    QVERIFY(!app.trayData.isInMeeting);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);  // big break
  }
  // Extend meeting during prompt closes prompt and resets
  void meeting_extend() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(5, "standup");
    app.advance(4);  // remaining = 1, prompt showing

    EXPECT_CALL(*deps.meetingPrompt, closeEndPrompt()).Times(1);
    app.extendMeeting(1800);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.meetingPrompt));
    QCOMPARE(app.trayData.meetingSecondsRemaining, 1801);  // 1 + 1800
    QVERIFY(app.trayData.isInMeeting);
  }
  // Sleep during meeting adjusts countdown
  void sleep_during_meeting_adjusts() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(3600, "standup");
    emit deps.systemMonitor->sleepEnded(600);

    QCOMPARE(app.trayData.meetingSecondsRemaining, 3000);
    QVERIFY(app.trayData.isInMeeting);
  }
  // Sleep past meeting end resets cycle
  void sleep_past_meeting_resets_cycle() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(600, "standup");
    emit deps.systemMonitor->sleepEnded(1200);

    QVERIFY(!app.trayData.isInMeeting);
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  // Short sleep during prompt phase subtracts from remaining
  void sleep_during_awaiting_short() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(30, "standup");
    app.advance(1);  // remaining = 29, prompt showing

    emit deps.systemMonitor->sleepEnded(10);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 19);  // 29 - 10
    QVERIFY(app.trayData.isInMeeting);
  }
  // Long sleep during prompt phase ends meeting
  void sleep_during_awaiting_long() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(30, "standup");
    app.advance(1);  // remaining = 29

    emit deps.systemMonitor->sleepEnded(29 + deps.preferences->bigFor->get());
    QVERIFY(!app.trayData.isInMeeting);
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
  }
  // When big breaks are disabled, all breaks should be small
  void big_break_disabled_all_breaks_small() {
    deps.preferences->bigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    int numberOfBreaks = deps.preferences->bigAfter->get();
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(numberOfBreaks);
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Big)))
        .Times(0);
    for (int j = 0; j < numberOfBreaks; j++) {
      app.advance(app.trayData.secondsToNextBreak);
      app.advanceToBreakEnd();
    }
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  // When big breaks are disabled, tray should not show big break info
  void big_break_disabled_tray_info() {
    deps.preferences->bigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    QVERIFY(!app.trayData.bigBreakEnabled);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, -1);
  }
  // When big breaks are disabled, bigBreakNow should trigger a small break
  void big_break_disabled_big_break_now() {
    deps.preferences->bigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.bigBreakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  // When big breaks are disabled, meeting end should not force a big break
  void big_break_disabled_meeting_end() {
    deps.preferences->bigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(5, "standup");
    app.advance(4);  // remaining = 1, prompt showing
    app.endMeetingBreakNow();

    QVERIFY(!app.trayData.isInMeeting);
    QVERIFY(app.trayData.isBreaking);
    // Should NOT be a big break since big breaks are disabled
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, -1);
  }
  void mid_break_big_break_setting_change_uses_started_type() {
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigAfter->set(3);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(true);
    deps.preferences->autoCloseWindowAfterBigBreak->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.bigBreakNow();
    QCOMPARE(app.currentState(), AppState::Break);

    // Change settings mid-break so currentBreakConfig()/breakType() report Small.
    deps.preferences->bigBreakEnabled->set(false);

    EXPECT_CALL(*deps.breakWindows, playExitSound(BreakType::Big, _)).Times(1);
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(0);

    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    deps.preferences->bigBreakEnabled->set(true);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  void exit_force_break_preserves_started_duration() {
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->smallFor->set(20);
    deps.preferences->bigFor->set(60);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.bigBreakNow();
    app.advanceToForceBreakStart();

    // Change settings mid-break so breakDuration() would return smallFor.
    deps.preferences->bigBreakEnabled->set(false);
    emit deps.breakWindows->exitForceBreakRequested();
    app.advanceToForceBreakStart();

    app.advance(deps.preferences->smallFor->get());
    QCOMPARE(app.currentState(), AppState::Break);

    app.advance(deps.preferences->bigFor->get() - deps.preferences->smallFor->get());
    QCOMPARE(app.currentState(), AppState::Normal);
  }
  // Meeting allowed during postpone, clears postpone data
  void meeting_allowed_during_postpone() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.postpone(100);
    QVERIFY(app.trayData.isPostponing);

    app.startMeeting(3600, "standup");
    QVERIFY(app.trayData.isInMeeting);
    QVERIFY(!app.trayData.isPostponing);

    // After meeting ends, no postpone penalties should apply
    app.advance(3600);
    QVERIFY(!app.trayData.isInMeeting);
    // Next break should use normal interval, no shrinkage from postpone
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
  }
  // Meeting during break exits break
  void meeting_during_break_exits_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    QVERIFY(app.trayData.isBreaking);

    app.startMeeting(3600, "standup");
    QVERIFY(app.trayData.isInMeeting);
    QVERIFY(!app.trayData.isBreaking);
  }
  // TrayData reflects meeting state
  void meeting_tray_data() {
    NiceMock<DummyApp> app(deps);
    app.start();

    QVERIFY(!app.trayData.isInMeeting);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 0);

    app.startMeeting(100, "standup");
    QVERIFY(app.trayData.isInMeeting);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 100);

    app.advance(50);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 50);
  }
  // Sleep end should not change the pause state
  void sleep_end_while_idle_paused() {
    NiceMock<DummyApp> app(deps);
    app.start();

    deps.idleTimer->setIdle(true);
    emit deps.systemMonitor->sleepEnded(30);

    // Should remain paused
    QCOMPARE(app.trayData.pauseReasons, PauseReason::Idle);
  }
  void sleep_end_while_normal_splits_span_in_db() {
    NiceMock<DummyApp> app(deps);
    app.start();

    QDateTime fakeStart = QDateTime::currentDateTimeUtc().addSecs(-7200);
    QString fakeStartStr = fakeStart.toUTC().toString(Qt::ISODate);

    app.closeCurrentSpan();
    app.openCurrentSpan("normal", {}, fakeStart);

    emit deps.systemMonitor->sleepEnded(3600);

    QSqlQuery normalQuery;
    normalQuery.prepare(
        "SELECT ended_at FROM spans WHERE type = 'normal' AND started_at = ?");
    normalQuery.addBindValue(fakeStartStr);
    QVERIFY(normalQuery.exec());
    QVERIFY(normalQuery.next());
    QString normalEndedAt = normalQuery.value(0).toString();
    QVERIFY(!normalEndedAt.isEmpty());

    QSqlQuery sleepQuery;
    QVERIFY(sleepQuery.exec(
        "SELECT started_at, ended_at FROM spans WHERE type = 'sleep' ORDER BY id DESC "
        "LIMIT 1"));
    QVERIFY(sleepQuery.next());
    QString sleepStartedAt = sleepQuery.value(0).toString();
    QString sleepEndedAt = sleepQuery.value(1).toString();

    QCOMPARE(normalEndedAt, sleepStartedAt);
    QVERIFY(!sleepEndedAt.isEmpty());

    QSqlQuery openNormalQuery;
    QVERIFY(openNormalQuery.exec(
        "SELECT COUNT(*) FROM spans WHERE type = 'normal' AND ended_at IS NULL"));
    QVERIFY(openNormalQuery.next());
    QCOMPARE(openNormalQuery.value(0).toInt(), 1);
  }
  void sleep_end_while_normal_omits_slept_time_from_usage_stats() {
    NiceMock<DummyApp> app(deps);
    app.start();

    QDateTime now = QDateTime::currentDateTimeUtc();
    QDateTime fakeStart = now.addSecs(-7200);

    app.closeCurrentSpan();
    app.openCurrentSpan("normal", {}, fakeStart);

    emit deps.systemMonitor->sleepEnded(3600);

    QDate from = fakeStart.toLocalTime().date();
    QDate to = now.toLocalTime().date();
    int trackedSeconds = sumTrackedSeconds(deps.db, from, to);

    QVERIFY2(trackedSeconds >= 3500, "tracked time should keep the pre-sleep hour");
    QVERIFY2(trackedSeconds < 5400, "tracked time should not include the slept hour");
  }
  void sleep_during_post_break_idle_counts_as_inactivity() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int smallEvery = deps.preferences->smallEvery->get();
    app.postpone(100);
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();

    emit deps.systemMonitor->sleepEnded(deps.preferences->resetCycleAfterPause->get() +
                                        1);
    deps.idleTimer->setIdle(false);

    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  void sleep_end_while_paused_reopens_span_without_sleep_reason() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    emit deps.systemMonitor->pauseRequested(PauseReason::AppOpen);
    emit deps.systemMonitor->sleepEnded(60);

    QCOMPARE(app.trayData.pauseReasons,
             PauseReasons(PauseReason::OnBattery | PauseReason::AppOpen));

    QSqlQuery sleepQuery;
    QVERIFY(sleepQuery.exec(
        "SELECT started_at FROM spans WHERE type = 'sleep' ORDER BY id DESC LIMIT 1"));
    QVERIFY(sleepQuery.next());
    QString sleepStart = sleepQuery.value(0).toString();

    QSqlQuery pausedQuery;
    QVERIFY(pausedQuery.exec(
        "SELECT ended_at, data FROM spans WHERE type = 'paused' ORDER BY id"));
    QVERIFY(pausedQuery.next());
    QCOMPARE(pausedQuery.value(0).toString(), sleepStart);
    QJsonArray preReasons = QJsonDocument::fromJson(pausedQuery.value(1).toByteArray())
                                .object()["reasons"]
                                .toArray();
    QVERIFY(preReasons.contains("on-battery"));
    QVERIFY(preReasons.contains("app-open"));

    QVERIFY(pausedQuery.next());
    QVERIFY(pausedQuery.value(0).isNull());
    QJsonArray postReasons = QJsonDocument::fromJson(pausedQuery.value(1).toByteArray())
                                 .object()["reasons"]
                                 .toArray();
    QVERIFY(postReasons.contains("on-battery"));
    QVERIFY(postReasons.contains("app-open"));
    QVERIFY(!postReasons.contains("sleep"));
    QVERIFY(!pausedQuery.next());

    EXPECT_CALL(app, doRunHook(QString("pause-end"),
                               QMap<QString, QString>{{"SANE_BREAK_PAUSE_REASONS",
                                                       "on-battery,app-open"}}))
        .Times(1);
    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);
    emit deps.systemMonitor->resumeRequested(PauseReason::AppOpen);
    QVERIFY(Mock::VerifyAndClearExpectations(&app));

    QSqlQuery openPausedQuery;
    QVERIFY(openPausedQuery.exec(
        "SELECT COUNT(*) FROM spans WHERE type = 'paused' AND ended_at IS NULL"));
    QVERIFY(openPausedQuery.next());
    QCOMPARE(openPausedQuery.value(0).toInt(), 0);
  }
  void sleep_end_while_normal_avoids_paused_span_and_hooks() {
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(app, doRunHook(QString("pause-start"), _)).Times(0);
    EXPECT_CALL(app, doRunHook(QString("pause-end"), _)).Times(0);
    emit deps.systemMonitor->sleepEnded(60);
    QVERIFY(Mock::VerifyAndClearExpectations(&app));

    QSqlQuery pausedCount;
    QVERIFY(pausedCount.exec("SELECT COUNT(*) FROM spans WHERE type = 'paused'"));
    QVERIFY(pausedCount.next());
    QCOMPARE(pausedCount.value(0).toInt(), 0);

    QSqlQuery openNormalCount;
    QVERIFY(openNormalCount.exec(
        "SELECT COUNT(*) FROM spans WHERE type = 'normal' AND ended_at IS NULL"));
    QVERIFY(openNormalCount.next());
    QCOMPARE(openNormalCount.value(0).toInt(), 1);
  }
  void
  sleep_end_while_break_prompt_closes_flash_at_sleep_start_and_avoids_pause_hooks() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    EXPECT_CALL(app, doRunHook(QString("break-end"), _)).Times(1);
    EXPECT_CALL(app, doRunHook(QString("pause-start"), _)).Times(0);
    EXPECT_CALL(app, doRunHook(QString("pause-end"), _)).Times(0);
    emit deps.systemMonitor->sleepEnded(3600);
    QVERIFY(Mock::VerifyAndClearExpectations(&app));

    QSqlQuery sleepQuery;
    QVERIFY(sleepQuery.exec(
        "SELECT started_at FROM spans WHERE type = 'sleep' ORDER BY id DESC LIMIT 1"));
    QVERIFY(sleepQuery.next());
    QString sleepStart = sleepQuery.value(0).toString();

    QSqlQuery flashQuery;
    QVERIFY(flashQuery.exec(
        "SELECT ended_at FROM spans WHERE type = 'flash' ORDER BY id DESC LIMIT 1"));
    QVERIFY(flashQuery.next());
    QCOMPARE(flashQuery.value(0).toString(), sleepStart);

    QSqlQuery breakQuery;
    QVERIFY(
        breakQuery.exec("SELECT ended_at, json_extract(data, '$.\"normal-exit\"') FROM "
                        "spans WHERE type = 'break' ORDER BY id DESC LIMIT 1"));
    QVERIFY(breakQuery.next());
    QCOMPARE(breakQuery.value(0).toString(), sleepStart);
    QCOMPARE(breakQuery.value(1).toInt(), 0);

    QSqlQuery pausedCount;
    QVERIFY(pausedCount.exec("SELECT COUNT(*) FROM spans WHERE type = 'paused'"));
    QVERIFY(pausedCount.next());
    QCOMPARE(pausedCount.value(0).toInt(), 0);

    QSqlQuery openNormalCount;
    QVERIFY(openNormalCount.exec(
        "SELECT COUNT(*) FROM spans WHERE type = 'normal' AND ended_at IS NULL"));
    QVERIFY(openNormalCount.next());
    QCOMPARE(openNormalCount.value(0).toInt(), 1);
  }
  // Multiple pause reasons should work
  void more_than_one_pause_reasons() {
    deps.preferences->pauseOnBattery->set(true);
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    QVERIFY(app.trayData.pauseReasons.testFlags(PauseReason::OnBattery));

    deps.idleTimer->setIdle(true);
    QVERIFY(app.trayData.pauseReasons.testFlags(PauseReason::Idle |
                                                PauseReason::OnBattery));
    // Countdown stopped
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    deps.idleTimer->setIdle(false);
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));

    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);
    QVERIFY(!app.trayData.pauseReasons);

    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
    QVERIFY(!app.trayData.pauseReasons);
  }
  void pause_spans_rotate_from_paused_to_away_and_back() {
    deps.preferences->pauseOnBattery->set(true);
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    deps.idleTimer->setIdle(true);
    deps.idleTimer->setIdle(false);
    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);

    QSqlQuery query;
    QVERIFY(query.exec(R"(
      SELECT type,
             json_extract(data, '$.reasons[0]'),
             json_extract(data, '$.reasons[1]')
      FROM spans
      WHERE type IN ('paused', 'away')
      ORDER BY id
    )"));

    QVERIFY(query.next());
    QCOMPARE(query.value(0).toString(), QString("paused"));
    QCOMPARE(query.value(1).toString(), QString("idle"));
    QCOMPARE(query.value(2).toString(), QString("on-battery"));

    QVERIFY(query.next());
    QCOMPARE(query.value(0).toString(), QString("away"));
    QCOMPARE(query.value(1).toString(), QString("idle"));
    QCOMPARE(query.value(2).toString(), QString("on-battery"));

    QVERIFY(query.next());
    QCOMPARE(query.value(0).toString(), QString("paused"));
    QCOMPARE(query.value(1).toString(), QString("on-battery"));
    QVERIFY(!query.value(2).isValid() || query.value(2).toString().isEmpty());

    QVERIFY(!query.next());
  }
  /* We disallow pausing duing postponing because:
   * 1. this will almost not happen, so we can simplify things.
   * 2. if this happens, postponing should mean continuous working.
   */
  void no_pause_during_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int smallEvery = deps.preferences->smallEvery->get();
    app.postpone(1000);

    deps.idleTimer->setIdle(true);
    app.advance(10);
    deps.idleTimer->setIdle(false);
    app.advance(1);

    QCOMPARE(app.trayData.secondsToNextBreak, smallEvery + 989);
  }
  // End meeting early with immediate break
  void meeting_end_early_break_now() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(3600, "standup");
    app.advance(600);  // 10 minutes in
    QVERIFY(app.trayData.isInMeeting);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 3000);

    app.endMeetingBreakNow();
    QVERIFY(!app.trayData.isInMeeting);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);  // big break
  }
  // Focus mode entry break forces full-screen (flashFor=0)
  void focus_mode_entry_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    // Set focus schedule
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.startFocus(4, "deep work");
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(app.trayData.isBreaking);
    QVERIFY(app.trayData.isFocusMode);

    // Entry break should be force break immediately (flashFor=0),
    // so full screen should show without any ticks
    EXPECT_CALL(*deps.breakWindows, showFullScreen()).Times(1);
    app.advance(1);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  // Each break decrements cycles and uses effective schedule
  void focus_mode_cycles_decrement() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startFocus(3, "deep work");
    QVERIFY(app.trayData.isFocusMode);
    QCOMPARE(app.trayData.focusCyclesRemaining, 3);

    // Finish entry break — entry break does not decrement cycles
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.focusCyclesRemaining, 3);
    // Uses focus schedule (600s not default 1200s)
    QCOMPARE(app.trayData.secondsToNextBreak, 600);
  }
  // Focus deactivates when cycles reach 0, normal schedule resumes
  void focus_mode_exit_on_last_break() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startFocus(2, "deep work");
    // Entry break — does not decrement cycles
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.focusCyclesRemaining, 2);
    QVERIFY(app.trayData.isFocusMode);

    // First real break
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.focusCyclesRemaining, 1);
    QVERIFY(app.trayData.isFocusMode);

    // Second real break
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    // Focus mode should now be deactivated
    QVERIFY(!app.trayData.isFocusMode);
    // Normal schedule resumes
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
  }
  void focus_end_short_post_break_idle_preserves_normal_cycle() {
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigAfter->set(3);
    deps.preferences->focusBigBreakEnabled->set(false);
    deps.preferences->focusSmallFor->set(20);
    deps.preferences->focusBigFor->set(20);
    deps.preferences->resetCycleAfterPause->set(300);
    NiceMock<DummyApp> app(deps);
    app.start();

    // Complete 1 normal small break so normal smallBreaksBeforeBigBreak is 1.
    app.breakNow();
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 1);

    // Run 1 focus cycle and finish the final break while idle.
    app.startFocus(1, "deep work");
    app.advanceToBreakEnd();
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(!app.trayData.isFocusMode);

    // Short idle (< resetCycleAfterPause) must not reset the normal cycle.
    app.advance(10);
    deps.idleTimer->setIdle(false);
    QCOMPARE(app.currentState(), AppState::Normal);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 1);
  }
  void focus_end_long_post_break_idle_resets_normal_cycle() {
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigAfter->set(3);
    deps.preferences->focusBigBreakEnabled->set(false);
    deps.preferences->focusSmallFor->set(20);
    deps.preferences->focusBigFor->set(20);
    deps.preferences->resetCycleAfterPause->set(300);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 1);

    app.startFocus(1, "deep work");
    app.advanceToBreakEnd();
    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(!app.trayData.isFocusMode);

    app.advance(deps.preferences->resetCycleAfterPause->get() + 1);
    deps.idleTimer->setIdle(false);
    QCOMPARE(app.currentState(), AppState::Normal);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 2);
  }
  // EndFocus sets cycles=1, triggers break, exits focus
  void focus_mode_early_exit() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startFocus(4, "deep work");
    // Entry break does not decrement
    app.advanceToBreakEnd();
    QVERIFY(app.trayData.isFocusMode);
    QCOMPARE(app.trayData.focusCyclesRemaining, 4);

    // End focus early
    app.endFocus();
    QVERIFY(app.trayData.isBreaking);
    // Finish the exit break
    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isFocusMode);
    QCOMPARE(app.trayData.secondsToNextBreak, deps.preferences->smallEvery->get());
  }
  // Postpone prevented during focus
  void focus_mode_no_postpone() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startFocus(3, "deep work");
    app.advanceToBreakEnd();
    int secondsToNextBreak = app.trayData.secondsToNextBreak;

    app.postpone(100);
    // Postpone should be prevented
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);
  }
  // Starting meeting clears focus
  void focus_mode_meeting_ends_focus() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startFocus(3, "deep work");
    app.advanceToBreakEnd();
    QVERIFY(app.trayData.isFocusMode);

    app.startMeeting(3600, "standup");
    QVERIFY(!app.trayData.isFocusMode);
    QVERIFY(app.trayData.isInMeeting);
  }
  // Focus keeps a separate cycle; normal-cycle progress resumes unchanged after focus
  void focus_mode_shared_cycle() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    // Start at cycle 1 with bigAfter=3, so 2 small breaks before big
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);

    app.startFocus(2, "deep work");
    // Entry break advances focus cycle, not normal cycle
    app.advanceToBreakEnd();
    // First real focus break (cycle decrement: 2→1)
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QVERIFY(app.trayData.isFocusMode);
    // Second real focus break (cycle decrement: 1→0)
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    // Focus ended, back to normal schedule
    QVERIFY(!app.trayData.isFocusMode);
    // Normal cycle progress resumes where it was before focus started.
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  void focus_mode_big_break_cycle_is_independent() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(true);
    deps.preferences->focusBigAfter->set(2);
    deps.preferences->focusBigFor->set(20);
    NiceMock<DummyApp> app(deps);
    app.start();

    int normalSmallBreaksBeforeBig = app.trayData.smallBreaksBeforeBigBreak;

    EXPECT_CALL(*deps.breakWindows,
                create(AllOf(Field(&BreakWindowData::type, BreakType::Small),
                             Field(&BreakWindowData::totalSeconds, 10))))
        .Times(1);
    app.startFocus(1, "deep work");
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    app.advanceToBreakEnd();

    // Focus entry break advances the focus-only cycle, so the next focus break is big.
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);

    EXPECT_CALL(*deps.breakWindows,
                create(AllOf(Field(&BreakWindowData::type, BreakType::Big),
                             Field(&BreakWindowData::totalSeconds, 20))))
        .Times(1);
    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    app.advanceToBreakEnd();

    QVERIFY(!app.trayData.isFocusMode);
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, normalSmallBreaksBeforeBig);
  }
  void reducing_big_after_keeps_completed_small_break_progress() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 1);

    deps.preferences->bigAfter->set(2);

    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 0);
  }
  void increasing_big_after_keeps_completed_small_break_progress() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 1);

    deps.preferences->bigAfter->set(4);

    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 2);
  }
  // Tray data reflects focus state
  void focus_mode_tray_info() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    QVERIFY(!app.trayData.isFocusMode);
    QCOMPARE(app.trayData.focusCyclesRemaining, 0);
    QCOMPARE(app.trayData.focusTotalCycles, 0);

    app.startFocus(4, "deep work");
    QVERIFY(app.trayData.isFocusMode);
    QCOMPARE(app.trayData.focusCyclesRemaining, 4);
    QCOMPARE(app.trayData.focusTotalCycles, 4);

    // Entry break does not decrement cycles
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.focusCyclesRemaining, 4);
    QCOMPARE(app.trayData.focusTotalCycles, 4);
  }
  // Focus during break restarts break with focus duration
  void focus_during_break_restarts_with_focus_duration() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    // Start a normal break
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(app.trayData.isBreaking);

    // Enter focus mode during the break — break should restart
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    EXPECT_CALL(*deps.breakWindows,
                create(AllOf(Field(&BreakWindowData::type, BreakType::Small),
                             Field(&BreakWindowData::totalSeconds, 10))))
        .Times(1);
    app.startFocus(3, "deep work");
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(app.trayData.isBreaking);
    QVERIFY(app.trayData.isFocusMode);

    // Should behave like focus entry break: immediate full-screen (flashFor=0)
    EXPECT_CALL(*deps.breakWindows, showFullScreen()).Times(1);
    app.advance(1);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
  }
  // Focus during break after postpone should work and clear postpone data
  void focus_during_break_after_postpone() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    // Postpone and let break come naturally
    app.postpone(100);
    QVERIFY(app.trayData.isPostponing);
    app.advance(app.trayData.secondsToNextBreak);
    QVERIFY(app.trayData.isBreaking);

    // Enter focus during this break-after-postpone
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    EXPECT_CALL(*deps.breakWindows,
                create(AllOf(Field(&BreakWindowData::type, BreakType::Small),
                             Field(&BreakWindowData::totalSeconds, 10))))
        .Times(1);
    app.startFocus(3, "deep work");
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(app.trayData.isFocusMode);
    QVERIFY(!app.trayData.isPostponing);

    // Finish focus entry break (no cycle decrement), next session should not have
    // postpone penalties
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.secondsToNextBreak, 600);
  }
  // Unknown monitor triggers pause via system monitor
  void unknown_monitor_pauses() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::UnknownMonitor);
    QCOMPARE(app.trayData.pauseReasons, PauseReason::UnknownMonitor);
    // Countdown stopped
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    emit deps.systemMonitor->resumeRequested(PauseReason::UnknownMonitor);
    QVERIFY(!app.trayData.pauseReasons);
    // Countdown resumed
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }
  // Unknown monitor during break should exit break (non-idle pause)
  void unknown_monitor_during_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    emit deps.systemMonitor->pauseRequested(PauseReason::UnknownMonitor);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(!app.trayData.isBreaking);
  }
  // Screen lock pauses the schedule like the other environment-based pauses
  void screen_lock_pauses() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::ScreenLock);
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ScreenLock);
    // Countdown stopped
    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    emit deps.systemMonitor->resumeRequested(PauseReason::ScreenLock);
    QVERIFY(!app.trayData.pauseReasons);
    // Countdown resumed
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }
  // A lock is an absence pause, like idle, so it is recorded as away time rather than
  // generic paused time. Otherwise one physical absence lands in two buckets depending
  // on whether it happened to cross the idle threshold, and locked-screen time shows up
  // in the stats "Paused" column and on the timeline instead of being excluded.
  void screen_lock_pause_is_recorded_as_away() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::ScreenLock);
    emit deps.systemMonitor->resumeRequested(PauseReason::ScreenLock);

    QSqlQuery query;
    QVERIFY(query.exec(R"(
      SELECT type, json_extract(data, '$.reasons[0]')
      FROM spans
      WHERE type IN ('paused', 'away')
      ORDER BY id
    )"));

    QVERIFY(query.next());
    QCOMPARE(query.value(0).toString(), QString("away"));
    // Pins the id that the CLI JSON schema and the span data share.
    QCOMPARE(query.value(1).toString(), QString("screen-lock"));

    QVERIFY(!query.next());
  }
  // A lock is an absence pause, so - like idle - it must not interrupt a running
  // break, and it must not linger in the reason set afterwards: a leftover reason
  // would report "paused" in the tray and CLI while the countdown keeps running.
  void screen_lock_ignored_during_break() {
    NiceMock<DummyApp> app(deps);
    app.start();

    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    app.breakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    EXPECT_CALL(*deps.breakWindows, destroy()).Times(0);
    emit deps.systemMonitor->pauseRequested(PauseReason::ScreenLock);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(app.trayData.pauseReasons.toInt(), 0);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    // Unlocking after a break that was never paused stays a no-op
    emit deps.systemMonitor->resumeRequested(PauseReason::ScreenLock);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(app.trayData.pauseReasons.toInt(), 0);

    // The break then runs to its normal end with no stale pause left behind
    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isBreaking);
    QCOMPARE(app.trayData.pauseReasons.toInt(), 0);
  }
  // Extend meeting before it ends
  void meeting_extend_before_end() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startMeeting(600, "standup");
    app.advance(100);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 500);

    EXPECT_CALL(*deps.meetingPrompt, showEndPrompt()).Times(0);
    app.extendMeeting(900);  // +15 min
    QCOMPARE(app.trayData.meetingSecondsRemaining, 1400);
    QVERIFY(app.trayData.isInMeeting);
    QVERIFY(Mock::VerifyAndClearExpectations(deps.meetingPrompt));
  }
  // Re-entering break via smallBreakInstead creates a fresh state so a synchronous
  // idleStart from setIdleDetection() during enter() cannot touch the exited phase.
  void idle_start_during_break_reentry_is_handled_safely() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.bigBreakNow();
    QVERIFY(app.trayData.isBreaking);

    deps.idleTimer->setEmitIdleStartOnDetection(true);
    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    EXPECT_CALL(*deps.breakWindows,
                create(Field(&BreakWindowData::type, BreakType::Small)))
        .Times(1);
    EXPECT_CALL(*deps.breakWindows, showFullScreen()).Times(1);
    app.smallBreakInstead();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));
    QVERIFY(app.trayData.isBreaking);
  }
  // A non-idle pause arriving during PostBreakIdle is preserved when idle ends.
  void pause_during_post_break_idle_transitions_to_paused_on_idle_end() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));

    deps.idleTimer->setIdle(false);
    QCOMPARE(app.currentState(), AppState::Paused);
    QCOMPARE(app.trayData.pauseReasons, PauseReasons(PauseReason::OnBattery));
  }
  // A non-idle pause that starts and ends during PostBreakIdle lets idleEnd return
  // directly to Normal without entering Paused.
  void pause_and_resume_during_post_break_idle_returns_to_normal() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.breakNow();
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));
    emit deps.systemMonitor->resumeRequested(PauseReason::OnBattery);
    QVERIFY(!app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));

    deps.idleTimer->setIdle(false);
    QCOMPARE(app.currentState(), AppState::Normal);
    QVERIFY(!app.trayData.pauseReasons);
  }
  void enable_break_from_post_break_idle() {
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigAfter->set(3);
    deps.preferences->smallFor->set(20);
    deps.preferences->bigFor->set(60);
    deps.preferences->autoCloseWindowAfterSmallBreak->set(false);
    deps.preferences->autoScreenLock->set(120);
    NiceMock<DummyApp> app(deps);
    app.start();

    // Advance one completed small break so cycle progress is non-zero.
    app.breakNow();
    app.advanceToBreakEnd();
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak, 1);

    // Complete a second small break while idle to enter PostBreakIdle with window
    // kept open and screenLockTimer armed.
    app.breakNow();
    app.advanceToForceBreakStart();
    QVERIFY(deps.screenLockTimer->isActive());
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);
    QVERIFY(deps.screenLockTimer->isActive());

    // Add another pause reason and stay idle past bigFor - smallFor (40s).
    app.pauseByExternalControl();
    QCOMPARE(app.trayData.pauseReasons,
             PauseReasons(PauseReason::Idle | PauseReason::ExternalControl));
    app.advance(deps.preferences->bigFor->get() - deps.preferences->smallFor->get() +
                1);

    EXPECT_CALL(*deps.breakWindows, destroy()).Times(1);
    app.enableBreak();
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    QCOMPARE(app.currentState(), AppState::Normal);
    QVERIFY(!app.trayData.pauseReasons);
    QVERIFY(!deps.screenLockTimer->isActive());
    // settlePostBreak() reset the break cycle.
    QCOMPARE(app.trayData.smallBreaksBeforeBigBreak,
             deps.preferences->bigAfter->get() - 1);
  }
  void postpone_rules_match_core_calculations() {
    deps.preferences->smallEvery->set(1200);
    deps.preferences->smallFor->set(20);
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigFor->set(60);
    deps.preferences->postponeMaxMinutePercent->set(50);
    deps.preferences->postponeExtendBreakPercent->set(100);
    deps.preferences->postponeShrinkNextPercent->set(50);

    QCOMPARE(PostponeRules::maxPostponeMinutes(deps.preferences), 10);

    AppData data(deps.preferences);
    data.schedule().postpone(300);
    PostponeImpact impact = PostponeRules::calculateImpact(deps.preferences, 300);
    QCOMPARE(impact.breakExtensionSeconds, 15);
    QCOMPARE(impact.nextSessionShrinkSeconds, 150);
    QCOMPARE(data.breakDuration(), 20 + impact.breakExtensionSeconds);

    BreakCompletion completion = data.completeBreak(data.breakType());
    QCOMPARE(completion.nextSessionAdjustedSeconds,
             1200 - impact.nextSessionShrinkSeconds);
  }
  void postpone_rejected_during_meeting() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startMeeting(600, "standup");

    QCOMPARE(app.canPostpone(), CommandError::PostponeDuringMeeting);
    QCOMPARE(app.postpone(300), CommandError::PostponeDuringMeeting);
    QCOMPARE(app.currentState(), AppState::Meeting);
    QVERIFY(app.trayData.isInMeeting);
  }
  void end_focus_rejected_when_inactive() {
    NiceMock<DummyApp> app(deps);
    app.start();

    QCOMPARE(app.endFocus(), CommandError::FocusNotActive);
    QCOMPARE(app.currentState(), AppState::Normal);
    QVERIFY(!app.trayData.isBreaking);
  }
  void end_focus_during_post_break_idle_triggers_final_break() {
    deps.preferences->focusSmallEvery->set(600);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    app.startFocus(3, "deep work");
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    QCOMPARE(app.currentState(), AppState::PostBreakIdle);

    QCOMPARE(app.endFocus(), CommandError::None);
    QCOMPARE(app.currentState(), AppState::Break);
    QVERIFY(app.trayData.isBreaking);

    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isFocusMode);
  }
  void preferences_owns_settings_and_qsettings() {
    std::unique_ptr<SanePreferences> prefs(tempPreferences());
    QPointer<QSettings> qsettings(prefs->settings);
    QPointer<SettingWithSignal> smallEvery(prefs->smallEvery);
    QPointer<SettingWithSignal> quickBreak(prefs->quickBreak);
    QCOMPARE(qsettings->parent(), prefs.get());
    QCOMPARE(smallEvery->parent(), prefs.get());
    QCOMPARE(quickBreak->parent(), prefs.get());

    prefs.reset();
    QVERIFY(qsettings.isNull());
    QVERIFY(smallEvery.isNull());
    QVERIFY(quickBreak.isNull());
  }
  void lifecycle_hooks_fire_on_break_and_pause_transitions() {
    deps.preferences->smallFor->set(20);
    NiceMock<DummyApp> app(deps);
    app.start();

    QMap<QString, QString> expectedBreakEnv = {
        {"SANE_BREAK_TYPE", "small"},
        {"SANE_BREAK_DURATION", "20"},
    };
    QMap<QString, QString> expectedEndEnv = expectedBreakEnv;
    expectedEndEnv.insert("SANE_BREAK_COMPLETED", "1");

    {
      testing::InSequence seq;
      EXPECT_CALL(app, doRunHook(QString("break-start"), expectedBreakEnv)).Times(1);
      EXPECT_CALL(app, doRunHook(QString("break-prompt"), expectedBreakEnv)).Times(1);
      EXPECT_CALL(app, doRunHook(QString("break-fullscreen"), expectedBreakEnv))
          .Times(1);
      EXPECT_CALL(app, doRunHook(QString("break-end"), expectedEndEnv)).Times(1);
    }

    app.advance(app.trayData.secondsToNextBreak);
    deps.idleTimer->setIdle(true);
    app.advanceToBreakEnd();
    deps.idleTimer->setIdle(false);
    QVERIFY(Mock::VerifyAndClearExpectations(&app));

    QMap<QString, QString> expectedPauseEnv = {
        {"SANE_BREAK_PAUSE_REASONS", "external-control"},
    };
    {
      testing::InSequence seq;
      EXPECT_CALL(app, doRunHook(QString("pause-start"), expectedPauseEnv)).Times(1);
      EXPECT_CALL(app, doRunHook(QString("pause-end"), expectedPauseEnv)).Times(1);
    }
    app.pauseByExternalControl();
    app.resumeFromExternalControl();
    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void lifecycle_hooks_report_incomplete_break_and_big_break_type() {
    deps.preferences->smallEvery->set(600);
    deps.preferences->smallFor->set(20);
    deps.preferences->bigBreakEnabled->set(true);
    deps.preferences->bigAfter->set(1);
    deps.preferences->bigFor->set(60);
    NiceMock<DummyApp> app(deps);
    app.start();

    QMap<QString, QString> expectedBigEnv = {
        {"SANE_BREAK_TYPE", "big"},
        {"SANE_BREAK_DURATION", "60"},
    };
    QMap<QString, QString> expectedIncompleteEndEnv = expectedBigEnv;
    expectedIncompleteEndEnv.insert("SANE_BREAK_COMPLETED", "0");

    {
      testing::InSequence seq;
      EXPECT_CALL(app, doRunHook(QString("break-start"), expectedBigEnv)).Times(1);
      EXPECT_CALL(app, doRunHook(QString("break-prompt"), expectedBigEnv)).Times(1);
      EXPECT_CALL(app, doRunHook(QString("break-end"), expectedIncompleteEndEnv))
          .Times(1);
    }

    app.bigBreakNow();
    QCOMPARE(app.postpone(300), CommandError::None);
    QVERIFY(Mock::VerifyAndClearExpectations(&app));
  }
  void break_window_data_customization_json_roundtrip_and_validation() {
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QString validImgPath = tempDir.filePath("bg.png");
    {
      QFile f(validImgPath);
      QVERIFY(f.open(QIODevice::WriteOnly));
      f.write("fake-image");
    }

    deps.preferences->smallMessages->set({"Take a breather"});
    deps.preferences->smallBackgroundColor->set(QColor::fromString("#ff2e3440"));
    deps.preferences->smallFlashColor->set(QColor::fromString("#64ebcb8b"));
    deps.preferences->messageColor->set(QColor::fromString("#ffeceff4"));
    deps.preferences->countDownColor->set(QColor::fromString("#ffd8dee9"));
    deps.preferences->smallBackgroundImage->set("file:///default/image.png");
    deps.preferences->smallBreakShowProgressBar->set(true);
    deps.preferences->smallBreakShowCountdown->set(true);
    deps.preferences->smallBreakShowClock->set(false);
    deps.preferences->smallBreakShowEndTime->set(false);
    deps.preferences->smallBreakShowButtons->set(true);

    BreakWindowData data =
        BreakWindowData::create(BreakType::Small, deps.preferences, 20, false);
    QJsonObject defaultJson = data.toCustomizationJson();

    QCOMPARE(defaultJson["message"].toObject()["fullScreen"].toString(),
             QString("Take a breather"));
    QCOMPARE(defaultJson["theme"].toObject()["background"].toString(),
             QString("#ff2e3440"));
    QCOMPARE(defaultJson["theme"].toObject()["flash"].toString(), QString("#64ebcb8b"));
    QCOMPARE(defaultJson["theme"].toObject()["messageColor"].toString(),
             QString("#ffeceff4"));
    QCOMPARE(defaultJson["theme"].toObject()["countDownColor"].toString(),
             QString("#ffd8dee9"));
    QCOMPARE(defaultJson["theme"].toObject()["backgroundImage"].toString(),
             QString("file:///default/image.png"));
    QCOMPARE(defaultJson["show"].toObject()["progressBar"].toBool(), true);
    QCOMPARE(defaultJson["show"].toObject()["clock"].toBool(), false);

    // Valid partial overrides + existing file path
    data.applyCustomizationJson({
        {"message", QJsonObject{{"prompt", "Custom prompt"},
                                {"fullScreen", "Custom full screen"}}},
        {"theme", QJsonObject{{"background", "#80112233"},
                              {"flash", "#40aabbcc"},
                              {"messageColor", "#ff00ff00"},
                              {"countDownColor", "#ff0000ff"},
                              {"backgroundImage", validImgPath}}},
        {"show", QJsonObject{{"progressBar", false},
                             {"countdown", false},
                             {"clock", true},
                             {"endTime", true},
                             {"buttons", false}}},
    });
    QCOMPARE(data.message.prompt, QString("Custom prompt"));
    QCOMPARE(data.message.fullScreen, QString("Custom full screen"));
    QCOMPARE(data.theme.background, QColor::fromString("#80112233"));
    QCOMPARE(data.theme.flash, QColor::fromString("#40aabbcc"));
    QCOMPARE(data.theme.messageColor, QColor::fromString("#ff00ff00"));
    QCOMPARE(data.theme.countDownColor, QColor::fromString("#ff0000ff"));
    QCOMPARE(data.theme.backgroundImage, validImgPath);
    QCOMPARE(data.show.progressBar, false);
    QCOMPARE(data.show.countdown, false);
    QCOMPARE(data.show.clock, true);
    QCOMPARE(data.show.endTime, true);
    QCOMPARE(data.show.buttons, false);

    // Invalid colors, non-existing file, directory path, and wrong JSON types are
    // ignored
    data.applyCustomizationJson({
        {"message", QJsonObject{{"prompt", 123}, {"fullScreen", true}}},
        {"theme", QJsonObject{{"background", "not-a-color"},
                              {"backgroundImage", tempDir.filePath("missing.png")}}},
        {"show", QJsonObject{{"progressBar", "no"}, {"clock", 1}}},
    });
    QCOMPARE(data.message.prompt, QString("Custom prompt"));
    QCOMPARE(data.message.fullScreen, QString("Custom full screen"));
    QCOMPARE(data.theme.background, QColor::fromString("#80112233"));
    QCOMPARE(data.theme.backgroundImage, validImgPath);
    QCOMPARE(data.show.progressBar, false);
    QCOMPARE(data.show.clock, true);

    // Directory path (exists, but not a file) is ignored
    data.applyCustomizationJson(
        {{"theme", QJsonObject{{"backgroundImage", tempDir.path()}}}});
    QCOMPARE(data.theme.backgroundImage, validImgPath);

    // Clearing image with "" works, and file:// URL to existing file resolves
    data.applyCustomizationJson({{"theme", QJsonObject{{"backgroundImage", ""}}}});
    QCOMPARE(data.theme.backgroundImage, QString(""));

    QString fileUrl = QUrl::fromLocalFile(validImgPath).toString();
    data.applyCustomizationJson({{"theme", QJsonObject{{"backgroundImage", fileUrl}}}});
    QCOMPARE(data.theme.backgroundImage, validImgPath);
  }
  void break_customize_hook_runs_before_break_start_and_applies_overrides() {
    deps.preferences->smallFor->set(25);
    deps.preferences->smallMessages->set({"Default message"});
    NiceMock<DummyApp> app(deps);
    app.start();

    QMap<QString, QString> expectedEnv = {
        {"SANE_BREAK_TYPE", "small"},
        {"SANE_BREAK_DURATION", "25"},
    };
    QJsonObject overrideJson = {
        {"message", QJsonObject{{"fullScreen", "Hooked break message"}}},
        {"theme", QJsonObject{{"background", "#ff123456"}}},
        {"show", QJsonObject{{"clock", true}, {"buttons", false}}},
    };

    QJsonObject capturedInput;
    BreakWindowData capturedWindowData;
    {
      testing::InSequence seq;
      EXPECT_CALL(app, doRunCustomizeHook(QString("break-customize"), _, expectedEnv))
          .WillOnce(testing::DoAll(SaveArg<1>(&capturedInput), Return(overrideJson)));
      EXPECT_CALL(*deps.breakWindows, create(_))
          .WillOnce(SaveArg<0>(&capturedWindowData));
      EXPECT_CALL(app, doRunHook(QString("break-start"), expectedEnv)).Times(1);
      EXPECT_CALL(app, doRunHook(QString("break-prompt"), expectedEnv)).Times(1);
    }

    app.breakNow();
    QVERIFY(Mock::VerifyAndClearExpectations(&app));
    QVERIFY(Mock::VerifyAndClearExpectations(deps.breakWindows));

    QCOMPARE(capturedInput["message"].toObject()["fullScreen"].toString(),
             QString("Default message"));
    QCOMPARE(capturedWindowData.type, BreakType::Small);
    QCOMPARE(capturedWindowData.totalSeconds, 25);
    QCOMPARE(capturedWindowData.message.fullScreen, QString("Hooked break message"));
    QCOMPARE(capturedWindowData.theme.background, QColor::fromString("#ff123456"));
    QCOMPARE(capturedWindowData.show.clock, true);
    QCOMPARE(capturedWindowData.show.buttons, false);
  }

  void focus_close_preserves_user_reason() {
    NiceMock<DummyApp> app(deps);
    app.start();

    // Completing focus preserves $.reason and stores $.endReason = "completed".
    app.startFocus(1, "deep work");
    app.advanceToBreakEnd();  // entry break
    app.advance(app.trayData.secondsToNextBreak);
    app.advanceToBreakEnd();  // final cycle break completes focus

    QSqlQuery q;
    QVERIFY(
        q.exec("SELECT json_extract(data, '$.reason'), "
               "json_extract(data, '$.endReason') FROM spans WHERE type = 'focus' "
               "ORDER BY id DESC LIMIT 1"));
    QVERIFY(q.next());
    QCOMPARE(q.value(0).toString(), QString("deep work"));
    QCOMPARE(q.value(1).toString(), QString("completed"));

    // Starting a meeting during focus preserves $.reason and sets $.endReason =
    // "meeting".
    app.startFocus(2, "writing spec");
    app.advanceToBreakEnd();
    app.startMeeting(600, "standup");

    QVERIFY(
        q.exec("SELECT json_extract(data, '$.reason'), "
               "json_extract(data, '$.endReason') FROM spans WHERE type = 'focus' "
               "ORDER BY id DESC LIMIT 1"));
    QVERIFY(q.next());
    QCOMPARE(q.value(0).toString(), QString("writing spec"));
    QCOMPARE(q.value(1).toString(), QString("meeting"));
  }
};

QTEST_MAIN(TestApp)
#include "test-app.moc"
