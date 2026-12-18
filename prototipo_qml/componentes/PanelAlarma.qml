// PanelAlarma.qml · asistente de la alarma «La batería no alcanza para volver» (ALM-01).
// Va a la derecha del mapa (1416, 362, 472 × 568). Nunca tapa los mandos.
// La banda ya dice qué pasa. El panel solo dice qué hacer, en tres pasos como máximo.
import QtQuick
import Prototipo 1.0

Rectangle {
    id: panel
    property string estado: "F07b"
    property string estadoManiobra: ""

    // Parar la maniobra. Con la alarma se elige otro destino. Sin alarma, el dron se queda en hover.
    function abortar() {
        if (Nav.alarmaActiva) Nav.ir("F07c")
        else { Nav.esperaFoto = false; Nav.ir("F07h") }
    }

    width: 472
    height: 568
    color: Theme.g1
    border.width: 2
    border.color: Theme.g5

    // Texto pequeño de arriba («Paso N de 3…») y título del paso
    component Paso: Text {
        x: 16; y: 16
        font.pixelSize: Theme.tEtiqueta
        color: Theme.g4
    }
    component Titulo: Text {
        x: 16; y: 44
        font.pixelSize: 30
        font.weight: Font.DemiBold
        color: Theme.g5
    }
    // Opción de destino de F07c. La elegida lleva borde grueso y ✓. El negro es solo para la acción principal.
    component Opcion: Rectangle {
        property string codigo
        property string texto
        property string detalle: ""
        readonly property bool elegida: viable && Nav.destino === codigo
        property bool viable: true
        width: 440; height: 80
        color: viable ? Theme.g0 : Theme.g1
        border.width: elegida ? 5 : 2
        border.color: viable ? Theme.g5 : Theme.g3
        Column {
            x: 16; y: 10
            spacing: 6
            Text {
                text: parent.parent.texto
                font.pixelSize: Theme.tBoton
                font.weight: Font.DemiBold
                color: parent.parent.viable ? Theme.g5 : Theme.g4
            }
            Text {
                visible: parent.parent.detalle !== ""
                text: parent.parent.detalle
                font.pixelSize: Theme.tEtiqueta
                font.weight: parent.parent.elegida ? Font.Bold : Font.Normal
                color: Theme.g4
            }
        }
        Text {
            visible: parent.elegida
            x: 392
            anchors.verticalCenter: parent.verticalCenter
            text: "✓"
            font.pixelSize: 30; font.weight: Font.DemiBold; color: Theme.g5
        }
        MouseArea {
            anchors.fill: parent
            enabled: parent.viable
            cursorShape: Qt.PointingHandCursor
            onClicked: Nav.destino = parent.codigo
        }
    }

    // ── F07b · Paso 1: reconocer ──────────────────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07b"
        Paso { text: "Paso 1 de 3" }
        Titulo { text: "Dron parado en hover" }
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
        Titulo { text: "Dron parado en hover" }
        Rectangle {
            x: 16; y: 122
            width: 440; height: 104
            color: Theme.g5
            Text { x: 16; y: 14; text: "ACCIÓN"; font.pixelSize: Theme.tEtiqueta; color: Theme.g0 }
            Text { x: 16; y: 44; text: "Elegir dónde aterrizar"; font.pixelSize: 30; font.weight: Font.DemiBold; color: Theme.g0 }
        }
        Text {
            x: 16; y: 242
            width: 440
            wrapMode: Text.WordWrap
            text: "Batería 30 % · para volver hacen falta 41 %"
            font.pixelSize: 24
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
            spacing: 12
            Opcion { codigo: "P2"; texto: "P2 · llega con 22 %"; detalle: "RECOMENDADO · a 0,6 km" }
            Opcion { codigo: "P1"; texto: "P1 · llega con 15 %"; detalle: "a 0,9 km" }
            Opcion { codigo: "casa"; texto: "Casa · no llega"; detalle: "No viable · a 1,4 km"; viable: false }
            Opcion { codigo: "aqui"; texto: "Aterrizar aquí"; detalle: "En la vertical del dron" }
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
        Paso { text: Nav.alarmaActiva ? "Paso 3 de 3 · dron en hover" : "Confirmación" }
        Titulo { text: "Confirmar aterrizaje" }
        Text { x: 16; y: 130; text: "Destino: " + Nav.datosDestino.nombre; font.pixelSize: 24; font.weight: Font.Bold; color: Theme.g5 }
        Text { x: 16; y: 178; text: "Distancia: " + Nav.datosDestino.distancia; font.pixelSize: 24; color: Theme.g5 }
        Text { x: 16; y: 226; text: Nav.destino === "aqui" ? "Batería actual: " + (Nav.alarmaActiva ? "30 %" : "64 %")
                                       : "Batería a la llegada: " + Nav.datosDestino.llegada; font.pixelSize: 24; font.weight: Font.Bold; color: Theme.g5 }
        // «Confirmar» en otro sitio que «Confirmar destino», para que un doble clic no confirme dos pasos.
        Boton {
            x: 16; y: 360
            width: 440; height: 72
            texto: "Confirmar"
            tipo: "principal"
            onPulsado: Nav.empezarManiobra()
        }
        Boton {
            x: 16; y: 488
            width: 212; height: 64
            texto: "Cancelar"
            onPulsado: Nav.ir(Nav.alarmaActiva ? "F07c" : Nav.antesDeConfirmar)
        }
    }

    // ── F07e · Maniobra en curso ──────────────────────────
    Item {
        anchors.fill: parent
        visible: panel.estado === "F07e"
        Titulo { y: 24; text: Nav.fase === 2 ? "Maniobra terminada" : "Maniobra en curso" }
        // Pasos con línea: no parecen botones. Hecho: ✓. Actual: negro y en negrita.
        Item {
            x: 16; y: 86
            width: 440; height: 60
            Rectangle { x: 69; y: 15; width: 300; height: 2; color: Theme.g5 }
            Repeater {
                model: ["Regreso", "Aterrizando", "Aterrizado"]
                Item {
                    id: paso
                    required property string modelData
                    required property int index
                    readonly property bool actual: index === Nav.fase
                    x: 69 + index * 150
                    Rectangle {
                        x: -16; width: 32; height: 32; radius: 16
                        color: paso.actual ? Theme.g5 : Theme.g0
                        border.width: 2; border.color: Theme.g5
                        Text {
                            anchors.centerIn: parent
                            text: paso.index < Nav.fase ? "✓" : paso.index + 1
                            font.pixelSize: Theme.tEtiqueta; font.weight: Font.DemiBold
                            color: paso.actual ? Theme.g0 : Theme.g5
                        }
                    }
                    Text {
                        x: -width / 2; y: 36
                        text: paso.modelData
                        font.pixelSize: Theme.tEtiqueta
                        font.weight: paso.actual ? Font.DemiBold : Font.Normal
                        color: Theme.g5
                    }
                }
            }
        }
        Text { x: 16; y: 168; text: "Orden enviada: " + Nav.datosDestino.orden + (Nav.alarmaActiva ? " · 10:44" : " · 10:30"); font.pixelSize: Theme.tBoton; color: Theme.g5 }
        Text { x: 16; y: 232; text: "Estado confirmado: " + panel.estadoManiobra; font.pixelSize: Theme.tBoton; font.weight: Font.Bold; color: Theme.g5 }
        Text {
            x: 16; y: 296
            width: 440
            wrapMode: Text.WordWrap
            text: "Última posición válida: " + Nav.posicion + (Nav.alarmaActiva ? " · 10:45" : " · 10:31")
            font.pixelSize: Theme.tBoton
            color: Theme.g5
        }
        Text { visible: Nav.fase === 2; x: 16; y: 376; text: "Guardado en el registro de eventos (ejemplo)"; font.pixelSize: Theme.tNormal; color: Theme.g5 }
        Boton {
            x: 16; y: 488
            width: 440; height: 64
            texto: Nav.fase === 2 ? "Terminar e ir a Inicio"
                 : Nav.alarmaActiva ? "Abortar y elegir otro destino" : "Abortar y quedar en hover"
            tipo: Nav.fase === 2 ? "principal" : "secundario"
            onPulsado: Nav.fase === 2 ? Nav.terminarVuelo() : panel.abortar()
        }
    }
}
