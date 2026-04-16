/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "AutoSearchDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QFormLayout>
#include <QHeaderView>
#include <QApplication>
#include <QStyle>
#include <QRegularExpression>

AutoSearchDialog::AutoSearchDialog(QWidget *parent)
    : QDialog(parent) {
  setWindowTitle("Auto Search 25 Flash or VGA_HDMI_ISP");
  setFixedSize(600, 420);
  setupUi();
  setStyleSheet("QDialog { background-color: #F8F9FA; } "
                "QGroupBox { font-weight: bold; font-size: 11px; color: #495057; border: 1px solid #CED4DA; margin-top: 10px; padding: 10px; } "
                "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px; } "
                "QLabel { font-size: 10px; color: #212529; } "
                "QListWidget { border: 1px solid #CED4DA; background: #F1F3F5; font-size: 10px; color: #495057; } "
                "QLineEdit { background: #E9ECEF; border: 1px solid #CED4DA; padding: 2px; font-size: 10px; color: #495057; } "
                "QComboBox { background: white; border: 1px solid #CED4DA; padding: 2px; font-size: 10px; color: #495057; } "
                "QPushButton { font-size: 10px; padding: 6px 12px; } ");

  m_process = new QProcess(this);
  connect(m_process, &QProcess::finished, this, &AutoSearchDialog::onProcessFinished);
  onPinCountChanged(); // Initial ZIF state
}

void AutoSearchDialog::setupUi() {
  QVBoxLayout *mainLayout = new QVBoxLayout(this);
  QHBoxLayout *contentLayout = new QHBoxLayout();
  
  // --- LEFT SECTION ---
  QVBoxLayout *leftLayout = new QVBoxLayout();
  
  // Description
  QGroupBox *descBox = new QGroupBox("Function Description", this);
  QVBoxLayout *descVBoxLayout = new QVBoxLayout(descBox);
  QLabel *descLabel = new QLabel("Only for 8/16 Pins or VGA_HDMI_ISP 25s Nor/SPI Nand Flash Memory. "
                                 "Identify the chip ID and suggest matches automatically.", this);
  descLabel->setWordWrap(true);
  descLabel->setStyleSheet("background: #FFF3CD; padding: 5px; border-radius: 4px; color: #856404;");
  descVBoxLayout->addWidget(descLabel);
  leftLayout->addWidget(descBox);

  // Pin Selection
  QGroupBox *pinBox = new QGroupBox("Pin Counts or VGA_HDMI_ISP", this);
  QHBoxLayout *pinHBoxLayout = new QHBoxLayout(pinBox);
  m_radio8 = new QRadioButton("8 Pins", this);
  m_radio16 = new QRadioButton("16 Pins", this);
  m_radioIsp = new QRadioButton("VGA_HDMI_ISP", this);
  m_radio8->setChecked(true);
  pinHBoxLayout->addWidget(m_radio8);
  pinHBoxLayout->addWidget(m_radio16);
  pinHBoxLayout->addWidget(m_radioIsp);
  connect(m_radio8, &QRadioButton::clicked, this, &AutoSearchDialog::onDetectClicked);
  connect(m_radio16, &QRadioButton::clicked, this, &AutoSearchDialog::onDetectClicked);
  connect(m_radioIsp, &QRadioButton::clicked, this, &AutoSearchDialog::onDetectClicked);
  
  connect(m_radio8, &QRadioButton::toggled, this, &AutoSearchDialog::onPinCountChanged);
  connect(m_radio16, &QRadioButton::toggled, this, &AutoSearchDialog::onPinCountChanged);
  connect(m_radioIsp, &QRadioButton::toggled, this, &AutoSearchDialog::onPinCountChanged);
  leftLayout->addWidget(pinBox);

  // Results
  m_listWidget = new QListWidget(this);
  m_listWidget->setSelectionMode(QAbstractItemView::SingleSelection);
  connect(m_listWidget, &QListWidget::itemClicked, this, &AutoSearchDialog::onListItemClicked);
  leftLayout->addWidget(m_listWidget);
 
  // Info
  QFormLayout *infoForm = new QFormLayout();
  m_modelEdit = new QComboBox(this);
  m_modelEdit->setEditable(false);
  m_mfgEdit = new QLineEdit(this);
  m_mfgEdit->setReadOnly(true);
  infoForm->addRow("Model:", m_modelEdit);
  infoForm->addRow("Manufactory:", m_mfgEdit);
  leftLayout->addLayout(infoForm);
  
  connect(m_modelEdit, &QComboBox::currentTextChanged, this, &AutoSearchDialog::onModelComboChanged);

  contentLayout->addLayout(leftLayout, 1);

  // --- RIGHT SECTION ---
  QGroupBox *visualBox = new QGroupBox("Location In Socket", this);
  QVBoxLayout *visualLayout = new QVBoxLayout(visualBox);
  m_zifWidget = new ZifWidget(this);
  visualLayout->addWidget(m_zifWidget);
  contentLayout->addWidget(visualBox, 0);

  mainLayout->addLayout(contentLayout);

  // Progress
  m_progressBar = new QProgressBar(this);
  m_progressBar->setRange(0, 0);
  m_progressBar->setVisible(false);
  m_progressBar->setTextVisible(false);
  m_progressBar->setMaximumHeight(4);
  mainLayout->addWidget(m_progressBar);

  // Bottom Buttons
  QHBoxLayout *bottomLayout = new QHBoxLayout();
  m_btnDetect = new QPushButton(qApp->style()->standardIcon(QStyle::SP_BrowserReload), "Detect", this);
  m_btnSelect = new QPushButton(qApp->style()->standardIcon(QStyle::SP_DialogApplyButton), "Select", this);
  m_btnCancel = new QPushButton(qApp->style()->standardIcon(QStyle::SP_DialogCancelButton), "Cancel", this);
  
  m_btnSelect->setEnabled(false);
  connect(m_btnDetect, &QPushButton::clicked, this, &AutoSearchDialog::onDetectClicked);
  connect(m_btnSelect, &QPushButton::clicked, this, &QDialog::accept);
  connect(m_btnCancel, &QPushButton::clicked, this, &QDialog::reject);

  bottomLayout->addStretch();
  bottomLayout->addWidget(m_btnDetect);
  bottomLayout->addWidget(m_btnSelect);
  bottomLayout->addWidget(m_btnCancel);
  bottomLayout->addStretch();

  mainLayout->addLayout(bottomLayout);
}

void AutoSearchDialog::onDetectClicked() {
  m_listWidget->clear();
  m_modelEdit->clear();
  m_mfgEdit->clear();
  m_progressBar->setVisible(true);
  m_btnDetect->setEnabled(false);
  m_btnSelect->setEnabled(false);
  
  QStringList args;
  args << "-a";
  if (m_radio16->isChecked()) args << "16";
  else if (m_radio8->isChecked()) args << "8";
  else if (m_radioIsp->isChecked()) args << "8"; // VGA_HDMI usually treats as 8 in CLI
  
  m_process->start("minipro", args);
}

void AutoSearchDialog::onProcessFinished(int exitCode) {
  m_progressBar->setVisible(false);
  m_btnDetect->setEnabled(true);
 
  QString stdOut = QString::fromUtf8(m_process->readAllStandardOutput());
  QString stdErr = QString::fromUtf8(m_process->readAllStandardError());
  QString fullOutput = stdOut + "\n" + stdErr;
  
  QStringList lines = fullOutput.split(QRegularExpression("[\r\n]"), Qt::SkipEmptyParts);
  int chipCount = 0;
  for (const QString &line : lines) {
      if (line.contains("Found T48") || line.contains("Found TL866")) {
          m_listWidget->addItem("[INFO] Programmer: " + line.trimmed());
      }
      if (line.contains("ID:") || line.contains("Hardware Detect")) {
          m_listWidget->addItem("[INFO] ID: " + line.section(":", 1).trimmed());
      }
      if (line.contains("@")) {
          m_listWidget->addItem(line.trimmed());
          m_modelEdit->addItem(line.trimmed());
          chipCount++;
      }
  }
 
  if (chipCount == 0) {
      m_listWidget->addItem("[WARN] No corresponding chips found.");
  } else {
      m_listWidget->addItem(QString("[SUCCESS] Found %1 matching chips.").arg(chipCount));
      m_modelEdit->setCurrentIndex(0);
      m_btnSelect->setEnabled(true);
  }
}

void AutoSearchDialog::addLog(const QString &msg) {
    QListWidgetItem *item = new QListWidgetItem("[LOG] " + msg);
    item->setForeground(Qt::gray);
    m_listWidget->addItem(item);
    m_listWidget->scrollToBottom();
}

void AutoSearchDialog::onListItemClicked(QListWidgetItem *item) {
    if (item && !item->text().startsWith("[LOG]") && !item->text().startsWith("[")) {
        m_modelEdit->setCurrentText(item->text());
    }
}

void AutoSearchDialog::onPinCountChanged() {
  if (m_radio8->isChecked()) m_zifWidget->setChipDisplay(8);
  else if (m_radio16->isChecked()) m_zifWidget->setChipDisplay(16);
  else m_zifWidget->setChipDisplay(0);
}

void AutoSearchDialog::onModelComboChanged(const QString &text) {
  if (text.isEmpty() || text.startsWith("[LOG]")) {
      m_btnSelect->setEnabled(false);
      return;
  }

  if (text.contains("@")) {
      m_selectedDevice = text.section("@", 0, 0); // e.g., W25Q128BV
      m_selectedPackage = text.section("@", 1, 1); // e.g., SOIC8
      m_mfgEdit->setText(m_selectedPackage);
  } else {
      m_selectedDevice = text;
      m_selectedPackage = "";
      m_mfgEdit->setText("N/A");
  }

  if (m_radio16->isChecked()) m_selectedPins = 16;
  else if (m_radio8->isChecked() || m_radioIsp->isChecked()) m_selectedPins = 8;
  else m_selectedPins = 0;

  m_btnSelect->setEnabled(true);
}
 
QString AutoSearchDialog::selectedDevice() const {
  return m_selectedDevice;
}
 
QString AutoSearchDialog::selectedPackage() const {
  return m_selectedPackage;
}
 
int AutoSearchDialog::selectedPins() const {
  return m_selectedPins;
}

