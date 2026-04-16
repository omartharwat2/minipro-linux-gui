/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef TOPPANEL_H
#define TOPPANEL_H

#include <QWidget>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QRadioButton>
#include <QCheckBox>
#include <QGridLayout>

class TopPanel : public QWidget {
  Q_OBJECT

 public:
  explicit TopPanel(QWidget *parent = nullptr);
  void setDeviceDetails(const QString &model, const QString &package);

 signals:
  void deviceSelected(const QString &device);
  void clearLogRequested();
  void saveLogRequested();

 private:
  void setupUi();

  // Block A: Select IC
  QComboBox *m_deviceSelector;
  QPushButton *m_manualButton;

  // Block B: IC Information
  QLabel *m_chipTypeLabel;
  QLabel *m_chkSumLabel;
  QLabel *m_icSizeLabel;
  QLabel *m_logoLabel;

  // Block C: Settings Row
  QRadioButton *m_zifRadio;
  QRadioButton *m_icspRadio;
  QCheckBox *m_icspVccCheck;
  QComboBox *m_vccCurrentCombo;
  QRadioButton *m_width8Radio;
  QRadioButton *m_width16Radio;
  QLabel *m_upgradeLink;
  QPushButton *m_saveLogButton;
  QPushButton *m_clearLogButton;
};

#endif // TOPPANEL_H
