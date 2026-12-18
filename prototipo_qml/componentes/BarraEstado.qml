// BarraEstado.qml · barra de 72 px arriba de todas las pantallas con rol.
// Izquierda: navegador («Inicio» con una casa y enlaces de texto, la pantalla actual en negrita y subrayada).
// Derecha: misión y nombre (piloto) o nombre (inspectora), y «Cerrar sesión».
import QtQuick
import Prototipo 1.0

Rectangle {
    id: barra
    property string rol: "piloto"          // "piloto" o "inspectora"
    property string activa: "Inicio"        // entrada marcada del navegador
    property bool enVuelo: false            // en vuelo, «Cerrar sesión» va en gris y no se pulsa

    x: 0; y: 0
    width: 1920
    height: 72
    color: Theme.g1

    // Línea inferior de 1 px
    Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Theme.g3 }

    readonly property var enlaces: rol === "piloto"
        ? ["Vuelo", "Registro de eventos", "Histórico de vuelos"]
        : ["Inspecciones", "Histórico de revisiones", "Registro de eventos"]

    function irA(nombre) {
        if (nombre === "Inicio") Nav.ir(rol === "piloto" ? "F02" : "F10")
        else if (nombre === "Vuelo") Nav.irAlVuelo()
        else if (nombre === "Inspecciones") Nav.ir("F11a")
        else if (nombre === "Histórico de vuelos") Nav.ir("F09")
        else if (nombre === "Histórico de revisiones") Nav.ir("F16")
        else Nav.ir(rol === "piloto" ? "F08" : "F08-I")   // «Registro de eventos»
    }

    // ── Navegador ──────────────────────────────────────────
    Row {
        x: 32
        anchors.verticalCenter: parent.verticalCenter
        spacing: 32

        // «Inicio»: botón con casa. Oscuro en la pantalla de inicio.
        Rectangle {
            id: inicio
            readonly property bool marcado: barra.activa === "Inicio"
            width: filaInicio.width + 32
            height: 48
            radius: 2
            color: marcado ? Theme.g5 : Theme.g0
            border.width: 2
            border.color: Theme.g5
            Row {
                id: filaInicio
                anchors.centerIn: parent
                spacing: 8
                IconoCasa { anchors.verticalCenter: parent.verticalCenter; color: inicio.marcado ? Theme.g0 : Theme.g5 }
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "Inicio"
                    font.pixelSize: Theme.tMinimo
                    font.weight: Font.DemiBold
                    color: inicio.marcado ? Theme.g0 : Theme.g5
                }
            }
            MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: barra.irA("Inicio") }
        }

        Repeater {
            model: barra.enlaces
            Text {
                required property string modelData
                anchors.verticalCenter: parent.verticalCenter
                text: modelData
                font.pixelSize: Theme.tEtiqueta
                font.weight: barra.activa === modelData ? Font.DemiBold : Font.Normal
                font.underline: barra.activa === modelData
                color: Theme.g5
                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -12      // zona de pulsación más grande que el texto
                    cursorShape: Qt.PointingHandCursor
                    onClicked: barra.irA(parent.modelData)
                }
            }
        }
    }

    // ── Derecha ────────────────────────────────────────────
    Row {
        anchors.right: parent.right
        anchors.rightMargin: 1920 - 1724     // termina 24 px antes de «Cerrar sesión»
        anchors.verticalCenter: parent.verticalCenter
        spacing: 32

        Text {
            visible: barra.rol === "piloto"
            text: "Misión: Peñaltar"
            font.pixelSize: Theme.tNormal
            color: Theme.g5
        }
        Text {
            text: barra.rol === "piloto" ? "Javier · Piloto" : "Elena · Inspectora"
            font.pixelSize: Theme.tNormal
            font.weight: Font.Bold
            color: Theme.g5
        }
    }

    Boton {
        x: 1748; y: 12
        width: 140; height: 48
        texto: "Cerrar sesión"
        tamTexto: Theme.tMinimo
        tipo: barra.enVuelo ? "deshabilitado" : "secundario"
        onPulsado: Nav.cerrarSesion()
    }
}
