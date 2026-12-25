// DialogoRutas.qml · rutas guardadas. Se elige una fila y aparece su botón: Usar, Cargar o Vincular.
import QtQuick
import Estacion 1.0
import "."

Dialogo {
    id: raiz
    property string accion
    property string vacioTitulo              // sin rutas guardadas: qué pasa y qué hacer (fallo 51)
    property string vacioTexto
    readonly property bool vacia: Planificador.plantillas.cuenta === 0
    property int elegida: 0                  // posición, desde 1
    readonly property int filas: Math.max(1, Math.min(5, Planificador.plantillas.cuenta))
    signal usada(int rutaId)

    function mover(pasos) {
        if (Planificador.plantillas.cuenta > 0)
            elegida = Math.max(1, Math.min(Planificador.plantillas.cuenta, elegida + pasos))
        lista.positionViewAtIndex(elegida - 1, ListView.Contain)
    }

    ancho: 960
    alto: 248 + filas * 80
    Keys.onDownPressed: mover(1)
    Keys.onUpPressed: mover(-1)
    function usar() {
        if (elegida > 0)
            usada(Planificador.plantillas.fila(elegida - 1).id)
    }
    Keys.onReturnPressed: usar()
    Keys.onEnterPressed: usar()              // el Intro del teclado numérico

    ListView {
        id: lista
        x: 32; y: 100
        width: 896; height: raiz.filas * 80
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        model: Planificador.plantillas
        delegate: Rectangle {
            id: fila
            required property int index
            required property var model
            readonly property bool marcada: raiz.elegida === index + 1
            objectName: "ruta_" + index
            width: 896; height: 80
            color: marcada ? Paleta.panel : Paleta.fondo
            border.width: marcada ? 3 : 1
            border.color: marcada ? Paleta.acento : Paleta.borde
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: raiz.elegida = fila.index + 1
                onDoubleClicked: raiz.usada(fila.model.id)
            }
            Rectangle {
                x: 16; y: 28
                width: 24; height: 24; radius: 12
                color: fila.marcada ? Paleta.acento : Paleta.fondo
                border.width: 2
                border.color: Paleta.acento
                Dibujo { visible: fila.marcada; trazo: "M 6 12 L 10 17 L 18 7"; linea: Paleta.fondo }
            }
            Texto { x: 56; y: 12; width: 660; elide: Text.ElideRight; tam: 22; fuerte: fila.marcada; text: fila.model.nombre }
            Texto { x: 56; y: 44; width: 660; elide: Text.ElideRight; tam: 18; color: Paleta.textoSecundario; text: fila.model.detalle }
            Boton {
                objectName: "usarRuta"
                visible: fila.marcada
                x: 736; y: 12
                width: 144; height: 56
                tam: 20
                principal: true
                texto: raiz.accion
                onPulsado: raiz.usada(fila.model.id)
            }
        }
    }
    Texto { visible: raiz.vacia; x: 32; y: 108; width: 896; elide: Text.ElideRight; tam: 22; fuerte: true; text: raiz.vacioTitulo }
    Texto { visible: raiz.vacia; x: 32; y: 148; width: 896; elide: Text.ElideRight; tam: 20; color: Paleta.textoSecundario; text: raiz.vacioTexto }
    Texto {
        visible: !raiz.vacia && raiz.elegida === 0
        x: 32; y: 116 + raiz.filas * 80
        color: Paleta.textoSecundario
        text: "Pulse una ruta para elegirla"
    }
    Boton { objectName: "cancelarDialogo"; x: 32; y: raiz.alto - 96; width: 212; height: 64; texto: "Cancelar"; onPulsado: raiz.cerrado() }
}
