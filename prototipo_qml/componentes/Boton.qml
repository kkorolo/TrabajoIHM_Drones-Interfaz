// Boton.qml · botón del prototipo (apartado 2, «Botón»).
// tipo: "principal" (relleno oscuro), "secundario" (borde), "deshabilitado" o "alarma" (rojo).
import QtQuick
import Prototipo 1.0

Rectangle {
    id: boton
    property string texto: ""
    property string tipo: "secundario"
    property int tamTexto: Theme.tBoton
    property int grosorBorde: 2
    signal pulsado()

    width: 296
    height: 72
    radius: 4
    color: tipo === "principal" ? Theme.acento
         : tipo === "alarma" ? Theme.alta
         : tipo === "deshabilitado" ? Theme.g1 : Theme.g0
    border.width: (tipo === "principal" || tipo === "alarma") ? 0 : grosorBorde
    border.color: tipo === "deshabilitado" ? Theme.g3 : Theme.g5
    opacity: zona.pressed ? 0.75 : 1

    Text {
        anchors.centerIn: parent
        width: parent.width - 16
        text: boton.texto
        font.pixelSize: boton.tamTexto
        font.weight: Font.DemiBold
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        color: boton.tipo === "principal" || boton.tipo === "alarma" ? Theme.g0
             : boton.tipo === "deshabilitado" ? Theme.g3 : Theme.g5
    }

    MouseArea {
        id: zona
        anchors.fill: parent
        enabled: boton.tipo !== "deshabilitado"
        cursorShape: Qt.PointingHandCursor
        onClicked: boton.pulsado()
    }
}
