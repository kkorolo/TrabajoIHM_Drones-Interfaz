// Pantalla 16 · Histórico de revisiones (F16). Revisiones de la inspectora con sus informes.
// Los filtros están dibujados, pero no hacen nada (sin lógica).
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    width: 1920; height: 1080

    BarraEstado { rol: "inspectora"; activa: "Histórico de revisiones" }

    Text { x: 32; y: 96; text: "Histórico de revisiones"; font.pixelSize: Theme.tTitulo; font.weight: Font.DemiBold; color: Theme.g5 }

    Row {
        x: 32; y: 160
        spacing: 16
        Boton { width: 200; height: 56; texto: "Todas"; tipo: "principal" }
        Boton { width: 200; height: 56; texto: "Pendiente" }
        Boton { width: 200; height: 56; texto: "Completada" }
    }

    // Datos de ejemplo. Al exportar el informe de «Línea MT tramo 3», su archivo sale en la tabla.
    Tabla {
        x: 32; y: 240
        // Las mismas columnas y en el mismo sitio que en «Inspecciones»
        columnas: [[16, "Inspección"], [484, "Estado"], [796, "Fecha"], [1000, "Sector"], [1264, "Informe"]]
        filas: [["Línea MT tramo 3", "Completada", "18-12-2026", "Tramo 3", Nav.informeExportado ? "Linea_MT_tramo3.pdf" : "Sin informe"],
                ["Inspección de ejemplo 11", "Completada", "11-12-2026", "Sector 11", "Informe_11.pdf (ejemplo)"],
                ["Inspección de ejemplo 10", "Pendiente", "10-12-2026", "Sector 10", "Sin informe"],
                ["Inspección de ejemplo 8", "Completada", "08-12-2026", "Sector 8", "Informe_8.pdf (ejemplo)"],
                ["Inspección de ejemplo 5", "Completada", "05-12-2026", "Sector 5", "Informe_5.pdf (ejemplo)"]]
        accion: "Abrir"
        onPulsada: function(indice) { Nav.ir(indice === 0 ? "F14a" : "F00") }
    }
}
