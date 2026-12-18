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

**Barra de estado** · `0, 0, 1920 × 72` · fondo G1, línea inferior de 1 px G3. Texto a 20 px, centrado en vertical. A la izquierda, el navegador: botón «Inicio» con una casa y enlaces de texto a las otras pantallas (la actual en negrita y subrayada). Ver §8, «Navegador en la barra».

**Barra de 72 px (2026-12-16).** Antes medía 64 px. Ahora mide 72 px y todo lo que hay debajo baja 8 px en todos los marcos con barra. Las posiciones y de los apartados 2 y 4 son las de antes: hay que sumar 8 a las que están por debajo de y 64.
| Elemento | Posición |
|---|---|
| Navegador («Inicio» con casa y enlaces de texto a 18 px) | Desde x 32 |
| Caja del modo (oculta) | El modo de vuelo es ahora una ficha de la telemetría. Ver §8, «Modo de vuelo» |
| Enlace, GPS, batería (solo en «Inicio»), misión y nombre | En fila a la derecha (auto layout, 32 px entre ellos), terminan 24 px antes de «Cerrar sesión» |
| Botón «Cerrar sesión» | `1748, 8, 140 × 48` |

Variantes del modo: AUTOMÁTICO y GUIADO. En las pantallas del inspector: solo «Inicio», «Elena · Inspectora» y «Cerrar sesión». Sin misión, modo, enlace, GPS ni batería (la inspectora no vuela).

«Inicio» estaba a la derecha, junto a «Cerrar sesión». Kyrylo lo leyó como «Iniciar sesión». Por eso pasa al lado izquierdo, lejos de «Cerrar sesión».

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
| Rol | `688, 608, 544 × 84` | Etiqueta «Entrar como» 18 px. Dos botones de 264 × 56: «Piloto» y «Inspector». El elegido en oscuro |
| Botón «Entrar» | `688, 712, 544 × 72` | Principal |

**F01-I**: copia de F01 con «elena» en el campo usuario y «Inspector» elegido. Sirve para empezar las tareas de la inspectora. «Inspector» en F01 lleva a F01-I y «Piloto» en F01-I lleva a F01.

### F02 · Inicio del piloto
Barra de estado sin la caja del modo (en «Inicio» el dron está en tierra) y banda «Sin alarmas».
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 160` | «Inicio» 32 px |
| Tarjeta «Estado del dron» | `32, 224, 920 × 360` · G1 | «Dron DRN-01» (ejemplo), batería, GPS, enlace. Una línea por dato, 20 px. Sin «En vuelo · modo manual»: el piloto no vuelve a «Inicio» con el dron en vuelo |
| Tarjeta «Misión activa» | `968, 224, 920 × 360` · G1 | «Peñaltar · En curso». Descripción corta 20 px (datos de E2): «Inspección de 2 km de línea de media tensión. 12 waypoints. Puntos de emergencia P1 y P2.» «Acceso hasta el 18-12 10:00». Botones «Volver al vuelo» `1000, 480, 400 × 72` (principal) y «Elegir misión» al lado, 400 × 72 (secundario) |
| Recuadro «Consultar» | `32, 600, 1856 × 200` · G1. Título 24 px | Botones «Registro de eventos» y «Histórico de vuelos», 904 × 120 cada uno. Secundarios |

### Pantalla 7 «Vuelo» (versión 2, tras la revisión de Kyrylo del 2026-12-15)
Los marcos F07 ya están dibujados en Figma. Esta es la descripción de lo dibujado.

**Disposición común**
| Bloque | Posición | Contenido |
|---|---|---|
| Barra de estado | `0, 0, 1920 × 72` | Con el navegador («Vuelo» marcado). «Cerrar sesión» sigue oculto durante la misión |
| Banda de alarmas | `0, 64, 1920 × 72` | Prioridad y mensaje de la alarma. «+1 alarma» indica cuántas alarmas activas más hay. Sin botón: «Reconocer» está en el panel de alarma |
| Mapa | `0, 136, 1920 × 816` · G2 | Ocupa todo el ancho. Ruta, P1, P2, casa y dron en la mitad derecha (escala 0,8). Botones «+», «−», «Centrar en el dron» en `1832, 312` |
| Geovalla | Rectángulo discontinuo de 4 px en `1060, 376, 740 × 536` alrededor de la ruta, con P1 y P2 dentro | Límite de la zona permitida. No entra en el vídeo ni en la telemetría. Etiqueta «Geovalla · zona permitida» arriba a la derecha. Fuera del límite no se puede volar |
| Telemetría sobre el mapa | `32, 152, 1856 × 100` | Tres grupos (recuadro G1 con borde G5, 24 px entre grupos). **Vuelo:** Posición GPS, Altitud, Velocidad y brújula. **Dron:** Batería (14 min), Enlace, Satélites. **Misión:** WP 5 de 12. Cajas en blanco al 92 %. La barra PNR baja a y 264 |
| Brújula | `656, 152, 400 × 88` | En el centro de la fila de telemetría. Escala S · 210 · 240 · O · 300 con puntero y «245°». Sustituye a la tarjeta «Rumbo». Diseño propio, no copia otra aplicación |
| Barra PNR sobre el mapa | `32, 256, 1856 × 40` | Batería restante, marca «PNR» y el margen escrito en el tramo entre la marca PNR y el final de la batería: «Margen para volver 26 %» (antes iba a la derecha del todo, lejos de lo que mide, revisión de Kyrylo). En los marcos con la alarma de batería (F07b–F07e): batería 30 %, marca PNR en 41 % y «Faltan 11 %» en el tramo que falta (la barra de estado y la telemetría también dicen 30 %) |
| Vídeo | `70, 354, 898 × 568` (tamaño de Kyrylo) | Grande, sobre el mapa, a la izquierda de la geovalla. Sin «Cambiar vista»: la cámara se cambia con el botón de abajo o con la emisora. Con el panel de alarma abierto pasa a `520, 354, 524 × 568` (hasta x 1044, sin tapar la ruta). Con el aviso «Dron parado en hover» empieza debajo del aviso |
| Mandos | `32, 968` · tres de 296 × 96 | «Hover» (o «Salir de hover» si el dron ya está en hover), «Volver a casa», «Aterrizar ya». Activos también en modo manual |
| Orden y estado | `968, 968, 452 × 96` | Orden enviada y estado confirmado |
| Cámara | `1436, 968, 452 × 96` | Un solo botón: «Cambiar a cámara fija» o «Cambiar a cámara de grabación». Pitch, zoom y foto se manejan con la emisora |

**Revisión con la teoría (2026-12-16).** Lo que dicen las tablas de este apartado y del F02 cambia así (lo hace el plugin):
- Telemetría con tres grupos: «Vuelo», «Dron» (Batería (14 min) 64 %, Enlace 98 %) y «Misión». En las alarmas, «Batería 30 %».
- En los marcos de vuelo la barra de estado no lleva enlace, GPS ni batería (están en el grupo «Dron»). En F02 sí, porque allí no hay telemetría.
- La barra PNR empieza en la marca PNR (borde izquierdo). La parte gris es el margen para volver. Ancho igual, 1856 px. Con margen: «PNR · Margen para volver 26 %». Sin margen (alarma): barra vacía y «PNR · Faltan 11 % para volver». Sin batería.
- Mapa: la geovalla va de x 1068 a 1888 y tiene el mismo arriba y abajo que el vídeo (y 362–930). Los botones del zoom (+, −, centrar) van dentro del mapa, arriba a la derecha (16 px del borde). El rótulo «Geovalla · zona permitida» pasa arriba a la izquierda. El contenido del mapa se mueve con la geovalla.
- F07b2: sin «Recomendado: P2 · llega con 22 %». La recomendación se ve en F07c, al elegir destino.
- Panel de alarma sin la prioridad, la hora ni el título (ya están en la banda). Empieza con «Dron parado en hover».
- En el mapa, «DRN-01» sin «· hover».
- «Cambiar a cámara …» va sobre el vídeo, abajo a la derecha (360 × 64).
- Mandos iguales, con borde de 3 px, en x 32, 344 y 656 (16 px entre ellos). Con la alarma de batería (F07b–F07e), «Aterrizar ya» en negro. «Orden y estado» en `1000, 968, 888 × 96`.
- Sin panel, el vídeo va de x 32 a 1044: el mismo borde izquierdo que la telemetría, la barra PNR y el aviso «Dron parado en hover».
- Mandos y «Orden y estado» de 80 px de alto (antes 96): 24 px hasta el borde de abajo.
- Opción del asistente «Aterrizar aquí», sin «en la vertical».
- F02 y F10: «Inicio» marcado en oscuro en el navegador. Sin los botones grandes que repetían los enlaces.
- Panel de alarma: «Paso 1 de 3» en F07b (Reconocer) y «Paso 2 de 3» en F07b2 y F07c (elegir destino), con el estilo de F07c.
- F02 sin la tarjeta «Estado del dron». «Misión activa» ocupa todo el ancho.
- Ningún texto por debajo de 16 px, salvo dentro de los mapas y de la vista previa del PDF.

**Panel de alarma**: `1416, 362, 472 × 568`, a la derecha del mapa, con el mismo arriba y abajo que el vídeo y el mapa (revisión de Kyrylo, 2026-12-16). Los botones de abajo del panel guardan su distancia al borde. No tapa el dron, la ruta ni los mandos. Con el panel, el vídeo pasa a `32, 362, 488 × 568`, la geovalla a x 544–1392.

| Marco | Contenido |
|---|---|
| F07a · Vuelo normal | Banda «Sin alarmas». Modo MANUAL (el piloto lleva el dron con la emisora). Estado: «vuelo manual» |
| F07b · Alarma activa (paso 1: reconocer) | Banda alta. Modo «GUIADO · hover». Panel solo con lo necesario para el primer paso: «ALTA 10:42», título de 34 px «La batería no alcanza para volver», caja «Dron parado en hover» y botón principal «Reconocer» (440 × 96). Batería de la telemetría marcada «ALTA» |
| F07b2 · Alarma reconocida (acción) | Banda «RECONOCIDA 10:43». «Reconocer» desaparece. Aparecen la caja oscura «ACCIÓN · Elegir dónde aterrizar» (30 px), «Batería 30 % · para volver hacen falta 41 %», la caja «Recomendado: P2 · llega con 22 %» y el botón «Elegir destino». En el mapa: «Casa: no llega», «P1: 15 %», «P2: 22 %» |
| F07c · Elegir destino | Paso 2 de 3. Cuatro opciones de 440 × 80 (P2 recomendado, P1, Casa no viable, aterrizar aquí). «Volver» y «Confirmar destino» |
| F07d · Confirmar aterrizaje | Paso 3 de 3. Destino, distancia, batería a la llegada. «Confirmar» en `48, 672` (otra posición que «Confirmar destino»). «Cancelar» |
| F07e · Maniobra en curso | Modo GUIADO. Estados Regreso · Aterrizando · Aterrizado, orden y estado, última posición, «Abortar y elegir otro destino». Vídeo con cámara fija. Línea discontinua del dron a P2 |
| F07h · Dron en hover | El piloto ha pulsado «Hover». Modo GUIADO. El mando dice «Salir de hover». Aviso «Dron parado en hover» en `32, 312` |
| F07i · Foto guardada | Como F07h, con el aviso «Foto guardada · 10:31» y un marcador de foto junto al dron. La foto se hace con la emisora |

### F10 · Inicio del inspector (versión simple)
Barra de estado del inspector. Sin banda de alarmas. Sin mandos de vuelo (RF01).
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Inicio» 32 px |
| Tarjeta «Inspecciones pendientes y en curso» | `32, 152, 1856 × 440` · G1 | Título 24 px. Cuatro filas de 64 px desde y 216: «Peñaltar · Pendiente», «Línea MT tramo 3 · Completada · pendiente de informe» y dos filas de ejemplo. Todas con letra normal (antes dos iban en negrita sin motivo) |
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
| Cabecera de tabla | `32, 232, 1856 × 56` · G1 | «Inspección» (x 32), «Estado» (x 500), «Fecha» (x 812), «Sector» (x 1016), «Pilotos con acceso» (x 1280), «Acciones» (x 1592) |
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
Copia de F11a. Fila «Peñaltar»: «Javier» en «Pilotos con acceso» y el periodo de acceso en «Fecha», en dos líneas de 16 px: «Acceso 15-12 10:00» y «hasta 18-12 10:00». Sin aviso suelto arriba (Kyrylo no veía a qué se refería).

### F14a · Revisar inspección
Barra de estado del inspector.
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `32, 88` | «Línea MT tramo 3 · Completada» 32 px |
| Subtítulo del filtro | `32, 167` | «Prioridad del hallazgo:» 20 px, seminegrita |
| Filtros | `288, 152` · cuatro botones de 180 × 56, separados 12 | «Todas (12)» (elegido), «Alta (4)», «Media (5)», «Baja (3)». Totales de media y baja: ejemplo |
| Mapa | `32, 224, 1076 × 824` · G2 | Ruta volada (línea G5 de 4 px). 12 marcadores circulares de 40 px numerados. Con «Todas» todos con relleno G5 (negro = entra en el filtro) |
| Panel de detalle | `1124, 152, 764 × 896` · G1 | Texto centrado G4: «Elige un hallazgo en el mapa» |

### F14b · Filtro «Alta (4)»
Copia de F14a. «Alta (4)» elegido. Los 4 marcadores de prioridad alta siguen negros. Los otros 8 se quedan en el mapa, en blanco (relleno G0, número G5).

### F14c · Hallazgo del bloque 4
Copia de F14b con el marcador del bloque 4 rodeado por un anillo de 4 px. Panel de detalle (relleno interior 16, contenido de x 1140 a x 1872):
| Bloque | Posición | Contenido |
|---|---|---|
| Título | `1140, 168` | «Bloque 4 · junta 4-5» 28 px |
| Foto actual | `1140, 224, 358 × 202` · G2 | «Foto actual · 18-12-2026» |
| Foto anterior | `1514, 224, 358 × 202` · G2 | «Revisión anterior» (misma escala) |
| Etiqueta | `1140, 448` | «Filtración nueva» 20 px |
| Prioridad | `1140, 508` subtítulo y `1396, 496` · tres botones de 140 × 48 | «Prioridad del hallazgo:» 20 px y «Alta» (elegido), «Media», «Baja» |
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

**Cambios al montarlo en Figma (plugin, 2026-12-15).**
- Un marco solo puede iniciar un flujo. Por eso CU3 y CU4 son un solo flujo, «CU3 y CU4 · Inspectora», que empieza en F01-I.
- La espera de 5 s hacia la alarma va en una copia de F07a, el marco F07a2 (solo CU1). F02 «Volver al vuelo» lleva a F07a2. Así CU2, que empieza en F07a, no salta a la alarma.
- En F07h no hay botón «Foto», porque la foto se hace con la emisora. F07h pasa a F07i tras una espera de 5 s.

### Lista de transiciones
| Desde | Elemento | Disparador | Hacia |
|---|---|---|---|
| F01 | «Entrar» | Clic | F02 |
| F01-I | «Entrar» | Clic | F10 |
| F01 | «Inspector» | Clic | F01-I |
| F01-I | «Piloto» | Clic | F01 |
| Todas | «Cerrar sesión» | Clic | F01 |
| Marcos del piloto | «Inicio» | Clic | F02 |
| Marcos del inspector | «Inicio» | Clic | F10 |
| Marcos del piloto | «Vuelo» | Clic | F07a2 |
| Marcos del inspector | «Inspecciones» | Clic | F11a |
| Marcos de los dos roles | «Registro de eventos», «Histórico de vuelos», «Histórico de revisiones» | Clic | F00 |
| F02 | «Volver al vuelo» | Clic | F07a |
| F02 | «Elegir misión» | Clic | F00 |
| F00 | «Volver» | Clic | Back (marco anterior) |
| F10 | Filas de la tarjeta | Clic | F00 |
| F07a | — | After delay 5 s (solo en el flujo CU1) | F07b |
| F07a | «Hover» | Clic | F07h |
| F07a | «Aterrizar ya» | Clic | F07d |
| F07a | «Volver a casa» | Clic | F07e |
| F07b | «Reconocer» (panel) | Clic | F07b2 |
| F07b2 | «Elegir destino» | Clic | F07c |
| F07c | «Confirmar destino» | Clic | F07d |
| F07c | «Volver» | Clic | F07b2 |
| F07d | «Confirmar» | Clic | F07e |
| F07d | «Cancelar» | Clic | F07c |
| F07e | — | After delay 5 s | F02 |
| F07e | «Abortar y elegir otro destino» | Clic | F07c |
| F07h | «Foto» | Clic | F07i |
| F07h, F07i | «Salir de hover» | Clic | F07a |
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

«Cambiar a cámara fija», los botones del mapa y el campo de comentario no navegan. En la prueba se mira si la persona los encuentra.

## 6. Puntos débiles de este diseño

- **El panel de alarma estrecha el vídeo.** Con la alarma el vídeo pasa a 524 × 568 para dejar sitio al panel sin tapar la ruta. Hay que mirar en la prueba si el piloto lo ve bien.
- **Telemetría sobre el mapa.** Gana espacio de mapa, pero las cajas tapan la franja superior del mapa. Se usa fondo blanco al 92 % para que se lea a pleno sol.
- **«Aterrizar ya» abre F07d con P2.** El mapa dice que «Aterrizar ya» abre «Confirmar aterrizaje» directamente, pero el destino debería ser «aquí». En el prototipo se reutiliza F07d para no añadir marcos. Si da tiempo, un marco F07d-2 con «Destino: aquí, en la vertical».
- **Sin color no se prueba la codificación de las alarmas.** En gris la prioridad solo se ve por el texto y el borde. La codificación redundante (color, icono y texto, E3 apartado 5) solo se podrá evaluar en el prototipo QML.
- **La caducidad se escribe como fecha.** E2 habla de «72 h», pero el diálogo pide fecha y hora. Es más flexible, pero obliga a calcular y da más ocasiones de error al teclear. Por eso el diálogo muestra «Dentro de 72 h». En la prueba se mira si la persona pone la fecha correcta.

## 7. Decisiones tomadas (2026-12-15, Kyrylo)

- La pantalla 10 se dibuja en versión simple (F10). Las tareas de la inspectora empiezan en «Iniciar sesión».
- Los valores de P1 (15 %) y de la batería disponible y necesaria (30 % y 41 %) se quedan como ejemplo del dibujo. No están en E2.
- La caducidad del acceso se elige con campos de fecha y hora, no con botones fijos.
- Las variantes «modo manual» y «sin enlace» de la pantalla 7 no van en Figma. Se hacen en el QML (paso 4).

## 8. Cambios en la pantalla «Vuelo» tras la revisión de Kyrylo (2026-12-15)

Estos cambios se apartan de E2 o E3. Hay que explicarlos en el apartado «Cambios» del documento de E4.

| Cambio | Antes (E2/E3) | Ahora | Motivo |
|---|---|---|---|
| Cámara | La estación ajusta pitch, zoom y hace la foto (E3 P13, E2 CU2) | La estación solo cambia entre cámara fija y de grabación. Pitch, zoom y foto se hacen con la emisora | Pulsar botones en el portátil con el dron en vuelo no es realista |
| Hover con la alarma | El dron sigue la misión mientras el piloto decide (E2 CU1). Hover automático solo con geovalla (ALM-06) | Con una alarma alta el dron pasa a hover y la interfaz lo dice («Dron parado en hover», modo «GUIADO · hover») | Decisión de Kyrylo: el piloto lleva la misión y el dron se para ante una alarma |
| Texto de la alarma | Causa, consecuencia, acción, hora y posición (E3 P09, ISA-18.2) | Título (la causa), estado del dron, acción destacada y batería. Sin repetir la causa | Menos texto, reacción más rápida |
| Botones de la alarma | «Reconocer» en la banda y en el panel. «Abrir asistente» | Un solo «Reconocer», grande, en el panel de alarma. «Elegir destino» en lugar de «Abrir asistente» | En la banda el botón era pequeño. Un botón por acción, con un nombre que dice lo que hace |
| Rumbo | Tarjeta «Rumbo» | Brújula en el centro de la telemetría | Se lee de un vistazo |
| Disposición | Mapa y telemetría en columnas | Mapa en todo el ancho, telemetría, brújula, PNR y vídeo grande encima | Ver el mapa y el vídeo mientras se vuela |
| Telemetría | Siete datos en una fila | Tres grupos: vuelo (posición, altitud, velocidad, rumbo), dron (batería, enlace, satélites) y misión | El piloto mira la telemetría una fracción de segundo, a veces de reojo. Sabe en qué grupo está el dato que busca (Kyrylo, piloto y usuario entrevistado en E1) |
| Barra de estado en vuelo | «Inicio» y «Cerrar sesión» | Sin esos botones | Cerrar sesión con el dron en vuelo es peligroso |
| «Inicio» en la barra | A la derecha, junto a «Cerrar sesión» | A la izquierda | Kyrylo lo leyó como «Iniciar sesión» |
| Barra del inspector | «Sin vuelo activo» y «Sin vuelo» | Solo nombre, «Inicio» y «Cerrar sesión» | Datos de vuelo que no sirven a la inspectora |
| Inicio de sesión | Dos pantallas sin elegir rol | Selector «Piloto» / «Inspector» | El usuario dice con qué rol entra |
| Inicio del piloto | Tres botones iguales en fila | «Elegir misión» en la tarjeta de la misión, junto a «Volver al vuelo». Abajo, un recuadro «Consultar» con los dos registros | Son funciones distintas. En la misma fila parecían un solo grupo (ley de continuidad) |
| Misión activa | Solo nombre, estado y acceso | Con una descripción corta | El piloto sabe qué va a volar sin abrir la misión |
| Estado del dron en «Inicio» | «En vuelo · modo manual» | Se quita | El piloto no vuelve a «Inicio» con el dron en vuelo |
| Acceso concedido (F11d) | Aviso arriba a la derecha | Periodo en la columna «Fecha» de la fila | El aviso no decía de qué fila era |
| Geovalla | Zona prohibida: la alarma salta al entrar (E3 ALM-06 «Dentro de zona prohibida») | Límite de la zona permitida, discontinuo, alrededor de la ruta con P1 y P2. La alarma salta al salir del límite | Se vuela dentro de la geovalla. Hay que cambiar el texto de ALM-06 |
| Modo en vuelo | Modo automático: el dron sigue la ruta (E3 4.1) | Modo MANUAL: el piloto lleva el dron con la emisora. Con una alarma alta, hover automático (modo «GUIADO · hover») | Decisión de Kyrylo |
| Mandos en modo manual | Deshabilitados en modo manual (E3 4.1). «Pausar/Reanudar» | Activos. «Hover» para el dron en el sitio y «Salir de hover» devuelve el mando a la emisora | Con el piloto a mando, un botón para parar el dron al momento |
| Orden de la alarma | Reconocer y elegir en el mismo panel | Paso 1: solo «Reconocer». Paso 2: acción, batería, destino recomendado y «Elegir destino» | Lo primero es reconocer. Menos información a la vez, reacción más rápida |
| Prioridad del hallazgo (F14a–F14c) | Filtro «Todas · Alta · Media · Baja» y botones de prioridad sin subtítulo | Subtítulo «Prioridad del hallazgo:» delante del filtro y de los botones del panel | Kyrylo (revisión del 2026-12-16) no sabía qué era «Alta». Además, las alarmas usan las mismas palabras (alta, media, baja) y se confundía con su prioridad. Se mantiene el filtro porque es un paso de CU4 (E2) |
| Barra de estado | 64 px de alto. «Inicio» como botón secundario | 72 px de alto y todo lo de debajo baja 8 px. «Inicio» con fondo oscuro (#111111) | Kyrylo (2026-12-16) quería una barra más alta (pidió 74 px). Se deja en 72 para seguir la rejilla de 8 px. «Inicio» oscuro: cambio de Kyrylo en Figma |
| Datos repetidos (F07, F02) | Batería tres veces (barra, telemetría, barra PNR). Enlace y GPS dos veces. En F02, barra y tarjeta «Estado del dron» | Un dato, un sitio. En vuelo, batería, enlace y satélites van en el grupo «Dron» de la telemetría, junto a los datos de vuelo. La barra de estado no los repite. La barra PNR solo da el margen. En F02 van en la barra (no hay telemetría) | Kyrylo (2026-12-16) vio la batería repetida y pidió el grupo «Dron» en la telemetría. Nielsen H8 y Wickens P3. Gestalt, región común: los datos del dron juntos |
| «Satélites» en la telemetría | Grupo «Dron» con batería, enlace y satélites | Sin satélites | Kyrylo (2026-12-16), como piloto: no sabe qué indica. Lo que importa (perder el GPS) ya es una alarma. H2, lenguaje del usuario, y H8 |
| Barra PNR | Gris desde la izquierda hasta la batería. A la izquierda de la marca PNR no había nada útil | Empieza en la marca PNR. El gris es solo el margen. Sin margen, vacía y con «Faltan 11 % para volver» | Kyrylo (2026-12-16). Wickens P1: el indicador muestra solo lo que se decide (si se puede volver). H8 |
| Mapa y botones del zoom | Botones pegados a la barra PNR, geovalla más baja que el vídeo | Geovalla con el mismo arriba y abajo que el vídeo. Botones a la altura de la geovalla | Kyrylo (2026-12-16). Gestalt, continuidad: bordes alineados se leen como una rejilla |
| Alineación (F07) | Vídeo en x 70. Panel más alto que el vídeo, pegado a la barra PNR. Mandos a 8 px del borde de abajo | Bordes izquierdos en x 32. Panel, vídeo y mapa con el mismo arriba y abajo. Mandos de 80 px | Kyrylo (2026-12-16). Gestalt, continuidad: bordes alineados. Más aire entre bloques (proximidad: lo separado se lee como otro grupo) |
| Navegador en la barra | Botón oscuro «Inicio» solo con texto (parecía «Iniciar sesión»). Botones grandes en F02 y F10 para ir a las otras pantallas | Navegador arriba a la izquierda en todas las pantallas del piloto y de la inspectora. «Inicio» es un botón con una casa (oscuro en la pantalla de inicio). Las demás entradas son enlaces de texto, como en una web, y la actual va en negrita y subrayada. Piloto: Inicio, Vuelo, Registro de eventos, Histórico de vuelos. Inspectora: Inicio, Inspecciones, Histórico de revisiones, Registro de eventos. Se quitan los botones grandes repetidos de F02 y F10 | Kyrylo (2026-12-16). H1 (dónde estoy), H3 (salir a cualquier pantalla), H6 (casa con texto), H8 (un camino por destino). «Registro de eventos», «Histórico de vuelos» e «Histórico de revisiones» llevan a F00 porque no están en la prueba. En vuelo la banda de alarmas sigue visible fuera de «Vuelo» |
| Nombre del usuario y misión | A la izquierda, después del navegador. La caja del modo en la barra | A la derecha, junto a «Cerrar sesión», en este orden: enlace, GPS y batería (solo en «Inicio»), misión y nombre. El navegador a 18 px | Kyrylo (2026-12-16). Gestalt, proximidad: quién ha entrado y cómo salir van juntos. A la izquierda solo queda la navegación. A 16 px los enlaces se leían pequeños |
| Modo de vuelo | Caja «Modo: …» en la barra de estado | Ficha «Modo» en la telemetría, junto a «Misión» (ficha de misión de 190 px, ficha de modo de 250 px) | Kyrylo (2026-12-16). Gestalt, proximidad: el modo es un dato del vuelo y va con los otros datos. Wickens P3: se lee de un vistazo junto a la misión |
| Botón de F07c | «Aterrizar aquí», igual que la opción de aterrizar en la vertical | «Confirmar destino» | Kyrylo (2026-12-16). H4, consistencia: dos controles con el mismo nombre y distinto efecto confunden |
| Botones del zoom | Fuera del mapa, a su derecha | Dentro del mapa, arriba a la derecha | Kyrylo (2026-12-16) no vio que eran del mapa. Gestalt, región común: lo que está dentro del mismo marco se lee como un grupo |
| Panel del asistente (F07b–F07e) | A la izquierda (x 32). El destino se elige en el mapa, a la derecha, y se confirma a 1000 px | A la derecha del mapa (x 1416). Con la alarma el mapa pasa al centro y el vídeo se estrecha a la izquierda | Kyrylo (2026-12-16). Ley de Fitts y Gestalt, proximidad: elegir y confirmar juntos. Se probó entre el vídeo y el mapa y no le gustó. Riesgo: el mapa cambia de sitio al saltar la alarma (ISA-101 pide sitio fijo). Mirar en la prueba con usuarios |
| «Recomendado» en F07b2 | Antes de elegir destino ya decía «Recomendado: P2» | Solo en F07c, junto a las opciones | Kyrylo (2026-12-16). Cada dato en el paso donde se usa. H8 |
| Panel de alarma (F07b–F07e) | Repetía prioridad, hora y título de la banda | Solo lo que hay que hacer. La banda dice qué pasa | H8. Cada dato repetido compite con el importante |
| Botón de la cámara | En la fila de los mandos de vuelo | Sobre el vídeo | Norman, mapping: el mando junto a lo que controla. Gestalt, proximidad: en la fila de mandos parecía un mando de vuelo |
| Mandos de vuelo | Relleno negro, iguales y a la misma distancia | Con borde, sin relleno, iguales y a la misma distancia. Con la alarma de batería, «Aterrizar ya» en negro | Wickens P3: si todo está resaltado, nada lo está. Kyrylo (2026-12-16) no quiso separar «Aterrizar ya» con un hueco: se resalta solo el mando que responde a la alarma activa |
| Pasos del asistente | «Paso 2 de 3» solo en F07c | «Paso 1 de 3» al reconocer (F07b). «Paso 2 de 3» al elegir destino (F07b2 y F07c) | Kyrylo (2026-12-16). Nielsen H1: el piloto sabe en qué paso está y cuántos quedan |
| Tamaño del texto | Etiquetas de 12–14 px | 16 px como mínimo | Tema2: mínimo 16 px. Portátil a pleno sol |
| Marcadores del mapa (F14a, F14b) | Los de prioridad alta en negro siempre. Con el filtro «Alta» los demás desaparecen | Negro = entra en el filtro elegido. Con «Todas», todos negros. Con «Alta», los de alta negros y los demás en blanco, sin desaparecer | Kyrylo (2026-12-16): el negro no tenía leyenda. Ahora significa lo mismo en todos los estados. Los demás hallazgos siguen en la ruta y dan contexto. E2 CU4 dice «muestra solo los hallazgos con esa prioridad»: se cumple resaltando, no ocultando |

## 9. Cambios del 2026-12-18 (Figma y QML)
Si algo de los apartados 3 a 5 no coincide con esto, vale esto.

| Marcos | Qué son |
|---|---|
| F07c-P1, F07c-A, F07d-P1, F07d-A | Elegir y confirmar P1 o «Aterrizar aquí» |
| F07d-S, F07d-H, F07h2 | Confirmar el aterrizaje sin alarma (en vuelo y desde hover) y hover tras abortar |
| F07e, F07e2, F07e3 | Fases Regreso, Aterrizando y Aterrizado. Final -P1, -A, -C o -S: en P1, aquí, en casa o aquí sin alarma |
| F14b-M, F14b-B, F14c-T | Filtros Media y Baja. Hallazgo abierto con «Todas» |
| F02-T, F02-A0, F02-A | Inicio con el dron en tierra, con la alarma activa y con la alarma reconocida |
| F08, F08-A0, F08-A, F08-T, F08-I | Registro de eventos: sin alarma, activa, reconocida, dron en tierra e inspectora |
| F09, F09-A0, F09-A | Histórico de vuelos: sin alarma, activa y reconocida |
| F16, F16-E | Histórico de revisiones, antes y después de exportar el informe |

- Los enlaces del navegador llevan a F08, F09 y F16, no a F00. Con una alarma, estas pantallas se abren encima del vuelo, y «Vuelo» vuelve al mismo paso.
- F10: «Abrir» en la fila «Línea MT tramo 3» lleva a F14a. Los otros «Abrir» llevan a F00. F15d: «Ir al histórico» lleva a F16-E.
- «Generar informe» está en todos los marcos de «Revisar inspección».
- El texto secundario pasa de #555555 a #3A3A3A.
- Los motivos están en `evaluacion_simulada.md`, apartado 4. Qué responde y qué no: `funciones_prototipo.md`.

### Vídeo
- El vídeo es un componente interactivo de Figma: «Vídeo grande» y «Vídeo pequeño», con las variantes Cámara = Grabación y Cámara = Fija. El botón cambia de variante.
- Las esperas de los marcos estaban mal puestas: la API de Figma las pide en segundos y el plugin ponía milisegundos. La alarma no salía sola en Figma. Corregido y probado.

## 10. Revisión con la Gestalt (2026-12-18)
Base: Tema 6, «Principios de Buena Composición» (P1–P6 de Wickens) y «Leyes de la Gestalt». Revisión hecha por Claude Code, sin usuarios.

### Corregido en las pantallas nuevas (F08, F09, F16)
| Problema | Cambio | Principio |
|---|---|---|
| El histórico de revisiones tenía las columnas en otro orden que «Inspecciones» (F11a) | Mismo orden y mismo sitio: inspección, estado, fecha, sector. El nombre va en negrita. El histórico de vuelos sigue el mismo orden | Similitud y continuidad |
| La columna de botones no tenía título | «Acciones», como en F11a | Similitud |
| La severidad «Alta» no se distinguía en la tabla | Recuadro y negrita, como «ALTA» en la banda | Similitud, P3 |
| La falta de informe se escribía de dos formas: «—» y «Sin informe» | Siempre «Sin informe» | Similitud |
| La flecha de los desplegables casi no se veía | Flecha más grande | P5, controles visibles |

Ya cumplían: filtros juntos y encima de su tabla (proximidad), tabla con cabecera gris y líneas (P1), enlace activo subrayado (P2), bordes izquierdos en x 32 (continuidad) y espacio libre abajo (P4).

### Corregido en las pantallas anteriores
Kyrylo decidió qué cambiar (2026-12-18). Hecho en Figma y en el QML.

| Marco | Problema | Principio | Cambio |
|---|---|---|---|
| F14a–F14c | Dos filas iguales con el texto «Prioridad del hallazgo». Una filtra el mapa y la otra cambia el hallazgo | Similitud | La del mapa se llama «Filtrar por prioridad» |
| F07e | Las fases Regreso, Aterrizando y Aterrizado parecían botones, pero no se pulsan | Similitud, continuidad | Tres pasos unidos por una línea. Hecho: ✓. Actual: negro y en negrita |
| Banda, F07b, F07h | «+1 alarma» y «Dron parado en hover» parecían un botón y un campo, pero solo informan | Similitud | Texto sin recuadro. En el panel, título como en los otros pasos |
| F07c | El negro significaba a la vez «elegido» y «acción principal» | P3 | El destino elegido lleva borde grueso y ✓. El negro queda para la acción principal |
| F10 | Las filas parecían campos de texto. No se veía que se pueden abrir | Similitud, P5 | Botón «Abrir» en cada fila, como en F11a |
| F10 | El título decía «pendientes y en curso», pero hay una «Completada · pendiente de informe» | P1 | «Trabajo pendiente» |
| F07 | La telemetría no llegaba al borde derecho del mapa y de la barra PNR | Continuidad | El dato «Modo» es más ancho. Termina en x 1888 |
| F07 y pantallas con alarma | «Cerrar sesión» desaparecía y quedaba un hueco | Tema 6: deshabilitar, no ocultar | En gris |
| F07b–F07d | «Salir de hover» parecía activo con la alarma, pero no respondía | Tema 6, P5 | En gris hasta resolver la alarma |

Sin cambiar, por decisión de Kyrylo: los filtros, «Piloto / Inspector» (F01) y la prioridad del hallazgo siguen en negro cuando están elegidos.
