// Vacio.qml · recuadro de una lista sin filas. Los textos llegan de la lógica.
import QtQuick
import "."

Rectangle {
    property string titulo
    property string texto

    width: 1856
    height: 240
    color: Paleta.fondo
    border.width: 1
    border.color: Paleta.borde
    Texto { y: 72; width: parent.width; horizontalAlignment: Text.AlignHCenter; tam: 28; fuerte: true; text: parent.titulo }
    Texto { y: 124; width: parent.width; horizontalAlignment: Text.AlignHCenter; tam: 22; color: Paleta.textoSecundario; text: parent.texto }
}
