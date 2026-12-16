// Nav.qml · navegación del prototipo.
// Cada pantalla tiene el código de su marco de Figma (F01, F07b, F14c…).
// Main.qml carga el archivo QML que toca según «pantalla».
pragma Singleton
import QtQuick

QtObject {
    // Pantalla actual. El prototipo empieza en «Iniciar sesión» del piloto.
    property string pantalla: "F01"

    // Pantallas anteriores, para el botón «Volver» de F00.
    property var historial: []

    // En Figma la espera de 5 s hacia la alarma solo está en el flujo CU1 (marco F07a2).
    // Aquí la alarma sale una sola vez por sesión. Después, «Vuelo» lleva a F07a, sin alarma (CU2).
    property bool alarmaVista: false

    function ir(codigo) {
        historial.push(pantalla)
        pantalla = codigo
    }

    function atras() {
        if (historial.length > 0)
            pantalla = historial.pop()
    }

    // «Vuelo» en el navegador y «Volver al vuelo» en F02.
    function irAlVuelo() {
        ir(alarmaVista ? "F07a" : "F07a2")
    }

    function cerrarSesion() {
        historial = []
        alarmaVista = false
        pantalla = "F01"
    }
}
