// Dibujo.qml · un icono. «trazo» es el camino copiado del diseño, en formato SVG.
// Nuevo respecto a las prácticas: Shape dibuja líneas y rellenos sin usar imágenes.
import QtQuick
import QtQuick.Shapes
import "."

Shape {
    id: raiz
    property string trazo
    property color linea: "transparent"
    property color relleno: "transparent"
    property real grosor: 3

    preferredRendererType: Shape.CurveRenderer      // bordes suaves
    ShapePath {
        strokeColor: raiz.linea
        strokeWidth: raiz.linea.a > 0 ? raiz.grosor : -1
        fillColor: raiz.relleno
        capStyle: ShapePath.FlatCap
        joinStyle: ShapePath.MiterJoin
        PathSvg { path: raiz.trazo }
    }
}
