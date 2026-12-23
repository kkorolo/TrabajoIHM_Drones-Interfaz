# Pruebas de la lógica con Qt Test. No necesitan pantalla.
TARGET = pruebas
QT += testlib
CONFIG += console testcase
CONFIG -= app_bundle
include(../logica/logica.pri)
SOURCES += tst_logica.cpp
DEFINES += EJEMPLOS=\\\"$$PWD/../ejemplos\\\"
