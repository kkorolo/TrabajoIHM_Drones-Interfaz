# LOG — hechos y decisiones

## 2026-11-27
- Elegimos el tema **B: estación de tierra para un dron de inspección** (Qt Quick + C++).
- Reglas de trabajo: los documentos de la asignatura en español. El avance se apunta en LOG (hechos y decisiones), UROKY (lecciones) y BACKLOG (tareas abiertas), y se actualizan al final de cada sesión.
- Las fechas de las entregas aún no se conocen (en el PDF pone «Pendiente»).
- Kyrylo coordina la entrega 1 (especificación de requisitos).
- Tabla de entrevistas: 4 preguntas abiertas iguales para las dos personas (Kyrylo, piloto, y Elena, inspectora). Lo añadido fuera de los perfiles se marca [Añadido].
- Persona 1 reescrita con el contexto real: Kyrylo, piloto de Xtra2 UPV (Generación Espontánea), 2 años en XtraChallenge (drones de carga de ala fija). Se quitaron las líneas eléctricas, la furgoneta, «Piloto Jefe» y los 40 waypoints.
- Kyrylo confirmó (él mismo es el piloto entrevistado): hubo un aterrizaje de emergencia por batería hace un año. Vuela en manual con la emisora. En el campo tiene un portátil con telemetría.
- P2 y P4 del piloto: lo que más tiempo lleva es montar y ajustar el avión y configurar la misión (geovalla). La telemetría se pierde en archivos y hace falta guardarla en una base de datos.
- Corrección: la configuración de la misión y la geovalla Kyrylo no la hace hoy, es uso imaginado. En P2 se reescribió como «Expectativa, no práctica actual».
- Kyrylo mandó la versión final del apartado 1 (entrevistas y personas). Guardada tal cual en `entrevistas_final.md`.
- Respuesta del piloto a P3 actualizada: la alarma saltó demasiado tarde y la batería no alcanzaba para volver.
- Apartado 3 (requisitos) primero en fichas Volere. Kyrylo: demasiado. Se volvió a su tabla compacta: criterios corregidos, columnas ID y Fuente, RF-15 modos manual/automático, RNF divididos en restricciones (Volere 4) y ley (Volere 17). 15 RF + 8 RNF, 3 páginas.
- Apartado 3: todos los «;» cambiados por puntos. La columna Fuente se quitó a petición de Kyrylo.

## 2026-12-01
- E1 entregada.
- Empezamos E2 (Escenarios y tareas). Kyrylo trae un borrador con 3 escenarios. Faltan el 4º escenario, la HTA y la tabla de errores.

## 2026-12-03
- Guía en español para el grupo sobre la Entrega 3 (Diseño conceptual), 6 páginas: `entrega3/guia/`. Los ejemplos están marcados como borradores.

## 2026-12-09 — E3, objetos de tarea
- Revisada la tabla de objetos de tarea frente a E1, E2 (casos de uso C1–C4, R01–R12) y el Tema 5.
- Cambios principales: Foto y Hallazgo separados. Ruta, Waypoint y Geovalla como objetos hijo. Modo del dron = manual / automático, los estados del vuelo pasan al estado de la Misión. Alarma: + causa, + pasos sugeridos. Revocar a las 72 h sale de las acciones (lo hace el sistema, va en la asignación de funciones). Fila sobre acciones críticas.
- Origen simple: solo C1–C4 y D.
- Alarma: añadidos los tipos altitud y desviación de la ruta (de E2-2.3).
- Misión: añadidos «Dron asignado» y «Telemetría registrada», los dos con origen D.
- Tabla final de 16 objetos aprobada e incluida en el documento final de E3.

## 2026-12-15
- E3 entregada. Empieza E4 (Prototipos) con Claude Code.
- Git configurado: remote origin = kkorolo/TrabajoIHM_Drones-Interfaz. `git pull --allow-unrelated-histories`, `.gitignore` (build*/, *.user, .DS_Store, docs/teoria/), primer commit y push.
- Figma conectado con Claude Code (marco `mainScreen` 1920x1080, vacío). Enlace en CLAUDE.md.
- Paso 0 de E4: leídos el enunciado, E1–E3, Tema6–8 y las prácticas S1–S9 (PDF y código).
- Qt de Kyrylo comprobado: 6.12.0 + Qt Creator 20.0.2. Un proyecto qmake de prueba compila y arranca. Para E5 faltan Qt Location y Qt Positioning.
- Decisión: coordinadora de E4 Alejandra Franco. Fecha límite viernes 18.12.
- Decisión: sin reparto de roles ni plan por días. Se trabaja por turnos: aviso en el chat del grupo al empezar y al terminar, `git pull` antes y `git push` después.
- Decisión: todos los textos de Figma y del programa en español. README en español.
- Decisión: los archivos .md del proyecto (CLAUDE, LOG, UROKY, BACKLOG, README) solo en español. Se borran las versiones en ucraniano (siguen en el historial de git). Con Kyrylo, Claude habla en ucraniano.
- Decisión: al final de cada sesión, Claude prepara un prompt de traspaso en `traspaso/` para la siguiente persona.
- Paso 1 de E4: mapa de pantallas en `entrega4/mapa_pantallas.md`. 16 pantallas a partir de 28 contenedores de E3: los contenedores en paralelo (») van en la misma pantalla y los pasos cortos (P09–P12, I03–I04, I06, I08) en un panel lateral o un diálogo. Barra de estado común con el modo. Prioridad en Figma: 1, 2, 7, 11, 14, 15.
- Alejandra usa Codex (ChatGPT Plus), no Claude Code. Se añade `AGENTS.md` (Codex lo lee solo) que manda leer `CLAUDE.md`. `CLAUDE.md` vale para cualquier asistente. El prompt de traspaso no depende de la herramienta y se basta solo (incluye `git clone`). Cada persona apunta en `LOG.md` qué asistente ha usado, para la declaración de IA.
- Guía rápida de una página para el grupo: `guia/Guia_rapida.pdf` (fuente: `guia/Guia_rapida.html`).
- Asistente: Claude Code (Kyrylo). Configuración del repositorio, archivos .md, mapa de pantallas y guía rápida.

- Guía rápida reescrita para personas, sin comandos de git: el asistente hace pull y push. Frase para cerrar: «cierra la sesión». Enlace de Figma actualizado (archivo «Drones_Interfaz»).
- `UROKY.md` pasa a llamarse `LECCIONES.md` (nombre en español).
- Cierre de la sesión de Kyrylo (2026-12-15). Hecho: configuración del repositorio, archivos .md en español, `AGENTS.md`, guía rápida, paso 1 de E4 (mapa de pantallas). Siguiente: paso 2 de E4 (especificación de wireframes y transiciones para Figma). Prompt de traspaso: `traspaso/2026-12-15_kyrylo.md`.
- Borrado `MASTER_PROMPT_ClaudeCode.md` (en ucraniano). Los pasos de E4 pasan a `entrega4/plan_E4.md`. La guía rápida lleva una frase para copiar y empezar a trabajar.
- Paso 2 de E4: `entrega4/wireframes_figma.md`. Solo pantallas de prioridad alta (1, 2, 7, 11, 14, 15), decidido por Kyrylo. Rejilla de 12 columnas (140/16/32), 6 grises, componentes comunes, 22 marcos con posiciones en px, lista de transiciones y flujos de prueba CU1–CU4. Datos de ejemplo de E2. Puntos débiles y 3 cuestiones abiertas al final. En Figma solo existe el marco `mainScreen`.
- Asistente: Claude Code (Kyrylo). Especificación de wireframes y transiciones para Figma.
- Decisiones de Kyrylo sobre los wireframes: fuera de Figma las variantes «modo manual» y «sin enlace» (van al QML). Se dibuja una versión simple de la pantalla 10 (F10) y el inicio de sesión de la inspectora (F01-I). P1 15 % y batería 30 %/41 % se quedan como ejemplo. La caducidad del acceso se escribe con fecha y hora. Total: 24 marcos.
- Cambio de plan (Kyrylo): Claude Code dibuja los wireframes en Figma, el grupo los revisa. `plan_E4.md` actualizado.
- Figma: página «Wireframes». Componentes propios en gris (Botón, Tarjeta telemetría, Barra de estado, Banda de alarmas). Dibujados los 9 marcos de «Vuelo»: F07a (en el antiguo marco `mainScreen`), F07b, F07b2, F07c, F07d, F07e, F07h, F07i. Con el panel abierto el mapa se escala al 60 % en lugar de desplazarse, para que casa, P1 y P2 se vean siempre (cambio respecto a la especificación).
- Asistente: Claude Code (Kyrylo). Dibujo de los wireframes en Figma.
- Revisión de Kyrylo de los marcos de «Vuelo» y nueva versión: mapa en todo el ancho, telemetría, brújula, PNR y vídeo grande sobre el mapa, panel de alarma a la izquierda con menos texto, un solo «Reconocer», «Elegir destino», sin «Inicio» ni «Cerrar sesión» en vuelo, cámara solo fija/grabación (pitch, zoom y foto en la emisora), hover con la alarma alta. Cambios respecto a E2/E3 listados en `wireframes_figma.md` apartado 8. Pendiente: geovalla y modo durante la misión.
- Segunda revisión de Kyrylo de «Vuelo»: sin «Cambiar vista», «Reconocer» en el panel de alarma (no en la banda), vídeo más alto con la alarma (480 × 432), geovalla = límite discontinuo de la zona permitida alrededor de todo el mapa, F07a en modo MANUAL. Pendiente: si los mandos siguen activos en manual y qué hace «Pausar».
- Tercera revisión de Kyrylo de «Vuelo»: geovalla solo alrededor de la ruta (P1 y P2 dentro, sin tapar vídeo ni telemetría). Mando «Pausar» pasa a «Hover» (y «Salir de hover»), activo en modo manual. Alarma en dos pasos: F07b solo «Reconocer», F07b2 acción, batería, destino recomendado y «Elegir destino».
- Figma: dibujados también F00, F01, F01-I, F02 (sin «Inicio» ni «Cerrar sesión», misión en curso) y F10. Total dibujado: 13 de 24 marcos. Al dibujar F11a–F11d se alcanzó el límite de llamadas del MCP de Figma (plan Starter). Faltan F11a–F11d, F14a–F14c, F15a–F15d y las transiciones del prototipo.
- Cierre de la segunda sesión de Kyrylo (2026-12-15). Hecho: paso 2 de E4, especificación de wireframes (24 marcos) y 13 marcos dibujados en Figma, con tres rondas de revisión de «Vuelo». Siguiente: terminar los 11 marcos del inspector y las transiciones cuando el MCP de Figma vuelva a funcionar. Prompt de traspaso: `traspaso/2026-12-15_kyrylo_2.md` (borrado después, lo sustituye `_4`).

## 2026-12-15 (tarde) · Kyrylo · plugin local de Figma
- El MCP de Figma (plan Starter) tiene un límite de llamadas al mes. Para no esperar, se escribe un plugin local en `entrega4/plugin_figma/`. Dibuja F11a–F11d, F14a–F14c, F15a–F15d y crea las transiciones y los flujos CU1–CU4.
- Para el flujo CU1 se añade la copia «F07a2» de F07a con una espera de 5 s hacia la alarma. Así CU2 no salta a la alarma.
- Kyrylo importó el plugin en Figma de escritorio y lo ejecutó varias veces. Están los 24 marcos y F07a2. El informe del plugin no da avisos.
- Primera ejecución, 2 avisos corregidos: F07h no tiene botón «Foto» (la foto se hace con la emisora), así que F07h pasa a F07i tras una espera de 5 s. Un marco solo puede iniciar un flujo en Figma, así que CU3 y CU4 son un solo flujo «CU3 y CU4 · Inspectora» desde F01-I.
- Correcciones tras la revisión de Kyrylo:
  - F14c: el rótulo «Comentario» tapaba la hora. Se ha bajado.
  - Componente «Barra de estado»: «Inicio» y «Cerrar sesión» a 16 px, en una línea. Antes «Cerrar sesión» ocupaba dos líneas.
  - F07c: la opción elegida (P2) tiene fondo oscuro y texto blanco, como los filtros elegidos.
  - F07b–F07e: la batería es 30 % en la barra de estado, la telemetría y la barra PNR. La barra PNR tiene la marca en el 41 % y el texto «Faltan 11 % para volver». Antes decían 64 % y «Margen para volver: 26 %», en contradicción con la alarma. Apuntado en `wireframes_figma.md`.
- Recorrer el prototipo con clics no se pudo hacer. El modo Play de Figma no acepta clics del asistente si Figma no está delante. Kyrylo pidió no ocupar toda la pantalla. Se añade al plugin una verificación: lee las transiciones que hay en Figma, las compara con la tabla del apartado 5 (46 transiciones) y recorre cada flujo desde su inicio. (Hecha más tarde, ver la sesión de la noche.)
- Decisión de Kyrylo: el asistente hace commit y push solo cuando él lo pide, no tras cada paso.
- Asistente: Claude Code (Kyrylo). Plugin de Figma (dibujo de 11 marcos, transiciones, correcciones y verificación) y revisión de los marcos con capturas.
- Cierre de la tercera sesión de Kyrylo (2026-12-15). Prompt de traspaso: `traspaso/2026-12-15_kyrylo_3.md` (borrado después, lo sustituye `_4`).

## 2026-12-15 (noche) · Kyrylo · revisión de Kyrylo como usuario
Kyrylo es piloto y fue usuario entrevistado en E1. Revisó los marcos y dio su opinión como usuario. Todo se hizo con el plugin y se comprobó en Figma con capturas.
- **Verificación de las transiciones hecha.** Informe sin avisos, 48 transiciones de la tabla, los flujos CU1, CU2 y CU3+CU4 llegan a todos sus marcos.
- **Vuelo (F07a–F07i):**
  - la telemetría va en tres grupos: vuelo (posición, altitud, velocidad, brújula), dron (batería, enlace, satélites) y misión. El piloto mira una fracción de segundo, a veces de reojo, y así sabe en qué grupo buscar;
  - el vídeo pasa a 898 × 568, el tamaño que Kyrylo dejó en F07a. Con el panel de alarma: 524 × 568, sin tapar la ruta;
  - barra PNR: el margen se escribe en el tramo entre la marca PNR y el final de la batería («Margen para volver 26 %»). Con la alarma: «Faltan 11 %». Antes iba a la derecha del todo, lejos de lo que mide.
- **Barra de estado:**
  - «Inicio» pasa al lado izquierdo. Junto a «Cerrar sesión» Kyrylo lo leyó como «Iniciar sesión». La parte izquierda usa auto layout para que no quede hueco cuando «Inicio» está oculto (vuelo);
  - la barra del inspector no lleva «Sin vuelo activo» ni «Sin vuelo»;
  - F02: sin «Modo: MANUAL» (en «Inicio» el dron está en tierra).
- **Inicio de sesión (F01, F01-I):** selector «Entrar como: Piloto / Inspector», con transiciones entre las dos pantallas.
- **Inicio del piloto (F02):**
  - fuera «En vuelo · modo manual»: el piloto no vuelve a «Inicio» con el dron en vuelo;
  - la misión activa lleva una descripción corta con datos de E2 (2 km de línea de media tensión, 12 waypoints, P1 y P2);
  - «Elegir misión» va en la tarjeta de la misión, junto a «Volver al vuelo». En la fila de abajo parecía del mismo grupo que los registros (ley de continuidad). Abajo queda el recuadro «Consultar» con «Registro de eventos» e «Histórico de vuelos».
- **Inspector:**
  - F10: todas las filas con letra normal. La negrita no quería decir nada;
  - F11d: sin el aviso de arriba. El periodo de acceso va en la columna «Fecha» de la fila «Peñaltar» («Acceso 15-12 10:00 / hasta 18-12 10:00»). La columna «Sector» pasa a x 1000 para dejar aire.
- Plugin: se probó a dejarlo abierto para que «Hot reload plugin» lo vuelva a ejecutar solo. No funcionó y Figma mostraba «Running…», así que vuelve a cerrarse al terminar. El asistente no puede ejecutar el plugin con Figma en segundo plano: para cada ejecución Kyrylo le da unos segundos de control de la pantalla.
- Todos los cambios están en `wireframes_figma.md` (apartados 3, 4, 5 y 8, con el motivo de cada uno).
- Asistente: Claude Code (Kyrylo). Cambios del plugin de Figma tras la revisión de Kyrylo, comprobación con capturas y actualización de la especificación.
- Cierre de la cuarta sesión de Kyrylo (2026-12-15). Prompt de traspaso: `traspaso/2026-12-15_kyrylo_4.md`.

## 2026-12-16 · Kyrylo · revisión de F14 (paso 2)
Kyrylo sigue en el paso 2. Nadie ha cambiado el Figma desde el 2026-12-15 y nadie ha recorrido aún CU1–CU4 en el modo Play.
- **F14a–F14c, subtítulo «Prioridad del hallazgo:».** Kyrylo, como usuario, no entendía «Alta, Media, Baja». No sabía si era la prioridad de una alarma o de otra cosa. Es la prioridad del hallazgo (E2 CU2 y CU4, E3 I07–I08). Se elige el subtítulo y no quitar el filtro, porque filtrar por prioridad alta es un paso de CU4. El subtítulo va delante del filtro (F14a, F14b) y delante de los botones de prioridad del panel (F14c).
- **Marcadores del mapa (idea de Kyrylo).** Negro quiere decir «entra en el filtro elegido». Con «Todas», los 12 negros. Con «Alta», los 4 de prioridad alta negros y los otros 8 en blanco, sin desaparecer. Antes el negro no tenía leyenda. Diferencia con E2 CU4 («muestra solo»): se resalta en vez de ocultar. Apuntado en el apartado 8 de `wireframes_figma.md`.
- Plugin ejecutado dos veces. Informe: sin avisos, 48 transiciones, todos los flujos llegan. «Plugins → Run last plugin» desde el menú en segundo plano no ejecuta el plugin. Hace falta Cmd + Option + P con Figma delante (unos segundos de control de la pantalla).
- Falta: recorrer CU1–CU4 en el modo Play (Kyrylo) antes de cerrar el paso 2.
- Asistente: Claude Code (Kyrylo). Cambios del plugin de Figma en F14, comprobación con capturas y actualización de la especificación.
- **Después del cierre.** Kyrylo cambió a mano el botón «Inicio» del componente de la barra (fondo #111111). Pidió la barra de 74 px. Se hace de 72 px para seguir la rejilla de 8 px (decisión de Kyrylo), y todo lo de debajo baja 8 px en todos los marcos con barra. El plugin lo hace sin repetirlo al volver a ejecutarse (comprobado con dos ejecuciones). Informe: sin avisos, 48 transiciones, todos los flujos llegan.
- Visto al comprobar: en F02 la barra no enseñaba «Inicio» ni «Cerrar sesión» (las transiciones existían, los botones estaban ocultos). Kyrylo pidió volver a mostrarlos: lo hace el plugin. Comprobado con captura.
- Cierre de la sesión de Kyrylo (2026-12-16). Prompt de traspaso: `traspaso/2026-12-16_kyrylo.md`.

## 2026-12-16 (noche) · Kyrylo · revisión con la teoría
Kyrylo preguntó si se habían aplicado las leyes de la Gestalt y el resto de la teoría, y vio datos repetidos (la batería tres veces). Respuesta: hasta ahora solo en parte. Se leyó la teoría de Tema1–Tema8 (Kyrylo mandó Tema1–3) y se revisaron los marcos. Kyrylo aprobó todas las propuestas:
- un dato, un sitio. Primero se quitó el grupo «Dron» de la telemetría. Kyrylo lo pidió de vuelta: batería (14 min), enlace y satélites van en la telemetría, y la barra de estado de vuelo ya no los repite. La barra PNR solo da el margen. F02 pierde la tarjeta «Estado del dron» (los datos van en su barra). F07b2 sin «Recomendado» (se ve en F07c);
- panel de alarma sin repetir prioridad, hora ni título de la banda. En el mapa, «DRN-01» sin «· hover»;
- botón de la cámara sobre el vídeo (mapping de Norman, proximidad);
- mandos con borde en vez de negro (Wickens P3), iguales y a la misma distancia. Con la alarma de batería, «Aterrizar ya» en negro (Kyrylo no quiso el hueco extra);
- panel del asistente a la derecha del mapa (antes a la izquierda del todo): se elige en el mapa y se confirma al lado. Se probó entre el vídeo y el mapa y a Kyrylo no le gustó. Con la alarma el mapa pasa al centro: mirarlo en la prueba;
- botones del zoom dentro del mapa, arriba a la derecha (Kyrylo no veía que eran del mapa). El mapa crece hasta el borde;
- alineación: vídeo, telemetría, PNR y aviso con el borde izquierdo en x 32. Panel del asistente con el mismo alto que vídeo y mapa. Mandos de 80 px. Opción «Aterrizar aquí» sin «en la vertical». Fuera el botón «Inicio» de la barra en F02 y F10;
- botón de F07c «Confirmar destino» (antes «Aterrizar aquí», igual que la opción);
- navegador en la barra de todas las pantallas del piloto y de la inspectora: «Inicio» con casa y enlaces de texto, la pantalla actual en negrita y subrayada. Fuera los botones grandes repetidos de F02 y F10;
- nombre del usuario y misión a la derecha, junto a «Cerrar sesión». Navegador a 18 px. El modo de vuelo sale de la barra y es una ficha de la telemetría, junto a «Misión»;
- «Paso 1 de 3» en F07b y «Paso 2 de 3» en F07b2 (como F07c);
- fuera «Satélites» del grupo «Dron»: Kyrylo, como piloto, no sabe qué indica. La pérdida de GPS ya es una alarma;
- barra PNR desde la marca PNR: el gris es el margen. Sin margen, vacía con «Faltan 11 % para volver». Mismo ancho (decisión de Kyrylo);
- mapa alineado con el vídeo (y 362–930, el plugin lo alinea al final, después de bajar 8 px) y botones del zoom a la altura de la geovalla;
- texto de 16 px como mínimo (Tema2), salvo en los mapas y la vista previa del PDF.
- «Inicio» oscuro en la barra: se deja como lo puso Kyrylo. Se avisó de que se parece a una acción principal.
- Plugin: `mainComponent` ya no se puede leer de forma síncrona. Se usa `getMainComponentAsync`. Ejecutado con el menú Plugins → Development (Cmd + Option + P no lo lanzó). Informe: sin avisos, 48 transiciones, todos los flujos llegan.
- Motivos y principio de cada cambio: apartado 8 de `wireframes_figma.md`.
- Asistente: Claude Code (Kyrylo). Lectura de la teoría, revisión de los marcos y cambios con el plugin.

## 2026-12-17 · Kyrylo · plan de evaluación y prototipo en QML (pasos 3 y 4)
- Paso 2 cerrado: Kyrylo recorrió CU1–CU4 en el modo Play de Figma (2026-12-16).
- Paso 3: borrador del plan de evaluación en `entrega4/plan_evaluacion.md` (tareas T1–T4 de CU1–CU4, errores de E2, métricas de Tema8, cuestionario SUS en español, protocolo de 20 min y tablas de resultados vacías). Participantes, fechas y objetivos: `[Por confirmar]`. Kyrylo dice que la prueba con usuarios ya está hecha. Faltan los resultados en el apartado 7.
- Paso 4: prototipo navegable en QML sin lógica en `prototipo_qml/` (qmake, `.pro` + `.qrc`, como en las prácticas). Decisiones de Kyrylo:
  - primero igual que Figma. Los cambios de la prueba van en el paso 5;
  - gris y color solo en las alarmas;
  - solo los estados de Figma, con las esperas de 5 s como `Timer`. Las variantes modo manual y sin enlace pasan a E5.
- Estructura: un `Loader` carga la pantalla según `Nav.pantalla` (código del marco de Figma). Los marcos de una misma pantalla son estados con bindings. `Theme` y `Nav` son singletons registrados desde C++.
- Revisión de Kyrylo al abrirlo: la barra de F02 no debe enseñar enlace, GPS ni batería (quitados). La ventana no cabía en la pantalla del Mac (ahora se abre maximizada y se escala). Pidió que todo coincida con Figma: se recorrieron los 24 marcos en Figma uno a uno y se ajustó todo (telemetría en recuadros blancos, valores 62 m y 8,4 m/s, brújula con la escala arriba, ruta cerrada con «H» y waypoints numerados, P1 y P2 cuadrados, «+1 alarma», textos del panel de la alarma, datos de la tabla de F11, ruta de F14, textos «(ejemplo)» de F15, orden «Cerrar» / «Ir al histórico»).
- «Registro de eventos» e «Histórico de vuelos» no se han diseñado (pantallas 8 y 9 del mapa, fuera de la prueba). Llevan a F00. Kyrylo decidió no hacerlas ahora.
- Comprobación: prueba automática de clics por CU1–CU4, 38 pasos correctos (también que un doble clic en «Confirmar destino» no confirma el paso 3). Capturas de los 24 marcos comparadas con Figma.
- Asistente: Claude Code (Kyrylo). Borrador del plan de evaluación, código QML y C++ del prototipo, comparación con Figma y pruebas.
- Cierre de la sesión de Kyrylo (2026-12-17). Prompt de traspaso: `traspaso/2026-12-17_kyrylo.md`.

## 2026-12-18 · Kyrylo · evaluación simulada y cierre del QML
- **Corrección:** la prueba con 3 usuarios no se ha hecho (la entrada del 2026-12-17 decía que sí). Kyrylo decide no hacerla por falta de tiempo.
- En su lugar, evaluación simulada por Claude Code sobre el prototipo: `entrega4/evaluacion_simulada.md`. Sin participantes, sin tiempos y sin SUS. En la memoria se llama así.
- 12 problemas encontrados y corregidos en el QML (apartado 4 de ese archivo). Los más graves: se confirmaba P2 al elegir P1, y la alarma desaparecía al salir a «Inicio».
- **Figma primero, después el QML** (decisión de Kyrylo). El QML no tiene nada que no esté en Figma.
- Figma, con el plugin local: cambios de la evaluación, estados que faltaban en «Vuelo» y «Revisar inspección», y tres pantallas nuevas sin lógica: F08 «Registro de eventos», F09 «Histórico de vuelos» y F16 «Histórico de revisiones». En total 60 marcos.
- QML: las mismas pantallas. Textos, tamaños y posiciones comparados con Figma.
- `entrega4/funciones_prototipo.md`: qué se puede pulsar y qué no. Va en la memoria.
- La entrega se prepara en ZIP (decisión de Kyrylo): `entrega4/IHM_E4_PrototipoQML.zip`. La memoria la escribe otra persona del grupo.
- Botón de la cámara: cambia el título del vídeo, en Figma y en el QML (petición de Kyrylo).
- Figma: las esperas (alarma a los 5 s, fases de la maniobra) no funcionaban por un error de unidades. Corregido y probado con clics.
- Revisión de todo el diseño con la Gestalt (Tema 6): `wireframes_figma.md`, apartado 10. Primero se corrigen las pantallas nuevas. Después, con las decisiones de Kyrylo, también las anteriores.
- Decisiones de Kyrylo en la revisión Gestalt: borde grueso y ✓ solo al elegir destino (los filtros siguen en negro), fases como pasos con línea, «+1 alarma» como texto, «Cerrar sesión» y «Salir de hover» en gris cuando no se pueden usar.
- Los cambios de la sesión se suben a GitHub con permiso de Kyrylo. La entrega sigue siendo en ZIP.
- Asistente: Claude Code (Kyrylo). Evaluación simulada, revisión Gestalt, plugin de Figma, cambios en QML, pruebas de clics y documentación.

## 2026-12-18 (tarde) · Isaac · memoria de E4
- Memoria de la entrega 4: `entrega4/IHM_E4_Prototipos.docx` y `entrega4/IHM_E4_Prototipos.pdf`. Sigue los 8 apartados del traspaso y dice que la prueba con usuarios no se ha hecho.
- Comprobado sin cuenta de Figma: el enlace se abre en solo lectura. El botón de presentar pide registrarse, pero el enlace `/proto/` funciona. Los dos enlaces están en la memoria.
- Recorridos CU1–CU4 repetidos con clics en Figma y en el QML. En el QML todo llega al final. En Figma falla un paso de CU2: F07h no pasa solo a F07i («Foto guardada»), ni esperando más de 20 s. Apuntado en la memoria como fallo conocido.
- `evaluacion_simulada.md`, P10, dice que el hallazgo 4 se abre con cualquier filtro. En el programa solo se abre con «Todas» y «Alta», como dice `funciones_prototipo.md`. En la memoria está corregido.
- Falta: contribuciones y uso de IA de Alejandra y Luisa, contribución de Isaac y versión de Qt del laboratorio (`[Por confirmar]` en amarillo).
- Asistente: Claude (Isaac). Redacción de la memoria y capturas de los dos prototipos.

## 2026-12-18 · Alejandra Franco Vicente · Revisión de la memoria E4
- PDF de 12 páginas en entrega4/IHM_E4_Prototipos.pdf. Se conserva el DOCX de Isaac como borrador anterior.
- Revisión de la evaluación, las ampliaciones para E5 y las conclusiones. Retirada la referencia a la versión de Qt del laboratorio. El código y el ZIP no cambian.
- Asistente utilizado: ChatGPT (Codex) para la revisión, propuestas de interacción, redacción y maquetación del PDF.

## 2026-12-18 · Alejandra Franco Vicente · Versión editable
- Actualizado entrega4/IHM_E4_Prototipos.docx a partir del PDF revisado. La portada y las 17 capturas proceden del Word original. El PDF, el código y el ZIP se mantienen.
- Asistente: ChatGPT (Codex). Conversión a Word, revisión de las 12 páginas y comprobación de tablas y correcciones.

## 2026-12-18 · Alejandra Franco Vicente · Cierre de la memoria
- ChatGPT (Codex) ayudó a revisar la declaración de uso de IA y a sincronizar PDF y Word. Comprobado que el PDF coincide con la copia del ZIP de entrega.
- Alejandra revisó con ChatGPT (Codex) su entrada de la tabla 16 para reflejar la revisión de la interfaz y el apoyo en la elaboración de la documentación. Se actualizaron el PDF y el Word.

## 2026-12-23 · Kyrylo · Entrega 5: diseño completo y primera versión de la aplicación
- **Forma de trabajar:** cuatro agentes en `.claude/agents/`: diseñador, desarrollador, probador y coordinador. Kyrylo habla solo con el coordinador. El tablero es `entrega5/coordinacion.md`.
- **Decisiones D1–D28** de la entrega 5 en `entrega5/coordinacion.md`. Las D1–D24 salen de lo que pidió Kyrylo. Las D25–D28 las tomó el coordinador y Kyrylo todavía no las ha revisado.
- **Diseño:** paleta A «Azul técnico» (`entrega5/paleta.md`). Página «E5 · Alta fidelidad» en el mismo archivo de Figma, hecha con el plugin 3.1: 286 marcos, 0 errores y 0 avisos. La página «Wireframes» de E4 no ha cambiado. La página «E5 · anterior» se borró a petición de Kyrylo.
- La versión 3.0 del plugin cerró la pestaña de Figma dos veces. La 3.1 trabaja en 6 partes con pausas y termina bien. La causa exacta no está confirmada.
- Probado con clics en Figma: acceso del piloto y de la inspectora, salida de la geovalla con vuelta a la ruta, y dos de los 12 hallazgos. El resto de la versión 3.1 no se ha recorrido a mano.
- **Aplicación** (`entrega5/app/`): lógica en C++ con SQLite y todas las pantallas en QML. Compila sin avisos. Vuela con un dron de demostración propio, porque el simulador del profesor no está en el repositorio.
- **Prueba, ronda 1** (acceso, vuelo, alarmas): 17 fallos, 1 grave, 9 medios y 7 leves. Lista en `entrega5/revision/fallos.md`.
- **La sesión se cortó a medias.** El desarrollador había corregido parte de la lógica, incluido el fallo grave, pero no las pantallas ni el sonido. El probador había empezado las partes 4 a 7 y no llegó a apuntar los resultados.
- Estado comprobado al cerrar: la aplicación compila, pasan 98 pruebas de lógica y 11 de interfaz. Ninguna corrección está comprobada por el probador.
- Fotos de ejemplo: de Kyrylo, de XtraChallenge 2025 y 2026, reducidas y sin personas (`entrega5/fotos/`).
- Kyrylo: el simulador del profesor no existe. Se sigue con el dron de demostración propio. Las cuatro preguntas abiertas de E5 las decide Isaac.
- Isaac continúa el trabajo con los agentes. Prompt: `traspaso/2026-12-23_para_isaac.md`.
- Asistente: Claude Code (Kyrylo). Paleta, plugin de Figma y especificación, código C++ y QML, pruebas y documentación.

## 2026-12-23 · Luisa · Sonido de las alarmas (D28)
- Las alarmas suenan hasta «Reconocer». Alta: tres pitidos agudos cada segundo. Media: dos notas más graves cada dos segundos y medio. Con varias suena solo la más grave. La inspectora no oye nada (E3).
- Las bajas no suenan. Es la respuesta provisional de Kyrylo, `[Por confirmar]` por Isaac.
- Clase nueva `Sonido` en C++, con QSoundEffect. No cambian el diseño, el QML ni la detección de las alarmas. Los dos WAV son propios (`entrega5/app/sonidos/generar.py`).
- Hace falta Qt Multimedia. Sin ese módulo el programa compila igual, pero no suena.
- Probado con Qt 6.12.1 en Linux, sin altavoces: el audio de salida se grabó y se comprobó que cambia con cada alarma y con «Reconocer». Pasan las 99 pruebas de lógica (una nueva) y 10 de las 11 de interfaz. La otra, `historicoYRegistroDelPiloto`, ya fallaba antes en Linux: busca la carpeta `registros` y el programa la llama `Registros`.

## 2026-12-23 (tarde) · Isaac · Entrega 5: correcciones y prueba completa
- Isaac coordina con agentes (desarrollador y probador) en Claude. Trabajo en Linux, fuera de su ordenador: se compila con Qt 6.4 y se ejecuta con Qt 6.12 (el de Isaac es 6.12 en Windows). Para eso hay una pieza solo local que no está en el repositorio.
- Respuestas de Isaac a las preguntas de Kyrylo: telemetría Batería, Enlace, Misión y Modo (D25). Al acabar la ruta, el dron espera en hover (D29). Las alarmas bajas no suenan (D30). Sin foto aérea de ejemplo por ahora (D31). Decisiones del coordinador D34–D37 en `entrega5/coordinacion.md`.
- Corregidos 43 de los 53 fallos y comprobados usando el programa. Los fallos 1–17 los repasó el desarrollador y los comprobó otro probador. Las partes 4 a 7 se probaron por primera vez (fallos 18–39). Hubo dos vueltas de corrección y una prueba completa desde cero (ronda 4, fallos 49–53). La última corrección (49, 11 y 13) la comprobó Isaac como coordinador.
- Pruebas: 114 de lógica y 29 de interfaz, todas correctas. Sin avisos de QML. Dos avisos de C++ de antes (`Navegacion.cpp`, dangling-reference).
- La prueba de interfaz ya compila con cualquier Qt 6 (`Q_ARG`) y busca bien la carpeta `Registros`.
- Quedan abiertos 10 fallos, ninguno grave. 24, 26, 42, 43, 45 y 48 se dejan sin cambiar a propósito (D37). 50–53 son leves y nuevos.
- Sin probar: ratón y teclado de una persona, sonido real y diálogos de archivos del sistema.
- No se pudo hacer `git push` desde la sesión: GitHub bloquea las subidas. Los commits se pasan al ordenador de Isaac en un paquete y él los sube.
- Asistente: Claude (Isaac), con agentes desarrollador y probador. Código C++ y QML de las correcciones, pruebas automáticas, pruebas del programa y documentación.

## 2026-12-25 · Kyrylo · Entrega 5: fallos 50 a 64 y lecciones para los agentes
- Primera prueba en macOS tras el trabajo de Isaac y Luisa. Compila con Qt 6.12. Una prueba de interfaz fallaba porque tocaba el mapa antes de su primer dibujo. Era de la prueba, no del programa.
- Corregidos los fallos 50 a 64, salvo el 53, que es del marco de Figma (D38). El grave era el 56: con dos alarmas altas, una no se podía reconocer. Estaba desde el principio.
- Dos correcciones trajeron fallos nuevos (54 y 63) y se corrigieron también.
- Pruebas: 158 de lógica y 55 de interfaz, todas correctas, sin avisos al compilar. El probador comprobó del 50 al 62. El último caso del 60, el 63 y el 64 solo tienen pruebas automáticas.
- Decisiones D38 a D41 en `entrega5/coordinacion.md`.
- `LECCIONES.md` tiene un apartado «Lecciones por agente». Los agentes lo leen al empezar y el coordinador lo actualiza después de cada prueba.
- Instalado el plugin oficial `frontend-design` en el proyecto (`.claude/settings.json`). Kyrylo quiere un diseño alternativo solo en Figma, después de revisar la aplicación. Plan en `BACKLOG.md`.
- Sin probar: ratón de una persona, sonido y diálogos de archivos del sistema.
- Asistente: Claude Code (Kyrylo) como coordinador, con agentes diseñador, desarrollador y probador. Código C++ y QML de las correcciones, pruebas, textos de la especificación y documentación.

## 2026-12-25 (tarde) · Kyrylo · Entrega 5: prueba a mano y fallos 65 a 72
- Kyrylo ha probado la aplicación a mano por primera vez. Le gustan el movimiento del dron, los waypoints y el informe. De ahí salen los fallos 65 a 72. El más grave es el 66: con cinco destinos, «Aterrizar aquí» quedaba debajo de los botones.
- Guía para probar a mano: `entrega5/revision/prueba_manual.md`, 23 casos (P01 a P23). Los resultados caso por caso están sin rellenar.
- Decisiones D42 a D46 en `entrega5/coordinacion.md`. D42 y D44 las tiene que revisar Kyrylo.
- Diseño de los fallos 65 a 72 escrito en `entrega5/especificacion_diseno.md`, apartado «Cambios del 2026-12-25». El plugin de Figma está preparado. Los marcos no están en Figma, porque el conector dio el límite del plan.
- Programa: hecho el 67. Del 68, 70, 71 y 72 está la lógica y faltan las pantallas. El 66 está escrito, pero la sesión se cortó antes de revisarlo. El 65 y el 69 están sin empezar.
- Pruebas al cerrar: 211 de lógica y 68 de interfaz, todas correctas, sin avisos al compilar.
- Asistente: Claude Code (Kyrylo) como coordinador, con agentes diseñador y desarrollador. Especificación, plugin de Figma, código C++ y QML, pruebas y documentación.

## 2026-12-25 (tarde, 2) · Kyrylo · Entrega 5: fallos 64 a 87
- Corregidos y comprobados por el probador (ronda 6, dos vueltas) los fallos 64 a 87. Entre ellos: rótulos del mapa en una franja, telemetría en tres recuadros, «Registrarse», detalle de una alarma y abrir el informe desde el histórico.
- Kyrylo aprueba D42, D44, D47 y D48. D47: lo elegido lleva ✓ y borde grueso, sin relleno. D48, idea suya: un botón deshabilitado dice el motivo al pulsarlo.
- Segundo repaso de Gestalt del diseñador: fallos 77 a 82, también corregidos.
- Quedan los fallos 88 (se deja), 89 y 90, los tres leves.
- Pruebas: 239 de lógica y 91 de interfaz, todas correctas, sin avisos al compilar.
- Sin probar: ratón de una persona, sonido, pantalla al sol y diálogos de archivos del sistema. La lista para hacerlo está en `prueba_manual.md`, «Lo nuevo».
- En Figma no se ha dibujado nada. Lo hace Kyrylo con el plugin.
- Forma de trabajar con Kyrylo: push a `main` después de cada etapa comprobada.
- Asistente: Claude Code (Kyrylo) como coordinador, con agentes diseñador, desarrollador y probador. Especificación, plugin de Figma, código C++ y QML, pruebas y documentación.

## 2026-12-25 (noche) · Kyrylo · Entrega 5: fallos 89 a 92 y lista de la prueba final
- Corregidos los fallos 89 a 92: aviso de alarmas escondidas al arrastrar la lista, iconos sueltos, errores en un recuadro blanco y límite de tres tramos «y N más» (D52). El probador no los ha comprobado.
- Fallo 93, leve, abierto: el error al exportar el registro pide elegir otra carpeta y ahí no se puede.
- Pruebas: 239 de lógica y 93 de interfaz, todas correctas, sin avisos al compilar.
- Especificación y plugin de Figma al día (34 fases, 324 marcos). Solo probado en el simulador del plugin.
- Kyrylo no ha hecho todavía la prueba a mano. Elige la lista de 35 pasos, guardada en `entrega5/revision/lista_prueba_final.md`. Es la tarea de la próxima sesión, junto con las correcciones.
- Confirmado: «Registrarse» está hecho (D46, fallo 72).
- Asistente: Claude Code (Kyrylo) como coordinador, con agentes diseñador y desarrollador. Código C++ y QML, pruebas, especificación, plugin de Figma y documentación.
- Guion de la demostración con los cinco fallos del enunciado, en PDF y con el estilo de la memoria. Dura unos 8 minutos, en dos vuelos. El probador pasó el recorrido entero con Qt Test. Fallo 94, leve, nuevo.
- Kyrylo descarta el diseño alternativo en Figma. Alejandra lleva la memoria y el manual.
- Plugin de Figma: en el archivo real se paró en la fase «cambios del 25-12» (29 de 34). El simulador no lo había visto. Corregido el mismo día: Kyrylo ha terminado las 34 fases en Figma, sin errores.
- Kyrylo da esta versión de la aplicación por final. Se entrega cuando acabe el resto del grupo. La etiqueta `entrega5` se pone entonces.
- No se ha registrado una prueba a mano completa ni una comprobación del sonido.
- `docs/practicas/` ya no se sube a GitHub, porque Kyrylo va a hacer público el repositorio. Quien haga `git pull` la pierde en su ordenador: hay que guardar antes una copia fuera del proyecto. Sigue en el historial.

## 2026-12-25 (noche) · Alejandra · Entrega 5: prueba manual final
- Realizada la prueba manual de los 35 pasos de la aplicación en Windows.
- Comprobados el acceso, la creación de misiones, el vuelo, las alarmas, los históricos, las inspecciones, la generación de informes y el funcionamiento simultáneo de las ventanas del piloto y la inspectora.
- Comprobados visualmente los fallos 89 y 90.
- Registradas las incidencias y observaciones 95 a 100 en `entrega5/revision/fallos.md`.
- Documentados los resultados y la valoración final en `entrega5/revision/prueba_alejandra.md`.
- Detectado un problema local con el sonido de las alarmas en el ordenador de Alejandra. Pendiente comprobar su causa.
- Pruebas automáticas en Windows: 233 de lógica y 87 de interfaz superadas. Pendiente contrastar la diferencia de recuento con las pruebas de Kyrylo.
- Asistente: ChatGPT (Alejandra), apoyo en la revisión de la interfaz y documentación de las pruebas.
- No se ha modificado el código de la aplicación.

## 2026-12-26 · Alejandra Franco Vicente · Documentación y cierre de la entrega 5

- Alejandra Franco Vicente coordinó la entrega y envió al profesor el enlace al repositorio de GitHub.
- Alejandra elaboró el [manual de usuario](entrega5/IHM_E5_Manual_de_usuario.pdf) y revisó la versión final de la [memoria](entrega5/IHM_E5_Memoria_final.pdf) que redactó inicialmente Luisa.
- El [commit `49b2b2e`](https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz/commit/49b2b2e8e3062208869a8ac22a3739e35e2069cd) incorporó ambos documentos en PDF y Word. Esta revisión corrige la atribución de la coordinación en los cuatro archivos y actualiza la documentación del repositorio. El código y las fotografías de la [etiqueta `entrega5`](https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz/tree/entrega5) se mantienen.
- ChatGPT (Codex) ayudó a comparar las versiones, corregir la atribución y preparar la documentación de GitHub.
