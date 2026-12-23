// AvisoLista.qml · lo que acaba de pasar, encima de una lista: «Misión guardada. Ábrala para prepararla».
import QtQuick
import "."

Rectangle {
    property alias texto: escrito.text
    visible: texto !== ""
    x: 640
    width: 1248; height: 56
    color: Paleta.fondo
    border.width: 1
    border.color: Paleta.borde
    Texto { id: escrito; x: 16; y: 16; width: 1216; elide: Text.ElideRight; fuerte: true }
}
