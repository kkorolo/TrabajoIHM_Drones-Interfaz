// F00 · Fuera de la prueba. Sustituye a las pantallas que no se han hecho.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    width: 1920; height: 1080

    Column {
        anchors.centerIn: parent
        spacing: 48
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Esta pantalla no forma parte de la prueba"
            font.pixelSize: 28
            font.weight: Font.Bold
            color: Theme.g5
        }
        Boton {
            anchors.horizontalCenter: parent.horizontalCenter
            texto: "Volver"
            onPulsado: Nav.atras()
        }
    }
}
