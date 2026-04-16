/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "ZifWidget.h"
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>

ZifWidget::ZifWidget(QWidget *parent) : QWidget(parent) {
  setMinimumSize(140, 320); // Slightly wider for better numbering
}

void ZifWidget::setPinType(int pin, PinType type) {
  m_pinTypes[pin] = type;
  update();
}

void ZifWidget::setChipDisplay(int pins) {
  m_chipPins = pins;
  update();
}

void ZifWidget::clearPins() {
  m_pinTypes.clear();
  update();
}

void ZifWidget::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);

  int w = width();
  int h = height();
  int margin = 20;
  int socketW = w - 2 * margin;
  int socketH = h - 2 * margin;

  // 1. Background for the entire widget
  painter.fillRect(rect(), Qt::transparent);

  // 2. SOCKET BODY (3D Effect)
  QRect socketRect(margin, margin, socketW, socketH);
  
  // Body Shadow
  painter.setPen(Qt::NoPen);
  painter.setBrush(QColor(0, 0, 0, 80));
  painter.drawRoundedRect(socketRect.translated(3, 3), 12, 12);

  // Body Gradient
  QLinearGradient bodyGrad(socketRect.topLeft(), socketRect.topRight());
  bodyGrad.setColorAt(0, QColor("#444444"));
  bodyGrad.setColorAt(0.2, QColor("#222222"));
  bodyGrad.setColorAt(0.8, QColor("#111111"));
  bodyGrad.setColorAt(1, QColor("#444444"));
  
  painter.setBrush(bodyGrad);
  painter.setPen(QPen(QColor("#555555"), 1.5));
  painter.drawRoundedRect(socketRect, 12, 12);

  // Inner highlights
  painter.setPen(QPen(QColor(255, 255, 255, 20), 1));
  painter.drawRoundedRect(socketRect.adjusted(1, 1, -1, -1), 11, 11);

  // 3. ZIF LEVER (Metallic / Industrial)
  int leverX = margin - 10;
  int leverY = margin + 10;
  QRect leverRect(leverX, leverY, 8, 40);
  
  QLinearGradient leverGrad(leverRect.topLeft(), leverRect.topRight());
  leverGrad.setColorAt(0, QColor("#BBBBBB"));
  leverGrad.setColorAt(0.5, QColor("#EEEEEE"));
  leverGrad.setColorAt(1, QColor("#888888"));
  
  painter.setBrush(leverGrad);
  painter.setPen(QPen(QColor("#666666"), 1));
  painter.drawRoundedRect(leverRect, 2, 2);
  
  // Pivot point
  painter.setBrush(QColor("#444444"));
  painter.drawEllipse(leverX + 1, leverY + 35, 6, 6);

  // 4. PINS / SLOTS
  int pinsPerRow = 20;
  int pinW = 12;
  int pinH = 6;
  int verticalSpace = socketH - 40;
  int pinHGap = socketW - 2 * pinW - 30;
  
  for (int i = 0; i < pinsPerRow; ++i) {
    int y = margin + 20 + i * (verticalSpace / pinsPerRow);
    
    auto drawSlot = [&](int pinNum, int x, bool leftSide) {
        QRect slotRect(x, y, pinW, pinH);
        
        // Recessed slot background
        painter.setBrush(QColor("#111111"));
        painter.setPen(QPen(QColor(255, 255, 255, 30), 1));
        painter.drawRect(slotRect);
        
        PinType type = m_pinTypes.value(pinNum, PinType::NC);
        
        if (type != PinType::NC) {
            // Metallic Pin Base
            QRadialGradient pinGrad(slotRect.center(), pinW / 2);
            if (type == PinType::Active) {
                pinGrad.setColorAt(0, QColor("#00FF00"));
                pinGrad.setColorAt(1, QColor("#004400"));
            } else { // Ground
                pinGrad.setColorAt(0, QColor("#888888"));
                pinGrad.setColorAt(1, QColor("#333333"));
            }
            painter.setBrush(pinGrad);
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(slotRect.adjusted(2, 1, -2, -1), 1, 1);
        }
        
        // Pin Number
        painter.setPen(QColor("#AAAAAA"));
        painter.setFont(QFont("Inter", 7, QFont::Bold));
        if (leftSide) {
            painter.drawText(x - 18, y + pinH, QString::number(pinNum).rightJustified(2, ' '));
        } else {
            painter.drawText(x + pinW + 5, y + pinH, QString::number(pinNum));
        }
    };

    // Left row (1-20)
    int pinLeft = 1 + i;
    drawSlot(pinLeft, margin + 15, true);

    // Right row (21-40)
    int pinRight = 40 - i;
    drawSlot(pinRight, margin + socketW - pinW - 15, false);
  }

  // 5. CHIP SILHOUETTE OVERLAY
  if (m_chipPins > 0) {
      int chipPinsSide = m_chipPins / 2;
      int x1 = margin + 15;
      int x2 = margin + socketW - pinW - 15;
      int y1 = margin + 20;
      int y2 = margin + 20 + (chipPinsSide - 1) * (verticalSpace / pinsPerRow) + pinH;
      
      QRect chipRect(x1 + 2, y1 - 5, (x2 + pinW - 2) - (x1 + 2), (y2 + 5) - (y1 - 5));
      
      // Shadow
      painter.setBrush(QColor(0, 0, 0, 100));
      painter.setPen(Qt::NoPen);
      painter.drawRoundedRect(chipRect.translated(3, 3), 4, 4);
      
      // Chip Body
      QLinearGradient chipGrad(chipRect.topLeft(), chipRect.bottomRight());
      chipGrad.setColorAt(0, QColor("#444444"));
      chipGrad.setColorAt(1, QColor("#111111"));
      painter.setBrush(chipGrad);
      painter.setPen(QPen(QColor("#666666"), 1));
      painter.drawRoundedRect(chipRect, 4, 4);
      
      // Pin 1 Notch
      painter.setBrush(QColor("#000000"));
      painter.drawEllipse(chipRect.left() + 5, chipRect.top() + 5, 6, 6);
      
      // Label
      painter.setPen(Qt::white);
      painter.setFont(QFont("Inter", 8, QFont::Bold));
      painter.drawText(chipRect, Qt::AlignCenter, QString("%1 PINS").arg(m_chipPins));
  }
}
