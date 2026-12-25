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
        conCaminos: true
        marcas: raiz.alarmas.filter((a) => a.conPosicion).map((a) => ({ id: "alarma_" + a.id, latitud: a.latitud, longitud: a.longitud,
                                                                        medio: 17.6, texto: a.rotulo, alto: 28 }))
        centrable: false
        Repeater {
            model: raiz.alarmas
            Item {
                id: marca
                required property var modelData
                readonly property point sitio: conPosicion ? mapa.punto(modelData) : Qt.point(0, 0)
                readonly property bool conPosicion: modelData.conPosicion
                objectName: "alarma_" + modelData.id
                visible: conPosicion
                x: sitio.x; y: sitio.y
                Dibujo {
                    relleno: Paleta.deAlarma(marca.modelData.prioridad)
                    linea: Paleta.texto
                    trazo: "M 0 -17.6 L 17.6 0 L 0 17.6 L -17.6 0 Z"
                }
            }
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
            id: datos
            readonly property real baja: Math.max(0, y + height + 24 - 272)     // un nombre largo empuja lo de debajo
            x: 24; y: 68
            spacing: 12
            Dato { sangria: 240; nombre: "Piloto"; valor: raiz.vuelo.piloto ?? "" }
            Dato { sangria: 240; nombre: "Dron"; valor: raiz.vuelo.dron ?? "" }
            Dato { sangria: 240; nombre: "Duración"; valor: raiz.vuelo.duracion ?? "" }
            Dato { sangria: 240; nombre: "Distancia"; valor: raiz.vuelo.distancia ?? "" }
            Dato { sangria: 240; nombre: "Waypoints"; valor: raiz.vuelo.waypoints ?? "" }
        }
        Texto { objectName: "tituloAlarmasVuelo"; x: 24; y: 272 + datos.baja; tam: 24; fuerte: true; text: "Alarmas del vuelo (" + raiz.alarmas.length + ")" }
        ListView {
            x: 24; y: 316 + datos.baja
            width: 560; height: 388 - datos.baja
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
