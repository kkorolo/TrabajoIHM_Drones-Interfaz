// Boton.qml · botón de la aplicación. Principal (azul), secundario (blanco) o deshabilitado.
import QtQuick
import "."

Rectangle {
    id: raiz
    property string texto
    property bool principal: false
    property int tam: 22
    signal pulsado()

    width: 296
    height: 72
    radius: 4
    color: !enabled ? Paleta.panel : principal ? Paleta.acento : Paleta.fondo
    border.width: enabled && principal ? 0 : 2
    border.color: enabled ? Paleta.acento : Paleta.borde
    activeFocusOnTab: true

    Texto {
        anchors.centerIn: parent
        width: parent.width - 16
        text: raiz.texto
        tam: raiz.tam
        fuerte: true
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        color: !raiz.enabled ? Paleta.textoSecundario : raiz.principal ? Paleta.fondo : Paleta.acento
    }
    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: raiz.pulsado()
    }
    Keys.onReturnPressed: raiz.pulsado()
    Keys.onEnterPressed: raiz.pulsado()
    Keys.onSpacePressed: raiz.pulsado()
}
