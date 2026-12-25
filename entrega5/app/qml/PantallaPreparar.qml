// PantallaPreparar.qml · F04: el piloto prepara la misión. F04-I: la inspectora dibuja la ruta de su inspección.
// Cada clic en el mapa pone lo que diga la herramienta elegida. Los puntos se arrastran.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property bool esPiloto: Sesion.rol === "piloto"
    property string herramienta: "waypoint"
    property int waypoint: 0                 // el que se está mirando. 0 = ninguno
    property bool altitudMal: false
    property string dialogo                  // "rutas" o "plantilla"
    readonly property var datosWaypoint: waypoint > 0 && waypoint <= Planificador.waypoints.cuenta
                                         && Planificador.mapa ? Planificador.waypoints.fila(waypoint - 1) : {}

    function abrirWaypoint(numero) {
        waypoint = numero
        altitud.texto = Planificador.waypoints.fila(numero - 1).altitud
    }

    Texto {
        x: 32; y: raiz.esPiloto ? 176 : 104
        tam: 32
        fuerte: true
        text: raiz.esPiloto ? "Preparar misión · " + Planificador.nombre : "Ruta de la inspección"
    }

    Mapa {
        objectName: "mapa"
        x: 32; y: raiz.esPiloto ? 232 : 160
        width: 1224; height: 1048 - y
        datos: Planificador.mapa
        centrable: false
        editable: true
        vertices: raiz.herramienta === "geovalla"
        margenArriba: 108
        elegido: raiz.waypoint
        herramientas: barraHerramientas
        tramoFuera: Planificador.tramosFuera !== "" ? "Tramo " + Planificador.tramosFuera + " fuera de la zona" : ""
        onPulsado: (latitud, longitud) => {
            raiz.waypoint = 0
            if (raiz.herramienta === "waypoint")
                Planificador.ponerWaypoint(latitud, longitud)
            else if (raiz.herramienta === "geovalla")
                Planificador.ponerVertice(latitud, longitud)
            else
                Planificador.ponerPuntoEmergencia(latitud, longitud)
        }
        onWaypointPulsado: (numero) => raiz.abrirWaypoint(numero)
        onWaypointMovido: (numero, latitud, longitud) => Planificador.moverWaypoint(numero, latitud, longitud)
        onVerticeMovido: (numero, latitud, longitud) => Planificador.moverVertice(numero, latitud, longitud)
        Row {
            id: barraHerramientas
            x: 16; y: 16
            spacing: 16
            Repeater {
                model: [{ nombre: "waypoint", texto: "Waypoint", ancho: 200 }, { nombre: "geovalla", texto: "Geovalla", ancho: 200 },
                        { nombre: "emergencia", texto: "Punto de emergencia", ancho: 296 }]
                Boton {
                    required property var modelData
                    objectName: "herramienta_" + modelData.nombre
                    width: modelData.ancho; height: 56
                    elegido: raiz.herramienta === modelData.nombre
                    texto: modelData.texto
                    onPulsado: { raiz.herramienta = modelData.nombre; raiz.waypoint = 0 }
                }
            }
        }
    }

    Rectangle {
        x: 1280; y: raiz.esPiloto ? 232 : 160
        width: 608; height: 1048 - y
        color: Paleta.fondo
        border.width: 1
        border.color: Paleta.borde

        // ── La ruta entera ──
        Item {
            anchors.fill: parent
            visible: raiz.waypoint === 0
            Texto { x: 24; y: 24; tam: 24; fuerte: true; text: "Ruta" }
            Boton {
                objectName: "cargarRuta"
                x: 24; y: 68
                width: 272; height: 56
                tam: 20
                texto: "Cargar ruta"
                onPulsado: raiz.dialogo = "rutas"
            }
            Boton {
                objectName: "guardarPlantilla"
                visible: raiz.esPiloto
                x: 312; y: 68
                width: 272; height: 56
                tam: 20
                motivo: Planificador.faltaRuta
                texto: "Guardar como plantilla"
                onPulsado: raiz.dialogo = "plantilla"
            }
            Texto { x: 24; y: 140; width: 560; elide: Text.ElideRight; tam: 18; fuerte: Planificador.hayRuta; text: Planificador.nota }
            Texto { x: 24; y: 180; tam: 24; fuerte: true; text: "Estimación" }
            Dato { x: 24; y: 224; nombre: "Longitud"; valor: Planificador.longitud }
            Dato { x: 24; y: 260; nombre: "Duración"; valor: Planificador.duracion }
            Dato { x: 24; y: 296; nombre: "Consumo"; valor: Planificador.consumo }
            Texto { x: 24; y: 348; tam: 24; fuerte: true; text: "Seguridad" }
            Dato { id: geovalla; x: 24; y: 392; nombre: "Geovalla"; valor: Planificador.geovallaTexto }
            Dato { id: emergencias; x: 24; y: geovalla.y + geovalla.height + 12; nombre: "Puntos de emergencia"; valor: Planificador.emergenciaTexto }
            Texto { id: offline; visible: raiz.esPiloto; x: 24; y: emergencias.y + emergencias.height + 28; tam: 24; fuerte: true; text: "Mapa offline" }
            Texto { visible: raiz.esPiloto; x: 24; y: offline.y + (Planificador.mapaOffline === "" ? 58 : 44); fuerte: true; text: Planificador.mapaTexto }
            Boton {
                objectName: "descargarMapa"
                visible: raiz.esPiloto && Planificador.mapaOffline === ""
                x: 356; y: offline.y + 44
                width: 228; height: 56
                tam: 20
                texto: "Descargar mapa"
                onPulsado: Navegacion.abrirMapaOffline()
            }
            Falta { id: suFalta; objectName: "falta"; boton: seguir; y: parent.height - 120; text: Planificador.falta }
            Boton {
                objectName: "volver"
                x: 24; y: parent.height - 88
                width: 200; height: 64
                tam: raiz.esPiloto ? 22 : 20
                texto: raiz.esPiloto ? "Volver" : "Volver al plan"
                onPulsado: raiz.esPiloto ? Navegacion.volver() : Navegacion.rutaEditada(false)
            }
            Boton {
                id: seguir
                objectName: "seguir"
                x: 240; y: parent.height - 88
                width: 344; height: 64
                principal: true
                motivo: Planificador.falta
                falta: suFalta
                texto: raiz.esPiloto ? "Comprobación prevuelo" : "Guardar ruta"
                onPulsado: raiz.esPiloto ? Navegacion.comprobarPrevuelo() : Navegacion.rutaEditada(true)
            }
        }

        // ── Un waypoint ──
        Item {
            anchors.fill: parent
            visible: raiz.waypoint > 0
            Texto { x: 24; y: 24; tam: 24; fuerte: true; text: "Waypoint " + raiz.waypoint + " de " + Planificador.waypoints.cuenta }
            Dato { x: 24; y: 68; nombre: "Coordenadas"; valor: raiz.datosWaypoint.posicion ?? "" }
            Campo {
                id: altitud
                objectName: "campoAltitud"
                x: 24; y: 156
                width: 560
                nombre: "Altitud (m) *"
                error: raiz.altitudMal ? Planificador.error : ""
                onTextoChanged: raiz.altitudMal = false
                onAceptado: aceptar.intro()
            }
            Texto { visible: altitud.error === ""; x: 24; y: 244; text: "Arrastre el punto en el mapa para moverlo" }
            Boton {
                objectName: "borrarWaypoint"
                x: 24; y: 296
                width: 272; height: 64
                texto: "Borrar waypoint"
                onPulsado: {
                    const numero = raiz.waypoint
                    raiz.waypoint = 0
                    Planificador.borrarWaypoint(numero)
                }
            }
            Boton {
                id: aceptar
                objectName: "aceptarWaypoint"
                x: 312; y: 296
                width: 272; height: 64
                principal: true
                texto: "Aceptar"
                onPulsado: {
                    raiz.altitudMal = !Planificador.cambiarAltitud(raiz.waypoint, altitud.texto)
                    if (!raiz.altitudMal)
                        raiz.waypoint = 0
                }
            }
        }
    }

    Loader {
        anchors.fill: parent
        active: raiz.dialogo === "rutas"
        sourceComponent: DialogoRutas {
            titulo: "Cargar ruta guardada"
            accion: "Cargar"
            vacioTitulo: "Todavía no hay rutas guardadas."
            vacioTexto: raiz.esPiloto ? "Dibuje una en el mapa y pulse «Guardar como plantilla»." : "Dibuje la ruta en el mapa."
            onCerrado: raiz.dialogo = ""
            onUsada: (rutaId) => { Planificador.cargarRuta(rutaId); raiz.dialogo = "" }
        }
    }
    Loader {
        anchors.fill: parent
        active: raiz.dialogo === "plantilla"
        sourceComponent: Dialogo {
            titulo: "Guardar como plantilla"
            alto: 360
            onCerrado: raiz.dialogo = ""
            Component.onCompleted: suNombre.escribir()
            Campo {
                id: suNombre
                objectName: "nombrePlantilla"
                x: 32; y: 128
                width: 696
                nombre: "Nombre de la plantilla *"
                texto: Planificador.nombre
                error: Planificador.campoError === "nombre" ? Planificador.error : ""
                onAceptado: guardar.intro()
            }
            Boton { x: 32; y: 264; width: 212; height: 64; texto: "Cancelar"; onPulsado: raiz.dialogo = "" }
            Boton {
                id: guardar
                objectName: "guardarDialogo"
                x: 516; y: 264
                width: 212; height: 64
                principal: true
                texto: "Guardar"
                onPulsado: if (Planificador.guardarPlantilla(suNombre.texto)) raiz.dialogo = ""
            }
        }
    }
}
