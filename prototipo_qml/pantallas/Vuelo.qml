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
    // Marcos con la alarma ALM-01 (batería): F07b–F07e
    readonly property bool alarma: ["F07b", "F07b2", "F07c", "F07d", "F07e"].indexOf(e) >= 0
    // El dron está parado en hover: por la alarma (F07b–F07d) o porque lo ha pedido el piloto (F07h, F07i)
    readonly property bool enHover: alarma ? e !== "F07e" : (e === "F07h" || e === "F07i")
    readonly property bool conAviso: e === "F07h" || e === "F07i"

    readonly property string modo: normal ? "MANUAL"
                                 : alarma && e !== "F07e" ? "GUIADO · hover" : "GUIADO"

    // ── Mapa en todo el ancho (y 144 a 960) ───────────────
    MapaVuelo {
        x: 0; y: 144
        width: 1920; height: 816
        estado: vuelo.e
        // Con el panel de la alarma, la geovalla pasa al centro (544–1392).
        geoX: vuelo.alarma ? 544 : 1068
        geoW: vuelo.alarma ? 848 : 820
        geoY: 218
        geoH: 568
    }

    // ── Telemetría y barra PNR sobre el mapa ──────────────
    Telemetria {
        x: 32; y: 160
        alarmaBateria: vuelo.alarma
        modo: vuelo.modo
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
        color: Theme.g0
        border.width: 2
        border.color: Theme.g5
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
        width: vuelo.alarma ? 488 : 1012
        height: 930 - y
        color: Theme.g1
        border.width: 2
        border.color: Theme.g5

        Text {
            x: 16; y: 14
            text: vuelo.e === "F07e" ? "Vídeo · Cámara fija" : "Vídeo · Cámara de grabación"
            font.pixelSize: Theme.tBoton
            font.weight: Font.DemiBold
            color: Theme.g5
        }

        // El cambio de cámara va sobre el vídeo (mapping de Norman). No navega.
        Boton {
            anchors.right: parent.right; anchors.rightMargin: 16
            anchors.bottom: parent.bottom; anchors.bottomMargin: 16
            width: Math.min(360, parent.width - 32); height: 64
            texto: vuelo.e === "F07e" ? "Cambiar a cámara de grabación" : "Cambiar a cámara fija"
            tamTexto: Theme.tNormal
        }
    }

    // ── Panel de la alarma (a la derecha del mapa) ────────
    PanelAlarma {
        visible: vuelo.alarma
        x: 1416; y: 362
        estado: vuelo.e
    }

    // ── Mandos de vuelo (80 px de alto, siempre visibles) ─
    Boton {
        x: 32; y: 976
        width: 296; height: 80
        texto: vuelo.enHover ? "Salir de hover" : "Hover"
        onPulsado: {
            if (vuelo.e === "F07h" || vuelo.e === "F07i") Nav.ir("F07a")
            else if (vuelo.normal) Nav.ir("F07h")
        }
    }
    Boton {
        x: 344; y: 976
        width: 296; height: 80
        texto: "Volver a casa"
        onPulsado: if (vuelo.normal) Nav.ir("F07e")
    }
    // Con la alarma de batería, «Aterrizar ya» se resalta: es el mando que responde a la alarma.
    Boton {
        x: 656; y: 976
        width: 296; height: 80
        texto: "Aterrizar ya"
        tipo: vuelo.alarma ? "principal" : "secundario"
        onPulsado: if (vuelo.normal) Nav.ir("F07d")
    }

    // ── Orden y estado ────────────────────────────────────
    Rectangle {
        x: 1000; y: 976
        width: 888; height: 80
        color: Theme.g1
        border.width: 1
        border.color: Theme.g3
        Text {
            x: 16; y: 12
            text: "Orden enviada: " + (vuelo.e === "F07e" ? "ir a P2 y aterrizar · 10:44"
                                     : vuelo.conAviso ? "hover · 10:30"
                                     : vuelo.alarma ? "hover automático · 10:42" : "—")
            font.pixelSize: Theme.tEtiqueta
            color: Theme.g5
        }
        Text {
            x: 16; y: 46
            text: "Estado: " + (vuelo.e === "F07e" ? "volando a P2"
                              : vuelo.enHover ? "en vuelo estacionario" : "vuelo manual")
            font.pixelSize: Theme.tEtiqueta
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
        onTriggered: { Nav.alarmaVista = true; Nav.ir("F07b") }
    }
    // F07h: la foto se hace con la emisora. A los 5 s, «Foto guardada».
    Timer {
        interval: 5000
        running: vuelo.e === "F07h"
        onTriggered: Nav.ir("F07i")
    }
    // F07e: a los 5 s el dron ha aterrizado y se vuelve a «Inicio».
    Timer {
        interval: 5000
        running: vuelo.e === "F07e"
        onTriggered: Nav.ir("F02")
    }
}
