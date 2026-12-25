// ListaRecortada.qml · una lista que no deja que sus iconos se salgan al arrastrarla (fallo 90).
// Sin tarjeta gráfica, Qt dibuja los Shape que quedan fuera del recorte. Ahí la lista se pinta antes en una capa,
// que es una imagen con su tamaño, y lo que sobra se corta. Con tarjeta gráfica el recorte ya funciona y no hace falta.
// Nuevo respecto a las prácticas: GraphicsInfo dice con qué se dibuja y layer.enabled pinta el elemento en una imagen.
import QtQuick
import "."

ListView {
    id: raiz
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    layer.enabled: GraphicsInfo.api === GraphicsInfo.Software
    // La capa sin tarjeta gráfica no es transparente: sin este fondo, los huecos entre filas salen negros.
    Rectangle { parent: raiz; z: -1; anchors.fill: parent; color: Paleta.fondo }
}
