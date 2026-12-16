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

## Entrega 4. Prototipos (15 %) — en curso, fecha límite viernes 2026-12-18. Coordinadora: Alejandra Franco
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
- [ ] **Siguiente:** Kyrylo recorre CU1–CU4 en el modo Play de Figma y dice qué falla. Con eso se cierra el paso 2.
- [ ] (opcional) F07c: que la selección cambie al pulsar P1 o «Aterrizar aquí» (variantes de componente con «Change to»). Ahora la selección de P2 es fija.
- [ ] Grupo: revisar los marcos de Figma dibujados por Claude Code.
- [ ] Documento de E4, apartado «Cambios»: explicar los cambios de «Vuelo» respecto a E2/E3 (tabla en `wireframes_figma.md`, apartado 8). Entre ellos: modo manual en vuelo, hover con la alarma, geovalla como zona permitida (cambia ALM-06), cámara con la emisora, telemetría en grupos y los cambios de la revisión de Kyrylo (barra de estado, inicio de sesión, F02, F11d) y de la revisión con la teoría del 2026-12-16 (navegador, modo en la telemetría, panel del asistente).
- [ ] En la prueba con usuarios, comprobar dos riesgos: el mapa se mueve al centro cuando sale el panel de la alarma (ISA-101) y el piloto puede salir de «Vuelo» con el navegador durante la misión.
- [ ] En el QML, un color de acento propio solo para alarmas y acciones principales (regla 60-30-10). En baja fidelidad el negro hace de texto y de acento.
- [ ] Después: paso 3, plan de evaluación (tareas de CU1–CU4, métricas, protocolo, SUS, tabla de resultados).
- [ ] Prototipo de baja fidelidad en Figma (navegable), evaluado con ≥3 usuarios.
- [ ] Prototipo navegable en QML sin lógica (qmake, Qt 6).
- [ ] En el QML (paso 4), las variantes de «Vuelo» que no van en Figma: modo manual y sin enlace (ALM-03).
- [ ] Lista de cambios tras la evaluación.
- [ ] Averiguar la versión de Qt del laboratorio (en casa de Kyrylo, 6.12.0). No usar nada más nuevo.
- [ ] (para E5) Instalar Qt Location y Qt Positioning con MaintenanceTool.

## Entrega 5. Aplicación (30 %)
- [ ] Qt Quick + C++ conectada al simulador (el simulador no se modifica).
- [ ] Histórico de alarmas y eventos en fichero o SQLite.
- [ ] Manual de usuario breve.
- [ ] Demostración con fallos provocados (pérdida de enlace, batería, viento, GPS, geovalla).
- [ ] Etiqueta git de la entrega.

## Defensa (10 %)
- [ ] Reflexión de 1 página «qué haría distinto».
- [ ] Preparar preguntas sobre todas las partes y las decisiones de diseño.
