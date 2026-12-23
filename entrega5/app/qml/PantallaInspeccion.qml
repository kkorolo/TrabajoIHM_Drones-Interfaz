// PantallaInspeccion.qml · F12: datos de una inspección pendiente y su ruta. A la derecha se ve la ruta.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    property string sector
    property string campoMal                 // casilla con error, al pulsar «Guardar»
    property bool conRutas: false
    readonly property var datos: ({ nombre: nombre.texto, sector: sector, fecha: fecha.texto, elementos: elementos.texto })
    readonly property string falta: Inspecciones.falta(nombre.texto, sector, fecha.texto, Planificador.hayRuta)

    // Al volver de dibujar la ruta, el formulario sigue como estaba.
    Component.onCompleted: {
        const borrador = Navegacion.borrador
        nombre.texto = borrador.nombre ?? ""
        fecha.texto = borrador.fecha ?? ""
        elementos.texto = borrador.elementos ?? ""
        sector = borrador.sector ?? ""
        campoMal = ""
        nombre.escribir()
    }

    Texto { x: 32; y: 104; tam: 32; fuerte: true; text: Navegacion.titulo }
    Rectangle {
        x: 32; y: 160
        width: 760; height: 888
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde
        Campo {
            id: nombre
            objectName: "campoNombre"
            x: 32; y: 48
            width: 696
            nombre: "Nombre *"
            error: raiz.campoMal === "nombre" ? Navegacion.error : ""
            onTextoChanged: raiz.campoMal = ""
        }
        Campo {
            id: fecha
            objectName: "campoFecha"
            x: 32; y: 256
            width: 696
            nombre: "Fecha *"
            ayuda: "dd-mm-aaaa"
            error: raiz.campoMal === "fecha" ? Navegacion.error : ""
            onTextoChanged: raiz.campoMal = ""
        }
        Campo {
            id: elementos
            objectName: "campoElementos"
            x: 32; y: 360
            width: 696; height: 96
            variasLineas: true
            nombre: "Elementos a revisar"
        }
        Desplegable {
            objectName: "campoSector"
            x: 32; y: 152
            width: 696; height: 64
            tam: 22
            nombre: "Sector *"
            opciones: Inspecciones.sectores
            actual: raiz.sector
            onElegido: (posicion) => raiz.sector = opciones[posicion]
        }
        Texto { x: 32; y: 484; tam: 24; fuerte: true; text: "Ruta *" }
        Texto {
            x: 32; y: 520
            fuerte: Planificador.hayRuta
            text: Planificador.hayRuta ? "Con ruta · " + Planificador.resumen : "Sin ruta. Vincule una o cree una nueva"
        }
        Boton { objectName: "vincularRuta"; x: 32; y: 560; width: 340; height: 64; texto: "Vincular ruta"; onPulsado: raiz.conRutas = true }
        Boton {
            objectName: "editarRuta"
            x: 388; y: 560
            width: 340; height: 64
            texto: Planificador.hayRuta ? "Editar ruta" : "Crear ruta"
            onPulsado: Navegacion.editarRuta(raiz.datos)
        }
        AvisoError {
            x: 32; y: 648
            width: 696
            texto: raiz.campoMal === "nombre" || raiz.campoMal === "fecha" || raiz.campoMal === "" ? "" : Navegacion.error
        }
        Texto {
            x: 32; y: 756
            width: 696
            color: Paleta.textoSecundario
            text: raiz.falta !== "" ? raiz.falta : "Queda Pendiente. El piloto la ve como misión cuando le dé acceso"
        }
        Boton { objectName: "cancelar"; x: 32; y: 800; width: 212; height: 64; texto: "Cancelar"; onPulsado: Navegacion.volver() }
        Boton {
            objectName: "guardar"
            x: 388; y: 800
            width: 340; height: 64
            principal: true
            enabled: raiz.falta === ""
            texto: "Guardar"
            onPulsado: if (!Navegacion.guardarInspeccion(raiz.datos)) raiz.campoMal = Navegacion.campoError || "otro"
        }
    }
    Mapa {
        x: 816; y: 160
        width: 1072; height: 888
        datos: Planificador.mapa
        rotuloDentro: true
        centrable: false
    }
    Loader {
        anchors.fill: parent
        active: raiz.conRutas
        sourceComponent: DialogoRutas {
            titulo: "Vincular ruta guardada"
            accion: "Vincular"
            onCerrado: raiz.conRutas = false
            onUsada: (rutaId) => { Planificador.cargarRuta(rutaId); raiz.conRutas = false }
        }
    }
}
