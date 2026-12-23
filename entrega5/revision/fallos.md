# Fallos de la aplicación

Los apunta el probador. Solo hay fallos vistos en el programa y que se pueden repetir. Las capturas están en `capturas/`. En las dobles, a la izquierda está el programa y a la derecha el diseño.

## Ronda 1 · 2026-12-23 · Partes 1, 2 y 3
Copia probada: `entregas/parte1`. «Sit.» es una situación del menú «Simular situación».

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 1 | Vuelo, ALM-03 (F07-03a, b) | En vuelo, sit. «Pérdida de enlace». Esperar a que el dron vuelva solo y aterrice (unos 100 s). Sit. «Todo normal». Reconocer. También pasa si el enlace se corta con «Aterrizar ya» en curso | Al volver el enlace se cierra la alarma. En tierra sale «Terminar e ir a Inicio» (F07e3-C) | La alarma no se cierra nunca. Enlace 96 % en rojo, «Sin enlace: 0 s» y «Recuperar el enlace», con el dron en tierra. No sale «Terminar e ir a Inicio». Los mandos y la salida están deshabilitados. El vuelo no se puede terminar. Hay que cerrar el programa, y entonces queda Interrumpido | 01 | Grave | Abierto |
| 2 | Vuelo, ALM-06 y ALM-07 (F07-06f, F07-07f) | Sit. «Salida de la geovalla». Reconocer, «Volver a la ruta», confirmar | Al entrar en la zona se cierra la alarma y no queda ninguna (F07-06f). ALM-07 se cierra al llegar a la ruta (D13) | Al entrar salta otra alarma, «Fuera de la ruta», con el piloto ya volviendo. Dura entre 2 y 10 s. A la vez, abajo pone «de nuevo en la ruta · alarma cerrada», y todavía no ha llegado. Con ALM-07 sola, la alarma y ese texto cambian unos 2 s antes de llegar | 02 | Media | Abierto |
| 3 | Banda (F07) | Sit. «Salida de la geovalla» y reconocer. Sin resolverla, sit. «Pérdida de enlace» | La banda enseña la alarma más importante. La nueva, alta y sin reconocer, tiene que verse | La banda sigue con «Fuera de la zona permitida · RECONOCIDA». «Sin enlace» solo sale en el panel. Entre dos altas gana la más antigua, aunque ya esté reconocida. `[Por confirmar]` el orden entre dos altas | 03 | Media | Abierto |
| 4 | F07-2A | Sit. «Viento fuerte y batería que no alcanza». «Ver 2 alarmas» | En la alarma alta pone «Se reconoce en el panel», sin botón | Hay un botón «Reconocer» que tapa la segunda línea de «La batería no alcanza para volver» | 04 | Media | Abierto |
| 5 | F07-01, 03a, 04a, 06a, F07b | Provocar cualquier alarma alta | Un solo «Reconocer», el del panel. La banda no lleva botón (especificación, apartados 1 y 5) | Hay dos: en la banda y en el panel. Pasa con las cuatro alarmas altas. Con dos alarmas, además, «Ver 2 alarmas» cambia de sitio. Misma causa que el 4 | 05 | Media | Abierto |
| 6 | Lista de alarmas (F07-2C) | Abrir la lista y sit. «Todo normal» | Sin alarmas, vuelve el vídeo. No hay marco con la lista vacía | Se queda «Alarmas activas (0)» en el sitio del vídeo hasta pulsar «Cerrar» | 06 | Media | Abierto |
| 7 | Simular una situación (F07-D9) | Sit. «Viento fuerte y batería que no alcanza». Abrir otra vez el menú | Solo hay una situación a la vez y solo ella lleva ✓ | Salen tres con ✓: la doble, «Viento fuerte» y «La batería no alcanza» | 07 | Media | Abierto |
| 8 | Acceso (F01-U, F01-P) | Elegir rol y no escribir nada | Si falta un campo obligatorio, el botón principal está deshabilitado (Formularios, regla común) | «Continuar» y «Entrar» están activos con el campo vacío. Al pulsar sale «Falta: contraseña» en rojo. Con doble clic en «Continuar», la contraseña aparece ya con ese error. `[Por confirmar]` F01 está dibujado solo con el campo lleno | 09 | Media | Abierto |
| 9 | F07i | «Hover» y esperar 2 s a la foto | En el mapa sale una marca donde se hizo la foto | Sale el aviso «Foto guardada», pero el mapa no tiene la marca | 11 | Media | Abierto |
| 10 | Mandos (F07) | Doble clic en «Hover», con 0,2 s entre los dos | El dron se para | Entre un clic y otro, el botón pasa a «Salir de hover». El segundo clic lo suelta y el dron sigue. `[Por confirmar]` si se quiere proteger | — | Media | Abierto |
| 11 | Mapa (F07) | Volar o provocar ALM-04, 06 o 07 cerca de un waypoint o del borde | Los rótulos se leen | El rótulo «DRN-01» o «Última posición» queda encima de la ruta, de un waypoint o de la geovalla. El rótulo de la geovalla tapa «DRN-01 · hace 14 s» | 08 | Leve | Abierto |
| 12 | F07-06a a F07-06c | Sit. «Salida de la geovalla» | Una línea discontinua une el dron con el punto de la ruta al que volvería | No sale antes de confirmar | 05 | Leve | Abierto |
| 13 | F07-06d | Tras confirmar «Volver a la ruta» | El botón sigue en «Simulando: fuera de la geovalla» mientras el dron está fuera | Pasa a «Simular situación» en cuanto se confirma, con la alarma activa | 12 | Leve | Abierto |
| 14 | ALM-01, paso 1 | Sit. «La batería no alcanza» y no tocar nada hasta el 0 % (unos 5 min) | El panel dice lo que hace el dron | El dron aterriza solo y el panel sigue con «Parando el dron», también en tierra. Al reconocer ya sale «Terminar e ir a Inicio» | 10 | Leve | Abierto |
| 15 | ALM-03 | Los pasos del 1 | «Estado: aterrizado en casa» | Pone «aterrizado aquí», y el dron está en casa (0 m). Pasa si no llega ningún dato durante el regreso | — | Leve | Abierto |
| 16 | Mapa con la lista abierta y sin panel | Los pasos del 6 | Se lee «Geovalla · zona permitida» | La leyenda «Prevista / Volada» tapa ese rótulo | 06 | Leve | Abierto |
| 17 | F07-06cA | ALM-06, «Aterrizar aquí» | «Mire que no haya personas debajo.» en letra normal | Sale en negrita | — | Leve | Abierto |

## Lo que vio el coordinador
| Aviso | Resultado |
|---|---|
| 1. Orden de la telemetría | **No confirmado.** En los marcos dibujados con el plugin actual el orden es Batería, Enlace, Misión y Modo, igual que en el programa. Falta mirar si la página de Figma se cambió a mano |
| 2. «Reconocer» tapa el texto | Confirmado. Fallo 4 |
| 3. Dos botones «Reconocer» | Confirmado en las cuatro alarmas altas. Fallo 5 |
| 4. Rótulo y mapa cortado | El rótulo, confirmado. Fallo 11. El corte, no: en esa captura la prueba del desarrollador había arrastrado, centrado y ampliado el mapa antes. Sin tocar el mapa, la geovalla se ve entera (captura 05) |

## Sin probar
- Ratón y teclado de una persona. Las pulsaciones se mandan con Qt Test, sin pantalla. La aplicación normal se ha abierto 8 s y se ha cerrado sin errores, pero no se ha mirado su ventana.
- F07-06bN (salida no viable) y dos alarmas altas a la vez que no sean ALM-06 y ALM-03. El menú no deja provocarlas juntas.
- ALM-05 y ALM-08 a la vez, o dos medias.
- Zoom con dos dedos.
- El programa abierto mucho rato y dos ventanas a la vez. Van en la prueba completa.
- Sonido de las alarmas: el programa no suena. La especificación de E5 no lo pide. `[Por confirmar]`

## Estado al cortar la sesión (2026-12-23)
- La lógica de `entrega5/app/` ya tiene parte de las correcciones, con pruebas nuevas (98 pasan). El fallo 1 se reprodujo antes con una prueba. Falta que el probador lo compruebe.
- Los archivos QML no han cambiado desde la ronda 1. Los fallos de pantalla siguen ahí. Por eso todos los estados de la tabla siguen en «Abierto».
- La ronda 2 (partes 4 a 7) se empezó y no dejó resultados. Se repite. Los guiones de las dos rondas están en `guiones/`. Algunos usan rutas del ordenador de Kyrylo y hay que cambiarlas.

## Ronda 2 · 2026-12-23 · Partes 4 a 7
Copia probada: `prueba-ronda2` (instantánea del repositorio). Compilada con el Qt 6.4 del sistema y ejecutada con Qt 6.12, sin pantalla. Las pulsaciones van con Qt Test a la ventana real, con guiones (`guiones/r2_*.txt`). Los diálogos de archivos del sistema no se pueden pulsar: se le da al programa el archivo que devolverían. Capturas dobles: a la izquierda el programa y a la derecha el marco dibujado con el simulador del plugin.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 18 | Elegir misión (F03-S, F03-AE) e Inspecciones (F11) | Pulsar «Misión de ejemplo». Filtro «En curso» (la lista queda vacía). Filtro «Todas». En «Inspecciones», lo mismo con «Línea MT tramo 3» y el filtro «Pendiente» | Al cambiar de filtro se quita la fila elegida si ya no está en la lista (especificación, Listas) | Al volver a «Todas» la fila sigue elegida, con «Abrir», y a la vez sale debajo «Pulse una fila para ver lo que puede hacer». Falta la cabecera «Acciones» | r2_18 | Media | Abierto |
| 19 | Nueva misión (F03-N) | Escribir nombre y fecha válidos. Con el cursor en «Fecha», pulsar Intro | Intro hace lo mismo que el botón principal (especificación, Formularios, regla común) | No pasa nada. Se queda en «Nueva misión». En el QML nadie usa la señal `aceptado` de `Campo.qml`, así que pasa en todos los formularios con `Campo` (ver 30) | — | Media | Abierto |
| 20 | Preparar misión (F04-E) | Misión dibujada: 4 waypoints y P1 abajo a la izquierda. «Volver» y abrirla otra vez | Al abrir, el mapa enseña la ruta, la geovalla y los puntos de emergencia | El encuadre deja P1 cortado por el borde de abajo del mapa. Hay que alejar el mapa para verlo | r2_20 | Leve | Abierto |
| 21 | Mapas offline (F05, F05-D, F05-T) | Elegir «Hasta 18» (pone 430 kB), «Descargar» y esperar a «Descarga terminada» | El espacio necesario es el mismo antes, durante y después (F05-D y F05-T, 180 MB en los tres). La barra y el texto de debajo dicen lo mismo | Al terminar pone 280 kB. Con «Hasta 19» pone «Descargando… 37 %» y debajo «336 kB de 1,5 MB», que es el 22 %. En la prueba completa del desarrollador: 480 kB antes y 288 kB al terminar | r2_21 | Media | Abierto |
| 22 | Mapas offline (F05) | Doble clic en «Descargar» | Se descarga la zona. Una segunda pulsación no deshace la primera (como D27) | El segundo clic cae en «Cancelar descarga», que sale en el mismo sitio. La descarga se cancela sin ningún aviso y la pantalla vuelve a estar como al principio | r2_22 | Leve | Abierto |
| 23 | Preparar misión (F04, F04-L) | Abrir una misión sin ruta. Cargar una misión desde un archivo | F04 pone «Pulse en el mapa para poner el primer waypoint». F04-L pone «Ruta cargada: …» bajo «Cargar ruta» | No sale ninguno de los dos textos | r2_23 | Leve | Abierto |
| 24 | Preparar misión y prevuelo (F04, F06) | Dibujar la geovalla y poner P1 fuera de ella. «Comprobación prevuelo» | La geovalla rodea la ruta, la casa y los puntos de aterrizaje (D18). Un punto de emergencia fuera de la zona tendría que avisarse | Se acepta sin aviso. F04 pone «Ruta dentro de la zona» y F06 «Geovalla · Superada». Si una alarma manda aterrizar en P1, el dron sale de la zona permitida. `[Por confirmar]` si se quiere comprobar | r2_22 (P1 bajo la geovalla) | Media | Abierto |
| 25 | Nueva misión (F03-NFX) | Cargar `mision_ejemplo.geojson` y después un archivo con dos rutas | El error se lee entero, debajo de su campo (F03-NFX) | El error ocupa dos líneas y la segunda («una.») queda encima de «6 waypoints · geovalla…». Además desaparece la línea «Archivo: mision_ejemplo.geojson», pero la ruta anterior sigue en el mapa y «Guardar y salir» está activo, así que no se sabe qué archivo se va a guardar. `[Por confirmar]` el README dice que la misión que había no cambia | r2_25 | Leve | Abierto |
| 26 | Todas las listas: F03, F09, F10, F11, F16 | Doble clic en una fila | Doble clic: igual que Intro, hace lo del botón principal (especificación, Listas) | Solo la elige. Probado en Elegir misión, Histórico de vuelos, Inicio de la inspectora, Inspecciones e Histórico de revisiones: ninguna se abre. Intro sí funciona después de pulsar la fila | — | Media | Abierto |
| 27 | Elegir misión (F03-AG) | «Guardar y salir» en Nueva misión. En la lista, con la fila nueva ya elegida, pulsar Intro | Intro abre la fila elegida | No hace nada: la lista no tiene el foco hasta que se pulsa en ella | — | Leve | Abierto |
| 28 | Comprobación prevuelo (F06, F06-C) | Iniciar «Peñaltar». En vuelo: Inicio → «Elegir misión» → abrir «Misión de ejemplo» → descargar su mapa → «Comprobación prevuelo» → «Iniciar misión» → confirmar | Con un vuelo en curso no se puede iniciar otro. Si algo no se puede usar, sale deshabilitado con el motivo (D9) | F06 pone «Todo superado» y deja confirmar. Al confirmar se cierra el diálogo y no pasa nada: no empieza el vuelo y no dice por qué. La lógica lo rechaza, pero la pantalla no lo enseña | r2_28 | Media | Abierto |
| 29 | Nueva inspección (F12) | Escribir «Línea MT tramo 3» (ya existe), sector, ruta y «Guardar». Con otro nombre y la fecha 20-12-2026, «Guardar» | El error sale debajo de su campo y se lee (Formularios, regla común) | No hay hueco para el error. «Ya hay una inspección con ese nombre.» queda encima de la etiqueta «Sector *», y «La fecha ya ha pasado.» encima de «Elementos a revisar» | r2_29 | Media | Abierto |
| 30 | Dar acceso (F11b) y Nueva inspección (F12) | Elegir usuario, escribir la hora y pulsar Intro en ese campo. En F12, con todo relleno y «Guardar» activo, Intro en «Nombre» | Intro hace lo mismo que el botón principal (Formularios, regla común) | No pasa nada en ninguno de los dos. Es la misma causa que el 19 | — | Media | Abierto |
| 31 | Nueva inspección (F12) | Nombre repetido y fecha 32-13-2026. «Guardar» | Salen los dos errores a la vez, como en F03-NX | Solo sale el del nombre. El de la fecha sale después de corregir el nombre. En «Nueva misión» sí salen los dos | r2_29 | Leve | Abierto |
| 32 | Dar acceso (F11b, F11c) | «Dar acceso» en una inspección. Rol «Inspector». Abrir «Usuario» | Se elige de la lista de usuarios con ese rol (Formularios, Dar acceso) | La lista sigue ofreciendo a «Javier», que es piloto. Si se elige Javier y «Siguiente», el resumen pone «Inspector: Elena». Lo que se elige y lo que se concede no coinciden | r2_32 | Media | Abierto |
| 33 | Dar acceso (F11b → F11c → F11d) | Elegir usuario y hacer doble clic en «Siguiente» | Se llega al paso 2 para revisar el acceso antes de concederlo | «Confirmar» está en el mismo sitio que «Siguiente». El segundo clic concede el acceso sin ver el resumen | r2_33 | Media | Abierto |
| 34 | Dar acceso (F11b) | Abrir el desplegable «Usuario» y pulsar Escape | Se cierra la lista y el diálogo sigue con lo escrito | Se cierra el diálogo entero. En los desplegables fuera de un diálogo (Elegir misión, filtro «Dron») Escape no hace nada y la lista queda abierta | — | Leve | Abierto |
| 35 | Revisar inspección (F14c) | Volar «Peñaltar» (fecha prevista 24-12-2026) el 23-12, etiquetar la foto en «Seguir vuelo» y abrir el hallazgo | El pie de la foto dice cuándo se hizo | Pone «Foto de ejemplo · 24-12-2026»: la fecha de la misión, no la de la foto. La base guarda bien el 23-12 (`importada_en`) y la hora (17:52) | r2_35 | Media | Abierto |
| 36 | Hallazgo nuevo (F14n → F14n-G) | Hallazgo nuevo desde una foto con posición. Elemento y prioridad. Doble clic en «Guardar» | Se guarda y se ve en el mapa (F14n-G) | Se guarda una vez, pero el segundo clic cae en «Generar informe», que sale en el mismo sitio, y se abre el informe sin pedirlo | r2_36 | Media | Abierto |
| 37 | Revisar inspección (F14) | Volar «Peñaltar» entero, «Volver a casa» al acabar la ruta y aterrizar. Abrir la inspección como inspectora | La ruta volada es la del vuelo, igual que en F09-V | Falta el último tramo, del waypoint 3 a la casa. En F09-V el mismo vuelo sí vuelve a H. Además el mapa de F14 no enseña la geovalla ni los waypoints, y la línea se ve más grande y movida respecto a la casa. `[Por confirmar]` si F14 tiene que enseñar el vuelo entero | r2_37 | Leve | Abierto |
| 38 | Informe en PDF (F15) | Hallazgo con dos fotos, el último del informe. Exportar | Cada foto va con su hallazgo | La segunda foto pasa sola a la página 2, arriba, sin título ni texto que diga de qué hallazgo es. En el informe de «Línea MT tramo 3» la segunda foto sí queda debajo de su hallazgo, porque cabe en la página | r2_38 | Leve | Abierto |
| 39 | Revisar inspección (F14) | En «Peñaltar», hallazgo nuevo desde una foto cuya posición queda lejos de la ruta volada (39,46 N · 0,35 O). Guardar y volver a abrir la inspección | Todos los puntos del mapa se pueden pulsar (D9, Mapa de F14) | El punto 2 queda fuera del mapa, a la izquierda (x = −47). Pone «Todas (2)», pero solo se ve el 1 y no hay forma de abrir el 2: el mapa de F14 no se mueve ni tiene + y −. Tampoco con el filtro «Media (1)» | r2_39 | Media | Abierto |

### Lo que va bien (comprobado en esta ronda)
- Compila con el Qt 6.4 de la sesión. Dos avisos de C++: `Navegacion.cpp:71` y `:96`, «possibly dangling reference to a temporary». La prueba de interfaz da 10 de 11, con el mismo fallo ya conocido de `salida/registros` (es de la prueba). Sin avisos del QML en los recorridos.
- Nueva misión: «Falta: …» y botón deshabilitado, errores de nombre y fecha juntos, los cuatro errores del GeoJSON (vacío, texto, truncado, `[1,2,3]`, sin ruta, solo un punto, dos rutas, dos geovallas, latitud 200, coordenada de texto, archivo que no existe), imagen falsa y buena, «Guardar y salir» con doble clic guarda una sola vez, ruta sin altitud → «Falta: altitud» en F04.
- Todo sigue al cerrar y abrir el programa con la misma carpeta: misiones, rutas, geovalla, mapa descargado, inspecciones, accesos, hallazgos, fotos e informe.
- Prevuelo: falta el mapa, ruta fuera de la zona, diálogo de confirmar con Escape y doble clic (un solo vuelo).
- Dos ventanas con la misma carpeta: la inspectora sigue el vuelo en directo (posición, hover, modo, alarma con «La atiende el piloto»), etiqueta la foto (doble clic en «Guardar» guarda una vez) y al terminar el vuelo vuelve a «Inspecciones» con «El vuelo ha terminado». Misión e inspección pasan a Completada, o a Interrumpida / En curso si no se acaba la ruta.
- Acceso caducado (F03-C), listas vacías con la base vacía (F03-0, F09-0, F10-0, F11-0, F16-0) y filtros deshabilitados, registro que no se puede borrar, exportar el registro en CSV (deshabilitado sin filas), PDF y JSON del informe con el orden elegido y la firma.

### Puede ser del diseño y no del programa
- F15a dibuja un informe con solo los 4 hallazgos de prioridad alta, ordenados primero. El programa mete los 12 (o 13) en orden de número. No está escrito qué hallazgos entran ni el orden de partida.
- F08-0 y F08-I0 (registro vacío) no pueden salir: al entrar ya se guarda «Sesión iniciada».
- En F14 el mapa no tiene + y − ni se arrastra (ver 39). Con hallazgos lejos de la ruta hace falta.
- «Dar acceso» pone primero «Usuario» y después «Rol», pero la lista de usuarios depende del rol (ver 32).
- Un punto de emergencia fuera de la geovalla (24): ni la especificación ni F06 dicen si se comprueba.
- «Descargar» y «Cancelar descarga», «Siguiente» y «Confirmar», «Guardar» y «Generar informe» están en el mismo sitio (22, 33, 36). D27 solo habla de los mandos.

### Sin probar
- Ratón y teclado de una persona: todo va con Qt Test y sin pantalla. Los diálogos de archivos y carpetas del sistema no se abren: se le da al programa el archivo que devolverían.
- La batería que no alcanza en el prevuelo (F06-X con batería): el dron de demostración siempre sale con la batería llena.
- Arrastrar waypoints, vértices y la zona de F05 más allá de lo que hace la prueba del desarrollador. «Cargar ruta» y plantillas solo como en la prueba completa.
- «Reutilizar ruta» (F09 → F03-NH) solo en la prueba completa del desarrollador, no con un vuelo nuevo.
- Abrir el PDF desde «Histórico de revisiones»: no hay botón para eso en el diseño.
- Lectura a pleno sol y contraste medido de las pantallas 4 a 7: solo mirado a ojo.
- El programa abierto mucho rato.

### Cómo repetir
Los guiones `guiones/r2_*.txt` usan órdenes que la prueba de interfaz del repositorio no tiene (`importar`, `imagen`, `foto`, `carpeta`, `textos`, `pagina`, `sql`, `exec`, `activo`, `doble`, `dosclics`, `salidaLs`) y la variable `SALIDA`. Están en `guiones/r2_herramienta.patch`, que se aplica a una copia de `pruebas_interfaz/tst_interfaz.cpp`. Las rutas son de la sesión de prueba (`/home/claude/r2-trabajo/...`) y hay que cambiarlas. Los de dos ventanas (`r2_p6_dos_*`) se lanzan a la vez con la misma `DATOS`.
