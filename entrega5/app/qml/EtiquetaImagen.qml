// EtiquetaImagen.qml · rótulo del mapa cuando se ve la imagen que ha cargado la persona.
import QtQuick
import "."

Rectangle {
    x: 16; y: 16
    width: 250; height: 32
    color: Paleta.fondo
    Texto { x: 10; y: 5; tam: 18; fuerte: true; text: "Con la imagen cargada" }
}
