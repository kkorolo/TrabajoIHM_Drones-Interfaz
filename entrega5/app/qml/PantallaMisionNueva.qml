// PantallaMisionNueva.qml · F03-N: datos de la misión y de dónde sale su ruta. A la derecha se ve lo cargado.
import QtQuick
import QtQuick.Dialogs                       // diálogos de ficheros del sistema
import Estacion 1.0
import "."

Item {
    id: raiz
    property int dronId: Misiones.drones.cuenta > 0 ? Misiones.drones.fila(0).id : 0
    property bool revisado: false            // los errores de las casillas salen al pulsar «Guardar»
    property bool conPlantillas: false
    readonly property bool dibujar: Planificador.origen === "dibujar"
    readonly property string falta: Misiones.falta(nombre.texto, dronId, fecha.texto, Planificador.hayRuta || dibujar)

    function guardar(preparar) {
        revisado = true
        const id = Planificador.crearMision(nombre.texto, dronId, fecha.texto)
        if (id > 0)
            Navegacion.misionGuardada(id, preparar)
    }
    Component.onCompleted: nombre.escribir()

    Texto { x: 32; y: 176; tam: 32; fuerte: true; text: "Nueva misión" }
    Rectangle {
        x: 32; y: 232
        width: 760; height: 816
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde

        Campo {
            id: nombre
            objectName: "campoNombre"
            x: 32; y: 56
            width: 696
            nombre: "Nombre *"
            error: raiz.revisado ? Misiones.errorNombre(texto) : ""
            boton: guardarYPreparar
            onTextoChanged: raiz.revisado = false
        }
        Campo {
            id: fecha
            objectName: "campoFecha"
            x: 32; y: 320
            width: 696
            nombre: "Fecha *"
            ayuda: "dd-mm-aaaa"
            error: raiz.revisado ? Misiones.errorFecha(texto) : ""
            boton: guardarYPreparar
            onTextoChanged: raiz.revisado = false
        }
        Desplegable {
            objectName: "campoDron"
            x: 32; y: 188
            width: 696; height: 64
            tam: 22
            nombre: "Dron *"
            opciones: Misiones.drones.columna("identificador")
            actual: opciones[Misiones.drones.posicionDe(raiz.dronId)] ?? ""
            onElegido: (posicion) => raiz.dronId = Misiones.drones.fila(posicion).id
        }
        Texto { x: 32; y: 428; tam: 18; color: Paleta.textoSecundario; text: "Ruta *" }
        Row {
            x: 32; y: 456
            spacing: 18
            Boton {
                objectName: "cargarArchivo"
                width: 220; height: 64
                tam: 20
                principal: Planificador.origen === "archivo"
                texto: "Cargar archivo"
                onPulsado: abrirArchivo.open()
            }
            Boton {
                objectName: "usarPlantilla"
                width: 220; height: 64
                tam: 20
                principal: Planificador.origen === "plantilla"
                texto: "Usar plantilla"
                onPulsado: raiz.conPlantillas = true
            }
            Boton {
                objectName: "dibujarRuta"
                width: 220; height: 64
                tam: 20
                principal: raiz.dibujar
                texto: "Dibujar en el mapa"
                onPulsado: Planificador.dibujar()
            }
        }
        // Si el archivo no vale, el error va debajo de los botones de la ruta y lo demás baja.
        // La misión que había no cambia: sigue su línea «Archivo: …» (fallo 25).
        AvisoError {
            id: errorArchivo
            objectName: "errorArchivo"
            x: 32; y: 532
            width: 696
            texto: Planificador.campoError === "archivo" ? Planificador.error : ""
        }
        Texto {
            id: origen
            objectName: "origenRuta"
            x: 32; y: errorArchivo.visible ? errorArchivo.y + errorArchivo.height + 4 : 538
            width: 696
            elide: Text.ElideRight
            fuerte: !raiz.dibujar
            text: Planificador.origenTexto
        }
        Texto {
            id: contenido
            objectName: "contenidoRuta"
            x: 32; y: origen.y + (errorArchivo.visible ? 28 : 30)
            width: 696
            elide: Text.ElideRight
            text: Planificador.contenido
        }
        Boton {
            id: botonImagen
            objectName: "ponerImagen"
            visible: Planificador.hayRuta
            x: 32; y: contenido.y + (errorArchivo.visible ? 32 : 40)
            width: 340; height: 56
            tam: 20
            texto: Planificador.imagenNombre === "" ? "Añadir imagen del mapa" : "Cambiar imagen del mapa"
            onPulsado: abrirImagen.open()
        }
        Texto {
            visible: Planificador.hayRuta
            x: 388; y: botonImagen.y + 16
            width: 340
            elide: Text.ElideMiddle
            fuerte: Planificador.imagenNombre !== ""
            text: Planificador.imagenNombre === "" ? "Opcional" : Planificador.imagenNombre + " ✓"
        }
        AvisoError { x: 32; y: 670; width: 696; texto: Planificador.campoError === "imagen" ? Planificador.error : "" }

        Texto { x: 440; y: 692; width: 300; wrapMode: Text.WordWrap; tam: 18; color: Paleta.textoSecundario; text: raiz.falta }
        Boton { objectName: "cancelar"; x: 32; y: 728; width: 160; height: 64; tam: 20; texto: "Cancelar"; onPulsado: Navegacion.volver() }
        Boton {
            objectName: "guardarYSalir"
            visible: Planificador.hayRuta
            x: 208; y: 728
            width: 216; height: 64
            tam: 20
            enabled: raiz.falta === ""
            texto: "Guardar y salir"
            onPulsado: raiz.guardar(false)
        }
        Boton {
            id: guardarYPreparar
            objectName: "guardarYPreparar"
            x: 440; y: 728
            width: 288; height: 64
            tam: 20
            principal: true
            enabled: raiz.falta === ""
            texto: "Guardar y preparar"
            onPulsado: raiz.guardar(true)
        }
    }
    Mapa {
        objectName: "mapa"
        x: 816; y: 232
        width: 1072; height: 816
        datos: Planificador.mapa
        rotuloDentro: true
        centrable: false
        EtiquetaImagen { visible: Planificador.imagenNombre !== "" }
    }

    FileDialog {
        id: abrirArchivo
        title: "Cargar misión desde un archivo"
        nameFilters: ["Archivo de misión GeoJSON (*.geojson *.json)"]
        onAccepted: Planificador.importar(selectedFile)
    }
    FileDialog {
        id: abrirImagen
        title: "Imagen del mapa"
        nameFilters: ["Imágenes (*.jpg *.jpeg *.png)"]
        onAccepted: Planificador.ponerImagen(selectedFile)
    }
    // Loader crea el diálogo al abrirlo y lo quita al cerrarlo.
    Loader {
        anchors.fill: parent
        active: raiz.conPlantillas
        sourceComponent: DialogoRutas {
            titulo: "Usar plantilla"
            accion: "Usar"
            vacioTitulo: "Todavía no hay plantillas."
            vacioTexto: "Use «Cargar archivo» o «Dibujar en el mapa»."
            onCerrado: raiz.conPlantillas = false
            onUsada: (rutaId) => { Planificador.cargarRuta(rutaId); raiz.conPlantillas = false }
        }
    }
}
