// MarcoDiscontinuo.qml · borde de rayas. Rectangle solo sabe hacer el borde continuo.
import QtQuick
import QtQuick.Shapes

Shape {
    id: raiz
    property color linea
    property real grosor: 2
    ShapePath {
        strokeColor: raiz.linea
        strokeWidth: raiz.grosor
        strokeStyle: ShapePath.DashLine
        dashPattern: [8 / raiz.grosor, 6 / raiz.grosor]
        fillColor: "transparent"
        startX: 1; startY: 1
        PathLine { x: raiz.width - 1; y: 1 }
        PathLine { x: raiz.width - 1; y: raiz.height - 1 }
        PathLine { x: 1; y: raiz.height - 1 }
        PathLine { x: 1; y: 1 }
    }
}
