// Dato.qml · un nombre a la izquierda y su valor a la derecha.
import QtQuick
import "."

Item {
    property alias nombre: izquierda.text
    property alias valor: derecha.text
    property real sangria: 288               // a cuánto empieza el valor
    width: 560; height: 24
    Texto { id: izquierda; color: Paleta.textoSecundario }
    Texto { id: derecha; objectName: "valor_" + izquierda.text; x: parent.sangria; width: parent.width - x; fuerte: true; fontSizeMode: Text.HorizontalFit; minimumPixelSize: 14 }
}
