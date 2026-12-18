// F02 · Inicio del piloto. Misión en curso.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    width: 1920; height: 1080

    BarraEstado { rol: "piloto"; activa: "Inicio"; enVuelo: Nav.alarmaActiva }
    // La alarma del vuelo sigue visible fuera de «Vuelo» (E3: la banda está en todas las pantallas del piloto).
    BandaAlarmas { estado: Nav.estadoBanda }

    Text {
        x: 32; y: 168
        text: "Inicio"
        font.pixelSize: Theme.tTitulo
        font.weight: Font.DemiBold
        color: Theme.g5
    }

    // Tarjeta «Misión activa», todo el ancho.
    Rectangle {
        x: 32; y: 232
        width: 1856; height: 360
        color: Theme.g1
        radius: 4

        Text { x: 32; y: 24; text: "Misión activa"; font.pixelSize: 24; font.weight: Font.DemiBold; color: Theme.g5 }
        Text { x: 32; y: 80; text: Nav.enTierra ? "Peñaltar · Interrumpida · dron en tierra" : "Peñaltar · En curso"; font.pixelSize: 30; font.weight: Font.DemiBold; color: Theme.g5 }
        Text {
            x: 32; y: 132
            width: 840
            wrapMode: Text.WordWrap
            text: "Inspección de 2 km de línea de media tensión. 12 waypoints. Puntos de emergencia P1 y P2."
            font.pixelSize: Theme.tNormal; color: Theme.g5
        }
        Text { x: 32; y: 192; text: "Acceso hasta el 18-12 10:00"; font.pixelSize: Theme.tBoton; color: Theme.g4 }

        Boton {
            x: 32; y: 256
            width: 400; height: 72
            texto: "Volver al vuelo"
            tipo: "principal"
            onPulsado: Nav.irAlVuelo()
        }
        Boton {
            x: 448; y: 256
            width: 400; height: 72
            texto: "Elegir misión"
            tipo: Nav.alarmaActiva ? "deshabilitado" : "secundario"
            onPulsado: Nav.ir("F00")
        }
    }
}
