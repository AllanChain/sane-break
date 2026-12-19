// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sidebar-button.h"

#include <QColor>
#include <QEnterEvent>
#include <QEvent>
#include <QFocusEvent>
#include <QFont>
#include <QFontMetrics>
#include <QPaintEvent>
#include <QPainter>
#include <QPalette>
#include <QPen>
#include <QRect>
#include <QRectF>
#include <QSize>
#include <QSizePolicy>
#include <QStyle>
#include <Qt>

#include "app/widgets/pref-theme.h"

SidebarButton::SidebarButton(QWidget* parent) : QPushButton(parent) {
  setAttribute(Qt::WA_Hover, true);
  setCursor(Qt::PointingHandCursor);
  setCheckable(true);
  setFlat(true);
  setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  setFixedHeight(kHeight);
}

void SidebarButton::setTabIcon(PrefTabIcon icon) {
  if (m_icon == icon) return;
  m_icon = icon;
  update();
}

QSize SidebarButton::sizeHint() const {
  QFont boldFont = font();
  boldFont.setWeight(QFont::DemiBold);
  const int textWidth =
      QFontMetrics(boldFont).size(Qt::TextShowMnemonic, text()).width();
  const int width =
      qMax(120, kLeadingPad + kIconSize + kIconTextGap + textWidth + kTrailingPad);
  return QSize(width, kHeight);
}

QSize SidebarButton::minimumSizeHint() const { return sizeHint(); }

void SidebarButton::enterEvent(QEnterEvent* event) {
  m_hovered = true;
  update();
  QPushButton::enterEvent(event);
}

void SidebarButton::leaveEvent(QEvent* event) {
  m_hovered = false;
  update();
  QPushButton::leaveEvent(event);
}

void SidebarButton::focusInEvent(QFocusEvent* event) {
  m_showFocusRing = PrefTheme::isKeyboardFocusReason(event->reason());
  QPushButton::focusInEvent(event);
  update();
}

void SidebarButton::focusOutEvent(QFocusEvent* event) {
  m_showFocusRing = false;
  QPushButton::focusOutEvent(event);
  update();
}

void SidebarButton::paintEvent(QPaintEvent* /*event*/) {
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing, true);

  const bool rtl = layoutDirection() == Qt::RightToLeft;
  const bool checked = isChecked();
  const bool hovered = m_hovered;
  const bool pressed = isDown();
  const bool isDark = PrefTheme::isDark(palette());

  const QColor accent = PrefTheme::accent(isDark);
  const QColor activeIconColor = PrefTheme::activeIcon(isDark);

  const QRectF pillRect = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);

  if (checked) {
    const QColor bg =
        isDark ? QColor(255, 255, 255, 20) : palette().color(QPalette::Base);
    const QColor border = isDark ? QColor(255, 255, 255, 26) : QColor(0, 0, 0, 18);
    painter.setPen(QPen(border, 1.0));
    painter.setBrush(bg);
    painter.drawRoundedRect(pillRect, kCornerRadius, kCornerRadius);

    // Leading accent indicator pill.
    constexpr qreal kBarWidth = 3.0;
    constexpr qreal kBarHeight = 16.0;
    constexpr qreal kBarInset = 3.5;
    const qreal barX = rtl ? (width() - kBarInset - kBarWidth) : kBarInset;
    const qreal barY = (height() - kBarHeight) / 2.0;
    painter.setPen(Qt::NoPen);
    painter.setBrush(accent);
    painter.drawRoundedRect(QRectF(barX, barY, kBarWidth, kBarHeight), 1.5, 1.5);
  } else if (pressed) {
    const QColor bg = isDark ? QColor(255, 255, 255, 18) : QColor(0, 0, 0, 16);
    painter.setPen(Qt::NoPen);
    painter.setBrush(bg);
    painter.drawRoundedRect(pillRect, kCornerRadius, kCornerRadius);
  } else if (hovered) {
    const QColor bg = isDark ? QColor(255, 255, 255, 12) : QColor(0, 0, 0, 10);
    painter.setPen(Qt::NoPen);
    painter.setBrush(bg);
    painter.drawRoundedRect(pillRect, kCornerRadius, kCornerRadius);
  }

  if (m_showFocusRing && hasFocus()) {
    QColor focusColor = accent;
    focusColor.setAlpha(130);
    painter.setPen(QPen(focusColor, 1.5));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(pillRect.adjusted(0.5, 0.5, -0.5, -0.5),
                            kCornerRadius - 0.5, kCornerRadius - 0.5);
  }

  // Paint uniform 18x18 vector icon centered vertically.
  QColor iconColor = palette().color(QPalette::WindowText);
  if (checked) {
    iconColor = activeIconColor;
  } else if (hovered || pressed) {
    iconColor.setAlpha(215);
  } else {
    iconColor.setAlpha(isDark ? 185 : 175);
  }

  const qreal iconX = rtl ? (width() - kLeadingPad - kIconSize) : kLeadingPad;
  const qreal iconY = (height() - kIconSize) / 2.0;
  paintPrefTabIcon(painter, QRectF(iconX, iconY, kIconSize, kIconSize), m_icon,
                   iconColor);

  // Paint button text aligned cleanly after the icon gap.
  const int textOffset = kLeadingPad + kIconSize + kIconTextGap;
  const QRect textRect =
      rtl ? QRect(kTrailingPad, 0, width() - textOffset - kTrailingPad, height())
          : QRect(textOffset, 0, width() - textOffset - kTrailingPad, height());

  QFont labelFont = font();
  labelFont.setWeight(checked ? QFont::DemiBold : QFont::Normal);
  painter.setFont(labelFont);

  QColor textColor = palette().color(QPalette::WindowText);
  if (!checked) textColor.setAlpha(225);
  painter.setPen(textColor);

  const int mnemonicFlag =
      style()->styleHint(QStyle::SH_UnderlineShortcut, nullptr, this)
          ? Qt::TextShowMnemonic
          : Qt::TextHideMnemonic;
  const int align =
      (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter | mnemonicFlag;
  const QFontMetrics metrics(labelFont);
  const QString displayText =
      metrics.size(Qt::TextShowMnemonic, text()).width() > textRect.width()
          ? metrics.elidedText(text(), Qt::ElideRight, textRect.width())
          : text();
  painter.drawText(textRect, align, displayText);
}
