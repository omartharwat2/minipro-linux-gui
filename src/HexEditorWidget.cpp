/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "HexEditorWidget.h"
#include <QFontMetrics>
#include <QPainter>
#include <QScrollBar>
#include <QStyleOption>
#include <QApplication>
#include <QPaintEvent>
#include <QResizeEvent>

HexEditorWidget::HexEditorWidget(QWidget *parent)
    : QAbstractScrollArea(parent), m_charHeight(0), m_charWidth(0), m_lineHeight(0), m_margin(10) {
  m_font = QFont("Source Code Pro", 10);
  m_font.setStyleHint(QFont::Monospace);
  setFont(m_font);

  QFontMetrics fm(m_font);
  m_charHeight = fm.height();
  m_charWidth = fm.horizontalAdvance("0");
  m_lineHeight = m_charHeight + 2;

  // Initial column widths
  m_addressWidth = m_charWidth * 10; // 8 digits hex + padding
  m_hexWidth = m_charWidth * (16 * 3 + 4); // 16 bytes * 3 chars + padding
  m_asciiWidth = m_charWidth * 18; // 16 chars + padding

  setViewportMargins(0, 0, 0, 0);
  viewport()->setMouseTracking(true);
  setFocusPolicy(Qt::StrongFocus);
  updateScrollBars();
}

void HexEditorWidget::setData(const QByteArray &data) {
  m_data = data;
  updateScrollBars();
  viewport()->update();
}

QByteArray HexEditorWidget::data() const {
  return m_data;
}

int HexEditorWidget::fullContentWidth() const {
  // Address + Hex + ASCII + margins + separators
  return m_margin + m_addressWidth + m_hexWidth + m_asciiWidth + m_margin + 20;
}

void HexEditorWidget::updateScrollBars() {
  int displaySize = m_data.isEmpty() ? 1024 : m_data.size();
  int totalLines = (displaySize + m_bytesPerLine - 1) / m_bytesPerLine;
  int headerH = m_charHeight + 2 + m_lineHeight; // Header text + Separator height
  int dataAreaH = viewport()->height() - headerH;
  int visibleLines = qMax(1, dataAreaH / m_lineHeight);

  verticalScrollBar()->setRange(0, qMax(0, totalLines - visibleLines));
  verticalScrollBar()->setPageStep(visibleLines);

  int fullW = m_margin + m_addressWidth + m_hexWidth + m_asciiWidth + m_margin + 20;
  horizontalScrollBar()->setRange(0, qMax(0, fullW - viewport()->width()));
  horizontalScrollBar()->setPageStep(viewport()->width());
}

void HexEditorWidget::resizeEvent(QResizeEvent *event) {
  QAbstractScrollArea::resizeEvent(event);
  updateScrollBars();
}

void HexEditorWidget::paintEvent(QPaintEvent *event) {
  QPainter painter(viewport());
  painter.setRenderHint(QPainter::Antialiasing);

  int xOffset = -horizontalScrollBar()->value();
  int headerY = m_charHeight + 2;
  int firstDataY = headerY + m_lineHeight;

  // Background and borders
  painter.fillRect(event->rect(), palette().base());

  // --- DRAW STICKY HEADER ---
  painter.setFont(m_font);
  painter.setPen(palette().text().color());
  
  // Header: Address Label
  painter.drawText(xOffset + m_margin, headerY, "Address");

  // Header: Columns 0-F
  for (int i = 0; i < 16; ++i) {
    int x = xOffset + m_margin + m_addressWidth + (i * m_charWidth * 3);
    painter.drawText(x, headerY, QString("%1").arg(i, 1, 16).toUpper());
  }
  // Header: ASCII Label
  painter.drawText(xOffset + m_margin + m_addressWidth + m_hexWidth, headerY, "ASCII");

  // Header separator line
  painter.setPen(palette().mid().color());
  painter.drawLine(0, firstDataY - m_charHeight/2, viewport()->width(), firstDataY - m_charHeight/2);

  // --- DRAW DATA ROWS ---
  int firstLine = verticalScrollBar()->value();
  int lastLine = firstLine + (viewport()->height() - firstDataY) / m_lineHeight + 1;
  int displaySize = m_data.isEmpty() ? 1024 : m_data.size();
  int totalLines = (displaySize + m_bytesPerLine - 1) / m_bytesPerLine;
  if (lastLine > totalLines) lastLine = totalLines;

  for (int line = firstLine; line < lastLine; ++line) {
    int y = firstDataY + (line - firstLine) * m_lineHeight + (m_charHeight / 2);
    int lineBaseOffset = (quint64)line * m_bytesPerLine;

    // 1. Address (Blue)
    painter.setPen(palette().highlight().color()); 
    painter.drawText(xOffset + m_margin, y, formatAddress(lineBaseOffset));

    // 2. Hex data
    for (int i = 0; i < m_bytesPerLine; ++i) {
        int index = lineBaseOffset + i;
        if (index >= displaySize) break;
        
        int x = xOffset + m_margin + m_addressWidth + (i * m_charWidth * 3);
        QRect rect(x, y - m_charHeight + 2, m_charWidth * 2, m_charHeight);
        
        if (index == m_selectedOffset) {
            painter.fillRect(rect, QColor(0, 123, 255, 100));
        } else if (index == m_hoverOffset) {
            painter.fillRect(rect, QColor(0, 123, 255, 40));
        }
        
        unsigned char byteValue = (index < m_data.size()) ? (unsigned char)m_data[index] : 0xFF;
        painter.setPen(palette().text().color());
        painter.drawText(x, y, QString("%1").arg(byteValue, 2, 16, QChar('0')).toUpper());
    }

    // 3. ASCII
    for (int i = 0; i < m_bytesPerLine; ++i) {
        int index = lineBaseOffset + i;
        if (index >= displaySize) break;
        
        int x = xOffset + m_margin + m_addressWidth + m_hexWidth + (i * m_charWidth);
        QRect rect(x, y - m_charHeight + 2, m_charWidth, m_charHeight);
        
        if (index == m_selectedOffset) {
            painter.fillRect(rect, QColor(0, 123, 255, 100));
        } else if (index == m_hoverOffset) {
            painter.fillRect(rect, QColor(0, 123, 255, 40));
        }
        
        unsigned char byteValue = (index < m_data.size()) ? (unsigned char)m_data[index] : 0xFF;
        QChar c = (byteValue >= 32 && byteValue <= 126) ? QChar(byteValue) : QChar('.');
        painter.setPen(palette().highlight().color());
        painter.drawText(x, y, c);
    }
  }

  // Draw vertical separators
  painter.setPen(palette().mid().color());
  painter.drawLine(xOffset + m_margin + m_addressWidth - 10, 0, xOffset + m_margin + m_addressWidth - 10, viewport()->height());
  painter.drawLine(xOffset + m_margin + m_addressWidth + m_hexWidth - 10, 0, xOffset + m_margin + m_addressWidth + m_hexWidth - 10, viewport()->height());
}

QString HexEditorWidget::formatAddress(quint64 address) const {
  return QString("%1").arg(address, 8, 16, QChar('0')).toUpper();
}

QString HexEditorWidget::formatHex(const QByteArray &data) const {
  QString hex;
  for (int i = 0; i < data.size(); ++i) {
    hex += QString("%1 ").arg((unsigned char)data.at(i), 2, 16, QChar('0')).toUpper();
    if (i == 7) hex += " "; // Extra space at 8-byte boundary
  }
  return hex.leftJustified(16 * 3 + 1, ' ');
}

QString HexEditorWidget::formatAscii(const QByteArray &data) const {
  QString ascii;
  for (int i = 0; i < data.size(); ++i) {
    unsigned char c = (unsigned char)data.at(i);
    if (c >= 32 && c <= 126) {
      ascii += (char)c;
    } else {
      ascii += ".";
    }
  }
  return ascii;
}

void HexEditorWidget::mouseMoveEvent(QMouseEvent *event) {
    int oldHover = m_hoverOffset;
    m_hoverOffset = offsetAt(event->pos());
    if (m_hoverOffset != oldHover) viewport()->update();
}

void HexEditorWidget::mousePressEvent(QMouseEvent *event) {
    m_selectedOffset = offsetAt(event->pos());
    viewport()->update();
}

void HexEditorWidget::keyPressEvent(QKeyEvent *event) {
    if (m_data.isEmpty() && m_selectedOffset == -1) m_selectedOffset = 0;
    if (m_selectedOffset == -1) { event->ignore(); return; }

    int displaySize = m_data.isEmpty() ? 1024 : m_data.size();
    int row = m_selectedOffset / m_bytesPerLine;
    int col = m_selectedOffset % m_bytesPerLine;

    switch (event->key()) {
        case Qt::Key_Up:
            if (row > 0) m_selectedOffset -= m_bytesPerLine;
            break;
        case Qt::Key_Down:
            if ((row + 1) * m_bytesPerLine + col < displaySize) m_selectedOffset += m_bytesPerLine;
            break;
        case Qt::Key_Left:
            if (m_selectedOffset > 0) m_selectedOffset--;
            break;
        case Qt::Key_Right:
            if (m_selectedOffset < displaySize - 1) m_selectedOffset++;
            break;
        default:
            QAbstractScrollArea::keyPressEvent(event);
            return;
    }

    scrollToSelection();
    viewport()->update();
}

void HexEditorWidget::scrollToSelection() {
    if (m_selectedOffset == -1) return;
    int row = m_selectedOffset / m_bytesPerLine;
    int firstLine = verticalScrollBar()->value();
    
    int headerH = m_charHeight + 2 + m_lineHeight;
    int dataAreaH = viewport()->height() - headerH;
    int visibleLines = qMax(1, dataAreaH / m_lineHeight);

    if (row < firstLine) {
        verticalScrollBar()->setValue(row);
    } else if (row >= firstLine + visibleLines) {
        verticalScrollBar()->setValue(row - visibleLines + 1);
    }
}

void HexEditorWidget::leaveEvent(QEvent *event) {
    m_hoverOffset = -1;
    viewport()->update();
}

int HexEditorWidget::offsetAt(const QPoint &pos) const {
    int xOffset = horizontalScrollBar()->value();
    int headerY = m_charHeight + 2;
    int firstDataY = headerY + m_lineHeight;
    
    if (pos.y() < firstDataY - m_charHeight/2) return -1;
    
    int line = (pos.y() - (firstDataY - m_charHeight/2)) / m_lineHeight + verticalScrollBar()->value();
    int x = pos.x() - (xOffset + m_margin);
    
    int displaySize = m_data.isEmpty() ? 1024 : m_data.size();
    int lineBase = line * m_bytesPerLine;
    
    // Hex Area
    if (x >= m_addressWidth && x < m_addressWidth + m_hexWidth) {
        int hexX = x - m_addressWidth;
        int col = hexX / (m_charWidth * 3);
        if (col >= 0 && col < 16) {
            int offset = lineBase + col;
            return (offset < displaySize) ? offset : -1;
        }
    }
    
    // ASCII Area
    if (x >= m_addressWidth + m_hexWidth && x < m_addressWidth + m_hexWidth + m_asciiWidth) {
        int asciiX = x - (m_addressWidth + m_hexWidth);
        int col = asciiX / m_charWidth;
        if (col >= 0 && col < 16) {
            int offset = lineBase + col;
            return (offset < displaySize) ? offset : -1;
        }
    }
    
    return -1;
}
