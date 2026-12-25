// Inicio.qml · F02 (piloto): la misión activa o la que acaba de recibir. F10 (inspectora): su trabajo pendiente.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property bool esPiloto: Sesion.rol === "piloto"
    readonly property var tarjeta: Navegacion.inicio

    Texto { x: 32; y: raiz.esPiloto ? 184 : 112; tam: 32; fuerte: true; text: "Inicio" }

    // ── Piloto ──
    Rectangle {
        visible: raiz.esPiloto
        x: 32; y: 248
        width: 1856; height: 360
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde
        Texto { objectName: "tarjetaCabecera"; x: 32; y: 24; tam: 24; fuerte: true; text: raiz.tarjeta.cabecera ?? "" }
        Texto { objectName: "tarjetaTitulo"; x: 32; y: 80; width: 1792; elide: Text.ElideRight; tam: 30; fuerte: true; text: raiz.tarjeta.titulo ?? "" }
        Texto { objectName: "tarjetaDescripcion"; x: 32; y: 130; width: 1792; elide: Text.ElideRight; text: raiz.tarjeta.descripcion ?? "" }
        Texto { objectName: "tarjetaNota"; x: 32; y: raiz.tarjeta.enVuelo ? 190 : 136; tam: 22; color: Paleta.textoSecundario; text: raiz.tarjeta.nota ?? "" }
        Row {
            x: 32; y: 256
            spacing: 16
            Boton {
                objectName: "volverAlVuelo"
                visible: raiz.tarjeta.enVuelo === true
                width: 400
                principal: true
                texto: "Volver al vuelo"
                onPulsado: Navegacion.ir("vuelo")
            }
            Boton {
                objectName: "elegirMision"
                width: 400
                motivo: raiz.tarjeta.motivoElegir ?? ""
                principal: raiz.tarjeta.enVuelo !== true
                texto: "Elegir misión" + Navegacion.porAlarma
                onPulsado: Navegacion.ir("misiones")
            }
            Boton {
                objectName: "nuevaMision"
                width: 400
                motivo: raiz.tarjeta.motivoCrear ?? ""
                texto: "Nueva misión" + Navegacion.porAlarma
                onPulsado: Navegacion.nuevaMision()
            }
        }
    }

    // ── Inspectora ──
    Lista {
        visible: !raiz.esPiloto
        y: 192
        alto: 780
        modelo: Inspecciones.pendientes
        columnas: [{ titulo: "Trabajo pendiente", x: 88, rol: "nombre", fuerte: true },
                   { titulo: "Estado", x: 828, rol: "estado" }, { titulo: "Qué falta", x: 1296, rol: "falta" }]
        accionesX: 1728
        vacio: ({ vacia: modelo.cuenta === 0, titulo: "No tiene trabajo pendiente", texto: "Cree una inspección en «Inspecciones»." })
        acciones: [{ x: 1728, texto: "Abrir", principal: true }]
        onAccion: (posicion, id) => Navegacion.abrirInspeccion(id)
    }
}
