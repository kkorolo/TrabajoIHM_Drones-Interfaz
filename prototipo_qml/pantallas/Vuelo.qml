// Pantalla 7 · Vuelo. Un solo archivo para los marcos F07a, F07a2, F07b, F07b2, F07c, F07d, F07e, F07h y F07i.
// Cada marco es un estado: lo que cambia se calcula con bindings a partir de Nav.pantalla.
// Las esperas de 5 s de Figma («After delay») se hacen con Timer.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    id: vuelo
    width: 1920; height: 1080

    readonly property string e: Nav.pantalla
    readonly property bool normal: e === "F07a" || e === "F07a2"
    readonly property bool alarma: Nav.alarmaActiva       // ALM-01 (batería) sin resolver
    readonly property bool maniobra: e === "F07e"
    readonly property bool aterrizado: maniobra && Nav.fase === 2
    readonly property bool conAviso: e === "F07h" || e === "F07i"
    // El panel sale con la alarma y también al confirmar o hacer un aterrizaje sin alarma.
    readonly property bool conPanel: alarma || e === "F07d" || maniobra
    readonly property bool camaraFija: maniobra ? Nav.fijaManiobra : conPanel ? Nav.fijaPanel : Nav.fijaVuelo
    // Parado en hover por la alarma, o porque lo ha pedido el piloto (F07h, F07i y la confirmación que sale de ahí).
    readonly property bool enHover: !maniobra && (alarma || conAviso
                                    || (e === "F07d" && Nav.antesDeConfirmar !== "F07a" && Nav.antesDeConfirmar !== "F07a2"))

    readonly property string modo: enHover ? "GUIADO · hover" : maniobra ? "GUIADO" : "MANUAL"
    readonly property string estadoManiobra: Nav.fase === 2 ? "aterrizado " + lugar
                                           : Nav.fase === 1 ? "aterrizando " + lugar
                                           : "volando a " + Nav.datosDestino.nombre
    readonly property string lugar: Nav.destino === "aqui" ? "aquí" : "en " + Nav.datosDestino.nombre

    // ── Mapa en todo el ancho (y 144 a 960) ───────────────
    MapaVuelo {
        x: 0; y: 144
        width: 1920; height: 816
        estado: vuelo.e
        // Con el panel de la alarma, la geovalla pasa al centro (544–1392).
        geoX: vuelo.conPanel ? 544 : 1068
        geoW: vuelo.conPanel ? 848 : 820
        geoY: vuelo.conAviso ? 248 : 218
        geoH: 786 - geoY
        moverX: vuelo.conPanel ? 0 : 510
        moverY: vuelo.conPanel ? 0 : vuelo.conAviso ? 11 : -8
    }

    // ── Telemetría y barra PNR sobre el mapa ──────────────
    Telemetria {
        x: 32; y: 160
        alarmaBateria: vuelo.alarma
        modo: vuelo.modo
        velocidad: vuelo.enHover || vuelo.aterrizado ? "0,0 m/s" : "8,4 m/s"
        altitud: vuelo.aterrizado ? "0 m" : "62 m"
    }

    BarraPNR {
        x: 32; y: 272
        sinMargen: vuelo.alarma
    }

    // Aviso del hover (F07h) y de la foto guardada (F07i). Notificación sin sonido, no es una alarma.
    Rectangle {
        visible: vuelo.conAviso
        x: 32; y: 322
        width: 420; height: 56
        color: Theme.g0                  // sin borde: es un aviso, no un botón
        Text {
            x: 16
            anchors.verticalCenter: parent.verticalCenter
            text: vuelo.e === "F07i" ? "Foto guardada · 10:31" : "Dron parado en hover"
            font.pixelSize: Theme.tBoton
            font.weight: Font.DemiBold
            color: Theme.g5
        }
    }

    // ── Vídeo ─────────────────────────────────────────────
    Rectangle {
        id: video
        x: 32
        y: vuelo.conAviso ? 394 : 362
        width: vuelo.conPanel ? 488 : 1012
        height: 930 - y
        color: Theme.g1
        border.width: 2
        border.color: Theme.g5

        Text {
            x: 16; y: 14
            text: vuelo.camaraFija ? "Vídeo · Cámara fija" : "Vídeo · Cámara de grabación"
            font.pixelSize: vuelo.conPanel ? Theme.tNormal : 24
            font.weight: Font.DemiBold
            color: Theme.g5
        }

        // El cambio de cámara va sobre el vídeo (mapping de Norman). Cambia el título. No hay imagen de vídeo.
        Boton {
            anchors.right: parent.right; anchors.rightMargin: 16
            anchors.bottom: parent.bottom; anchors.bottomMargin: 16
            width: Math.min(360, parent.width - 32); height: 64
            texto: vuelo.camaraFija ? "Cambiar a cámara de grabación" : "Cambiar a cámara fija"
            onPulsado: {
                if (vuelo.maniobra) Nav.fijaManiobra = !Nav.fijaManiobra
                else if (vuelo.conPanel) Nav.fijaPanel = !Nav.fijaPanel
                else Nav.fijaVuelo = !Nav.fijaVuelo
            }
        }
    }

    // ── Panel de la alarma (a la derecha del mapa) ────────
    PanelAlarma {
        id: panelAlarma
        estadoManiobra: vuelo.estadoManiobra
        visible: vuelo.conPanel
        x: 1416; y: 362
        estado: vuelo.e
    }

    // ── Mandos de vuelo (80 px de alto, siempre visibles) ─
    Boton {
        x: 32; y: 976
        width: 296; height: 80
        texto: vuelo.enHover ? "Salir de hover" : "Hover"
        // Con la alarma, primero se elige dónde aterrizar: «Salir de hover» va en gris.
        tipo: vuelo.aterrizado || (vuelo.alarma && vuelo.enHover) ? "deshabilitado" : "secundario"
        onPulsado: {
            if (!vuelo.alarma && vuelo.enHover) Nav.ir("F07a")
            else if (!vuelo.alarma && !vuelo.maniobra) { Nav.esperaFoto = true; Nav.ir("F07h") }
            else if (vuelo.maniobra) panelAlarma.abortar()
        }
    }
    // Con la alarma de batería la casa no es viable: el mando lo dice y no se puede pulsar (E05, R05).
    Boton {
        x: 344; y: 976
        width: 296; height: 80
        texto: vuelo.alarma ? "Volver a casa\n(no llega)" : "Volver a casa"
        tipo: vuelo.alarma || vuelo.maniobra ? "deshabilitado" : "secundario"
        onPulsado: { Nav.destino = "casa"; Nav.empezarManiobra() }
    }
    // Con la alarma de batería, «Aterrizar ya» se resalta: es el mando que responde a la alarma.
    Boton {
        x: 656; y: 976
        width: 296; height: 80
        texto: "Aterrizar ya"
        tipo: vuelo.aterrizado ? "deshabilitado" : vuelo.alarma ? "principal" : "secundario"
        onPulsado: if (!(vuelo.maniobra && Nav.destino === "aqui")) Nav.pedirAterrizarAqui()
    }

    // ── Orden y estado ────────────────────────────────────
    Rectangle {
        x: 1000; y: 976
        width: 888; height: 80
        color: Theme.g1
        border.width: 1
        border.color: Theme.g3
        Text {
            x: 16; y: 10
            text: "Orden enviada: " + (vuelo.maniobra ? Nav.datosDestino.orden + (vuelo.alarma ? " · 10:44" : " · 10:30")
                                     : vuelo.alarma ? "hover automático · 10:42"
                                     : vuelo.enHover ? "hover · 10:30" : "—")
            font.pixelSize: Theme.tNormal
            color: Theme.g5
        }
        Text {
            x: 16; y: 44
            text: "Estado: " + (vuelo.maniobra ? vuelo.estadoManiobra
                              : vuelo.enHover ? "en vuelo estacionario" : "vuelo manual")
            font.pixelSize: Theme.tNormal
            font.weight: Font.Bold
            color: Theme.g5
        }
    }

    // ── Barra y banda encima de todo ──────────────────────
    BarraEstado { rol: "piloto"; activa: "Vuelo"; enVuelo: true }
    BandaAlarmas {
        estado: vuelo.e === "F07b" ? "activa" : vuelo.alarma ? "reconocida" : "ninguna"
    }

    // ── Esperas de 5 s (como «After delay» en Figma) ──────
    // F07a2: solo en el flujo CU1. A los 5 s salta la alarma.
    Timer {
        interval: 5000
        running: vuelo.e === "F07a2"
        onTriggered: Nav.ir("F07b")
    }
    // F07h: la foto se hace con la emisora. A los 5 s, «Foto guardada».
    Timer {
        interval: 5000
        running: vuelo.e === "F07h" && Nav.esperaFoto
        onTriggered: { Nav.esperaFoto = false; Nav.ir("F07i") }
    }
    // F07e: la maniobra pasa por Regreso, Aterrizando y Aterrizado (R10). Al final, el piloto vuelve a «Inicio».
    Timer {
        interval: 2500
        repeat: true
        running: vuelo.maniobra && Nav.fase < 2
        onTriggered: Nav.fase = Nav.fase + 1
    }
}
