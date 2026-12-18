// Tabla.qml · tabla de solo lectura: cabecera gris y filas de 64 px.
// La usan el registro de eventos y los dos históricos.
// columnas: [[x, "Título"], …]. filas: una lista de textos por fila, en el orden de las columnas.
import QtQuick
import Prototipo 1.0

Item {
    id: tabla
    property var columnas: []
    property var filas: []
    property string accion: ""             // texto del botón de cada fila. Vacío: sin botón
    property int anchoAccion: 140
    property bool accionActiva: true
    signal pulsada(int indice)

    width: 1856
    height: 56 + 64 * filas.length

    Rectangle {
        width: parent.width; height: 56
        color: Theme.g1
        Repeater {
            model: tabla.columnas
            Text {
                required property var modelData
                x: modelData[0]
                anchors.verticalCenter: parent.verticalCenter
                text: modelData[1]
                font.pixelSize: Theme.tNormal
                font.weight: Font.DemiBold
                color: Theme.g5
            }
        }
    }

    Text {
        visible: tabla.accion !== ""
        x: tabla.width - tabla.anchoAccion + 16; y: 28 - height / 2
        text: "Acciones"
        font.pixelSize: Theme.tNormal; font.weight: Font.DemiBold; color: Theme.g5
    }

    Repeater {
        model: tabla.filas
        Item {
            id: fila
            required property var modelData
            required property int index
            y: 56 + index * 64
            width: tabla.width; height: 64

            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Theme.g3 }
            Repeater {
                model: fila.modelData
                Item {
                    id: celda
                    required property string modelData
                    required property int index
                    // Severidad «Alta» con recuadro, como en la banda (Gestalt, similitud)
                    readonly property bool alta: modelData === "Alta"
                    x: tabla.columnas[index][0]
                    height: 64
                    Rectangle {
                        visible: celda.alta
                        y: 14; width: 72; height: 36
                        color: Theme.g0
                        border.width: 2; border.color: Theme.g5
                    }
                    Text {
                        x: celda.alta ? 36 - width / 2 : 0
                        y: 32 - height / 2
                        text: celda.modelData
                        font.pixelSize: Theme.tNormal
                        font.weight: celda.index === 0 || celda.alta ? Font.DemiBold : Font.Normal
                        color: Theme.g5
                    }
                }
            }
            Boton {
                visible: tabla.accion !== ""
                x: tabla.width - width; y: 8
                width: tabla.anchoAccion; height: 48
                texto: tabla.accion
                tamTexto: Theme.tEtiqueta
                tipo: tabla.accionActiva ? "secundario" : "deshabilitado"
                onPulsado: tabla.pulsada(fila.index)
            }
        }
    }
}
