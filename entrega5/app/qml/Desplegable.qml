// Desplegable.qml · lista para elegir una opción. Avisa con elegido(posición) y no guarda la elección:
// el texto que enseña cerrado llega de fuera, de la lógica o del formulario.
import QtQuick
import "."

Item {
    id: raiz
    property string nombre
    property var opciones: []                // lista de textos
    property string actual
    property bool abierto: false
    property string error
    property int tam: 20
    property alias motivo: suZona.motivo     // por qué no se puede abrir. Vacío: se puede
    readonly property bool activo: suZona.activa
    signal elegido(int posicion)

    width: 300
    height: 56
    z: abierto ? 100 : 0                     // la lista se ve por encima de lo demás
    onActivoChanged: abierto = false
    onVisibleChanged: abierto = false
    // Abierto, tiene el foco: Escape cierra solo la lista, no el diálogo ni la pantalla (fallo 34).
    onAbiertoChanged: if (abierto) forceActiveFocus()
    Keys.onEscapePressed: (tecla) => {
        tecla.accepted = abierto
        abierto = false
    }

    // Pulsar fuera la cierra
    MouseArea {
        visible: raiz.abierto
        x: -4000; y: -4000; width: 8000; height: 8000
        onPressed: raiz.abierto = false
    }
    Texto { y: -28; text: raiz.nombre; tam: 18; color: Paleta.textoSecundario }
    Rectangle {
        anchors.fill: parent
        color: raiz.activo ? Paleta.fondo : Paleta.panel
        border.width: raiz.error !== "" ? 4 : raiz.abierto || raiz.activeFocus ? 3 : 2
        border.color: raiz.error !== "" ? Paleta.alta : raiz.abierto || raiz.activeFocus ? Paleta.acento : Paleta.borde
        Texto {
            x: 16
            anchors.verticalCenter: parent.verticalCenter
            width: parent.width - 60
            elide: Text.ElideRight
            tam: raiz.tam
            text: raiz.abierto || raiz.actual === "" ? "Elija una opción" : raiz.actual
        }
        Dibujo {
            x: parent.width - 36
            y: (parent.height - 11) / 2
            relleno: Paleta.acento
            trazo: raiz.abierto ? "M 0 11 L 10 0 L 20 11 Z" : "M 0 0 L 20 0 L 10 11 Z"
        }
        Zona { id: suZona; onPulsada: raiz.abierto = !raiz.abierto }
    }
    Rectangle {
        visible: raiz.abierto
        y: raiz.height + 4
        width: parent.width
        height: lista.height + 4
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.acento
        ListView {
            id: lista
            x: 2; y: 2
            width: parent.width - 4
            height: Math.min(contentHeight, 48 * 8)
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            model: raiz.opciones
            delegate: Rectangle {
                id: opcion
                required property int index
                required property string modelData
                objectName: "opcion_" + modelData
                width: lista.width
                height: 48
                readonly property bool elegida: modelData === raiz.actual      // borde y ✓, como todo lo elegido (fallo 73)
                color: index % 2 ? Paleta.panel : Paleta.fondo
                border.width: elegida ? 3 : 0
                border.color: Paleta.acento
                Texto { id: suMarca; visible: opcion.elegida; x: parent.width - 16 - width; anchors.verticalCenter: parent.verticalCenter; tam: raiz.tam; fuerte: true; color: Paleta.acento; text: "✓" }
                Texto {
                    x: 14
                    anchors.verticalCenter: parent.verticalCenter
                    width: (opcion.elegida ? suMarca.x - 8 : parent.width - 14) - x
                    fuerte: opcion.elegida
                    elide: Text.ElideRight
                    tam: raiz.tam
                    text: opcion.modelData
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        raiz.abierto = false
                        raiz.elegido(opcion.index)
                    }
                }
            }
        }
    }
    AvisoError { y: raiz.height + 6; width: raiz.width; texto: raiz.error; visible: texto !== "" && !raiz.abierto }
}
