// ListaAlarmas.qml · todas las alarmas activas, la más grave primero. Ocupa el sitio del vídeo: no tapa mapa ni mandos.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    signal cerrar()
    width: 488
    height: 568
    color: Paleta.fondo
    border.width: 2
    border.color: Paleta.borde

    Texto { objectName: "tituloAlarmas"; x: 16; y: 20; tam: 30; fuerte: true; text: "Alarmas activas (" + Alarmas.cuenta + ")" }
    ListView {
        x: 16; y: 80
        width: 456; height: 392
        clip: true
        spacing: 16
        boundsBehavior: Flickable.StopAtBounds
        model: Alarmas.lista
        delegate: Rectangle {
            id: tarjeta
            required property var model
            readonly property var datos: model
            readonly property color tinta: Paleta.sobreAlarma(datos.prioridad)
            width: 456; height: 180
            color: Paleta.panel
            Rectangle {
                width: 456; height: 44
                color: Paleta.deAlarma(tarjeta.datos.prioridad)
                IconoPrioridad { y: -2; prioridad: tarjeta.datos.prioridad; tinta: tarjeta.tinta }
                Texto { x: 48; y: 9; tam: 22; fuerte: true; color: tarjeta.tinta; text: tarjeta.datos.prioridad.toUpperCase() + " · " + tarjeta.datos.hora }
            }
            Texto {
                x: 16; y: 54
                width: 424
                wrapMode: Text.WordWrap
                maximumLineCount: 2
                elide: Text.ElideRight
                tam: 30
                fuerte: true
                text: tarjeta.datos.mensaje
            }
            Texto {
                visible: !tarjeta.datos.puedeReconocer
                x: 16; y: 146
                color: Paleta.textoSecundario
                text: tarjeta.datos.reconocida ? "Reconocida " + tarjeta.datos.horaReconocida : tarjeta.datos.motivo
            }
            Boton {
                objectName: "reconocer_" + tarjeta.datos.codigo
                visible: tarjeta.datos.puedeReconocer
                x: 16; y: 112
                width: 212; height: 56
                principal: true
                tam: 20
                texto: "Reconocer"
                nota: tarjeta.datos.opcional === true ? "opcional" : ""
                asunto: tarjeta.datos.codigo
                onPulsado: Alarmas.reconocer(tarjeta.datos.codigo)
            }
        }
    }
    Boton { objectName: "cerrarAlarmas"; x: 16; y: 488; width: 212; height: 64; texto: "Cerrar"; onPulsado: raiz.cerrar() }
}
