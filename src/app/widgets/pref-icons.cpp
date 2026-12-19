// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "pref-icons.h"

#include <QColor>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPointF>
#include <QRectF>
#include <Qt>

void paintPrefTabIcon(QPainter& painter, const QRectF& rect, PrefTabIcon icon,
                      const QColor& color) {
  painter.save();
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.translate(rect.topLeft());
  painter.scale(rect.width() / 18.0, rect.height() / 18.0);

  QPen pen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
  painter.setPen(pen);
  painter.setBrush(Qt::NoBrush);

  switch (icon) {
    case PrefTabIcon::Schedule: {
      painter.drawEllipse(QRectF(2.25, 2.25, 13.5, 13.5));
      painter.drawLine(QPointF(9.0, 5.2), QPointF(9.0, 9.0));
      painter.drawLine(QPointF(9.0, 9.0), QPointF(11.8, 9.0));
      break;
    }
    case PrefTabIcon::Reminder: {
      painter.drawLine(QPointF(9.0, 2.0), QPointF(9.0, 3.1));
      QPainterPath bell;
      bell.moveTo(3.2, 12.6);
      bell.lineTo(14.8, 12.6);
      bell.cubicTo(13.8, 11.4, 13.4, 9.6, 13.4, 7.5);
      bell.arcTo(QRectF(4.6, 3.1, 8.8, 8.8), 0.0, 180.0);
      bell.cubicTo(4.6, 9.6, 4.2, 11.4, 3.2, 12.6);
      painter.drawPath(bell);
      painter.drawArc(QRectF(7.1, 11.4, 3.8, 3.8), 205 * 16, 130 * 16);
      break;
    }
    case PrefTabIcon::Interface: {
      painter.drawRoundedRect(QRectF(2.2, 3.0, 13.6, 9.2), 2.0, 2.0);
      painter.drawLine(QPointF(9.0, 12.2), QPointF(9.0, 14.8));
      painter.drawLine(QPointF(5.8, 14.8), QPointF(12.2, 14.8));
      break;
    }
    case PrefTabIcon::Pause: {
      painter.drawEllipse(QRectF(2.25, 2.25, 13.5, 13.5));
      painter.drawLine(QPointF(7.1, 6.2), QPointF(7.1, 11.8));
      painter.drawLine(QPointF(10.9, 6.2), QPointF(10.9, 11.8));
      break;
    }
    case PrefTabIcon::Sound: {
      QPainterPath speaker;
      speaker.moveTo(2.2, 6.7);
      speaker.lineTo(4.8, 6.7);
      speaker.lineTo(8.2, 3.6);
      speaker.lineTo(8.2, 14.4);
      speaker.lineTo(4.8, 11.3);
      speaker.lineTo(2.2, 11.3);
      speaker.closeSubpath();
      painter.drawPath(speaker);
      painter.drawArc(QRectF(5.2, 5.8, 6.4, 6.4), -50 * 16, 100 * 16);
      painter.drawArc(QRectF(2.6, 3.2, 11.6, 11.6), -50 * 16, 100 * 16);
      break;
    }
    case PrefTabIcon::General: {
      constexpr qreal kR = 1.8;
      // Row 1: knob at x=6.2, y=4.5
      painter.drawLine(QPointF(2.2, 4.5), QPointF(6.2 - kR, 4.5));
      painter.drawLine(QPointF(6.2 + kR, 4.5), QPointF(15.8, 4.5));
      painter.drawEllipse(QPointF(6.2, 4.5), kR, kR);
      // Row 2: knob at x=12.0, y=9.0
      painter.drawLine(QPointF(2.2, 9.0), QPointF(12.0 - kR, 9.0));
      painter.drawLine(QPointF(12.0 + kR, 9.0), QPointF(15.8, 9.0));
      painter.drawEllipse(QPointF(12.0, 9.0), kR, kR);
      // Row 3: knob at x=7.8, y=13.5
      painter.drawLine(QPointF(2.2, 13.5), QPointF(7.8 - kR, 13.5));
      painter.drawLine(QPointF(7.8 + kR, 13.5), QPointF(15.8, 13.5));
      painter.drawEllipse(QPointF(7.8, 13.5), kR, kR);
      break;
    }
    case PrefTabIcon::About: {
      painter.drawEllipse(QRectF(2.25, 2.25, 13.5, 13.5));
      painter.drawLine(QPointF(9.0, 8.2), QPointF(9.0, 12.4));
      painter.setPen(Qt::NoPen);
      painter.setBrush(color);
      painter.drawEllipse(QPointF(9.0, 5.7), 0.95, 0.95);
      break;
    }
  }

  painter.restore();
}
