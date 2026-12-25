// PantallaVuelos.qml · F09: histórico de vuelos. Se abre un vuelo o se usa su ruta en una misión nueva.
import QtQuick
import Estacion 1.0
import "."

Item {
    // Con una alarma alta no se sale del vuelo a otra cosa (D50)
    readonly property string noReutilizar: Navegacion.motivoNoReutilizar
    readonly property string noAbrir: Navegacion.motivoNoVerVuelo
    readonly property string enVuelo: noAbrir !== "" ? "\n(dron en vuelo)" : ""
    Component.onCompleted: if (tabla.hayElegida) tabla.forceActiveFocus()      // Intro abre la fila elegida

    Texto { x: 32; y: 184; tam: 32; fuerte: true; text: "Histórico de vuelos" }
    AvisoError { x: 640; y: 190; width: 860; texto: Navegacion.error }
    Texto { x: 1532; y: 264; text: "Dron" }
    Desplegable {
        objectName: "filtroDron"
        x: 1588; y: 248
        motivo: Historicos.vacioVuelos.motivoFiltros ?? ""
        opciones: ["Todos"].concat(Misiones.drones.columna("identificador"))
        actual: opciones[Historicos.filtroDron > 0 ? Misiones.drones.posicionDe(Historicos.filtroDron) + 1 : 0]
        onElegido: (posicion) => Historicos.filtrarVuelos(posicion > 0 ? Misiones.drones.fila(posicion - 1).id : 0)
    }
    Lista {
        id: tabla
        y: 328
        alto: 720
        elegida: Navegacion.elegida
        modelo: Historicos.vuelos
        columnas: [{ titulo: "Ruta", x: 88, rol: "mision" }, { titulo: "Estado", x: 828, rol: "estado" }, { titulo: "Fecha", x: 1296, rol: "fecha" }]
        vacio: Historicos.vacioVuelos
        accionesX: 1456
        acciones: [{ x: 1456, ancho: 200, texto: "Reutilizar ruta" + enVuelo, motivo: noReutilizar }, { x: 1672, ancho: 200, texto: "Abrir" + enVuelo, principal: true, motivo: noAbrir }]
        onAccion: (posicion, id) => posicion === 0 ? Navegacion.reutilizarRuta(modelo.fila(modelo.posicionDe(id)).rutaId)
                                                   : Navegacion.verVuelo(id)
    }
}
