// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "stepped-slider.h"

#include <QColor>
#include <QEnterEvent>
#include <QEvent>
#include <QFocusEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QPalette>
#include <QPen>
#include <QPoint>
#include <QPointF>
#include <QRect>
#include <QRectF>
#include <QSize>
#include <QSlider>
#include <QStyle>
#include <QStyleOptionSlider>
#include <Qt>

#include "app/widgets/pref-theme.h"

SteppedSlider::SteppedSlider(QWidget* parent) : QSlider(parent) {
  setTickPosition(QSlider::NoTicks);
  setAttribute(Qt::WA_Hover, true);
  setCursor(Qt::PointingHandCursor);
  setFocusPolicy(Qt::StrongFocus);
}

QSize SteppedSlider::sizeHint() const {
  if (orientation() == Qt::Horizontal) {
    return QSize(140, 24);
  }
  return QSize(24, 140);
}

QSize SteppedSlider::minimumSizeHint() const {
  if (orientation() == Qt::Horizontal) {
    return QSize(80, 24);
  }
  return QSize(24, 80);
}

void SteppedSlider::setValueForce(int value) {
  if (value >= minimum() && value <= maximum()) {
    setValue(value);
  } else if (value < minimum()) {
    setMinimum(value);
    setValue(value);
  } else if (value > maximum()) {
    setMaximum(value);
    setValue(value);
  }
}

void SteppedSlider::enterEvent(QEnterEvent* event) {
  m_hovered = true;
  update();
  QSlider::enterEvent(event);
}

void SteppedSlider::leaveEvent(QEvent* event) {
  m_hovered = false;
  update();
  QSlider::leaveEvent(event);
}

void SteppedSlider::focusInEvent(QFocusEvent* event) {
  m_showFocusRing = PrefTheme::isKeyboardFocusReason(event->reason());
  QSlider::focusInEvent(event);
  update();
}

void SteppedSlider::focusOutEvent(QFocusEvent* event) {
  m_showFocusRing = false;
  QSlider::focusOutEvent(event);
  update();
}

void SteppedSlider::changeEvent(QEvent* event) {
  if (event->type() == QEvent::EnabledChange && !isEnabled()) {
    m_hovered = false;
    setSliderDown(false);
  }
  QSlider::changeEvent(event);
}

void SteppedSlider::mousePressEvent(QMouseEvent* event) {
  if (event->button() == Qt::LeftButton) {
    setSliderDown(true);
    setValue(calculateValueFromPosition(event->pos()));
    update();
    event->accept();
  } else {
    QSlider::mousePressEvent(event);
  }
}

void SteppedSlider::mouseMoveEvent(QMouseEvent* event) {
  if (event->buttons() & Qt::LeftButton) {
    setValue(calculateValueFromPosition(event->pos()));
    event->accept();
  } else {
    QSlider::mouseMoveEvent(event);
  }
}

void SteppedSlider::mouseReleaseEvent(QMouseEvent* event) {
  if (event->button() == Qt::LeftButton && isSliderDown()) {
    setSliderDown(false);
    update();
    event->accept();
  } else {
    QSlider::mouseReleaseEvent(event);
  }
}

void SteppedSlider::paintEvent(QPaintEvent* event) {
  if (orientation() != Qt::Horizontal) {
    QSlider::paintEvent(event);
    return;
  }

  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing, true);

  const bool enabled = isEnabled();
  const bool isDark = PrefTheme::isDark(palette());
  const bool rtl = layoutDirection() == Qt::RightToLeft;
  const bool flipped = rtl != invertedAppearance();

  const qreal trackLeft = kThumbMargin;
  const qreal trackRight = width() - kThumbMargin;
  const qreal trackLength = qMax(0.0, trackRight - trackLeft);
  const qreal trackHeight = 4.0;
  const qreal centerY = height() / 2.0;
  const qreal trackTop = centerY - trackHeight / 2.0;

  const int range = maximum() - minimum();
  const qreal ratio =
      range > 0 ? qBound(0.0, static_cast<qreal>(value() - minimum()) / range, 1.0)
                : 0.0;
  const qreal thumbX =
      flipped ? (trackRight - ratio * trackLength) : (trackLeft + ratio * trackLength);

  QColor trackColor = isDark ? QColor(255, 255, 255, 36) : QColor(0, 0, 0, 30);
  QColor accentColor = PrefTheme::accent(isDark);
  if (!enabled) {
    accentColor = isDark ? QColor(255, 255, 255, 68) : QColor(0, 0, 0, 62);
    trackColor = isDark ? QColor(255, 255, 255, 20) : QColor(0, 0, 0, 18);
  }

  // Unfilled track.
  painter.setPen(Qt::NoPen);
  painter.setBrush(trackColor);
  painter.drawRoundedRect(QRectF(trackLeft, trackTop, trackLength, trackHeight),
                          trackHeight / 2.0, trackHeight / 2.0);

  // Filled portion from leading edge to thumb center.
  const qreal fillStart = flipped ? thumbX : trackLeft;
  const qreal fillWidth = flipped ? (trackRight - thumbX) : (thumbX - trackLeft);
  if (fillWidth > 0.0) {
    painter.setBrush(accentColor);
    painter.drawRoundedRect(QRectF(fillStart, trackTop, fillWidth, trackHeight),
                            trackHeight / 2.0, trackHeight / 2.0);
  }

  // Circular thumb.
  const bool pressed = isSliderDown();
  const qreal thumbRadius = (enabled && (m_hovered || pressed)) ? 8.5 : 7.5;
  const QPointF thumbCenter(thumbX, centerY);

  if (enabled && (pressed || (m_showFocusRing && hasFocus()))) {
    QColor ringColor = accentColor;
    ringColor.setAlpha(75);
    painter.setPen(Qt::NoPen);
    painter.setBrush(ringColor);
    painter.drawEllipse(thumbCenter, thumbRadius + 3.0, thumbRadius + 3.0);
  }

  // Subtle drop shadow under thumb.
  if (enabled) {
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, isDark ? 80 : 28));
    painter.drawEllipse(thumbCenter + QPointF(0.0, 1.0), thumbRadius, thumbRadius);
  }

  QColor thumbFill = enabled ? QColor(Qt::white)
                             : (isDark ? QColor(120, 120, 120) : QColor(235, 235, 235));
  QColor thumbBorder = QColor(0, 0, 0, isDark ? 110 : 48);
  if (!enabled) thumbBorder.setAlpha(isDark ? 70 : 30);

  painter.setBrush(thumbFill);
  painter.setPen(QPen(thumbBorder, 1.0));
  painter.drawEllipse(thumbCenter, thumbRadius, thumbRadius);
}

int SteppedSlider::calculateValueFromPosition(const QPoint& pos) const {
  const int min = minimum();
  const int max = maximum();
  const int step = singleStep();
  const int range = max - min;
  if (range <= 0) return min;

  if (orientation() == Qt::Horizontal) {
    const int sliderLength = width() - 2 * kThumbMargin;
    if (sliderLength <= 0) return min;
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    const bool flipped = rtl != invertedAppearance();
    const int rawX = pos.x() - kThumbMargin;
    const int effectiveX = flipped ? (sliderLength - rawX) : rawX;
    int val = min + qRound((static_cast<qreal>(effectiveX) * range) / sliderLength);
    val = qBound(min, val, max);
    if (step > 1) {
      val = qRound(static_cast<qreal>(val - min) / step) * step + min;
      val = qBound(min, val, max);
    }
    return val;
  } else {
    QStyleOptionSlider opt;
    initStyleOption(&opt);
    const QRect handleRect =
        style()->subControlRect(QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, this);
    const int handleHeight = handleRect.height();
    const int sliderLength = height() - handleHeight;
    if (sliderLength <= 0) return min;
    const int rawY = pos.y() - handleHeight / 2;
    const int effectiveY = invertedAppearance() ? rawY : (sliderLength - rawY);
    int val = min + qRound((static_cast<qreal>(effectiveY) * range) / sliderLength);
    val = qBound(min, val, max);
    if (step > 1) {
      val = qRound(static_cast<qreal>(val - min) / step) * step + min;
      val = qBound(min, val, max);
    }
    return val;
  }
}
