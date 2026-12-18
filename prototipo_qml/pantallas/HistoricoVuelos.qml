// Pantalla 9 · Histórico de vuelos (F09). Vuelos anteriores de un dron, para reutilizar su ruta.
// «Reutilizar ruta» lleva a F00 porque «Preparar misión» no está en el prototipo. Con la alarma activa no se puede pulsar.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    width: 1920; height: 1080

    BarraEstado { rol: "piloto"; activa: "Histórico de vuelos"; enVuelo: Nav.alarmaActiva }
    BandaAlarmas { estado: Nav.estadoBanda }

    Text { x: 32; y: 168; text: "Histórico de vuelos"; font.pixelSize: Theme.tTitulo; font.weight: Font.DemiBold; color: Theme.g5 }

    Campo { x: 32; y: 272; width: 300; height: 56; etiqueta: "Dron"; valor: "DRN-01"; desplegable: true; flecha: "▼"; tamTexto: Theme.tNormal }

    // Datos de ejemplo: las mismas inspecciones y fechas que en «Inspecciones».
    Tabla {
        x: 32; y: 352
        // Mismo orden que en «Inspecciones»: nombre (negrita), estado y fecha
        columnas: [[16, "Ruta"], [796, "Estado"], [1264, "Fecha"]]
        filas: [["Inspección de ejemplo 11", "Completado", "11-12-2026"],
                ["Inspección de ejemplo 8", "Completado", "08-12-2026"],
                ["Inspección de ejemplo 5", "Completado", "05-12-2026"],
                ["Inspección de ejemplo 3", "Interrumpido", "03-12-2026"]]
        accion: "Reutilizar ruta"
        anchoAccion: 200
        accionActiva: !Nav.alarmaActiva
        onPulsada: Nav.ir("F00")
    }
}
