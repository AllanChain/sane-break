// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QPalette>
#include <Qt>

namespace PrefTheme {

inline bool isDark(const QPalette& palette) {
  return palette.color(QPalette::Window).lightness() < 128;
}

inline QColor accent(bool dark) {
  return dark ? QColor(0x22, 0xc5, 0x5e) : QColor(0x16, 0xa3, 0x4a);
}

inline QColor accentHover(bool dark) {
  return dark ? QColor(0x4a, 0xde, 0x80) : QColor(0x15, 0x80, 0x3d);
}

inline QColor accentPressed(bool dark) {
  return dark ? QColor(0x15, 0x80, 0x3d) : QColor(0x16, 0x65, 0x34);
}

inline QColor activeIcon(bool dark) {
  return dark ? QColor(0x4a, 0xde, 0x80) : QColor(0x16, 0xa3, 0x4a);
}

inline bool isKeyboardFocusReason(Qt::FocusReason reason) {
  return reason == Qt::TabFocusReason || reason == Qt::BacktabFocusReason ||
         reason == Qt::ShortcutFocusReason;
}

}  // namespace PrefTheme
