/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include <QApplication>

#include "MainWindow.h"

int main(int argc, char *argv[]) {
  QApplication application(argc, argv);
  QGuiApplication::setWindowIcon(QIcon(":/res/AppIcon.png"));
  QCoreApplication::setOrganizationName("Vartoulo Inc.");
  QCoreApplication::setOrganizationDomain("vartoulo.com");
  QCoreApplication::setApplicationName("minipro-gui");

  MainWindow window;
  window.show();

  return application.exec();
}