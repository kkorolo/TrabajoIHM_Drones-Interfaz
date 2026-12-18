// MapaVuelo.qml · mapa de «Vuelo» (sitio gris G2) con la geovalla, la ruta, P1, P2, casa (H) y el dron.
// Los puntos son los del marco F07b de Figma, en píxeles del mapa. Son valores de ejemplo del dibujo.
// Sin el panel de la alarma, todo se mueve a la derecha y un poco en vertical (moverX y moverY), como en Figma.
import QtQuick
import Prototipo 1.0

Rectangle {
    id: mapa
    property string estado: "F07a"
    // Geovalla en coordenadas del mapa
    property real geoX: 1068
    property real geoY: 218
    property real geoW: 820
    property real geoH: 568
    property real moverX: 0
    property real moverY: 0

    // Marcos con P1, P2 y casa con su batería a la llegada (F07b2, F07c y F07d)
    readonly property bool conPorcentajes: Nav.alarmaActiva && ["F07b2", "F07c", "F07d"].indexOf(estado) >= 0

    color: Theme.g2

    // Ruta cerrada: casa → WP 1…12 → casa. El dron está entre el WP 5 y el 6.
    readonly property var casa: [950, 690]
    readonly property var ruta: [[998, 626], [934, 546], [854, 482], [806, 402], [886, 322], [1014, 290],
                                 [1142, 330], [1222, 410], [1270, 506], [1206, 594], [1110, 642], [1046, 674]]
    readonly property var dronEnRuta: [950, 306]
    readonly property var p1: [678, 498]
    readonly property var p2: [1246, 690]
    // Punto de destino de la maniobra. «Aquí» es la vertical del dron.
    readonly property var puntoDestino: Nav.destino === "P1" ? p1 : Nav.destino === "P2" ? p2 : Nav.destino === "casa" ? casa : dronEnRuta
    // Desde la fase «Aterrizando», el dron se dibuja justo encima de su destino.
    readonly property var dron: estado === "F07e" && Nav.fase > 0 && Nav.destino !== "aqui"
                                ? [puntoDestino[0], puntoDestino[1] - 43] : dronEnRuta

    function px(x) { return x + moverX }
    function py(y) { return y + moverY }

    onMoverXChanged: dibujo.requestPaint()
    onMoverYChanged: dibujo.requestPaint()
    onEstadoChanged: dibujo.requestPaint()

    RectDiscontinuo {
        x: mapa.geoX; y: mapa.geoY
        width: mapa.geoW; height: mapa.geoH
        color: Theme.g4
        grosor: 3
        trazo: [4, 3]
    }
    Rectangle {
        x: mapa.geoX + 8; y: mapa.geoY + 8
        width: rotulo.width + 12; height: rotulo.height + 4
        color: Theme.g0
        Text {
            id: rotulo
            anchors.centerIn: parent
            text: "Geovalla · zona permitida"
            font.pixelSize: Theme.tEtiqueta
            font.weight: Font.DemiBold
            color: Theme.g4
        }
    }

    // Ruta y, en la maniobra (F07e), la línea discontinua del dron a su destino.
    Canvas {
        id: dibujo
        anchors.fill: parent
        onPaint: {
            var c = getContext("2d")
            c.reset()
            c.strokeStyle = Theme.g5
            c.lineWidth = 3
            c.beginPath()
            c.moveTo(mapa.px(mapa.casa[0]), mapa.py(mapa.casa[1]))
            for (var i = 0; i < mapa.ruta.length; i++)
                c.lineTo(mapa.px(mapa.ruta[i][0]), mapa.py(mapa.ruta[i][1]))
            c.closePath()
            c.stroke()
            if (mapa.estado === "F07e") {
                c.setLineDash([4, 3])
                c.lineWidth = 2
                c.beginPath()
                c.moveTo(mapa.px(mapa.dronEnRuta[0]), mapa.py(mapa.dronEnRuta[1]))
                c.lineTo(mapa.px(mapa.puntoDestino[0]), mapa.py(mapa.puntoDestino[1]))
                c.stroke()
            }
        }
    }

    // Waypoints numerados
    Repeater {
        model: mapa.ruta.length
        Rectangle {
            required property int index
            width: 24; height: 24; radius: 12
            x: mapa.px(mapa.ruta[index][0]) - 12
            y: mapa.py(mapa.ruta[index][1]) - 12
            color: Theme.g0
            border.width: 2; border.color: Theme.g5
            Text {
                anchors.centerIn: parent
                text: parent.index + 1
                font.pixelSize: 14
                font.weight: Font.DemiBold
                color: Theme.g5
            }
        }
    }

    // Casa (H)
    Rectangle {
        x: mapa.px(mapa.casa[0]) - 24; y: mapa.py(mapa.casa[1]) - 24
        width: 48; height: 48; radius: 24
        color: Theme.g0
        border.width: 3; border.color: Theme.g5
        Text { anchors.centerIn: parent; text: "H"; font.pixelSize: 22; font.weight: Font.Bold; color: Theme.g5 }
    }

    // Puntos de aterrizaje de emergencia P1 y P2 (cuadrados)
    Repeater {
        model: [["P1", mapa.p1], ["P2", mapa.p2]]
        Rectangle {
            required property var modelData
            x: mapa.px(modelData[1][0]) - 24; y: mapa.py(modelData[1][1]) - 24
            width: 48; height: 48
            color: Theme.g0
            border.width: 2; border.color: Theme.g5
            Text { anchors.centerIn: parent; text: modelData[0]; font.pixelSize: 20; font.weight: Font.Bold; color: Theme.g5 }
        }
    }

    // Batería a la llegada, debajo de cada punto (F07b2–F07d)
    Repeater {
        model: [["P1: 15 %", mapa.p1], ["Casa: no llega", mapa.casa], ["P2: 22 %", mapa.p2]]
        Rectangle {
            required property var modelData
            visible: mapa.conPorcentajes
            x: mapa.px(modelData[1][0]) - width / 2
            y: mapa.py(modelData[1][1]) + 32
            width: etiqueta.width + 12; height: 26
            color: Theme.g0
            border.width: 1; border.color: Theme.g5
            Text {
                id: etiqueta
                anchors.centerIn: parent
                text: parent.modelData[0]
                font.pixelSize: Theme.tEtiqueta
                font.weight: Font.DemiBold
                color: Theme.g5
            }
        }
    }

    // Dron (triángulo) y su nombre a la izquierda
    Canvas {
        x: mapa.px(mapa.dron[0]) - 18; y: mapa.py(mapa.dron[1]) - 18
        width: 36; height: 36
        onPaint: {
            var c = getContext("2d")
            c.fillStyle = Theme.g5
            c.beginPath()
            c.moveTo(18, 2); c.lineTo(34, 34); c.lineTo(18, 26); c.lineTo(2, 34)
            c.closePath()
            c.fill()
        }
    }
    Text {
        // Parado en hover con el panel, más a la izquierda para no tapar el WP 5. Sobre P2, a la derecha.
        readonly property bool sobreP2: mapa.estado === "F07e" && Nav.fase > 0 && Nav.destino === "P2"
        x: mapa.px(mapa.dron[0]) + (sobreP2 ? 26 : (mapa.moverX === 0 && mapa.estado !== "F07e" ? -91 : -28) - width)
        y: mapa.py(mapa.dron[1]) - 26
        text: "DRN-01"
        font.pixelSize: Theme.tEtiqueta; font.weight: Font.DemiBold; color: Theme.g5
    }

    // Marcador de la foto guardada (F07i)
    Rectangle {
        visible: mapa.estado === "F07i"
        x: mapa.px(mapa.dron[0]) + 32; y: mapa.py(mapa.dron[1]) + 8
        width: 24; height: 24
        color: Theme.g0
        border.width: 2; border.color: Theme.g5
        Rectangle { anchors.centerIn: parent; width: 10; height: 10; radius: 5; color: Theme.g5 }
    }

    // Botones del mapa dentro de la geovalla, arriba a la derecha. No hacen nada en el prototipo.
    Column {
        x: mapa.geoX + mapa.geoW - 16 - 52
        y: mapa.geoY + 16
        spacing: 18
        Boton { width: 52; height: 52; texto: "+"; tamTexto: 22 }
        Boton { width: 52; height: 52; texto: "−"; tamTexto: 22 }
        Boton { width: 52; height: 52; texto: "⌖"; tamTexto: 22 }   // centrar en el dron
    }
}
