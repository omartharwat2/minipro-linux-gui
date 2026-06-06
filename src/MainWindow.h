/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <QDockWidget>
#include <QTabWidget>
#include <QProcess>
#include <QStatusBar>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QProgressBar>

#include "HexEditorWidget.h"
#include "ZifWidget.h"
#include "TopPanel.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

 private slots:
  void onLoadClicked();
  void onSaveClicked();
  void onAutoClicked();
  void onCheckClicked();
  void onBlankClicked();
  void onVerifyClicked();
  void onReadClicked();
  void onProcClicked();
  void onEraseClicked();
  void onCalcuClicked();
  void onAboutClicked();
  void onExitClicked();

  void onClearLogClicked();
  void onSaveLogLogClicked();

  void updateGlobalStatus(const QString &status);
  void executeMinipro(const QStringList &args);
  void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
  void onReadyReadStandardOutput();
  void onReadyReadStandardError();
  void onStopClicked();
  void handleOutput(const QString &text);

 private:
  void createToolbar();
  void createCentralWidget();
  void createBottomPanel();
  void createDockWidgets();
  void applyLightTheme();
  void applyDarkTheme();
  QString getFlashSizeInfo(const QString &model);
  void setControlsEnabled(bool enabled);

  // Core Widgets
  QToolBar *m_toolbar;
  QAction *m_stopAction;
  HexEditorWidget *m_hexEditor;
  ZifWidget *m_zifWidget;
  TopPanel *m_topPanel;
  QDockWidget *m_logDock;
  QPlainTextEdit *m_statusLog;
  QProgressBar *m_progressBar;
  QTabWidget *m_bottomTabs;

  // Process handling
  QProcess *m_process;
  QString m_currentDevice;
  QString m_currentPackage;
  
  enum class Action { None, Reading, Writing, Erasing } m_pendingAction = Action::None;
  
  bool m_programmerConnected = false;
  bool m_firstPoll = true;

  // Options Panel Widgets
  QCheckBox *m_pinDetect;
  QCheckBox *m_eraseBefore;
  QCheckBox *m_verifyAfter;
  QCheckBox *m_skipBlank;
  QCheckBox *m_blankCheck;
  QCheckBox *m_autoSnNum;
  QCheckBox *m_skipIdCheck;

  // Others Panel Widgets
  QCheckBox *m_unprotect;
  QComboBox *m_spiClock;
};

#endif // MAINWINDOW_H
