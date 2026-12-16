// Campo.qml · campo de texto con su etiqueta encima.
// Se puede escribir, pero el prototipo no comprueba nada (sin lógica).
// desplegable: muestra «▾» a la derecha, como en Figma. No abre ninguna lista.
import QtQuick
import Prototipo 1.0

Item {
    id: campo
    property string etiqueta: ""
    property string valor: ""
    property bool desplegable: false
    property bool contrasena: false

    width: 544
    height: 64

    Text {
        y: -32
        text: campo.etiqueta
        font.pixelSize: Theme.tEtiqueta
        color: Theme.g4
    }

    Rectangle {
        anchors.fill: parent
        color: Theme.g0
        border.width: entrada.activeFocus ? 3 : 2
        border.color: Theme.g5
        radius: 4

        TextInput {
            id: entrada
            anchors.verticalCenter: parent.verticalCenter
            x: 16
            width: parent.width - 64
            text: campo.valor
            readOnly: campo.desplegable
            echoMode: campo.contrasena ? TextInput.Password : TextInput.Normal
            font.pixelSize: Theme.tNormal
            color: Theme.g5
            clip: true
        }

        Text {
            visible: campo.desplegable
            anchors.right: parent.right
            anchors.rightMargin: 16
            anchors.verticalCenter: parent.verticalCenter
            text: "▾"
            font.pixelSize: 24
            color: Theme.g5
        }
    }
}
