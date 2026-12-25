// Dialogo.qml · recuadro sobre una capa oscura. Lo de detrás no se puede pulsar hasta que se cierra. Escape lo cierra.
import QtQuick
import Estacion 1.0
import "."

FocusScope {
    id: raiz
    property alias titulo: cabecera.text
    property alias caja: caja
    property real ancho: 760
    property real alto: 400
    property real arriba: (1080 - alto) / 2
    property real techo: 0                   // dónde empieza la capa oscura. Lo de encima se ve y se puede usar
    default property alias contenido: caja.data
    signal cerrado()

    anchors.fill: parent
    z: 200
    focus: true
    // Al cerrarse, el foco vuelve a donde estaba: Intro sigue haciendo lo del formulario.
    property Item antes: null
    Component.onCompleted: {
        Aviso.quitar()
        antes = Window.activeFocusItem
        forceActiveFocus()
    }
    Component.onDestruction: {
        Aviso.quitar()
        Toque.destapar()
        if (antes)
            antes.forceActiveFocus()
    }
    Keys.onEscapePressed: cerrado()

    Rectangle { objectName: "velo"; anchors.fill: parent; anchors.topMargin: raiz.techo; color: Paleta.velo }
    MouseArea { anchors.fill: parent; anchors.topMargin: raiz.techo; hoverEnabled: true; onWheel: (rueda) => rueda.accepted = true }
    Rectangle {
        id: caja
        x: (parent.width - width) / 2
        y: raiz.arriba
        width: raiz.ancho
        height: raiz.alto
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.borde
        Texto { id: cabecera; x: 32; y: 32; tam: 28; fuerte: true }
    }
}
