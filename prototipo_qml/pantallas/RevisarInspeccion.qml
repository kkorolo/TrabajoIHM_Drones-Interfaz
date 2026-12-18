// Pantalla 14 · Revisar inspección. Marcos F14a (todas), F14b (filtro «Alta (4)») y F14c (hallazgo del bloque 4).
// Marcador negro = entra en el filtro elegido. Los demás se quedan en blanco, sin desaparecer.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    id: rev
    width: 1920; height: 1080

    readonly property string e: Nav.pantalla
    // F14a y F14b son la misma lista con distinto filtro. F14c abre el hallazgo y mantiene el filtro.
    function filtrar(prioridad) {
        Nav.filtro = prioridad
        Nav.ir(prioridad === "todas" ? "F14a" : "F14b")
    }

    // 12 hallazgos sobre la ruta volada: [x, y] dentro del mapa y prioridad (valores de ejemplo, medidos en Figma).
    // El 4 es «Bloque 4 · junta 4-5 · filtración nueva» (E2). Los de alta son 2, 4, 7 y 10.
    readonly property var hallazgos: [
        [79, 714, "media"], [199, 596, "alta"], [298, 645, "baja"], [419, 516, "alta"],
        [537, 565, "media"], [638, 427, "baja"], [759, 467, "alta"], [856, 327, "media"],
        [949, 375, "media"], [997, 227, "alta"], [900, 138, "baja"], [769, 98, "media"]]
    readonly property var casa: [38, 763]

    BarraEstado { rol: "inspectora"; activa: "Inspecciones" }

    Text {
        x: 32; y: 96
        text: "Línea MT tramo 3 · Completada"
        font.pixelSize: Theme.tTitulo
        font.weight: Font.DemiBold
        color: Theme.g5
    }

    // ── Filtro por prioridad del hallazgo ─────────────────
    Text {
        x: 32; y: 175
        text: "Filtrar por prioridad:"
        font.pixelSize: Theme.tNormal
        font.weight: Font.DemiBold
        color: Theme.g5
    }
    Row {
        x: 288; y: 160
        spacing: 12
        Repeater {
            model: [["Todas (12)", "todas"], ["Alta (4)", "alta"], ["Media (5)", "media"], ["Baja (3)", "baja"]]
            Boton {
                required property var modelData
                width: 180; height: 56
                texto: modelData[0]
                tipo: Nav.filtro === modelData[1] ? "principal" : "secundario"
                onPulsado: rev.filtrar(modelData[1])
            }
        }
    }

    // ── Mapa con la ruta volada y los hallazgos ───────────
    Rectangle {
        id: mapa
        x: 32; y: 232
        width: 1076; height: 816
        color: Theme.g2

        Canvas {
            anchors.fill: parent
            onPaint: {
                var c = getContext("2d")
                c.reset()
                c.strokeStyle = Theme.g5
                c.lineWidth = 4
                c.beginPath()
                c.moveTo(rev.casa[0], rev.casa[1])
                for (var i = 0; i < rev.hallazgos.length; i++)
                    c.lineTo(rev.hallazgos[i][0], rev.hallazgos[i][1])
                c.stroke()
            }
        }

        Text {
            x: 16; y: 16
            text: "Mapa (ruta volada)"
            font.pixelSize: Theme.tEtiqueta
            color: Theme.g4
        }

        // Casa: cuadrado blanco con su nombre
        Rectangle {
            x: rev.casa[0] - 14; y: rev.casa[1] - 14
            width: 28; height: 28
            color: Theme.g0
            border.width: 2; border.color: Theme.g5
        }
        Text {
            x: rev.casa[0] + 24; y: rev.casa[1] - 10
            text: "Casa"
            font.pixelSize: Theme.tEtiqueta; font.weight: Font.DemiBold; color: Theme.g5
        }

        Repeater {
            model: rev.hallazgos.length
            Rectangle {
                id: marcador
                required property int index
                readonly property bool entra: Nav.filtro === "todas" || rev.hallazgos[index][2] === Nav.filtro
                readonly property bool elegido: rev.e === "F14c" && index === 3
                x: rev.hallazgos[index][0] - 20
                y: rev.hallazgos[index][1] - 20
                width: 40; height: 40; radius: 20
                color: entra ? Theme.g5 : Theme.g0
                border.width: 2
                border.color: Theme.g5

                Text {
                    anchors.centerIn: parent
                    text: marcador.index + 1
                    font.pixelSize: Theme.tEtiqueta
                    font.weight: Font.Bold
                    color: marcador.entra ? Theme.g0 : Theme.g5
                }
                // Anillo del hallazgo abierto
                Rectangle {
                    visible: marcador.elegido
                    anchors.centerIn: parent
                    width: 60; height: 60; radius: 30
                    color: "transparent"
                    border.width: 4
                    border.color: Theme.g5
                }
                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -8      // 56 × 56 para pulsar
                    cursorShape: Qt.PointingHandCursor
                    onClicked: if (rev.e !== "F14c" && marcador.index === 3 && marcador.entra) Nav.ir("F14c")
                }
            }
        }
    }

    // ── Panel de detalle ──────────────────────────────────
    Rectangle {
        x: 1124; y: 160
        width: 764; height: 888
        color: Theme.g1

        Text {
            visible: rev.e !== "F14c"
            anchors.centerIn: parent
            text: "Elige un hallazgo en el mapa"
            font.pixelSize: Theme.tBoton
            color: Theme.g4
        }
    }

    // Detalle del bloque 4 (F14c). Coordenadas del marco, como en Figma.
    Item {
        anchors.fill: parent
        visible: rev.e === "F14c"

        Text { x: 1140; y: 176; text: "Bloque 4 · junta 4-5"; font.pixelSize: 28; font.weight: Font.DemiBold; color: Theme.g5 }

        Rectangle {
            x: 1140; y: 232; width: 358; height: 202; color: Theme.g2
            Text { anchors.centerIn: parent; text: "Foto actual · 18-12-2026"; font.pixelSize: Theme.tEtiqueta; color: Theme.g5 }
        }
        Rectangle {
            x: 1514; y: 232; width: 358; height: 202; color: Theme.g2
            Text { anchors.centerIn: parent; text: "Revisión anterior"; font.pixelSize: Theme.tEtiqueta; color: Theme.g5 }
        }

        Text { x: 1140; y: 456; text: "Filtración nueva"; font.pixelSize: Theme.tNormal; font.weight: Font.DemiBold; color: Theme.g5 }

        Text { x: 1140; y: 516; text: "Prioridad del hallazgo:"; font.pixelSize: Theme.tNormal; color: Theme.g5 }
        Row {
            x: 1396; y: 504
            spacing: 16
            Boton { width: 140; height: 48; texto: "Alta"; tipo: "principal" }
            Boton { width: 140; height: 48; texto: "Media" }
            Boton { width: 140; height: 48; texto: "Baja" }
        }

        Column {
            x: 1140; y: 576
            spacing: 8
            Text { text: "Coordenadas: 39,48 N · 0,34 O (ejemplo)"; font.pixelSize: Theme.tNormal; color: Theme.g5 }
            Text { text: "Hora: 10:31 (ejemplo)"; font.pixelSize: Theme.tNormal; color: Theme.g5 }
        }

        Text { x: 1140; y: 656; text: "Comentario"; font.pixelSize: Theme.tEtiqueta; color: Theme.g4 }
        Rectangle {
            x: 1140; y: 684; width: 732; height: 120
            color: Theme.g0
            border.width: comentario.activeFocus ? 3 : 2
            border.color: comentario.activeFocus ? Theme.g5 : Theme.g3
            TextEdit {
                id: comentario
                anchors.fill: parent
                anchors.margins: 12
                wrapMode: TextEdit.Wrap
                font.pixelSize: Theme.tNormal
                color: Theme.g5
            }
        }
        Boton { x: 1140; y: 820; width: 296; height: 56; texto: "Guardar comentario" }

    }

    // Siempre visible: el informe es de toda la inspección, no de un hallazgo.
    Boton {
        x: 1512; y: 968
        width: 360; height: 72
        texto: "Generar informe"
        tipo: "principal"
        onPulsado: Nav.ir("F15a")
    }
}
