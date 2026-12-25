// PantallaInforme.qml · F15: el informe en dos pasos. Primero se ordena. Después se firma y se guarda en PDF y JSON.
import QtQuick
import QtQuick.Dialogs
import Estacion 1.0
import "."

Item {
    id: raiz
    property bool firmando: false            // paso 2
    property bool exportado: false

    Texto { x: 32; y: 104; width: 1500; elide: Text.ElideRight; tam: 32; fuerte: true; text: "Informe · " + (Informes.datos.nombre ?? "") }
    Texto {
        x: 1888 - width; y: 116
        tam: 18
        text: raiz.firmando ? "Paso 2 de 2: firmar y exportar" : "Paso 1 de 2: revisar"
    }

    // ── Vista previa ──
    Rectangle {
        x: 32; y: 160
        width: 920; height: 896
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.borde
        ListView {
            objectName: "vistaPrevia"
            x: 32; y: 16
            width: 856; height: 864
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            cacheBuffer: 2000
            model: Informes.hallazgos
            header: Item {
                width: 856; height: 320
                Texto { y: 16; width: 856; elide: Text.ElideRight; tam: 24; fuerte: true; text: "Informe de inspección · " + (Informes.datos.nombre ?? "") }
                Texto { y: 56; tam: 18; color: Paleta.textoSecundario; text: Informes.datos.cabecera ?? "" }
                Mapa {
                    id: mapa
                    y: 96
                    width: 856; height: 200
                    botones: false
                    franja: false
                    numeros: false
                    enabled: false
                    datos: ({ clave: Informes.datos.clave ?? 0, ruta: Informes.datos.ruta ?? [] })
                    encuadrarTambien: Informes.datos.posiciones ?? []
                    centro: Informes.hallazgos.cuenta > 0 ? Informes.hallazgos.fila(0) : {}
                    Casa {
                        objectName: "casaInforme"
                        readonly property var volada: Informes.datos.ruta ?? []
                        visible: volada.length > 0
                        sitio: visible ? mapa.punto(volada[0]) : Qt.point(0, 0)
                        diametro: 24
                        tam: 16
                        border.width: 2
                    }
                    Repeater {
                        model: Informes.hallazgos
                        Rectangle {
                            required property int index
                            required property var model
                            readonly property point sitio: mapa.punto(model)
                            objectName: "puntoInforme_" + (index + 1)
                            x: sitio.x - 7; y: sitio.y - 7
                            width: 14; height: 14; radius: 7
                            color: Paleta.acento
                            border.width: 2
                            border.color: Paleta.fondo
                        }
                    }
                }
            }
            delegate: Item {
                id: fila
                required property var model
                readonly property var fotos: model.fotos ?? []
                width: 856
                height: Math.max(1, fotos.length) * 176
                Column {
                    spacing: 24
                    Repeater {
                        model: fila.fotos.length > 0 ? fila.fotos : [""]
                        Foto { required property var modelData; width: 240; height: 152; archivo: modelData }
                    }
                }
                Texto { x: 264; y: 8; width: 592; elide: Text.ElideRight; fuerte: true; text: fila.model.titulo }
                Texto { x: 264; y: 48; width: 592; wrapMode: Text.WordWrap; tam: 18; color: Paleta.textoSecundario; text: fila.model.detalle }
            }
        }
    }

    // ── Paso 1: el orden ──
    Item {
        visible: !raiz.firmando
        Texto { x: 968; y: 160; tam: 24; fuerte: true; text: "Orden de los hallazgos" }
        Texto { x: 968; y: 216; width: 920; wrapMode: Text.WordWrap; tam: 20; text: Informes.datos.vacio ?? "" }
        ListView {
            x: 968; y: 216
            width: 920; height: 728
            clip: true
            spacing: 16
            boundsBehavior: Flickable.StopAtBounds
            model: Informes.hallazgos
            delegate: Rectangle {
                id: puesto
                required property int index
                required property var model
                width: 920; height: 80
                color: Paleta.fondo
                border.width: 1
                border.color: Paleta.borde
                Texto { x: 24; y: 28; width: 730; elide: Text.ElideRight; fuerte: true; text: (puesto.index + 1) + ". " + puesto.model.titulo }
                Boton {
                    objectName: "subir_" + puesto.index
                    x: 776; y: 12
                    width: 56; height: 56
                    motivo: puesto.model.motivoNoSubir
                    texto: "▲"
                    onPulsado: Informes.subir(puesto.model.id)
                }
                Boton {
                    objectName: "bajar_" + puesto.index
                    x: 848; y: 12
                    width: 56; height: 56
                    motivo: puesto.model.motivoNoBajar
                    texto: "▼"
                    onPulsado: Informes.bajar(puesto.model.id)
                }
            }
        }
        Boton { objectName: "volver"; x: 968; y: 968; texto: "Volver a la revisión"; onPulsado: Navegacion.volver() }
        Boton { objectName: "pasarAFirmar"; x: 1592; y: 968; principal: true; texto: "Pasar a firmar"; onPulsado: raiz.firmando = true }
    }

    // ── Paso 2: la firma y la carpeta ──
    Item {
        visible: raiz.firmando
        Texto { x: 968; y: 128; tam: 18; text: "Firma" }
        Rectangle {
            objectName: "cajaFirma"
            x: 968; y: 160
            width: 920; height: 240
            color: Paleta.fondo
            MarcoDiscontinuo { anchors.fill: parent; linea: Paleta.borde }
            Texto {
                visible: !zona.dibujando && Informes.firmadoTexto === ""
                anchors.centerIn: parent
                color: Paleta.textoSecundario
                text: "Pulse aquí para firmar"
            }
            // Nuevo respecto a las prácticas: Canvas se pinta con órdenes. Aquí une los puntos por donde pasa el ratón.
            Canvas {
                id: lienzo
                anchors.fill: parent
                readonly property var trazos: zona.dibujando ? zona.trazos : Informes.firma
                onTrazosChanged: requestPaint()
                onPaint: {
                    const c = getContext("2d")
                    c.reset()
                    c.lineWidth = 4
                    c.strokeStyle = Paleta.texto
                    for (const trazo of trazos) {
                        c.beginPath()
                        for (const p of trazo)
                            c.lineTo(p.x * width, p.y * height)
                        c.stroke()
                    }
                }
            }
            MouseArea {
                // La firma puede tener varios trazos. Un toque sin mover el ratón la borra.
                id: zona
                property var trazos: []
                property bool dibujando: false
                anchors.fill: parent
                cursorShape: Qt.CrossCursor
                function punto(raton) { return { x: raton.x / width, y: raton.y / height } }
                onPressed: (raton) => { trazos = Informes.firma.concat([[punto(raton)]]); dibujando = true }
                onPositionChanged: (raton) => {
                    const antes = trazos.slice(0, -1)
                    trazos = antes.concat([trazos[trazos.length - 1].concat([punto(raton)])])
                }
                onReleased: {
                    if (trazos[trazos.length - 1].length > 2)
                        Informes.firmar(trazos)
                    else
                        Informes.borrarFirma()
                    dibujando = false
                }
                onCanceled: dibujando = false
            }
            Texto { x: 24; y: 196; tam: 18; color: Paleta.textoSecundario; text: Informes.firmadoTexto }
        }
        Rectangle {
            x: 968; y: 432
            width: 920; height: 64
            color: Paleta.fondo
            border.width: 1
            border.color: Paleta.borde
            Texto { x: 16; y: 20; width: 732; elide: Text.ElideMiddle; text: "Guardar en: " + Informes.destino }
            Boton { objectName: "cambiarCarpeta"; x: 764; y: 8; width: 140; height: 48; tam: 18; texto: "Cambiar"; onPulsado: elegirCarpeta.open() }
        }
        AvisoError { x: 968; y: 512; width: 920; texto: Informes.campoError === "carpeta" ? Informes.error : "" }
        Boton { objectName: "atras"; x: 968; y: 968; texto: "Atrás"; onPulsado: raiz.firmando = false }
        Texto { id: suFalta; x: 1488; y: 928; tam: 18; text: Informes.motivoNoExportar }
        Boton {
            objectName: "exportar"
            x: 1488; y: 968
            width: 400
            principal: true
            motivo: Informes.motivoNoExportar
            falta: suFalta
            texto: "Exportar PDF y JSON"
            onPulsado: raiz.exportado = Informes.exportar()
        }
    }
    FolderDialog {
        id: elegirCarpeta
        title: "Elegir carpeta"
        onAccepted: Informes.elegirCarpeta(selectedFolder)
    }
    Loader {
        anchors.fill: parent
        active: raiz.exportado
        sourceComponent: Dialogo {
            titulo: "Informe exportado"
            alto: 320
            arriba: 388
            onCerrado: Navegacion.ir("inspecciones")
            Texto { x: 32; y: 96; width: 696; elide: Text.ElideMiddle; text: Informes.pdf }
            Texto { x: 32; y: 132; width: 696; elide: Text.ElideMiddle; text: Informes.json }
            Boton { objectName: "cerrarDialogo"; x: 32; y: 216; texto: "Cerrar"; onPulsado: Navegacion.ir("inspecciones") }
            Boton { objectName: "irAlHistorico"; x: 432; y: 216; principal: true; texto: "Ir al histórico"; onPulsado: Navegacion.ir("revisiones") }
        }
    }
}
