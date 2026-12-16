// MapaVuelo.qml · mapa de «Vuelo» (sitio gris G2) con la geovalla, la ruta, P1, P2, casa (H) y el dron.
// Todo lo que está dentro de la geovalla se coloca en fracciones (0…1) de su tamaño,
// así el contenido se mueve con ella cuando sale el panel de la alarma.
// Los puntos se han medido en el marco F07a de Figma. Son valores de ejemplo del dibujo.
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

    // Marcos con P1, P2 y casa con su batería a la llegada (F07b2, F07c y F07d)
    readonly property bool conPorcentajes: ["F07b2", "F07c", "F07d"].indexOf(estado) >= 0

    color: Theme.g2

    // Ruta cerrada: casa → WP 1…12 → casa. El dron está entre el WP 5 y el 6.
    readonly property var casa: [0.476, 0.822]
    readonly property var ruta: [[0.533, 0.706], [0.457, 0.565], [0.357, 0.452], [0.299, 0.310], [0.398, 0.167], [0.553, 0.112],
                                 [0.711, 0.181], [0.807, 0.323], [0.866, 0.493], [0.788, 0.649], [0.671, 0.735], [0.592, 0.793]]
    readonly property var dron: [0.476, 0.136]
    readonly property var p1: [0.143, 0.481]
    readonly property var p2: [0.836, 0.822]

    function px(f) { return geoX + f * geoW }
    function py(f) { return geoY + f * geoH }

    onGeoXChanged: dibujo.requestPaint()
    onGeoWChanged: dibujo.requestPaint()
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
            font.pixelSize: Theme.tMinimo
            font.weight: Font.DemiBold
            color: Theme.g4
        }
    }

    // Ruta y, en la maniobra (F07e), la línea discontinua del dron a P2.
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
                c.moveTo(mapa.px(mapa.dron[0]), mapa.py(mapa.dron[1]))
                c.lineTo(mapa.px(mapa.p2[0]), mapa.py(mapa.p2[1]))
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
                font.pixelSize: 12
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
                font.pixelSize: Theme.tMinimo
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
        x: mapa.px(mapa.dron[0]) - width - 28; y: mapa.py(mapa.dron[1]) - 24
        text: "DRN-01"
        font.pixelSize: Theme.tMinimo; font.weight: Font.DemiBold; color: Theme.g5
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
        Boton { width: 52; height: 52; texto: "+"; tamTexto: 24 }
        Boton { width: 52; height: 52; texto: "−"; tamTexto: 24 }
        Boton { width: 52; height: 52; texto: "⌖"; tamTexto: 20 }   // centrar en el dron
    }
}
