// Boton.qml · botón de la aplicación. Principal (azul), secundario (blanco) o deshabilitado.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    property string texto
    property string nota                     // segunda línea, más pequeña: «opcional»
    property bool principal: false
    property int tam: 22
    signal pulsado()

    // Cuándo ha salido o ha cambiado este botón. Si sale justo donde se acaba de pulsar otro, el segundo clic
    // de un doble clic no cuenta (D27): «Descargar» deja ahí «Cancelar descarga», «Siguiente» deja «Confirmar»…
    property int cambio: -1                  // Toque.numero cuando salió o cambió
    property string asunto                   // sobre qué actúa, si el texto no lo dice: «Reconocer» vale para cualquier alarma
    function cambiado() { cambio = Toque.numero }
    // No vale si este botón ha salido, ha cambiado o se ha destapado después de la pulsación anterior, que fue en
    // este mismo sitio y hace menos de la espera: es el segundo clic de un doble clic, o el segundo Intro.
    // La que no vale no se apunta: así un tercer clic tampoco pasa.
    function acepta(donde) {
        const antes = mapFromItem(null, Toque.sitio.x, Toque.sitio.y)
        if (Toque.reciente() && contains(antes) && (cambio === Toque.numero || Toque.cerrado === Toque.numero))
            return false
        Toque.apuntar(donde)
        return true
    }
    function tecla(evento) {
        if (!evento.isAutoRepeat && acepta(mapToItem(null, width / 2, height / 2)))
            pulsado()
    }
    Component.onCompleted: cambiado()
    onVisibleChanged: if (visible) cambiado()
    onEnabledChanged: if (enabled) cambiado()
    onTextoChanged: cambiado()
    onAsuntoChanged: cambiado()              // otra alarma en el mismo botón: es otro botón (fallo 63)

    width: 296
    height: 72
    radius: 4
    color: !enabled ? Paleta.panel : principal ? Paleta.acento : Paleta.fondo
    border.width: enabled && principal ? 0 : 2
    border.color: enabled ? Paleta.acento : Paleta.borde
    activeFocusOnTab: true

    Column {
        anchors.centerIn: parent
        width: parent.width - 16
        readonly property color tinta: !raiz.enabled ? Paleta.textoSecundario : raiz.principal ? Paleta.fondo : Paleta.acento
        Texto {
            width: parent.width
            text: raiz.texto
            tam: raiz.tam
            fuerte: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            color: parent.tinta
        }
        Texto {
            visible: raiz.nota !== ""
            width: parent.width
            text: raiz.nota
            tam: 16
            horizontalAlignment: Text.AlignHCenter
            color: parent.tinta
        }
    }
    MouseArea {
        property bool vale: true
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onPressed: (raton) => vale = raiz.acepta(mapToItem(null, raton.x, raton.y))
        onClicked: if (vale) raiz.pulsado()
    }
    Keys.onReturnPressed: (evento) => raiz.tecla(evento)
    Keys.onEnterPressed: (evento) => raiz.tecla(evento)
    Keys.onSpacePressed: (evento) => raiz.tecla(evento)
}
