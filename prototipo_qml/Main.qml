// Main.qml · ventana principal del prototipo.
// Todas las pantallas se dibujan en 1920 × 1080, como los marcos de Figma.
// Si la ventana es más pequeña (por ejemplo en un Mac), el lienzo se escala para que quepa entero.
import QtQuick
import QtQuick.Window
import Prototipo 1.0

Window {
    id: ventana
    // Nunca más grande que la pantalla. En un portátil de 1920 × 1080 ocupa todo.
    width: Math.min(1920, Screen.desktopAvailableWidth)
    height: Math.min(1080, Screen.desktopAvailableHeight)
    visible: true
    visibility: Window.Maximized
    title: "Estación de tierra · Dron de inspección · Prototipo E4"
    color: "black"

    // Qué archivo de «pantallas/» dibuja cada marco de Figma.
    // Varios marcos son estados de la misma pantalla: el archivo mira Nav.pantalla.
    readonly property var archivos: ({
        "F00": "Relleno",
        "F01": "IniciarSesion",   "F01-I": "IniciarSesion",
        "F02": "InicioPiloto",
        "F07a": "Vuelo", "F07a2": "Vuelo", "F07b": "Vuelo", "F07b2": "Vuelo",
        "F07c": "Vuelo", "F07d": "Vuelo", "F07e": "Vuelo", "F07h": "Vuelo", "F07i": "Vuelo",
        "F08": "RegistroEventos", "F08-I": "RegistroEventos",
        "F09": "HistoricoVuelos", "F16": "HistoricoRevisiones",
        "F10": "InicioInspector",
        "F11a": "Inspecciones", "F11b": "Inspecciones", "F11c": "Inspecciones", "F11d": "Inspecciones",
        "F14a": "RevisarInspeccion", "F14b": "RevisarInspeccion", "F14c": "RevisarInspeccion",
        "F15a": "Informe", "F15b": "Informe", "F15c": "Informe", "F15d": "Informe"
    })

    Item {
        id: lienzo
        width: 1920
        height: 1080
        anchors.centerIn: parent
        scale: Math.min(ventana.width / 1920, ventana.height / 1080)
        clip: true

        Rectangle { anchors.fill: parent; color: Theme.g0 }

        // Loader cambia de archivo solo cuando cambia de pantalla.
        // Entre estados de la misma pantalla (F07a → F07b) el archivo se queda y cambian sus bindings.
        Loader {
            anchors.fill: parent
            source: "pantallas/" + ventana.archivos[Nav.pantalla] + ".qml"
        }
    }
}
