# BACKLOG — tareas abiertas

## Organización
- [ ] Preguntar al profesor qué apartados de Volere entran en la versión «reducida».
- [ ] Saber las fechas de las entregas y conseguir las rúbricas.
- [x] Repositorio de GitHub conectado (2026-12-15). README en español añadido.
- [x] Forma de trabajar: por turnos, con aviso en el chat del grupo al empezar y al terminar (2026-12-15).

## Entrega 1. Especificación de requisitos (15 %) — entregada
- [ ] Preguntar al profesor (cliente) las 9 cuestiones abiertas: órdenes del simulador, frecuencia de la telemetría, origen del vídeo y las fotos, geovallas, varios drones, administrador, reserva de batería, categoría UAS, firma del PDF.

## Entrega 3. Diseño conceptual (15 %) — entregada (pendientes solo como referencia)
- [x] Objetos de tarea: tabla final aprobada el 2026-12-09.
- [ ] La parte 1 «Planificación de la misión» no tiene caso de uso concreto en E2. Ruta, Waypoint y Geovalla tienen origen D. Decidir: añadir un caso de uso corto de planificación o explicarlo.
- [ ] El PDF final de E1 no tiene ID de requisitos (RF-01…). Añadirlos en «Cambios respecto a entregas anteriores» para que las referencias a RF se puedan comprobar.
- [ ] Las alarmas de altitud y desviación de la ruta no están en E1 y el simulador no las provoca. Citarlas en «Cambios».

## Entrega 4. Prototipos (15 %) — entregada. Coordinadora: Alejandra Franco
- [ ] Kyrylo: compartir el archivo de Figma con todo el grupo (permiso de edición).
- [ ] Todos los textos de Figma y QML en español.
- [ ] Kyrylo: mandar al grupo `guia/Guia_rapida.pdf` y `traspaso/2026-12-16_kyrylo_2.md`.
- [ ] Alejandra: conectar GitHub en ChatGPT para que Codex pueda trabajar con el repositorio.
- [x] `MASTER_PROMPT_ClaudeCode.md` borrado. Sus pasos están en `entrega4/plan_E4.md`.
- [x] Paso 1: mapa de pantallas (`entrega4/mapa_pantallas.md`, 2026-12-15).
- [x] Paso 2: especificación de wireframes y transiciones (`entrega4/wireframes_figma.md`, 2026-12-15). Pantallas de prioridad alta y una versión simple de la 10, 24 marcos.
- [x] Figma: 24 marcos, F07a2 y transiciones hechos con el plugin local `entrega4/plugin_figma/` (2026-12-15). Flujos: CU1 (F01), CU2 (F07a), CU3 y CU4 (F01-I).
- [x] Verificación de las transiciones con el plugin: sin avisos, 48 transiciones, todos los flujos llegan (2026-12-15).
- [x] Revisión de Kyrylo como usuario: telemetría en grupos, vídeo grande, barra PNR, «Inicio» a la izquierda, selector de rol, F02, F10 y F11d (2026-12-15).
- [x] Revisión de F14 por Kyrylo: subtítulo «Prioridad del hallazgo:» y marcadores negros = entran en el filtro (2026-12-16).
- [x] Revisión con la teoría (Gestalt, Nielsen, Wickens, ISA-101) y ajustes de Kyrylo como piloto: grupo «Dron» en la telemetría, barra PNR desde la marca, mapa alineado con el vídeo, zoom dentro del mapa, panel del asistente a la derecha del mapa, «Paso 1/2 de 3», «Confirmar destino», navegador en la barra, nombre y misión junto a «Cerrar sesión», modo de vuelo en la telemetría (2026-12-16).
- [x] Kyrylo recorre CU1–CU4 en el modo Play de Figma. Paso 2 cerrado (2026-12-16).
- [x] F07c: la selección cambia al pulsar P1 o «Aterrizar aquí» (2026-12-18).
- [ ] Grupo: revisar los marcos de Figma dibujados por Claude Code.
- [x] Revisión Gestalt aplicada en todas las pantallas (`wireframes_figma.md`, apartado 10, 2026-12-18).
- [ ] Documento de E4, apartado «Cambios»: explicar los cambios de «Vuelo» respecto a E2/E3 (tabla en `wireframes_figma.md`, apartado 8). Entre ellos: modo manual en vuelo, hover con la alarma, geovalla como zona permitida (cambia ALM-06), cámara con la emisora, telemetría en grupos y los cambios de la revisión de Kyrylo (barra de estado, inicio de sesión, F02, F11d) y de la revisión con la teoría del 2026-12-16 (navegador, modo en la telemetría, panel del asistente).
- [ ] En la prueba con usuarios, comprobar dos riesgos: el mapa se mueve al centro cuando sale el panel de la alarma (ISA-101) y el piloto puede salir de «Vuelo» con el navegador durante la misión.
- [ ] En el QML, un color de acento propio solo para alarmas y acciones principales (regla 60-30-10). En baja fidelidad el negro hace de texto y de acento.
- [x] Paso 3: borrador del plan de evaluación (`entrega4/plan_evaluacion.md`, 2026-12-16).
- [x] Revisión del PDF de E4 por Alejandra. DOCX actualizado con el contenido del PDF.
- [ ] Confirmar con Luisa su contribución y uso de IA antes de entregar en PoliformaT.
- [x] Memoria de E4 escrita, con huecos por confirmar (Isaac, 2026-12-18).
- [ ] Figma: F07h no pasa solo a F07i («Foto guardada»). Poner la espera de 5 s. Después, quitar el fallo conocido de la memoria (apartados 3 y 6.4).
- [ ] La prueba con ≥3 usuarios no se ha hecho. Solo hay evaluación simulada (`entrega4/evaluacion_simulada.md`). En la memoria se dice así.
- [x] «Salir de hover» con la alarma activa: en gris (Kyrylo, 2026-12-18).
- [ ] Entrega 5: cómo se ve la segunda alarma («+1 alarma»).
- [x] Cambios del 2026-12-18 en Figma y en el QML. Pantallas F08, F09 y F16 (2026-12-18).
- [x] Memoria: incluir las tablas de `entrega4/funciones_prototipo.md`.
- [ ] Prototipo de baja fidelidad en Figma (navegable), evaluado con ≥3 usuarios.
- [x] Prototipo navegable en QML sin lógica (`prototipo_qml/`, 2026-12-17). Igual que Figma (24 marcos comparados uno a uno), con color en las alarmas. Prueba de clics CU1–CU4 correcta.
- [ ] Grupo: abrir el prototipo QML y revisarlo (instrucciones en `prototipo_qml/README.md`).
- [x] «Registro de eventos» e «Histórico de vuelos» (pantallas 8 y 9). Hechas sin lógica (2026-12-18).
- [x] Paso 5: cambios en el QML tras la evaluación simulada (2026-12-18).
- [x] Etiqueta git `entrega4` puesta y publicada. Apunta a la versión final de la memoria, `16139dd` (comprobado 2026-12-21).
- [x] Comprobar en una ventana de incógnito que el enlace de Figma se abre sin cuenta («Anyone with the link → can view»).
- [x] Entrega 4 subida a PoliformaT (confirmado por Kyrylo, 2026-12-21).
- [ ] Variantes de «Vuelo» modo manual y sin enlace (ALM-03): Kyrylo decidió (2026-12-17) que el QML sea solo como Figma. Pasan a E5.
- [x] Lista de cambios tras la evaluación (`entrega4/evaluacion_simulada.md`, apartado 4).
- [ ] Averiguar la versión de Qt del laboratorio (en casa de Kyrylo, 6.12.0). No usar nada más nuevo.
- [ ] (para E5) Instalar Qt Location y Qt Positioning con MaintenanceTool.

## Entrega 5. Aplicación (30 %) — entregada

**Alejandra Franco Vicente**, coordinadora de la entrega 5.

### Documentación

- [x] Luisa redactó la primera versión de la memoria y Alejandra hizo la revisión final. [Memoria en PDF](entrega5/IHM_E5_Memoria_final.pdf) · [Word](entrega5/IHM_E5_Memoria_final.docx)
- [x] Alejandra elaboró el manual para los perfiles de piloto e inspectora. [Manual en PDF](entrega5/IHM_E5_Manual_de_usuario.pdf) · [Word](entrega5/IHM_E5_Manual_de_usuario.docx)
- [x] Los apartados 2, 4.3, 9 y 10 de la memoria documentan los cambios respecto a la entrega 4, el simulador propio, las contribuciones y el uso de IA.
- [x] Kyrylo preparó el [guion de demostración](entrega5/IHM_E5_Guion_demostracion.pdf) de los cinco fallos simulados en dos vuelos. El recorrido se comprobó con Qt Test.

### Diseño, aplicación y pruebas

- [x] Kyrylo completó las 34 fases de diseño en Figma y desarrolló la lógica en C++ y la interfaz en QML. Los históricos de alarmas y eventos se guardan en SQLite.
- [x] Isaac revisó las [decisiones de diseño](entrega5/coordinacion.md), corrigió incidencias y comprobó el recorrido completo de la aplicación.
- [x] Luisa implementó los avisos sonoros y comprobó la salida de audio en Linux mediante una grabación.
- [x] El equipo realizó seis rondas de revisión. Corrigió los fallos 89 a 92 y añadió pruebas automáticas.
- [x] Alejandra realizó y repitió las [pruebas en Windows](entrega5/revision/prueba_alejandra.md), tomó capturas del recorrido de 35 pasos y comprobó las dos ventanas, los históricos y las exportaciones.
- [x] Alejandra verificó visualmente las correcciones 89 y 90 y registró las [observaciones 95 a 100](entrega5/revision/fallos.md).

### Entrega al profesor

- [x] Alejandra Franco Vicente coordinó la entrega y envió al profesor el enlace al repositorio de GitHub.
- [x] La [etiqueta `entrega5`](https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz/tree/entrega5) identifica la revisión `eecd23c`. El [commit `49b2b2e`](https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz/commit/49b2b2e8e3062208869a8ac22a3739e35e2069cd) incorporó la primera versión de los documentos a `main`.

### Comprobaciones pendientes

- [ ] Revisar visualmente las correcciones 91 y 92 y comprobar las incidencias 93 y 94.
- [ ] Investigar el sonido en Windows y valorar las demás observaciones de la [prueba final](entrega5/revision/fallos.md).
- [ ] Contrastar los recuentos de pruebas automáticas y completar las validaciones del apartado 7 de la memoria.

<details>
<summary>Historial de tareas y decisiones previo a la entrega</summary>

El listado siguiente conserva el estado anterior a la revisión final. Las tareas actualizadas figuran en el resumen de arriba.

Estado y decisiones: `entrega5/coordinacion.md`. Fecha límite: hoy, 2026-12-23, según Kyrylo, que dice que no es importante.

Siguiente, por este orden:
- [x] Fallos 1 a 49 corregidos y comprobados, salvo los que se dejan sin cambiar (Isaac, 2026-12-23).
- [x] Sonido de las alarmas (D28) (Luisa, 2026-12-23). Falta oírlo en un ordenador con altavoces e instalar Qt Multimedia donde no esté.
- [x] F15a, F14 y F08: ya estaban hechos (comprobado, 2026-12-23).
- [x] Probar otra vez las partes 1 a 3 (ronda 3, 2026-12-23).
- [x] Probar las partes 4 a 7 (ronda 2, 2026-12-23).
- [x] Prueba completa con Qt Test, sin pantalla (ronda 4, 2026-12-23).
- [ ] Probar en un ordenador de verdad con ratón, teclado, sonido y los diálogos de archivos del sistema: va dentro de `lista_prueba_final.md`. Aparte, compilar con el Qt del laboratorio.
- [x] Fallos 50 a 64 corregidos, menos el marco de Figma del 53 (Kyrylo, 2026-12-25).
- [x] Repetidos los guiones `r5b_*` de los fallos 60, 63 y 64 (ronda 6, 2026-12-25). Se corrigieron al final y solo tienen pruebas automáticas.
- Figma, lo que queda fuera de la entrega (diseñador, 2026-12-25): los dos puntos siguientes. Ya funciona en el programa y solo falta el dibujo. El aviso de F06 y el orden de la telemetría ya están en el plugin.
- [ ] Figma, por el diseño que falta: cámara fija en F07-03c, diálogos de rutas vacíos (F03-N, F04, F04-I y F12, con y sin ruta), F14 sin hallazgos y con el filtro vacío, F15a sin hallazgos, y el aviso de F06 (fallo 64), cuyo sitio falta confirmar.
- [ ] Figma, marcos que no cuadran con el programa: volver a casa desde fuera de la zona (F07-06cC), «Seguir volviendo a casa» (F07-03c) y la última orden en F07-03a y F07-03b.
- [x] Fallos 65 a 72 programados y comprobados por el probador (2026-12-25).
- [x] Fallos 73 a 82 programados y comprobados por el probador (D47 a D50, 2026-12-25).
- [ ] Repaso de Gestalt de las pantallas que faltan. Se han mirado 16. Principios del Tema 6: proximidad, similitud, figura y fondo, continuidad, pregnancia y cierre.
- [x] Prueba del probador de los fallos 65 a 87 (ronda 6, dos vueltas, 2026-12-25).
- [ ] **SIGUIENTE SESIÓN:** prueba a mano de Kyrylo con `entrega5/revision/lista_prueba_final.md` (35 pasos, una hora). Apuntar los fallos desde el 94 y corregirlos en la misma sesión.
- [ ] Fallos 93 (texto del error al exportar el registro, F08) y 94 (alarma de más al volver de la geovalla), leves.
- [x] Fallos 89 a 92 corregidos, con pruebas automáticas (2026-12-25). Falta el probador y mirar el 90 en una pantalla real. El 88 se deja (D51).
- [x] Marcos de los fallos 65 a 91 en Figma, con el plugin: 34 de 34 fases, sin errores (Kyrylo, 2026-12-25).
- [x] Registro: cualquiera puede ser inspector y la contraseña tiene 8 caracteres como mínimo (Kyrylo, 2026-12-25, D46).
- [ ] Decidir en el grupo: aviso cuando una alarma se cierra sola, aviso si un punto de emergencia está muy lejos, texto cuando no hay ruta ni zona para poner un hallazgo, y si se puede firmar un informe sin hallazgos.
- [ ] Decidir en el grupo (D37): punto de emergencia fuera de la geovalla (24), ALM-07 antes de ALM-06 (42), aviso de fin de ruta (45), batería al quitar una situación (48). Confirmar con el diseño D35 y D36.
- [ ] Figma: poner el orden de la telemetría como en E4 (D25), si Kyrylo está de acuerdo.
- [ ] Diseño que falta: borrar la firma, borrar la geovalla o un punto de emergencia, crear un sector y avisar de un comentario sin guardar.
- [ ] Simulador: Kyrylo dice que el del profesor no existe (2026-12-23). Se usa el dron de demostración propio. Explicarlo en la memoria, porque el enunciado habla de un simulador.
- [ ] Fuente de los mapas offline. Ahora se guarda un terreno de ejemplo. `[Por confirmar]`
- [ ] Umbrales de `entrega5/app/logica/Umbrales.h`. `[Por confirmar]`
- [ ] Manual de usuario breve.
- [x] Guion de la demostración con fallos provocados: `entrega5/IHM_E5_Guion_demostracion.pdf` (2026-12-25). Recorrido entero comprobado con Qt Test. Falta ensayarlo una persona, con sonido.
- [ ] Apartado «Cambios respecto a entregas anteriores» y declaración de uso de IA.
- [ ] **Para entregar:** memoria final de Alejandra, con el manual y la declaración de IA. Después, etiqueta git `entrega5` y subida a PoliformaT.

Preguntas para Isaac (Kyrylo se las deja, 2026-12-23):
- [x] ¿Vale el orden Batería, Enlace, Misión y Modo? Sí (Isaac).
- [x] Al acabar la ruta, el dron espera en hover (Isaac).
- [x] Las alarmas bajas no suenan (Isaac).
- [x] «Añadir imagen del mapa»: sin foto aérea por ahora (Isaac).

Hecho:
- [x] Diseño en alta fidelidad en Figma, con el plugin 3.1 (2026-12-23).
- [x] Lógica en C++ con SQLite y todas las pantallas en QML, primera versión (2026-12-23).
- [x] Histórico de alarmas y eventos en SQLite (2026-12-23).

Diseño alternativo en Figma: descartado por Kyrylo (2026-12-25). No se hace.

</details>

## Defensa (10 %)
- [ ] Reflexión de 1 página «qué haría distinto».
- [ ] Preparar preguntas sobre todas las partes y las decisiones de diseño.
