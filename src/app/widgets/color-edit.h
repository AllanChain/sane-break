// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QAction>
#include <QColor>
#include <QColorDialog>
#include <QEvent>
#include <QIcon>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QRectF>
#include <QShowEvent>
#include <QString>
#include <QWidget>
#include <QtGlobal>

class ColorEdit : public QLineEdit {
  Q_OBJECT
 public:
  explicit ColorEdit(QWidget* parent = nullptr) : QLineEdit(parent) {
    setInputMask("\\#HHHHHHHH");
    setMinimumWidth(112);
    m_colorAction = addAction(QIcon(), QLineEdit::TrailingPosition);
    connect(this, &QLineEdit::textChanged, this, &ColorEdit::updateIcon);
    connect(m_colorAction, &QAction::triggered, this, &ColorEdit::pickColor);
    updateIcon();
  }

 protected:
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
  void changeEvent(QEvent* event) override {
    QLineEdit::changeEvent(event);
    if (event->type() == QEvent::DevicePixelRatioChange) updateIcon();
  }
#endif

  void showEvent(QShowEvent* event) override {
    QLineEdit::showEvent(event);
    updateIcon();
  }

 private:
  QAction* m_colorAction = nullptr;

  void updateIcon() {
    constexpr int kSize = 16;
    constexpr int kCell = 4;
    constexpr qreal kRadius = 3.5;

    const qreal dpr = qMax(1.0, devicePixelRatioF());
    QPixmap pixmap(qRound(kSize * dpr), qRound(kSize * dpr));
    pixmap.setDevicePixelRatio(dpr);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF swatchRect(0.5, 0.5, kSize - 1.0, kSize - 1.0);
    QPainterPath clipPath;
    clipPath.addRoundedRect(swatchRect, kRadius, kRadius);

    painter.save();
    painter.setClipPath(clipPath);

    // Subtle checkerboard behind translucent colors.
    const QColor lightCell(255, 255, 255);
    const QColor darkCell(208, 208, 208);
    for (int y = 0; y < kSize; y += kCell) {
      for (int x = 0; x < kSize; x += kCell) {
        const bool isDark = ((x / kCell) + (y / kCell)) % 2 == 1;
        painter.fillRect(x, y, kCell, kCell, isDark ? darkCell : lightCell);
      }
    }

    const QColor color(text());
    if (color.isValid()) {
      painter.fillRect(0, 0, kSize, kSize, color);
    }
    painter.restore();

    painter.setPen(QPen(QColor(128, 128, 128, 120), 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(swatchRect, kRadius, kRadius);

    m_colorAction->setIcon(QIcon(pixmap));
  }

  void pickColor() {
    QColor color = QColorDialog::getColor(QColor(text()), this, QString(),
                                          QColorDialog::ShowAlphaChannel);
    if (color.isValid()) setText(color.name(QColor::HexArgb));
  }
};
