// Mapa.qml · el mapa con sus marcas y sus botones. Se arrastra, se amplía con la rueda o con + y −, y se centra.
// El terreno, la geovalla y los caminos los dibuja MapaVista (C++). Las marcas se colocan aquí encima:
// aPantalla() dice en qué píxel está cada punto, y se repite cada vez que cambia «vista».
// Al pie va la franja de leyenda. El terreno, y todo lo que se dibuja encima, ocupa el resto: nada fijo lo tapa (fallo 65).
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    property var datos: ({})                 // {clave, ruta, geovalla, casa, puntos, imagen, fuera}
    property alias trayectoria: vista.trayectoria
    property var dron: ({})                  // {latitud, longitud, rumbo, rotulo}
    property alias destino: vista.destino
    property alias centro: vista.centro
    property var etiquetas: ({})             // {P1: "P1: 15 %"}
    property var encuadrarTambien: []        // otros puntos que se tienen que ver al encuadrar: [{latitud, longitud}]
    property var fotos: []                   // dónde ha hecho el dron cada foto: [{latitud, longitud}] (F07i)
    property bool fuera: false
    property int hechos: 0                   // waypoints ya volados: van rellenos
    property bool numeros: true              // enseña los waypoints
    property bool pequenos: false            // los waypoints, más pequeños (F07 y F13)
    property bool franja: true               // la leyenda del pie: la geovalla y…
    property bool conCaminos: false          // …«Prevista» y «Volada»
    property bool conZona: false             // …la zona del mapa offline
    property string textoFranja              // a la derecha
    property bool botones: true
    property int margenBotones: 16
    property bool centrable: true            // con el botón de centrar
    property string tramoFuera               // rótulo del trozo de ruta que sale de la geovalla
    property Item herramientas: null         // botones que pone la pantalla encima del mapa: los rótulos no se ponen debajo
    property var marcas: []                  // otras marcas con rótulo: [{id, latitud, longitud, medio, texto, alto}] (F09-V)

    // Edición (F04)
    property bool editable: false
    property bool vertices: false            // enseña los vértices de la geovalla, para arrastrarlos
    property alias margenArriba: vista.margenArriba
    property int elegido: 0                  // waypoint marcado
    signal pulsado(real latitud, real longitud)
    signal waypointPulsado(int numero)
    signal waypointMovido(int numero, real latitud, real longitud)
    signal verticeMovido(int numero, real latitud, real longitud)

    readonly property alias vista: vista
    default property alias capa: capa.data   // lo que cada pantalla quiera poner encima

    function punto(p) { return vista.aPantalla(p.latitud, p.longitud, vista.vista) }
    function cuadro(p, medio) { return Qt.rect(p.x - medio, p.y - medio, 2 * medio, 2 * medio) }
    function rectangulo(item) { return item && item.visible ? [Qt.rect(item.x, item.y, item.width, item.height)] : [] }

    // Casa y puntos de emergencia
    readonly property var lugares: (datos.casa?.latitud !== undefined ? [Object.assign({ nombre: "casa" }, datos.casa)] : [])
                                   .concat(datos.puntos ?? [])
    // Los rótulos que se mueven con el mapa, por orden: el primero elige sitio antes
    readonly property var listaRotulos: {
        const lista = []
        const poner = (id, p, medio, texto, mas) => {
            if (texto !== "")
                lista.push(Object.assign({ id: id, x: p.x, y: p.y, medio: medio, texto: texto }, mas))
        }
        if (marcaDron.visible)
            poner("dron", marcaDron.sitio, 22, dron.rotulo ?? "", {})
        for (const p of lugares)
            poner(p.nombre, punto(p), 24, etiquetas[p.nombre] ?? "", { debajo: true, borde: 1 })
        if (datos.fuera?.length > 0) {       // en el medio del último trozo que sale
            const trozo = datos.fuera[datos.fuera.length - 1], uno = punto(trozo[0]), otro = punto(trozo[1])
            poner("tramo", Qt.point((uno.x + otro.x) / 2, (uno.y + otro.y) / 2), 0, tramoFuera, { alto: 30, borde: 2 })
        }
        for (const m of marcas)
            poner(m.id, punto(m), m.medio, m.texto, { alto: m.alto })
        return lista
    }

    color: Paleta.tonosMapa[0]
    clip: true

    // Lo que no puede tapar un rótulo. Dónde va cada uno lo decide Rotulos (C++).
    Rotulos {
        id: rotulos
        ancho: terreno.width
        alto: terreno.height
        lista: raiz.listaRotulos
        obstaculos: raiz.rectangulo(losBotones).concat(
            raiz.rectangulo(raiz.herramientas),
            raiz.numeros ? (raiz.datos.ruta ?? []).map((w, i) => raiz.cuadro(raiz.punto(w), raiz.elegido === i + 1 ? 25 : raiz.lado / 2 + 4)) : [],
            raiz.vertices ? (raiz.datos.geovalla ?? []).map((v) => raiz.cuadro(raiz.punto(v), 10)) : [],
            raiz.lugares.map((p) => raiz.cuadro(raiz.punto(p), 24)),
            raiz.fotos.map((f) => raiz.cuadro(raiz.sitioFoto(f), 12)),
            raiz.marcas.map((m) => raiz.cuadro(raiz.punto(m), m.medio)),
            marcaDron.visible ? [raiz.cuadro(marcaDron.sitio, 28)] : [])      // girado, llega hasta 28
    }
    readonly property int lado: pequenos ? 24 : 30      // de los waypoints
    // Con el dron encima (en hover, justo después de la foto), la marca va a su lado, como en F07i (fallo 47)
    function sitioFoto(foto) {
        const p = punto(foto), d = marcaDron.sitio
        const tapada = marcaDron.visible && Math.abs(p.x - d.x) < 36 && Math.abs(p.y - d.y) < 36
        return tapada ? Qt.point(p.x + 34, p.y + 22) : p
    }

    Item {
        id: terreno
        objectName: "terreno"
        width: parent.width
        height: parent.height - (raiz.franja ? 36 : 0)
        clip: true

        MapaVista {
            id: vista
            anchors.fill: parent
            tonos: Paleta.tonosMapa
            colores: Paleta.coloresMapa
            clave: raiz.datos.clave ?? 0
            ruta: raiz.datos.ruta ?? []
            geovalla: raiz.datos.geovalla ?? []
            casa: raiz.datos.casa ?? {}
            imagen: raiz.datos.imagen ?? {}
            dron: raiz.dron ?? {}
            resaltados: raiz.datos.fuera ?? []
            otros: (raiz.datos.puntos ?? []).concat(raiz.encuadrarTambien)
            fuera: raiz.fuera
        }
        MouseArea {
            property point antes
            property bool movido: false
            property bool vale: true
            anchors.fill: parent
            enabled: vista.encuadrado            // sin encuadrar, un clic daría una posición falsa (fallo 62)
            onPressed: (raton) => {
                antes = Qt.point(raton.x, raton.y)
                movido = false
                vale = !Toque.repetida(mapToItem(null, raton.x, raton.y))      // D34, fallo 60
            }
            onPositionChanged: (raton) => {
                if (!movido && Math.abs(raton.x - antes.x) + Math.abs(raton.y - antes.y) < 8)
                    return
                movido = true
                vista.arrastrar(raton.x - antes.x, raton.y - antes.y)
                antes = Qt.point(raton.x, raton.y)
            }
            onClicked: (raton) => {
                if (!movido && vale) {
                    const p = vista.aTierra(raton.x, raton.y)
                    raiz.pulsado(p.latitud, p.longitud)
                }
            }
            onWheel: (rueda) => vista.ampliarEn(rueda.angleDelta.y > 0 ? 1.2 : 1 / 1.2, rueda.x, rueda.y)
        }

        // ── Marcas ──
        Repeater {
            model: raiz.vertices ? raiz.datos.geovalla ?? [] : []
            MarcaMovil {
                required property int index
                required property var modelData
                objectName: "vertice_" + (index + 1)
                sitio: raiz.punto(modelData)
                width: 20; height: 20
                color: Paleta.fondo
                border.width: 4
                border.color: Paleta.acento
                onSoltada: (x, y) => { const p = vista.aTierra(x, y); raiz.verticeMovido(index + 1, p.latitud, p.longitud) }
            }
        }
        Repeater {
            model: raiz.numeros ? raiz.datos.ruta ?? [] : []
            MarcaMovil {
                id: waypoint
                required property int index
                required property var modelData
                readonly property bool hecho: index < raiz.hechos
                readonly property bool marcado: raiz.elegido === index + 1
                objectName: "waypoint_" + (index + 1)
                sitio: raiz.punto(modelData)
                enabled: raiz.editable
                width: raiz.lado
                height: width
                radius: width / 2
                color: hecho ? Paleta.texto : Paleta.fondo
                border.width: raiz.pequenos ? 2 : 3
                border.color: Paleta.acento
                onPulsada: raiz.waypointPulsado(index + 1)
                onSoltada: (x, y) => { const p = vista.aTierra(x, y); raiz.waypointMovido(index + 1, p.latitud, p.longitud) }
                Texto {
                    anchors.centerIn: parent
                    tam: raiz.pequenos ? 14 : 16
                    fuerte: true
                    color: waypoint.hecho ? Paleta.fondo : Paleta.texto
                    text: waypoint.index + 1
                }
                Rectangle {
                    // Elegido: un anillo, como el del hallazgo. El número se sigue leyendo (fallo 73).
                    objectName: "anillo"
                    visible: waypoint.marcado
                    anchors.centerIn: parent
                    width: 50; height: 50; radius: 25
                    color: "transparent"
                    border.width: 4
                    border.color: Paleta.acento
                }
            }
        }
        Repeater {
            model: raiz.lugares
            Rectangle {
                id: lugar
                required property var modelData
                objectName: "lugar_" + modelData.nombre
                readonly property point sitio: raiz.punto(modelData)
                readonly property bool esCasa: modelData.nombre === "casa"
                x: sitio.x - 24; y: sitio.y - 24
                width: 48; height: 48
                radius: esCasa ? 24 : 0
                color: Paleta.fondo
                border.width: esCasa ? 3 : 2
                border.color: Paleta.texto
                Texto { anchors.centerIn: parent; tam: lugar.esCasa ? 22 : 20; fuerte: true; text: lugar.esCasa ? "H" : lugar.modelData.nombre }
            }
        }
        Repeater {
            // Marca de cada foto hecha en el vuelo (F07i, fallo 9)
            model: raiz.fotos
            Rectangle {
                required property int index
                required property var modelData
                readonly property point sitio: raiz.sitioFoto(modelData)
                objectName: "foto_" + (index + 1)
                x: sitio.x - 12; y: sitio.y - 12
                width: 24; height: 24
                color: Paleta.fondo
                border.width: 2
                border.color: Paleta.acento
                Rectangle { x: 7; y: 7; width: 10; height: 10; radius: 5; color: Paleta.acento }
            }
        }
        Item { id: capa; anchors.fill: parent }

        Item {
            id: marcaDron
            objectName: "dron"
            visible: raiz.dron?.latitud !== undefined
            readonly property point sitio: visible ? raiz.punto(raiz.dron) : Qt.point(0, 0)
            x: sitio.x; y: sitio.y
            Dibujo {
                rotation: raiz.dron?.rumbo ?? 0
                transformOrigin: Item.TopLeft
                relleno: Paleta.acento
                linea: Paleta.fondo
                trazo: "M 0 -20 L 17 22 L 0 13 L -17 22 Z"
            }
        }
        Repeater {
            // Se cuenta con un número, y no con la lista, para no crear los rótulos otra vez con cada posición del dron.
            model: raiz.listaRotulos.length
            RotuloMapa {
                required property int index
                objectName: "rotulo_" + rotulo.id
                rotulo: raiz.listaRotulos[index] ?? {}
                sitio: rotulos.sitios[rotulo.id]
            }
        }

        Column {
            id: losBotones
            visible: raiz.botones
            x: raiz.width - 52 - raiz.margenBotones; y: raiz.margenBotones
            spacing: 18
            Repeater {
                model: ["+", "−"]
                Boton {
                    required property string modelData
                    objectName: modelData === "+" ? "acercar" : "alejar"
                    width: 52; height: 52
                    puede: modelData === "+" ? vista.puedeAcercar : vista.puedeAlejar
                    texto: modelData
                    onPulsado: vista.ampliar(modelData === "+" ? 1.5 : 1 / 1.5)
                }
            }
            Boton {
                objectName: "centrar"
                visible: raiz.centrable
                width: 52; height: 52
                onPulsado: vista.centrar()
                Dibujo {
                    linea: Paleta.acento
                    trazo: "M 35 26 C 35 31 31 35 26 35 C 21 35 17 31 17 26 C 17 21 21 17 26 17 C 31 17 35 21 35 26 Z M 26 12 L 26 20 M 26 32 L 26 40 M 12 26 L 20 26 M 32 26 L 40 26"
                }
            }
        }
    }

    Rectangle {
        id: pie
        objectName: "franjaMapa"
        visible: raiz.franja
        y: raiz.height - 36
        width: raiz.width; height: 36
        color: Paleta.fondo
        readonly property bool hayGeovalla: vista.geovalla.length > 2      // de «vista»: cambia también al mover un vértice

        component Muestra: Row {
            property alias texto: suTexto.text
            property alias tinta: suTexto.color
            property alias dibujo: hueco.data
            property bool conDibujo: true
            height: 36
            spacing: 8
            Item { id: hueco; visible: parent.conDibujo; width: 26; height: 36 }
            Texto { id: suTexto; anchors.verticalCenter: parent.verticalCenter; tam: 18 }
        }
        Rectangle { width: parent.width; height: 1; color: Paleta.borde }
        Row {
            x: 16
            spacing: 32
            Muestra {
                visible: !raiz.fuera
                texto: pie.hayGeovalla ? "Geovalla · zona permitida" : "Sin geovalla"
                tinta: Paleta.textoSecundario
                conDibujo: pie.hayGeovalla
                dibujo: Row {
                    y: 16
                    spacing: 5
                    Repeater { model: 2; Rectangle { width: 10.5; height: 4; color: Paleta.textoSecundario } }
                }
            }
            Rectangle {
                objectName: "franjaFuera"
                visible: raiz.fuera
                y: 5
                width: suAviso.width + 50; height: 26
                color: Paleta.alta
                Rectangle { x: 8; y: 10; width: 26; height: 6; color: Paleta.textoAlta }
                Texto { id: suAviso; x: 42; anchors.verticalCenter: parent.verticalCenter; tam: 18; fuerte: true; color: Paleta.textoAlta; text: "Fuera de la zona permitida" }
            }
            Muestra { visible: raiz.conCaminos; texto: "Prevista"; dibujo: Rectangle { y: 17; width: 26; height: 3; color: Paleta.acento } }
            Muestra { visible: raiz.conCaminos; texto: "Volada"; dibujo: Rectangle { y: 14; width: 26; height: 8; color: Paleta.texto } }
            Muestra { visible: raiz.conZona; texto: "Zona que se descarga"; dibujo: Rectangle { y: 16; width: 26; height: 4; color: Paleta.acento } }
        }
        Texto { x: parent.width - 16 - width; anchors.verticalCenter: parent.verticalCenter; tam: 18; text: raiz.textoFranja }
    }
    Rectangle { anchors.fill: parent; color: "transparent"; border.width: 2; border.color: Paleta.borde }
}
