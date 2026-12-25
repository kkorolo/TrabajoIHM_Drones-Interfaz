// ListaAlarmas.qml · todas las alarmas activas. Primero, las que faltan por reconocer. Ocupa el sitio del vídeo: no tapa mapa ni mandos.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    signal cerrar()
    function cuantas(n) { return n === 1 ? "Hay 1 alarma" : "Hay " + n + " alarmas" }
    width: 488
    height: 568
    color: Paleta.fondo
    border.width: 2
    border.color: Paleta.borde

    Texto { objectName: "tituloAlarmas"; x: 16; y: 20; tam: 30; fuerte: true; text: "Alarmas activas (" + Alarmas.cuenta + ")" }
    ListaRecortada {
        id: tarjetas
        objectName: "tarjetasAlarmas"
        // Cuántas no se ven enteras por debajo. Cada tarjeta ocupa 180 y 16 de separación.
        readonly property int debajo: Math.max(0, count - Math.floor((contentY - originY + height + spacing + 1) / (180 + spacing)))
        // Por encima se cuentan solo las que faltan por reconocer, que van primero en la lista (fallo 89).
        readonly property int encima: Math.min(Alarmas.sinReconocer, Math.ceil((contentY - originY - 1) / (180 + spacing)))
        x: 16; y: 80
        width: 456; height: 392
        spacing: 16
        model: Alarmas.lista
        delegate: Rectangle {
            id: tarjeta
            required property var model
            readonly property var datos: model
            readonly property color tinta: Paleta.sobreAlarma(datos.prioridad)
            width: 456; height: 180
            color: Paleta.panel
            Rectangle {
                width: 456; height: 44
                color: Paleta.deAlarma(tarjeta.datos.prioridad)
                IconoPrioridad { y: -2; prioridad: tarjeta.datos.prioridad; tinta: tarjeta.tinta }
                Texto { x: 48; y: 9; tam: 22; fuerte: true; color: tarjeta.tinta; text: tarjeta.datos.prioridad.toUpperCase() + " · " + tarjeta.datos.hora }
            }
            Texto {
                x: 16; y: 54
                width: 424
                wrapMode: Text.WordWrap
                maximumLineCount: 2
                elide: Text.ElideRight
                tam: 30
                fuerte: true
                text: tarjeta.datos.mensaje
            }
            Texto {
                visible: !tarjeta.datos.puedeReconocer
                x: 16; y: 146
                color: Paleta.textoSecundario
                text: tarjeta.datos.reconocida ? "Reconocida " + tarjeta.datos.horaReconocida : tarjeta.datos.motivo
            }
            Boton {
                objectName: "reconocer_" + tarjeta.datos.codigo
                visible: tarjeta.datos.puedeReconocer
                x: 16; y: 112
                width: 212; height: 56
                principal: true
                tam: 20
                texto: "Reconocer"
                nota: tarjeta.datos.opcional === true ? "opcional" : ""
                asunto: tarjeta.datos.codigo
                onPulsado: Alarmas.reconocer(tarjeta.datos.codigo)
            }
        }
    }
    Boton { objectName: "cerrarAlarmas"; x: 16; y: 488; width: 212; height: 64; texto: "Cerrar"; onPulsado: raiz.cerrar() }
    Texto {
        objectName: "masAlarmas"
        readonly property string arriba: tarjetas.encima > 0 ? raiz.cuantas(tarjetas.encima) + " más arriba" : ""
        visible: text !== ""
        x: 244; y: 488
        width: 228; height: 64
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
        tam: 18
        fuerte: true
        text: tarjetas.debajo <= 0 ? arriba
              : arriba !== "" ? arriba + "\ny " + tarjetas.debajo + " más abajo" : raiz.cuantas(tarjetas.debajo) + " más abajo"
    }
}
