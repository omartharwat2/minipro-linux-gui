/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef HEXEDITORWIDGET_H
#define HEXEDITORWIDGET_H

#include <QAbstractScrollArea>
#include <QByteArray>
#include <QFont>
#include <QPainter>
#include <QScrollBar>

class HexEditorWidget : public QAbstractScrollArea {
  Q_OBJECT

 public:
  explicit HexEditorWidget(QWidget *parent = nullptr);
  void setData(const QByteArray &data);
  QByteArray data() const;
  int fullContentWidth() const;

 protected:
  void paintEvent(QPaintEvent *event) override;
  void resizeEvent(QResizeEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void keyPressEvent(QKeyEvent *event) override;
  void leaveEvent(QEvent *event) override;

 private:
  void updateScrollBars();
  QString formatAddress(quint64 address) const;
  QString formatHex(const QByteArray &data) const;
  QString formatAscii(const QByteArray &data) const;
  int offsetAt(const QPoint &pos) const;
  void scrollToSelection();

  QByteArray m_data;
  QFont m_font;
  int m_charHeight;
  int m_charWidth;
  int m_lineHeight;
  int m_margin;
  
  int m_hoverOffset = -1;
  int m_selectedOffset = -1;

  // Column metrics
  int m_addressWidth;
  int m_hexWidth;
  int m_asciiWidth;

  const int m_bytesPerLine = 16;
};

#endif // HEXEDITORWIDGET_H
