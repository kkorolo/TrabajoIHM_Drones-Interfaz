// Motivo.qml · se pone dentro de lo que se puede deshabilitar. Le pasa a Aviso (C++) el motivo y dónde está (fallo 81).
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    property string motivo                   // vacío: se puede usar
    property string lugar                    // "" | "mando" | "panel" | "opcion" | "barra"
    property rect zona                       // de «mando», hasta dónde llega. De «panel» y «opcion», el panel entero
    property Item falta                      // el «Falta: …» que está encima del botón: el aviso lo tapa
    anchors.fill: parent

    onMotivoChanged: Aviso.cambiar(raiz, motivo)
    onVisibleChanged: if (!visible) Aviso.cambiar(raiz, "")

    function decir() {
        const conFalta = falta && falta.visible && falta.text !== ""
        Aviso.mostrar(raiz, motivo, mapToItem(Toque.lienzo, Qt.rect(0, 0, width, height)), lugar, zona,
                      conFalta ? falta.mapToItem(Toque.lienzo, 0, 0).x : -1)
    }
}
