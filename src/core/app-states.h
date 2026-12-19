// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QString>
#include <algorithm>
#include <variant>

#include "core/app-data.h"
#include "core/flags.h"

namespace AppState {
enum StateID { Normal, Paused, Break, PostBreakIdle, Meeting };
}

struct NormalState {};

struct PausedState {
  PauseReasons reasons = {};
  int secondsPaused = 0;
  QString currentSpanType = {};
  PauseReasons currentSpanReasons = {};
};

struct BreakPromptPhase {
  int spanId = -1;
};

struct BreakFullScreenPhase {};

using BreakPhase = std::variant<std::monostate, BreakPromptPhase, BreakFullScreenPhase>;

struct BreakState {
  BreakType type = BreakType::Small;
  BreakPhase phase = std::monostate{};
  int totalSeconds = 0;
  int remainingSeconds = 0;
  int secondsToForceBreak = 0;
  int numberForceBreakExits = 0;
  bool hasDeferredForceBreak = false;

  void initTiming(int totalSecs, int flashFor) {
    remainingSeconds = totalSeconds = totalSecs;
    secondsToForceBreak = flashFor;
    numberForceBreakExits = 0;
  }

  bool isForceBreak() const { return secondsToForceBreak <= 0; }

  void deferForceBreak(int minSeconds = 30) {
    if (hasDeferredForceBreak || isForceBreak()) return;
    hasDeferredForceBreak = true;
    secondsToForceBreak = std::max(minSeconds, secondsToForceBreak);
  }
};

struct PostBreakIdleState {
  BreakCompletion pending = {};
  int idleSeconds = 0;
  bool keepWindowOpen = false;
  PauseReasons pauseReasons = PauseReason::Idle;
};

struct MeetingState {
  int secondsRemaining = 0;
  int totalSeconds = 0;
  QString reason = {};
};

using AppStateVariant = std::variant<NormalState, PausedState, BreakState,
                                     PostBreakIdleState, MeetingState>;

AppState::StateID appStateID(const AppStateVariant& state);
