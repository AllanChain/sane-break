// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QRectF>

class QPainter;

enum class PrefTabIcon {
  Schedule,
  Reminder,
  Interface,
  Pause,
  Sound,
  General,
  About,
};

void paintPrefTabIcon(QPainter& painter, const QRectF& rect, PrefTabIcon icon,
                      const QColor& color);
