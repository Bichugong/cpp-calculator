QT += widgets
CONFIG += c++20
TEMPLATE = app
TARGET = calculator

SOURCES += main.cpp calculator.cpp mainwindow.cpp
HEADERS += calculator.h mainwindow.h
FORMS += mainwindow.ui