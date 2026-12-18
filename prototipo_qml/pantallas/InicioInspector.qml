// F10 · Inicio del inspector (versión simple). Sin banda de alarmas ni mandos de vuelo (RF01).
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    width: 1920; height: 1080

    BarraEstado { rol: "inspectora"; activa: "Inicio" }

    Text {
        x: 32; y: 96
        text: "Inicio"
        font.pixelSize: Theme.tTitulo
        font.weight: Font.DemiBold
        color: Theme.g5
    }

    Rectangle {
        x: 32; y: 160
        width: 1856; height: 440
        color: Theme.g1
        border.width: 1
        border.color: Theme.g3

        Text {
            x: 32; y: 20
            text: "Trabajo pendiente"
            font.pixelSize: 24
            font.weight: Font.DemiBold
            color: Theme.g5
        }

        // Datos de ejemplo. «Abrir», como en F11a. «Línea MT tramo 3» abre su revisión. Las demás llevan a F00.
        Column {
            x: 32; y: 72
            spacing: 16
            Repeater {
                model: ["Peñaltar · Pendiente",
                        "Línea MT tramo 3 · Completada · pendiente de informe",
                        "Inspección de ejemplo 3 · En curso",
                        "Inspección de ejemplo 4 · Pendiente"]
                Rectangle {
                    required property string modelData
                    width: 1792; height: 64
                    color: Theme.g0
                    Text {
                        x: 16
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData
                        font.pixelSize: Theme.tBoton
                        color: Theme.g5
                    }
                    Boton {
                        x: 1636; y: 8
                        width: 140; height: 48
                        texto: "Abrir"
                        tamTexto: Theme.tEtiqueta
                        onPulsado: Nav.ir(modelData.indexOf("Línea MT") === 0 ? "F14a" : "F00")
                    }
                }
            }
        }
    }
}
