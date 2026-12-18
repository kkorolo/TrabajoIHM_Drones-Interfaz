// Pantalla 8 · Registro de eventos. F08 (piloto) y F08-I (inspectora). Solo lectura.
// Los desplegables y «Exportar» están dibujados, pero no hacen nada (sin lógica).
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    id: reg
    width: 1920; height: 1080

    readonly property bool piloto: Nav.pantalla === "F08"
    readonly property int arriba: piloto ? 168 : 96      // el piloto tiene además la banda de alarmas

    // Datos de ejemplo, del más nuevo al más antiguo. Las filas de la alarma salen cuando ya ha ocurrido.
    readonly property var antes: [
        ["10:21", "Foto", "—", "39,47 N · 0,34 O", "Javier", "Foto guardada en el WP 3 (ejemplo)"],
        ["10:08", "Vuelo", "—", "39,46 N · 0,34 O", "Javier", "Despegue desde casa (ejemplo)"],
        ["10:06", "Prevuelo", "—", "39,46 N · 0,34 O", "Javier", "Comprobación prevuelo superada (ejemplo)"]]
    readonly property var alarma: ["10:42", "Alarma", "Alta", "39,48 N · 0,34 O", "Sistema", "La batería no alcanza para volver. Hover automático"]
    readonly property var reconocida: ["10:43", "Alarma", "Alta", "39,48 N · 0,34 O", "Javier", "Alarma reconocida"]

    function mayuscula(t) { return t.charAt(0).toUpperCase() + t.slice(1) }
    // Orden del piloto y aterrizaje
    function final(d, horaOrden, horaFin) {
        return [[horaFin, "Vuelo", "—", d.posicion, "Sistema", "Dron aterrizado " + (d.nombre === "aquí" ? "en la vertical" : "en " + d.nombre)],
                [horaOrden, "Orden", "—", "39,48 N · 0,34 O", "Javier", mayuscula(d.orden)]]
    }
    readonly property var eventos: {
        if (!piloto) return final(Nav.destinos["P2"], "10:44", "10:47").concat([reconocida, alarma], antes)
        if (Nav.alarmaActiva) return (Nav.estadoBanda === "activa" ? [alarma] : [reconocida, alarma]).concat(antes)
        if (Nav.enTierra && Nav.vueloConAlarma) return final(Nav.datosDestino, "10:44", "10:47").concat([reconocida, alarma], antes)
        if (Nav.enTierra) return final(Nav.datosDestino, "10:30", "10:36").concat(antes)
        return antes
    }

    BarraEstado { rol: reg.piloto ? "piloto" : "inspectora"; activa: "Registro de eventos"; enVuelo: Nav.alarmaActiva }
    BandaAlarmas { visible: reg.piloto; estado: Nav.estadoBanda }

    Text { x: 32; y: reg.arriba; text: "Registro de eventos"; font.pixelSize: Theme.tTitulo; font.weight: Font.DemiBold; color: Theme.g5 }

    Row {
        x: 32; y: reg.arriba + 104
        spacing: 16
        Campo { width: 300; height: 56; etiqueta: "Fecha"; valor: "17-12-2026"; desplegable: true; flecha: "▼"; tamTexto: Theme.tNormal }
        Campo { width: 300; height: 56; etiqueta: "Tipo"; valor: "Todos"; desplegable: true; flecha: "▼"; tamTexto: Theme.tNormal }
        Campo { width: 300; height: 56; etiqueta: "Severidad"; valor: "Todas"; desplegable: true; flecha: "▼"; tamTexto: Theme.tNormal }
        Campo { width: 300; height: 56; etiqueta: "Misión"; valor: "Peñaltar"; desplegable: true; flecha: "▼"; tamTexto: Theme.tNormal }
    }
    Boton { x: 1592; y: reg.arriba + 104; width: 296; height: 56; texto: "Exportar" }

    Tabla {
        x: 32; y: reg.arriba + 184
        columnas: [[16, "Hora"], [140, "Tipo"], [320, "Severidad"], [480, "Posición"], [740, "Usuario"], [920, "Acción"]]
        filas: reg.eventos
    }
}
