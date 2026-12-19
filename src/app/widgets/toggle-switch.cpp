// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "toggle-switch.h"

#include <QAbstractAnimation>
#include <QColor>
#include <QEasingCurve>
#include <QEnterEvent>
#include <QEvent>
#include <QFocusEvent>
#include <QFontMetrics>
#include <QPaintEvent>
#include <QPainter>
#include <QPalette>
#include <QPen>
#include <QRect>
#include <QRectF>
#include <QShowEvent>
#include <QSize>
#include <QSizePolicy>
#include <QStyle>
#include <QVariantAnimation>
#include <Qt>

#include "app/widgets/pref-theme.h"

ToggleSwitch::ToggleSwitch(QWidget* parent) : ToggleSwitch(QString(), parent) {}

ToggleSwitch::ToggleSwitch(const QString& text, QWidget* parent)
    : QCheckBox(text, parent) {
  setAttribute(Qt::WA_Hover, true);
  setCursor(Qt::PointingHandCursor);
  setFocusPolicy(Qt::StrongFocus);

  QSizePolicy sp(QSizePolicy::Expanding, QSizePolicy::Preferred);
  sp.setHeightForWidth(true);
  setSizePolicy(sp);

  m_offset = isChecked() ? 1.0 : 0.0;
  m_animation = new QVariantAnimation(this);
  m_animation->setDuration(130);
  m_animation->setEasingCurve(QEasingCurve::OutCubic);
  connect(m_animation, &QVariantAnimation::valueChanged, this,
          [this](const QVariant& value) {
            m_offset = value.toReal();
            update();
          });
  connect(this, &QCheckBox::toggled, this, [this](bool) { syncOffset(isVisible()); });
}

void ToggleSwitch::snapToState() { syncOffset(false); }

void ToggleSwitch::checkStateSet() {
  QCheckBox::checkStateSet();
  syncOffset(isVisible());
}

void ToggleSwitch::syncOffset(bool animate) {
  const qreal target = isChecked() ? 1.0 : 0.0;
  if (!animate) {
    m_animation->stop();
    m_offset = target;
    update();
    return;
  }
  if (m_animation->state() == QAbstractAnimation::Running &&
      qFuzzyCompare(m_animation->endValue().toReal(), target)) {
    return;
  }
  if (qFuzzyCompare(m_offset, target)) {
    m_animation->stop();
    return;
  }
  m_animation->stop();
  m_animation->setStartValue(m_offset);
  m_animation->setEndValue(target);
  m_animation->start();
}

int ToggleSwitch::wrappedTextHeight(int width) const {
  if (text().isEmpty()) return kCompactHeight;
  const int availableWidth = qMax(40, width - kTrackWidth - kTextGap - kTrackMargin);
  const QRect bounds = fontMetrics().boundingRect(
      0, 0, availableWidth, 10000, Qt::TextWordWrap | Qt::TextShowMnemonic, text());
  return bounds.height();
}

QSize ToggleSwitch::sizeHint() const {
  if (text().isEmpty()) {
    return QSize(kCompactWidth, kCompactHeight);
  }
  const int textWidth = fontMetrics().size(Qt::TextShowMnemonic, text()).width();
  const int textHeight = fontMetrics().height();
  return QSize(textWidth + kTextGap + kTrackWidth + kTrackMargin,
               qMax(kCompactHeight, textHeight + 4));
}

QSize ToggleSwitch::minimumSizeHint() const {
  if (text().isEmpty()) {
    return QSize(kCompactWidth, kCompactHeight);
  }
  // Allow layouts to shrink us narrow enough for text wrapping to kick in.
  const int minWidth = kTrackWidth + kTextGap + kTrackMargin + 80;
  const int height = qMax(kCompactHeight, fontMetrics().height() + 4);
  return QSize(minWidth, height);
}

bool ToggleSwitch::hasHeightForWidth() const { return !text().isEmpty(); }

int ToggleSwitch::heightForWidth(int width) const {
  if (text().isEmpty()) return kCompactHeight;
  return qMax(kCompactHeight, wrappedTextHeight(width) + 4);
}

bool ToggleSwitch::hitButton(const QPoint& pos) const { return rect().contains(pos); }

void ToggleSwitch::enterEvent(QEnterEvent* event) {
  m_hovered = true;
  update();
  QCheckBox::enterEvent(event);
}

void ToggleSwitch::leaveEvent(QEvent* event) {
  m_hovered = false;
  update();
  QCheckBox::leaveEvent(event);
}

void ToggleSwitch::focusInEvent(QFocusEvent* event) {
  m_showFocusRing = PrefTheme::isKeyboardFocusReason(event->reason());
  QCheckBox::focusInEvent(event);
  update();
}

void ToggleSwitch::focusOutEvent(QFocusEvent* event) {
  m_showFocusRing = false;
  QCheckBox::focusOutEvent(event);
  update();
}

void ToggleSwitch::changeEvent(QEvent* event) {
  if (event->type() == QEvent::EnabledChange && !isEnabled()) {
    m_hovered = false;
  }
  QCheckBox::changeEvent(event);
}

void ToggleSwitch::showEvent(QShowEvent* event) {
  syncOffset(false);
  QCheckBox::showEvent(event);
}

void ToggleSwitch::paintEvent(QPaintEvent* /*event*/) {
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing, true);

  const bool rtl = layoutDirection() == Qt::RightToLeft;
  const bool enabled = isEnabled();
  const bool hovered = enabled && m_hovered;
  const bool isDark = PrefTheme::isDark(palette());

  // Position the track pill.
  qreal trackX = 0.0;
  if (text().isEmpty()) {
    trackX = (width() - kTrackWidth) / 2.0;
  } else if (rtl) {
    trackX = kTrackMargin;
  } else {
    trackX = width() - kTrackWidth - kTrackMargin;
  }
  const qreal trackY = (height() - kTrackHeight) / 2.0;
  const QRectF trackRect(trackX, trackY, kTrackWidth, kTrackHeight);
  const qreal radius = kTrackHeight / 2.0;

  // Compute interpolated track color.
  QColor offColor = isDark ? QColor(255, 255, 255, 58) : QColor(0, 0, 0, 52);
  QColor onColor = PrefTheme::accent(isDark);
  if (hovered) {
    offColor = isDark ? QColor(255, 255, 255, 76) : QColor(0, 0, 0, 68);
    onColor = PrefTheme::accentHover(isDark);
  }
  auto lerp = [](qreal a, qreal b, qreal t) { return a + (b - a) * t; };
  const QColor trackColor =
      QColor::fromRgbF(lerp(offColor.redF(), onColor.redF(), m_offset),
                       lerp(offColor.greenF(), onColor.greenF(), m_offset),
                       lerp(offColor.blueF(), onColor.blueF(), m_offset),
                       lerp(offColor.alphaF(), onColor.alphaF(), m_offset));

  painter.save();
  if (!enabled) painter.setOpacity(0.45);

  // Focus ring around the track pill (keyboard focus only).
  if (m_showFocusRing && hasFocus() && enabled) {
    QColor focusColor = onColor;
    focusColor.setAlpha(110);
    painter.setPen(QPen(focusColor, 1.5));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(trackRect.adjusted(-1.5, -1.5, 1.5, 1.5), radius + 1.5,
                            radius + 1.5);
  }

  // Track pill.
  painter.setPen(Qt::NoPen);
  painter.setBrush(trackColor);
  painter.drawRoundedRect(trackRect, radius, radius);

  // Knob position mirrors in RTL.
  const qreal travel = kTrackWidth - kKnobSize - 2 * kKnobInset;
  const qreal visualOffset = rtl ? (1.0 - m_offset) : m_offset;
  const qreal knobX = trackX + kKnobInset + travel * visualOffset;
  const qreal knobY = trackY + kKnobInset;
  const QRectF knobRect(knobX, knobY, kKnobSize, kKnobSize);

  // Subtle drop shadow under knob.
  painter.setBrush(QColor(0, 0, 0, isDark ? 65 : 30));
  painter.drawEllipse(knobRect.translated(0.0, 1.0));

  // Knob body and hairline rim.
  painter.setBrush(Qt::white);
  painter.setPen(QPen(QColor(0, 0, 0, isDark ? 48 : 32), 0.75));
  painter.drawEllipse(knobRect);
  painter.restore();

  // Draw wrapped row label text on the leading side when present.
  if (!text().isEmpty()) {
    const int textWidth = qMax(0, width() - kTrackWidth - kTextGap - kTrackMargin);
    const QRect textRect =
        rtl ? QRect(kTrackWidth + kTextGap + kTrackMargin, 0, textWidth, height())
            : QRect(0, 0, textWidth, height());
    const QColor textColor = palette().color(
        enabled ? QPalette::Active : QPalette::Disabled, QPalette::WindowText);
    painter.setPen(textColor);
    const int mnemonicFlag =
        style()->styleHint(QStyle::SH_UnderlineShortcut, nullptr, this)
            ? Qt::TextShowMnemonic
            : Qt::TextHideMnemonic;
    const int align = (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter |
                      Qt::TextWordWrap | mnemonicFlag;
    painter.drawText(textRect, align, text());
  }
}
