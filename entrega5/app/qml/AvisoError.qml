// AvisoError.qml · lo que está mal, en rojo y con una señal, para que no dependa solo del color.
import QtQuick
import "."

Item {
    objectName: "error"
    property alias texto: escrito.text
    visible: texto !== ""
    width: 664
    height: Math.max(24, escrito.height)

    Rectangle {
        y: 1
        width: 22; height: 22; radius: 11
        color: Paleta.alta
        Dibujo { trazo: "M 7 7 L 15 15 M 15 7 L 7 15"; linea: Paleta.textoAlta }
    }
    Texto {
        id: escrito
        x: 30; y: 1
        width: parent.width - 30
        tam: 18
        fuerte: true
        wrapMode: Text.WordWrap
        lineHeight: 27
        lineHeightMode: Text.FixedHeight
        color: Paleta.alta
    }
}
