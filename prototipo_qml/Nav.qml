// Nav.qml · navegación del prototipo.
// Cada pantalla tiene el código de su marco de Figma (F01, F07b, F14c…).
// Main.qml carga el archivo QML que toca según «pantalla».
// También guarda lo que tiene que seguir igual al cambiar de pantalla: la alarma, el destino y el filtro.
pragma Singleton
import QtQuick

QtObject {
    // Pantalla actual. El prototipo empieza en «Iniciar sesión» del piloto.
    property string pantalla: "F01"

    // Pantallas anteriores, para el botón «Volver» de F00.
    property var historial: []

    // ── Vuelo ─────────────────────────────────────────────
    // Último marco de «Vuelo». Al salir y volver, el vuelo sigue donde estaba.
    // Empieza en F07a2: la alarma de CU1 sale una sola vez por sesión. Después se usa F07a (CU2).
    property string marcoVuelo: "F07a2"
    property bool alarmaActiva: false       // ALM-01 sin resolver
    property string destino: "P2"           // "P1", "P2", "casa" o "aqui"
    property int fase: 0                    // maniobra: 0 regreso, 1 aterrizando, 2 aterrizado
    property bool esperaFoto: false         // CU2: el piloto ha parado el dron para hacer una foto
    property string antesDeConfirmar: "F07a" // adónde vuelve «Cancelar» si no hay alarma
    // Cada vista del vídeo recuerda su cámara, como en Figma. La maniobra empieza con la cámara fija.
    property bool fijaVuelo: false          // sin panel
    property bool fijaPanel: false          // con el panel del asistente
    property bool fijaManiobra: true
    property bool enTierra: false           // el dron ha aterrizado: lo dice la tarjeta de «Inicio»
    property bool vueloConAlarma: false     // el último vuelo acabó con la alarma, para el registro de eventos

    // Datos de ejemplo. P2 (22 %) y P1 (15 %) son los de Figma. La distancia de P1 y las posiciones de P1 y casa son de ejemplo.
    readonly property var destinos: ({
        "P2":   { nombre: "P2",   distancia: "0,6 km", llegada: "22 %", orden: "ir a P2 y aterrizar", posicion: "39,47 N · 0,35 O" },
        "P1":   { nombre: "P1",   distancia: "0,9 km", llegada: "15 %", orden: "ir a P1 y aterrizar", posicion: "39,47 N · 0,33 O" },
        "casa": { nombre: "casa", distancia: "1,4 km", llegada: "26 %", orden: "volver a casa", posicion: "39,46 N · 0,34 O" },
        "aqui": { nombre: "aquí", distancia: "0 km, en la vertical", llegada: "", orden: "aterrizar aquí", posicion: "39,48 N · 0,34 O" }
    })
    readonly property var datosDestino: destinos[destino]
    // Banda de alarmas fuera de «Vuelo»
    readonly property string estadoBanda: !alarmaActiva ? "ninguna" : marcoVuelo === "F07b" ? "activa" : "reconocida"
    // Desde «Aterrizando», el dron ya está en el destino: posición y batería son las de la llegada.
    readonly property bool enDestino: pantalla === "F07e" && fase > 0
    readonly property string posicion: enDestino ? datosDestino.posicion : destinos["aqui"].posicion
    readonly property string bateria: enDestino && destino !== "aqui" ? datosDestino.llegada
                                    : alarmaActiva ? "30 %" : "64 %"

    // ── Revisar inspección ────────────────────────────────
    property string filtro: "todas"         // "todas", "alta", "media" o "baja"
    property bool informeExportado: false   // el histórico de revisiones enseña el archivo

    function ir(codigo) {
        historial.push(pantalla)
        if (codigo === "F07b") { alarmaActiva = true; destino = "P2" }
        if (codigo.indexOf("F07") === 0) { marcoVuelo = codigo; enTierra = false }
        pantalla = codigo
    }

    function atras() {
        if (historial.length > 0)
            pantalla = historial.pop()
    }

    // «Vuelo» en el navegador y «Volver al vuelo» en F02.
    function irAlVuelo() { ir(marcoVuelo) }

    // «Aterrizar ya»: pide confirmar el aterrizaje en la vertical del dron.
    function pedirAterrizarAqui() {
        if (pantalla !== "F07d") antesDeConfirmar = pantalla
        destino = "aqui"
        ir("F07d")
    }

    // Empieza la maniobra hacia «destino». Si es «aquí», no hay fase de regreso.
    function empezarManiobra() {
        fase = destino === "aqui" ? 1 : 0
        ir("F07e")
    }

    // El dron está en el suelo: la alarma se cierra y se vuelve a «Inicio».
    function terminarVuelo() {
        enTierra = true
        vueloConAlarma = alarmaActiva
        alarmaActiva = false
        marcoVuelo = "F07a"
        ir("F02")
    }

    function cerrarSesion() {
        historial = []
        marcoVuelo = "F07a2"
        alarmaActiva = false
        destino = "P2"
        fase = 0
        esperaFoto = false
        enTierra = false
        informeExportado = false
        filtro = "todas"
        fijaVuelo = false
        fijaPanel = false
        fijaManiobra = true
        pantalla = "F01"
    }
}
