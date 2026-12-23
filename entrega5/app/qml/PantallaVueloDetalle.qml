// PantallaVueloDetalle.qml · F09-V: un vuelo terminado. La ruta prevista, el camino volado y sus alarmas.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property var vuelo: Historicos.vuelo(Navegacion.elegida)
    readonly property var alarmas: vuelo.alarmas ?? []

    Texto { x: 32; y: 176; width: 1856; elide: Text.ElideRight; tam: 32; fuerte: true; text: raiz.vuelo.titulo ?? "" }
    Mapa {
        id: mapa
        objectName: "mapa"
        x: 32; y: 232
        width: 1224; height: 816
        datos: raiz.vuelo.mapa ?? {}
        trayectoria: raiz.vuelo.trayectoria ?? []
        rotuloDentro: true
        centrable: false
        Repeater {
            model: raiz.alarmas
            Item {
                id: marca
                required property var modelData
                readonly property point sitio: conPosicion ? mapa.punto(modelData) : Qt.point(0, 0)
                readonly property bool conPosicion: (modelData.latitud ?? "") !== ""
                visible: conPosicion
                x: sitio.x; y: sitio.y
                Dibujo {
                    relleno: Paleta.deAlarma(marca.modelData.prioridad)
                    linea: Paleta.texto
                    trazo: "M 0 -17.6 L 17.6 0 L 0 17.6 L -17.6 0 Z"
                }
                Rectangle {
                    x: marca.x + width + 40 < mapa.width ? 29 : -29 - width; y: -14
                    width: rotulo.width + 12; height: 28
                    color: Paleta.fondo
                    Texto { id: rotulo; x: 6; y: 3; tam: 18; fuerte: true; text: marca.modelData.rotulo }
                }
            }
        }
        Rectangle {
            x: 16; y: 768
            width: 250; height: 32
            color: Paleta.fondo
            Rectangle { x: 8; y: 15; width: 26; height: 3; color: Paleta.acento }
            Texto { x: 42; y: 5; tam: 18; text: "Prevista" }
            Rectangle { x: 134; y: 12; width: 26; height: 8; color: Paleta.texto }
            Texto { x: 168; y: 5; tam: 18; text: "Volada" }
        }
    }
    Rectangle {
        x: 1280; y: 232
        width: 608; height: 816
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde
        Texto { x: 24; y: 24; tam: 24; fuerte: true; text: "Vuelo" }
        Column {
            x: 24; y: 68
            spacing: 12
            Dato { sangria: 240; nombre: "Piloto"; valor: raiz.vuelo.piloto ?? "" }
            Dato { sangria: 240; nombre: "Dron"; valor: raiz.vuelo.dron ?? "" }
            Dato { sangria: 240; nombre: "Duración"; valor: raiz.vuelo.duracion ?? "" }
            Dato { sangria: 240; nombre: "Distancia"; valor: raiz.vuelo.distancia ?? "" }
            Dato { sangria: 240; nombre: "Waypoints"; valor: raiz.vuelo.waypoints ?? "" }
        }
        Texto { x: 24; y: 272; tam: 24; fuerte: true; text: "Alarmas del vuelo (" + raiz.alarmas.length + ")" }
        ListView {
            x: 24; y: 316
            width: 560; height: 388
            clip: true
            spacing: 16
            boundsBehavior: Flickable.StopAtBounds
            model: raiz.alarmas
            delegate: Rectangle {
                id: tarjeta
                required property var modelData
                width: 560; height: 148
                color: Paleta.fondo
                border.width: 1
                border.color: Paleta.borde
                Rectangle {
                    width: 560; height: 44
                    color: Paleta.deAlarma(tarjeta.modelData.prioridad)
                    IconoPrioridad { y: -2; prioridad: tarjeta.modelData.prioridad; tinta: Paleta.sobreAlarma(prioridad) }
                    Texto { x: 48; y: 10; fuerte: true; color: Paleta.sobreAlarma(tarjeta.modelData.prioridad); text: tarjeta.modelData.cabecera }
                }
                Texto { x: 16; y: 58; width: 528; elide: Text.ElideRight; tam: 24; fuerte: true; text: tarjeta.modelData.mensaje }
                Texto { x: 16; y: 104; text: tarjeta.modelData.seguimiento }
            }
        }
        Boton { objectName: "volver"; x: 24; y: 728; width: 200; height: 64; texto: "Volver"; onPulsado: Navegacion.volver() }
        Boton {
            objectName: "reutilizar"
            x: 240; y: 728
            width: 344; height: 64
            principal: true
            texto: "Reutilizar ruta"
            onPulsado: Navegacion.reutilizarRuta(raiz.vuelo.ruta_id)
        }
    }
}
