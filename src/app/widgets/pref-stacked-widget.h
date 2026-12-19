// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QEvent>
#include <QList>
#include <QResizeEvent>
#include <QSize>
#include <QSizePolicy>
#include <QWidget>
#include <QtGlobal>

// Lightweight single-page stack without QStackedLayout, because QWidgetItemV2
// queries wid->layout() directly and bypasses widget-level sizeHint /
// heightForWidth overrides when a layout is attached.
class PrefStackedWidget : public QWidget {
  Q_OBJECT

 public:
  explicit PrefStackedWidget(QWidget* parent = nullptr) : QWidget(parent) {
    QSizePolicy sp(QSizePolicy::Preferred, QSizePolicy::Preferred);
    sp.setHeightForWidth(true);
    setSizePolicy(sp);
  }

  int addWidget(QWidget* page) {
    page->setParent(this);
    m_pages.append(page);
    const int index = m_pages.size() - 1;
    if (m_currentIndex < 0) {
      m_currentIndex = index;
      page->setGeometry(rect());
      page->show();
    } else {
      page->hide();
    }
    updateGeometry();
    return index;
  }

  int currentIndex() const { return m_currentIndex; }

  QWidget* currentWidget() const { return widget(m_currentIndex); }

  int count() const { return m_pages.size(); }

  QWidget* widget(int index) const {
    return (index >= 0 && index < m_pages.size()) ? m_pages.at(index) : nullptr;
  }

  QSize sizeHint() const override {
    if (QWidget* page = currentWidget()) return page->sizeHint();
    return QWidget::sizeHint();
  }

  QSize minimumSizeHint() const override {
    if (QWidget* page = currentWidget()) return page->minimumSizeHint();
    return QWidget::minimumSizeHint();
  }

  bool hasHeightForWidth() const override {
    QWidget* page = currentWidget();
    return page && page->hasHeightForWidth();
  }

  int heightForWidth(int width) const override {
    if (QWidget* page = currentWidget(); page && page->hasHeightForWidth()) {
      return qMax(page->minimumSizeHint().height(), page->heightForWidth(width));
    }
    return sizeHint().height();
  }

 public slots:
  void setCurrentIndex(int index) {
    if (index < 0 || index >= m_pages.size() || index == m_currentIndex) return;
    if (QWidget* prev = currentWidget()) prev->hide();
    m_currentIndex = index;
    if (QWidget* page = currentWidget()) {
      page->setGeometry(rect());
      page->show();
    }
    updateGeometry();
    emit currentChanged(m_currentIndex);
  }

 signals:
  void currentChanged(int index);

 protected:
  void resizeEvent(QResizeEvent* event) override {
    QWidget::resizeEvent(event);
    if (QWidget* page = currentWidget()) page->setGeometry(rect());
  }

  bool event(QEvent* event) override {
    if (event->type() == QEvent::LayoutRequest) {
      updateGeometry();
      if (QWidget* page = currentWidget()) page->setGeometry(rect());
    }
    return QWidget::event(event);
  }

 private:
  QList<QWidget*> m_pages;
  int m_currentIndex = -1;
};
