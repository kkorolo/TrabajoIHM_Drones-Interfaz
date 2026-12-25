// Umbrales.h · todos los límites del programa en un solo sitio.
// [E3]: el valor sale de la entrega 3.
// [EJEMPLO]: E1–E3 no dan el valor. Hay que confirmarlo con el profesor o con un piloto.
#ifndef UMBRALES_H
#define UMBRALES_H

namespace Umbrales {

// ── Batería y punto de no retorno ──
constexpr double RESERVA_BATERIA = 20.0;     // %   [E3, tabla 4]. Pendiente de respuesta del profesor
constexpr double BATERIA_BAJA = 40.0;        // %   [EJEMPLO] ALM-02
constexpr double VELOCIDAD_MINIMA = 1.0;     // m/s [EJEMPLO] con mucho viento de cara el dron casi no avanza

// ── Enlace y satélites ──
constexpr double SEGUNDOS_DATO_OBSOLETO = 2.0;       // s [E3, tabla 4]
constexpr double SEGUNDOS_REGRESO_SIN_ENLACE = 10.0; // s [E3, tabla 4] protección a bordo
constexpr double ENLACE_MINIMO_PREVUELO = 50.0;      // % [EJEMPLO]
constexpr int SATELITES_MINIMOS = 6;                 //   [EJEMPLO] ALM-04 y prevuelo

// ── Vuelo ──
constexpr double VIENTO_MAXIMO = 10.0;       // m/s [EJEMPLO] ALM-05
constexpr double ALTITUD_MAXIMA = 120.0;     // m   [EJEMPLO] ALM-08. E3 cita el límite legal (UE 2019/947) sin el número
constexpr double DESVIACION_RUTA = 30.0;     // m   [EJEMPLO] ALM-07
constexpr double RADIO_WAYPOINT = 15.0;      // m   [EJEMPLO] distancia para dar un waypoint por hecho
constexpr double SEGUNDOS_CONFIRMAR_ORDEN = 5.0; // s [EJEMPLO] después se avisa de que el dron no contesta
constexpr double SEGUNDOS_DOBLE_PULSACION = 0.5; // s [EJEMPLO] un mando no acepta otra pulsación tan seguida (D27)
constexpr double SEGUNDOS_ENTRE_MUESTRAS = 1.0;  // s [EJEMPLO] trayectoria y telemetría guardadas

constexpr double SEGUNDOS_NOTA = 10.0;       // s [EJEMPLO] cuánto se lee «de nuevo en la ruta»

// ── Alarmas ──
// La condición tiene que faltar este tiempo seguido para cerrar la alarma.
// Así no se abre y se cierra sin parar cuando el valor está justo en el límite.
constexpr double SEGUNDOS_PARA_RESOLVER = 2.0; // s [EJEMPLO]

// ── Accesos ──
constexpr int HORAS_ACCESO = 72;             // h [EJEMPLO] lo que propone «Dar acceso» (F11b)

// ── Archivos ──
constexpr double METROS_MISMO_PUNTO = 10.0;  // m [EJEMPLO] foto de la revisión anterior «en el mismo punto»
constexpr long long BYTES_MAXIMOS_FOTO = 50LL * 1024 * 1024;   // [EJEMPLO]
constexpr long long BYTES_MAXIMOS_GEOJSON = 5LL * 1024 * 1024; // [EJEMPLO]

// ── Usuarios y contraseñas ──
constexpr int LARGO_NOMBRE = 40;             // letras como máximo (fallo 72)
constexpr int LARGO_USUARIO = 20;
constexpr int LARGO_CONTRASENA = 8;          // letras como mínimo (D46)
constexpr int ITERACIONES_PBKDF2 = 600000;   // recomendación de OWASP para PBKDF2 con SHA-256

} // namespace Umbrales

#endif
