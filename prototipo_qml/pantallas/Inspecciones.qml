// Pantalla 11 · Inspecciones. Marcos F11a (lista), F11b y F11c (diálogo «Dar acceso») y F11d (acceso concedido).
// La tabla usa un ListModel con datos de ejemplo y un ListView, como en las prácticas.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    id: insp
    width: 1920; height: 1080

    readonly property string e: Nav.pantalla
    readonly property bool concedido: e === "F11d"

    BarraEstado { rol: "inspectora"; activa: "Inspecciones" }

    Text {
        x: 32; y: 96
        text: "Inspecciones"
        font.pixelSize: Theme.tTitulo
        font.weight: Font.DemiBold
        color: Theme.g5
    }

    // Filtros por estado. Solo «Todas» (no navegan en la prueba).
    Row {
        x: 32; y: 160
        spacing: 16
        Repeater {
            model: ["Todas", "Pendiente", "En curso", "Completada"]
            Boton {
                required property string modelData
                width: 200; height: 56
                texto: modelData
                tipo: modelData === "Todas" ? "principal" : "secundario"
            }
        }
    }

    Boton {
        x: 1592; y: 160
        width: 296; height: 56
        texto: "Nueva inspección"
        tipo: "principal"
        onPulsado: Nav.ir("F00")
    }

    // ── Tabla ─────────────────────────────────────────────
    readonly property var columnas: [[0, "Inspección"], [468, "Estado"], [780, "Fecha"], [984, "Sector"], [1248, "Pilotos con acceso"], [1560, "Acciones"]]

    Rectangle {
        x: 32; y: 240
        width: 1856; height: 56
        color: Theme.g1
        Repeater {
            model: insp.columnas
            Text {
                required property var modelData
                x: modelData[0] + 16
                anchors.verticalCenter: parent.verticalCenter
                text: modelData[1]
                font.pixelSize: Theme.tEtiqueta
                font.weight: Font.DemiBold
                color: Theme.g5
            }
        }
    }

    // Datos de ejemplo, los mismos que en Figma.
    ListModel {
        id: modelo
        ListElement { nombre: "Peñaltar"; estado: "Pendiente"; fecha: "21-12-2026"; sector: "Sector 1 (ejemplo)"; pilotos: "—" }
        ListElement { nombre: "Línea MT tramo 3"; estado: "Completada"; fecha: "18-12-2026"; sector: "Tramo 3"; pilotos: "Javier" }
        ListElement { nombre: "Inspección de ejemplo 3"; estado: "En curso"; fecha: "03-12-2026"; sector: "Sector 3"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 4"; estado: "Pendiente"; fecha: "04-12-2026"; sector: "Sector 4"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 5"; estado: "Completada"; fecha: "05-12-2026"; sector: "Sector 5"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 6"; estado: "En curso"; fecha: "06-12-2026"; sector: "Sector 6"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 7"; estado: "Pendiente"; fecha: "07-12-2026"; sector: "Sector 7"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 8"; estado: "Completada"; fecha: "08-12-2026"; sector: "Sector 8"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 9"; estado: "En curso"; fecha: "09-12-2026"; sector: "Sector 9"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 10"; estado: "Pendiente"; fecha: "10-12-2026"; sector: "Sector 10"; pilotos: "—" }
        ListElement { nombre: "Inspección de ejemplo 11"; estado: "Completada"; fecha: "11-12-2026"; sector: "Sector 11"; pilotos: "—" }
    }

    ListView {
        x: 32; y: 296
        width: 1856; height: 64 * 11
        interactive: false
        model: modelo
        delegate: Item {
            id: fila
            required property string nombre
            required property string estado
            required property string fecha
            required property string sector
            required property string pilotos
            readonly property bool esPenaltar: nombre === "Peñaltar"
            width: 1856; height: 64

            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Theme.g3 }

            Text { x: 16; anchors.verticalCenter: parent.verticalCenter; text: fila.nombre; font.pixelSize: Theme.tNormal; font.weight: Font.DemiBold; color: Theme.g5 }
            Text { x: 484; anchors.verticalCenter: parent.verticalCenter; text: fila.estado; font.pixelSize: Theme.tNormal; color: Theme.g5 }
            // F11d: en la fila «Peñaltar», el periodo de acceso en dos líneas.
            Text {
                x: 796; anchors.verticalCenter: parent.verticalCenter
                text: fila.esPenaltar && insp.concedido ? "Acceso 15-12 10:00\nhasta 18-12 10:00" : fila.fecha
                font.pixelSize: fila.esPenaltar && insp.concedido ? Theme.tMinimo : Theme.tNormal
                color: Theme.g5
            }
            Text { x: 1000; anchors.verticalCenter: parent.verticalCenter; text: fila.sector; font.pixelSize: Theme.tNormal; color: Theme.g5 }
            Text {
                x: 1264; anchors.verticalCenter: parent.verticalCenter
                text: fila.esPenaltar && insp.concedido ? "Javier" : fila.pilotos
                font.pixelSize: Theme.tNormal
                font.weight: fila.esPenaltar && insp.concedido ? Font.DemiBold : Font.Normal
                color: Theme.g5
            }
            Boton {
                x: 1560; y: 8; width: 140; height: 48
                texto: "Dar acceso"; tamTexto: Theme.tMinimo
                onPulsado: Nav.ir(fila.esPenaltar ? "F11b" : "F00")
            }
            Boton {
                x: 1716; y: 8; width: 140; height: 48
                texto: "Abrir"; tamTexto: Theme.tMinimo
                onPulsado: Nav.ir(fila.nombre === "Línea MT tramo 3" ? "F14a" : "F00")
            }
        }
    }

    // ── Diálogo «Dar acceso» (F11b y F11c) ────────────────
    Rectangle {
        anchors.fill: parent
        visible: insp.e === "F11b" || insp.e === "F11c"
        color: "#66000000"     // capa negra al 40 %
        MouseArea { anchors.fill: parent }   // bloquea lo de debajo

        Rectangle {
            x: 580; y: 268
            width: 760; height: 560
            color: Theme.g0
            border.width: 2
            border.color: Theme.g5

            Text {
                x: 32; y: 32
                text: "Dar acceso · Peñaltar"
                font.pixelSize: 28
                font.weight: Font.DemiBold
                color: Theme.g5
            }
            Text {
                anchors.right: parent.right; anchors.rightMargin: 32; y: 44
                text: insp.e === "F11b" ? "Paso 1 de 2" : "Paso 2 de 2"
                font.pixelSize: Theme.tEtiqueta
                color: Theme.g4
            }

            // Paso 1: elegir piloto, rol y caducidad
            Item {
                anchors.fill: parent
                visible: insp.e === "F11b"
                Campo { x: 32; y: 132; width: 696; etiqueta: "Usuario"; valor: "Javier"; desplegable: true }
                Campo { x: 32; y: 236; width: 696; etiqueta: "Rol"; valor: "Piloto"; desplegable: true }
                Campo { x: 32; y: 340; width: 400; etiqueta: "Caduca el"; valor: "18-12-2026" }
                Campo { x: 448; y: 340; width: 280; etiqueta: ""; valor: "10:00" }
                Text {
                    x: 32; y: 412
                    text: "Dentro de 72 h"
                    font.pixelSize: Theme.tEtiqueta
                    color: Theme.g4
                }
                Boton { x: 32; y: 464; width: 200; height: 64; texto: "Cancelar"; onPulsado: Nav.ir("F11a") }
                Boton { x: 528; y: 464; width: 200; height: 64; texto: "Siguiente"; tipo: "principal"; onPulsado: Nav.ir("F11c") }
            }

            // Paso 2: resumen y confirmar
            Item {
                anchors.fill: parent
                visible: insp.e === "F11c"
                Text {
                    x: 32; y: 100
                    text: "Revise el acceso antes de concederlo"
                    font.pixelSize: Theme.tMinimo
                    color: Theme.g4
                }
                Column {
                    x: 32; y: 144
                    spacing: 24
                    Repeater {
                        model: ["Piloto: Javier", "Misión: Peñaltar", "Rol: piloto", "Caduca el 18-12-2026 a las 10:00 (72 h)"]
                        Text {
                            required property string modelData
                            text: modelData
                            font.pixelSize: Theme.tBoton
                            color: Theme.g5
                        }
                    }
                }
                Boton { x: 32; y: 464; width: 200; height: 64; texto: "Atrás"; onPulsado: Nav.ir("F11b") }
                Boton { x: 528; y: 464; width: 200; height: 64; texto: "Confirmar"; tipo: "principal"; onPulsado: Nav.ir("F11d") }
            }
        }
    }
}
