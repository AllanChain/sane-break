// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/app-data.h"

#include <QtGlobal>
#include <algorithm>

#include "core/flags.h"
#include "core/preferences.h"

namespace {

BreakConfig normalBreakConfig(SanePreferences* preferences) {
  return {
      .smallEvery = preferences->smallEvery->get(),
      .smallFor = preferences->smallFor->get(),
      .bigEnabled = preferences->bigBreakEnabled->get(),
      .bigAfter = preferences->bigAfter->get(),
      .bigFor = preferences->bigFor->get(),
  };
}

}  // namespace

namespace PostponeRules {

int maxPostponeMinutes(SanePreferences* preferences) {
  int smallEvery = preferences->smallEvery->get();
  int maxMinutePercent = preferences->postponeMaxMinutePercent->get();
  if (smallEvery <= 0 || maxMinutePercent <= 0) return 0;
  return static_cast<int>(static_cast<qint64>(smallEvery) * maxMinutePercent / 60 /
                          100);
}

PostponeImpact calculateImpact(const BreakConfig& config, int postponedSeconds,
                               int extendBreakPercent, int shrinkNextPercent) {
  if (postponedSeconds <= 0) return {};
  int breakForReference = config.bigEnabled ? config.bigFor : config.smallFor;
  int breakExtensionSeconds =
      config.smallEvery > 0 ? static_cast<int>(static_cast<qint64>(extendBreakPercent) *
                                               postponedSeconds * breakForReference /
                                               config.smallEvery / 100)
                            : 0;
  int nextSessionShrinkSeconds =
      static_cast<int>(static_cast<qint64>(postponedSeconds) * shrinkNextPercent / 100);
  return {
      .breakExtensionSeconds = breakExtensionSeconds,
      .nextSessionShrinkSeconds = nextSessionShrinkSeconds,
  };
}

PostponeImpact calculateImpact(SanePreferences* preferences, int postponedSeconds) {
  return calculateImpact(normalBreakConfig(preferences), postponedSeconds,
                         preferences->postponeExtendBreakPercent->get(),
                         preferences->postponeShrinkNextPercent->get());
}

}  // namespace PostponeRules

AppData::AppData(SanePreferences* preferences) : preferences(preferences) {
  m_schedule.init(preferences->smallEvery->get());
}

int BreakCycleCounter::smallBreaksBeforeBigBreak(const BreakConfig& config) const {
  if (!config.bigEnabled) return -1;
  return std::max(0, config.bigAfter - 1 - m_completedSmallBreaks);
}
BreakType BreakCycleCounter::breakType(const BreakConfig& config) const {
  if (!config.bigEnabled) return BreakType::Small;
  return smallBreaksBeforeBigBreak(config) == 0 ? BreakType::Big : BreakType::Small;
}
void BreakCycleCounter::reset() { m_completedSmallBreaks = 0; }
void BreakCycleCounter::makeNextBreakBig(const BreakConfig& config) {
  m_completedSmallBreaks = std::max(0, config.bigAfter - 1);
}
void BreakCycleCounter::makeNextBreakLastSmallBeforeBig(const BreakConfig& config) {
  m_completedSmallBreaks = std::max(0, config.bigAfter - 2);
}
void BreakCycleCounter::recordCompletedBreak(BreakType completedBreakType) {
  if (completedBreakType == BreakType::Big) {
    m_completedSmallBreaks = 0;
  } else {
    m_completedSmallBreaks++;
  }
}

void BreakScheduleState::init(int secondsToNextBreak) {
  m_secondsToNextBreak = secondsToNextBreak;
  m_cycle.reset();
  m_postponeData.reset();
}
int BreakScheduleState::secondsToNextBreak() const { return m_secondsToNextBreak; }
void BreakScheduleState::tickSecondsToNextBreak() { m_secondsToNextBreak--; }
void BreakScheduleState::resetSecondsToNextBreak(const BreakConfig& config) {
  m_secondsToNextBreak = config.smallEvery;
}
void BreakScheduleState::setSecondsToNextBreak(int secs) {
  m_secondsToNextBreak = secs;
}
void BreakScheduleState::refillSecondsToNextBreak(const BreakConfig& config) {
  if (m_secondsToNextBreak < config.smallEvery) {
    m_secondsToNextBreak = config.smallEvery;
  }
}
void BreakScheduleState::postpone(int secs) {
  m_secondsToNextBreak += secs;
  m_postponeData.plannedSecondsToPostpone = secs;
  m_postponeData.actualSecondsToNextBreakWhenBreak = 0;
}
bool BreakScheduleState::isPostponing() const { return m_postponeData.isPostponing(); }
int BreakScheduleState::secondsPostponed() const {
  return m_postponeData.secondsPostponed();
}
void BreakScheduleState::resetPostpone() { m_postponeData.reset(); }
void BreakScheduleState::earlyBreak() {
  if (m_postponeData.isPostponing()) {
    m_postponeData.actualSecondsToNextBreakWhenBreak = m_secondsToNextBreak;
  }
  m_secondsToNextBreak = 0;
}
bool BreakScheduleState::isBreakExtendedByPostpone() const {
  return m_postponeData.secondsPostponed() > 0;
}
const BreakCycleCounter& BreakScheduleState::cycle() const { return m_cycle; }
const PostponeData& BreakScheduleState::postponeData() const { return m_postponeData; }

bool FocusState::isActive() const { return m_isActive; }
int FocusState::cyclesRemaining() const { return m_cyclesRemaining; }
int FocusState::totalCycles() const { return m_totalCycles; }
bool FocusState::entryBreakDone() const { return m_entryBreakDone; }
int FocusState::spanId() const { return m_spanId; }
void FocusState::start(int totalCycles) {
  m_isActive = true;
  m_entryBreakDone = false;
  m_cyclesRemaining = totalCycles;
  m_totalCycles = totalCycles;
  m_cycle.reset();
}
void FocusState::end() { clear(); }
void FocusState::setCyclesRemaining(int cycles) { m_cyclesRemaining = cycles; }
void FocusState::setSpanId(int id) { m_spanId = id; }
const BreakCycleCounter& FocusState::cycle() const { return m_cycle; }
bool FocusState::advanceAfterCompletedBreak() {
  if (!m_isActive) return false;

  if (m_entryBreakDone) {
    m_cyclesRemaining--;
    if (m_cyclesRemaining <= 0) {
      clear();
      return true;
    }
  } else {
    m_entryBreakDone = true;
  }
  return false;
}
void FocusState::clear() {
  m_isActive = false;
  m_entryBreakDone = false;
  m_cyclesRemaining = 0;
  m_totalCycles = 0;
  m_spanId = -1;
  m_cycle.reset();
}

BreakScheduleState& AppData::schedule() { return m_schedule; }
const BreakScheduleState& AppData::schedule() const { return m_schedule; }
FocusState& AppData::focus() { return m_focus; }
const FocusState& AppData::focus() const { return m_focus; }

BreakConfig AppData::currentBreakConfig() const {
  if (m_focus.isActive()) {
    return {
        .smallEvery = preferences->focusSmallEvery->get(),
        .smallFor = preferences->focusSmallFor->get(),
        .bigEnabled = preferences->focusBigBreakEnabled->get(),
        .bigAfter = preferences->focusBigAfter->get(),
        .bigFor = preferences->focusBigFor->get(),
    };
  }
  return normalBreakConfig(preferences);
}
BreakCycleCounter& AppData::activeCycle() {
  return m_focus.isActive() ? m_focus.m_cycle : m_schedule.m_cycle;
}
const BreakCycleCounter& AppData::activeCycle() const {
  return m_focus.isActive() ? m_focus.m_cycle : m_schedule.m_cycle;
}
BreakType AppData::breakType() const {
  return activeCycle().breakType(currentBreakConfig());
}
int AppData::smallBreaksBeforeBigBreak() const {
  return activeCycle().smallBreaksBeforeBigBreak(currentBreakConfig());
}
int AppData::breakDuration() const {
  BreakConfig config = currentBreakConfig();
  int baseSeconds = breakType() == BreakType::Big ? config.bigFor : config.smallFor;
  PostponeImpact postponeImpact =
      PostponeRules::calculateImpact(config, m_schedule.secondsPostponed(),
                                     preferences->postponeExtendBreakPercent->get(), 0);
  return baseSeconds + postponeImpact.breakExtensionSeconds;
}
BreakCompletion AppData::completeBreak(BreakType completedBreakType) {
  BreakConfig config = currentBreakConfig();
  int cycleResetThresholdSeconds = std::max(0, config.bigFor - config.smallFor);
  BreakCompletion completion = {
      .completedBreakType = completedBreakType,
      .wasPostponed = m_schedule.secondsPostponed() > 0,
      .cycleResetThresholdSeconds = cycleResetThresholdSeconds,
  };

  activeCycle().recordCompletedBreak(completion.completedBreakType);
  if (m_focus.isActive()) {
    completion.focusCompleted = m_focus.advanceAfterCompletedBreak();
  }
  // Must come after focus clear: if focus just ended, currentBreakConfig()
  // returns the normal interval instead of the focus interval.
  BreakConfig nextConfig = currentBreakConfig();
  PostponeImpact postponeImpact =
      PostponeRules::calculateImpact(nextConfig, m_schedule.secondsPostponed(), 0,
                                     preferences->postponeShrinkNextPercent->get());
  completion.nextSessionBaseSeconds = nextConfig.smallEvery;
  completion.nextSessionAdjustedSeconds =
      completion.nextSessionBaseSeconds - postponeImpact.nextSessionShrinkSeconds;
  m_schedule.setSecondsToNextBreak(completion.nextSessionAdjustedSeconds);
  m_schedule.resetPostpone();
  return completion;
}
void AppData::resetBreakCycle() { activeCycle().reset(); }
void AppData::makeNextBreakBig() {
  activeCycle().makeNextBreakBig(currentBreakConfig());
}
void AppData::makeNextBreakLastSmallBeforeBig() {
  activeCycle().makeNextBreakLastSmallBeforeBig(currentBreakConfig());
}
void AppData::settlePostBreak(const BreakCompletion& pending, int idleSeconds) {
  bool resetCycle = pending.focusCompleted
                        ? idleSeconds > preferences->resetCycleAfterPause->get()
                        : (pending.completedBreakType == BreakType::Small &&
                           idleSeconds > pending.cycleResetThresholdSeconds);
  bool undoPostponeShrink =
      pending.wasPostponed && idleSeconds > preferences->resetCycleAfterPause->get();
  if (resetCycle) activeCycle().reset();
  m_schedule.setSecondsToNextBreak(undoPostponeShrink
                                       ? pending.nextSessionBaseSeconds
                                       : pending.nextSessionAdjustedSeconds);
}
void AppData::settlePauseAfterResume(int secondsPaused) {
  BreakConfig config = currentBreakConfig();
  int nextBreakDuration =
      (breakType() == BreakType::Big ? config.bigFor : config.smallFor);
  int secondsToNextBreakEnd = m_schedule.secondsToNextBreak() + nextBreakDuration;

  // If user was paused longer than the break duration or longer than
  // resetAfterPause, refill the break timer to avoid immediate breaks.
  if (secondsPaused > secondsToNextBreakEnd ||
      secondsPaused > preferences->resetAfterPause->get()) {
    m_schedule.refillSecondsToNextBreak(config);
  }
  // If the pause ran past the end of the would-be (postponed) break, the break is
  // considered taken: discard the postpone so its penalties (extended break, shrunk
  // next session) don't apply, and drop any postpone-added seconds so the next
  // session starts fresh.
  if (secondsPaused > secondsToNextBreakEnd && m_schedule.isPostponing()) {
    m_schedule.resetPostpone();
    if (m_schedule.secondsToNextBreak() > config.smallEvery) {
      m_schedule.setSecondsToNextBreak(config.smallEvery);
    }
  }
  // If user was paused longer than resetCycleAfterPause, reset the entire break
  // cycle.
  if (secondsPaused > preferences->resetCycleAfterPause->get()) {
    resetBreakCycle();
  }
}
bool PostponeData::isPostponing() const { return secondsPostponed() > 0; }
void PostponeData::reset() {
  plannedSecondsToPostpone = actualSecondsToNextBreakWhenBreak = 0;
}
int PostponeData::secondsPostponed() const {
  return std::max(0, plannedSecondsToPostpone - actualSecondsToNextBreakWhenBreak);
}
