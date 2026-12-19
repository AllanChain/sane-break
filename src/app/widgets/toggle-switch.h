// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QCheckBox>
#include <QPoint>
#include <QSize>
#include <QString>
#include <QWidget>

class QEnterEvent;
class QEvent;
class QFocusEvent;
class QPaintEvent;
class QShowEvent;
class QVariantAnimation;

class ToggleSwitch : public QCheckBox {
  Q_OBJECT

 public:
  explicit ToggleSwitch(QWidget* parent = nullptr);
  explicit ToggleSwitch(const QString& text, QWidget* parent = nullptr);

  void snapToState();

  QSize sizeHint() const override;
  QSize minimumSizeHint() const override;
  bool hasHeightForWidth() const override;
  int heightForWidth(int width) const override;

 protected:
  bool hitButton(const QPoint& pos) const override;
  void checkStateSet() override;
  void paintEvent(QPaintEvent* event) override;
  void enterEvent(QEnterEvent* event) override;
  void leaveEvent(QEvent* event) override;
  void focusInEvent(QFocusEvent* event) override;
  void focusOutEvent(QFocusEvent* event) override;
  void changeEvent(QEvent* event) override;
  void showEvent(QShowEvent* event) override;

 private:
  static constexpr int kTrackWidth = 38;
  static constexpr int kTrackHeight = 22;
  static constexpr int kKnobSize = 16;
  static constexpr int kKnobInset = 3;
  static constexpr int kTrackMargin = 3;
  static constexpr int kTextGap = 12;
  static constexpr int kCompactWidth = kTrackWidth + 2 * kTrackMargin;
  static constexpr int kCompactHeight = 28;

  void syncOffset(bool animate);
  int wrappedTextHeight(int width) const;

  QVariantAnimation* m_animation = nullptr;
  qreal m_offset = 0.0;
  bool m_hovered = false;
  bool m_showFocusRing = false;
};
