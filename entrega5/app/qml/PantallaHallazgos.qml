// PantallaHallazgos.qml · F14: hallazgos de una inspección en el mapa. A la derecha, el elegido o uno nuevo.
import QtQuick
import QtQuick.Dialogs
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property var hallazgo: Hallazgos.elegido
    readonly property int elegidoId: hallazgo.id ?? 0
    readonly property var nuevo: Hallazgos.nuevo
    readonly property bool creando: nuevo.foto !== undefined
    property int foto: 0                     // 0 es la más nueva
    property bool comentado: false           // se acaba de guardar el comentario
    property bool fotoPuesta: false
    property string fotoMala                 // error de la última foto elegida

    onElegidoIdChanged: cambiar()
    Component.onCompleted: cambiar()
    function cambiar() {
        foto = 0
        fotoMala = ""
        fotoPuesta = false
        comentario.texto = hallazgo.comentario ?? ""
        comentado = false
    }
    function ponerFoto(archivo) {
        const bien = elegidoId > 0 ? Hallazgos.importarFoto(elegidoId, archivo) : Hallazgos.elegirFotoNueva(archivo)
        fotoMala = bien ? "" : Hallazgos.error
        fotoPuesta = bien && elegidoId > 0
        foto = 0
    }

    Texto { x: 32; y: 104; width: 1080; elide: Text.ElideRight; tam: 32; fuerte: true; text: Hallazgos.titulo }
    Texto { visible: raiz.creando; x: 32; y: 176; text: "Guarde o cancele el hallazgo nuevo para volver a los filtros" }
    Texto { visible: !raiz.creando; x: 32; y: 175; fuerte: true; text: "Filtrar por prioridad:" }
    Row {
        visible: !raiz.creando
        x: 288; y: 160
        spacing: 12
        Repeater {
            model: ["Todas", "Alta", "Media", "Baja"]
            Boton {
                required property int index
                required property string modelData
                objectName: "filtro_" + modelData
                width: 180; height: 56
                principal: Hallazgos.filtro === (index > 0 ? modelData : "")
                texto: modelData + " (" + (Hallazgos.totales[index > 0 ? modelData : "todas"] ?? 0) + ")"
                onPulsado: Hallazgos.filtrar(index > 0 ? modelData : "")
            }
        }
    }

    Mapa {
        id: mapa
        objectName: "mapa"
        x: 32; y: 232
        width: 1068; height: 824
        botones: false
        franja: false
        numeros: false
        // Se encuadra otra vez al añadir un hallazgo: puede quedar lejos de la ruta (fallos 39 y 50).
        datos: ({ clave: Hallazgos.claveMapa, ruta: Hallazgos.rutaVolada })
        encuadrarTambien: Hallazgos.posiciones
        centro: Hallazgos.lista.cuenta > 0 ? Hallazgos.lista.fila(0) : {}
        onPulsado: (latitud, longitud) => { if (raiz.creando) Hallazgos.ponerPosicionNueva(latitud, longitud) }

        Rectangle {
            // De donde salió el dron
            readonly property point sitio: visible ? mapa.punto(Hallazgos.rutaVolada[0]) : Qt.point(0, 0)
            visible: Hallazgos.rutaVolada.length > 0
            x: sitio.x - 16; y: sitio.y - 16
            width: 32; height: 32
            color: Paleta.fondo
            border.width: 2
            border.color: Paleta.texto
            Texto { x: 40; y: 5; tam: 18; fuerte: true; text: "Casa" }
        }
        Repeater {
            model: Hallazgos.lista
            Rectangle {
                id: marca
                required property var model
                readonly property point sitio: mapa.punto(model)
                readonly property bool elegida: model.id === raiz.elegidoId
                objectName: "hallazgo_" + model.numero
                x: sitio.x - 20; y: sitio.y - 20
                width: 40; height: 40; radius: 20
                color: model.entra ? Paleta.acento : Paleta.fondo
                border.width: 2
                border.color: Paleta.acento
                Texto { anchors.centerIn: parent; tam: 18; fuerte: true; color: marca.model.entra ? Paleta.fondo : Paleta.acento; text: marca.model.numero }
                Rectangle {
                    visible: marca.elegida
                    anchors.centerIn: parent
                    width: 60; height: 60; radius: 30
                    color: "transparent"
                    border.width: 4
                    border.color: Paleta.acento
                }
                MouseArea {
                    anchors.fill: parent
                    enabled: marca.model.entra === true && !raiz.creando      // los que no pasan el filtro no responden
                    cursorShape: Qt.PointingHandCursor
                    onClicked: Hallazgos.elegir(marca.model.id)
                }
            }
        }
        Rectangle {
            // El hallazgo nuevo, antes de guardarlo
            objectName: "marcaNueva"
            readonly property point sitio: visible ? mapa.punto(raiz.nuevo) : Qt.point(0, 0)
            visible: raiz.creando && raiz.nuevo.hayPosicion === true
            x: sitio.x - 30; y: sitio.y - 30
            width: 60; height: 60; radius: 30
            color: "transparent"
            border.width: 4
            border.color: Paleta.acento
        }
    }

    Rectangle {
        x: 1124; y: 160
        width: 764; height: 896
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde

        // ── Ninguno elegido ──
        Item {
            visible: !raiz.creando && raiz.elegidoId === 0
            Texto { x: 16; y: 435; width: 732; horizontalAlignment: Text.AlignHCenter; tam: 22; color: Paleta.textoSecundario; text: Hallazgos.vacio.titulo ?? "Elija un hallazgo en el mapa" }
            Texto { x: 16; y: 467; width: 732; horizontalAlignment: Text.AlignHCenter; tam: 22; color: Paleta.textoSecundario; text: Hallazgos.vacio.texto ?? "" }
            AvisoError { x: 16; y: 744; width: 420; texto: raiz.fotoMala }
            Boton { objectName: "nuevoHallazgo"; x: 16; y: 808; width: 356; tam: 20; texto: "Nuevo hallazgo desde foto"; onPulsado: elegirFoto.open() }
        }

        // ── El hallazgo elegido ──
        Item {
            id: ficha
            readonly property var fotos: raiz.hallazgo.fotos ?? []
            readonly property bool varias: fotos.length > 1
            visible: !raiz.creando && raiz.elegidoId > 0
            Texto { x: 16; y: 16; width: 732; elide: Text.ElideRight; tam: 28; fuerte: true; text: raiz.hallazgo.elemento ?? "" }
            Foto {
                objectName: "fotoActual"
                x: 16; y: 72
                archivo: ficha.fotos[raiz.foto] ?? ""
                pie: raiz.hallazgo.pies?.[raiz.foto] ?? ""
                consejo: "Añada una del disco"
                Boton {
                    objectName: "fotoVieja"
                    visible: ficha.varias
                    x: 8; y: 62
                    width: 48; height: 48
                    enabled: raiz.foto + 1 < ficha.fotos.length
                    texto: "‹"
                    onPulsado: ++raiz.foto
                }
                Boton {
                    objectName: "fotoNueva"
                    visible: ficha.varias
                    x: 302; y: 62
                    width: 48; height: 48
                    enabled: raiz.foto > 0
                    texto: "›"
                    onPulsado: --raiz.foto
                }
            }
            Foto {
                x: 390; y: 72
                archivo: raiz.hallazgo.fotoAnterior ?? ""
                pie: raiz.hallazgo.pieAnterior ?? ""
                vacia: raiz.hallazgo.pieAnterior ?? ""
            }
            Texto { x: 16; y: 296; width: 732; elide: Text.ElideRight; fuerte: true; text: raiz.hallazgo.descripcion ?? "" }
            Texto { x: 16; y: 356; fuerte: true; text: "Prioridad del hallazgo:" }
            SelectorPrioridad {
                x: 284; y: 344
                elegida: raiz.hallazgo.prioridad ?? ""
                onElegir: (prioridad) => Hallazgos.cambiarPrioridad(raiz.elegidoId, prioridad)
            }
            Texto { x: 16; y: 416; text: "Coordenadas: " + (raiz.hallazgo.posicion ?? "") }
            Texto { x: 16; y: 448; text: "Hora: " + (raiz.hallazgo.horaCorta ?? "") }
            Campo {
                id: comentario
                objectName: "campoComentario"
                x: 16; y: 524
                width: 732; height: 120
                variasLineas: true
                nombre: "Comentario"
                onTextoChanged: raiz.comentado = false
            }
            Boton {
                objectName: "guardarComentario"
                x: 16; y: 660
                height: 56
                texto: "Guardar comentario"
                onPulsado: raiz.comentado = Hallazgos.guardarComentario(raiz.elegidoId, comentario.texto)
            }
            Texto { visible: raiz.comentado; x: 332; y: 676; fuerte: true; text: "Comentario guardado ✓" }
            Boton { objectName: "anadirFoto"; x: 16; y: 732; height: 56; texto: "Añadir foto"; onPulsado: elegirFoto.open() }
            Texto { visible: raiz.fotoPuesta; x: 332; y: 748; fuerte: true; text: "Foto añadida ✓" }
            AvisoError { x: 328; y: 734; width: 420; texto: raiz.fotoMala }
        }
        AvisoError { visible: texto !== "" && !raiz.creando; x: 16; y: 818; width: 360; texto: Navegacion.error }
        Boton {
            objectName: "generarInforme"
            visible: !raiz.creando
            x: 388; y: 808
            width: 360
            principal: true
            texto: "Generar informe"
            onPulsado: Navegacion.generarInforme(Hallazgos.inspeccionId)
        }

        // ── Uno nuevo ──
        Loader {
            anchors.fill: parent
            active: raiz.creando
            sourceComponent: Item {
                id: formulario
                property string prioridad
                readonly property string falta: Hallazgos.nuevo && Hallazgos.faltaNuevo(elemento.texto, prioridad)
                Component.onCompleted: elemento.escribir()
                Texto { x: 16; y: 16; tam: 28; fuerte: true; text: "Nuevo hallazgo" }
                Foto { x: 16; y: 64; archivo: raiz.nuevo.foto ?? ""; pie: raiz.nuevo.original ?? "" }
                Campo { id: elemento; objectName: "campoElemento"; x: 16; y: 316; width: 732; nombre: "Elemento *"; boton: guardar }
                Campo { id: descripcion; objectName: "campoDescripcion"; x: 16; y: 424; width: 732; height: 96; variasLineas: true; nombre: "Descripción" }
                Texto { visible: raiz.nuevo.hayPosicion === true; x: 16; y: 548; fuerte: true; text: "Posición: " + (raiz.nuevo.posicion ?? "") }
                Texto { visible: raiz.nuevo.hayPosicion === true; x: 16; y: 580; tam: 18; color: Paleta.textoSecundario; text: "Para cambiarla, pulse en el mapa" }
                AvisoError {
                    x: 16; y: 548
                    width: 732
                    texto: raiz.nuevo.hayPosicion === true ? "" : "Esta foto no tiene posición. Pulse en el mapa para ponerla."
                }
                Texto { x: 16; y: 632; tam: 18; color: Paleta.textoSecundario; text: "Prioridad del hallazgo *" }
                SelectorPrioridad { x: 16; y: 660; elegida: formulario.prioridad; onElegir: (cual) => formulario.prioridad = cual }
                Texto { x: 388; y: 772; tam: 18; color: Paleta.textoSecundario; text: formulario.falta }
                Boton { objectName: "cancelarHallazgo"; x: 16; y: 808; width: 212; texto: "Cancelar"; onPulsado: Hallazgos.cancelarNuevo() }
                Boton {
                    id: guardar
                    objectName: "guardarHallazgo"
                    x: 388; y: 808
                    width: 360
                    principal: true
                    enabled: formulario.falta === ""
                    texto: "Guardar"
                    onPulsado: Hallazgos.guardarNuevo(elemento.texto, descripcion.texto, formulario.prioridad)
                }
            }
        }
    }
    FileDialog {
        id: elegirFoto
        title: "Elegir foto"
        nameFilters: ["Fotos (*.jpg *.jpeg *.png)"]
        onAccepted: raiz.ponerFoto(selectedFile)
    }
}
