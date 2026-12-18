// Brujula.qml · rumbo como escala horizontal con un puntero. Diseño propio.
// Arriba la escala S · 210 · 240 · O · 300 con sus marcas. Debajo el puntero y el valor.
import QtQuick
import Prototipo 1.0

Rectangle {
    width: 400
    height: 88
    color: Theme.g0
    border.width: 1
    border.color: Theme.g5

    // [texto, x del centro, en negrita]
    Repeater {
        model: [["S", 19, true], ["210", 102, false], ["240", 186, false], ["O", 270, true], ["300", 355, false]]
        Item {
            required property var modelData
            Text {
                x: modelData[1] - width / 2; y: 6
                text: modelData[0]
                font.pixelSize: Theme.tEtiqueta
                font.weight: modelData[2] ? Font.Bold : Font.Normal
                color: modelData[2] ? Theme.g5 : Theme.g4
            }
            Rectangle { x: modelData[1] - 1; y: 28; width: 2; height: 8; color: Theme.g5 }
        }
    }

    // Puntero en 245°
    Text {
        x: 200 - width / 2; y: 32
        text: "▼"
        font.pixelSize: 14
        color: Theme.g5
    }
    Text {
        x: 200 - width / 2; y: 48
        text: "245°"
        font.pixelSize: 26
        font.weight: Font.DemiBold
        color: Theme.g5
    }
}
