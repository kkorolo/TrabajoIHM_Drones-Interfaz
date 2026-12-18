// Theme.qml · colores y tamaños de letra del prototipo.
// Se usa desde cualquier archivo con «import Prototipo 1.0» y Theme.g5, Theme.tBoton…
// Grises de la baja fidelidad (wireframes_figma.md, apartado 1).
// El color se reserva para las alarmas (E3, apartado 5): alta en rojo, media en naranja y baja en amarillo.
pragma Singleton
import QtQuick

QtObject {
    // ── Grises ──────────────────────────────────────────────
    readonly property color g0: "#FFFFFF"   // fondo de pantalla
    readonly property color g1: "#EEEEEE"   // paneles y tarjetas
    readonly property color g2: "#CCCCCC"   // sitio para mapa, vídeo y fotos
    readonly property color g3: "#999999"   // bordes, deshabilitado
    readonly property color g4: "#3A3A3A"   // texto secundario (contraste ≥ 7:1 sobre g0, g1 y g2, RNF02)
    readonly property color g5: "#111111"   // texto principal y botón principal

    // Botón principal. E3 reserva el color para las alarmas, por eso es el mismo gris oscuro.
    // Si el grupo quiere un color de acento (regla 60-30-10), se cambia solo aquí.
    readonly property color acento: g5

    // ── Alarmas (contraste ≥ 7:1 con su texto, RNF02) ───────
    readonly property color alta: "#B00020"        // texto blanco encima
    readonly property color media: "#FF8C00"       // texto negro encima
    readonly property color baja: "#FFD400"        // texto negro encima
    readonly property color textoAlta: "#FFFFFF"
    readonly property color textoMedia: "#111111"
    readonly property color textoBaja: "#111111"

    // ── Fondo de la telemetría sobre el mapa (blanco al 92 %) ─
    readonly property color sobreMapa: "#EBFFFFFF"

    // ── Tamaños de letra en px (apartado 1, «Texto») ────────
    readonly property int tTitulo: 32
    readonly property int tAlarma: 30
    readonly property int tTelemetria: 32
    readonly property int tBoton: 22
    readonly property int tNormal: 20
    readonly property int tEtiqueta: 18
    readonly property int tMinimo: 16
}
