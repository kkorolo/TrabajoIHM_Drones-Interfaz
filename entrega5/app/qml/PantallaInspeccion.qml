// PantallaInspeccion.qml · F12: datos de una inspección pendiente y su ruta. A la derecha se ve la ruta.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    property string sector
    property bool revisado: false            // los errores de las casillas salen al pulsar «Guardar», todos a la vez
    property bool otroMal: false             // error que no es de una casilla (la ruta)
    property bool conRutas: false
    readonly property var datos: ({ nombre: nombre.texto, sector: sector, fecha: fecha.texto, elementos: elementos.texto })
    readonly property string falta: Inspecciones.falta(nombre.texto, sector, fecha.texto, Planificador.hayRuta)
    // Un error debajo de una casilla baja lo que hay debajo, para que se lea entero (fallo 29).
    // Hay sitio: entre los botones de la ruta y «Guardar» queda un hueco.
    readonly property real baja1: nombre.altoError
    readonly property real baja2: nombre.altoError + fecha.altoError

    // Al volver de dibujar la ruta, el formulario sigue como estaba.
    Component.onCompleted: {
        const borrador = Navegacion.borrador
        nombre.texto = borrador.nombre ?? ""
        fecha.texto = borrador.fecha ?? ""
        elementos.texto = borrador.elementos ?? ""
        sector = borrador.sector ?? ""
        revisado = false
        otroMal = false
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
            error: raiz.revisado ? Inspecciones.errorNombre(Navegacion.elegida, texto) : ""
            boton: guardar
            onTextoChanged: { raiz.revisado = false; raiz.otroMal = false }
        }
        Campo {
            id: fecha
            objectName: "campoFecha"
            x: 32; y: 256 + raiz.baja1
            width: 696
            nombre: "Fecha *"
            ayuda: "dd-mm-aaaa"
            error: raiz.revisado ? Inspecciones.errorFecha(Navegacion.elegida, texto) : ""
            boton: guardar
            onTextoChanged: { raiz.revisado = false; raiz.otroMal = false }
        }
        Campo {
            id: elementos
            objectName: "campoElementos"
            x: 32; y: 360 + raiz.baja2
            width: 696; height: 96
            variasLineas: true
            nombre: "Elementos a revisar"
        }
        Desplegable {
            objectName: "campoSector"
            x: 32; y: 152 + raiz.baja1
            width: 696; height: 64
            tam: 22
            nombre: "Sector *"
            opciones: Inspecciones.sectores
            actual: raiz.sector
            onElegido: (posicion) => raiz.sector = opciones[posicion]
        }
        Texto { x: 32; y: 484 + raiz.baja2; tam: 24; fuerte: true; text: "Ruta *" }
        Texto {
            x: 32; y: 520 + raiz.baja2
            fuerte: Planificador.hayRuta
            text: Planificador.hayRuta ? "Con ruta · " + Planificador.resumen : "Sin ruta. Vincule una o cree una nueva"
        }
        Boton { objectName: "vincularRuta"; x: 32; y: 560 + raiz.baja2; width: 340; height: 64; texto: "Vincular ruta"; onPulsado: raiz.conRutas = true }
        Boton {
            objectName: "editarRuta"
            x: 388; y: 560 + raiz.baja2
            width: 340; height: 64
            texto: Planificador.hayRuta ? "Editar ruta" : "Crear ruta"
            onPulsado: Navegacion.editarRuta(raiz.datos)
        }
        AvisoError {
            x: 32; y: 648 + raiz.baja2
            width: 696
            texto: raiz.otroMal ? Navegacion.error : ""
        }
        Texto {
            x: 32; y: 756
            width: 696
            color: Paleta.textoSecundario
            text: raiz.falta !== "" ? raiz.falta : "Queda Pendiente. El piloto la ve como misión cuando le dé acceso"
        }
        Boton { objectName: "cancelar"; x: 32; y: 800; width: 212; height: 64; texto: "Cancelar"; onPulsado: Navegacion.volver() }
        Boton {
            id: guardar
            objectName: "guardar"
            x: 388; y: 800
            width: 340; height: 64
            principal: true
            enabled: raiz.falta === ""
            texto: "Guardar"
            onPulsado: {
                raiz.revisado = true
                const bien = Navegacion.guardarInspeccion(raiz.datos)
                raiz.otroMal = !bien && Navegacion.campoError !== "nombre" && Navegacion.campoError !== "fecha"
            }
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
            vacioTitulo: "Todavía no hay rutas guardadas."
            vacioTexto: Planificador.hayRuta ? "Cambie la que tiene con «Editar ruta»." : "Cree una con «Crear ruta»."
            onCerrado: raiz.conRutas = false
            onUsada: (rutaId) => { Planificador.cargarRuta(rutaId); raiz.conRutas = false }
        }
    }
}
