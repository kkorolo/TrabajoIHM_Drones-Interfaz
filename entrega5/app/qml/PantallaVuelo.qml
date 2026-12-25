// PantallaVuelo.qml · F07 (piloto) y F13 (la inspectora, que solo mira y etiqueta las fotos).
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property var datos: Tablero.datos
    readonly property bool soloLectura: Tablero.siguiendo
    readonly property bool hayPanel: soloLectura ? Tablero.foto.id !== undefined : Asistente.tipo !== ""
    property bool listaAbierta: false        // «Ver N alarmas»
    property bool simulacionAbierta: false
    onHayPanelChanged: Aviso.quitar()
    onListaAbiertaChanged: Aviso.quitar()

    // La lista es para dos alarmas o más («Ver N alarmas»). Si queda una o ninguna, se cierra sola y vuelve
    // el vídeo (fallos 6 y 46). Con una sola, se ve y se reconoce en la banda: un solo «Reconocer».
    Connections {
        target: Alarmas
        function onCambiado() {
            if (Alarmas.cuenta < 2)
                raiz.listaAbierta = false
        }
    }

    // ── Sin vuelo ──
    Texto { visible: !Tablero.hayVuelo; x: 32; y: 184; tam: 32; fuerte: true; text: "Vuelo" }
    Vacio {
        visible: !Tablero.hayVuelo
        x: 32; y: 248
        titulo: "No hay ninguna misión en vuelo"
        texto: "Elija una misión y pase la comprobación prevuelo para empezar."
    }
    Boton {
        objectName: "elegirMision"
        visible: !Tablero.hayVuelo
        x: 760; y: 520
        width: 400
        principal: true
        texto: "Elegir misión"
        onPulsado: Navegacion.ir("misiones")
    }

    Item {
        visible: Tablero.hayVuelo
        anchors.fill: parent

        Telemetria { objectName: "telemetria"; x: 32; y: 176; datos: raiz.datos }
        Pnr { x: 32; y: 304; width: raiz.soloLectura ? 1856 : 1440; datos: raiz.datos }

        // Simular situación: en la barra del PNR, con borde discontinuo porque no es del vuelo
        Item {
            objectName: "simular"
            visible: Simulacion.encendida && !raiz.soloLectura
            x: 1496; y: 304
            width: 392; height: 48
            Rectangle { anchors.fill: parent; radius: 4; color: Paleta.fondo }
            MarcoDiscontinuo { anchors.fill: parent; linea: Paleta.texto }
            Dibujo { trazo: "M 18 13 L 34 24 L 18 35 Z"; linea: Paleta.texto }
            Texto { objectName: "textoSimular"; x: 48; y: 12; width: 336; elide: Text.ElideRight; fuerte: true; text: Simulacion.texto }
            MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: raiz.simulacionAbierta = true }
        }

        Video {
            visible: !raiz.listaAbierta
            x: 32; y: 376
            width: raiz.hayPanel ? 488 : 1012; height: 568
            haySenal: raiz.datos.hayVideo === true
            camaraFija: raiz.datos.camaraFija === true
            onCambiarCamara: Vuelo.cambiarCamara()
        }
        Rectangle {
            readonly property string texto: Tablero.guardado || (raiz.soloLectura ? "" : raiz.datos.aviso ?? "")
            visible: texto !== "" && !raiz.listaAbierta
            x: 48; y: 472
            width: 420; height: 56
            color: Paleta.fondo
            Texto { x: 16; y: 14; width: 390; elide: Text.ElideRight; tam: 22; fuerte: true; text: parent.texto }
        }
        ListaAlarmas {
            visible: raiz.listaAbierta
            x: 32; y: 376
            onCerrar: raiz.listaAbierta = false
        }

        Mapa {
            objectName: "mapaVuelo"
            x: raiz.hayPanel || raiz.listaAbierta ? 544 : 1068; y: 376
            width: raiz.hayPanel ? 832 : 1888 - x; height: 568
            datos: Tablero.mapa
            trayectoria: Tablero.trayectoria
            dron: raiz.datos.dron
            destino: raiz.datos.destino ?? {}
            etiquetas: raiz.datos.etiquetas ?? {}
            fotos: raiz.datos.fotos ?? []
            fuera: raiz.datos.fuera === true
            hechos: raiz.datos.hechos ?? 0
            pequenos: true
            conCaminos: true
        }

        PanelAsistente { visible: raiz.hayPanel && !raiz.soloLectura; x: 1400; y: 376 }
        PanelEtiquetar { visible: raiz.hayPanel && raiz.soloLectura; x: 1400; y: 376 }

        // ── Mandos ──
        Repeater {
            model: raiz.soloLectura ? [] : ["hover", "casa", "aterrizar", "ruta"]
            Boton {
                required property int index
                required property string modelData
                readonly property var mando: raiz.datos[modelData] ?? {}
                objectName: "mando_" + modelData
                visible: mando.texto !== undefined
                x: 32 + 312 * index; y: 968
                width: 296; height: 80
                principal: mando.resaltado === true
                motivo: mando.aviso ?? ""
                lugar: "mando"
                zona: Qt.rect(32, 0, (raiz.hayPanel ? 1376 : 1888) - 32, 1080)
                texto: mando.rotulo ?? ""
                onPulsado: ({ hover: () => Vuelo.pulsarHover(), casa: () => Asistente.mandoCasa(),
                              aterrizar: () => Asistente.mandoAterrizar(), ruta: () => Vuelo.volverALaRuta() })[modelData]()
            }
        }
        Rectangle {
            x: raiz.soloLectura ? 32 : raiz.datos.ruta?.texto !== undefined ? 1280 : 1000
            y: 968
            width: (raiz.soloLectura ? 1572 : 1888) - x; height: 80
            color: Paleta.fondo
            border.width: 1
            border.color: Paleta.borde
            Texto { objectName: "ordenVuelo"; x: 20; y: 12; width: parent.width - 40; elide: Text.ElideRight; text: raiz.datos.orden ?? "" }
            Texto { objectName: "estadoVuelo"; x: 20; y: 44; width: parent.width - 40; elide: Text.ElideRight; fuerte: true; text: raiz.datos.estado ?? "" }
        }
        Boton {
            objectName: "volverInspecciones"
            visible: raiz.soloLectura
            x: 1588; y: 968
            width: 300; height: 80
            tam: 20
            texto: "Volver a inspecciones"
            onPulsado: Navegacion.volver()
        }
    }
    DialogoSimulacion { visible: raiz.simulacionAbierta && Tablero.hayVuelo; onCerrar: raiz.simulacionAbierta = false }
}
