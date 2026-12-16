// PanelAlarma.qml · asistente de la alarma «La batería no alcanza para volver» (ALM-01).
// Va a la derecha del mapa (1416, 362, 472 × 568). Nunca tapa los mandos.
// La banda ya dice qué pasa. El panel solo dice qué hacer, en tres pasos como máximo.
import QtQuick
import Prototipo 1.0

Rectangle {
    id: panel
    property string estado: "F07b"

    width: 472
    height: 568
    color: Theme.g1
    border.width: 2
    border.color: Theme.g5

    // Texto pequeño de arriba («Paso N de 3…») y título del paso
    component Paso: Text {
        x: 16; y: 14
        font.pixelSize: Theme.tMinimo
        color: Theme.g4
    }
    component Titulo: Text {
        x: 16; y: 38
        font.pixelSize: 28
        font.weight: Font.DemiBold
        color: Theme.g5
    }
    // Caja blanca «Dron parado en hover»
    component CajaHover: Rectangle {
        x: 16; y: 46
        width: 440; height: 54
        color: Theme.g0
        border.width: 2; border.color: Theme.g5
        Text {
            x: 14; anchors.verticalCenter: parent.verticalCenter
            text: "Dron parado en hover"
            font.pixelSize: Theme.tBoton; font.weight: Font.DemiBold; color: Theme.g5
        }
    }
    // Opción de destino de F07c. Solo P2 está elegido (sin lógica).
    component Opcion: Rectangle {
        property string texto
        property string detalle: ""
        property bool elegida: false
        property bool viable: true
        width: 440; height: 80
        color: elegida ? Theme.g5 : (viable ? Theme.g0 : Theme.g1)
        border.width: 2
        border.color: viable ? Theme.g5 : Theme.g3
        Column {
            x: 14
            anchors.verticalCenter: parent.verticalCenter
            spacing: 2
            Text {
                text: parent.parent.texto
                font.pixelSize: Theme.tNormal
                font.weight: Font.DemiBold
                color: parent.parent.elegida ? Theme.g0 : (parent.parent.viable ? Theme.g5 : Theme.g3)
            }
            Text {
                visible: parent.parent.detalle !== ""
                text: parent.parent.detalle
                font.pixelSize: Theme.tMinimo
                font.weight: parent.parent.elegida ? Font.Bold : Font.Normal
                color: parent.parent.elegida ? Theme.g0 : Theme.g3
            }
        }
    }

    // ── F07b · Paso 1: reconocer ──────────────────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07b"
        Paso { text: "Paso 1 de 3" }
        CajaHover { }
        Boton {
            x: 16; y: 136
            width: 440; height: 96
            texto: "Reconocer"
            tipo: "principal"
            onPulsado: Nav.ir("F07b2")
        }
    }

    // ── F07b2 · Paso 2: qué hay que hacer ─────────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07b2"
        Paso { text: "Paso 2 de 3" }
        CajaHover { }
        Rectangle {
            x: 16; y: 122
            width: 440; height: 104
            color: Theme.g5
            Text { x: 16; y: 14; text: "ACCIÓN"; font.pixelSize: Theme.tMinimo; color: Theme.g0 }
            Text { x: 16; y: 44; text: "Elegir dónde aterrizar"; font.pixelSize: 28; font.weight: Font.DemiBold; color: Theme.g0 }
        }
        Text {
            x: 16; y: 246
            width: 440
            wrapMode: Text.WordWrap
            text: "Batería 30 % · para volver hacen falta 41 %"
            font.pixelSize: Theme.tBoton
            font.weight: Font.Bold
            color: Theme.g5
        }
        Boton {
            x: 16; y: 318
            width: 440; height: 80
            texto: "Elegir destino"
            tipo: "principal"
            onPulsado: Nav.ir("F07c")
        }
    }

    // ── F07c · Paso 2: elegir destino ─────────────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07c"
        Paso { text: "Paso 2 de 3 · dron en hover" }
        Titulo { text: "Elegir destino" }
        Column {
            x: 16; y: 96
            spacing: 14
            Opcion { texto: "P2 · llega con 22 %"; detalle: "RECOMENDADO"; elegida: true }
            Opcion { texto: "P1 · llega con 15 %" }
            Opcion { texto: "Casa · no llega"; detalle: "No viable"; viable: false }
            Opcion { texto: "Aterrizar aquí" }
        }
        Boton {
            x: 16; y: 488
            width: 152; height: 64
            texto: "Volver"
            onPulsado: Nav.ir("F07b2")
        }
        Boton {
            x: 184; y: 488
            width: 272; height: 64
            texto: "Confirmar destino"
            tipo: "principal"
            onPulsado: Nav.ir("F07d")
        }
    }

    // ── F07d · Paso 3: confirmar aterrizaje ───────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07d"
        Paso { text: "Paso 3 de 3 · dron en hover" }
        Titulo { text: "Confirmar aterrizaje" }
        Text { x: 16; y: 130; text: "Destino: P2"; font.pixelSize: Theme.tBoton; font.weight: Font.Bold; color: Theme.g5 }
        Text { x: 16; y: 178; text: "Distancia: 0,6 km"; font.pixelSize: Theme.tBoton; color: Theme.g5 }
        Text { x: 16; y: 226; text: "Batería a la llegada: 22 %"; font.pixelSize: Theme.tBoton; font.weight: Font.Bold; color: Theme.g5 }
        // «Confirmar» en otro sitio que «Confirmar destino», para que un doble clic no confirme dos pasos.
        Boton {
            x: 16; y: 360
            width: 440; height: 72
            texto: "Confirmar"
            tipo: "principal"
            onPulsado: Nav.ir("F07e")
        }
        Boton {
            x: 16; y: 488
            width: 212; height: 64
            texto: "Cancelar"
            onPulsado: Nav.ir("F07c")
        }
    }

    // ── F07e · Maniobra en curso ──────────────────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07e"
        Titulo { y: 22; text: "Maniobra en curso" }
        Row {
            x: 16; y: 86
            spacing: 12
            Repeater {
                model: ["Regreso", "Aterrizando", "Aterrizado"]
                Rectangle {
                    required property string modelData
                    required property int index
                    width: 138; height: 56
                    color: index === 0 ? Theme.g5 : Theme.g0
                    border.width: 2; border.color: Theme.g5
                    Text {
                        anchors.centerIn: parent
                        text: modelData
                        font.pixelSize: Theme.tMinimo
                        font.weight: Font.DemiBold
                        color: index === 0 ? Theme.g0 : Theme.g5
                    }
                }
            }
        }
        Text { x: 16; y: 178; text: "Orden enviada: ir a P2 y aterrizar · 10:44"; font.pixelSize: Theme.tNormal; color: Theme.g5 }
        Text { x: 16; y: 242; text: "Estado confirmado: volando a P2"; font.pixelSize: Theme.tNormal; font.weight: Font.Bold; color: Theme.g5 }
        Text {
            x: 16; y: 296
            width: 440
            wrapMode: Text.WordWrap
            text: "Última posición válida: 39,47 N · 0,35 O · 10:45"
            font.pixelSize: Theme.tNormal
            color: Theme.g5
        }
        Boton {
            x: 16; y: 488
            width: 440; height: 64
            texto: "Abortar y elegir otro destino"
            onPulsado: Nav.ir("F07c")
        }
    }
}
