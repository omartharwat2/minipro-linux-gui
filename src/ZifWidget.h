/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef ZIFWIDGET_H
#define ZIFWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QVector>
#include <QMap>

enum class PinType {
  NC,     // Grey
  Ground, // Black
  Active  // Green
};

class ZifWidget : public QWidget {
  Q_OBJECT

 public:
  explicit ZifWidget(QWidget *parent = nullptr);
  void setPinType(int pin, PinType type);
  void setChipDisplay(int pins);
  void clearPins();

 protected:
  void paintEvent(QPaintEvent *event) override;

 private:
  QMap<int, PinType> m_pinTypes;
  int m_chipPins = 0;
  const int m_pinCount = 40;
};

#endif // ZIFWIDGET_H
