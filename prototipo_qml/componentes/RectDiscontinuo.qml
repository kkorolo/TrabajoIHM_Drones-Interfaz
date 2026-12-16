// RectDiscontinuo.qml · rectángulo con borde discontinuo (geovalla, caja de firma).
// Rectangle no dibuja bordes discontinuos, por eso se usa un Canvas.
import QtQuick

Canvas {
    id: r
    property color color: "#111111"
    property int grosor: 4
    property var trazo: [12, 8]

    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()
    onPaint: {
        var c = getContext("2d")
        c.reset()
        c.strokeStyle = r.color
        c.lineWidth = r.grosor
        c.setLineDash(r.trazo)
        c.strokeRect(r.grosor / 2, r.grosor / 2, width - r.grosor, height - r.grosor)
    }
}
