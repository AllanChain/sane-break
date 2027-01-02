// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2027 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/app-states.h"

#include <QDateTime>
#include <QJsonArray>
#include <QJsonObject>
#include <QMap>
#include <QString>
#include <algorithm>
#include <utility>
#include <variant>

#include "core/app-data.h"
#include "core/app.h"
#include "core/break-windows.h"
#include "core/flags.h"
#include "core/idle-time.h"

namespace {

template <class... Ts>
struct Overloaded : Ts... {
  using Ts::operator()...;
};
template <class... Ts>
Overloaded(Ts...) -> Overloaded<Ts...>;

QString effectivePauseSpanType(PauseReasons reasons) {
  // Absence - no input, or a locked session - is away time, not a deliberate pause.
  // Sleep is tracked as its own span in AbstractApp::onSleepEnd().
  if (reasons & AbsencePauseReasons) return "away";
  return "paused";
}

QJsonObject pausedSpanData(PauseReasons reasons) {
  return {{"reasons", QJsonArray::fromStringList(pauseReasonIds(reasons))}};
}

QMap<QString, QString> breakHookEnv(BreakType breakType, int durationSeconds) {
  return {
      {"SANE_BREAK_TYPE", breakType == BreakType::Big ? "big" : "small"},
      {"SANE_BREAK_DURATION", QString::number(durationSeconds)},
  };
}

}  // namespace

AppState::StateID appStateID(const AppStateVariant& state) {
  return std::visit(
      Overloaded{
          [](const NormalState&) { return AppState::Normal; },
          [](const PausedState&) { return AppState::Paused; },
          [](const BreakState&) { return AppState::Break; },
          [](const PostBreakIdleState&) { return AppState::PostBreakIdle; },
          [](const MeetingState&) { return AppState::Meeting; },
      },
      state);
}

// ============================================================================
// 1. State transitions, paired lifecycle, idle policy, spans, and heads-up
// ============================================================================

AppState::StateID AbstractApp::currentStateID() const {
  return m_state ? appStateID(*m_state) : AppState::Normal;
}

void AbstractApp::markTrayDirty() { m_trayDirty = true; }

int AbstractApp::openCurrentSpan(const QString& type, const QJsonObject& data,
                                 const QDateTime& startTime) {
  m_currentSpanId = db->openSpan(type, data, startTime);
  return m_currentSpanId;
}

void AbstractApp::closeCurrentSpan(const QJsonObject& extraData,
                                   const QDateTime& endTime) {
  db->closeSpan(m_currentSpanId, extraData, endTime);
  m_currentSpanId = -1;
}

IdleMode AbstractApp::preferredIdleMode() const {
  return preferences->treatInhibitorAsActivity->get() ? IdleMode::InhibitorAware
                                                      : IdleMode::InputOnly;
}

void AbstractApp::applyIdlePolicy(const AppStateVariant& state) {
  std::visit(Overloaded{
                 [this](const NormalState&) {
                   // Use low accuracy (5s) for idle detection in normal state as it can
                   // last a long time. Restore the user's preferred idle threshold and
                   // mode.
                   idleTimer->setWatchAccuracy(5000);
                   idleTimer->setIdleDetection(
                       preferences->pauseOnIdleFor->get() * 1000, preferredIdleMode());
                 },
                 [this](const MeetingState&) {
                   idleTimer->setWatchAccuracy(5000);
                   idleTimer->setIdleDetection(
                       preferences->pauseOnIdleFor->get() * 1000, preferredIdleMode());
                 },
                 [this](const BreakState&) {
                   // Use high accuracy (500ms) for responsive phase transitions. Breaks
                   // always use raw input idle (InputOnly), ignoring idle inhibitors,
                   // so a background video player does not prevent phase transitions or
                   // post-break auto-close.
                   idleTimer->setWatchAccuracy(500);
                   idleTimer->setIdleDetection(2000, IdleMode::InputOnly);
                 },
                 [this](const PausedState&) {
                   idleTimer->setWatchAccuracy(5000);
                   idleTimer->setIdleDetection(
                       preferences->pauseOnIdleFor->get() * 1000, preferredIdleMode());
                 },
                 // PostBreakIdle inherits the preceding break state's idle settings.
                 [](const PostBreakIdleState&) {},
             },
             state);
}

void AbstractApp::onInhibitorPreferenceChanged() {
  if (!m_state) return;
  // Only states that follow the preference re-apply it; Break pins InputOnly, and
  // PostBreakIdle inherits the preceding settings.
  if (std::holds_alternative<NormalState>(*m_state) ||
      std::holds_alternative<MeetingState>(*m_state) ||
      std::holds_alternative<PausedState>(*m_state)) {
    idleTimer->setIdleDetection(idleTimer->minIdleTime(), preferredIdleMode());
  }
}

void AbstractApp::checkBreakReadiness() {
  if (!m_state || !std::holds_alternative<NormalState>(*m_state)) return;

  int secondsToNextBreak = m_data.schedule().secondsToNextBreak();
  int headsUpFor = preferences->headsUpFor->get();
  if (headsUpFor > 0 && secondsToNextBreak > 0 && secondsToNextBreak <= headsUpFor) {
    breakWindows->showHeadsUp(headsUpFor, m_data.breakType(), preferences);
    breakWindows->setHeadsUpTime(secondsToNextBreak);
  } else {
    breakWindows->hideHeadsUp();
  }

  if (secondsToNextBreak <= 0) transitionTo(BreakState{});
}

void AbstractApp::transitionTo(AppStateVariant next, bool force) {
  if (!force && m_state && m_state->index() == next.index()) {
    return;
  }
  if (m_state) exitState(*m_state, &next);
  m_state.emplace(std::move(next));
  enterState(*m_state);
  markTrayDirty();
  emit appStateChanged();
}

void AbstractApp::exitCurrentState() {
  if (m_state) exitState(*m_state, nullptr);
}

void AbstractApp::enterState(AppStateVariant& state) {
  std::visit(
      Overloaded{
          [this](NormalState& s) {
            openCurrentSpan("normal");
            applyIdlePolicy(s);
          },
          [this](PausedState& s) {
            s.currentSpanReasons = s.reasons;
            s.currentSpanType = effectivePauseSpanType(s.currentSpanReasons);
            openCurrentSpan(s.currentSpanType, pausedSpanData(s.currentSpanReasons));
            doRunHook("pause-start",
                      {{"SANE_BREAK_PAUSE_REASONS",
                        pauseReasonIds(s.currentSpanReasons).join(",")}});
            applyIdlePolicy(s);
          },
          [this](BreakState& b) { enterBreak(b); },
          [this](PostBreakIdleState& s) {
            openPostBreakSpan();
            if (s.keepWindowOpen) {
              breakWindows->showButtons(AbstractBreakWindows::Button::ExitForceBreak |
                                            AbstractBreakWindows::Button::LockScreen |
                                            AbstractBreakWindows::Button::PauseMedia,
                                        false);
            }
          },
          [this](MeetingState& s) {
            openMeetingSpan(s);
            m_data.schedule().resetSecondsToNextBreak(m_data.currentBreakConfig());
            applyIdlePolicy(s);
          },
      },
      state);
}

void AbstractApp::exitState(AppStateVariant& state, const AppStateVariant* next) {
  std::visit(Overloaded{
                 [this](NormalState&) {
                   closeCurrentSpan();
                   breakWindows->hideHeadsUp();
                 },
                 [this](PausedState& s) {
                   doRunHook("pause-end",
                             {{"SANE_BREAK_PAUSE_REASONS",
                               pauseReasonIds(s.currentSpanReasons).join(",")}});
                   closeCurrentSpan(pausedSpanData(s.currentSpanReasons));
                   m_data.settlePauseAfterResume(s.secondsPaused);
                 },
                 [this, next](BreakState& b) { exitBreak(b, next); },
                 [this](PostBreakIdleState& s) {
                   screenLockTimer->stop();
                   closeCurrentSpan();
                   if (s.keepWindowOpen) breakWindows->destroy();
                 },
                 [this](MeetingState&) {
                   closeCurrentSpan();
                   meetingPrompt->closeEndPrompt();
                 },
             },
             state);
}

void AbstractApp::syncPauseSpan(PausedState& s) {
  if (!s.reasons) {
    transitionTo(NormalState{});
    return;
  }
  s.currentSpanReasons |= s.reasons;
  QString nextSpanType = effectivePauseSpanType(s.reasons);
  if (nextSpanType != s.currentSpanType) {
    closeCurrentSpan(pausedSpanData(s.currentSpanReasons));
    s.currentSpanType = nextSpanType;
    s.currentSpanReasons = s.reasons;
    openCurrentSpan(s.currentSpanType, pausedSpanData(s.currentSpanReasons));
  }
}

void AbstractApp::openPostBreakSpan() {
  openCurrentSpan("away", {{"reasons", QJsonArray{pauseReasonId(PauseReason::Idle)}}});
}

void AbstractApp::finalizePostBreak(PostBreakIdleState& s) {
  // Copy fields before transitionTo() replaces and destroys s.
  BreakCompletion pending = s.pending;
  int idleSeconds = s.idleSeconds;
  PauseReasons remainingPauseReasons =
      s.pauseReasons & ~PauseReasons(PauseReason::Idle);

  m_data.settlePostBreak(pending, idleSeconds);
  markTrayDirty();

  if (remainingPauseReasons) {
    transitionTo(PausedState{.reasons = remainingPauseReasons});
  } else {
    transitionTo(NormalState{});
  }
}

void AbstractApp::openMeetingSpan(const MeetingState& s) {
  openCurrentSpan("meeting",
                  {{"scheduledSeconds", s.totalSeconds}, {"reason", s.reason}});
}

// ============================================================================
// 2. Break sub-state helpers (Prompt <-> FullScreen)
// ============================================================================

int AbstractApp::computeBreakFlashFor() const {
  int flashFor = preferences->flashFor->get();
  // On focus entry break (first break when entering focus mode), force immediate
  // full-screen by setting flashFor to 0.
  if (m_data.focus().isActive() && !m_data.focus().entryBreakDone()) {
    flashFor = 0;
  }
  return flashFor;
}

BreakCompletion AbstractApp::completeBreak(const BreakState& b) {
  int focusSpanId = m_data.focus().spanId();
  BreakCompletion completion = m_data.completeBreak(b.type);
  if (completion.focusCompleted) {
    db->closeSpan(focusSpanId, {{"endReason", "completed"}});
  }
  markTrayDirty();
  return completion;
}

bool AbstractApp::canExitOnActivity(const BreakState& b) const {
  return !b.isForceBreak() &&
         (b.totalSeconds - b.remainingSeconds < preferences->confirmAfter->get());
}

void AbstractApp::showBreakButtons(const BreakState& b) {
  AbstractBreakWindows::Buttons buttons = AbstractBreakWindows::Button::LockScreen |
                                          AbstractBreakWindows::Button::PauseMedia;
  if (b.numberForceBreakExits < preferences->maxForceBreakExits->get()) {
    buttons |= AbstractBreakWindows::Button::ExitForceBreak;
  }
  breakWindows->showButtons(buttons);
}

void AbstractApp::transitionBreakPhase(BreakState& b, BreakPhase next) {
  exitBreakPhase(b);
  b.phase = std::move(next);
  enterBreakPhase(b);
}

void AbstractApp::enterBreakPhase(BreakState& b) {
  std::visit(Overloaded{
                 [](std::monostate) {},
                 [this, &b](BreakPromptPhase& p) {
                   p.spanId = db->openSpan("flash");
                   breakWindows->showFlashPrompt();
                   breakWindows->showButtons(
                       AbstractBreakWindows::Button::ExitForceBreak |
                           AbstractBreakWindows::Button::LockScreen |
                           AbstractBreakWindows::Button::PauseMedia,
                       false);
                   // screenLockTimer should only be active in FullScreen and Paused.
                   screenLockTimer->stop();
                   doRunHook("break-prompt", breakHookEnv(b.type, b.totalSeconds));
                 },
                 [this, &b](BreakFullScreenPhase&) {
                   breakWindows->showFullScreen();
                   if (!canExitOnActivity(b)) showBreakButtons(b);
                   if (int secs = preferences->autoScreenLock->get(); secs > 0) {
                     screenLockTimer->start(secs * 1000);
                   }
                   doRunHook("break-fullscreen", breakHookEnv(b.type, b.totalSeconds));
                 },
             },
             b.phase);
}

void AbstractApp::exitBreakPhase(BreakState& b) {
  std::visit(Overloaded{
                 [](std::monostate) {},
                 [this](BreakPromptPhase& p) {
                   db->closeSpan(p.spanId);
                   p.spanId = -1;
                 },
                 [](BreakFullScreenPhase&) {},
             },
             b.phase);
}

void AbstractApp::enterBreak(BreakState& b) {
  b.type = m_data.breakType();
  openCurrentSpan("break", {{"type", b.type == BreakType::Big ? "big" : "small"}});
  b.resetTiming(m_data.breakDuration(), computeBreakFlashFor());
  // On focus entry break, exhaust force break exits so the exit button is hidden.
  if (m_data.focus().isActive() && !m_data.focus().entryBreakDone()) {
    b.numberForceBreakExits = preferences->maxForceBreakExits->get();
  }
  applyIdlePolicy(b);
  QMap<QString, QString> hookEnv = breakHookEnv(b.type, b.totalSeconds);
  BreakWindowData windowData =
      BreakWindowData::create(b.type, preferences, b.totalSeconds,
                              m_data.schedule().isBreakExtendedByPostpone());
  QJsonObject overrides =
      doRunCustomizeHook("break-customize", windowData.toCustomizationJson(), hookEnv);
  windowData.applyCustomizationJson(overrides);
  breakWindows->create(windowData);
  // Set the time at least once to initialize the UI in case user is idle and no tick
  // occurs.
  breakWindows->setTime(b.remainingSeconds);
  breakWindows->playEnterSound(b.type, preferences);
  doRunHook("break-start", hookEnv);
  if (idleTimer->isIdle()) {
    transitionBreakPhase(b, BreakFullScreenPhase{});
  } else {
    transitionBreakPhase(b, BreakPromptPhase{});
  }
}

void AbstractApp::exitBreak(BreakState& b, const AppStateVariant* next) {
  exitBreakPhase(b);
  if (!next || !std::holds_alternative<PostBreakIdleState>(*next)) {
    screenLockTimer->stop();
  }
  const bool normalExit = b.remainingSeconds <= 0;
  QMap<QString, QString> hookEnv = breakHookEnv(b.type, b.totalSeconds);
  hookEnv.insert("SANE_BREAK_COMPLETED", normalExit ? "1" : "0");
  doRunHook("break-end", hookEnv);
  closeCurrentSpan({{"normal-exit", normalExit}});
  bool preserveWindows = next && std::holds_alternative<PostBreakIdleState>(*next) &&
                         std::get<PostBreakIdleState>(*next).keepWindowOpen;
  if (!preserveWindows) breakWindows->destroy();
}

void AbstractApp::tickBreak(BreakState& b) {
  std::visit(Overloaded{
                 [](std::monostate) {},
                 [this, &b](BreakPromptPhase&) {
                   b.secondsToForceBreak--;
                   breakWindows->setTime(b.remainingSeconds);
                   if (b.isForceBreak()) {
                     transitionBreakPhase(b, BreakFullScreenPhase{});
                   }
                 },
                 [this, &b](BreakFullScreenPhase&) {
                   b.remainingSeconds--;
                   breakWindows->setTime(b.remainingSeconds);
                   if (!canExitOnActivity(b)) showBreakButtons(b);
                   if (b.remainingSeconds <= 0) {
                     breakWindows->playExitSound(b.type, preferences);
                     BreakCompletion completion = completeBreak(b);
                     // An active inhibitor means the user is still using the machine
                     // (e.g. watching a video); resume instead of entering post-break
                     // idle.
                     bool inhibitorCountsAsActivity =
                         preferences->treatInhibitorAsActivity->get() &&
                         idleTimer->isInhibited();
                     if (idleTimer->isIdle() && !inhibitorCountsAsActivity) {
                       bool keepWindowOpen =
                           !preferences->breakSettings(b.type).autoCloseWindow->get();
                       transitionTo(PostBreakIdleState{
                           .pending = completion,
                           .idleSeconds = 0,
                           .keepWindowOpen = keepWindowOpen,
                           .pauseReasons = PauseReason::Idle,
                       });
                     } else {
                       transitionTo(NormalState{});
                     }
                   }
                 },
             },
             b.phase);
}

void AbstractApp::onBreakIdleStart(BreakState& b) {
  // Before enterBreak() sets the initial phase, b.phase is std::monostate.
  // Synchronous idleStart from setIdleDetection() reports the same state that
  // enterBreak()'s isIdle() check is about to read, so dropping it is safe.
  if (std::holds_alternative<BreakPromptPhase>(b.phase)) {
    transitionBreakPhase(b, BreakFullScreenPhase{});
  }
}

void AbstractApp::onBreakIdleEnd(BreakState& b) {
  // Same invariant as onBreakIdleStart(): ignore signals before the first phase.
  if (std::holds_alternative<BreakFullScreenPhase>(b.phase) && canExitOnActivity(b)) {
    b.remainingSeconds = b.totalSeconds;
    transitionBreakPhase(b, BreakPromptPhase{});
  }
}

void AbstractApp::exitForceBreak() {
  TrayUpdateScope scope(this);
  if (!m_state) return;
  auto* b = std::get_if<BreakState>(&*m_state);
  if (!b) return;
  if (b->numberForceBreakExits >= preferences->maxForceBreakExits->get()) return;
  b->resetTiming(b->totalSeconds, computeBreakFlashFor());
  b->numberForceBreakExits++;
  db->logEvent("break::exit-force");
  transitionBreakPhase(*b, BreakPromptPhase{});
}

// ============================================================================
// 3. Cross-state event handlers (exhaustive std::visit)
// ============================================================================

void AbstractApp::tick() {
  if (!m_state) return;
  TrayUpdateScope scope(this);
  std::visit(Overloaded{
                 [this](NormalState&) {
                   m_data.schedule().tickSecondsToNextBreak();
                   markTrayDirty();
                   checkBreakReadiness();
                 },
                 [this](PausedState& s) {
                   s.secondsPaused++;
                   markTrayDirty();
                 },
                 [this](BreakState& b) { tickBreak(b); },
                 [](PostBreakIdleState& s) { s.idleSeconds++; },
                 [this](MeetingState& s) {
                   if (s.secondsRemaining > 0) {
                     s.secondsRemaining--;
                     markTrayDirty();
                   }
                   if (s.secondsRemaining > 0 && s.secondsRemaining <= 60) {
                     meetingPrompt->showEndPrompt();
                     meetingPrompt->setTime(s.secondsRemaining);
                   } else if (s.secondsRemaining <= 0) {
                     db->logEvent("meeting::end", {{"next-break", 0}});
                     if (m_data.currentBreakConfig().bigEnabled)
                       m_data.makeNextBreakBig();
                     transitionTo(NormalState{});
                   }
                 },
             },
             *m_state);
}

void AbstractApp::onIdleStart() {
  if (!m_state) return;
  TrayUpdateScope scope(this);
  std::visit(Overloaded{
                 [this](NormalState&) {
                   // A transient idle right after postponing must not swallow the
                   // postponed break: keep the countdown running and let the break fire
                   // on schedule.
                   if (m_data.schedule().isPostponing()) return;
                   transitionTo(PausedState{.reasons = PauseReason::Idle});
                 },
                 [this](PausedState& s) {
                   s.reasons |= PauseReason::Idle;
                   markTrayDirty();
                   syncPauseSpan(s);
                 },
                 [this](BreakState& b) { onBreakIdleStart(b); },
                 [](PostBreakIdleState&) {},
                 [](MeetingState&) {},
             },
             *m_state);
}

void AbstractApp::onIdleEnd() {
  if (!m_state) return;
  TrayUpdateScope scope(this);
  std::visit(Overloaded{
                 [](NormalState&) {},
                 [this](PausedState& s) {
                   // Clear screenLockTimer when going through break -> paused ->
                   // idleEnd.
                   screenLockTimer->stop();
                   s.reasons &= ~PauseReasons(PauseReason::Idle);
                   markTrayDirty();
                   syncPauseSpan(s);
                 },
                 [this](BreakState& b) { onBreakIdleEnd(b); },
                 [this](PostBreakIdleState& s) {
                   screenLockTimer->stop();
                   finalizePostBreak(s);
                 },
                 [](MeetingState&) {},
             },
             *m_state);
}

void AbstractApp::onPauseRequest(PauseReasons reasons) {
  if (!m_state) return;
  TrayUpdateScope scope(this);
  std::visit(Overloaded{
                 [this, reasons](NormalState&) {
                   // Explicit pause requests are honored even while a break is
                   // postponed.
                   transitionTo(PausedState{.reasons = reasons});
                 },
                 [this, reasons](PausedState& s) {
                   s.reasons |= reasons;
                   markTrayDirty();
                   syncPauseSpan(s);
                 },
                 [this, reasons](BreakState& b) {
                   // Absence pauses (idle, locked screen) must not exit the break: the
                   // break tracks presence on its own.
                   if (!(reasons & ~AbsencePauseReasons)) return;
                   completeBreak(b);
                   transitionTo(PausedState{.reasons = reasons});
                 },
                 [this, reasons](PostBreakIdleState& s) {
                   s.pauseReasons |= reasons;
                   markTrayDirty();
                 },
                 [](MeetingState&) {},
             },
             *m_state);
}

void AbstractApp::onResumeRequest(PauseReasons reasons) {
  if (!m_state) return;
  TrayUpdateScope scope(this);
  std::visit(Overloaded{
                 [](NormalState&) {},
                 [this, reasons](PausedState& s) {
                   s.reasons &= ~reasons;
                   markTrayDirty();
                   syncPauseSpan(s);
                 },
                 [](BreakState&) {},
                 [this, reasons](PostBreakIdleState& s) {
                   s.pauseReasons &= ~reasons;
                   markTrayDirty();
                 },
                 [](MeetingState&) {},
             },
             *m_state);
}

void AbstractApp::onSleepEnd(int sleptSeconds) {
  if (!m_state) return;
  TrayUpdateScope scope(this);
  QDateTime now = QDateTime::currentDateTimeUtc();
  QDateTime sleepStart = now.addSecs(-sleptSeconds);

  // Close the current state's span(s) at sleep boundary with their final metadata.
  std::visit(Overloaded{
                 [this, &sleepStart](PausedState& s) {
                   closeCurrentSpan(pausedSpanData(s.currentSpanReasons), sleepStart);
                 },
                 [this, &sleepStart](BreakState& b) {
                   if (auto* p = std::get_if<BreakPromptPhase>(&b.phase)) {
                     db->closeSpan(p->spanId, {}, sleepStart);
                     p->spanId = -1;
                   }
                   closeCurrentSpan({{"normal-exit", b.remainingSeconds <= 0}},
                                    sleepStart);
                 },
                 [this, &sleepStart](auto&) { closeCurrentSpan({}, sleepStart); },
             },
             *m_state);

  int sleepId = db->openSpan("sleep", {}, sleepStart);
  db->closeSpan(sleepId, {}, now);

  std::visit(Overloaded{
                 [this, sleptSeconds](PostBreakIdleState& s) {
                   // Sleep contributes to post-break inactivity while staying in
                   // deferred finalization mode after wake.
                   openPostBreakSpan();
                   s.idleSeconds += sleptSeconds;
                 },
                 [this, sleptSeconds](MeetingState& s) {
                   BreakConfig config = m_data.currentBreakConfig();
                   int breakDuration =
                       config.bigEnabled ? config.bigFor : config.smallFor;
                   int skipIfSleptFor = s.secondsRemaining + breakDuration;
                   if (sleptSeconds >= skipIfSleptFor) {
                     db->logEvent("meeting::end", {{"next-break", -1}});
                     m_data.resetBreakCycle();
                     m_data.schedule().resetSecondsToNextBreak(config);
                     transitionTo(NormalState{});
                     return;
                   }
                   // Short sleep: reopen meeting span at current time.
                   openMeetingSpan(s);
                   s.secondsRemaining = std::max(0, s.secondsRemaining - sleptSeconds);
                   markTrayDirty();
                 },
                 [this, sleptSeconds, &now](NormalState&) {
                   openCurrentSpan("normal", {}, now);
                   m_data.settlePauseAfterResume(sleptSeconds);
                   markTrayDirty();
                   checkBreakReadiness();
                 },
                 [this, sleptSeconds, &now](PausedState& s) {
                   s.secondsPaused += sleptSeconds;
                   s.currentSpanReasons = s.reasons;
                   s.currentSpanType = effectivePauseSpanType(s.currentSpanReasons);
                   openCurrentSpan(s.currentSpanType,
                                   pausedSpanData(s.currentSpanReasons), now);
                 },
                 [this, sleptSeconds](BreakState& b) {
                   // Pre-sleep break/flash spans were already closed at sleepStart
                   // above, so exitBreak() inside transitionTo() skips re-closing them.
                   completeBreak(b);
                   m_data.settlePauseAfterResume(sleptSeconds);
                   transitionTo(NormalState{});
                 },
             },
             *m_state);
}

// ============================================================================
// 4. Public commands and guards
// ============================================================================

void AbstractApp::breakNow() {
  if (!m_state || !std::holds_alternative<NormalState>(*m_state)) return;
  TrayUpdateScope scope(this);
  m_data.schedule().earlyBreak();
  transitionTo(BreakState{});
}

void AbstractApp::bigBreakNow() {
  if (!m_state || !std::holds_alternative<NormalState>(*m_state)) return;
  TrayUpdateScope scope(this);
  m_data.schedule().earlyBreak();
  if (m_data.currentBreakConfig().bigEnabled) m_data.makeNextBreakBig();
  transitionTo(BreakState{});
}

void AbstractApp::smallBreakInstead() {
  if (!m_state || !std::holds_alternative<BreakState>(*m_state)) return;
  TrayUpdateScope scope(this);
  m_data.makeNextBreakLastSmallBeforeBig();
  db->logEvent("break::small-instead");
  transitionTo(BreakState{}, /*force=*/true);
}

void AbstractApp::deferForceBreak() {
  if (!m_state) return;
  if (auto* b = std::get_if<BreakState>(&*m_state)) {
    b->deferForceBreak();
  }
}

void AbstractApp::enableBreak() {
  if (!m_state) return;
  if (std::holds_alternative<PausedState>(*m_state)) {
    TrayUpdateScope scope(this);
    transitionTo(NormalState{});
  } else if (auto* s = std::get_if<PostBreakIdleState>(&*m_state)) {
    TrayUpdateScope scope(this);
    BreakCompletion pending = s->pending;
    int idleSeconds = s->idleSeconds;
    m_data.settlePostBreak(pending, idleSeconds);
    transitionTo(NormalState{});
  }
}

void AbstractApp::pauseByExternalControl() {
  onPauseRequest(PauseReason::ExternalControl);
}

void AbstractApp::resumeFromExternalControl() {
  onResumeRequest(PauseReason::ExternalControl);
}

CommandError AbstractApp::startFocus(int totalCycles, const QString& reason) {
  if (m_data.focus().isActive()) return CommandError::FocusAlreadyActive;
  if (m_state && std::holds_alternative<MeetingState>(*m_state)) {
    return CommandError::FocusDuringMeeting;
  }
  TrayUpdateScope scope(this);
  m_data.focus().setSpanId(
      db->openSpan("focus", {{"totalCycles", totalCycles}, {"reason", reason}}));
  m_data.focus().start(totalCycles);
  m_data.schedule().resetPostpone();
  if (!m_state || !std::holds_alternative<BreakState>(*m_state)) {
    m_data.schedule().earlyBreak();
  }
  transitionTo(BreakState{}, /*force=*/true);
  return CommandError::None;
}

CommandError AbstractApp::endFocus() {
  if (!m_data.focus().isActive()) return CommandError::FocusNotActive;
  if (m_state && std::holds_alternative<BreakState>(*m_state)) {
    return CommandError::FocusEndDuringBreak;
  }
  if (m_state && std::holds_alternative<MeetingState>(*m_state)) {
    return CommandError::None;
  }
  TrayUpdateScope scope(this);
  m_data.focus().setCyclesRemaining(1);
  m_data.schedule().earlyBreak();
  transitionTo(BreakState{});
  return CommandError::None;
}

CommandError AbstractApp::startMeeting(int seconds, const QString& reason) {
  if (m_state && std::holds_alternative<MeetingState>(*m_state)) {
    return CommandError::MeetingAlreadyActive;
  }
  TrayUpdateScope scope(this);
  m_data.schedule().resetPostpone();
  if (m_data.focus().isActive()) {
    db->closeSpan(m_data.focus().spanId(), {{"endReason", "meeting"}});
    m_data.focus().end();
  }
  transitionTo(MeetingState{
      .secondsRemaining = seconds,
      .totalSeconds = seconds,
      .reason = reason,
  });
  return CommandError::None;
}

CommandError AbstractApp::endMeetingBreakNow() {
  if (!m_state || !std::holds_alternative<MeetingState>(*m_state)) {
    return CommandError::MeetingNotActive;
  }
  TrayUpdateScope scope(this);
  db->logEvent("meeting::end", {{"next-break", 0}});
  if (m_data.currentBreakConfig().bigEnabled) m_data.makeNextBreakBig();
  m_data.schedule().earlyBreak();
  transitionTo(BreakState{});
  return CommandError::None;
}

CommandError AbstractApp::endMeetingBreakLater(int seconds) {
  if (!m_state || !std::holds_alternative<MeetingState>(*m_state)) {
    return CommandError::MeetingNotActive;
  }
  TrayUpdateScope scope(this);
  db->logEvent("meeting::end", {{"next-break", seconds}});
  if (m_data.currentBreakConfig().bigEnabled) m_data.makeNextBreakBig();
  m_data.schedule().setSecondsToNextBreak(seconds);
  transitionTo(NormalState{});
  return CommandError::None;
}

CommandError AbstractApp::extendMeeting(int seconds) {
  if (!m_state) return CommandError::MeetingNotActive;
  auto* meeting = std::get_if<MeetingState>(&*m_state);
  if (!meeting) return CommandError::MeetingNotActive;
  TrayUpdateScope scope(this);
  db->logEvent("meeting::extend", {{"seconds", seconds}});
  meeting->secondsRemaining += seconds;
  meeting->totalSeconds += seconds;
  meetingPrompt->closeEndPrompt();
  markTrayDirty();
  return CommandError::None;
}

CommandError AbstractApp::canPostpone() const {
  if (m_state && std::holds_alternative<MeetingState>(*m_state)) {
    return CommandError::PostponeDuringMeeting;
  }
  if (m_data.focus().isActive()) return CommandError::PostponeDuringFocus;
  if (m_data.schedule().isPostponing()) return CommandError::AlreadyPostponing;
  return CommandError::None;
}

CommandError AbstractApp::postpone(int seconds) {
  if (CommandError error = canPostpone(); error != CommandError::None) return error;
  TrayUpdateScope scope(this);
  db->logEvent("postpone", {{"seconds", seconds}});
  // Exit current break if we are postponing breaks.
  transitionTo(NormalState{});
  m_data.schedule().postpone(seconds);
  markTrayDirty();
  checkBreakReadiness();
  return CommandError::None;
}
