// Dato.qml · un nombre a la izquierda y su valor a la derecha.
// La letra no se encoge: a pleno sol no se lee. El valor largo sigue en otra línea y el dato crece (fallos 84 y 86).
import QtQuick
import "."

Item {
    property alias nombre: izquierda.text
    property alias valor: derecha.text
    property real sangria: 288               // a cuánto empieza el valor
    width: 560; height: Math.max(24, derecha.height)
    Texto { id: izquierda; color: Paleta.textoSecundario }
    Texto { id: derecha; objectName: "valor_" + izquierda.text; x: parent.sangria; width: parent.width - x; fuerte: true; wrapMode: Text.Wrap }
}
