// Lista.qml · tabla con cabecera. Se elige una fila y aparecen sus botones (D17). Sirve para todas las listas.
// Funciona con el ratón y con el teclado: flechas, Intro y doble clic hacen lo mismo que el botón principal.
import QtQuick
import "."

FocusScope {
    id: raiz
    property var modelo                       // ListaDatos
    property var columnas: []                 // {titulo, x, rol, fuerte, etiqueta}
    property var acciones: []                 // {x, ancho, texto, principal, motivo}. Puede ser una función de la fila
    property real accionesX: 1728
    property var vacio: ({})                  // {vacia, titulo, texto}
    property bool elegible: true
    property string rolElegible               // si solo se eligen algunas filas, el dato que lo dice
    property string pista: "Pulse una fila para ver lo que puede hacer"
    property bool conPista: true
    property string rolMotivo                 // dato de la fila elegida que se lee debajo: por qué no se puede abrir
    property int elegida: 0                   // id de la fila elegida
    property real alto: 600                   // sitio que tiene hasta abajo
    signal accion(int posicion, int id)

    readonly property bool hayElegida: elegida > 0 && modelo.posicionDe(elegida) >= 0 && modelo.cuenta >= 0

    x: 32
    width: 1856
    height: alto

    function seElige(fila) { return elegible && (rolElegible === "" || fila[rolElegible] === true) }
    function accionesDe(fila) { return typeof acciones === "function" ? acciones(fila) : acciones }
    function abrir(posicion) {
        const fila = modelo.fila(posicion), botones = accionesDe(fila)
        for (let i = 0; i < botones.length; ++i)
            if (botones[i].principal && !botones[i].motivo)
                accion(i, fila.id)
            else if (botones[i].principal)
                lista.itemAtIndex(posicion)?.decir(i)
    }
    function mover(pasos) {
        if (!elegible || modelo.cuenta === 0)
            return
        // Las filas que no se eligen se saltan. Al final de la lista no se mueve.
        let posicion = hayElegida ? modelo.posicionDe(elegida) + pasos : 0
        const paso = hayElegida ? pasos : 1
        while (posicion >= 0 && posicion < modelo.cuenta && !seElige(modelo.fila(posicion)))
            posicion += paso
        if (posicion < 0 || posicion >= modelo.cuenta)
            return
        elegida = modelo.fila(posicion).id
        lista.positionViewAtIndex(posicion, ListView.Contain)
    }
    property string motivo                    // el de la fila elegida
    onElegidaChanged: leerMotivo()
    function leerMotivo() {
        const posicion = rolMotivo !== "" && elegida > 0 ? modelo.posicionDe(elegida) : -1
        motivo = posicion >= 0 ? modelo.fila(posicion)[rolMotivo] ?? "" : ""
    }
    // Al cambiar el filtro, la fila elegida deja de estarlo si ya no está en la lista (fallo 18).
    function revisarElegida() {
        if (elegida > 0 && modelo && modelo.posicionDe(elegida) < 0)
            elegida = 0
        leerMotivo()                          // los datos de la fila también han podido cambiar
    }
    Connections {
        target: raiz.modelo
        function onModelReset() { raiz.revisarElegida() }
        function onDataChanged() { raiz.revisarElegida() }
    }
    Keys.onDownPressed: mover(1)
    Keys.onUpPressed: mover(-1)
    Keys.onReturnPressed: if (hayElegida) abrir(modelo.posicionDe(elegida))
    Keys.onEnterPressed: if (hayElegida) abrir(modelo.posicionDe(elegida))

    Rectangle {
        width: parent.width; height: 56
        color: Paleta.panel
        Repeater {
            model: raiz.columnas
            Texto { required property var modelData; x: modelData.x - 32; y: 16; fuerte: true; text: modelData.titulo }
        }
        Texto { visible: raiz.hayElegida; x: raiz.accionesX - 32; y: 16; fuerte: true; text: "Acciones" }
    }

    Vacio {
        visible: raiz.vacio.vacia === true
        y: 72
        titulo: raiz.vacio.titulo ?? ""
        texto: raiz.vacio.texto ?? ""
    }

    ListView {
        id: lista
        visible: raiz.vacio.vacia !== true
        y: 56
        width: parent.width
        height: Math.min(contentHeight, raiz.alto - 56 - (raiz.elegible ? 44 : 0))
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        model: raiz.modelo
        delegate: Rectangle {
            id: fila
            required property int index
            required property var model
            readonly property var datos: model
            readonly property bool seElige: raiz.seElige(datos)
            readonly property bool marcada: seElige && raiz.elegida === datos.id
            objectName: "fila_" + index
            function decir(boton) { losBotones.itemAt(boton)?.decir() }
            width: ListView.view.width
            height: 64
            color: marcada ? Paleta.panel : Paleta.fondo
            border.width: marcada ? 3 : 1
            border.color: marcada ? Paleta.acento : Paleta.borde

            MouseArea {
                anchors.fill: parent
                enabled: fila.seElige
                cursorShape: Qt.PointingHandCursor
                onClicked: (raton) => {
                    Toque.apuntar(mapToItem(null, raton.x, raton.y))      // sus botones salen ahora, quizá justo aquí (D34)
                    raiz.elegida = fila.datos.id
                    raiz.forceActiveFocus()
                }
                onDoubleClicked: raiz.abrir(fila.index)
            }
            Rectangle {
                visible: fila.seElige
                x: 16; y: 20
                width: 24; height: 24; radius: 12
                color: fila.marcada ? Paleta.acento : Paleta.fondo
                border.width: 2
                border.color: Paleta.acento
                Dibujo { visible: fila.marcada; trazo: "M 6 12 L 10 17 L 18 7"; linea: Paleta.fondo }
            }
            Repeater {
                model: raiz.columnas
                Item {
                    id: celda
                    required property int index
                    required property var modelData
                    readonly property string valor: fila.datos[modelData.rol] ?? ""
                    readonly property bool enEtiqueta: modelData.etiqueta === true && valor === "Alta"
                    x: modelData.x - 32
                    width: (index + 1 < raiz.columnas.length ? raiz.columnas[index + 1].x
                            : fila.marcada ? raiz.accionesX : 1872) - modelData.x - 16
                    height: 64
                    Rectangle {
                        visible: celda.enEtiqueta
                        y: 14
                        width: 72; height: 36
                        color: Paleta.alta
                    }
                    Texto {
                        x: celda.enEtiqueta ? (72 - implicitWidth) / 2 : 0
                        y: 20
                        width: parent.width
                        elide: Text.ElideRight
                        fuerte: fila.marcada || celda.modelData.fuerte === true || celda.enEtiqueta
                        color: celda.enEtiqueta ? Paleta.textoAlta : Paleta.texto
                        text: celda.valor
                    }
                }
            }
            Repeater {
                id: losBotones
                model: fila.marcada ? raiz.accionesDe(fila.datos) : []
                Boton {
                    required property int index
                    required property var modelData
                    objectName: "accion_" + index
                    x: modelData.x - 32; y: 8
                    width: modelData.ancho ?? 144; height: 48
                    tam: modelData.texto.indexOf("\n") >= 0 ? 16 : 18
                    texto: modelData.texto
                    principal: modelData.principal === true
                    motivo: modelData.motivo ?? ""
                    onPulsado: raiz.accion(index, fila.datos.id)
                }
            }
        }
    }
    Texto {
        objectName: "pieLista"
        visible: raiz.elegible && raiz.conPista && raiz.vacio.vacia !== true && text !== ""
        y: lista.y + lista.height + 20
        text: raiz.hayElegida ? raiz.motivo : raiz.pista
    }
}
