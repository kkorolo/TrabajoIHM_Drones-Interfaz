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
- [ ] Kyrylo: mandar al grupo `guia/Guia_rapida.pdf` y `traspaso/2026-12-15_kyrylo.md`.
- [ ] Alejandra: conectar GitHub en ChatGPT para que Codex pueda trabajar con el repositorio.
- [ ] Decidir si se borra `MASTER_PROMPT_ClaudeCode.md` (en ucraniano, sustituido por `traspaso/`).
- [x] Paso 1: mapa de pantallas (`entrega4/mapa_pantallas.md`, 2026-12-15).
- [ ] **Siguiente:** paso 2, especificación de wireframes y transiciones para Figma (`entrega4/`). Kyrylo da permiso antes de empezar.
- [ ] Prototipo de baja fidelidad en Figma (navegable), evaluado con ≥3 usuarios.
- [ ] Prototipo navegable en QML sin lógica (qmake, Qt 6).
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
