// F02 · Inicio del piloto. Misión en curso.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    width: 1920; height: 1080

    BarraEstado { rol: "piloto"; activa: "Inicio" }
    BandaAlarmas { estado: "ninguna" }

    Text {
        x: 32; y: 160
        text: "Inicio"
        font.pixelSize: Theme.tTitulo
        font.weight: Font.DemiBold
        color: Theme.g5
    }

    // Tarjeta «Misión activa», todo el ancho.
    Rectangle {
        x: 32; y: 224
        width: 1856; height: 360
        color: Theme.g1
        radius: 4

        Column {
            x: 32; y: 24
            spacing: 8
            Text { text: "Misión activa"; font.pixelSize: Theme.tNormal; font.weight: Font.Bold; color: Theme.g5 }
            Item { width: 1; height: 8 }
            Text { text: "Peñaltar · En curso"; font.pixelSize: 28; font.weight: Font.DemiBold; color: Theme.g5 }
            Text {
                width: 840
                wrapMode: Text.WordWrap
                text: "Inspección de 2 km de línea de media tensión. 12 waypoints. Puntos de emergencia P1 y P2."
                font.pixelSize: Theme.tEtiqueta; color: Theme.g5
            }
            Text { text: "Acceso hasta el 18-12 10:00"; font.pixelSize: Theme.tEtiqueta; color: Theme.g4 }
        }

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
            onPulsado: Nav.ir("F00")
        }
    }
}
