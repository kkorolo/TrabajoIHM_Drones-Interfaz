// PantallaPrevuelo.qml · F06: comprobaciones antes de volar. La lógica dice cuáles se superan y si se puede iniciar.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    Texto { x: 32; y: 184; tam: 32; fuerte: true; text: "Comprobación prevuelo · " + Planificador.nombre }

    Column {
        x: 32; y: 248
        spacing: 16
        Repeater {
            model: Prevuelo.comprobaciones
            Rectangle {
                id: fila
                required property var model
                readonly property bool bien: model.superada === true
                width: 1232; height: 96
                color: Paleta.fondo
                border.width: bien ? 1 : 4
                border.color: bien ? Paleta.borde : Paleta.texto
                Rectangle {
                    // Superada: solo ✓. El círculo relleno quiere decir «elegido» (fallo 80).
                    objectName: fila.bien ? "superada" : "noSuperada"
                    x: 24; y: 28
                    width: 40; height: 40; radius: 20
                    color: fila.bien ? "transparent" : Paleta.fondo
                    border.width: fila.bien ? 0 : 3
                    border.color: Paleta.texto
                    Dibujo {
                        grosor: fila.bien ? 5 : 4
                        linea: fila.bien ? Paleta.acento : Paleta.texto
                        trazo: fila.bien ? "M 11 21 L 18 28 L 30 13" : "M 13 13 L 27 27 M 27 13 L 13 27"
                    }
                }
                Texto { x: 88; y: 18; tam: 24; fuerte: true; text: fila.model.nombre + (fila.bien ? " · Superada" : " · No superada") }
                Texto { x: 88; y: 54; width: 860; elide: Text.ElideRight; text: fila.model.detalle }
                Boton {
                    objectName: "descargarMapa"
                    visible: fila.model.descargar === true
                    x: 976; y: 20
                    width: 232; height: 56
                    tam: 20
                    texto: "Descargar mapa"
                    onPulsado: Navegacion.abrirMapaOffline()
                }
            }
        }
    }
    Rectangle {
        x: 1280; y: 248
        width: 608; height: 544
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde
        Texto { x: 24; y: 24; tam: 30; fuerte: true; text: Prevuelo.titulo }
        Texto { x: 24; y: 96; color: Paleta.textoSecundario; text: "Batería estimada al volver" }
        Texto { x: 24; y: 124; tam: 32; fuerte: true; text: Prevuelo.bateriaTexto }
        Texto { x: 24; y: 192; width: 560; tam: 22; wrapMode: Text.WordWrap; maximumLineCount: 5; text: Prevuelo.consejo }
        Boton {
            objectName: "iniciarMision"
            x: 24; y: 352
            width: 560; height: 64
            principal: true
            motivo: Prevuelo.motivoNoIniciar
            texto: "Iniciar misión"
            onPulsado: Prevuelo.pedirInicio()
        }
        Boton {
            objectName: "volverAEditar"
            x: 24; y: 440
            width: 560; height: 64
            principal: Prevuelo.motivoNoIniciar !== ""
            texto: "Volver a editar la ruta"
            onPulsado: Navegacion.volver()
        }
    }

    // Por qué no ha empezado la misión, debajo del panel: dentro no cabe con el consejo más largo (fallo 64)
    AvisoError { x: 1280; y: 808; width: 608; texto: Prevuelo.error }

    Loader {
        anchors.fill: parent
        active: Prevuelo.resumen.lineaMision !== undefined
        sourceComponent: Dialogo {
            titulo: "¿Iniciar la misión?"
            onCerrado: Prevuelo.cancelar()
            Texto { x: 32; y: 100; width: 696; elide: Text.ElideRight; tam: 24; text: Prevuelo.resumen.lineaMision ?? "" }
            Texto { x: 32; y: 148; tam: 24; text: Prevuelo.resumen.lineaRuta ?? "" }
            Texto { x: 32; y: 196; tam: 24; fuerte: true; text: Prevuelo.resumen.lineaBateria ?? "" }
            Boton { x: 32; y: 304; width: 212; height: 64; texto: "Cancelar"; onPulsado: Prevuelo.cancelar() }
            Boton {
                objectName: "confirmarInicio"
                x: 448; y: 304
                width: 280; height: 64
                principal: true
                texto: "Iniciar misión"
                onPulsado: Prevuelo.confirmarInicio()
            }
        }
    }
}
