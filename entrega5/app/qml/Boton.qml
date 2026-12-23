// Boton.qml · botón de la aplicación. Principal (azul), secundario (blanco) o deshabilitado.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    property string texto
    property bool principal: false
    property int tam: 22
    signal pulsado()

    // Cuándo ha salido o ha cambiado este botón. Si sale justo donde se acaba de pulsar otro, el segundo clic
    // de un doble clic no cuenta (D27): «Descargar» deja ahí «Cancelar descarga», «Siguiente» deja «Confirmar»…
    property int cambio: -1                  // Toque.numero cuando salió o cambió
    function cambiado() { cambio = Toque.numero }
    Component.onCompleted: cambiado()
    onVisibleChanged: if (visible) cambiado()
    onEnabledChanged: if (enabled) cambiado()
    onTextoChanged: cambiado()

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
        property bool vale: true
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onPressed: (raton) => {
            // No vale si este botón ha salido o cambiado después de la pulsación anterior, que fue en este
            // mismo sitio y hace menos de la espera: es el segundo clic de un doble clic.
            const ahora = Navegacion.reloj()
            const antes = raiz.mapFromItem(null, Toque.sitio.x, Toque.sitio.y)
            vale = !(ahora - Toque.hora < Navegacion.esperaDobleClic && raiz.cambio === Toque.numero && raiz.contains(antes))
            Toque.numero = Toque.numero + 1
            Toque.hora = ahora
            Toque.sitio = mapToItem(null, raton.x, raton.y)
        }
        onClicked: if (vale) raiz.pulsado()
    }
    Keys.onReturnPressed: raiz.pulsado()
    Keys.onEnterPressed: raiz.pulsado()
    Keys.onSpacePressed: raiz.pulsado()
}
