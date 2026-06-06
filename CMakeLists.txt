################################################################################
# Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
# Licensed under the MIT License. See LICENSE file for details.
# Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
################################################################################

cmake_minimum_required(VERSION 3.22)

set(PROJECT_NAME "minipro-gui")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(${PROJECT_NAME} LANGUAGES C CXX)

# Optimization flags
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_MINSIZEREL "${CMAKE_CXX_FLAGS_MINSIZEREL} -O3")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

# Clean source files list (CLI Backend only)
set(H_FILES 
    src/MainWindow.h
    src/HexEditorWidget.h
    src/ZifWidget.h
    src/TopPanel.h
    src/AutoSearchDialog.h
)

set(CPP_FILES 
    src/main.cpp
    src/MainWindow.cpp
    src/HexEditorWidget.cpp
    src/ZifWidget.cpp
    src/TopPanel.cpp
    src/AutoSearchDialog.cpp
)

add_executable(${PROJECT_NAME} ${CPP_FILES} ${H_FILES} resources.qrc)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt::Core
    Qt::Gui
    Qt::Widgets
)

# Installation support
install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin
)