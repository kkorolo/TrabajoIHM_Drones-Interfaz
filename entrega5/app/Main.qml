// Main.qml · la ventana. El diseño mide 1920x1080. Si la pantalla es más pequeña, se encoge entero sin deformarse.
import QtQuick
import Estacion 1.0
import "qml"

Window {
    id: ventana
    width: 1920
    height: 1080
    minimumWidth: 960
    minimumHeight: 540
    visible: true
    title: "Estación de tierra"
    color: Paleta.fondoPantalla

    Item {
        id: lienzo
        width: 1920
        height: 1080
        anchors.centerIn: parent
        scale: Math.min(ventana.width / width, ventana.height / height)

        Barra { visible: Navegacion.pagina !== "acceso" }
        Banda {
            id: banda
            objectName: "banda"
            visible: Navegacion.pagina !== "acceso" && (Sesion.rol === "piloto" || Navegacion.pagina === "seguir")
            y: 88
            soloLectura: Sesion.rol !== "piloto"
            alarma: soloLectura ? Tablero.datos.banda ?? {} : Alarmas.principal
            cuenta: pantalla.item?.listaAbierta ? 0 : Alarmas.cuenta     // con la lista ya abierta, el botón sobra
            onReconocer: Alarmas.reconocer(alarma.codigo)
            onVerAlarmas: {
                Navegacion.ir("vuelo")
                pantalla.item.listaAbierta = true
            }
        }

        // Loader carga la pantalla que diga la lógica y quita la anterior.
        Loader {
            id: pantalla
            objectName: "pantalla"
            anchors.fill: parent
            focus: true
            // «preparar» → PantallaPreparar.qml. Dos páginas comparten archivo con otra.
            readonly property var iguales: ({ ruta: "preparar", seguir: "vuelo" })
            readonly property string pagina: iguales[Navegacion.pagina] ?? Navegacion.pagina
            source: "qml/Pantalla" + pagina.charAt(0).toUpperCase() + pagina.slice(1) + ".qml"
        }
        AvisoMotivo { objectName: "aviso" }
    }
    Binding { target: Aviso; property: "conBanda"; value: banda.visible }
    Component.onCompleted: {
        Toque.lienzo = lienzo
        Aviso.vigilar(ventana, lienzo)
    }
}
