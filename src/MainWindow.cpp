/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "MainWindow.h"

#include <QApplication>
#include <QGuiApplication>
#include <QStyleHints>
#include "AutoSearchDialog.h"
#include <QHeaderView>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QTimer>
#include <QStyle>
#include <QScreen>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_process(new QProcess(this)) {
  setWindowTitle("Minipro GUI - Vartoulo Edition");
  resize(1000, 700);
  setMinimumSize(800, 600);

  // Center window
  move(screen()->geometry().center() - frameGeometry().center());

  createToolbar();
  createCentralWidget();
  createBottomPanel();
  createDockWidgets();

  m_progressBar = new QProgressBar(this);
  m_progressBar->setRange(0, 100);
  m_progressBar->setTextVisible(true);
  m_progressBar->setMaximumWidth(200);
  m_progressBar->setMaximumHeight(16);
  m_progressBar->setVisible(false);
  m_progressBar->setVisible(false);
  m_progressBar->setObjectName("mainProgressBar");
  statusBar()->addPermanentWidget(m_progressBar);

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
  QStyleHints *styleHints = QGuiApplication::styleHints();
  connect(styleHints, &QStyleHints::colorSchemeChanged, this, [this](Qt::ColorScheme colorScheme) {
      if (colorScheme == Qt::ColorScheme::Dark) {
          applyDarkTheme();
      } else {
          applyLightTheme();
      }
  });

  if (styleHints->colorScheme() == Qt::ColorScheme::Dark) {
      applyDarkTheme();
  } else {
      applyLightTheme();
  }
#else
  applyDarkTheme();
#endif

  // Connect process signals
  connect(m_process, &QProcess::finished, this, &MainWindow::onProcessFinished);
  connect(m_process, &QProcess::readyReadStandardOutput, this, &MainWindow::onReadyReadStandardOutput);
  connect(m_process, &QProcess::readyReadStandardError, this, &MainWindow::onReadyReadStandardError);

  // Real-Time Watchdog Timer (1 second)
  QTimer *timer = new QTimer(this);
  connect(timer, &QTimer::timeout, [this]() {
    QProcess *checkProcess = new QProcess(this);
    connect(checkProcess, &QProcess::finished, [this, checkProcess](int exitCode) {
      QString output = QString::fromUtf8(checkProcess->readAllStandardOutput()).trimmed();
      
      // Passively check standard USB VID:PIDs for TL866/T48/T56/T76
      bool connected = output.contains("04d8:e11c", Qt::CaseInsensitive) || 
                       output.contains("a466:0a53", Qt::CaseInsensitive) || 
                       output.contains("a466:1a86", Qt::CaseInsensitive);
      
      // Detection transition logic
      if (m_firstPoll || connected != m_programmerConnected) {
        m_programmerConnected = connected;
        m_firstPoll = false;
        
        if (connected) {
          // One-shot Detailed Scan for additional data
          QProcess *detailProcess = new QProcess(this);
          connect(detailProcess, &QProcess::finished, [this, detailProcess](int) {
            QString detailOutput = QString::fromUtf8(detailProcess->readAllStandardOutput());
            QString detailError = QString::fromUtf8(detailProcess->readAllStandardError());
            QString fullOutput = detailOutput + "\n" + detailError;
            
            QString model = "Unknown";
            QString firmware = "Unknown";
            QString serial = "Unknown";
            QString voltage = "Unknown";
            QString deviceCode = "Unknown";
            QString mfg = "Unknown";
            QString usbSpeed = "Unknown";
            QString expectedFw = "";
            QString supportedDevs = "Unknown";
            QStringList warnings;

            QRegularExpression reFirmware("Found\\s+([^\\s]+)\\s+([^\\s(]+)");
            QRegularExpression reSerial("Serial code:\\s+([^\\s\\n\\r]+)");
            QRegularExpression reVoltage("Supply voltage:\\s+([^\\s\\n\\r]+)");
            QRegularExpression reDeviceCode("Device code:\\s+([^\\s\\n\\r]+)");
            QRegularExpression reMfg("Manufactured:\\s+([^\\n\\r]+)");
            QRegularExpression reUsb("USB speed:\\s+([^\\n\\r]+)");
            QRegularExpression reExpected("Expected\\s+([^\\s(]+)");
            QRegularExpression reWarning("Warning:\\s+(.+)");

            QRegularExpressionMatch matchFirmware = reFirmware.match(fullOutput);
            if (matchFirmware.hasMatch()) {
                model = matchFirmware.captured(1);
                firmware = matchFirmware.captured(2);
            }
            
            // Now that model is extracted, run the support regex
            QRegularExpression reSupport(QString("%1:\\s+([^\\n\\r]+)").arg(QRegularExpression::escape(model)));

            QRegularExpressionMatch matchSerial = reSerial.match(fullOutput);
            if (matchSerial.hasMatch()) serial = matchSerial.captured(1);
            
            QRegularExpressionMatch matchVoltage = reVoltage.match(fullOutput);
            if (matchVoltage.hasMatch()) voltage = matchVoltage.captured(1);

            QRegularExpressionMatch matchDevice = reDeviceCode.match(fullOutput);
            if (matchDevice.hasMatch()) deviceCode = matchDevice.captured(1);

            QRegularExpressionMatch matchMfg = reMfg.match(fullOutput);
            if (matchMfg.hasMatch()) mfg = matchMfg.captured(1);

            QRegularExpressionMatch matchUsb = reUsb.match(fullOutput);
            if (matchUsb.hasMatch()) usbSpeed = matchUsb.captured(1);

            QRegularExpressionMatch matchExpected = reExpected.match(fullOutput);
            if (matchExpected.hasMatch()) expectedFw = matchExpected.captured(1);

            QRegularExpressionMatch matchSupport = reSupport.match(fullOutput);
            if (matchSupport.hasMatch()) supportedDevs = matchSupport.captured(1);

            QRegularExpressionMatchIterator warIt = reWarning.globalMatch(fullOutput);
            while (warIt.hasNext()) {
                warnings.append(warIt.next().captured(1));
            }

            m_statusLog->appendPlainText(QString("DEVICE CONNECTED: %1").arg(model));
            m_statusLog->appendPlainText(QString("FIRMWARE: %1").arg(firmware));
            if (!expectedFw.isEmpty()) {
                m_statusLog->appendPlainText(QString("EXPECTED FW: %1").arg(expectedFw));
            }
            m_statusLog->appendPlainText(QString("SERIAL:   %1").arg(serial));
            m_statusLog->appendPlainText(QString("DEVICE CODE: %1").arg(deviceCode));
            m_statusLog->appendPlainText(QString("MANUFACTURED: %1").arg(mfg));
            m_statusLog->appendPlainText(QString("USB SPEED: %1").arg(usbSpeed));
            m_statusLog->appendPlainText(QString("VOLTAGE:  %1").arg(voltage));
            m_statusLog->appendPlainText(QString("%1 SUPPORT: %2").arg(model, supportedDevs));

            for (const QString& warn : warnings) {
                m_statusLog->appendPlainText(QString("WARNING: %1").arg(warn));
            }
            
            statusBar()->showMessage(QString("Connected: %1 (%2)").arg(model, voltage), 5000);
            statusBar()->setStyleSheet("color: #9e692cff; font-weight: bold;");
            detailProcess->deleteLater();
          });
          detailProcess->start("minipro", {"-V"});
        } else {
          m_statusLog->appendPlainText("Programmer disconnected");
          statusBar()->showMessage("Programmer Disconnected", 5000);
          statusBar()->setStyleSheet("color: #C62828; font-weight: bold;");
        }
      }
      checkProcess->deleteLater();
    });
    checkProcess->start("lsusb");
  });
  timer->start(1000);

  statusBar()->showMessage("Initializing...");
}

MainWindow::~MainWindow() {
  if (m_process->state() == QProcess::Running) {
    m_process->kill();
    m_process->waitForFinished();
  }
}

void MainWindow::createCentralWidget() {
  QWidget *mainContainer = new QWidget(this);
  QVBoxLayout *mainLayout = new QVBoxLayout(mainContainer);
  mainLayout->setContentsMargins(0, 0, 0, 0);
  mainLayout->setSpacing(0);

  // 1. Top Panel (Vartoulo Header) - DIRECT WIDGET
  m_topPanel = new TopPanel(mainContainer);
  connect(m_topPanel, &TopPanel::clearLogRequested, this, &MainWindow::onClearLogClicked);
  connect(m_topPanel, &TopPanel::saveLogRequested, this, &MainWindow::onSaveLogLogClicked);
  mainLayout->addWidget(m_topPanel);

  // 2. Middle Row (Workspace)
  QWidget *workspaceContainer = new QWidget(mainContainer);
  QHBoxLayout *centralLayout = new QHBoxLayout(workspaceContainer);
  centralLayout->setContentsMargins(5, 5, 5, 5);
  centralLayout->setSpacing(10);

  // Panel 1: Hex Editor (Left)
  m_hexEditor = new HexEditorWidget(workspaceContainer);
  m_hexEditor->setFixedWidth(m_hexEditor->fullContentWidth());
  centralLayout->addWidget(m_hexEditor);

  // Panel 2: Activity Log (Center)
  QFrame *logFrame = new QFrame(workspaceContainer);
  logFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Plain);
  logFrame->setMinimumWidth(400); // Increased minimum
  QVBoxLayout *logLayout = new QVBoxLayout(logFrame);
  logLayout->setContentsMargins(0, 0, 0, 0);
  
  m_statusLog = new QPlainTextEdit(logFrame);
  m_statusLog->setReadOnly(true);
  m_statusLog->setFrameStyle(QFrame::NoFrame);
  logLayout->addWidget(m_statusLog);
  centralLayout->addWidget(logFrame, 1);

  // Panel 3: ZIF Socket (Right)
  QFrame *zifFrame = new QFrame(workspaceContainer);
  zifFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Plain);
  zifFrame->setMinimumWidth(180);
  zifFrame->setMaximumWidth(250);
  QVBoxLayout *zifLayout = new QVBoxLayout(zifFrame);
  
  QLabel *zifTitle = new QLabel("ZIF-40 SOCKET");
  zifTitle->setObjectName("zifTitle");
  zifLayout->addWidget(zifTitle);
  
  m_zifWidget = new ZifWidget(zifFrame);
  zifLayout->addWidget(m_zifWidget, 0, Qt::AlignCenter);
  centralLayout->addWidget(zifFrame);

  mainLayout->addWidget(workspaceContainer, 1);
  setCentralWidget(mainContainer);
}

void MainWindow::createToolbar() {
  m_toolbar = addToolBar("Main Toolbar");
  m_toolbar->setMovable(false);
  m_toolbar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
  m_toolbar->setIconSize(QSize(24, 24));

  auto addAction = [this](const QString &text, QStyle::StandardPixmap icon, const char* slot) {
    QAction *action = m_toolbar->addAction(qApp->style()->standardIcon(icon), text);
    connect(action, SIGNAL(triggered()), this, slot);
    return action;
  };

  addAction("LOAD", QStyle::SP_DialogOpenButton, SLOT(onLoadClicked()));
  addAction("SAVE", QStyle::SP_DialogSaveButton, SLOT(onSaveClicked()));
  m_toolbar->addSeparator();
  addAction("AUTO", QStyle::SP_BrowserReload, SLOT(onAutoClicked()));
  addAction("CHECK", QStyle::SP_MessageBoxInformation, SLOT(onCheckClicked()));
  addAction("BLANK", QStyle::SP_DialogCancelButton, SLOT(onBlankClicked()));
  addAction("VERIFY", QStyle::SP_DialogApplyButton, SLOT(onVerifyClicked()));
  m_toolbar->addSeparator();
  addAction("READ", QStyle::SP_ArrowDown, SLOT(onReadClicked()));
  addAction("PROG.", QStyle::SP_ArrowUp, SLOT(onProcClicked()));
  addAction("ERASE", QStyle::SP_DialogResetButton, SLOT(onEraseClicked()));

  m_toolbar->addSeparator();
  m_stopAction = m_toolbar->addAction(qApp->style()->standardIcon(QStyle::SP_BrowserStop), "STOP");
  m_stopAction->setVisible(false);
  connect(m_stopAction, &QAction::triggered, this, &MainWindow::onStopClicked);
}

void MainWindow::createDockWidgets() {
  // We are now using CentralWidget and Top/Bottom Docks instead of side docks
}

void MainWindow::createBottomPanel() {
  QDockWidget *bottomDock = new QDockWidget("Programming Options", this);
  bottomDock->setFeatures(QDockWidget::NoDockWidgetFeatures);
  bottomDock->setAllowedAreas(Qt::BottomDockWidgetArea);
  
  QWidget *container = new QWidget(bottomDock);
  QHBoxLayout *layout = new QHBoxLayout(container);
  layout->setContentsMargins(10, 5, 10, 5);
  layout->setSpacing(15);

  m_pinDetect = new QCheckBox("Pin Detect", container);
  m_eraseBefore = new QCheckBox("Erase before", container);
  m_verifyAfter = new QCheckBox("Verify after", container);
  m_skipBlank = new QCheckBox("Skip Blank", container);
  m_blankCheck = new QCheckBox("Blank Check", container);
  m_autoSnNum = new QCheckBox("Auto SN_NUM", container);
  m_unprotect = new QCheckBox("Unprotect before programming", container);
  m_unprotect->setChecked(true); // Always checked as requested
  m_skipIdCheck = new QCheckBox("Skip ID Check", container);

  layout->addWidget(m_pinDetect);
  layout->addWidget(m_eraseBefore);
  layout->addWidget(m_verifyAfter);
  layout->addWidget(m_skipBlank);
  layout->addWidget(m_blankCheck);
  layout->addWidget(m_autoSnNum);
  layout->addWidget(m_skipIdCheck);
  layout->addWidget(m_unprotect);

  layout->addStretch();
  
  layout->addWidget(new QLabel("SPI Clock:"));
  m_spiClock = new QComboBox(container);
  m_spiClock->addItems({"Auto", "1 MHz", "2 MHz", "4 MHz", "8 MHz", "10 MHz", "12 MHz", "16 MHz", "20 MHz", "24 MHz"});
  m_spiClock->setMaximumWidth(120);
  layout->addWidget(m_spiClock);

  bottomDock->setWidget(container);
  addDockWidget(Qt::BottomDockWidgetArea, bottomDock);
}

void MainWindow::applyLightTheme() {
  QFile file(":/res/light_theme.qss");
  QString qss;
  if (file.open(QFile::ReadOnly)) {
    qss = QLatin1String(file.readAll());
  } else {
    // Modern Engineering Light Theme
    qss = R"(
      QMainWindow, QDialog { background-color: #F8F9FA; }
      QDockWidget { color: #343A40; font-weight: 500; border: 1px solid #DEE2E6; }
      QDockWidget::title { background: #E9ECEF; padding-left: 12px; padding-top: 6px; border-bottom: 1px solid #DEE2E6; }
      QToolBar { background: #FFFFFF; border-bottom: 1px solid #DEE2E6; spacing: 8px; padding: 3px; }
      QToolButton { color: #495057; padding: 4px 8px; border-radius: 4px; border: 1px solid transparent; font-weight: bold; font-size: 10px; }
      QToolButton:hover { background: #F1F3F5; border: 1px solid #CED4DA; }
      QStatusBar { background: #F8F9FA; color: #6C757D; border-top: 1px solid #DEE2E6; padding: 2px; }
      QMenuBar { background: #FFFFFF; color: #212529; border-bottom: 1px solid #DEE2E6; }
      QMenuBar::item:selected { background: #E9ECEF; }
      QGroupBox { border: 1px solid #DEE2E6; border-radius: 8px; margin-top: 12px; color: #495057; font-weight: 600; background: #FFFFFF; }
      QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 4px; }
      QCheckBox { color: #495057; spacing: 8px; }
      QComboBox { background: #FFFFFF; color: #212529; border: 1px solid #CED4DA; padding: 4px; border-radius: 4px; }
      QLineEdit { background: #FFFFFF; color: #212529; border: 1px solid #CED4DA; padding: 4px; border-radius: 4px; }
      QPushButton { background: #007BFF; color: #FFFFFF; border: none; padding: 8px 16px; border-radius: 5px; font-weight: bold; }
      QPushButton:hover { background: #0056B3; }
      QTabWidget::pane { border: 1px solid #DEE2E6; background: #FFFFFF; border-radius: 4px; }
      QTabBar::tab { background: #F1F3F5; color: #6C757D; padding: 10px 24px; margin-right: 2px; border-top-left-radius: 4px; border-top-right-radius: 4px; }
      QTabBar::tab:selected { background: #FFFFFF; color: #007BFF; border-bottom: 3px solid #007BFF; font-weight: bold; }
      QPlainTextEdit { background: #FFFFFF; color: #212529; border: none; font-family: 'Source Code Pro', 'Courier New'; font-size: 10pt; }
      QListWidget { border: 1px solid #CED4DA; background: #FFFFFF; color: #212529; font-size: 10px; }
      QListWidget::item:selected { background: #E9ECEF; color: #007BFF; }
      #descLabel { background: #FFF3CD; padding: 5px; border-radius: 4px; color: #856404; }
      QScrollBar:vertical { background: #F8F9FA; width: 14px; border: none; }
      QScrollBar::handle:vertical { background: #DEE2E6; border-radius: 7px; min-height: 24px; margin: 2px; }
      QScrollBar::handle:vertical:hover { background: #ADB5BD; }
      #mainProgressBar { border: 1px solid #CED4DA; border-radius: 8px; text-align: center; background-color: #EEE; }
      #mainProgressBar::chunk { background-color: #007BFF; border-radius: 7px; }
      #zifTitle { font-weight: bold; background: #E9ECEF; padding: 4px; color: #212529; }
      TopPanel { background-color: #F8F9FA; border-bottom: 1px solid #DEE2E6; }
      TopPanel QGroupBox { font-weight: bold; font-size: 10px; color: #495057; border: 1px solid #CED4DA; margin-top: 10px; padding: 5px; }
      TopPanel QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px; }
      TopPanel QLabel { color: #212529; font-size: 10px; }
      TopPanel QRadioButton { font-size: 10px; color: #212529; }
      TopPanel QCheckBox { font-size: 10px; color: #212529; }
      TopPanel QComboBox { font-size: 10px; padding: 2px; }
      TopPanel QPushButton { font-size: 10px; padding: 4px 8px; border: 1px solid #CED4DA; border-radius: 3px; background-color: #FFFFFF; color: #495057; }
      TopPanel QPushButton:hover { background-color: #E9ECEF; border-color: #ADB5BD; }
      TopPanel QPushButton:pressed { background-color: #DEE2E6; }
      #infoLabel { color: #007BFF; font-weight: normal; }
      #logoLabel { font-weight: bold; font-style: italic; color: #6C757D; font-size: 18px; }
      #upgradeLink a { color: #007BFF; text-decoration: none; }
    )";
  }
  qApp->setStyleSheet(qss);
}

void MainWindow::applyDarkTheme() {
  QFile file(":/res/dark_theme.qss");
  QString qss;
  if (file.open(QFile::ReadOnly)) {
    qss = QLatin1String(file.readAll());
  } else {
    // Modern Engineering Dark Theme
    qss = R"(
      QMainWindow, QDialog { background-color: #212529; }
      QDockWidget { color: #E9ECEF; font-weight: 500; border: 1px solid #495057; }
      QDockWidget::title { background: #343A40; padding-left: 12px; padding-top: 6px; border-bottom: 1px solid #495057; }
      QToolBar { background: #2B3035; border-bottom: 1px solid #495057; spacing: 8px; padding: 3px; }
      QToolButton { color: #E9ECEF; padding: 4px 8px; border-radius: 4px; border: 1px solid transparent; font-weight: bold; font-size: 10px; }
      QToolButton:hover { background: #343A40; border: 1px solid #495057; }
      QStatusBar { background: #212529; color: #ADB5BD; border-top: 1px solid #495057; padding: 2px; }
      QMenuBar { background: #2B3035; color: #E9ECEF; border-bottom: 1px solid #495057; }
      QMenuBar::item:selected { background: #343A40; }
      QGroupBox { border: 1px solid #495057; border-radius: 8px; margin-top: 12px; color: #E9ECEF; font-weight: 600; background: #2B3035; }
      QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 4px; }
      QCheckBox { color: #E9ECEF; spacing: 8px; }
      QComboBox { background: #2B3035; color: #E9ECEF; border: 1px solid #495057; padding: 4px; border-radius: 4px; }
      QLineEdit { background: #2B3035; color: #E9ECEF; border: 1px solid #495057; padding: 4px; border-radius: 4px; }
      QPushButton { background: #007BFF; color: #FFFFFF; border: none; padding: 8px 16px; border-radius: 5px; font-weight: bold; }
      QPushButton:hover { background: #0056B3; }
      QTabWidget::pane { border: 1px solid #495057; background: #2B3035; border-radius: 4px; }
      QTabBar::tab { background: #343A40; color: #ADB5BD; padding: 10px 24px; margin-right: 2px; border-top-left-radius: 4px; border-top-right-radius: 4px; }
      QTabBar::tab:selected { background: #2B3035; color: #0D6EFD; border-bottom: 3px solid #0D6EFD; font-weight: bold; }
      QPlainTextEdit { background: #212529; color: #E9ECEF; border: none; font-family: 'Source Code Pro', 'Courier New'; font-size: 10pt; }
      QListWidget { border: 1px solid #495057; background: #2B3035; color: #E9ECEF; font-size: 10px; }
      QListWidget::item:selected { background: #343A40; color: #0D6EFD; }
      #descLabel { background: #343A40; padding: 5px; border-radius: 4px; color: #E9ECEF; border: 1px solid #495057; }
      QScrollBar:vertical { background: #212529; width: 14px; border: none; }
      QScrollBar::handle:vertical { background: #495057; border-radius: 7px; min-height: 24px; margin: 2px; }
      QScrollBar::handle:vertical:hover { background: #6C757D; }
      QLabel { color: #E9ECEF; }
      #mainProgressBar { border: 1px solid #495057; border-radius: 8px; text-align: center; background-color: #343A40; color: #E9ECEF; }
      #mainProgressBar::chunk { background-color: #0D6EFD; border-radius: 7px; }
      #zifTitle { font-weight: bold; background: #343A40; padding: 4px; color: #E9ECEF; }
      TopPanel { background-color: #212529; border-bottom: 1px solid #495057; }
      TopPanel QGroupBox { font-weight: bold; font-size: 10px; color: #E9ECEF; border: 1px solid #495057; margin-top: 10px; padding: 5px; background: #2B3035; }
      TopPanel QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px; }
      TopPanel QLabel { color: #E9ECEF; font-size: 10px; }
      TopPanel QRadioButton { font-size: 10px; color: #E9ECEF; }
      TopPanel QCheckBox { font-size: 10px; color: #E9ECEF; }
      TopPanel QComboBox { font-size: 10px; padding: 2px; background: #2B3035; color: #E9ECEF; border: 1px solid #495057; }
      TopPanel QPushButton { font-size: 10px; padding: 4px 8px; border: 1px solid #495057; border-radius: 3px; background-color: #2B3035; color: #E9ECEF; }
      TopPanel QPushButton:hover { background-color: #343A40; border-color: #6C757D; }
      TopPanel QPushButton:pressed { background-color: #495057; }
      #infoLabel { color: #0D6EFD; font-weight: normal; }
      #logoLabel { font-weight: bold; font-style: italic; color: #ADB5BD; font-size: 18px; }
      #upgradeLink a { color: #0D6EFD; text-decoration: none; }
    )";
  }
  qApp->setStyleSheet(qss);
}

// Slot Implementations
void MainWindow::onLoadClicked() {
  QString fileName = QFileDialog::getOpenFileName(this, "Load Binary File", "", "Binary Files (*.bin);;Hex Files (*.hex);;All Files (*)");
  if (!fileName.isEmpty()) {
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly)) {
      m_hexEditor->setData(file.readAll());
      m_statusLog->appendPlainText("Loaded: " + QFileInfo(fileName).fileName());
    }
  }
}

void MainWindow::onSaveClicked() {
  QString defaultName = m_currentDevice.isEmpty() ? "untitled.bin" : m_currentDevice + ".bin";
  QString fileName = QFileDialog::getSaveFileName(this, "Save Binary File", defaultName, "Binary Files (*.bin);;Hex Files (*.hex)");
  if (!fileName.isEmpty()) {
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly)) {
      file.write(m_hexEditor->data());
      m_statusLog->appendPlainText("Saved: " + QFileInfo(fileName).fileName());
    }
  }
}

void MainWindow::onAutoClicked() {
  AutoSearchDialog dialog(this);
  if (dialog.exec() == QDialog::Accepted) {
      QString device = dialog.selectedDevice();
      QString package = dialog.selectedPackage();
      int pins = dialog.selectedPins();
      
      if (!device.isEmpty()) {
          m_statusLog->appendPlainText(device + " (" + package + ")");
          m_statusLog->appendPlainText("  Memory Size : " + getFlashSizeInfo(device));
          m_currentDevice = device;
          m_currentPackage = package;
          
          // Update the TopPanel and ZIF view
          m_topPanel->setDeviceDetails(device, package);
          m_zifWidget->setChipDisplay(pins);
          
          updateGlobalStatus("Selected Device: " + device);
      }
  }
}
void MainWindow::onCheckClicked() { executeMinipro({"--check"}); }
void MainWindow::onBlankClicked() { executeMinipro({"--blank"}); }
void MainWindow::onVerifyClicked() { 
    QStringList args;
    args << "--verify";
    if (m_skipIdCheck && m_skipIdCheck->isChecked()) args << "-y";
    executeMinipro(args); 
}
void MainWindow::onReadClicked() {
  if (m_currentDevice.isEmpty()) {
    QMessageBox::warning(this, "No Device", "Please select a flash using AUTO first.");
    return;
  }

  QString fullDevice = m_currentDevice;
  if (!m_currentPackage.isEmpty()) {
    fullDevice += "@" + m_currentPackage;
  }

  m_statusLog->appendPlainText(QString("Reading %1...").arg(fullDevice));
  m_pendingAction = Action::Reading;
  
  QStringList args;
  args << "--read" << "temp_read.bin" << "-p" << fullDevice;
  if (m_skipIdCheck && m_skipIdCheck->isChecked()) args << "-y";
  executeMinipro(args);
}
void MainWindow::onProcClicked() { 
    if (m_currentDevice.isEmpty()) {
        QMessageBox::warning(this, "No Device", "Please select a flash using AUTO first.");
        return;
    }

    // Save current editor data to temp.bin for writing
    QFile file("temp.bin");
    if (file.open(QIODevice::WriteOnly)) {
        file.write(m_hexEditor->data());
        file.close();
    } else {
        m_statusLog->appendPlainText("Error: Could not create temp.bin for writing.");
        return;
    }

    QString dev = m_currentDevice;
    if (!m_currentPackage.isEmpty()) dev += "@" + m_currentPackage;
    
    QStringList args;
    args << "--write" << "temp.bin" << "-p" << dev;
    
    if (m_unprotect->isChecked()) args << "-u";
    if (m_pinDetect->isChecked()) args << "-z";
    if (m_skipIdCheck->isChecked()) args << "-y";
    
    // Add SPI clock if selected and not "Auto"
    if (m_spiClock->currentText() != "Auto") {
        QString mhz = m_spiClock->currentText().section(" ", 0, 0);
        args << "-o" << "spi_clock=" + mhz;
    }

    m_pendingAction = Action::Writing;
    executeMinipro(args); 
}
void MainWindow::onEraseClicked() { 
    if (m_currentDevice.isEmpty()) {
        QMessageBox::warning(this, "No Device selected", "Please select a flash model first using the AUTO or Manual select.");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Erase", 
                                  "Are you sure you want to erase the chip?\nThis action cannot be undone.",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::No) return;

    QString dev = m_currentDevice;
    if (!m_currentPackage.isEmpty()) dev += "@" + m_currentPackage;
    
    QStringList args;
    args << "--erase" << "-p" << dev;
    if (m_skipIdCheck && m_skipIdCheck->isChecked()) args << "-y";
    
    m_pendingAction = Action::Erasing;
    executeMinipro(args); 
}
void MainWindow::onCalcuClicked() { m_statusLog->appendPlainText("CALCU. Action Triggered"); }
void MainWindow::onAboutClicked() { 
    QMessageBox::about(this, "About", 
        "Minipro GUI - Vartoulo Edition\n\n"
        "Owner: Omar Tharwat (Vartoulo Inc.)\n"
        "Location: Egypt\n"
        "Website: vartoulo.com\n"
        "Whatsapp: +201004992967\n\n"
        "A professional UI overhaul for minipro."); 
}

void MainWindow::onExitClicked() { close(); }

void MainWindow::onStopClicked() {
    if (m_process->state() == QProcess::Running) {
        if (m_pendingAction == Action::Erasing) {
            QMessageBox::StandardButton reply = QMessageBox::warning(this, "Safe Stop Warning",
                "Stopping an ERASE operation can leave the programmer in an unstable state or freeze the hardware.\n\nAre you sure you want to stop?",
                QMessageBox::Yes | QMessageBox::No);
            if (reply == QMessageBox::No) return;
        }

        m_statusLog->appendPlainText("\n[STOPPING] Attempting to terminate process safely...");
        m_process->terminate();
        
        // Wait up to 2 seconds for clean exit, then kill if still running
        if (!m_process->waitForFinished(2000)) {
            m_process->kill();
            m_statusLog->appendPlainText("[STOPPED] Process killed (did not terminate in time).");
        } else {
            m_statusLog->appendPlainText("[STOPPED] Operation terminated by user.");
        }
    }
}

void MainWindow::onClearLogClicked() {
  m_statusLog->clear();
  m_statusLog->appendPlainText("Log cleared.");
}

void MainWindow::onSaveLogLogClicked() {
  QString fileName = QFileDialog::getSaveFileName(this, "Save Log Output", "log.txt", "Text Files (*.txt);;All Files (*)");
  if (!fileName.isEmpty()) {
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
      QTextStream out(&file);
      out << m_statusLog->toPlainText();
      file.close();
      statusBar()->showMessage("Log saved to " + QFileInfo(fileName).fileName(), 5000);
    }
  }
}

void MainWindow::updateGlobalStatus(const QString &status) {
  statusBar()->showMessage(status);
}

void MainWindow::executeMinipro(const QStringList &args) {
  if (m_process->state() != QProcess::NotRunning) {
    m_statusLog->appendPlainText("Process already running...");
    return;
  }
  
  setControlsEnabled(false);
  m_statusLog->appendPlainText("> minipro " + args.join(" "));
  
  if (m_pendingAction == Action::Erasing) {
      m_progressBar->setRange(0, 0); // Indeterminate pulsing
  } else {
      m_progressBar->setRange(0, 100);
      m_progressBar->setValue(0);
  }
  
  m_progressBar->setVisible(true);
  m_process->start("minipro", args);
}

void MainWindow::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus) {
  setControlsEnabled(true);
  m_progressBar->setVisible(false);
  m_progressBar->setRange(0, 100); // Reset from indeterminate
  m_progressBar->setValue(0);
  
  if (m_pendingAction == Action::Reading && exitCode == 0) {
    QFile file("temp_read.bin");
    if (file.open(QIODevice::ReadOnly)) {
      m_hexEditor->setData(file.readAll());
      m_statusLog->appendPlainText("Read successful..");
      file.close();
      file.remove(); // Clean up temp file
    } else {
      m_statusLog->appendPlainText("Error: Could not open temp_read.bin for loading.");
    }
  } else if (m_pendingAction == Action::Erasing && exitCode == 0) {
      m_hexEditor->setData(QByteArray());
      m_statusLog->appendPlainText("Erase successful..");
  }
  
  m_pendingAction = Action::None;
}

void MainWindow::onReadyReadStandardOutput() {
    handleOutput(QString::fromUtf8(m_process->readAllStandardOutput()));
}

void MainWindow::onReadyReadStandardError() {
    handleOutput(QString::fromUtf8(m_process->readAllStandardError()));
}

void MainWindow::handleOutput(const QString &text) {
    if (text.isEmpty()) return;

    // 1. Clean ANSI escape sequences and carriage returns
    static QRegularExpression ansiRegex("\x1b\\[[0-9;]*[mK]");
    QString cleanText = text;
    cleanText.remove(ansiRegex);
    cleanText.replace("\r", "\n");

    QStringList lines = cleanText.split('\n', Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        QString trimmedLine = line.trimmed();
        if (trimmedLine.isEmpty()) continue;

        // 2. Extract percentage for progress bar
        static QRegularExpression progressRegex("(\\d+)\\s*%");
        QRegularExpressionMatch match = progressRegex.match(trimmedLine);
        if (match.hasMatch()) {
            m_progressBar->setValue(match.captured(1).toInt());
            // If it's a pure progress line (ends with %), skip logging it
            if (trimmedLine.endsWith("%")) continue;
        }

        // 3. Log everything else
        m_statusLog->appendPlainText(trimmedLine);
    }
}

QString MainWindow::getFlashSizeInfo(const QString &model) {
    // Standard SPI Flash density naming: 25Q128 (128Mbit = 16MB)
    QRegularExpression re("(\\d+)[a-zA-Z]*$");
    QRegularExpressionMatch match = re.match(model);
    
    if (match.hasMatch()) {
        long mbits = match.captured(1).toLong();
        
        // Handle density codes (e.g., 128, 64, 32)
        long bytes = (mbits * 1024 * 1024) / 8;
        
        if (mbits >= 1) {
            QString hexSize = QString("0x%1").arg(bytes, 8, 16, QChar('0')).toUpper();
            QString mbSize;
            if (mbits >= 8) {
                mbSize = QString("(%1MB)").arg(mbits / 8);
            } else {
                mbSize = QString("(%1KB)").arg(mbits * 128);
            }
            return QString("%1 , %2").arg(hexSize, mbSize);
        }
    }
    
    return "0x00000000 , (Unknown)";
}
void MainWindow::setControlsEnabled(bool enabled) {
    // Individually enable/disable toolbar actions instead of the whole toolbar
    for (QAction *action : m_toolbar->actions()) {
        if (action != m_stopAction) {
            action->setEnabled(enabled);
        }
    }
    
    // Toggle STOP button visibility
    m_stopAction->setVisible(!enabled);
    m_stopAction->setEnabled(!enabled);

    m_topPanel->setEnabled(enabled);
    
    // Disable bottom panel child widgets
    m_pinDetect->setEnabled(enabled);
    m_eraseBefore->setEnabled(enabled);
    m_verifyAfter->setEnabled(enabled);
    m_skipBlank->setEnabled(enabled);
    m_blankCheck->setEnabled(enabled);
    m_autoSnNum->setEnabled(enabled);
    m_skipIdCheck->setEnabled(enabled);
    m_unprotect->setEnabled(enabled);
    if (m_spiClock) m_spiClock->setEnabled(enabled);
}
