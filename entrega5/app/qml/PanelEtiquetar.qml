// PanelEtiquetar.qml · F13-F. La foto que acaba de hacer el dron, para decir qué es y con qué prioridad.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    property string prioridad
    readonly property var foto: Tablero.foto
    onFotoChanged: {
        elemento.texto = ""
        descripcion.texto = ""
        prioridad = ""
    }

    width: 488
    height: 568
    color: Paleta.fondo
    border.width: 2
    border.color: Paleta.borde

    Texto { x: 24; y: 22; tam: 30; fuerte: true; text: "Etiquetar hallazgo" }
    Rectangle {
        x: 24; y: 68
        width: 440; height: 130
        color: Paleta.relleno
        clip: true
        Image { anchors.fill: parent; fillMode: Image.PreserveAspectCrop; source: raiz.foto.url ?? "" }
        Rectangle {
            y: 100
            width: 440; height: 30
            color: Paleta.fondo
            Texto { x: 8; y: 6; width: 424; elide: Text.ElideRight; tam: 16; text: raiz.foto.pie ?? "" }
        }
    }
    Campo { id: elemento; objectName: "etiquetaElemento"; x: 24; y: 232; width: 440; height: 48; tam: 20; boton: guardar }
    Texto { x: 24; y: 208; tam: 18; color: Paleta.textoSecundario; text: "Elemento *" }
    Campo { id: descripcion; objectName: "etiquetaDescripcion"; x: 24; y: 314; width: 440; height: 48; tam: 20; boton: guardar }
    Texto { x: 24; y: 290; tam: 18; color: Paleta.textoSecundario; text: "Descripción" }
    Texto { x: 24; y: 374; tam: 18; color: Paleta.textoSecundario; text: "Prioridad del hallazgo *" }
    SelectorPrioridad { x: 24; y: 400; elegida: raiz.prioridad; onElegir: (p) => raiz.prioridad = p }
    Falta { id: suFalta; objectName: "falta"; boton: guardar; y: 454; text: guardar.motivo }
    Boton { objectName: "ahoraNo"; x: 24; y: 480; width: 152; height: 64; texto: "Ahora no"; onPulsado: Tablero.saltarFoto() }
    Boton {
        id: guardar
        objectName: "guardarEtiqueta"
        readonly property string suMotivo: Tablero.faltaFoto(elemento.texto, raiz.prioridad)
        x: 192; y: 480
        width: 272; height: 64
        principal: true
        motivo: suMotivo
        falta: suFalta
        lugar: "panel"
        zona: Qt.rect(raiz.x, raiz.y, raiz.width, raiz.height)
        texto: "Guardar"
        onPulsado: Tablero.etiquetarFoto(elemento.texto, descripcion.texto, raiz.prioridad)
    }
}
