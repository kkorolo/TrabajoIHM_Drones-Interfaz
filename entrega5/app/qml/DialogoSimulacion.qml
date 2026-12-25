// DialogoSimulacion.qml · menú de situaciones (D8). Solo se lo pide al dron de prueba. Las alarmas las detecta
// después la lógica, igual que en un vuelo real. No lleva capa oscura: el vuelo sigue y se tiene que ver.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    signal cerrar()
    x: 440; y: 376
    width: 1040; height: 568
    color: Paleta.fondo
    border.width: 4
    border.color: Paleta.texto
    focus: visible
    onVisibleChanged: if (visible) forceActiveFocus()
    Keys.onEscapePressed: raiz.cerrar()

    MouseArea { anchors.fill: parent }       // lo de debajo no recibe las pulsaciones
    Texto { x: 32; y: 24; tam: 28; fuerte: true; text: "Simular una situación" }
    Texto { x: 32; y: 66; tam: 18; color: Paleta.textoSecundario; text: "Sirve para probar las alarmas sin que ocurran de verdad. En un vuelo real no aparece." }
    Boton { objectName: "cerrarSimulacion"; x: 868; y: 24; width: 140; height: 48; texto: "Cerrar"; onPulsado: raiz.cerrar() }

    Grid {
        x: 32; y: 112
        columns: 2
        columnSpacing: 16
        rowSpacing: 12
        Repeater {
            model: Simulacion.situaciones
            Rectangle {
                id: situacion
                required property var model
                readonly property var datos: model
                objectName: "situacion_" + datos.codigo
                width: 480; height: 74
                color: datos.activa || !datos.disponible ? Paleta.panel : Paleta.fondo
                border.width: datos.activa ? 3 : 1
                border.color: datos.activa ? Paleta.acento : Paleta.borde
                Rectangle {
                    x: 16; y: 25
                    width: 24; height: 24; radius: 12
                    color: situacion.datos.activa ? Paleta.acento : Paleta.fondo
                    border.width: 2
                    border.color: situacion.datos.disponible ? Paleta.acento : Paleta.borde
                    Dibujo { visible: situacion.datos.activa; trazo: "M 6 12 L 10 17 L 18 7"; linea: Paleta.fondo }
                }
                Texto { x: 56; y: 12; fuerte: true; color: situacion.datos.disponible ? Paleta.texto : Paleta.textoSecundario; text: situacion.datos.nombre }
                Texto {
                    x: 56; y: 42
                    width: 410
                    elide: Text.ElideRight
                    tam: 18
                    color: Paleta.textoSecundario
                    text: situacion.datos.disponible ? situacion.datos.detalle : "No disponible: " + situacion.datos.motivo
                }
                MouseArea {
                    anchors.fill: parent
                    enabled: situacion.datos.disponible
                    cursorShape: Qt.PointingHandCursor
                    onClicked: (raton) => {
                        Toque.apuntar(mapToItem(null, raton.x, raton.y))
                        raiz.cerrar()
                        Toque.destapar()
                        Simulacion.pulsar(situacion.datos.codigo)
                    }
                }
            }
        }
    }
}
