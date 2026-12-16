// IconoCasa.qml · casa de 20 × 20 para el botón «Inicio» (mismo dibujo que en Figma).
import QtQuick

Canvas {
    id: icono
    property color color: "#111111"
    width: 20
    height: 20
    onColorChanged: requestPaint()
    onPaint: {
        var c = getContext("2d")
        c.reset()
        c.fillStyle = icono.color
        c.beginPath()
        c.moveTo(10, 1); c.lineTo(19, 9); c.lineTo(16, 9); c.lineTo(16, 18); c.lineTo(12, 18)
        c.lineTo(12, 12); c.lineTo(8, 12); c.lineTo(8, 18); c.lineTo(4, 18); c.lineTo(4, 9); c.lineTo(1, 9)
        c.closePath()
        c.fill()
    }
}
