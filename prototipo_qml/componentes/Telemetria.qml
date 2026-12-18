// Telemetria.qml · telemetría sobre el mapa en tres grupos: Vuelo, Dron y Misión.
// Cada grupo es un recuadro con borde, con 24 px entre grupos (Gestalt, región común).
import QtQuick
import Prototipo 1.0

Row {
    id: tele
    property bool alarmaBateria: false   // F07b–F07e: batería 30 %
    property string modo: "MANUAL"
    property string altitud: "62 m"
    property string velocidad: "8,4 m/s"

    spacing: 24

    // Recuadro de un grupo: borde oscuro y 6 px de margen alrededor de sus datos.
    component Grupo: Rectangle {
        default property alias datos: fila.data
        width: fila.width + 12
        height: 100
        color: Theme.g1
        border.width: 2
        border.color: Theme.g5
        Row { id: fila; x: 6; y: 6; spacing: 6 }
    }

    // ── Vuelo: posición, altitud, velocidad y rumbo ───────
    Grupo {
        DatoTelemetria { width: 192; nombre: "Posición GPS"; valor: Nav.posicion; tamValor: Theme.tNormal }
        DatoTelemetria { width: 150; nombre: "Altitud"; valor: tele.altitud }
        DatoTelemetria { width: 150; nombre: "Velocidad"; valor: tele.velocidad }
        Brujula { }
    }

    // ── Dron: batería y enlace ────────────────────────────
    Grupo {
        DatoTelemetria {
            nombre: tele.alarmaBateria || Nav.enDestino ? "Batería" : "Batería (14 min)"
            valor: Nav.bateria
        }
        DatoTelemetria { nombre: "Enlace"; valor: "98 %" }
    }

    // ── Misión: waypoint y modo de vuelo ──────────────────
    Grupo {
        DatoTelemetria { width: 190; nombre: "Misión"; valor: "WP 5 de 12" }
        DatoTelemetria { width: 300; nombre: "Modo"; valor: tele.modo }
    }
}
