// Paleta.qml · todos los colores de la aplicación, con los nombres de entrega5/paleta.md («Azul técnico»).
// Es un singleton: hay uno solo y se usa desde cualquier archivo como Paleta.acento.
pragma Singleton
import QtQuick

QtObject {
    readonly property color fondoPantalla: "#CBD7E3"
    readonly property color fondo: "#FFFFFF"
    readonly property color panel: "#EAF1F8"
    readonly property color relleno: "#C9D6E2"
    readonly property color borde: "#7C8FA1"
    readonly property color textoSecundario: "#33475B"
    readonly property color texto: "#0E1B2A"
    readonly property color acento: "#0B4A82"
    readonly property color barra: "#0A2A4A"
    readonly property color velo: "#990A2A4A"          // Barra al 60 %: detrás de los diálogos

    // Solo para alarmas y errores
    readonly property color alta: "#B00020"
    readonly property color textoAlta: "#FFFFFF"
    readonly property color media: "#FF8C00"
    readonly property color baja: "#FFD400"
    readonly property color textoAviso: "#111111"

    function deAlarma(prioridad) { return { "Alta": alta, "Media": media, "Baja": baja }[prioridad] ?? fondo }
    function sobreAlarma(prioridad) { return prioridad === "Alta" ? textoAlta : textoAviso }

    // Terreno de ejemplo: suelo, campo, arboleda, río y camino
    readonly property var tonosMapa: ["#EAF0E4", "#E0E9D8", "#D2E0CB", "#D3E4F0", "#FAFBF8"]
    readonly property var coloresMapa: ({ "geovalla": textoSecundario, "alarma": alta, "ruta": acento, "volada": texto })
}
