// PantallaMapaOffline.qml · F05: se elige la zona y se guarda en el disco, para volar sin Internet.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property bool eligiendo: Mapas.estado === "elegir"

    Texto { x: 32; y: 176; tam: 32; fuerte: true; text: "Mapa offline · " + Planificador.nombre }
    Mapa {
        id: mapa
        objectName: "mapa"
        x: 32; y: 232
        width: 1224; height: 816
        datos: Planificador.mapa
        rotuloDentro: true
        centrable: false

        Rectangle {
            // La zona. Mientras se arrastra solo cambia el dibujo. Al soltar, la lógica guarda la zona nueva.
            id: zona
            objectName: "zona"
            readonly property point desde: mapa.punto({ latitud: Mapas.zona.norte ?? 0, longitud: Mapas.zona.oeste ?? 0 })
            readonly property point hasta: mapa.punto({ latitud: Mapas.zona.sur ?? 0, longitud: Mapas.zona.este ?? 0 })
            property var tiron: ({ izquierda: 0, arriba: 0, derecha: 0, abajo: 0 })
            x: desde.x + tiron.izquierda
            y: desde.y + tiron.arriba
            width: Math.max(24, hasta.x + tiron.derecha - x)
            height: Math.max(24, hasta.y + tiron.abajo - y)
            color: "transparent"
            border.width: 4
            border.color: Paleta.acento
            Rectangle { anchors.fill: parent; opacity: 0.1; color: Paleta.acento }

            function soltar() {
                const a = mapa.vista.aTierra(x, y), b = mapa.vista.aTierra(x + width, y + height)
                tiron = { izquierda: 0, arriba: 0, derecha: 0, abajo: 0 }
                Mapas.ponerZona(a.latitud, b.latitud, b.longitud, a.longitud)
            }

            MouseArea {
                property point antes
                anchors.fill: parent
                enabled: raiz.eligiendo
                preventStealing: true
                cursorShape: Qt.SizeAllCursor
                onPressed: (raton) => antes = mapToItem(mapa, raton.x, raton.y)
                onPositionChanged: (raton) => {
                    const p = mapToItem(mapa, raton.x, raton.y), dx = p.x - antes.x, dy = p.y - antes.y
                    zona.tiron = { izquierda: dx, arriba: dy, derecha: dx, abajo: dy }
                }
                onReleased: zona.soltar()
            }
            Repeater {
                // Ocho tiradores: esquinas y lados. h y v dicen qué borde mueve cada uno (0, el primero. 1, ninguno. 2, el otro)
                model: raiz.eligiendo ? [[0, 0], [1, 0], [2, 0], [0, 1], [2, 1], [0, 2], [1, 2], [2, 2]] : []
                Rectangle {
                    id: tirador
                    required property int index
                    required property var modelData
                    readonly property int h: modelData[0]
                    readonly property int v: modelData[1]
                    objectName: "tirador_" + index
                    x: zona.width * h / 2 - 12
                    y: zona.height * v / 2 - 12
                    width: 24; height: 24
                    color: Paleta.fondo
                    border.width: 4
                    border.color: Paleta.acento
                    MouseArea {
                        property point antes
                        anchors.fill: parent
                        anchors.margins: -8
                        preventStealing: true
                        cursorShape: tirador.h === 1 ? Qt.SizeVerCursor : tirador.v === 1 ? Qt.SizeHorCursor
                                     : tirador.h === tirador.v ? Qt.SizeFDiagCursor : Qt.SizeBDiagCursor
                        onPressed: (raton) => antes = mapToItem(mapa, raton.x, raton.y)
                        onPositionChanged: (raton) => {
                            const p = mapToItem(mapa, raton.x, raton.y), dx = p.x - antes.x, dy = p.y - antes.y
                            zona.tiron = { izquierda: tirador.h === 0 ? dx : 0, derecha: tirador.h === 2 ? dx : 0,
                                           arriba: tirador.v === 0 ? dy : 0, abajo: tirador.v === 2 ? dy : 0 }
                        }
                        onReleased: zona.soltar()
                    }
                }
            }
        }
        Rectangle {
            x: zona.x + (raiz.eligiendo ? 24 : 0)
            y: Math.max(8, zona.y - 32)
            width: 176; height: 32
            color: Paleta.acento
            Texto { x: 10; y: 5; tam: 18; fuerte: true; color: Paleta.fondo; text: "Zona de la misión" }
        }
        Rectangle {
            visible: raiz.eligiendo
            x: 343; y: 8
            width: 583; height: 34
            color: Paleta.fondo
            border.width: 2
            border.color: Paleta.acento
            Texto { x: 16; y: 5; fuerte: true; text: "Arrastre las esquinas para elegir la zona que se descarga" }
        }
    }

    Rectangle {
        x: 1280; y: 232
        width: 608; height: 816
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde
        Texto { x: 24; y: 24; tam: 24; fuerte: true; text: "Zona de la misión" }
        Texto { x: 24; y: 64; tam: 18; color: Paleta.textoSecundario; text: raiz.eligiendo ? "Es el recuadro azul del mapa" : "Para cambiarla, haga otra descarga" }
        Texto { visible: !raiz.eligiendo; x: 24; y: 132; tam: 18; color: Paleta.textoSecundario; text: "Nivel de zoom" }
        Texto { visible: !raiz.eligiendo; x: 24; y: 160; tam: 22; fuerte: true; text: Mapas.niveles[Mapas.nivel] }
        Dato { x: 24; y: 228; sangria: 240; nombre: "Tamaño"; valor: Mapas.tamano }
        Dato { x: 24; y: 264; sangria: 240; nombre: "Espacio necesario"; valor: Mapas.espacio }
        Dato { x: 24; y: 300; sangria: 240; nombre: "Espacio libre"; valor: Mapas.libre }

        Texto {
            visible: raiz.eligiendo && Mapas.motivo === "" && Mapas.error === ""
            x: 24; y: 380
            width: 560
            wrapMode: Text.WordWrap
            fuerte: true
            text: Mapas.aviso
        }
        AvisoError { x: 24; y: 380; width: 560; texto: !raiz.eligiendo ? "" : Mapas.motivo !== "" ? Mapas.motivo : Mapas.error }

        Item {
            visible: !raiz.eligiendo
            x: 24; y: 380
            Texto { tam: 24; fuerte: true; text: Mapas.estado === "terminada" ? "Descarga terminada ✓" : Mapas.porcentaje }
            Rectangle {
                y: 44
                width: 560; height: 32
                color: Paleta.fondo
                border.width: 2
                border.color: Paleta.borde
                Rectangle { width: parent.width * Mapas.parte; height: 32; color: Paleta.acento }
            }
            Texto { y: 92; width: 560; wrapMode: Text.WordWrap; text: Mapas.estado === "terminada" ? Mapas.guardado : Mapas.avance }
        }
        Desplegable {
            objectName: "nivel"
            visible: raiz.eligiendo
            x: 24; y: 132
            width: 560; height: 64
            tam: 22
            nombre: "Nivel de zoom"
            opciones: Mapas.niveles
            actual: Mapas.niveles[Mapas.nivel]
            onElegido: (posicion) => Mapas.ponerNivel(posicion)
        }
        Boton {
            objectName: "volver"
            visible: raiz.eligiendo
            x: 24; y: 728
            width: 200; height: 64
            texto: "Volver"
            onPulsado: Navegacion.volver()
        }
        Boton {
            objectName: "descargar"
            visible: raiz.eligiendo
            x: 240; y: 728
            width: 344; height: 64
            principal: true
            enabled: Mapas.motivo === ""
            texto: "Descargar"
            onPulsado: Mapas.descargar(Paleta.tonosMapa)
        }
        Boton {
            objectName: "cancelarDescarga"
            visible: Mapas.estado === "descargando"
            x: 24; y: 728
            width: 560; height: 64
            texto: "Cancelar descarga"
            onPulsado: Mapas.cancelar()
        }
        Boton {
            objectName: "volverALaMision"
            visible: Mapas.estado === "terminada"
            x: 24; y: 728
            width: 560; height: 64
            principal: true
            texto: "Volver a la misión"
            onPulsado: Navegacion.volver()
        }
    }
}
