// Estilo.qml — Singleton de estilos para RegistroApp
// Accesible desde cualquier QML como: Estilo.primario, Estilo.fondo, etc.
// El modo oscuro/claro se controla desde main.qml mediante Estilo.modoOscuro
pragma Singleton
import QtQuick

QtObject {
    id: raiz

    // ── Control de tema ────────────────────────────────────────────────────
    // modoOscuro es una propiedad de ESCRITURA — el botón en main.qml la cambia
    property bool modoOscuro: false

    // ── Colores de fondo ───────────────────────────────────────────────────
    readonly property color fondo:         modoOscuro ? "#121212" : "#F5F7FA"
    readonly property color superficie:    modoOscuro ? "#1E1E2E" : "#FFFFFF"
    readonly property color superficieSec: modoOscuro ? "#252535" : "#F0F4FF"
    readonly property color borde:         modoOscuro ? "#303050" : "#DDE3EF"
    readonly property color bordeActivo:   primario

    // ── Colores de texto ───────────────────────────────────────────────────
    readonly property color texto:         modoOscuro ? "#E8EAF6" : "#1A1A2E"
    readonly property color textoSec:      modoOscuro ? "#9099B8" : "#5C6680"
    readonly property color textoPlaceh:   modoOscuro ? "#555880" : "#AAB0C4"
    readonly property color textoError:    "#E05252"
    readonly property color textoExito:    "#2E9B6A"

    // ── Colores de acento ──────────────────────────────────────────────────
    readonly property color primario:      "#1565C0"   // azul UPV — igual en ambos modos
    readonly property color primarioClaro: modoOscuro ? "#1E6FD9" : "#1976D2"
    readonly property color acento:        "#42A5F5"
    readonly property color peligro:       "#E05252"
    readonly property color exito:         "#2E9B6A"
    readonly property color advertencia:   "#F5A623"

    // ── Fuerza de contraseña ───────────────────────────────────────────────
    readonly property var colorFuerza: function(nivel) {
        switch (nivel) {
            case 0: return "#9E9E9E"   // vacío
            case 1: return "#E05252"   // débil
            case 2: return "#F5A623"   // moderada
            case 3: return "#2E9B6A"   // fuerte
            default: return "#2E9B6A"
        }
    }
    readonly property var labelFuerza: function(nivel) {
        switch (nivel) {
            case 0: return ""
            case 1: return "Contraseña débil"
            case 2: return "Contraseña moderada"
            case 3: return "Contraseña fuerte"
            default: return ""
        }
    }

    // ── Métricas ──────────────────────────────────────────────────────────
    readonly property int radio:          8     // border-radius de campos y tarjetas
    readonly property int radioGrande:    12    // border-radius de la tarjeta principal
    readonly property int margen:         24    // padding interno de la tarjeta
    readonly property int separacion:     16    // espacio vertical entre campos
    readonly property int alturaCampo:    44    // altura de los TextField
    readonly property int alturaBoton:    44    // altura de los botones

    // ── Tipografía ────────────────────────────────────────────────────────
    readonly property int fuenteBase:     14
    readonly property int fuentePequena:  11
    readonly property int fuenteTitulo:   22
    readonly property int fuenteSubtit:   14

    // ── Sombra (simulada con borde sutil) ─────────────────────────────────
    readonly property color sombra:       modoOscuro ? "#00000060" : "#1A1A2E18"
}
