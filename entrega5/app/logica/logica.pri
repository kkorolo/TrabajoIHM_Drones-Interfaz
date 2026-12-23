# Archivos de la lógica. Los usan la aplicación y las pruebas.
QT += quick sql network gui
CONFIG += c++17
INCLUDEPATH += $$PWD

CLASES = Accesos Alarmas Asistente BaseDatos Bateria DatosEjemplo Estacion Formato FuenteDronDemo Geo Gestor \
         Hallazgos Historicos Imagenes Informes Inspecciones ListaDatos Mapas MapaVista Misiones Navegacion \
         Planificador Prevuelo \
         Registro Rutas Sesion Simulacion Tablero Vuelo
for(clase, CLASES) {
    HEADERS += $$PWD/$${clase}.h
    SOURCES += $$PWD/$${clase}.cpp
}
RESOURCES += $$PWD/../imagenes.qrc
HEADERS += $$PWD/FuenteDron.h $$PWD/Umbrales.h
