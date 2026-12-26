// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "core/flags.h"
#include "core/preferences.h"

struct BreakConfig {
  int smallEvery = 0;
  int smallFor = 0;
  bool bigEnabled = false;
  int bigAfter = 0;
  int bigFor = 0;
};

struct PostponeData {
  int plannedSecondsToPostpone = 0;
  // Seconds to next break when the break happens.
  // Typically 0 but may be larger than 0 if having the break before the planned time.
  int actualSecondsToNextBreakWhenBreak = 0;
  bool isPostponing() const;
  int secondsPostponed() const;
  void reset();
};

struct PostponeImpact {
  int breakExtensionSeconds = 0;
  int nextSessionShrinkSeconds = 0;
};

namespace PostponeRules {
int maxPostponeMinutes(SanePreferences* preferences);
PostponeImpact calculateImpact(const BreakConfig& config, int postponedSeconds,
                               int extendBreakPercent, int shrinkNextPercent);
PostponeImpact calculateImpact(SanePreferences* preferences, int postponedSeconds);
}  // namespace PostponeRules

class BreakCycleCounter {
 public:
  int smallBreaksBeforeBigBreak(const BreakConfig& config) const;
  BreakType breakType(const BreakConfig& config) const;

  void reset();
  void makeNextBreakBig(const BreakConfig& config);
  void makeNextBreakLastSmallBeforeBig(const BreakConfig& config);
  void recordCompletedBreak(BreakType completedBreakType);

 private:
  int m_completedSmallBreaks = 0;
};

class BreakScheduleState {
 public:
  void init(int secondsToNextBreak);

  int secondsToNextBreak() const;
  void tickSecondsToNextBreak();
  void resetSecondsToNextBreak(const BreakConfig& config);
  void setSecondsToNextBreak(int secs);
  void refillSecondsToNextBreak(const BreakConfig& config);

  void postpone(int secs);
  bool isPostponing() const;
  int secondsPostponed() const;
  void resetPostpone();
  void earlyBreak();
  bool isBreakExtendedByPostpone() const;

  const BreakCycleCounter& cycle() const;
  const PostponeData& postponeData() const;

 protected:
  friend class AppData;

  BreakCycleCounter m_cycle;
  int m_secondsToNextBreak = 0;
  PostponeData m_postponeData;
};

class FocusState {
 public:
  bool isActive() const;
  int cyclesRemaining() const;
  int totalCycles() const;
  bool entryBreakDone() const;
  int spanId() const;

  void start(int totalCycles);
  void end();
  void setCyclesRemaining(int cycles);
  void setSpanId(int id);

  const BreakCycleCounter& cycle() const;
  bool advanceAfterCompletedBreak();

 protected:
  friend class AppData;
  void clear();

  bool m_isActive = false;
  bool m_entryBreakDone = false;
  int m_cyclesRemaining = 0;
  int m_totalCycles = 0;
  int m_spanId = -1;
  BreakCycleCounter m_cycle;
};

struct BreakCompletion {
  BreakType completedBreakType = BreakType::Small;
  bool focusCompleted = false;
  bool wasPostponed = false;
  int cycleResetThresholdSeconds = 0;
  int nextSessionBaseSeconds = 0;
  int nextSessionAdjustedSeconds = 0;
};

// Cross-state persistent domain data for break scheduling, cycles, postpone, and focus.
class AppData {
 public:
  explicit AppData(SanePreferences* preferences);

  BreakScheduleState& schedule();
  const BreakScheduleState& schedule() const;
  FocusState& focus();
  const FocusState& focus() const;

  BreakConfig currentBreakConfig() const;
  BreakType breakType() const;
  int smallBreaksBeforeBigBreak() const;
  int breakDuration() const;
  BreakCompletion completeBreak(BreakType completedBreakType);
  void resetBreakCycle();
  void makeNextBreakBig();
  void makeNextBreakLastSmallBeforeBig();
  void settlePostBreak(const BreakCompletion& pending, int idleSeconds);
  // Called when a pause ends: refills the countdown when the pause was long enough
  // to cover the would-be break (or exceeded resetAfterPause), discards an active
  // postpone whose break was covered by the pause, and resets the break cycle for
  // very long pauses.
  void settlePauseAfterResume(int secondsPaused);

 protected:
  BreakCycleCounter& activeCycle();
  const BreakCycleCounter& activeCycle() const;

  BreakScheduleState m_schedule;
  FocusState m_focus;
  SanePreferences* preferences;
};
