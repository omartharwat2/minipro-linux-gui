/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef AUTOSEARCHDIALOG_H
#define AUTOSEARCHDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QRadioButton>
#include <QProgressBar>
#include <QProcess>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QProcess>
#include "ZifWidget.h"

class AutoSearchDialog : public QDialog {
    Q_OBJECT

public:
    explicit AutoSearchDialog(QWidget *parent = nullptr);
  QString selectedDevice() const;
  QString selectedPackage() const;
  int selectedPins() const;

 private slots:
    void onDetectClicked();
    void onPinCountChanged();
    void onModelComboChanged(const QString &text);
    void onListItemClicked(QListWidgetItem *item);
    void addLog(const QString &msg);
    void onProcessFinished(int exitCode);

 private:
  void setupUi();

  // Left Section
  QRadioButton *m_radio8;
  QRadioButton *m_radio16;
  QRadioButton *m_radioIsp;
  QListWidget *m_listWidget;
  QComboBox *m_modelEdit;
  QLineEdit *m_mfgEdit;
  QProgressBar *m_progressBar;

  // Right Section
  ZifWidget *m_zifWidget;

  // Actions
  QPushButton *m_btnDetect;
  QPushButton *m_btnSelect;
  QPushButton *m_btnCancel;

  QProcess *m_process;
  QString m_selectedDevice;
  QString m_selectedPackage;
  int m_selectedPins = 0;
};

#endif // AUTOSEARCHDIALOG_H
