// Mapa.qml · el mapa con sus marcas y sus botones. Se arrastra, se amplía con la rueda o con + y −, y se centra.
// El terreno, la geovalla y los caminos los dibuja MapaVista (C++). Las marcas se colocan aquí encima:
// aPantalla() dice en qué píxel está cada punto, y se repite cada vez que cambia «vista».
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
    property bool leyenda: false
    property bool rotuloDentro: false        // el nombre de la geovalla, dentro o encima de ella
    property bool botones: true
    property int margenBotones: 16
    property bool centrable: true            // con el botón de centrar
    property string tramoFuera               // rótulo del trozo de ruta que sale de la geovalla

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
    // Dónde va el rótulo del dron (ancho a, alto h): arriba a la izquierda, arriba a la derecha, abajo a la izquierda
    // o abajo a la derecha. El primero que cabe en el mapa y no pisa el rótulo de la geovalla («otro», o null)
    // ni un waypoint («marcas»). Si no hay ninguno así, el primero que no pisa el rótulo de la geovalla (fallo 11).
    function sitioRotulo(a, h, d, otro, marcas) {
        const lados = [Qt.point(d.x - 28 - a, d.y - 32), Qt.point(d.x + 28, d.y - 32),
                       Qt.point(d.x - 28 - a, d.y + 26), Qt.point(d.x + 28, d.y + 26)]
        const cabe = (p) => p.x >= 0 && p.x + a <= width
        const pisa = (p, r) => p.x + a > r.x && p.x < r.x + r.width && p.y + h > r.y && p.y < r.y + r.height
        const libre = (p) => otro === null || !pisa(p, otro)
        const sinMarcas = (p) => !marcas.some((r) => pisa(p, r))
        for (const p of lados)
            if (cabe(p) && libre(p) && sinMarcas(p))
                return p
        for (const p of lados)
            if (cabe(p) && libre(p))
                return p
        for (const p of lados)
            if (libre(p))
                return p
        return cabe(lados[0]) ? lados[0] : lados[1]
    }
    // Sitio de cada waypoint, con algo de margen, para que el rótulo del dron no los tape (fallo 11)
    readonly property var marcasRuta: raiz.numeros
                                      ? (raiz.datos.ruta ?? []).map((w) => { const p = raiz.punto(w); return Qt.rect(p.x - 16, p.y - 16, 32, 32) })
                                      : []

    color: Paleta.tonosMapa[0]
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
            width: marcado ? 40 : raiz.leyenda ? 24 : 30
            height: width
            radius: width / 2
            color: hecho ? Paleta.texto : marcado ? Paleta.acento : Paleta.fondo
            border.width: raiz.leyenda ? 2 : 3
            border.color: Paleta.acento
            onPulsada: raiz.waypointPulsado(index + 1)
            onSoltada: (x, y) => { const p = vista.aTierra(x, y); raiz.waypointMovido(index + 1, p.latitud, p.longitud) }
            Texto {
                anchors.centerIn: parent
                tam: raiz.leyenda ? 14 : 16
                fuerte: true
                color: waypoint.hecho || waypoint.marcado ? Paleta.fondo : Paleta.texto
                text: waypoint.index + 1
            }
        }
    }
    Repeater {
        // Casa y puntos de emergencia
        model: (raiz.datos.casa?.latitud !== undefined ? [Object.assign({ nombre: "casa" }, raiz.datos.casa)] : [])
               .concat(raiz.datos.puntos ?? [])
        Rectangle {
            id: lugar
            required property var modelData
            objectName: "lugar_" + modelData.nombre
            readonly property point sitio: raiz.punto(modelData)
            readonly property bool esCasa: modelData.nombre === "casa"
            readonly property string etiqueta: raiz.etiquetas[modelData.nombre] ?? ""
            x: sitio.x - 24; y: sitio.y - 24
            width: 48; height: 48
            radius: esCasa ? 24 : 0
            color: Paleta.fondo
            border.width: esCasa ? 3 : 2
            border.color: Paleta.texto
            Texto { anchors.centerIn: parent; tam: lugar.esCasa ? 22 : 20; fuerte: true; text: lugar.esCasa ? "H" : lugar.modelData.nombre }
            Rectangle {
                visible: lugar.etiqueta !== ""
                x: (48 - width) / 2; y: 56
                width: suTexto.width + 12; height: 26
                color: Paleta.fondo
                border.width: 1
                border.color: Paleta.texto
                Texto { id: suTexto; x: 6; y: 2; tam: 18; fuerte: true; text: lugar.etiqueta }
            }
        }
    }
    Rectangle {
        // Tramo de la ruta fuera de la geovalla: el rótulo va en el medio del último trozo que sale
        id: aviso
        readonly property var trozo: raiz.datos.fuera?.length > 0 ? raiz.datos.fuera[raiz.datos.fuera.length - 1] : null
        readonly property point uno: trozo ? raiz.punto(trozo[0]) : Qt.point(0, 0)
        readonly property point otro: trozo ? raiz.punto(trozo[1]) : Qt.point(0, 0)
        visible: trozo !== null && raiz.tramoFuera !== ""
        x: Math.max(8, Math.min((uno.x + otro.x - width) / 2, raiz.width - width - 8))
        y: Math.max(8, Math.min((uno.y + otro.y - height) / 2, raiz.height - height - 8))
        width: suTramo.width + 16; height: 30
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.texto
        Texto { id: suTramo; x: 8; y: 4; tam: 18; fuerte: true; text: raiz.tramoFuera }
    }
    Repeater {
        // Marca de cada foto hecha en el vuelo (F07i, fallo 9)
        model: raiz.fotos
        Rectangle {
            required property int index
            required property var modelData
            readonly property point sitio: raiz.punto(modelData)
            // Con el dron encima (en hover, justo después de la foto), la marca va a su lado, como en F07i (fallo 47)
            readonly property bool tapada: marcaDron.visible
                                           && Math.abs(sitio.x - marcaDron.sitio.x) < 36 && Math.abs(sitio.y - marcaDron.sitio.y) < 36
            objectName: "foto_" + (index + 1)
            x: sitio.x - 12 + (tapada ? 34 : 0); y: sitio.y - 12 + (tapada ? 22 : 0)
            width: 24; height: 24
            color: Paleta.fondo
            border.width: 2
            border.color: Paleta.acento
            Rectangle { x: 7; y: 7; width: 10; height: 10; radius: 5; color: Paleta.acento }
        }
    }
    Item { id: capa; anchors.fill: parent }

    Rectangle {
        id: nombreGeovalla
        objectName: "rotuloGeovalla"
        readonly property point esquina: visible ? vista.esquinaGeovalla(vista.vista) : Qt.point(0, 0)
        visible: vista.geovalla.length > 2     // se lee de «vista» para recolocarlo también al mover un vértice
        readonly property real xEsquina: Math.max(8, Math.min(esquina.x, raiz.width - width - 8))
        // El icono del dron no pisa el rótulo (fallo 11). Si caen juntos, el rótulo se corre por el borde
        // hasta quedar a la izquierda del dron, o a su derecha si a la izquierda no cabe.
        readonly property point d: marcaDron.sitio
        readonly property bool pisado: marcaDron.visible && d.x + 32 > xEsquina && d.x - 32 < xEsquina + width
                                       && d.y + 32 > y && d.y - 32 < y + height
        x: !pisado ? xEsquina
                   : d.x - 32 - width >= 8 ? d.x - 32 - width : Math.min(d.x + 32, raiz.width - width - 8)
        y: Math.max(26, Math.min(raiz.rotuloDentro ? esquina.y + 8 : esquina.y - 34, raiz.height - height - 8))
        width: rotulo.width + 12
        height: 26
        color: raiz.fuera ? Paleta.alta : Paleta.fondo
        Texto {
            id: rotulo
            x: 6; y: 2
            tam: 18
            fuerte: true
            color: raiz.fuera ? Paleta.textoAlta : Paleta.textoSecundario
            text: raiz.fuera ? "Fuera de la zona permitida" : "Geovalla · zona permitida"
        }
    }
    Rectangle {
        // A 140 px del borde derecho, como en el diseño (x = 430 en un mapa de 820). Así no tapa el rótulo
        // de la geovalla cuando el mapa es más ancho (fallo 16).
        objectName: "leyendaMapa"
        visible: raiz.leyenda
        x: raiz.width - 390; y: 26
        width: 250; height: 26
        color: Paleta.fondo
        Rectangle { x: 8; y: 12; width: 26; height: 3; color: Paleta.acento }
        Texto { x: 42; y: 2; tam: 18; text: "Prevista" }
        Rectangle { x: 134; y: 9; width: 26; height: 8; color: Paleta.texto }
        Texto { x: 168; y: 2; tam: 18; text: "Volada" }
    }

    Item {
        // Va encima de los rótulos de la geovalla y de la leyenda: el dron y su nombre siempre se ven (fallo 11).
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
        Rectangle {
            // A la izquierda del dron, o a la derecha si no cabe. Con fondo, como los demás rótulos del mapa,
            // para que se lea encima de la ruta, de un waypoint o de la geovalla.
            // Si así tapa el rótulo de la geovalla o un waypoint, prueba los otros lados del dron (fallo 11).
            id: rotuloDron
            objectName: "rotuloDron"
            readonly property point sitio: raiz.sitioRotulo(width, height, marcaDron.sitio,
                                                            nombreGeovalla.visible
                                                                ? Qt.rect(nombreGeovalla.x, nombreGeovalla.y,
                                                                          nombreGeovalla.width, nombreGeovalla.height)
                                                                : null,
                                                            raiz.marcasRuta)
            visible: suRotulo.text !== ""
            x: sitio.x - marcaDron.sitio.x
            y: sitio.y - marcaDron.sitio.y
            width: suRotulo.width + 12; height: 26
            color: Paleta.fondo
            Texto { id: suRotulo; x: 6; y: 2; tam: 18; fuerte: true; text: raiz.dron?.rotulo ?? "" }
        }
    }

    Column {
        visible: raiz.botones
        x: raiz.width - 52 - raiz.margenBotones; y: raiz.margenBotones
        spacing: 18
        Repeater {
            model: ["+", "−"]
            Boton {
                required property string modelData
                objectName: modelData === "+" ? "acercar" : "alejar"
                width: 52; height: 52
                enabled: modelData === "+" ? vista.puedeAcercar : vista.puedeAlejar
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
    Rectangle { anchors.fill: parent; color: "transparent"; border.width: 2; border.color: Paleta.borde }
}
