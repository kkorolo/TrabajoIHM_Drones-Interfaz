# Pruebas de la interfaz con Qt Test: cargan la ventana de verdad y la usan con el ratón y el teclado.
TARGET = tst_interfaz
CONFIG += testcase
QT += testlib
include(../logica/logica.pri)
SOURCES += tst_interfaz.cpp
RESOURCES += ../qml.qrc
DEFINES += EJEMPLOS=\\\"$$PWD/../ejemplos\\\"
