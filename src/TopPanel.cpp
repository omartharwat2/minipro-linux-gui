/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "TopPanel.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QStyle>
#include <QApplication>

TopPanel::TopPanel(QWidget *parent) : QWidget(parent) {
  setupUi();
  // Professional Header Background & Button Styles
  setStyleSheet("TopPanel { background-color: #F8F9FA; border-bottom: 1px solid #DEE2E6; } "
                "QGroupBox { font-weight: bold; font-size: 10px; color: #495057; border: 1px solid #CED4DA; margin-top: 10px; padding: 5px; } "
                "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px; } "
                "QLabel { color: #212529; font-size: 10px; } "
                "QRadioButton { font-size: 10px; } "
                "QCheckBox { font-size: 10px; } "
                "QComboBox { font-size: 10px; padding: 2px; } "
                "QPushButton { font-size: 10px; padding: 4px 8px; border: 1px solid #CED4DA; border-radius: 3px; background-color: #FFFFFF; color: #495057; } "
                "QPushButton:hover { background-color: #E9ECEF; border-color: #ADB5BD; } "
                "QPushButton:pressed { background-color: #DEE2E6; }");
}

void TopPanel::setupUi() {
  QVBoxLayout *outerLayout = new QVBoxLayout(this);
  outerLayout->setContentsMargins(5, 2, 5, 5);
  outerLayout->setSpacing(5);

  // --- ROW 1: IC SELECTION & INFO ---
  QHBoxLayout *row1Layout = new QHBoxLayout();
  row1Layout->setSpacing(10);

  // Block A: Select IC
  QGroupBox *selectBox = new QGroupBox("Select IC", this);
  QHBoxLayout *selectLayout = new QHBoxLayout(selectBox);
  m_deviceSelector = new QComboBox(this);
  m_deviceSelector->setEditable(true);
  m_deviceSelector->setMinimumWidth(250);
  m_deviceSelector->setPlaceholderText("Search IC (e.g. W25Q80BL)");
  m_manualButton = new QPushButton("Manual Select", this);
  m_manualButton->setFixedWidth(100);
  selectLayout->addWidget(m_deviceSelector);
  selectLayout->addWidget(m_manualButton);
  row1Layout->addWidget(selectBox, 1);

  // Block B: IC Information
  QGroupBox *infoBox = new QGroupBox("IC Information (No Project opened)", this);
  QGridLayout *infoLayout = new QGridLayout(infoBox);
  
  auto createInfoLabel = [this](const QString &text) {
      QLabel *lbl = new QLabel(text, this);
      lbl->setStyleSheet("color: #007BFF; font-weight: normal;");
      return lbl;
  };

  infoLayout->addWidget(new QLabel("ChipType:", this), 0, 0);
  m_chipTypeLabel = createInfoLabel("N/A");
  infoLayout->addWidget(m_chipTypeLabel, 0, 1);
  infoLayout->addWidget(new QLabel("ChkSum:", this), 0, 2);
  m_chkSumLabel = createInfoLabel("0x0000 0000");
  infoLayout->addWidget(m_chkSumLabel, 0, 3);
  
  infoLayout->addWidget(new QLabel("IC Size:", this), 1, 0);
  m_icSizeLabel = createInfoLabel("Unknown");
  infoLayout->addWidget(m_icSizeLabel, 1, 1, 1, 3);

  m_logoLabel = new QLabel(this);
  m_logoLabel->setText("XGecu Pro");
  m_logoLabel->setStyleSheet("font-weight: bold; font-style: italic; color: #6C757D; font-size: 18px;");
  m_logoLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
  infoLayout->addWidget(m_logoLabel, 0, 4, 2, 1);
  
  row1Layout->addWidget(infoBox, 2);
  outerLayout->addLayout(row1Layout);

  // --- ROW 2: INTERFACE & SETTINGS ---
  QHBoxLayout *settingsRow = new QHBoxLayout();
  settingsRow->setSpacing(15);
  settingsRow->setContentsMargins(5, 0, 5, 0);

  // Set Interface
  settingsRow->addWidget(new QLabel("Set Interface:", this));
  m_zifRadio = new QRadioButton("ZIF/SP.ADP", this);
  m_icspRadio = new QRadioButton("ICSP port", this);
  m_zifRadio->setChecked(true);
  settingsRow->addWidget(m_zifRadio);
  settingsRow->addWidget(m_icspRadio);

  m_icspVccCheck = new QCheckBox("ICSP_VCC Enable", this);
  m_icspVccCheck->setEnabled(false);
  settingsRow->addWidget(m_icspVccCheck);

  // Vcc Current
  settingsRow->addWidget(new QLabel("Vcc Current Imax:", this));
  m_vccCurrentCombo = new QComboBox(this);
  m_vccCurrentCombo->addItem("Default");
  m_vccCurrentCombo->setFixedWidth(100);
  settingsRow->addWidget(m_vccCurrentCombo);

  // Data Width
  settingsRow->addWidget(new QLabel("Data Width:", this));
  m_width8Radio = new QRadioButton("8 Bits", this);
  m_width16Radio = new QRadioButton("16 Bits", this);
  m_width8Radio->setChecked(true);
  settingsRow->addWidget(m_width8Radio);
  settingsRow->addWidget(m_width16Radio);

  // Status Link
  m_upgradeLink = new QLabel("<a href='#' style='color: #007BFF; text-decoration: none;'>Upgrade is available</a>", this);
  m_upgradeLink->setOpenExternalLinks(false);
  settingsRow->addWidget(m_upgradeLink);

  settingsRow->addStretch();

  // Action Buttons
  m_saveLogButton = new QPushButton("Save Log", this);
  m_clearLogButton = new QPushButton("Clear", this);
  m_saveLogButton->setFixedWidth(70);
  m_clearLogButton->setFixedWidth(60);
  
  connect(m_saveLogButton, &QPushButton::clicked, this, &TopPanel::saveLogRequested);
  connect(m_clearLogButton, &QPushButton::clicked, this, &TopPanel::clearLogRequested);

  settingsRow->addWidget(m_saveLogButton);
  settingsRow->addWidget(m_clearLogButton);

  outerLayout->addLayout(settingsRow);
}

void TopPanel::setDeviceDetails(const QString &model, const QString &package) {
    m_deviceSelector->setCurrentText(model);
    m_chipTypeLabel->setText("Flash (" + package + ")");
    m_chkSumLabel->setText("0x0000 0000");
    m_icSizeLabel->setText("Auto-Detected (Ready)");
    
    // Update GroupBox title to show current chip
    QGroupBox *infoBox = findChild<QGroupBox*>();
    if (infoBox) {
        infoBox->setTitle("IC Information [" + model + "]");
    }
}
