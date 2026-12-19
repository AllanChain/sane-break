// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QPushButton>
#include <QSize>
#include <QWidget>

#include "app/widgets/pref-icons.h"

class QEnterEvent;
class QEvent;
class QFocusEvent;
class QPaintEvent;

class SidebarButton : public QPushButton {
  Q_OBJECT

 public:
  explicit SidebarButton(QWidget* parent = nullptr);

  void setTabIcon(PrefTabIcon icon);

  QSize sizeHint() const override;
  QSize minimumSizeHint() const override;

 protected:
  void paintEvent(QPaintEvent* event) override;
  void enterEvent(QEnterEvent* event) override;
  void leaveEvent(QEvent* event) override;
  void focusInEvent(QFocusEvent* event) override;
  void focusOutEvent(QFocusEvent* event) override;

 private:
  static constexpr int kHeight = 36;
  static constexpr int kLeadingPad = 12;
  static constexpr int kTrailingPad = 12;
  static constexpr int kIconSize = 18;
  static constexpr int kIconTextGap = 9;
  static constexpr qreal kCornerRadius = 8.0;

  PrefTabIcon m_icon = PrefTabIcon::Schedule;
  bool m_hovered = false;
  bool m_showFocusRing = false;
};
