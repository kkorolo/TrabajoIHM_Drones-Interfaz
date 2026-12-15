# Entrega 4 · Paso 1. Mapa de pantallas

Sale del diagrama de contenidos de la Entrega 3 (tablas 2 y 3). Un contenedor no es siempre una pantalla. Los contenedores que trabajan en paralelo (») se juntan en la misma pantalla. Los que sustituyen al actual (›) son otra pantalla, salvo los pasos cortos, que van en un panel lateral o en un diálogo.

Plataforma: portátil de 1920x1080 a pleno sol. Todos los textos en español.

## Elementos comunes

| Elemento | Dónde | Contenido | Origen |
|---|---|---|---|
| Barra de estado | Arriba, en todas las pantallas tras iniciar sesión | Usuario y rol, misión activa, **modo (Manual / Automático / Guiado) en texto**, enlace, GPS, batería, botón «Inicio», «Cerrar sesión» | E3 4.1, Tema8 (modo siempre visible) |
| Banda de alarmas | Fija, en todas las pantallas del piloto | Alarmas activas por prioridad, «Reconocer» la más prioritaria. Pulsar una alarma lleva a «Vuelo» con su panel abierto | P08 |

## Pantallas del piloto

| N.º | Pantalla | Contenedores | Propósito | Elementos principales | Lleva a |
|---|---|---|---|---|---|
| 1 | Iniciar sesión | C00 | Identificar al usuario y cargar la interfaz de su rol | Usuario, contraseña, «Entrar», mensaje de error con motivo | 2 [piloto] · 10 [inspector] |
| 2 | Inicio del piloto | P00 | Punto de partida: tareas vitales y frecuentes | Estado del dron y de la misión activa, «Volver al vuelo», «Elegir misión», «Registro de eventos», «Histórico de vuelos» | 3 · 7 [misión en curso] · 8 · 9 |
| 3 | Seleccionar misión | P01 | Abrir una misión con acceso vigente | Lista de misiones (nombre, dron, estado, caducidad del acceso), filtro por dron o estado, «Abrir». Misión con acceso caducado en gris con el motivo | 4 [planificada] · 7 [en curso] |
| 4 | Preparar misión | P02 » P03 | Crear o cargar la ruta y marcar geovallas y PAE sobre el mapa | Mapa grande. Herramientas: waypoint, geovalla, PAE. «Cargar ruta preconfigurada», «Guardar como plantilla». Longitud, duración y consumo estimados. Aviso «zona sin mapa offline». «Comprobación prevuelo» | 5 [zona sin caché] · 6 [ruta guardada] |
| 5 | Mapas offline | P04 | Descargar las teselas de la zona | Zona en el mapa, nivel de zoom, espacio necesario, barra de progreso, «Descargar», «Cancelar» | 4 [descarga terminada] |
| 6 | Comprobación prevuelo | P05 | Decir si la misión se puede volar | Lista de comprobaciones con estado (geovallas, batería ida y vuelta, satélites, enlace, mapa offline), batería estimada al volver, «Iniciar misión» (pide confirmación), «Volver a editar» | 7 [todo superado y confirmado] · 4 [cruza geovalla o batería insuficiente] |
| 7 | Vuelo | P06 » P07 » P08 » P13. En panel lateral: P09, P10, P11, P12 | Supervisar el vuelo e intervenir | Mapa (ruta, geovallas, PAE, casa, dron) y vídeo, con cambio de disposición. Telemetría en 8 grupos y barra PNR. Mandos siempre visibles: Pausar/Reanudar, Volver a casa, Aterrizar ya. Cámara: fija/grabación, pitch, zoom, «Foto». Panel lateral para alarma, asistente, confirmación y maniobra | 2 [dron en tierra] · 8 · panel lateral (ver abajo) |
| 8 | Registro de eventos | P14 | Consultar lo ocurrido para auditarlo. Solo lectura | Tabla (hora, tipo, severidad, posición, usuario, acción), filtros (fecha, tipo, severidad, misión), «Exportar» | 2 · 7 [misión en curso] |
| 9 | Histórico de vuelos | P15 | Ver vuelos anteriores de un dron y reutilizar su ruta | Selector de dron, lista de vuelos (fecha, ruta, estado), «Reutilizar ruta» | 4 [reutilizar ruta] |

### Estados del panel lateral de «Vuelo» (pantalla 7)

No son pantallas nuevas. El panel ocupa el lateral del mapa y nunca tapa los mandos ni el dron. En Figma cada estado es un marco propio.

| Estado | Contenedor | Contenido | Siguiente |
|---|---|---|---|
| Vuelo normal | P06 | Panel cerrado o con la telemetría ampliada | Alarma alta → «Alarma activa» |
| Alarma activa | P09 | Causa, consecuencia, acción recomendada, hora y posición. «Reconocer». «Abrir asistente» | Asistente [alarma grave] |
| Asistente: elegir destino | P10 | Casa, P1, P2, aterrizar en el sitio. Batería a la llegada de cada uno. Los no viables en gris. El más seguro, recomendado | Confirmar [destino viable] |
| Confirmar aterrizaje | P11 | Destino, distancia, batería a la llegada. «Confirmar» en otra posición que el botón pulsado antes. «Cancelar» | Maniobra [confirmado] · Asistente [cancelado] |
| Maniobra en curso | P12 | Estado (regreso, aterrizando, aterrizado), última posición válida, orden enviada frente a estado confirmado. «Abortar y elegir otro destino» | Pantalla 2 [dron en tierra] · Asistente [abortar] |

«Aterrizar ya» en los mandos abre directamente «Confirmar aterrizaje». Variantes de la pantalla 7 que también hacen falta: **modo manual** (mandos deshabilitados con el motivo «Modo manual: se pilota con la emisora») y **sin enlace** (telemetría marcada «DATO OBSOLETO», última posición válida).

## Pantallas del inspector

| N.º | Pantalla | Contenedores | Propósito | Elementos principales | Lleva a |
|---|---|---|---|---|---|
| 10 | Inicio del inspector | I00 | Punto de partida: inspecciones, revisiones y accesos. Sin mandos de vuelo | Inspecciones pendientes y en curso, «Inspecciones», «Histórico de revisiones», «Registro de eventos» | 11 · 16 · 8 |
| 11 | Inspecciones | I01. En diálogo: I03, I04 | Planificar, seguir o revisar inspecciones | Lista (≥10 visibles): estado, fecha, sector, pilotos con acceso. Filtro por estado. «Nueva inspección», «Dar acceso», «Abrir» | 12 [nueva] · 13 [misión en curso] · 14 [completada] · diálogo «Dar acceso» |
| 12 | Planificar inspección | I02 | Crear el plan de revisión y vincular una ruta | Sector, elementos a revisar, fecha, «Vincular ruta», «Crear ruta», «Guardar» (estado Pendiente) | 4 [crear o editar la ruta, sin «Comprobación prevuelo» ni «Iniciar»] · 11 |
| 13 | Seguir vuelo | I05. En panel: I06 | Ver el vuelo sin mandar el dron | Mapa y vídeo en solo lectura, telemetría, alarmas sin sonido ni «Reconocer». Al llegar una foto, panel «Etiquetar hallazgo»: elemento, descripción, prioridad (Alta, Media, Baja), «Guardar» | 11 |
| 14 | Revisar inspección | I07 » I08 | Revisar los hallazgos sobre el mapa | Mapa con la ruta volada y un marcador por foto, filtro por prioridad con el número de hallazgos. Panel de detalle: foto actual y foto de la revisión anterior a la misma escala, etiqueta, coordenadas, hora, comentario, cambiar prioridad. «Generar informe» | 15 |
| 15 | Informe | I09 › I10 | Revisar el resumen, firmar y exportar | Paso 1: vista previa igual al PDF, reordenar hallazgos, «Pasar a firmar». Paso 2: firma, ruta del archivo, «Exportar PDF y JSON» (deshabilitado sin firma), confirmación con la ruta | 16 [exportado] · 14 |
| 16 | Histórico de revisiones | I11 | Ver revisiones hechas y pendientes con sus informes | Lista (fecha, sector, estado, informe), filtro por estado o sector, «Abrir» | 14 |

### Diálogo «Dar acceso» (pantalla 11)

| Paso | Contenedor | Contenido |
|---|---|---|
| 1. Elegir | I03 | Usuario, rol, caducidad (por ejemplo 72 h) |
| 2. Confirmar | I04 | Resumen: piloto, misión, rol, caduca el… «Confirmar», «Cancelar» |

## Esquema de navegación

```mermaid
flowchart LR
  L[1 Iniciar sesión] -->|piloto| P[2 Inicio piloto]
  L -->|inspector| I[10 Inicio inspector]
  P --> SM[3 Seleccionar misión]
  P -->|misión en curso| V[7 Vuelo]
  P --> R[8 Registro]
  P --> H[9 Histórico vuelos]
  SM -->|planificada| PM[4 Preparar misión]
  SM -->|en curso| V
  PM -->|zona sin caché| MO[5 Mapas offline]
  MO --> PM
  PM -->|ruta guardada| CP[6 Comprobación prevuelo]
  CP -->|fallo| PM
  CP -->|confirmado| V
  V -->|dron en tierra| P
  H -->|reutilizar ruta| PM
  I --> IN[11 Inspecciones]
  I --> HR[16 Histórico revisiones]
  I --> R
  IN --> PI[12 Planificar]
  PI -->|ruta| PM
  IN -->|en curso| SV[13 Seguir vuelo]
  IN -->|completada| RI[14 Revisar inspección]
  RI --> INF[15 Informe]
  INF -->|exportado| HR
  HR --> RI
```

## Prioridad para Figma y para la prueba con usuarios

Hay 16 pantallas y unos 25 marcos con los estados. Para el viernes no da tiempo a dibujarlo todo con detalle. Se dibujan primero las pantallas que recorren las tareas de la prueba:

| Prioridad | Pantallas | Por qué |
|---|---|---|
| Alta | 1, 2, 7 (con todos los estados del panel), 11 (con el diálogo), 14, 15 | Recorren CU1 (batería no alcanza, escenario anómalo), CU2 (hallazgo en vuelo), CU3 (dar acceso) y CU4 (revisión e informe) |
| Media | 3, 4, 6, 13 | Planificación (RF03, sin caso de uso en E2) y seguimiento del inspector |
| Baja | 5, 8, 9, 10, 12, 16 | Una versión simple basta para que la navegación no se corte |
