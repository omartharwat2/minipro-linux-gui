/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef MINIPRO_GUI_SRC_HEXVIEW_H_
#define MINIPRO_GUI_SRC_HEXVIEW_H_

#include <QTime>
#include <QAbstractTableModel>
#include <QFont>

class HexView : public QAbstractTableModel {
 Q_OBJECT
 public:
  explicit HexView(QObject *parent = nullptr);
  int rowCount(const QModelIndex & = QModelIndex()) const override;
  int columnCount(const QModelIndex & = QModelIndex()) const override;
  QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
  QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
  void clearHexTable();
  void buildHexTable(QString);

 private:
  QFont monospace_font;
  QVector<QVector<QString>> table;

};

#endif //MINIPRO_GUI_SRC_HEXVIEW_H_
