// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QMouseEvent>
#include <QPoint>
#include <QSize>
#include <QSlider>
#include <QWidget>

class QEnterEvent;
class QEvent;
class QFocusEvent;
class QPaintEvent;

class SteppedSlider : public QSlider {
  Q_OBJECT

 public:
  SteppedSlider(QWidget* parent = nullptr);

  QSize sizeHint() const override;
  QSize minimumSizeHint() const override;

 public slots:
  void setValueForce(int value);

 protected:
  void paintEvent(QPaintEvent* event) override;
  void enterEvent(QEnterEvent* event) override;
  void leaveEvent(QEvent* event) override;
  void focusInEvent(QFocusEvent* event) override;
  void focusOutEvent(QFocusEvent* event) override;
  void changeEvent(QEvent* event) override;
  void mousePressEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;

 private:
  static constexpr int kThumbMargin = 12;

  int calculateValueFromPosition(const QPoint& pos) const;

  bool m_hovered = false;
  bool m_showFocusRing = false;
};
