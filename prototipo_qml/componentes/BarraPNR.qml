// BarraPNR.qml · margen de batería para volver a casa (punto de no retorno).
// El borde izquierdo es la marca PNR. La parte gris es el margen.
// Sin margen (alarma): la barra va vacía y dice cuánto falta.
import QtQuick
import Prototipo 1.0

Rectangle {
    id: pnr
    property bool sinMargen: false
    property int margen: 26        // % de margen (valor de ejemplo)
    property int faltan: 11        // % que falta con la alarma (41 % necesario − 30 % disponible)

    width: 1856
    height: 40
    color: Theme.g0
    border.width: 1
    border.color: Theme.g4

    // Margen para volver (el ancho de la barra es el 100 % de la batería)
    Rectangle {
        visible: !pnr.sinMargen
        x: 0; y: 0
        width: parent.width * pnr.margen / 100
        height: parent.height
        color: "#9A9A9A"
    }

    // Marca PNR en el borde izquierdo
    Rectangle { x: 0; y: 0; width: 4; height: parent.height; color: Theme.g5 }

    Row {
        x: 16
        anchors.verticalCenter: parent.verticalCenter
        spacing: 12
        Text { text: "PNR"; font.pixelSize: Theme.tEtiqueta; font.weight: Font.Bold; color: Theme.g5 }
        Text {
            text: pnr.sinMargen ? "Faltan " + pnr.faltan + " % para volver"
                                : "Margen para volver " + pnr.margen + " %"
            font.pixelSize: Theme.tEtiqueta
            font.weight: Font.DemiBold
            color: Theme.g5
        }
    }
}
