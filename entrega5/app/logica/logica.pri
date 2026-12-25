# Archivos de la lógica. Los usan la aplicación y las pruebas.
QT += quick sql network gui
CONFIG += c++17
INCLUDEPATH += $$PWD

CLASES = Accesos Alarmas Asistente Aviso BaseDatos Bateria DatosEjemplo Estacion Formato FuenteDronDemo Geo Gestor \
         Hallazgos Historicos Imagenes Informes Inspecciones ListaDatos Mapas MapaVista Misiones Navegacion \
         Planificador Prevuelo \
         Registro Rotulos Rutas Sesion Simulacion Sonido Tablero Vuelo
for(clase, CLASES) {
    HEADERS += $$PWD/$${clase}.h
    SOURCES += $$PWD/$${clase}.cpp
}
RESOURCES += $$PWD/../imagenes.qrc $$PWD/../sonidos.qrc
# Qt Multimedia se instala aparte. Sin ese módulo el programa compila igual, pero las alarmas no suenan.
qtHaveModule(multimedia) {
    QT += multimedia
    DEFINES += CON_SONIDO
} else {
    warning("Falta Qt Multimedia: las alarmas no van a sonar. Se instala con MaintenanceTool.")
}
HEADERS += $$PWD/FuenteDron.h $$PWD/Umbrales.h
