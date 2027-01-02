// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2027 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QAbstractAnimation>
#include <QColor>
#include <QGraphicsOpacityEffect>
#include <QLabel>
#include <QList>
#include <QMainWindow>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QRect>
#include <QScreen>
#include <QSequentialAnimationGroup>
#include <QString>
#include <QTimer>
#include <QWidget>
#include <QWindow>

#include "core/break-windows.h"

namespace Ui {
class BreakReminder;
}

class BreakWindow : public QMainWindow {
  Q_OBJECT
  Q_PROPERTY(QColor color READ color WRITE setColor)

 public:
  BreakWindow(BreakWindowData data, QWidget* parent = nullptr);
  ~BreakWindow() = default;
  static const int SMALL_WINDOW_WIDTH;
  static const int SMALL_WINDOW_HEIGHT;

  void setTime(int remainingTime, QString estimatedEndTime, bool animate = true);
  void setClock(QString hourMinite);
  void showFullScreen(bool animate = true);
  void showFlashPrompt();
  void showButtons(AbstractBreakWindows::Buttons buttons, bool show = true);

  void initSize(QScreen* screen);
  // Raw screen identity captured in initSize. QWidget::screen() is unreliable after
  // a screen is removed (Qt migrates windows to the primary screen), so we match by
  // this pointer instead. Never dereference a screen that has been removed.
  QScreen* screenIdentity() const { return m_screen; }
  bool matchesScreenState(QScreen* screen) const;
  QColor color() const;
  void setColor(const QColor& color);

 signals:
  void lockScreenRequested();
  void exitForceBreakRequested();
  void pauseMediaRequested();

 private:
  QRect screenRect(QScreen* screen) const;

  Ui::BreakReminder* ui;
  QWidget* mainWidget;
  QColor backgroundColor;
  BreakWindowData m_data;
  QPropertyAnimation* m_progressAnim;
  QPropertyAnimation* m_resizeAnim = nullptr;
  QPropertyAnimation* m_bgImageAnim = nullptr;
  QAbstractAnimation* m_bgAnim = nullptr;
  QLabel* m_bgImageLabel = nullptr;
  QGraphicsOpacityEffect* m_bgImageOpacity = nullptr;
  bool m_waylandWorkaround = false;
  bool m_supportTransparentInput = true;
  int m_totalSeconds;
  QScreen* m_screen = nullptr;
  QRect m_screenRect;
  qreal m_screenDpr = 0;
  qreal m_screenLogicalDpi = 0;
};
