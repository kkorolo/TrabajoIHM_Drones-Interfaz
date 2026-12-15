# Entrega 4 · Paso 2. Wireframes de baja fidelidad para Figma

Especificación para dibujar en Figma las pantallas de prioridad alta del mapa (`mapa_pantallas.md`): 1, 2, 7 con todos sus estados, 11 con el diálogo «Dar acceso», 14 y 15. Además, una versión simple de la pantalla 10 para que las tareas de la inspectora empiecen al iniciar sesión. Las demás pantallas se sustituyen por un marco de relleno para que la navegación no se corte.

Las variantes «modo manual» y «sin enlace» de la pantalla 7 no se dibujan en Figma porque ninguna tarea de la prueba pasa por ellas. Se hacen en el prototipo QML (paso 4).

Archivo de Figma: https://www.figma.com/design/6ByJg2DvFKEdYnrBuQ6hVm/Drones_Interfaz. Ya existe el marco `mainScreen` de 1920x1080. Se duplica para cada marco de esta lista.

Las posiciones van en px como `x, y, ancho × alto`, medidas desde la esquina superior izquierda del marco.

## 1. Reglas comunes

### Rejilla
En Figma: Layout grid del marco.
- Columnas: 12, ancho 140, separación (gutter) 16, margen 32.
- Filas: rejilla base de 8 px.

| Columna | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| x inicial | 32 | 188 | 344 | 500 | 656 | 812 | 968 | 1124 | 1280 | 1436 | 1592 | 1748 |

Ancho de un bloque de n columnas: `156 × n − 16`. Por ejemplo 2 col = 296, 3 col = 452, 4 col = 608, 5 col = 764, 8 col = 1232, 12 col = 1856.

### Grises (baja fidelidad, sin color)
| Nombre | Valor | Uso |
|---|---|---|
| G0 | #FFFFFF | Fondo de pantalla |
| G1 | #EEEEEE | Paneles y tarjetas |
| G2 | #CCCCCC | Sitio para mapa, vídeo y fotos |
| G3 | #999999 | Bordes, elementos deshabilitados |
| G4 | #555555 | Texto secundario |
| G5 | #111111 | Texto principal, botón principal (texto blanco encima) |

La prioridad de las alarmas no se marca con color en baja fidelidad. Se marca con texto y borde: **ALTA** = relleno G5 con texto blanco. **MEDIA** = borde de 4 px G5. **BAJA** = borde de 2 px G3. El color (rojo, naranja, amarillo, E3 tabla 5) llega en el prototipo QML.

### Texto
Una sola fuente sin remates (Inter o Roboto).
| Uso | Tamaño |
|---|---|
| Título de pantalla | 32 px, seminegrita |
| Texto de alarma | 30 px (≈ 22 pt, RNF03) |
| Valor de telemetría | 32 px |
| Texto de botón | 22 px |
| Texto normal | 20 px |
| Etiqueta (mínimo) | 18 px |

### Restricciones que hay que comprobar en cada marco
- Botones y mandos de al menos 48 × 48 px, con 16 px de separación (RNF04).
- Texto de alarmas de al menos 22 pt (RNF03).
- Nada se sale del marco de 1920 × 1080. Sin barras de desplazamiento (RNF01).
- Banda de alarmas en todas las pantallas del piloto.
- El panel lateral de «Vuelo» nunca tapa los mandos ni el dron.
- Todos los textos en español.

### Datos de ejemplo
Salen de E2: piloto Javier, inspectora Elena, misión «Peñaltar», inspección «Línea MT tramo 3», hallazgo «Bloque 4 · junta 4-5 · filtración nueva», P2 llega con un 22 %, casa no llega, viento a 1,4 km, pitch −15°, zoom ×6, 4 hallazgos de prioridad alta, acceso de 72 h.
Los demás números (altitud, coordenadas, distancias, porcentajes) son **valores de ejemplo** del dibujo. No son datos del sistema.

## 2. Componentes (crearlos primero en Figma)

Se crean como componentes para no repetir el trabajo en cada marco.

**Barra de estado** · `0, 0, 1920 × 64` · fondo G1, línea inferior de 1 px G3. Texto a 20 px, centrado en vertical.
| Elemento | Posición |
|---|---|
| «Javier · Piloto» | x 32 |
| «Misión: Peñaltar» | x 344 |
| Caja del modo «Modo: AUTOMÁTICO» (borde 2 px G5, texto 22 px en mayúsculas) | `656, 8, 296 × 48` |
| «Enlace 98 %» | x 968 |
| «GPS 14 sat.» | x 1124 |
| «Batería 64 %» | x 1280 |
| Botón «Inicio» | `1592, 8, 140 × 48` |
| Botón «Cerrar sesión» | `1748, 8, 140 × 48` |

Variantes del modo: AUTOMÁTICO y GUIADO. En las pantallas del inspector: «Elena · Inspectora» y, sin vuelo activo, «Sin vuelo» en lugar de modo, enlace, GPS y batería.

**Banda de alarmas** · `0, 64, 1920 × 72` · solo en pantallas del piloto.
| Variante | Contenido |
|---|---|
| Sin alarmas | Fondo G0, línea inferior 1 px G3. Texto G4 30 px «Sin alarmas activas» en x 32 |
| Alarma alta | Fondo G5. Etiqueta «ALTA» (borde blanco 2 px) `32, 76, 120 × 48`. Texto blanco 30 px «La batería no alcanza para volver · 10:42» en x 176. Contador «+1 media» `1460, 76, 200 × 48`. Botón «Reconocer» (fondo blanco, texto G5) `1688, 72, 200 × 56` |
| Alarma reconocida | Igual que «Alarma alta», con «RECONOCIDA 10:43» en lugar del botón. La alarma sigue visible (R03) |

**Botón** · tres tamaños. Grande 296 × 96 (mandos de vuelo). Normal 296 × 72. Pequeño 140 × 48. Principal: relleno G5 y texto blanco. Secundario: borde 2 px G5 y texto G5. Deshabilitado: relleno G1, borde G3, texto G3.

**Tarjeta de telemetría** · `296 × 168` · fondo G1. Nombre del grupo 18 px G4 arriba a la izquierda (16 px de margen). Valor 32 px G5 debajo. Variantes: normal y **alarma** (borde 4 px G5 y etiqueta «ALTA»).

**Marco de relleno** `F00 · Fuera de la prueba` · Texto centrado 32 px «Esta pantalla no forma parte de la prueba» y botón «Volver» (normal) en el centro.

## 3. Lista de marcos

| Marco | Pantalla | Estado |
|---|---|---|
| F00 | — | Relleno para las pantallas no dibujadas |
| F01 | 1 Iniciar sesión | Piloto (usuario «javier») |
| F01-I | 1 Iniciar sesión | Inspectora (usuario «elena») |
| F02 | 2 Inicio del piloto | Misión en curso |
| F07a | 7 Vuelo | Vuelo normal |
| F07b | 7 Vuelo | Alarma activa (ALM-01), paso 1 de 3 |
| F07b2 | 7 Vuelo | Alarma reconocida |
| F07c | 7 Vuelo | Asistente: elegir destino, paso 2 de 3 |
| F07d | 7 Vuelo | Confirmar aterrizaje, paso 3 de 3 |
| F07e | 7 Vuelo | Maniobra en curso |
| F07h | 7 Vuelo | Misión en pausa (CU2) |
| F07i | 7 Vuelo | Foto guardada (CU2) |
| F10 | 10 Inicio del inspector | Versión simple |
| F11a | 11 Inspecciones | Lista |
| F11b | 11 Inspecciones | Diálogo «Dar acceso», paso 1 |
| F11c | 11 Inspecciones | Diálogo «Dar acceso», paso 2 |
| F11d | 11 Inspecciones | Acceso concedido |
| F14a | 14 Revisar inspección | Todos los hallazgos, ninguno elegido |
| F14b | 14 Revisar inspección | Filtro «Alta (4)» |
| F14c | 14 Revisar inspección | Hallazgo del bloque 4 abierto |
| F15a | 15 Informe | Paso 1: revisar |
| F15b | 15 Informe | Paso 2: sin firma |
| F15c | 15 Informe | Paso 2: firmado |
| F15d | 15 Informe | Exportado |

Son 24 marcos. Siete de ellos son copias de F07a con pocos cambios. Nombre en Figma: `F07b · Vuelo · Alarma activa`.

## 4. Marcos

### F01 · Iniciar sesión
Sin barra de estado ni banda. Fondo G0.
| Bloque | Posición | Contenido |
|---|---|---|
| Tarjeta | `656, 264, 608 × 552` · G1 | — |
| Título | `688, 296` | «Estación de tierra · Dron de inspección» 32 px |
| Campo usuario | `688, 384, 544 × 64` | Etiqueta «Usuario» encima. Texto «javier» |
| Campo contraseña | `688, 504, 544 × 64` | Etiqueta «Contraseña» encima. «••••••••» |
| Mensaje de error | `688, 584` | Vacío. En una variante opcional: «Usuario o contraseña incorrectos» 20 px |
| Botón «Entrar» | `688, 712, 544 × 72` | Principal |

**F01-I**: copia de F01 con «elena» en el campo usuario. Sirve para empezar las tareas de la inspectora.

### F02 · Inicio del piloto
Barra de estado (modo AUTOMÁTICO) y banda «Sin alarmas».
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 160` | «Inicio» 32 px |
| Tarjeta «Estado del dron» | `32, 224, 920 × 360` · G1 | «Dron DRN-01» (ejemplo), «En vuelo», batería, GPS, enlace. Una línea por dato, 20 px |
| Tarjeta «Misión activa» | `968, 224, 920 × 360` · G1 | «Peñaltar · En curso», «Acceso hasta el 18-12 10:00». Botón «Volver al vuelo» `1000, 480, 400 × 72` (principal) |
| Botón «Elegir misión» | `32, 616, 608 × 120` | Secundario |
| Botón «Registro de eventos» | `656, 616, 608 × 120` | Secundario |
| Botón «Histórico de vuelos» | `1280, 616, 608 × 120` | Secundario |

### F07a · Vuelo normal
Barra de estado (modo AUTOMÁTICO) y banda «Sin alarmas». La zona útil va de y 160 a y 1048.
| Bloque | Posición | Contenido |
|---|---|---|
| Mapa | `32, 160, 1232 × 712` · G2 | Ruta: línea G5 de 4 px con 12 waypoints (círculos de 24 px numerados). Geovalla: rectángulo con borde discontinuo G4 de 3 px y texto «Geovalla». PAE: cuadros de 48 px «P1» y «P2». Casa: círculo de 48 px «H». Dron: triángulo G5 de 40 px con «DRN-01» |
| Botones del mapa | `1192, 176` · tres de 56 × 56 en columna, separados 16 | «+», «−», «Centrar en el dron» |
| Vídeo pequeño | `48, 640, 384 × 216` · G1 con borde G5 | «Vídeo · Cámara de grabación · Pitch −15° · Zoom ×6» |
| Botón «Cambiar vista» | `448, 800, 176 × 56` | Secundario. Intercambia mapa y vídeo |
| Telemetría · título | `1280, 160` | «Telemetría» 24 px |
| Telemetría · tarjetas | `1280, 216` · 2 columnas × 4 filas de 296 × 168, separadas 16 | Posición GPS «39,48 N · 0,34 O». Altitud «62 m». Velocidad «8,4 m/s». Rumbo «245°». Batería «64 % · 22,1 V · 14 min». Enlace «98 %». Satélites «14». Estado de la misión «WP 5 de 12» (valores de ejemplo, grupos de E1) |
| Barra PNR | `32, 888, 1232 × 48` · G1 | Relleno G4 hasta el 64 %. Marca vertical G5 de 4 px en el 38 % con el texto «PNR». A la derecha: «Margen para volver: 26 %» 20 px |
| Mandos | `32, 952` · tres botones grandes de 296 × 96 en x 32, 344 y 656 | «Pausar», «Volver a casa», «Aterrizar ya». Principales |
| Orden y estado | `968, 952, 296 × 96` · G1 | «Orden enviada: —» y «Estado: siguiendo la ruta», 18 px (P07: orden y estado por separado) |
| Cámara | `1280, 952` · seis botones de 88 × 96 separados 16 | «Fija / Grab.», «Pitch −», «Pitch +», «Zoom −», «Zoom +», «Foto» |

### Panel lateral de «Vuelo» (F07b a F07e)
Cuando el panel se abre, el mapa se estrecha y se centra en el dron. La telemetría, la barra PNR, los mandos y la cámara no se mueven.
- Mapa: `32, 160, 764 × 712`. El dron en el centro.
- Panel: `812, 160, 452 × 712` · fondo G1, borde 2 px G5. Relleno interior de 16 px, así el contenido va de x 828 a x 1248 (ancho 420).
- Arriba del panel: «Paso n de 3» 18 px G4 en `828, 176`.
- El vídeo pequeño se queda en `48, 640` y «Cambiar vista» en `448, 800`.
- Los botones del mapa pasan a `724, 176` para quedar dentro del mapa estrecho.
- El contenido del mapa se escala al 60 % (739 × 427 px) y se coloca en `12, 40` dentro del mapa, encima del vídeo pequeño. Así casa, P1, P2 y toda la ruta se ven siempre. Las etiquetas de batería de los destinos van a 18 px, sin escalar.

### F07b · Alarma activa (ALM-01, paso 1 de 3)
Copia de F07a con el panel abierto. Banda «Alarma alta». Tarjeta «Batería» en variante alarma. En el mapa, junto a cada destino: «Casa: no llega», «P1: 15 %» (ejemplo), «P2: 22 %».
| Bloque | Posición | Contenido |
|---|---|---|
| Etiqueta y hora | `828, 208` | «ALTA» (relleno G5) y «10:42» |
| Título | `828, 264, 420` | «La batería no alcanza para volver» 30 px, dos líneas |
| Causa | `828, 368` | «Causa: la batería restante es menor que la necesaria para volver» 20 px |
| Consecuencia | `828, 448` | «Consecuencia: aterrizaje lejos del piloto» |
| Acción | `828, 512` | «Acción: elegir casa, un PAE viable o aterrizar» |
| Batería | `828, 576` | «Disponible 30 % · Necesaria 41 %» (ejemplo, E3 tabla 6) |
| Posición | `828, 624` | «A 1,4 km del despegue» |
| Botón «Reconocer» | `828, 704, 420 × 72` | Secundario |
| Botón «Abrir asistente» | `828, 792, 420 × 72` | Principal |

**F07b2 · Alarma reconocida**: copia de F07b. Banda en variante «Alarma reconocida». El botón «Reconocer» pasa a deshabilitado con el texto «Reconocida 10:43».

### F07c · Asistente: elegir destino (paso 2 de 3)
Banda «Alarma reconocida». Mapa con las tres etiquetas de batería de F07b.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `828, 208` | «Elegir destino» 30 px |
| Opción P2 | `828, 272, 420 × 96` · borde 4 px G5 (elegida) | «P2 · llega con 22 % · RECOMENDADO» |
| Opción P1 | `828, 384, 420 × 96` · borde 2 px G5 | «P1 · llega con 15 %» (ejemplo) |
| Opción Casa | `828, 496, 420 × 96` · deshabilitada | «Casa · no llega» |
| Opción aquí | `828, 608, 420 × 96` · borde 2 px G5 | «Aterrizar aquí, en la vertical» |
| Botón «Volver» | `828, 792, 202 × 72` | Secundario |
| Botón «Aterrizar aquí» | `1046, 792, 202 × 72` | Principal. Aterriza en el destino elegido (texto de E2) |

### F07d · Confirmar aterrizaje (paso 3 de 3)
«Confirmar» no está en la posición del botón pulsado antes (`1046, 792`), según P11 y R08.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `828, 208` | «Confirmar aterrizaje» 30 px |
| Resumen | `828, 288` | «Destino: P2», «Distancia: 0,6 km» (ejemplo), «Batería a la llegada: 22 %». Una línea por dato, 24 px |
| Botón «Confirmar» | `828, 600, 420 × 72` | Principal |
| Botón «Cancelar» | `828, 792, 202 × 72` | Secundario |

### F07e · Maniobra en curso
Barra con modo GUIADO. Banda «Alarma reconocida». El vídeo pequeño pasa a «Cámara fija». En el mapa, línea discontinua del dron a P2.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `828, 208` | «Maniobra en curso» 30 px |
| Estados | `828, 272, 420 × 64` | Tres bloques en fila: «Regreso» (relleno G5) · «Aterrizando» · «Aterrizado» |
| Orden y estado | `828, 368` | «Orden enviada: ir a P2 y aterrizar · 10:44» y «Estado confirmado: volando a P2» |
| Última posición | `828, 480` | «Última posición válida: 39,47 N · 0,35 O · 10:45» (ejemplo) |
| Botón «Abortar y elegir otro destino» | `828, 792, 420 × 72` | Secundario |

El hueco «Orden y estado» de los mandos dice lo mismo que el panel.

### F07h · Misión en pausa (CU2)
Copia de F07a. Barra con modo GUIADO. El primer mando dice «Reanudar» en lugar de «Pausar». Aviso sin sonido sobre el mapa: `48, 176, 400 × 56` · G1 con borde G5 · «Misión en pausa». El hueco «Orden y estado»: «Orden enviada: pausar · 10:30» y «Estado: en vuelo estacionario».

### F07i · Foto guardada (CU2)
Copia de F07h. El aviso dice «Foto guardada · 10:31». En el mapa aparece un marcador de cámara de 32 px junto al dron.

### F10 · Inicio del inspector (versión simple)
Barra de estado del inspector. Sin banda de alarmas. Sin mandos de vuelo (RF01).
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Inicio» 32 px |
| Tarjeta «Inspecciones pendientes y en curso» | `32, 152, 1856 × 440` · G1 | Título 24 px. Cuatro filas de 64 px desde y 216: «Peñaltar · Pendiente», «Línea MT tramo 3 · Completada · pendiente de informe» y dos filas de ejemplo |
| Botón «Inspecciones» | `32, 624, 608 × 120` | Principal |
| Botón «Histórico de revisiones» | `656, 624, 608 × 120` | Secundario |
| Botón «Registro de eventos» | `1280, 624, 608 × 120` | Secundario |

### F11a · Inspecciones
Barra de estado del inspector. Sin banda de alarmas. La zona útil empieza en y 88.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Inspecciones» 32 px |
| Filtros | `32, 152` · cuatro botones de 200 × 56, separados 16 | «Todas» (elegido, relleno G5), «Pendiente», «En curso», «Completada» |
| Botón «Nueva inspección» | `1592, 152, 296 × 56` | Principal |
| Cabecera de tabla | `32, 232, 1856 × 56` · G1 | «Inspección» (x 32), «Estado» (x 500), «Fecha» (x 812), «Sector» (x 968), «Pilotos con acceso» (x 1280), «Acciones» (x 1592) |
| Filas | `32, 288` · 11 filas de 1856 × 64, línea de 1 px G3 entre filas | En «Acciones», dos botones pequeños: «Dar acceso» (x 1592) y «Abrir» (x 1748) |

Filas de ejemplo: «Peñaltar · Pendiente · sin pilotos». «Línea MT tramo 3 · Completada». Las otras nueve filas con «Inspección de ejemplo 3» … «11» y estados variados. Sector y fecha: valores de ejemplo.

### F11b · Dar acceso, paso 1
F11a debajo con una capa negra al 40 %. Diálogo `580, 260, 760 × 560` · G0, borde 2 px G5.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `612, 292` | «Dar acceso · Peñaltar» 28 px y «Paso 1 de 2» 18 px G4 |
| Usuario | `612, 380, 696 × 64` | Desplegable «Javier» |
| Rol | `612, 484, 696 × 64` | Desplegable «Piloto» |
| Caducidad | Etiqueta «Caduca el» en `612, 556`. Campo de fecha `612, 588, 400 × 64` y campo de hora `1028, 588, 280 × 64` | «18-12-2026» y «10:00». Debajo, 18 px G4: «Dentro de 72 h» (se calcula solo) |
| Botón «Cancelar» | `612, 708, 200 × 64` | Secundario |
| Botón «Siguiente» | `1108, 708, 200 × 64` | Principal |

### F11c · Dar acceso, paso 2
Mismo diálogo. Título con «Paso 2 de 2». Resumen a 24 px, una línea por dato: «Piloto: Javier», «Misión: Peñaltar», «Rol: piloto», «Caduca el 18-12-2026 a las 10:00 (72 h)». Botones «Atrás» (`612, 708`) y «Confirmar» (`1108, 708`).

### F11d · Acceso concedido
Copia de F11a. Fila «Peñaltar» con «Javier (72 h)» en «Pilotos con acceso». Aviso `1280, 88, 608 × 56` · G1 con borde G5: «Acceso concedido a Javier hasta el 18-12 10:00».

### F14a · Revisar inspección
Barra de estado del inspector.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Línea MT tramo 3 · Completada» 32 px |
| Filtros | `32, 152` · cuatro botones de 200 × 56 | «Todas (12)» (elegido), «Alta (4)», «Media (5)», «Baja (3)». Totales de media y baja: ejemplo |
| Mapa | `32, 224, 1076 × 824` · G2 | Ruta volada (línea G5 de 4 px). 12 marcadores circulares de 40 px numerados. Los de prioridad alta con relleno G5 |
| Panel de detalle | `1124, 152, 764 × 896` · G1 | Texto centrado G4: «Elige un hallazgo en el mapa» |

### F14b · Filtro «Alta (4)»
Copia de F14a. «Alta (4)» elegido. En el mapa solo quedan los 4 marcadores de prioridad alta.

### F14c · Hallazgo del bloque 4
Copia de F14b con el marcador del bloque 4 rodeado por un anillo de 4 px. Panel de detalle (relleno interior 16, contenido de x 1140 a x 1872):
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `1140, 168` | «Bloque 4 · junta 4-5» 28 px |
| Foto actual | `1140, 224, 358 × 202` · G2 | «Foto actual · 18-12-2026» |
| Foto anterior | `1514, 224, 358 × 202` · G2 | «Revisión anterior» (misma escala) |
| Etiqueta | `1140, 448` | «Filtración nueva» 20 px |
| Prioridad | `1140, 496` · tres botones de 140 × 48 | «Alta» (elegido), «Media», «Baja» |
| Datos | `1140, 568` | «Coordenadas: 39,48 N · 0,34 O» y «Hora: 10:31» (ejemplo) |
| Comentario | `1140, 648, 732 × 120` · G0 con borde G3 | Campo de texto vacío |
| Botón «Guardar comentario» | `1140, 784, 296 × 56` | Secundario |
| Botón «Generar informe» | `1512, 960, 360 × 72` | Principal |

### F15a · Informe, paso 1: revisar
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Informe · Línea MT tramo 3» 32 px y «Paso 1 de 2: revisar» 18 px |
| Vista previa | `32, 152, 920 × 896` · G0 con borde G3 | Simula la página del PDF: título, fecha, mapa pequeño (G2), y un bloque por hallazgo con foto (G2), etiqueta y coordenadas |
| Orden de los hallazgos | `968, 152` | «Orden de los hallazgos» 24 px. Cuatro filas de 920 × 80 · G1, separadas 16, desde y 208. Cada fila: nombre del hallazgo y botones «Subir» y «Bajar» de 56 × 56 a la derecha |
| Botón «Volver a la revisión» | `968, 960, 296 × 72` | Secundario |
| Botón «Pasar a firmar» | `1592, 960, 296 × 72` | Principal |

### F15b · Informe, paso 2: sin firma
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Informe · Línea MT tramo 3» y «Paso 2 de 2: firmar y exportar» |
| Vista previa | `32, 152, 920 × 896` | Igual que en F15a |
| Firma | `968, 152, 920 × 240` · G0 con borde discontinuo G3 | «Pulse aquí para firmar» 20 px G4 |
| Archivo | `968, 424, 920 × 64` | «Guardar en: /Informes/Linea_MT_tramo3.pdf» (ejemplo) y botón pequeño «Cambiar» |
| Botón «Atrás» | `968, 960, 296 × 72` | Secundario |
| Botón «Exportar PDF y JSON» | `1488, 960, 400 × 72` | Deshabilitado. Encima, en `1488, 920`: «Firme el informe para exportarlo» 18 px |

### F15c · Informe, paso 2: firmado
Copia de F15b. En la caja de firma: un trazo de firma y «Firmado por Elena · 10:12». «Exportar PDF y JSON» habilitado (principal).

### F15d · Exportado
Copia de F15c con un diálogo `580, 380, 760 × 320`: «Informe exportado», «/Informes/Linea_MT_tramo3.pdf» y «/Informes/Linea_MT_tramo3.json», botón «Ir al histórico» (principal) y «Cerrar» (secundario).

## 5. Transiciones del prototipo de Figma

En Figma: pestaña Prototype. Acción «On click → Navigate to», animación «Instant». «After delay» simula lo que hace el sistema sin el usuario.

### Puntos de inicio de los flujos (Flow starting points)
| Flujo | Empieza en | Tarea de la prueba |
|---|---|---|
| CU1 · La batería no alcanza | F01 | Escenario anómalo: reconocer la alarma, elegir P2, confirmar |
| CU2 · Hallazgo en vuelo | F07a | Pausar, hacer la foto, reanudar |
| CU3 · Dar acceso | F01-I | Dar acceso a Javier a «Peñaltar» durante 72 h |
| CU4 · Revisión e informe | F01-I | Filtrar alta, abrir el bloque 4, comentar, generar, firmar y exportar |

### Lista de transiciones
| Desde | Elemento | Disparador | Hacia |
|---|---|---|---|
| F01 | «Entrar» | Clic | F02 |
| F01-I | «Entrar» | Clic | F10 |
| Todas | «Cerrar sesión» | Clic | F01 |
| Marcos del piloto | «Inicio» | Clic | F02 |
| Marcos del inspector | «Inicio» | Clic | F10 |
| F02 | «Volver al vuelo» | Clic | F07a |
| F02 | «Elegir misión», «Registro de eventos», «Histórico de vuelos» | Clic | F00 |
| F00 | «Volver» | Clic | Back (marco anterior) |
| F10 | «Inspecciones» | Clic | F11a |
| F10 | «Histórico de revisiones», «Registro de eventos», filas de la tarjeta | Clic | F00 |
| F07a | — | After delay 5 s (solo en el flujo CU1) | F07b |
| F07a | «Pausar» | Clic | F07h |
| F07a | «Aterrizar ya» | Clic | F07d |
| F07a | «Volver a casa» | Clic | F07e |
| F07b | «Reconocer» (banda o panel) | Clic | F07b2 |
| F07b, F07b2 | «Abrir asistente» | Clic | F07c |
| F07c | «Aterrizar aquí» | Clic | F07d |
| F07c | «Volver» | Clic | F07b2 |
| F07d | «Confirmar» | Clic | F07e |
| F07d | «Cancelar» | Clic | F07c |
| F07e | — | After delay 5 s | F02 |
| F07e | «Abortar y elegir otro destino» | Clic | F07c |
| F07h | «Foto» | Clic | F07i |
| F07h, F07i | «Reanudar» | Clic | F07a |
| F11a | «Dar acceso» de la fila «Peñaltar» | Clic | F11b |
| F11a, F11d | «Abrir» de la fila «Línea MT tramo 3» | Clic | F14a |
| F11a | «Nueva inspección», otros «Abrir» y «Dar acceso» | Clic | F00 |
| F11b | «Siguiente» | Clic | F11c |
| F11b | «Cancelar» | Clic | F11a |
| F11c | «Confirmar» | Clic | F11d |
| F11c | «Atrás» | Clic | F11b |
| F14a | «Alta (4)» | Clic | F14b |
| F14b | Marcador del bloque 4 | Clic | F14c |
| F14b, F14c | «Todas (12)» | Clic | F14a |
| F14c | «Generar informe» | Clic | F15a |
| F15a | «Pasar a firmar» | Clic | F15b |
| F15a | «Volver a la revisión» | Clic | F14c |
| F15b | Caja de firma | Clic | F15c |
| F15b, F15c | «Atrás» | Clic | F15a |
| F15c | «Exportar PDF y JSON» | Clic | F15d |
| F15d | «Ir al histórico» | Clic | F00 |
| F15d | «Cerrar» | Clic | F11a |

Los botones de cámara, «Cambiar vista», los del mapa y el campo de comentario no navegan. En la prueba se mira si la persona los encuentra.

## 6. Puntos débiles de este diseño

- **El panel estrecha el mapa.** Con el panel abierto el mapa pasa de 1232 a 764 px de ancho. El dron se ve porque el mapa se centra en él, pero se pierde contexto de la ruta. Es lo que exige E3 (no tapar el dron ni los mandos), pero hay que mirarlo en la prueba.
- **«Aterrizar ya» abre F07d con P2.** El mapa dice que «Aterrizar ya» abre «Confirmar aterrizaje» directamente, pero el destino debería ser «aquí». En el prototipo se reutiliza F07d para no añadir marcos. Si da tiempo, un marco F07d-2 con «Destino: aquí, en la vertical».
- **Sin color no se prueba la codificación de las alarmas.** En gris la prioridad solo se ve por el texto y el borde. La codificación redundante (color, icono y texto, E3 apartado 5) solo se podrá evaluar en el prototipo QML.
- **Ocho tarjetas de telemetría iguales.** Pesan lo mismo la batería y el rumbo. El piloto pidió ver de un vistazo batería, altitud y velocidad (E1). Hay que observar en la prueba si encuentra la batería rápido.
- **La caducidad se escribe como fecha.** E2 habla de «72 h», pero el diálogo pide fecha y hora. Es más flexible, pero obliga a calcular y da más ocasiones de error al teclear. Por eso el diálogo muestra «Dentro de 72 h». En la prueba se mira si la persona pone la fecha correcta.
- **Botones de cámara de 88 px de ancho.** Cumplen los 48 × 48 px, pero «Fija / Grab.» es un texto largo para ese tamaño. Si no se lee bien, se pasa a dos líneas o a un icono con texto.

## 7. Decisiones tomadas (2026-12-15, Kyrylo)

- La pantalla 10 se dibuja en versión simple (F10). Las tareas de la inspectora empiezan en «Iniciar sesión».
- Los valores de P1 (15 %) y de la batería disponible y necesaria (30 % y 41 %) se quedan como ejemplo del dibujo. No están en E2.
- La caducidad del acceso se elige con campos de fecha y hora, no con botones fijos.
- Las variantes «modo manual» y «sin enlace» de la pantalla 7 no van en Figma. Se hacen en el QML (paso 4).
