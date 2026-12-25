# Estación de tierra · Aplicación de la entrega 5

Toda la lógica está en C++ (`logica/`). El QML solo enseña datos y manda órdenes. La ventana está en `Main.qml` y las pantallas en `qml/`. Los colores salen solo de `qml/Paleta.qml`.

## Compilar, ejecutar y probar
Hace falta Qt 6 con los módulos Quick y Sql. Para que suenen las alarmas hace falta también Qt Multimedia, que se instala con MaintenanceTool. Sin él, el programa compila y funciona, pero sin sonido. No se usa nada fuera de Qt. Probado con Qt 6.12.0 en macOS.

En Qt Creator se abre `EstacionTierra.pro`, `pruebas/pruebas.pro` o `pruebas_interfaz/pruebas_interfaz.pro` y se pulsa Ejecutar. En el terminal, desde esta carpeta:

```
mkdir -p build && cd build
~/Qt/6.12.0/macos/bin/qmake ../EstacionTierra.pro && make
open EstacionTierra.app
```

```
mkdir -p build-pruebas && cd build-pruebas
~/Qt/6.12.0/macos/bin/qmake ../pruebas/pruebas.pro && make
./pruebas
```

```
mkdir -p build-interfaz && cd build-interfaz
~/Qt/6.12.0/macos/bin/qmake ../pruebas_interfaz/pruebas_interfaz.pro && make
QT_QPA_PLATFORM=offscreen ./tst_interfaz.app/Contents/MacOS/tst_interfaz
```

Las carpetas `build*` también se pueden crear fuera del repositorio.

| Opción | Qué hace |
|---|---|
| `--sin-demo` | Apaga el menú «Simulación» |
| `--datos <carpeta>` | Usa otra carpeta de datos. Sirve para probar sin tocar la de siempre |

La base se crea sola la primera vez, en la carpeta de datos de la aplicación. Ahí van también las fotos y los mapas. Los informes y los registros exportados van a `Documentos/EstacionTierra`.

**Usuarios de prueba.** `javier` (piloto), contraseña `piloto-2026`. `elena` (inspectora), contraseña `inspectora-2026`. En «Registrarse» se crean más. En la base solo se guarda el resultado de PBKDF2 con una sal distinta para cada uno.

## Abrir con datos de prueba
Cada carpeta tiene su propia base. Con una carpeta nueva se empieza con los datos de ejemplo.

```
./EstacionTierra.app/Contents/MacOS/EstacionTierra --datos /tmp/prueba
```

Dos ventanas con la misma carpeta comparten los datos. En la primera vuela el piloto y en la segunda lo sigue la inspectora. Para seguirlo, la misión tiene que venir de una inspección con acceso.

## Sacar la captura de una pantalla
La prueba de interfaz abre la aplicación entera y la usa con pulsaciones de verdad. Sin guion pasa todos los recorridos. Con `CAPTURAS` guarda una imagen por pantalla, con el código de su marco (`F07b2.png`).

```
CAPTURAS=/tmp/capturas QT_QPA_PLATFORM=offscreen ./tst_interfaz.app/Contents/MacOS/tst_interfaz
```

Para llegar a una pantalla concreta se escribe un guion, con una orden por línea, y se pasa en `GUION`.

```
entrar piloto
despegar 60
pulsar simular
pulsar situacion_geovalla
pasar 20
leer bandaTexto
captura fuera
```

```
GUION=guion.txt CAPTURAS=/tmp/capturas QT_QPA_PLATFORM=offscreen ./tst_interfaz.app/Contents/MacOS/tst_interfaz
```

| Orden | Qué hace |
|---|---|
| `entrar piloto` o `entrar inspectora` | Pasa las tres pantallas de acceso |
| `pulsar <nombre>` | Pulsa lo que tiene ese `objectName`. Si no hay, el texto que se lee |
| `pulsarEn <nombre> <x> <y>` | Pulsa dentro de un elemento, por ejemplo en `mapaVuelo` |
| `arrastrar <nombre> <x> <y>` | Arrastra esa distancia |
| `escribir <nombre> <texto>` | Cambia el texto de una casilla |
| `tecla <tecla>` | `Return`, `Esc`, `Down`… |
| `despegar <s> [misión]` | Inicia una misión sin pasar por el prevuelo y deja pasar esos segundos |
| `pasar <s>` | Adelanta el tiempo del dron sin esperar |
| `esperar <s>` | Espera de verdad. Sirve con dos ventanas |
| `ventana <ancho> <alto>` | Cambia el tamaño de la ventana |
| `leer <nombre>` | Escribe el texto de ese elemento |
| `nombres` | Escribe el nombre de todo lo que se ve |
| `captura <nombre>` | Guarda la imagen en la carpeta `CAPTURAS` |

Un botón que sale donde se acaba de pulsar otro no acepta la pulsación siguiente hasta que pasan 0,5 s de la estación (D27). En un guion el tiempo solo avanza con `pasar`: entre dos `pulsar` en el mismo sitio que no son un doble clic, se pone `pasar 1`.

El programa devuelve cuántas órdenes han fallado, más los avisos del QML. `DATOS` pone la carpeta de datos. Sin ella se usa una temporal, que se borra al salir. Los diálogos de ficheros del sistema no se pueden pulsar desde el guion.

## Clases
Las que tienen nombre en QML se usan con `import Estacion 1.0`. Las órdenes devuelven `false` si no se pueden hacer y dejan el motivo en `error` y el campo en `campoError`.

| Clase | Qué hace | Qué enseña al QML |
|---|---|---|
| `Sesion` | Entrada en tres pasos, «Registrarse» en otros tres y permisos de cada rol | `paso`, `rol`, `usuario`, `nombre`, `motivoNoCerrar`, `nombreNuevo`, `errores`, `aviso`. `elegirRol`, `comprobarUsuario`, `falta`, `entrar`, `atras`, `cerrar`, `empezarRegistro`, `comprobarDatos`, `crearUsuario`, `corregir` |
| `Misiones` | Lista de misiones del piloto | `lista`, `drones`, `siguiente`. `filtrar`, `falta`, `crear`, `editar` |
| `Inspecciones` | Lista de inspecciones. Cada una crea su misión | `lista`, `pendientes`, `sectores`. `filtrar`, `falta`, `crear`, `editar`, `cambiarEstado` |
| `Accesos` | «Dar acceso» en dos pasos y caducidad | `usuarios`, `resumen`. `elegirRol`, `falta`, `preparar`, `confirmar`, `cancelar` |
| `Planificador` | Ruta, geovalla, puntos de emergencia, plantillas y archivos | `waypoints`, `geovalla`, `puntosEmergencia`, `plantillas`, `longitud`, `duracion`, `consumo`, `tramosFuera`, `falta`, `imagenMapa`. Poner, mover y borrar cada cosa, `nuevaRuta`, `cargarRuta`, `guardar`, `guardarPlantilla`, `crearMision`, `importar`, `exportar`, `ponerImagen` |
| `Prevuelo` | Cinco comprobaciones e inicio confirmado | `comprobaciones`, `fallidas`, `motivoNoIniciar`, `bateriaAlVolver`, `resumen`. `comprobar`, `pedirInicio`, `confirmarInicio`, `cancelar` |
| `Vuelo` | Datos del dron, margen para volver, mandos y trayectoria. Separa la orden enviada del estado confirmado | Telemetría, `modo`, `estado`, `margen`, `mandoHover`, `mandoCasa`, `mandoAterrizar`, `mandoRuta`, `trayectoria`. `pulsarHover`, `volverACasa`, `volverALaRuta`, `pedirAterrizaje`, `confirmarOrden`, `cancelarOrden`, `cambiarCamara`, `terminar` |
| `Alarmas` | Detecta ALM-01 a ALM-08, las ordena por prioridad y las cierra | `lista`, `principal`, `cuenta`, `otras`, `sonido`, `fueraDeZona`, `fueraDeRuta`. `reconocer` |
| `Sonido` | Hace sonar lo que dice `Alarmas::sonido()` hasta «Reconocer». Los tonos son propios (`sonidos/generar.py`) | Nada. Se crea en `main.cpp` |
| `Asistente` | Pasos de las alarmas altas, con la viabilidad de cada salida | `abierto`, `paso`, `titulo`, `lineas`, `opciones`, `elegida`, `motivoNoConfirmar`. `reconocer`, `elegir`, `confirmarOpcion`, `confirmar`, `volver`, `abortar` |
| `Simulacion` | Menú de la demostración. Solo provoca el fallo, no la alarma | `encendida`, `situaciones`. `pulsar`, `todoNormal` |
| `Hallazgos` | Mapa de la revisión, fotos, prioridad y comentario | `lista`, `totales`, `elegido`, `rutaVolada`, `nuevo`. `abrir`, `filtrar`, `elegir`, `cambiarPrioridad`, `guardarComentario`, `importarFoto`, `elegirFotoNueva`, `ponerPosicionNueva`, `guardarNuevo` |
| `Informes` | Orden, firma, PDF y JSON | `datos`, `hallazgos`, `firma`, `carpeta`, `motivoNoExportar`, `pdf`, `json`. `preparar`, `subir`, `bajar`, `firmar`, `borrarFirma`, `elegirCarpeta`, `exportar`, `abrirInforme`, `problema`, `cerrarProblema` |
| `Historicos` | Vuelos y revisiones | `vuelos`, `revisiones`. `filtrarVuelos`, `filtrarRevisiones`, `vuelo`, `trayectoria`, `telemetria`, `alarmas`, `alarma` |
| `Registro` | Eventos. Solo se añade, la base impide cambiarlos | `lista`, `tipos`, `severidades`, `misiones`, `falloGuardado`. `filtrar`, `quitarFiltros`, `exportar` (CSV) |

El resto. Si alguna sale al QML, lo dice:

| Clase o archivo | Qué hace |
|---|---|
| `Estacion` | Crea todas las clases en orden, las conecta y las registra en el QML. La usan `main.cpp` y las pruebas |
| `BaseDatos` | Abre SQLite, crea las tablas y avisa de los cambios con la señal `cambio()`. Las listas se recargan con ella |
| `ListaDatos` | El único `QAbstractListModel`. Cada fila es un mapa con nombre y valor |
| `Gestor` | Base común: base de datos, sesión, permisos y errores |
| `FuenteDron` | Clase abstracta. Es la puerta entre la aplicación y el simulador |
| `FuenteDronDemo` | **Provisional.** Dron de mentira hecho por el grupo |
| `Navegacion` | Qué pantalla se ve y a cuáles se puede ir. Sale al QML |
| `Tablero` | Los datos de «Vuelo» ya escritos, para el piloto y para la inspectora. Sale al QML |
| `Mapas` | Descarga de la zona offline. Sale al QML |
| `MapaVista` | Dibuja el mapa, la geovalla y los caminos. La usa `qml/Mapa.qml` |
| `Aviso` | El recuadro que dice por qué no se puede usar un botón: texto, sitio, 5 s y cuándo se quita. Sale al QML |
| `Rotulos` | Dónde va cada rótulo que se mueve con el mapa, o si no cabe. La usa `qml/Mapa.qml` |
| `Rutas`, `Geo`, `Bateria` | Rutas y GeoJSON, distancias y geovalla, batería para volver |
| `Imagenes` | Comprueba y copia las fotos. Lee la posición y la hora de los JPG |
| `Formato`, `Umbrales`, `DatosEjemplo` | Fechas y números, límites del programa, datos del primer arranque |

## Botones deshabilitados
Un botón deshabilitado dice el motivo al pulsarlo. Para poner uno nuevo:

1. La clase de C++ que decide si se puede da un texto, `motivoNo…`. Vacío quiere decir que se puede. No hay otro dato aparte.
2. En el QML se escribe `motivo: Clase.motivoNo…` en el `Boton`. Eso lo deshabilita y le pone el aviso. No se usa `enabled`, porque un elemento deshabilitado no recibe el ratón.
3. Si no es un `Boton`, se usa `Zona`, que hace lo mismo con cualquier dibujo.
4. Si encima está escrito «Falta: …», se pone con `Falta` y se pasa en `falta`. El aviso lo tapa entero.

`Aviso` calcula el sitio y `qml/AvisoMotivo.qml` lo dibuja. Hay uno en `Main.qml` para toda la aplicación.

## Simulador
El simulador del profesor no está en el repositorio. `FuenteDronDemo` no es ese simulador ni lo imita. Mueve un dron por la ruta para poder probar el programa.

Para cambiarlo se escribe una clase hija de `FuenteDron` que traduzca su interfaz. Después se cambia la línea `FuenteDronDemo fuente` de `main.cpp` y su arranque, `fuente.ponerEnMarcha()`. El resto no se toca. La clase dice en `fallosPosibles()` qué fallos sabe provocar. Los demás salen deshabilitados en el menú.

## Archivo de la misión (GeoJSON)
Ejemplo: `ejemplos/mision_ejemplo.geojson`, con su imagen al lado. El mapa del ejemplo es un dibujo propio.

| Geometría | Qué es |
|---|---|
| `LineString` | La ruta. Una sola. El primer punto es la casa. La tercera coordenada es la altitud en metros. Si no está, se pide en «Preparar misión» |
| `Polygon` | La geovalla. Una como mucho y sin huecos |
| `Point` | Un punto de emergencia. El nombre va en `properties.nombre`. Si falta, se pone P1, P2… |

Las coordenadas van en el orden de GeoJSON: longitud, latitud y altitud. Aparte se puede añadir `mapa`, con `imagen` (JPG o PNG de la misma carpeta) y sus esquinas `norte`, `sur`, `este` y `oeste`. Sin esquinas, la imagen se ajusta a la geovalla.

Si el archivo no vale, el error dice qué le pasa y la misión que había no cambia.

## Valores de ejemplo
Están en `logica/Umbrales.h`. Los marcados `[E3]` salen de la entrega 3. Los marcados `[EJEMPLO]` hay que confirmarlos.

`[Por confirmar]` Batería baja 40 %, viento 10 m/s, altitud 120 m, desviación de la ruta 30 m, 6 satélites y enlace del 50 % en el prevuelo. Autonomía de 22 min y velocidad de 15 m/s del dron de ejemplo. Dato de viento del simulador.

## Lo que falta
- El simulador del profesor.
- La fuente de los mapas offline, `[Por confirmar]`. Hoy se guarda en el disco el terreno de ejemplo, sin Internet.
- Vídeo y fotos desde el dron.
