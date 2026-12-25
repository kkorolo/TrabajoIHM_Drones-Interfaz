// Boton.qml · botón de la aplicación. Principal (azul), secundario (blanco) o deshabilitado.
// Los que se eligen (filtros, herramientas, prioridad) llevan borde grueso y ✓, sin relleno (D47, fallo 73).
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    property string texto
    property string nota                     // segunda línea, más pequeña: «opcional»
    property bool principal: false
    property bool elegido: false
    // Por qué no se puede usar. Lo da la lógica. Vacío: se puede. Al pulsarlo sale en un aviso (D48, fallo 81).
    property alias motivo: suMotivo.motivo
    property alias lugar: suMotivo.lugar
    property alias zona: suMotivo.zona
    property alias falta: suMotivo.falta
    property bool puede: true                // lo que se deshabilita sin decir por qué: solo + y − del mapa
    // No se usa «enabled»: un elemento deshabilitado no recibe el ratón y la pulsación pasaría a lo de debajo.
    readonly property bool activo: puede && motivo === ""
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
    // Con el botón deshabilitado se apunta igual: si se activa enseguida, el segundo clic tampoco vale.
    function decir() { suMotivo.decir() }
    function intro() {                       // Intro, aquí o en una casilla del formulario
        if (acepta(mapToItem(null, width / 2, height / 2)))
            activo ? pulsado() : decir()
    }
    function tecla(evento) {
        if (!evento.isAutoRepeat)
            intro()
    }
    Component.onCompleted: cambiado()
    onVisibleChanged: if (visible) cambiado()
    onActivoChanged: cambiado()
    onTextoChanged: cambiado()
    onAsuntoChanged: cambiado()              // otra alarma en el mismo botón: es otro botón (fallo 63)

    width: 296
    height: 72
    radius: 4
    color: !activo ? Paleta.panel : principal ? Paleta.acento : Paleta.fondo
    border.width: !activo ? 2 : elegido ? 5 : principal ? 0 : 2
    border.color: activo ? Paleta.acento : Paleta.borde
    activeFocusOnTab: activo

    Column {
        anchors.centerIn: parent
        width: parent.width - 16
        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 8
            Texto { objectName: "marcaElegido"; visible: raiz.elegido; tam: raiz.tam; fuerte: true; color: suTexto.color; text: "✓" }
            Texto {
                id: suTexto
                width: raiz.elegido ? undefined : raiz.width - 16      // undefined: lo que mida el texto
                text: raiz.texto
                tam: raiz.tam
                fuerte: true
                horizontalAlignment: Text.AlignHCenter
                wrapMode: raiz.elegido ? Text.NoWrap : Text.WordWrap
                color: !raiz.activo ? Paleta.textoSecundario : raiz.principal ? Paleta.fondo : Paleta.acento
            }
        }
        Texto {
            visible: raiz.nota !== ""
            width: parent.width
            text: raiz.nota
            tam: 16
            horizontalAlignment: Text.AlignHCenter
            color: suTexto.color
        }
    }
    MouseArea {
        property bool vale: true
        anchors.fill: parent
        cursorShape: raiz.activo ? Qt.PointingHandCursor : Qt.ArrowCursor
        onPressed: (raton) => {
            const primera = raiz.acepta(mapToItem(null, raton.x, raton.y))
            vale = primera && raiz.activo
            if (primera && !raiz.activo)
                raiz.decir()
        }
        onClicked: if (vale && raiz.activo) raiz.pulsado()
    }
    Motivo { id: suMotivo }
    Keys.onReturnPressed: (evento) => raiz.tecla(evento)
    Keys.onEnterPressed: (evento) => raiz.tecla(evento)
    Keys.onSpacePressed: (evento) => raiz.tecla(evento)
}
