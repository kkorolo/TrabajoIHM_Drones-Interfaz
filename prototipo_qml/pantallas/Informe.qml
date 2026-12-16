// Pantalla 15 · Informe. Marcos F15a (revisar), F15b (sin firma), F15c (firmado) y F15d (exportado).
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    id: inf
    width: 1920; height: 1080

    readonly property string e: Nav.pantalla
    readonly property bool paso1: e === "F15a"
    readonly property bool firmado: e === "F15c" || e === "F15d"

    // Hallazgos de prioridad alta (el primero sale de E2; los demás son de ejemplo, como en Figma).
    readonly property var lista: ["Bloque 4 · junta 4-5 · filtración nueva", "Hallazgo de prioridad alta 2 (ejemplo)",
                                  "Hallazgo de prioridad alta 3 (ejemplo)", "Hallazgo de prioridad alta 4 (ejemplo)"]

    BarraEstado { rol: "inspectora"; activa: "Inspecciones" }

    Text { id: tituloInforme; x: 32; y: 96; text: "Informe · Línea MT tramo 3"; font.pixelSize: Theme.tTitulo; font.weight: Font.DemiBold; color: Theme.g5 }
    // Paso del asistente, arriba a la derecha
    Text {
        anchors.right: parent.right; anchors.rightMargin: 32
        y: 112
        text: inf.paso1 ? "Paso 1 de 2: revisar" : "Paso 2 de 2: firmar y exportar"
        font.pixelSize: Theme.tMinimo
        color: Theme.g4
    }

    // ── Vista previa del PDF (los dos pasos) ──────────────
    Rectangle {
        x: 32; y: 160
        width: 920; height: 888
        color: Theme.g0
        border.width: 2
        border.color: Theme.g3

        Text { x: 32; y: 24; text: "Informe de inspección · Línea MT tramo 3"; font.pixelSize: Theme.tNormal; font.weight: Font.Bold; color: Theme.g5 }
        Text { x: 32; y: 56; text: "Fecha: 18-12-2026 · Inspectora: Elena"; font.pixelSize: Theme.tMinimo; color: Theme.g4 }
        Rectangle {
            x: 32; y: 88; width: 856; height: 200; color: Theme.g2
            Text { anchors.centerIn: parent; text: "Mapa con la ruta y los hallazgos"; font.pixelSize: Theme.tMinimo; color: Theme.g4 }
        }
        // En la vista previa caben los tres primeros hallazgos.
        Column {
            x: 32; y: 312
            spacing: 24
            Repeater {
                model: inf.lista.slice(0, 3)
                Row {
                    required property string modelData
                    spacing: 24
                    Rectangle {
                        width: 240; height: 154; color: Theme.g2
                        Text { anchors.centerIn: parent; text: "Foto"; font.pixelSize: Theme.tMinimo; color: Theme.g4 }
                    }
                    Column {
                        y: 16
                        spacing: 12
                        Text { text: modelData; font.pixelSize: Theme.tEtiqueta; font.weight: Font.Bold; color: Theme.g5 }
                        Text { text: "Coordenadas (ejemplo) · Prioridad alta"; font.pixelSize: Theme.tMinimo; color: Theme.g4 }
                    }
                }
            }
        }
    }

    // ── Paso 1: orden de los hallazgos ────────────────────
    Item {
        anchors.fill: parent
        visible: inf.paso1

        Text { x: 968; y: 160; text: "Orden de los hallazgos"; font.pixelSize: 24; font.weight: Font.DemiBold; color: Theme.g5 }
        Column {
            x: 968; y: 216
            spacing: 16
            Repeater {
                model: inf.lista
                Rectangle {
                    required property string modelData
                    required property int index
                    width: 920; height: 80
                    color: Theme.g1
                    Text {
                        x: 24; anchors.verticalCenter: parent.verticalCenter
                        text: (index + 1) + ". " + modelData
                        font.pixelSize: Theme.tEtiqueta
                        font.weight: index === 0 ? Font.DemiBold : Font.Normal
                        color: Theme.g5
                    }
                    Row {
                        anchors.right: parent.right; anchors.rightMargin: 12
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 16
                        Boton { width: 56; height: 56; texto: "▲"; tamTexto: 20 }   // Subir
                        Boton { width: 56; height: 56; texto: "▼"; tamTexto: 20 }   // Bajar
                    }
                }
            }
        }
        Boton { x: 968; y: 968; width: 296; height: 72; texto: "Volver a la revisión"; tamTexto: Theme.tNormal; onPulsado: Nav.ir("F14c") }
        Boton { x: 1592; y: 968; width: 296; height: 72; texto: "Pasar a firmar"; tipo: "principal"; onPulsado: Nav.ir("F15b") }
    }

    // ── Paso 2: firmar y exportar ─────────────────────────
    Item {
        anchors.fill: parent
        visible: !inf.paso1

        Text { x: 968; y: 120; text: "Firma"; font.pixelSize: Theme.tMinimo; color: Theme.g4 }

        // Caja de firma: discontinua sin firmar, con trazo después.
        Item {
            x: 968; y: 152
            width: 920; height: 240
            RectDiscontinuo { anchors.fill: parent; grosor: 2; color: Theme.g3; trazo: [8, 6] }
            Text {
                visible: !inf.firmado
                anchors.centerIn: parent
                text: "Pulse aquí para firmar"
                font.pixelSize: Theme.tNormal
                color: Theme.g4
            }
            // Trazo de firma de ejemplo
            Canvas {
                visible: inf.firmado
                x: 240; y: 50; width: 440; height: 110
                onPaint: {
                    var c = getContext("2d")
                    c.strokeStyle = Theme.g5
                    c.lineWidth = 3
                    c.beginPath()
                    c.moveTo(10, 80)
                    c.bezierCurveTo(60, 0, 90, 110, 140, 50)
                    c.bezierCurveTo(180, 10, 200, 100, 250, 60)
                    c.bezierCurveTo(300, 20, 340, 90, 430, 40)
                    c.stroke()
                }
            }
            Text {
                visible: inf.firmado
                x: 24; y: 200
                text: "Firmado por Elena · 10:12"
                font.pixelSize: Theme.tMinimo
                color: Theme.g5
            }
            MouseArea {
                anchors.fill: parent
                enabled: inf.e === "F15b"
                cursorShape: Qt.PointingHandCursor
                onClicked: Nav.ir("F15c")
            }
        }

        Rectangle {
            x: 968; y: 432
            width: 920; height: 64
            color: Theme.g1
            Text { x: 16; anchors.verticalCenter: parent.verticalCenter; text: "Guardar en: /Informes/Linea_MT_tramo3.pdf (ejemplo)"; font.pixelSize: Theme.tEtiqueta; color: Theme.g5 }
            Boton { anchors.right: parent.right; anchors.rightMargin: 8; y: 8; width: 140; height: 48; texto: "Cambiar"; tamTexto: Theme.tEtiqueta }
        }

        Boton { x: 968; y: 968; width: 296; height: 72; texto: "Atrás"; onPulsado: Nav.ir("F15a") }

        Text {
            visible: !inf.firmado
            x: 1888 - width - 56
            y: 924
            text: "Firme el informe para exportarlo"
            font.pixelSize: Theme.tMinimo
            color: Theme.g4
        }
        Boton {
            x: 1488; y: 968
            width: 400; height: 72
            texto: "Exportar PDF y JSON"
            tipo: inf.firmado ? "principal" : "deshabilitado"
            onPulsado: Nav.ir("F15d")
        }
    }

    // ── F15d · Exportado ──────────────────────────────────
    Rectangle {
        anchors.fill: parent
        visible: inf.e === "F15d"
        color: "#66000000"
        MouseArea { anchors.fill: parent }

        Rectangle {
            x: 580; y: 388
            width: 760; height: 320
            color: Theme.g0
            border.width: 2
            border.color: Theme.g5

            Text { x: 32; y: 32; text: "Informe exportado"; font.pixelSize: 28; font.weight: Font.DemiBold; color: Theme.g5 }
            Column {
                x: 32; y: 88
                spacing: 8
                Text { text: "/Informes/Linea_MT_tramo3.pdf"; font.pixelSize: Theme.tEtiqueta; color: Theme.g5 }
                Text { text: "/Informes/Linea_MT_tramo3.json"; font.pixelSize: Theme.tEtiqueta; color: Theme.g5 }
            }
            Boton { x: 32; y: 216; width: 296; height: 72; texto: "Cerrar"; onPulsado: Nav.ir("F11a") }
            Boton { x: 432; y: 216; width: 296; height: 72; texto: "Ir al histórico"; tipo: "principal"; onPulsado: Nav.ir("F00") }
        }
    }
}
