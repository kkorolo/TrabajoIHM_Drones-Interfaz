# Entrega 5 · Especificación del diseño

Página de Figma: «E5 · Alta fidelidad», en el mismo archivo que la entrega 4. La crea el plugin de `plugin_figma/`. La página «Wireframes» no se cambia.
Hay 286 marcos de 1920x1080: 60 vienen de la entrega 4 y 226 son nuevos. Los componentes están a la izquierda y cada fila de marcos lleva su rótulo.
El código está en `e5.js`. `python3 generar.py` le añade las fotos y escribe `e5_final.js`, que es el que abre Figma. Trabaja en 6 partes: se ejecuta «Continuar» hasta que pone «Hecho». Si Figma se cierra, se recarga el archivo y se ejecuta «Continuar» otra vez. Los números que se ven son de ejemplo.

La lógica va en C++. El QML solo enseña datos y manda órdenes. Por eso cada pantalla indica sus **datos** (lo que C++ expone) y sus **órdenes** (lo que QML pide a C++).

## Formularios: campos, validación y errores
Este apartado manda sobre los dibujos. Los textos se copian tal cual.

**Regla común.** Si falta un campo obligatorio, el botón principal está deshabilitado y al lado pone «Falta: …» con los nombres de los campos. Lo demás se valida en C++ al pulsar el botón. El error sale debajo de su campo, con borde, icono y texto en rojo (Alarma/Alta). El icono y el texto hacen falta para no depender solo del color. No se borra lo escrito, menos la contraseña. Intro hace lo mismo que el botón principal. Los obligatorios llevan «*».

### Inicio de sesión (F01)
| Paso | Campo | Obligatorio | Validación | Error |
|---|---|---|---|---|
| 1 | Rol: Piloto o Inspector | Sí | Se elige con un botón | — |
| 2 | Usuario | Sí | Existe un usuario con ese nombre y ese rol | «No hay ningún piloto con ese usuario. Revíselo o vuelva atrás para cambiar de rol.» Con el otro rol: «No hay ningún inspector con ese usuario. Revíselo o vuelva atrás para cambiar de rol.» |
| 3 | Contraseña | Sí | Es la de ese usuario | «La contraseña no es correcta. Escríbala otra vez.» |

El campo de la contraseña no aparece hasta que el usuario existe. «Atrás» vuelve al paso anterior. La tarjeta va en el centro de la pantalla y su contenido centrado. El rol elegido es un texto («Entra como piloto»), no un campo. Los botones «Piloto» e «Inspector» miden 240x64. `[Por confirmar]` Qué pasa tras muchos fallos seguidos. No hay bloqueo diseñado.

### Nueva misión, piloto (F03-N)
Se abre con «Nueva misión», desde Inicio y desde «Elegir misión».

| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Nombre | Sí | No se repite | «Ya hay una misión con ese nombre.» |
| Dron | Sí | Se elige de la lista | — |
| Fecha | Sí | Fecha real, con formato dd-mm-aaaa | «Escriba la fecha como dd-mm-aaaa.» |
| Fecha | Sí | Hoy o después | «La fecha ya ha pasado.» |
| Ruta | Sí | «Cargar archivo», «Usar plantilla» o «Dibujar en el mapa» | «Falta: ruta» |
| Imagen del mapa | No | JPG o PNG que se puede abrir | «Ese archivo no es una imagen. Elija un JPG o un PNG.» |

**Archivo de la misión (GeoJSON).** La línea (`LineString`) es la ruta. El polígono (`Polygon`) es la geovalla. Cada punto (`Point`) es un punto de emergencia. Al cargarlo se ve en el mapa antes de guardar.

| Qué le pasa al archivo | Error. Delante va el nombre del archivo |
|---|---|
| No se puede leer o no es GeoJSON | «el archivo no es GeoJSON. Elija otro.» |
| No hay línea | «el archivo no tiene ninguna ruta. Elija otro o dibújela en el mapa.» |
| Hay más de una línea o de un polígono | «el archivo tiene más de una ruta o geovalla. Deje solo una.» |
| Coordenadas imposibles | «el archivo tiene coordenadas que no existen. Revíselo.» |

Si falta la geovalla o el punto de emergencia, el archivo se carga. F04 dice qué falta y se dibuja allí. `[Por confirmar]` De dónde sale la altitud de cada waypoint. La propuesta es la tercera coordenada. Si no está, se pide en F04. `[Por confirmar]` Cómo se coloca la imagen del mapa. La propuesta es ajustarla al rectángulo de la geovalla.

**Botones.** «Guardar y preparar» guarda la misión como Planificada y abre F04. «Guardar y salir» la guarda y vuelve a la lista, con la fila elegida. Con «Dibujar en el mapa» solo sale «Guardar y preparar», porque la ruta aún no existe.

### Preparar misión (F04)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Ruta | Sí | Tiene waypoints | «Falta: ruta» |
| Geovalla | Sí | Está dibujada | «Falta: geovalla» |
| Punto de emergencia | Sí | Hay 1 como mínimo | «Falta: punto de emergencia» |
| Ruta dentro de la geovalla | — | Ningún tramo sale. Se comprueba en F06 | «La ruta sale de la zona permitida en el tramo 8–10» |
| Altitud del waypoint | Sí | Número mayor que 0 | «Escriba la altitud en metros.» |
| Nombre de la plantilla | Sí | No se repite | «Ya hay una plantilla con ese nombre.» |

### Nueva inspección, inspectora (F12)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Nombre | Sí | No se repite | «Ya hay una inspección con ese nombre.» |
| Sector | Sí | Se elige de la lista | — |
| Fecha | Sí | Igual que en Nueva misión | Los mismos textos |
| Elementos a revisar | No | Texto libre | — |
| Ruta | Sí | Vinculada o creada | «Falta: ruta» |

### Dar acceso (F11b)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Usuario | Sí | Se elige de la lista de usuarios con ese rol | Si no hay: «No hay ningún usuario con ese rol.» |
| Rol | Sí | Piloto o Inspector | — |
| Caduca el, fecha y hora | Sí | Fecha y hora reales | «Escriba la fecha como dd-mm-aaaa y la hora como hh:mm.» |
| Caduca el, fecha y hora | Sí | Después de ahora | «La caducidad tiene que ser posterior a este momento.» |

### Hallazgos y fotos (F13-F, F14)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Foto del disco | Sí para crear un hallazgo en F14 | Es una imagen JPG o PNG que se puede abrir | «Ese archivo no es una foto. Elija un JPG o un PNG.» |
| Elemento | Sí | Texto | «Falta: elemento» |
| Descripción | No | Texto libre | — |
| Prioridad | Sí | Alta, Media o Baja | «Falta: prioridad» |
| Posición | Sí | Sale de la foto. Si no la tiene, se pulsa en el mapa | «Esta foto no tiene posición. Pulse en el mapa para ponerla.» |
| Comentario | No | Texto libre | — |

La foto se copia junto a los datos de la aplicación. Si luego se borra la original, el hallazgo no la pierde. `[Por confirmar]` Formatos de foto y tamaño máximo.

### Informe (F15)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Firma | Sí | Hay un trazo | «Firme el informe para exportarlo» |
| Carpeta | Sí | Se puede escribir en ella | «No se puede guardar en esa carpeta. Elija otra.» |

### Estados y cómo una inspección pasa a ser misión
| Objeto | Estados |
|---|---|
| Inspección | Pendiente, En curso, Completada |
| Misión | Planificada, En curso, Interrumpida, Completada |
| Vuelo | Completado, Interrumpido |

1. La inspectora crea la inspección. Queda Pendiente y ningún piloto la ve.
2. La inspectora pulsa «Dar acceso» y elige un piloto. La misma inspección le sale al piloto en «Elegir misión», como Planificada.
3. El piloto la prepara y la inicia. La misión y la inspección pasan a En curso.
4. Al aterrizar con la ruta terminada, la misión y la inspección pasan a Completada. Se añade un vuelo Completado. Si no se terminó la ruta, la misión queda Interrumpida y el vuelo también. La inspección sigue En curso.
5. Cuando el acceso caduca, la misión sigue en la lista del piloto con «Abrir» deshabilitado y el motivo «(acceso caducado)». No es un estado de la misión.

`[Por confirmar]` El paso 4, si la ruta no se terminó.

## Recorrido completo de una misión y qué se guarda
Todo se guarda en la base de datos en el momento. Las demás pantallas cambian sin reiniciar.

| Paso | Marcos | Qué se guarda |
|---|---|---|
| 1. Crear | Piloto: F02 → F03-N → F03-AG. Inspectora: F11a → F12 → F11-N → F11b → F11d | Misión: nombre, dron, fecha, estado Planificada, quién la crea. Ruta, geovalla, puntos de emergencia e imagen. Si es de la inspectora, la inspección Pendiente y el acceso con su caducidad |
| 2. Preparar | F04 y F05 | Cambios de la ruta, plantilla, zona descargada y su fecha |
| 3. Comprobar | F06 | Evento «Prevuelo» con el resultado de cada comprobación |
| 4. Volar | F07 | Vuelo nuevo. La misión pasa a En curso. Cada segundo, una muestra: posición, altitud, velocidad, rumbo, batería, enlace, waypoint y modo. Órdenes, alarmas (inicio, reconocida, cerrada) y fotos |
| 5. Aterrizar | F07e3 y F02 | Fin del vuelo, duración, distancia y estado. Estado nuevo de la misión y de la inspección |
| 6. Histórico | F09 → F09-S → F09-V, F08 | Nada nuevo. Lee la trayectoria, las alarmas y los eventos |
| 7. Revisar | F10 o F11a → F14 | Hallazgos, prioridad, comentarios y fotos añadidas |
| 8. Informe | F15 → F16 | Orden de los hallazgos, firma, archivo PDF y JSON, fecha. Evento en el registro |

`[Por confirmar]` Una muestra por segundo es una propuesta.

## 1. Normas comunes
- Letra Inter. Texto de 16 px como mínimo y mensaje de alarma de 30 px. Contraste de 7:1 como mínimo. Botones de 48x48 como mínimo.
- Dentro del mapa los números de los waypoints son de 14 px, como en la entrega 4.
- Colores en la colección de variables «Paleta E5». Los valores están en `paleta.md`. El plugin añade tonos suaves para el mapa y los dibujos.

| Elemento | Color |
|---|---|
| Acción principal, opción elegida, ruta y dron | Acento |
| Botón secundario | Fondo blanco, borde y texto Acento |
| Botón deshabilitado | Panel, con borde Borde y texto secundario. El motivo va en el botón o al lado |
| Barra de estado | Barra, con texto blanco. La página actual va en blanco o subrayada |
| Ruta prevista | Línea fina en Acento |
| Trayectoria volada | Línea gruesa en Texto. Los waypoints pasados van rellenos |
| Geovalla | Línea discontinua en Texto secundario. Con ALM-06, línea continua y gruesa en Alarma/Alta, con el rótulo «Fuera de la zona permitida» |
| Casa, P1 y P2 | Fondo blanco y borde Texto |
| Fondo de la pantalla | Fondo de pantalla. Encima van las tarjetas blancas con borde |
| Rojo, naranja y amarillo | Solo alarmas, con una excepción: los errores de los formularios van en rojo. La prioridad también va con palabra e icono (triángulo, rombo, triángulo hacia abajo) |

### Componentes
| Componente | Estados |
|---|---|
| Botón | Principal, Secundario, Deshabilitado |
| Botón salir | Activo y no disponible (gris y tachado). 48x48, a la derecha de la barra |
| Banda de alarmas | Sin alarmas, Alta, Reconocida. En media y baja cambian color, icono y texto |
| Desplegable | Un estado por valor y otro abierto |
| Selector de prioridad | Alta, Media, Baja |
| Guardar comentario | Sin guardar, Guardado |
| Vídeo grande y Vídeo pequeño | Cámara de grabación, Cámara fija |
| Botón centrar mapa | Uno solo. 52x52, con icono propio |
| Botón ver alarmas | Fondo blanco, borde oscuro, icono de lista, «Ver 2 alarmas» y flecha. El número es el total de activas. Sale con dos o más |
| Botón simulación | 392x48, borde discontinuo. «Simular situación» o, con una activa, «Simulando: viento fuerte» |
| Añadir foto | Sin añadir, Añadida |
| Informe con orden | Los 24 órdenes de los cuatro hallazgos |
| Terreno | Fondo de todos los mapas |

### Datos y órdenes comunes
| Parte | Datos | Órdenes |
|---|---|---|
| Barra | Página actual, misión, usuario, rol, si se puede cerrar la sesión | Cambiar de página, cerrar sesión |
| Banda | Alarma más importante: prioridad, mensaje, hora, hora de reconocimiento. Número de alarmas activas | Reconocer (media y baja), abrir la lista con «Ver N alarmas» |

### Listas
Vale para F03, F09, F10, F11 y F16, y para los diálogos de rutas.
- Ninguna fila lleva botones hasta que se elige. Antes del clic, cada fila enseña un círculo vacío. Debajo de la lista pone «Pulse una fila para ver lo que puede hacer».
- La fila elegida lleva fondo Panel, borde Acento y ✓. Sus botones salen en la misma fila, a la derecha.
- Teclado: las flechas mueven la fila elegida. Intro hace lo mismo que el botón principal, que es el de la derecha.
- Doble clic: igual que Intro.
- Una acción que no se puede hacer sale deshabilitada, con el motivo entre paréntesis.
- Al cambiar de filtro se quita la fila elegida, si ya no está en la lista.
- Lista vacía: el texto dice qué hacer. Si está vacía por un filtro, dice «Quite el filtro con «Todas» para ver las demás.» Sin ningún registro, los filtros salen deshabilitados.

| Lista vacía | Texto |
|---|---|
| Misiones (F03-0) | «Todavía no hay misiones. Cree una con «Nueva misión» o espere a que la inspectora le dé acceso.» |
| Vuelos (F09-0) | «Todavía no hay vuelos. Cada vuelo se guarda aquí solo, al aterrizar.» |
| Trabajo pendiente (F10-0) | «No tiene trabajo pendiente. Cree una inspección en «Inspecciones».» |
| Inspecciones (F11-0) | «Todavía no hay inspecciones. Cree la primera con «Nueva inspección».» |
| Revisiones (F16-0) | «Todavía no hay revisiones. Las inspecciones completadas salen aquí solas.» |
| Eventos (F08-0, F08-I0) | «Todavía no hay eventos. Las alarmas, las órdenes y los vuelos se guardan aquí solos.» |

**Datos de ejemplo.** Al instalar solo hay un registro por lista: «Línea MT tramo 3», con su vuelo, su revisión y sus 12 hallazgos. «Peñaltar» es la misión que se crea en el recorrido.

### Medidas de «Vuelo» (F07 y F13)
| Bloque | x | y | Ancho | Alto |
|---|---|---|---|---|
| Barra de estado | 0 | 0 | 1920 | 88 |
| Banda de alarmas | 0 | 88 | 1920 | 72 |
| Telemetría, tarjetas sueltas | 32 | 184 | 1856 | 100 |
| PNR | 32 | 304 | 1440. En F13, 1856 | 48 |
| Simular situación | 1496 | 304 | 392 | 48 |
| Vídeo sin panel | 32 | 376 | 1012 | 568 |
| Mapa sin panel | 1068 | 376 | 820 | 568 |
| Vídeo con panel | 32 | 376 | 488 | 568 |
| Mapa con panel | 544 | 376 | 832 | 568 |
| Panel de alarma | 1400 | 376 | 488 | 568 |
| Mandos | 32, 344 y 656 | 968 | 296 | 80 |
| Orden y estado | 1000 | 968 | 888 | 80 |

- Entre bloques distintos hay 24 px. Entre la telemetría y el PNR, 20 px. Entre las tarjetas de un mismo grupo de telemetría, 12 px. Entre grupos, 42 px. Dentro de los paneles, 24 px.
- En las demás pantallas hay 24 px entre el mapa y el panel.
- **PNR.** Recuadro blanco de borde oscuro, con la palabra «PNR» en un bloque oscuro. Si la batería no alcanza («Faltan 11 % para volver»), el borde, el bloque y el texto van en rojo.
- **Modo.** Con MANUAL, la tarjeta «Modo» va en Acento con texto blanco. Por eso no hay otro aviso de modo manual.
- **Orden y estado.** Dos líneas que no se cortan. Si no se ha mandado nada, pone «Sin órdenes enviadas».
- Los avisos cortos, como «Foto guardada · 10:31», salen encima del vídeo.

### Mapa y geovalla
- El mapa llena su recuadro. La geovalla es otra cosa: rodea la ruta, la casa, P1 y P2 con un margen. Está fija al terreno y no cambia durante el vuelo.
- El mapa se arrastra y se amplía con + y −, con la rueda y con dos dedos. La geovalla se mueve con él.
- Cuando el dron se acerca al borde del recuadro, el mapa se mueve para seguirlo. El dron nunca sale del mapa. `[Por confirmar]` La distancia al borde. La propuesta es 80 px.
- Si el piloto arrastra el mapa, deja de seguir al dron hasta que pulsa «Centrar mapa». Si el dron va a salir del recuadro, vuelve a seguirlo.
- Fuera de la geovalla (ALM-06), el dron y su trayectoria se ven fuera del borde rojo, dentro del mapa. Nunca encima del vídeo.

### Datos sin enlace
- Los datos se quedan en el último valor, atenuados (fondo Panel y texto secundario), y debajo pone «hace 4 s». El número sube cada segundo. Cuenta desde el último dato recibido.
- El PNR igual: «Margen para volver 26 % · hace 4 s». El dron del mapa también lo dice.

### Movimiento del dron (F07 y F13)
- El símbolo está en la posición recibida y gira con el rumbo. La brújula enseña el mismo rumbo.
- La trayectoria volada se alarga con cada posición. La ruta prevista no cambia.
- Un waypoint se rellena al pasar por él. «WP 5 de 12» es el último pasado.
- Posición, altitud, velocidad, rumbo, batería, enlace y margen para volver salen del movimiento, no de números al azar.
- Sin enlace, el símbolo y la trayectoria se quedan en la última posición válida. Al volver el enlace, el tramo que falta va en línea discontinua.
- «Centrar mapa» pone el dron en el centro. El zoom no cambia la posición de los paneles.
- F13 enseña lo mismo, sin mandos y sin «Simular situación».

### Diálogo «Simular una situación» (F07-D0 a F07-D9)
- **En un vuelo real no aparece.** Solo sale con el simulador.
- El botón va al lado del PNR, lejos de los mandos y sin colores de alarma.
- Abre un diálogo de 1040x568 en el centro, con una frase que dice para qué sirve. El vídeo, el mapa y el panel siguen detrás. No tapa la banda, la telemetría, el PNR ni los mandos, que siguen activos. Por eso no hay capa oscura.
- Mientras está abierto puede tapar el dron y el panel de alarma. Se admite porque es solo de la demostración y se cierra al elegir.
- Solo hay una situación a la vez. Al elegir otra se quita la anterior. La activa lleva ✓ y el botón dice cuál es, por ejemplo «Simulando: viento fuerte».
- El menú solo provoca el fallo. La alarma la detecta la lógica normal, así que puede tardar un poco.
- «Todo normal» quita el fallo. La alarma se cierra cuando la lógica ve que ya no hay causa.
- El menú se cierra al elegir, con «Cerrar» y con Escape.

| Situación | Marco al que lleva |
|---|---|
| Batería baja | F07-02 |
| La batería no alcanza para volver | F07-01 |
| Pérdida de enlace y recuperación | F07-03a |
| Pérdida de GPS y recuperación | F07-04a |
| Viento fuerte | F07-05 |
| Salida de la geovalla | F07-06a |
| Fuera de la ruta | F07-07 |
| Altitud máxima superada | F07-08 |
| Viento fuerte y batería que no alcanza | F07b |
| Todo normal | F07a |

## 2. Pantallas: datos y órdenes
| Marcos | Datos | Órdenes |
|---|---|---|
| F01, F01-U, -UX, -P, -PX y los mismos del inspector: F01-I, -IX, -IP, -IPX | Paso, rol elegido, usuario, error | Elegir rol, comprobar usuario, entrar, volver atrás |
| F02, F02-V, F02-M, F02-T, F02-A0, F02-A | Misión activa, estado, descripción, acceso hasta, quién ha dado el acceso | Volver al vuelo, elegir misión, nueva misión |
| F03-N y estados | Datos del formulario, vista previa del archivo, errores, qué falta | Cargar archivo, usar plantilla, dibujar, añadir imagen, guardar y salir, guardar y preparar |
| F03 y estados | Lista de misiones: nombre, estado, fecha, dron, acceso hasta, si ha caducado | Filtrar por estado y por dron, abrir misión |
| F04 y estados | Ruta, waypoints (posición y altitud), geovalla, puntos de emergencia, longitud, duración, consumo, tramo fuera de la zona, si hay mapa offline, qué falta | Añadir, mover, cambiar y borrar waypoint. Dibujar geovalla. Poner punto de emergencia. Cargar ruta. Guardar plantilla. Pedir la comprobación prevuelo |
| F05, F05-D, F05-T | Zona, nivel de zoom, tamaño, espacio necesario y libre, avance de la descarga, fecha del mapa | Cambiar zona y zoom, descargar, cancelar descarga |
| F06, F06-F, F06-X, F06-C | Cinco comprobaciones con resultado y motivo, batería estimada al volver, si se puede iniciar | Iniciar misión (con confirmación), volver a editar |
| F07, todos | Posición, altitud, velocidad, rumbo, batería, minutos, enlace, waypoint actual, modo, margen para volver, ruta, geovalla, casa, puntos de emergencia, cámara, última orden, estado confirmado, mandos disponibles y motivo si no lo están | Hover, salir de hover, volver a casa, aterrizar ya, volver a la ruta (con ALM-06 y ALM-07), abortar, cambiar de cámara, zoom y centrar el mapa |
| F07 con panel de alarma | Alarma, paso, opciones con distancia y batería de llegada, opción recomendada | Reconocer, elegir opción, confirmar, cancelar |
| F07-2A, F07-2B, F07-2C | Lista de alarmas activas por prioridad, con hora y reconocimiento | Reconocer cada alarma, cerrar la lista |
| F08 y estados | Eventos: hora, tipo, severidad, posición, usuario, acción | Filtrar por fecha, tipo, severidad y misión. Exportar |
| F09 y estados | Vuelos: ruta, estado, fecha | Filtrar por dron, abrir vuelo, reutilizar ruta (abre F03-NH) |
| F09-V | Vuelo: piloto, dron, duración, distancia, waypoints, ruta prevista, trayectoria volada, alarmas con hora, posición y reconocimiento | Volver, reutilizar ruta |
| F10 | Trabajo pendiente: inspección y estado | Abrir inspección |
| F11 y estados | Inspecciones: nombre, estado, fecha, sector, pilotos con acceso | Filtrar, nueva inspección, abrir, dar acceso |
| F11b, F11c, F11d | Usuarios, roles, caducidad | Dar acceso (usuario, rol, caducidad) |
| F12 y estados | Sector, fecha, elementos, ruta, si se puede guardar | Vincular ruta, crear o editar ruta (F04-I), guardar |
| F13, F13-F, F13-G, F13-A | Los mismos datos que F07, solo lectura. Foto nueva con hora y posición | Etiquetar hallazgo (elemento, descripción, prioridad). Ninguna orden al dron |
| F14 y estados | Ruta volada, hallazgos: posición, prioridad, fotos, hora, comentario | Filtrar por prioridad, elegir hallazgo, cambiar prioridad, guardar comentario, añadir foto, pasar de foto, crear hallazgo desde una foto |
| F15a a F15d, F15a-F, F15b-K, F15c-K | Hallazgos con todas sus fotos del informe y su orden, firma, carpeta, si se puede exportar | Subir, bajar, firmar, borrar firma, cambiar carpeta, exportar PDF y JSON |
| F16 y estados | Revisiones: nombre, estado, fecha, sector, informe | Filtrar, abrir |

**Mapa de F14.** Los 12 puntos se pueden pulsar, también con un hallazgo ya abierto. Con un filtro puesto solo responden los puntos rellenos y el filtro no se pierde al abrir uno. Los puntos vacíos no responden y el cursor no cambia.

## 3. Alarmas
Textos y prioridades del catálogo de la entrega 3. El mensaje lleva la hora. El dato que causa la alarma se pinta con el color de su prioridad.

| Alarma | Prioridad | Marcos | Qué hace la interfaz |
|---|---|---|---|
| ALM-01 La batería no alcanza para volver | Alta | F07-01, F07-01r y F07b a F07e3 | Hover automático y tres pasos |
| ALM-02 Batería baja | Media | F07-02, F07-02r | Banda con «Reconocer». Se resalta «Volver a casa» |
| ALM-03 Sin enlace | Alta | F07-03a, b, c | Datos atenuados, con «hace 4 s». Mandos deshabilitados «(sin enlace)». A los 10 s se avisa del regreso automático. Al recuperar el enlace se elige qué hacer |
| ALM-04 Sin posición GPS | Alta | F07-04a a F07-04e, F07-04M | «Volver a casa» deshabilitado «(sin GPS)». Margen para volver vacío, con «Margen no disponible sin GPS». Aterrizar en la vertical o pasar a manual |
| ALM-05 Viento fuerte | Media | F07-05, F07-05r | Se recalcula el margen para volver. Se resalta «Volver a casa» |
| ALM-06 Fuera de la zona permitida | Alta | F07-06a a F07-06g, F07-06M | Hover automático. Geovalla en rojo hasta que el dron entra. Cuatro salidas: «Volver a la ruta» (recomendada y elegida al abrir), «Volver a casa», «Aterrizar aquí» y «Salir con la emisora». Una salida no viable va en gris con el motivo, por ejemplo «No disponible: la batería no alcanza» (F07-06bN) |
| ALM-07 Fuera de la ruta | Baja | F07-07, F07-07r, F07-07v, F07-07f | Se resalta la orden «Volver a la ruta», al lado de los mandos de siempre. La manda el piloto. El dron va al punto más cercano y la alarma se cierra al llegar |
| ALM-08 Altitud máxima superada | Media | F07-08, F07-08r | Pide descender. Se hace con la emisora |

**Dos alarmas a la vez.** La banda enseña la más importante. «Ver 2 alarmas» abre la lista en el sitio del vídeo, sin tapar el mapa, el panel ni los mandos. La de prioridad alta se reconoce primero.

## 4. Transiciones
Las transiciones de la entrega 4 se conservan. Estos son los recorridos nuevos.

| Recorrido | Marcos |
|---|---|
| Entrar | F01 → F01-U → F01-P → F02. Usuario que no existe: F01-UX. Contraseña incorrecta: F01-PX |
| Misión nueva | F02 → F03-N → F03-NR → F04 → F04-R → F04-G → F04-E → F05 → F05-D → (4 s) → F05-T → F04-M → F06 → F06-C → F07m |
| Misión desde un archivo | F03-NR → F03-NA → F03-NF → F03-NFI → F03-AG → F04-L. No válido: F03-NA-T → F03-NFX |
| De inspección a misión | F11a → F12 → F12-R → F11-N → F11b → F11c → F11d → salir → F01-A → F02-M → F03-A → F03-AS → F04-A |
| Falta el mapa | F04-E → F06-F → F05 |
| Ruta fuera de la geovalla | F04-W → F04-X → F06-X → F04-X → F04-W → F04-M |
| Reutilizar ruta | F09 → F09-S → F03-NH → F04-L |
| Abrir un vuelo | F09 → F09-S → F09-V |
| El dron se mueve | F07m → F07-R2 → F07-R3 → F07-R4 → F07a. Inspectora: F13-R3 → F13-R4 → F13 |
| Batería baja, viento y altitud | F07-0x → «Reconocer» → F07-0xr |
| Sin enlace | F07-03a → F07-03b → (6 s) → F07-03c → F07e-C, F07a o F07d-S |
| Sin GPS | F07-04a → F07-04b → F07-04c → F07-04d → (2,5 s) → F07-04e → F02-T. Manual: F07-04bM → F07-04cM → F07-04M |
| Fuera de la zona | F07-06a → F07-06b → F07-06c → F07-06d → (4 s) → F07-06f → F07a. Casa: F07-06bC → F07-06cC → F07e-C. Aterrizar: F07-06bA → F07-06cA → F07-06e → F07-06g. Manual: F07-06bM → F07-06cM → F07-06M |
| Fuera de la ruta | F07-07 → F07-07v → (3 s) → F07-07f → F07a |
| Dos alarmas | F07b → F07-2A → F07b2 → F07-2B → F07-2C |
| Fotos | F14c-T → F14f → F14c-F → F15a-F. Hallazgo nuevo: F14a → F14h → F14n → F14n-G |
| Seguir vuelo | F11-V → F13-R3 → F13-R4 → F13 → (5 s) → F13-F → F13-G. «Ahora no» lleva a F13-A |

- El icono de salida lleva a F01. No está disponible en vuelo ni con una alarma.
- Los tiempos son del prototipo. En la aplicación manda el estado real.
- En F04, pulsar el mapa pone el waypoint. En Figma aparece la ruta entera de una vez.
- Puntos de inicio: CU1, CU2, CU3 y CU4, planificación, primer uso sin datos, acceso caducado, movimiento del dron, «Simular situación», abrir un vuelo y una por alarma de ALM-02 a ALM-08.
- F00 se conserva, pero ya no lleva a él ningún botón.

## 5. Decisiones y motivo
| Decisión | Motivo |
|---|---|
| Icono de puerta en vez de «Cerrar sesión» | Lo pidió el profesor en la presentación de la entrega 4. En la aplicación lleva una ayuda con el texto |
| Barra oscura y contenido claro | Separa la navegación del trabajo. El fondo claro se lee mejor a pleno sol |
| El rojo, el naranja y el amarillo no se usan en hallazgos ni en el prevuelo | Si el color de alarma sale en otros sitios, deja de avisar. Un fallo de prevuelo lleva icono, texto y borde grueso |
| Las alarmas media y baja no abren panel | Entrega 3: solo las altas tienen asistente. Así no se tapa nada |
| Un solo «Reconocer» por alarma | Un dato y una acción, en un solo sitio |
| «Ver 2 alarmas» en vez de «+1 alarma» | El usuario no veía que era un botón. El verbo, el borde, el icono y la flecha lo dicen. «Reconocer» no lleva icono ni flecha |
| Inicio de sesión en tres pasos | Primero se elige lo más importante, el rol. El error de usuario sale antes de escribir la contraseña |
| Botones solo en la fila elegida | Repetirlos en cada fila llenaba la lista y no decía sobre qué se actuaba |
| Geovalla en rojo con ALM-06 | Es una alarma alta. El color va con trazo más grueso y texto |
| «Volver a la ruta» la manda el piloto | Se vuela en MANUAL. El dron no cambia de rumbo solo |
| «Simular situación» en un diálogo centrado | Kyrylo no entendía el menú anterior, que quitaba el vídeo y dejaba un hueco |
| Fondo de pantalla más oscuro que las tarjetas | Con todo en blanco, la banda, la telemetría, el PNR y el vídeo se leían como un solo grupo |
| Geovalla más pequeña que el mapa | Así se ve el dron cuando sale de ella |
| Errores de formulario en rojo | Es lo que se espera de un error. El prevuelo no es un formulario y sigue sin rojo |
| «hace 4 s» en vez de «Dato obsoleto» | Dice lo mismo con palabras claras y además cuánto hace |
| El vuelo empieza en MANUAL | Decisión del equipo |
| La inspectora crea la ruta, pero no inicia la misión | Asignación de funciones de la entrega 3 |
| «Aterrizar ya» se deshabilita al confirmar y al aterrizar | La orden ya está pedida. El botón dice «(por confirmar)» o «(en curso)» |
| «Dar acceso» deshabilitado en inspecciones completadas | Ya no hay vuelo que hacer |
| Geovalla como zona permitida | Se mantiene lo decidido en la entrega 4. Por eso ALM-06 dice «Fuera de la zona permitida» |
| La inspectora ve la alarma, pero no la reconoce | El mando y la responsabilidad son del piloto |
| Fotos de Kyrylo (Xtra Challenge) | Son propias, sin personas ni datos de ubicación. Son aviones, no una línea eléctrica: llevan «Imagen de ejemplo» o «Foto de ejemplo». El hallazgo «Bloque 4 · junta 4-5 · filtración nueva» no lleva foto. Lleva el dibujo del bloque con la mancha y «Dibujo de ejemplo», porque una foto de un avión contradice el texto. Copias en `fotos/` |

## 6. Por confirmar
- `[Por confirmar]` Umbrales de batería baja, viento, altitud y desviación de la ruta. Los valores del diseño son ejemplos.
- `[Por confirmar]` Qué datos y órdenes da el simulador del profesor: viento, satélites, vídeo, enlace y salida de la geovalla. No está en el repositorio.
- `[Por confirmar]` Formato de exportación del registro. El diseño pone CSV como ejemplo.
- `[Por confirmar]` Modo después de «Volver a la ruta». El diseño vuelve a MANUAL.
- `[Por confirmar]` Si ALM-07 y ALM-08 se pueden provocar con el simulador del profesor.
- `[Por confirmar]` Lo marcado en el apartado de formularios: fallos seguidos al entrar, formato del archivo de la misión, imagen del mapa, fotos y ruta sin terminar.
- `[Por confirmar]` Lista final de comprobaciones prevuelo.
- `[Por confirmar]` Reserva de batería del 20 % (F06). Sale de la entrega 3, asignación de funciones, «Calcular viabilidad y PNR». Sigue pendiente de respuesta del profesor.
- `[Por confirmar]` Velocidad y altitud sin GPS (ALM-04). El diseño las sigue enseñando. Si el simulador las calcula con el GPS, pasan a «Sin señal». El waypoint es el último conocido.
- `[Por confirmar]` Cuánto se acerca el dron al borde antes de que se mueva el mapa.
- `[Por confirmar]` Fuente de los mapas offline y niveles de zoom.

## 7. Lo que Figma no hace
En la aplicación tiene que funcionar todo esto.

| Elemento | Qué hace en la aplicación |
|---|---|
| Campos de texto | Se escribe en ellos. En Figma, pulsar el campo enseña el error |
| Ficheros | Se abre el diálogo del sistema. El de Figma es solo una representación |
| Waypoints y geovalla | Se arrastran al preparar la misión. Los datos y los avisos cambian al soltar |
| Zona offline (F05) | Se arrastran las esquinas, los lados o el recuadro entero. Debajo se ve el mapa. El tamaño y el espacio cambian al soltar |
| Mover el mapa | Se arrastra con el ratón. En Figma está quieto |
| Zoom + y − | Acercan y alejan el mapa. También la rueda del ratón |
| Centrar mapa | Centra el mapa en el dron |
| Mapa de F04 | Cada clic añade un waypoint. En Figma sale la ruta entera |
| Pulsar un waypoint en F04-I y F04-IE | Lo elige, igual que en F04 |
| Desplegables de filtros | Filtran la lista al momento. Se suman a los demás filtros |
| Movimiento del dron | Continuo. En Figma son marcos seguidos |
| F07-01r | En Figma, al elegir destino sale además la alarma de viento. En la aplicación solo salen las alarmas activas |
| Opción o filtro ya elegido | Pulsarlo no cambia nada |
