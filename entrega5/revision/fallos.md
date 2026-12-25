# Fallos de la aplicación

Los apunta el probador. Solo hay fallos vistos en el programa y que se pueden repetir. Las capturas están en `capturas/`. En las dobles, a la izquierda está el programa y a la derecha el diseño.

## Ronda 1 · 2026-12-23 · Partes 1, 2 y 3
Copia probada: `entregas/parte1`. «Sit.» es una situación del menú «Simular situación».

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 1 | Vuelo, ALM-03 (F07-03a, b) | En vuelo, sit. «Pérdida de enlace». Esperar a que el dron vuelva solo y aterrice (unos 100 s). Sit. «Todo normal». Reconocer. También pasa si el enlace se corta con «Aterrizar ya» en curso | Al volver el enlace se cierra la alarma. En tierra sale «Terminar e ir a Inicio» (F07e3-C) | La alarma no se cierra nunca. Enlace 96 % en rojo, «Sin enlace: 0 s» y «Recuperar el enlace», con el dron en tierra. No sale «Terminar e ir a Inicio». Los mandos y la salida están deshabilitados. El vuelo no se puede terminar. Hay que cerrar el programa, y entonces queda Interrumpido | 01 | Grave | Comprobado (r4_a_41) |
| 2 | Vuelo, ALM-06 y ALM-07 (F07-06f, F07-07f) | Sit. «Salida de la geovalla». Reconocer, «Volver a la ruta», confirmar | Al entrar en la zona se cierra la alarma y no queda ninguna (F07-06f). ALM-07 se cierra al llegar a la ruta (D13) | Al entrar salta otra alarma, «Fuera de la ruta», con el piloto ya volviendo. Dura entre 2 y 10 s. A la vez, abajo pone «de nuevo en la ruta · alarma cerrada», y todavía no ha llegado. Con ALM-07 sola, la alarma y ese texto cambian unos 2 s antes de llegar | 02 | Media | Comprobado (r4_a_geo) |
| 3 | Banda (F07) | Sit. «Salida de la geovalla» y reconocer. Sin resolverla, sit. «Pérdida de enlace» | La banda enseña la alarma más importante. La nueva, alta y sin reconocer, tiene que verse | La banda sigue con «Fuera de la zona permitida · RECONOCIDA». «Sin enlace» solo sale en el panel. Entre dos altas gana la más antigua, aunque ya esté reconocida. `[Por confirmar]` el orden entre dos altas | 03 | Media | Comprobado (r4_a_44) |
| 4 | F07-2A | Sit. «Viento fuerte y batería que no alcanza». «Ver 2 alarmas» | En la alarma alta pone «Se reconoce en el panel», sin botón | Hay un botón «Reconocer» que tapa la segunda línea de «La batería no alcanza para volver» | 04 | Media | Comprobado (r4_g_sit2, F07-2A) |
| 5 | F07-01, 03a, 04a, 06a, F07b | Provocar cualquier alarma alta | Un solo «Reconocer», el del panel. La banda no lleva botón (especificación, apartados 1 y 5) | Hay dos: en la banda y en el panel. Pasa con las cuatro alarmas altas. Con dos alarmas, además, «Ver 2 alarmas» cambia de sitio. Misma causa que el 4 | 05 | Media | Comprobado (r4_g_sit, r4_g_sit2) |
| 6 | Lista de alarmas (F07-2C) | Abrir la lista y sit. «Todo normal» | Sin alarmas, vuelve el vídeo. No hay marco con la lista vacía | Se queda «Alarmas activas (0)» en el sitio del vídeo hasta pulsar «Cerrar» | 06 | Media | Comprobado (r4_k_f04) |
| 7 | Simular una situación (F07-D9) | Sit. «Viento fuerte y batería que no alcanza». Abrir otra vez el menú | Solo hay una situación a la vez y solo ella lleva ✓ | Salen tres con ✓: la doble, «Viento fuerte» y «La batería no alcanza» | 07 | Media | Comprobado (r4_g_sit2, F07-D9) |
| 8 | Acceso (F01-U, F01-P) | Elegir rol y no escribir nada | Si falta un campo obligatorio, el botón principal está deshabilitado (Formularios, regla común) | «Continuar» y «Entrar» están activos con el campo vacío. Al pulsar sale «Falta: contraseña» en rojo. Con doble clic en «Continuar», la contraseña aparece ya con ese error. `[Por confirmar]` F01 está dibujado solo con el campo lleno | 09 | Media | Comprobado (r4_h_acceso) |
| 9 | F07i | «Hover» y esperar 2 s a la foto | En el mapa sale una marca donde se hizo la foto | Sale el aviso «Foto guardada», pero el mapa no tiene la marca | 11 | Media | Comprobado (r4_a_47) |
| 10 | Mandos (F07) | Doble clic en «Hover», con 0,2 s entre los dos | El dron se para | Entre un clic y otro, el botón pasa a «Salir de hover». El segundo clic lo suelta y el dron sigue. `[Por confirmar]` si se quiere proteger | — | Media | Comprobado (r4_a_47) |
| 11 | Mapa (F07) | Volar o provocar ALM-04, 06 o 07 cerca de un waypoint o del borde | Los rótulos se leen | El rótulo «DRN-01» o «Última posición» queda encima de la ruta, de un waypoint o de la geovalla. El rótulo de la geovalla tapa «DRN-01 · hace 14 s» | 08 | Leve | Corregido. Comprobado por el coordinador con `r4_n_enl_geo` y las pruebas (2026-12-23) |
| 12 | F07-06a a F07-06c | Sit. «Salida de la geovalla» | Una línea discontinua une el dron con el punto de la ruta al que volvería | No sale antes de confirmar | 05 | Leve | Comprobado (r4_a_geo) |
| 13 | F07-06d | Tras confirmar «Volver a la ruta» | El botón sigue en «Simulando: fuera de la geovalla» mientras el dron está fuera | Pasa a «Simular situación» en cuanto se confirma, con la alarma activa | 12 | Leve | Corregido. Comprobado por el coordinador con `r4_n_enl_geo` y las pruebas (2026-12-23) |
| 14 | ALM-01, paso 1 | Sit. «La batería no alcanza» y no tocar nada hasta el 0 % (unos 5 min) | El panel dice lo que hace el dron | El dron aterriza solo y el panel sigue con «Parando el dron», también en tierra. Al reconocer ya sale «Terminar e ir a Inicio» | 10 | Leve | Comprobado (r4_k_f14) |
| 15 | ALM-03 | Los pasos del 1 | «Estado: aterrizado en casa» | Pone «aterrizado aquí», y el dron está en casa (0 m). Pasa si no llega ningún dato durante el regreso | — | Leve | Comprobado (r4_a_41) |
| 16 | Mapa con la lista abierta y sin panel | Los pasos del 6 | Se lee «Geovalla · zona permitida» | La leyenda «Prevista / Volada» tapa ese rótulo | 06 | Leve | Comprobado (ronda 3). Con el 46 la lista ya no queda abierta con una sola alarma |
| 17 | F07-06cA | ALM-06, «Aterrizar aquí» | «Mire que no haya personas debajo.» en letra normal | Sale en negrita | — | Leve | Comprobado (r4_k_f17) |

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
| 18 | Elegir misión (F03-S, F03-AE) e Inspecciones (F11) | Pulsar «Misión de ejemplo». Filtro «En curso» (la lista queda vacía). Filtro «Todas». En «Inspecciones», lo mismo con «Línea MT tramo 3» y el filtro «Pendiente» | Al cambiar de filtro se quita la fila elegida si ya no está en la lista (especificación, Listas) | Al volver a «Todas» la fila sigue elegida, con «Abrir», y a la vez sale debajo «Pulse una fila para ver lo que puede hacer». Falta la cabecera «Acciones» | r2_18 | Media | Comprobado (r4_b_p1, r4_c_i1) |
| 19 | Nueva misión (F03-N) | Escribir nombre y fecha válidos. Con el cursor en «Fecha», pulsar Intro | Intro hace lo mismo que el botón principal (especificación, Formularios, regla común) | No pasa nada. Se queda en «Nueva misión». En el QML nadie usa la señal `aceptado` de `Campo.qml`, así que pasa en todos los formularios con `Campo` (ver 30) | — | Media | Comprobado (r4_b_p2) |
| 20 | Preparar misión (F04-E) | Misión dibujada: 4 waypoints y P1 abajo a la izquierda. «Volver» y abrirla otra vez | Al abrir, el mapa enseña la ruta, la geovalla y los puntos de emergencia | El encuadre deja P1 cortado por el borde de abajo del mapa. Hay que alejar el mapa para verlo | r2_20 | Leve | Comprobado (r4_b_p3) |
| 21 | Mapas offline (F05, F05-D, F05-T) | Elegir «Hasta 18» (pone 430 kB), «Descargar» y esperar a «Descarga terminada» | El espacio necesario es el mismo antes, durante y después (F05-D y F05-T, 180 MB en los tres). La barra y el texto de debajo dicen lo mismo | Al terminar pone 280 kB. Con «Hasta 19» pone «Descargando… 37 %» y debajo «336 kB de 1,5 MB», que es el 22 %. En la prueba completa del desarrollador: 480 kB antes y 288 kB al terminar | r2_21 | Media | Comprobado (r4_b_p5, r4_b_p6: 338 kB antes, durante y después) |
| 22 | Mapas offline (F05) | Doble clic en «Descargar» | Se descarga la zona. Una segunda pulsación no deshace la primera (como D27) | El segundo clic cae en «Cancelar descarga», que sale en el mismo sitio. La descarga se cancela sin ningún aviso y la pantalla vuelve a estar como al principio | r2_22 | Leve | Comprobado (r4_b_p5) |
| 23 | Preparar misión (F04, F04-L) | Abrir una misión sin ruta. Cargar una misión desde un archivo | F04 pone «Pulse en el mapa para poner el primer waypoint». F04-L pone «Ruta cargada: …» bajo «Cargar ruta» | No sale ninguno de los dos textos | r2_23 | Leve | Comprobado (r4_b_p2, r4_b_p3) |
| 24 | Preparar misión y prevuelo (F04, F06) | Dibujar la geovalla y poner P1 fuera de ella. «Comprobación prevuelo» | La geovalla rodea la ruta, la casa y los puntos de aterrizaje (D18). Un punto de emergencia fuera de la zona tendría que avisarse | Se acepta sin aviso. F04 pone «Ruta dentro de la zona» y F06 «Geovalla · Superada». Si una alarma manda aterrizar en P1, el dron sale de la zona permitida. `[Por confirmar]` si se quiere comprobar | r2_22 (P1 bajo la geovalla) | Media | Abierto (no se cambia). Sin cambios |
| 25 | Nueva misión (F03-NFX) | Cargar `mision_ejemplo.geojson` y después un archivo con dos rutas | El error se lee entero, debajo de su campo (F03-NFX) | El error ocupa dos líneas y la segunda («una.») queda encima de «6 waypoints · geovalla…». Además desaparece la línea «Archivo: mision_ejemplo.geojson», pero la ruta anterior sigue en el mapa y «Guardar y salir» está activo, así que no se sabe qué archivo se va a guardar. `[Por confirmar]` el README dice que la misión que había no cambia | r2_25 | Leve | Comprobado (r4_b_p2) |
| 26 | Todas las listas: F03, F09, F10, F11, F16 | Doble clic en una fila | Doble clic: igual que Intro, hace lo del botón principal (especificación, Listas) | Solo la elige. Probado en Elegir misión, Histórico de vuelos, Inicio de la inspectora, Inspecciones e Histórico de revisiones: ninguna se abre. Intro sí funciona después de pulsar la fila | — | Media | Abierto (no se cambia). Sin cambios (r4_d_p3) |
| 27 | Elegir misión (F03-AG) | «Guardar y salir» en Nueva misión. En la lista, con la fila nueva ya elegida, pulsar Intro | Intro abre la fila elegida | No hace nada: la lista no tiene el foco hasta que se pulsa en ella | — | Leve | Comprobado (r4_b_p3) |
| 28 | Comprobación prevuelo (F06, F06-C) | Iniciar «Peñaltar». En vuelo: Inicio → «Elegir misión» → abrir «Misión de ejemplo» → descargar su mapa → «Comprobación prevuelo» → «Iniciar misión» → confirmar | Con un vuelo en curso no se puede iniciar otro. Si algo no se puede usar, sale deshabilitado con el motivo (D9) | F06 pone «Todo superado» y deja confirmar. Al confirmar se cierra el diálogo y no pasa nada: no empieza el vuelo y no dice por qué. La lógica lo rechaza, pero la pantalla no lo enseña | r2_28 | Media | Comprobado (r4_b_p8) |
| 29 | Nueva inspección (F12) | Escribir «Línea MT tramo 3» (ya existe), sector, ruta y «Guardar». Con otro nombre y la fecha 20-12-2026, «Guardar» | El error sale debajo de su campo y se lee (Formularios, regla común) | No hay hueco para el error. «Ya hay una inspección con ese nombre.» queda encima de la etiqueta «Sector *», y «La fecha ya ha pasado.» encima de «Elementos a revisar» | r2_29 | Media | Comprobado (r4_c_i2) |
| 30 | Dar acceso (F11b) y Nueva inspección (F12) | Elegir usuario, escribir la hora y pulsar Intro en ese campo. En F12, con todo relleno y «Guardar» activo, Intro en «Nombre» | Intro hace lo mismo que el botón principal (Formularios, regla común) | No pasa nada en ninguno de los dos. Es la misma causa que el 19 | — | Media | Comprobado (r4_c_i2, r4_c_i3) |
| 31 | Nueva inspección (F12) | Nombre repetido y fecha 32-13-2026. «Guardar» | Salen los dos errores a la vez, como en F03-NX | Solo sale el del nombre. El de la fecha sale después de corregir el nombre. En «Nueva misión» sí salen los dos | r2_29 | Leve | Comprobado (r4_c_i2) |
| 32 | Dar acceso (F11b, F11c) | «Dar acceso» en una inspección. Rol «Inspector». Abrir «Usuario» | Se elige de la lista de usuarios con ese rol (Formularios, Dar acceso) | La lista sigue ofreciendo a «Javier», que es piloto. Si se elige Javier y «Siguiente», el resumen pone «Inspector: Elena». Lo que se elige y lo que se concede no coinciden | r2_32 | Media | Comprobado (r4_c_i3) |
| 33 | Dar acceso (F11b → F11c → F11d) | Elegir usuario y hacer doble clic en «Siguiente» | Se llega al paso 2 para revisar el acceso antes de concederlo | «Confirmar» está en el mismo sitio que «Siguiente». El segundo clic concede el acceso sin ver el resumen | r2_33 | Media | Comprobado (r4_c_i3) |
| 34 | Dar acceso (F11b) | Abrir el desplegable «Usuario» y pulsar Escape | Se cierra la lista y el diálogo sigue con lo escrito | Se cierra el diálogo entero. En los desplegables fuera de un diálogo (Elegir misión, filtro «Dron») Escape no hace nada y la lista queda abierta | — | Leve | Comprobado (r4_b_p1, r4_c_i3) |
| 35 | Revisar inspección (F14c) | Volar «Peñaltar» (fecha prevista 24-12-2026) el 23-12, etiquetar la foto en «Seguir vuelo» y abrir el hallazgo | El pie de la foto dice cuándo se hizo | Pone «Foto de ejemplo · 24-12-2026»: la fecha de la misión, no la de la foto. La base guarda bien el 23-12 (`importada_en`) y la hora (17:52) | r2_35 | Media | Comprobado (r4_e_h2) |
| 36 | Hallazgo nuevo (F14n → F14n-G) | Hallazgo nuevo desde una foto con posición. Elemento y prioridad. Doble clic en «Guardar» | Se guarda y se ve en el mapa (F14n-G) | Se guarda una vez, pero el segundo clic cae en «Generar informe», que sale en el mismo sitio, y se abre el informe sin pedirlo | r2_36 | Media | Comprobado (r4_e_h3) |
| 37 | Revisar inspección (F14) | Volar «Peñaltar» entero, «Volver a casa» al acabar la ruta y aterrizar. Abrir la inspección como inspectora | La ruta volada es la del vuelo, igual que en F09-V | Falta el último tramo, del waypoint 3 a la casa. En F09-V el mismo vuelo sí vuelve a H. Además el mapa de F14 no enseña la geovalla ni los waypoints, y la línea se ve más grande y movida respecto a la casa. `[Por confirmar]` si F14 tiene que enseñar el vuelo entero | r2_37 | Leve | Comprobado (r4_e_h1) |
| 38 | Informe en PDF (F15) | Hallazgo con dos fotos, el último del informe. Exportar | Cada foto va con su hallazgo | La segunda foto pasa sola a la página 2, arriba, sin título ni texto que diga de qué hallazgo es. En el informe de «Línea MT tramo 3» la segunda foto sí queda debajo de su hallazgo, porque cabe en la página | r2_38 | Leve | Comprobado (r4_e_h4, r4_38) |
| 39 | Revisar inspección (F14) | En «Peñaltar», hallazgo nuevo desde una foto cuya posición queda lejos de la ruta volada (39,46 N · 0,35 O). Guardar y volver a abrir la inspección | Todos los puntos del mapa se pueden pulsar (D9, Mapa de F14) | El punto 2 queda fuera del mapa, a la izquierda (x = −47). Pone «Todas (2)», pero solo se ve el 1 y no hay forma de abrir el 2: el mapa de F14 no se mueve ni tiene + y −. Tampoco con el filtro «Media (1)» | r2_39 | Media | Comprobado (r4_e_h3). Ver 50 y 52 |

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

## Ronda 3 · 2026-12-23 · Comprobación de las partes 1 a 3
Detalle, cómo se comprobó cada fallo 1 a 17 y lo que no se probó: `comprobacion_partes_1a3.md` (allí se llaman N1 a N9). Resultado: corregidos y comprobados 1–10, 12 y 14–17. Siguen abiertos el 11 (el rótulo DRN-01 tapa ahora el de la geovalla) y el 13.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 40 | Vuelo, ALM-06 (F07-06a, b) | Sit. «Salida de la geovalla». Esperar ALM-06 (dron en hover fuera). Sin elegir salida, sit. «Viento fuerte» o «Pérdida de enlace» (`r3_f16b`, `r3_inicio`) | El dron sigue en hover hasta que el piloto elige la salida (D12). El menú solo provoca el fallo (D8) | El dron sale solo del hover y vuelve a la ruta. Pone «Orden enviada: hover automático · Estado: volviendo a la ruta», sin orden de nadie. ALM-06 se cierra sin que el piloto elija nada, también sin reconocer. Con el enlace, el panel pide «Enlace recuperado · Elija qué hacer» con el dron ya volviendo. Misma causa que el 13: quitar la situación mueve el dron | r3_N_dron_vuelve_solo, r3_N_alm06_tras_alm03 | Media | Comprobado (r4_a_40). Ver 49 |
| 41 | Vuelo, ALM-03 (F07-03c) | Pasos del fallo 1 | Al volver el enlace, el tramo sin datos va en línea discontinua (especificación, Movimiento del dron) | El tramo del waypoint 4 a la casa, volado sin enlace, sale en línea continua y gruesa, como lo volado | r3_N_tramo_sin_enlace | Leve | Comprobado (r4_a_41) |
| 42 | Vuelo (F07-06a) | Sit. «Salida de la geovalla» (`r3_f02`) | La situación lleva a F07-06a (especificación, Diálogo «Simular una situación») | Durante unos 13 s sale antes ALM-07 «Fuera de la ruta» (baja). Después salta ALM-06 y ALM-07 desaparece. `[Por confirmar]` si se quiere así | — | Leve | Abierto (no se cambia). Sin cambios: ALM-07 unos 13 s antes de ALM-06 |
| 43 | Vuelo, ALM-06 (F07-06a a d) | Sit. «Salida de la geovalla» | El dron y su trayectoria se ven fuera del borde rojo (especificación, Mapa y geovalla. F07-06a) | El dron para casi encima del borde, justo donde está el rótulo rojo. La trayectoria llega al borde y vuelve: no se ve ningún tramo fuera de la zona | r3_12, r3_16 | Leve | Abierto (no se cambia). Cambia un poco: ahora se ve un tramo corto de la trayectoria fuera del borde, pero el dron sigue sobre el rótulo (ver 11) |
| 44 | Banda y panel (F07) | `r3_f03`: ALM-06 reconocida, después «Pérdida de enlace» y reconocer ALM-03 | Banda y panel hablan de la misma alarma | Con las dos reconocidas, la banda vuelve a «Fuera de la zona permitida» (la más antigua) y el panel sigue con «Sin enlace · Paso 2 de 3». `[Por confirmar]` el orden entre dos altas reconocidas | — | Leve | Comprobado (r4_a_44) |
| 45 | Vuelo, fin de ruta (D29) | Volar la misión de ejemplo hasta el final de la ruta (`r3_f09`) | Se entiende por qué el dron se ha parado | Solo sale «Dron parado en hover». Abajo sigue la última orden del piloto, «Orden enviada: pasar a manual», y «Estado: en vuelo estacionario». Nada dice que la ruta ha terminado. `[Por confirmar]` texto, no hay marco | r3_D29 | Leve | Abierto (no se cambia). Sin cambios |
| 46 | Lista de alarmas con una media | `r3_f16b`: ALM-06 y ALM-05 con la lista abierta. Se cierra ALM-06 | Un solo «Reconocer» por alarma (especificación, Decisiones). La lista sale con dos alarmas o más | Queda «Alarmas activas (1)» abierta, y ALM-05 lleva «Reconocer» en la banda y en la lista. `[Por confirmar]` no hay marco | r3_N_dron_vuelve_solo | Leve | Comprobado (r4_a_46) |
| 47 | F07i | «Hover» y esperar la foto | La marca de la foto se ve al lado del dron (F07i) | La marca está debajo del símbolo del dron. Mientras sigue en hover casi no se ve. Se ve bien cuando el dron se va | r3_09 | Leve | Comprobado (r4_a_47) |
| 48 | Vuelo, simulación | Sit. «Batería baja» (39 %) y después otra situación. O la doble (24 %) y «Todo normal» | La telemetría sale del movimiento (D11) | La batería vuelve de golpe al valor de antes: 39 % → 91 %, 24 % → 95 %. `[Por confirmar]` si se acepta en la demostración | — | Leve | Abierto (no se cambia). Sin cambios: 20 % → 95 % tras «Todo normal» (r4_g_sit) |

## Ronda 4 · 2026-12-23 · Prueba completa
Copia probada: `prueba-final` (instantánea, sin .git). Compilada desde cero con el Qt 6.4 del sistema y ejecutada con Qt 6.12, sin pantalla. Pulsaciones con Qt Test sobre la ventana real, con guiones (`guiones/r4_*.txt`) y una copia de la herramienta de guiones con órdenes de más (las de `r2_herramienta.patch` y de la ronda 3, más `rectTexto`, `memoria` y `cronometro`). Está fuera del repositorio, en `/home/claude/r4-herramienta/tst_r4.cpp`. Los diálogos de archivos del sistema no se pueden pulsar: se le da a la pantalla el archivo que devolverían. Capturas dobles: a la izquierda el programa y a la derecha el marco del simulador del plugin.

Resultado de las correcciones: de las 27 que dice el desarrollador (11, 13, 18–23, 25, 27–41, 44, 46 y 47) están bien 25. Siguen abiertos el 11 y el 13. Los que no se cambian a propósito (24, 26, 42, 45, 48) siguen igual. El 43 cambia un poco.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 49 | Vuelo, ALM-06 con ALM-03 (F07-06a, F07-03c) | `r4_n_enl_geo`. Sit. «Salida de la geovalla» y esperar ALM-06 sin reconocerla (dron en hover fuera). Sit. «Pérdida de enlace» 10 s. Sit. «Todo normal». En el panel, «Continuar el vuelo» | Banda y panel hablan de la misma alarma (44). El dron sigue en hover fuera de la zona hasta que el piloto elige la salida de ALM-06 (D12). El panel dice lo que hace el dron | La banda dice «Fuera de la zona permitida» y el panel enseña el paso 3 de ALM-03, que ya está cerrada: «Enlace recuperado · Elija qué hacer», con «Volver a casa», «Continuar el vuelo» y «Aterrizar aquí» (no hay «Volver a la ruta»). Al pulsar «Continuar el vuelo» el dron pasa a MANUAL y sale del hover a 6 m/s, fuera de la zona. El panel vuelve a «Paso 1 de 3 · Parando el dron · Reconocer» con el dron volando. El botón pasa a «Simular situación» con el dron fuera. ALM-06 se cierra sola al entrar en la zona sin que se haya reconocido | r4_49 | Media | Corregido. Comprobado por el coordinador con `r4_n_enl_geo` y las pruebas (2026-12-23) |
| 50 | Hallazgo nuevo (F14n) | `r4_e_h3`. En «Peñaltar», hallazgo nuevo desde una foto con posición lejos de la ruta (39,455 N · 0,362 O) | La marca del hallazgo nuevo se ve en el mapa antes de guardar, para comprobar la posición («Para cambiarla, pulse en el mapa») | La marca queda fuera del mapa (x = −1453, y = 1684) y no se ve. El mapa de F14 no se mueve. Al guardar sí se encuadra (39 corregido) | r4_50 | Leve | Comprobado, también con distancias grandes (r5_50a, r5_50b, r5_50c) |
| 51 | Usar plantilla (F03-N) y Vincular ruta (F12) | `r4_f_vacia1` y `r4_f_vacia2`. Base sin datos (se borran los de ejemplo). «Nueva misión» → «Usar plantilla». En F12, «Vincular ruta» | Lista vacía: el texto dice qué hacer (especificación, Listas: vale también para los diálogos de rutas) | El diálogo sale vacío con «Pulse una ruta para elegirla» y no hay ninguna. `[Por confirmar]` solo pasa sin los datos de ejemplo | r4_51 | Leve | Comprobado (r5_51b, r5_51c) |
| 52 | Informe, vista previa (F15a, F15b) | `r4_e_h5`. Informe de «Peñaltar» con el hallazgo 2 lejos de la ruta (el de 50) | Cada hallazgo se ve en el mapa del informe, como en el PDF | El punto 2 queda debajo del mapa de la vista previa (y = 532, el mapa acaba en y ≈ 470) y no se ve. En el PDF sí sale | r4_52 | Leve | Comprobado, también a 15 km (r5_52, r5_52b) |
| 53 | Vuelo, ALM-03 paso 3 (F07-03c) | `r4_g_enlace`. 20 s sin enlace (el dron vuelve solo), «Todo normal» | Como F07-03c: «Vídeo · Cámara de grabación» | Pone «Vídeo · Cámara fija»: el programa cambia de cámara solo al volver a casa. El resto es igual que el marco. `[Por confirmar]` si el cambio de cámara es a propósito | r4_53 | Leve | Programa comprobado (r5_53a, r5_53b, r5_53c). Falta corregir el marco F07-03c en Figma |

Sin fallos graves nuevos.

### Lo que va bien
- **Compila** desde cero sin errores (aplicación, pruebas de lógica, pruebas de interfaz y la herramienta). Avisos de C++: los mismos dos `-Wdangling-reference` de `Navegacion.cpp:71` y `:96`. **Pruebas de lógica: 111 de 111. Pruebas de interfaz: 27 de 27.** `tst_interfaz.cpp` ya usa `Q_ARG(QVariant, ...)` y compila con Qt 6.4. Ningún aviso de QML en ninguno de los guiones.
- **Base de ejemplo y base vacía.** Listas vacías del piloto y de la inspectora (F03-0, F09-0, F10-0, F11-0, F16-0) con su texto y los filtros deshabilitados.
- **Acceso:** rol, usuario que no existe, usuario del otro rol, contraseña mala, Atrás, Intro, botón deshabilitado con «Falta: …». Cada intento queda en el registro.
- **Los cuatro casos de uso de principio a fin y seguidos en la misma carpeta** (`r4_b_*`, `r4_c_*`, `r4_d_*`, `r4_e_*`): misión desde archivo y dibujada, mapa offline, prevuelo, vuelo con doble clic en «Iniciar misión» (un solo vuelo), inspección con errores, dar acceso, el piloto la ve y la vuela por la interfaz, vuelo interrumpido y repetido hasta Completada, histórico de vuelos, hallazgos, foto añadida, comentario, informe con orden, firma, carpeta mala y doble clic en «Exportar» (un PDF y un JSON), histórico de revisiones con el PDF, registro con filtros y exportar en CSV.
- **Todas las situaciones de «Simular situación»** llevan a su marco y se parecen mucho a él: F07-01, 02, 03a, 03b, 03c, 04a, 05, 06a, 07, 08, F07b, F07-2A y F07-D9 (`r4_g_sit`, `r4_g_sit2`, `r4_g_enlace`, `r4_a_geo`). Las que piden vuelo manual salen deshabilitadas con el motivo cuando el dron está en hover.
- **Cerrar y abrir:** cada guion es un programa nuevo sobre la misma carpeta y todo sigue (misiones, accesos, vuelos, hallazgos, fotos, informe, registro). Tras matar la aplicación (`timeout`) queda `estacion.lock`, pero la siguiente apertura vuela con normalidad.
- **Dos ventanas con la misma carpeta** (`r4_d_dos_piloto` y `r4_d_dos_inspectora`, en tiempo real): la inspectora sigue el vuelo, etiqueta la foto (doble clic en «Guardar» guarda una vez), ve la alarma de viento con «La atiende el piloto» y al terminar vuelve a «Inspecciones» con «El vuelo ha terminado».
- **Mucho rato:** 8 vuelos seguidos en el mismo programa (unos 68 min de tiempo del dron, acelerado) con viento, enlace, la doble, «Ver 2 alarmas» y vuelta a casa (`r4_i_largo`). Sin cierres ni avisos. Memoria estable entre 84 y 87 MB desde el segundo vuelo. 60 s de dron tardan lo mismo al principio y al final (0,6–0,7 s). La aplicación normal (`EstacionTierra --datos`) ha estado abierta 90 s sin errores.
- **Mapa de vuelo:** rueda, arrastrar y «Centrar mapa» (`r4_j_varios`).

### Sin probar
- Ratón y teclado de una persona, y la ventana en una pantalla de verdad: todo va con Qt Test y sin pantalla. No hay herramientas de control del ordenador en esta sesión. Ese recorrido lo tiene que hacer el coordinador.
- Los diálogos de archivos del sistema («Cargar archivo», «Añadir imagen», «Nuevo hallazgo desde foto», «Añadir foto», «Cambiar» carpeta): no se pueden pulsar. Se da el archivo directamente. Con el diálogo abierto el guion no puede seguir.
- Sonido real: no hay altavoces («QSoundEffect: playback of this format is not supported»).
- La hora de la foto: las fotos de prueba solo tienen `DateTime` y no `DateTimeOriginal`, así que el hallazgo toma la hora de ahora. Con una foto de cámara de verdad no se ha probado.
- El programa abierto horas en tiempo real: solo acelerado. La duración del vuelo en F09-V sale «0 min» porque se mide con el reloj del equipo y el dron va acelerado.
- F07-06bN, dos alarmas medias a la vez y la batería que no alcanza en el prevuelo: el dron de demostración no deja provocarlas.
- Zoom con dos dedos y lectura a pleno sol (solo mirado a ojo).
- El marco se compara con el simulador del plugin, no con la página real de Figma.

## Ronda 5 · 2026-12-25 · Correcciones 50 a 53 y repaso
Copia probada: instantánea de `entrega5/app` con los cambios sin commit, compilada desde cero en una carpeta temporal con Qt 6.12, sin pantalla. Pulsaciones con Qt Test sobre la ventana real, con guiones (`guiones/r5_*.txt`) y una copia de la herramienta con órdenes de más (`guiones/r5_herramienta.patch`). Para saber si un fallo es nuevo se ha compilado también la versión del último commit (`2d41604`).

Resultado: 50, 51 y 52 corregidos, y 53 cumple la regla «Cámara». Con distancias grandes el 50 y el 52 vuelven a salir (54). El 54 empeora algo que antes funcionaba. Un fallo grave, el 56, que no viene de estos cambios.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 54 | Hallazgo nuevo, Revisar inspección e Informe (F14n, F14, F15a) | `r5_54`, `r5_50c`. «Línea MT tramo 3», hallazgo nuevo desde una foto hecha en Madrid (40,42 N · 3,70 O). Pulsar en el mapa para corregir la posición. Guardar | Se ven la marca nueva y los hallazgos (50), se corrige pulsando en el mapa («Para cambiarla, pulse en el mapa») y todos los puntos se pueden pulsar (39, D9) | El mapa se queda vacío: ni marca, ni ruta, ni hallazgos. Al pulsar, la marca va a 39,92 N · 2,08 O, a unos 155 km de la ruta. Guardado, los 13 hallazgos quedan fuera del mapa, también al volver a abrir y en la vista previa. No hay forma de borrar el hallazgo ni de cambiar su posición. Antes de este cambio el mapa seguía en la ruta y la corrección sí funcionaba (39,46 N · 0,34 O). El mapa no baja de 20 m por píxel: en F14 caben unos 15 km y en la vista previa, unos 3 km de norte a sur | r5_54_foto_otra_ciudad | Media | Comprobado (r5_54, r5_50b, r5_50c, r5_52b) |
| 55 | Vuelo, ALM-03 paso 3 (F07-03c) | `r5_55`. Sin enlace 2 s, «Todo normal» y, sin tocar el panel, mando «Volver a casa» | El panel dice lo que hace el dron. Con la orden del piloto sale «Maniobra en curso», como sin la alarma | El panel sigue en «Enlace recuperado · El dron está volviendo solo a casa. Elija qué hacer», con «Seguir volviendo a casa». Abajo pone «Orden enviada: volver a casa». El dron no vuelve solo: lo ha mandado el piloto. Ya pasaba antes | r5_55_enlace_recuperado | Leve | Comprobado (r5_55) |
| 56 | Vuelo, ALM-04 encima de otra alta (F07-04a) | `r5_56`, `r5_56b`, `r5_56c`, `r5_56d_*`, `r5_56e`. Sit. «La batería no alcanza» o «Salida de la geovalla». «Reconocer» (paso 2). Sit. «Pérdida de GPS» | La alarma nueva se puede reconocer y el sonido para (D28). La banda y el panel enseñan la misma alarma (D35) | La banda dice «Sin posición GPS» sin reconocer y el panel sigue en el paso 2 de la otra, sin «Reconocer». En «Ver 2 alarmas» pone «Se reconoce en el panel». No hay ningún sitio donde reconocerla. Con la geovalla, el botón sale después de confirmar «Aterrizar aquí». Si no se ha reconocido la primera, el «Reconocer» del panel reconoce la primera y no la que enseña la banda. Pasa lo mismo con «La batería no alcanza» encima de la geovalla. Ya pasaba antes | r5_56_gps_sin_reconocer | Grave | Comprobado (r5_56*, r5b_56_aqui, r5b_56_ruta, r5b_57_mando, r5_cruces). Ver 63 |
| 57 | Vuelo, ALM-03 con otra situación | `r5_57`, `r5_57b`. Sit. «Pérdida de enlace» más de 10 s (el dron ya vuelve solo). Sit. «Fuera de la ruta» o «Salida de la geovalla» | El dron vuelve a casa y aterriza en casa. El menú solo provoca el fallo (D8). Las situaciones que piden vuelo manual salen deshabilitadas | Las dos salen disponibles, porque el modo que se ve es el último recibido. El dron deja el regreso y aterriza donde está, junto al waypoint 4 o fuera de la geovalla, sin ninguna orden. Pone «El dron vuelve solo por la protección a bordo» y «Estado: aterrizando aquí». Ya pasaba antes | r5_57_aterriza_fuera | Media | Comprobado (r5_57, r5_57b, r5b_desvio_*, r5_cruces) |
| 58 | Nueva misión, Preparar misión, Mapas offline y Vuelo (F03-N, F04, F05, F07) | `r5_58`. Cargar un archivo con un punto de emergencia a 300 km (un error al escribir el punto) | Al abrir se ven la ruta, la geovalla y los puntos de emergencia (20) | El mapa sale vacío en F03-N, F04 y F05, y no avisa de que el punto está muy lejos. En F07 se ve el dron, con la ruta entera amontonada debajo. Es el mismo límite del 54. Con una misión normal hecha en otra ciudad (`r5_58_otra_ciudad`) todo va bien | r5_58_mision_lejana | Leve | Comprobado (r5_58, r5_58_grande, r5_58_otra_ciudad) |
| 59 | Revisar inspección e Informe (F14, F15a) | `r5_59`. Inspección volada sin ningún hallazgo. «Generar informe» | Lista vacía: el texto dice qué hacer (especificación, Listas). `[Por confirmar]` ese apartado no nombra F14 ni F15 | F14 pone «Elija un hallazgo en el mapa» y no hay ninguno. En F15a, «Orden de los hallazgos» sale en blanco. Deja firmar y exportar un informe con 0 hallazgos | r5_59_sin_hallazgos | Leve | Comprobado (r5_59). `[Por confirmar]` si se puede firmar un informe sin hallazgos |
| 60 | Preparar misión (F04, F04-I) | `r5_60`, `r5_60b`. Dos clics seguidos (150 ms) en «Guardar y preparar» de F03-N, en «Crear ruta» de F12, o en «Cancelar» y «Guardar» de los diálogos de F04 | Una segunda pulsación no hace nada en lo que sale debajo (D34) | El segundo clic cae en el mapa, que está con «Waypoint» elegido, y añade un waypoint. La ruta de 12 pasa a 13, 14 y 15, y queda guardada en la misión sin ningún aviso. D34 solo protege los botones. Ya pasaba antes | r5_60_doble_clic_waypoint | Media | Comprobado (r5b_plantilla, r5b_rapido_mapa) |
| 61 | Informe, vista previa (F15a) con dos ventanas | `r5_61_informe` y `r5_61_anade` a la vez, con la misma `DATOS`. El informe abierto en una y un hallazgo lejano nuevo en la otra (duda a del desarrollador) | Todos los hallazgos se ven en la vista previa (52) | El 13 entra en el informe, pero el mapa no se encuadra otra vez y el punto queda fuera (y = 519, el mapa acaba en y = 472). Se arregla al volver a entrar en el informe | r5_61_dos_ventanas | Leve | Comprobado (r5_61_informe, r5_61_anade) |
| 62 | Hallazgo nuevo (F14n) sin ruta volada | `r5_62a` y `r5_62b`, después de `r5_e_1`. El piloto inicia «Peñaltar» y el programa se cierra antes del primer dato. La inspectora la abre y añade una foto sin posición (duda b del desarrollador) | El mapa enseña la zona de la misión y no se mueve al pulsar (50) | El mapa está en 0,00 N · 0,00 O, en el mar, y no lo dice. Al primer clic salta (la marca pasa de x = 232 a x = 554) y al segundo ya no. El hallazgo se guarda en 0,00 N · 0,00 O. El salto es nuevo. La posición falsa ya pasaba antes | r5_62_sin_ruta_volada | Media | Comprobado (r5_62a, r5_62b) |

### Lo que va bien
- **Compila** desde cero sin errores ni avisos. **Pruebas de lógica: 114 de 114. Pruebas de interfaz: 32 de 32**, con `crearUnaMisionDibujadaYVolarla` y su espera. Ningún aviso del QML en los guiones.
- **50:** con la foto a 1,5 km se ven la marca, los 12 hallazgos y la ruta. Tres clics en el mapa mueven la marca y el mapa no se mueve. «Cancelar» deja el encuadre exacto de antes. Al guardar se ve el 13. Con una foto sin posición el mapa tampoco se mueve (`r5_50a`, y en «Peñaltar» `r5_e_1` a `r5_e_3`).
- **51:** los cinco textos son los de la especificación, letra a letra, y el diálogo mide 960 × 328. Las flechas e Intro no hacen nada y Escape lo cierra. Si se hace lo que dice el texto del piloto, la ruta sale luego en la lista (`r5_51b`).
- **Diálogo de rutas con siete plantillas:** elegir, flechas con desplazamiento, Intro, doble clic y botón (`r5_51c`).
- **52:** con el hallazgo a 1,5 km, los 13 puntos se ven en los dos pasos y en el PDF. ▲ y ▼ no mueven el mapa (`r5_52`).
- **53:** «Cámara fija» al volver a casa, al aterrizar y al recuperar el enlace con el dron volviendo solo. Con un corte de 2 s no cambia, ni al volver a la ruta. Sin enlace no hay vídeo. El piloto la puede cambiar. Si la cambia durante el regreso, vuelve a «Cámara fija» al empezar el aterrizaje, como dice la regla.
- **39, 20 y 21:** el hallazgo lejano se ve y se pulsa después de cerrar y abrir. P1 se ve entero al abrir la misión. Mapa «Hasta 19»: 1,5 MB antes, durante y después.

### Repaso con «Lecciones por agente»
- **Dos situaciones cruzadas** (`r5_cruces`): las 56 parejas de ocho situaciones, con la primera reconocida y sin reconocer, y las ocho durante «Volver a casa» y «Aterrizar ya». Salen el 56 y el 57. En el resto, la banda y el panel van juntos y el dron no se mueve solo. En tierra con una alarma activa se puede terminar (`r5_tierra_gps`, `r5_tierra_bateria`).
- **Doble clic en los botones de paso** (`r5_doble_*`): acceso, misiones, plantillas, mapa offline, prevuelo, mandos, asistente, inspección, informe y salir. Un solo vuelo, una sola inspección, un PDF. Solo falla el 60.
- **Base vacía en diálogos:** los de rutas bien. Salen el 59 y el desplegable «Sector», que sin sectores se abre sin nada. Eso solo se consigue borrándolos de la base.
- **Datos lejanos:** 54 y 58. Una ruta de 73 km no pasa el prevuelo por la batería y F05 avisa de que la zona es demasiado grande.

### Puede ser del diseño y no del programa
- Doble clic en ▼ del informe: el hallazgo baja y el segundo clic baja el que ha subido a su sitio. El orden queda como al principio (`r5_52`). `[Por confirmar]`

### Sin probar
- Ratón y teclado de una persona, pantalla de verdad y sonido. El recorrido a mano lo hace Kyrylo.
- Los diálogos de archivos del sistema: se da el archivo a la pantalla directamente.
- El marco F07-03c de Figma: no se ha abierto. Los diálogos vacíos no tienen marco, se comparan con la especificación.
- La hora de una foto con `DateTimeOriginal`.
- Dos ventanas con dos situaciones cruzadas, y los cruces de tres situaciones.

### Cómo repetir
Los guiones llevan rutas de la carpeta temporal de esta sesión y hay que cambiarlas. Cada uno va con una carpeta `DATOS` nueva, menos los que dicen después de cuál van. Los de `r5_61_*` se lanzan a la vez.

### Segunda vuelta · 2026-12-25 · Correcciones 54 a 62
Copia nueva de `entrega5/app` con los cambios sin commit, compilada desde cero con Qt 6.12, sin avisos ni errores. **Pruebas de lógica: 158 de 158. Pruebas de interfaz: 49 de 49.** Sin pantalla y con datos de prueba.

Resultado: 54, 55, 56, 57, 58, 59, 61 y 62 corregidos, y el resto del 52 también. El 60 queda abierto en un caso. Hay dos fallos nuevos, 63 y 64. Ninguno es grave.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 63 | Vuelo, asistente con dos alarmas altas (F07) | `r5b_dos_reconocer`. Sit. «Salida de la geovalla» y, sin reconocerla, sit. «Pérdida de GPS». Dos clics (150 ms) en «Reconocer» | El segundo clic de un doble clic no cuenta (D34). Cada alarma se reconoce después de verla | Quedan reconocidas las dos. El segundo clic cae en el «Reconocer» de la otra alarma, que sale en el mismo sitio y con el mismo texto. La otra se ve después, en el paso 2. No se manda ninguna orden. Es nuevo: antes del arreglo del 56 el segundo clic no reconocía nada | r5b_63_dos_reconocer | Media | Comprobado (r5b_dos_reconocer) |
| 64 | Comprobación prevuelo (F06) con dos ventanas | `r5b_64_inspectora` y, 3 s después, `r5b_64_piloto`. La inspectora abre el programa primero. El piloto prepara «Peñaltar» en la segunda ventana y confirma «Iniciar misión» | La misión empieza o la pantalla dice por qué no. La lógica ya tiene el texto: «El dron lo lleva otra ventana de la estación. Inicie la misión allí.» | Se cierra el diálogo y no pasa nada. Sigue «Todo superado» con «Iniciar misión» activo y sin ningún aviso. Que solo vuele la primera ventana es a propósito (`README.md` de la app). La pantalla del prevuelo no ha cambiado en esta ronda | r5b_64_inicio_sin_aviso | Media | Comprobado (r6_64_piloto, segunda vuelta de la ronda 6) |

**Lo que queda del 60** (`r5b_plantilla`): misión nueva, «Guardar y preparar», «Guardar como plantilla», escribir «Dos» y dos clics en «Guardar». Sale el waypoint 13 en el mapa, fuera de la geovalla, y se guarda en la misión. Causa, vista con mensajes en una copia: al guardar, la casilla vuelve a tomar el nombre de la misión. Ese cambio de texto llama a `Toque.olvidar()` y se pierde la protección. Sin escribir el nombre no pasa. Captura: `r5b_60_guardar_plantilla`.

#### Lo que va bien
- **56:** la banda y el panel enseñan siempre la misma alarma y siempre se puede reconocer. Con «Aterrizar aquí», «Volver a la ruta» o el mando «Aterrizar ya» sin confirmar, entra otra alarma y no sale ninguna orden. Con las dos primeras, al reconocer la nueva vuelve la confirmación y hay que pulsar «Confirmar». Con el mando, la confirmación se cancela.
- **Cruces** (`r5_cruces`): los 128 guiones de la primera vuelta otra vez. Cambian 12, y los 12 son las correcciones de 55, 56 y 57.
- **Geovalla y batería a la vez** (`r5b_geo_bateria`): tras «Volver a la ruta» el panel pide dónde aterrizar, y el dron aterriza en P2.
- **Regreso y aterrizaje** (`r5b_desvio_*`): las tres situaciones que mueven el dron salen deshabilitadas y el dron no se desvía.
- **Hover y «Altitud máxima»** (`r5b_hover_altitud`): al quitarla, el dron sigue parado a 120 m con su alarma. Baja al salir de hover.
- **Intro:** en «Nuevo hallazgo» y en la foto de F13-F guarda una sola vez, también con dos Intro. Sin prioridad no guarda. En «Dar acceso», dos Intro enseñan el resumen y no conceden (`r5b_intro_*`, `r5b_f13_*`).
- **Uso rápido** (`r5b_rapido_*`, `r5b_geo_bateria`): no se pierden clics en waypoints y puntos de emergencia seguidos, en fila y su botón, ni en destino y «Confirmar destino».
- **Recorridos cortos:** misión nueva, mapa offline, prevuelo y vuelo (`r5_doble_piloto`), emergencias con vuelta a la ruta y con destino, inspección con acceso, vuelo y hallazgo (`r5_e_1` a `r5_e_3`), e informe en PDF y JSON (`r5_52`). La inspectora sigue el vuelo y sale a «Inspecciones» al terminar.

#### Sin probar
- Ratón, pantalla de verdad, sonido y diálogos de archivos del sistema.
- Cruces de tres situaciones y el programa abierto mucho rato.

#### Cómo repetir
`r5b_f13_*` y `r5b_64_*` van a la vez, por parejas, con la misma `DATOS` y con `r5_e_1` ya hecho. En `r5b_f13_*` el piloto empieza 1 s antes. Los demás van con una `DATOS` nueva.

## Prueba a mano de Kyrylo · 2026-12-25

Primera prueba de una persona. Va por `prueba_manual.md`. Le gusta el movimiento del dron, los waypoints y el informe.

| N.º | Dónde | Qué pasa | Qué tendría que pasar | Gravedad | Estado |
|---|---|---|---|---|---|
| 65 | Mapa: F04, F03 y F07 | El rótulo «Geovalla · zona permitida» se pone encima de las herramientas «Waypoint» y «Geovalla». En otros mapas tapa el waypoint 6. En F07 la leyenda «Prevista / Volada» también lo tapa | Ningún rótulo tapa un botón, un waypoint ni otro rótulo | Media | Comprobado (r6_c_mapa) |
| 66 | Asistente, elegir destino (F07c) | Con tres puntos de emergencia hay cinco opciones. «Aterrizar aquí» queda debajo de «Volver» y «Confirmar destino» y no se lee. Sin GPS es la única que sirve | Todas las opciones se leen y se pulsan, con cualquier número de puntos | Grave | Comprobado (r6_e_dest5, r6_e_dest9) |
| 67 | Simular situación | Con «La batería no alcanza», al poner «Pérdida de GPS» la batería sube de 20 % a 90 % y la alarma «La batería no alcanza» sigue | La batería no sube en vuelo al cambiar de situación. El dato y la alarma dicen lo mismo | Media | Comprobado (ronda 6) |
| 68 | «Fuera de la ruta» (F07-07) | Salen a la vez «Reconocer» y «Volver a la ruta». No se sabe si hay que pulsar los dos ni en qué orden | Está claro qué se pulsa. Un solo paso | Media (diseño) | Comprobado (r6_o_dos) |
| 69 | Telemetría | Los tres grupos (vuelo, dron y misión) solo se separan por el hueco. Cuesta verlos | Un recuadro por grupo (región común), como en E4 | Media (diseño) | Comprobado (ronda 6) |
| 70 | Registro de eventos (F08) | Una alarma de la lista no se puede abrir | Se abre su detalle | Media (diseño) | Comprobado (ronda 6) |
| 71 | Inspecciones (F11) e histórico de revisiones (F16) | Las dos listas parecen la misma y «Abrir» lleva al mismo sitio | En el histórico se abre el informe, como dice E3 (I11) | Media (diseño) | Comprobado (r6_m_abrir) |
| 72 | Acceso (F01) | No se puede crear un usuario | «Registrarse», como dicen E2 (2.1) y E3 (objeto Usuario) | Media (falta) | Comprobado (r6_h_registro) |

### Repaso de Gestalt · 2026-12-25
Hecho por el coordinador mirando 16 pantallas de la versión actual, con los seis principios del Tema 6. Los fallos 65 y 69 también son de Gestalt (figura y fondo, y proximidad). Lo que sigue es una propuesta: lo decide el diseñador con Kyrylo.

| N.º | Dónde | Principio | Qué pasa | Propuesta | Gravedad | Estado |
|---|---|---|---|---|---|---|
| 73 | F04, F14c y F14n | Similitud | Lo elegido («Alta», «Baja», «Waypoint») y la acción principal («Guardar», «Generar informe») son iguales: relleno azul | Que lo elegido se distinga, por ejemplo con ✓ | Media (diseño) | Comprobado (ronda 6) |
| 74 | F14c | Proximidad | «Añadir foto» está pegado a «Guardar comentario» y lejos de las fotos | Ponerlo junto a las fotos | Leve (diseño) | Comprobado (ronda 6) |
| 75 | F12 | Proximidad | Cada nombre de campo queda casi a la misma distancia del campo de arriba que del suyo. En F03-N está bien | Más aire entre campos, como en F03-N | Leve (diseño) | Comprobado (r6_n_form) |
| 76 | F07 y F14 | Similitud | La casa es un círculo con H para el piloto y un cuadrado con «Casa» para la inspectora | El mismo símbolo en todos los mapas | Leve (diseño) | Comprobado (ronda 6) |

### Segundo repaso de Gestalt · 2026-12-25
Hecho por el diseñador con unas 60 capturas de la versión de partida, en miniatura. Faltan las pantallas nuevas de los fallos 65 a 72 y F13. Kyrylo los ha aprobado (D47 y D48).

| N.º | Dónde | Principio | Qué pasa | Propuesta | Gravedad | Estado |
|---|---|---|---|---|---|---|
| 77 | F07-2C y paso «ACCIÓN» del asistente | Similitud | «ACCIÓN · Elegir dónde aterrizar» es un bloque relleno de Acento, igual que un botón principal, y no se puede pulsar | Texto sin relleno, de 30 px y en negrita | Media (diseño) | Comprobado (r6_q_tres) |
| 78 | F11b | Proximidad | Igual que el 75: 12 px por encima del nombre del campo y 6 por debajo | 40 y 6. El diálogo crece | Leve (diseño) | Comprobado (r6_o_acceso) |
| 79 | F04 y F12 | Proximidad | «Falta: …» sale encima de «Volver» o «Cancelar», no del botón deshabilitado | Siempre junto al botón principal. Enlaza con D36 | Leve (diseño) | Comprobado (ronda 6) |
| 80 | F06 | Similitud | «Superada» es un círculo Acento con ✓, igual que la fila elegida | ✓ sin círculo relleno | Leve (diseño) | Comprobado (ronda 6) |
| 81 | F02-A0, F07-2C, F07-06a y F07e3 | No es de Gestalt | Hay botones y mandos deshabilitados sin motivo | Un aviso con el motivo al pulsarlos (D48) | Media (diseño) | Comprobado (r6_n_teclado) |
| 82 | F11b y F13-F | No es de Gestalt | Hay campos obligatorios sin «*» | Poner «*» | Leve (diseño) | Comprobado (r6_o_acceso) |

## Ronda 6 · 2026-12-25

Se prueban los fallos 60, 63, 64 y del 65 al 82, y lo de al lado. Con pulsaciones de Qt Test en la ventana de la aplicación, sin pantalla real. Las capturas están en `capturas/` y los guiones en `guiones/`, con prefijo `r6_`.

**Resultado:** del 60 al 82 queda abierto el 64. Los demás que se han probado están bien. Ningún fallo grave. Hay seis nuevos: 3 medios y 3 leves.

**El 64 sigue abierto (media).** `r6_64_inspectora` y, 3 s después, `r6_64_piloto`, con una carpeta donde ya esté hecho `r6_j1`. Al confirmar sale «El dron lo lleva otra ventana de la estación. Inicie la misión allí.», pero se borra solo. Con `pasar`, en una prueba ya no estaba a los 1,5 s y en otra tampoco a 1 s. Queda «Todo superado» con «Iniciar misión» activo, como antes. Causa vista en el código: el repaso de cada segundo (`Prevuelo::revisar`) llama a `permitido`, que borra el error. La prueba automática no lo ve porque mira el aviso nada más pulsar. Capturas `r6_64_aviso` y `r6_64_sin_aviso`.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 83 | Inicio (F02-A0) | `r6_b_inicio`, `r6_e_opcion`. En vuelo, con una alarma alta, ir a Inicio | El motivo escrito en el botón es el verdadero y coincide con el aviso (D48) | Dice «Nueva misión (dron en vuelo)», pero el aviso dice «hay una alarma de prioridad alta». En vuelo sin alarma alta el botón está activo. Con el dron ya en tierra y la alarma activa sigue diciendo «(dron en vuelo)». «Elegir misión», al lado, no lleva motivo escrito. Sale de `Navegacion.cpp`, línea 142 | r6_83_nueva_mision, r6_83_en_tierra | Media | Comprobado (r6_b_inicio, r6_e_opcion, r6_o_f09) |
| 84 | Preparar misión (F04, F04-I) | `r6_c_puntos`, `r6_c_mapa`, `r6_n_f04`. Poner 4 o más puntos de emergencia. O una ruta que salga de la geovalla en dos tramos | Los datos de «Seguridad» se leen enteros y a pleno sol | Con 3 puntos la letra ya se encoge. Con 4 o más el texto se sale del panel y de la pantalla y se corta: P4, P5… no se leen. «La ruta sale en el tramo Casa–1, 2–Casa» cabe, pero con letra de unos 14 px. `Dato.qml` encoge el texto y no lo parte en líneas | r6_84_cuatro_puntos, r6_84_nueve_puntos, r6_84_geovalla | Media | Comprobado (r6_s_f04, r6_s_zig) |
| 85 | Lista de alarmas (F07-2C) | `r6_q_tres`. Batería baja, viento fuerte, abrir la lista y perder el enlace | Se ven y se pueden reconocer todas las alarmas activas (especificación, F07-2A a F07-2C) | Pone «Alarmas activas (3)» pero solo se ven dos. La tercera, sin reconocer, queda debajo y nada dice que la lista se puede arrastrar. Al arrastrarla sí sale su «Reconocer». Además se ve un rombo suelto encima de «Cerrar» `[Por confirmar]` en pantalla real: puede ser del dibujo sin tarjeta gráfica | r6_85_tres_alarmas | Media | Comprobado (r6_t_enl, r6_t_baja, r6_par*) |
| 86 | Detalle del vuelo (F09-V) | `r6_k_piloto`. Volar con un usuario de 40 letras, que el registro permite | El nombre se lee como los demás datos | «Piloto» sale con letra de unos 14 px. Misma causa que el 84 | r6_86_piloto_largo | Leve | Comprobado (r6_k_piloto) |
| 87 | Informe | `r6_m_abrir`. Dos clics seguidos en «Abrir informe» | El PDF se abre una vez (D34) `[Por confirmar]` | Se pide abrirlo dos veces | | Leve | Comprobado (r6_m_abrir) |
| 88 | Mapa de elegir destino (F07) | `r6_e_dest5`, `r6_e_dest9`. 5 o 9 puntos de emergencia juntos | Cada rótulo se ve como de su punto `[Por confirmar]` con el diseño | Ningún rótulo tapa nada (65), pero algunos quedan pegados a otro punto. «P2: sin GPS» sale justo encima de P5 | r6_88_rotulos_5, r6_88_rotulos_9 | Leve (diseño) | Se deja (D51) |

### Las dos dudas
- **«Nueva misión (dron en vuelo)».** Es un fallo del programa. Es el 83.
- **F13-F con la telemetría vacía.** Con dos ventanas de verdad sale con todos los datos, también recién empezado el vuelo. Si el piloto cierra el programa a mitad, la inspectora vuelve a la lista con «El vuelo ha terminado». Lo vacío era de la prueba.

### Lo que va bien
- Ningún mando deshabilitado ha mandado una orden, tampoco con doble clic justo al activarse ni con el teclado.
- Dos recorridos completos sin cerrar: el del piloto (dos misiones, con alarmas) y el de la inspectora (del hallazgo al PDF).
- Dos ventanas a la vez con los mismos datos.

### Sin probar
- Ratón, pantalla y sonido reales. Los diálogos de archivos del sistema.
- «No se puede abrir» el informe, en un equipo sin visor de PDF.
- El programa abierto mucho rato.
- `[Por confirmar]` Si «marta gomez» y «Marta Gómez» son el mismo nombre. El registro los admite como dos.

### Segunda vuelta · correcciones del 64 y del 83 al 87 (D51)

**Resultado:** los seis están bien. El 88 se deja. Hay dos leves nuevos, los dos al arrastrar la lista de alarmas.

- **64.** Con dos ventanas de verdad, el aviso sigue a los 12 s. Se va al pulsar otra vez «Iniciar misión» y al salir de la pantalla.
- **83.** «(alarma alta)» sale en los dos botones de Inicio y en los dos de F09, solo con una alarma alta. También con el dron en tierra. Con una media o al cerrarse la alarma vuelven a su texto.
- **84.** Con 3, 4, 9 y 12 puntos y con cinco tramos fuera se lee todo y nada se monta. Los tres puntos que se dicen son los más cercanos.
- **85.** Con dos, tres y cuatro alarmas, las que faltan por reconocer van primero y sale «Hay N alarmas más abajo». La banda sigue con la más importante. Dos clics en «Reconocer» no reconocen la alarma que sube a ese sitio.
- **86.** El nombre de 40 letras sale en dos líneas y lo de debajo baja.
- **87.** Dos clics seguidos abren el PDF una vez. Al volver a pulsar más tarde se abre de nuevo.

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 89 | Lista de alarmas (F07-2C) | `r6_s_desliza`. Tres alarmas sin reconocer y arrastrar la lista hasta abajo | Una alarma sin reconocer nunca queda escondida (D51) `[Por confirmar]` si vale también al arrastrar | «Viento fuerte», sin reconocer, queda por encima y nada dice que está ahí. Sigue en la banda, con su «Reconocer» | r6_89_lista_arrastrada | Leve | Corregido con pruebas automáticas. Falta el probador |
| 90 | Lista de alarmas (F07-2C) | Los mismos pasos | Los iconos de las tarjetas no salen de la lista | Al arrastrar quedan rombos sueltos encima del título y de «PNR». Sin arrastrar ya no pasa. `[Por confirmar]` en pantalla real: aquí se dibuja sin tarjeta gráfica | r6_89_lista_arrastrada | Leve | Corregido con pruebas automáticas. Falta el probador |

Sin probar: las parejas que el menú de simulación no deja juntas, porque la segunda situación cierra la primera (viento y GPS, altitud y batería, viento y altitud).

### Cómo repetir
La carpeta de trabajo va en la variable `TRABAJO`. En `$TRABAJO/int` tiene que estar compilada `pruebas_interfaz`.
- `TRABAJO=/carpeta ./r6_hacer.sh` hace la herramienta ampliada.
- `TRABAJO=/carpeta ./r6_corre.sh guion [datos]` lanza un guion, sin el `r6_` del nombre.
- Antes de `m_abrir` hay que lanzar `m_informe`, y antes de `k_piloto`, `h_registro`, con la misma carpeta de datos.

#### Encontrados por el diseñador · 2026-12-25
| N.º | Dónde | Qué pasa | Qué tendría que pasar | Gravedad | Estado |
|---|---|---|---|---|---|
| 91 | F06 y F09 | El aviso de error va en rojo directamente sobre el fondo gris, con un contraste de unos 5:1 (calculado) | 7:1 como mínimo. Dentro de un recuadro blanco, como en la especificación | Media | Corregido con pruebas automáticas. Falta el probador |
| 92 | F04, rótulo del mapa | «Tramo … fuera de la zona» dice todos los tramos, aunque sean muchos | Los tres primeros «y N más», como en el panel | Leve | Corregido con pruebas automáticas. Falta el probador |
| 93 | F08, al fallar «Exportar» | Dice «No se puede guardar en esa carpeta. Elija otra.», pero en esa pantalla no se puede elegir carpeta | Un texto que se pueda cumplir: dónde se guarda y qué revisar. En F15 el texto está bien | Leve | Abierto |
| 94 | Vuelo, «Salida de la geovalla» a los 20 s de vuelo | El dron vuelve a la ruta por el tramo de casa, va recto al waypoint 2 y salta «Fuera de la ruta» sin motivo | Volver a la ruta sin otra alarma. En la demostración se evita esperando a «WP 4 de 12» | Leve | Abierto |

#### Prueba manual de Alejandra · 25/12/2026 · Windows · 27689c7

Comprobación de los fallos 89 y 90 en el paso 22. Con tres alarmas sin reconocer, el aviso inferior cambia al desplazar la lista e indica las tarjetas que quedan por encima y por debajo. En las capturas image(20261225-215617).webp e image(20261225-215630).webp no se ven rombos fuera de la lista. La segunda muestra un desplazamiento parcial y no acredita el tope inferior.

| N.º | Dónde | Qué pasa | Qué tendría que pasar | Gravedad | Estado |
|---|---|---|---|---|---|
| 95 | F04, Preparar misión, paso 6 | En «Prueba Alejandra», al ampliar se ve el waypoint 10 separado de P1. Al alejar hasta ver la geovalla completa, el cuadrado de P1 queda sobre el marcador del 10 y su número deja de leerse. El solapamiento de dos puntos de emergencia colocados juntos por accidente se excluye de esta incidencia. | Al cambiar la escala se puede identificar el waypoint y distinguirlo de P1. | Media (provisional) | Abierto, pendiente de reproducir. Capturas de Alejandra image(20261225-202437).webp e image(20261225-202450).webp. |
| 96 | F07, pasos 16 a 22. Avisos sonoros en el equipo de Alejandra (Windows) | Como piloto, Alejandra ve las alarmas de viento fuerte, altitud máxima superada, batería insuficiente para volver y pérdida de GPS, pero no oye ninguna de las cuatro. Los avisos de viento y batería pasan a «Reconocida». La altitud se resalta a 126 m. Con la batería baja y sin GPS se indican dos alarmas. Tras probar también la pérdida de enlace, la salida de la geovalla y la combinación de viento y batería, Alejandra confirma que las alarmas siguen sin oírse. Las dos últimas se ven reconocidas a las 22:14. | Cada alarma de prioridad media o alta debe sonar para el piloto hasta su reconocimiento o cierre. Las de prioridad baja son solo visuales. | Alta (provisional) | Abierto para diagnóstico local. Según Alejandra, el problema solo ocurre en su ordenador. No se pudo comprobar si el sonido se detiene al reconocer la alarma. Qt Multimedia cargado. Los archivos media.wav y alta.wav contienen audio. En la comprobación posterior, salida predeterminada de Windows al 80 % y aplicación al 100 %, ambas sin silenciar. Causa por determinar. |
| 97 | F08, paso 24. Confirmación de exportación del registro | En Windows, al exportar a la carpeta de Documentos de OneDrive, «Registro exportado» acorta la ruta por el centro («Docume…tros»). Se ve Registro_25-12-2026_2.csv, pero el diálogo solo ofrece «Cerrar» y no permite identificar la carpeta completa. El CSV se guarda y abre correctamente. | Poder consultar la ruta completa o abrir la carpeta desde el aviso. | Leve (usabilidad, provisional) | Pendiente de valoración. Captura de Alejandra image(20261225-212016).webp. Es distinto del error de escritura del fallo 93. |
| 98 | F09, paso 25. Histórico de vuelos | Los dos vuelos de «Prueba enlace» figuran como «Interrumpido» el 25-12-2026. El listado muestra los mismos datos para ambos y obliga a abrirlos para distinguirlos. El CSV confirma dos salidas distintas, a las 22:08 y 22:11. | Distinguir los vuelos desde el listado, por ejemplo, mostrando la hora de inicio junto a la fecha. | Leve (usabilidad, provisional) | Pendiente de valoración. Captura de Alejandra image(20261225-212421).webp. |
| 99 | F09-V, pasos 25 y 35. Mapa del vuelo | En el vuelo de «Prueba enlace» que terminó en P1, cerca del waypoint 3 aparecen tres rótulos de las 22:13 (dos de viento y uno de batería). Se distinguen dos rombos naranjas, pero cuesta identificar por separado el marcador de batería y leer el número 3. Las cinco alarmas del vuelo sí constan en el registro. En «Prueba compartida Alejandra.» vuelve a ocurrir entre los puntos 1 y 2. Se leen los tres rótulos de las 22:55, pero a esa escala solo se distinguen dos rombos, uno amarillo y otro naranja. El panel sí cuenta tres alarmas. | Poder asociar cada aviso a su posición y prioridad y leer el número del waypoint cuando hay varias alarmas próximas. | Leve (usabilidad, provisional) | Pendiente de valorar a otras escalas. Captura de Alejandra image(20261225-212410).webp. Segunda captura de Alejandra image(20261225-220724).webp. |
| 100 | F15, paso 29. Alcance del informe de «Línea MT tramo 3» | Tras añadir un hallazgo con el nombre libre «Bloque 13», el PDF sigue indicando «Elementos revisados: Bloques 1 a 12» y el JSON conserva ese mismo texto en «elementos». Ambos sí incluyen el nuevo hallazgo. | Aclarar si el campo refleja el alcance inicial de la inspección o los elementos finalmente revisados. | Leve (claridad, provisional) | Pendiente de valoración. El nombre lo introdujo la usuaria y el número de hallazgos puede diferir del de elementos. No se ha observado pérdida de datos. Exportación Linea_MT_tramo_3_2 de las 22:39. |
