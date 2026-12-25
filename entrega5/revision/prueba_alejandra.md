# Prueba manual de la entrega 5 · Alejandra Franco Vicente

- Fecha de inicio 25/12/2026
- Versión probada de main 27689c7. La numeración del informe sigue el registro de fallos de la revisión de270a4.
- Windows, Qt 6.12.0, MinGW de 64 bits, simulador de demostración. La prueba manual usa la carpeta de datos predeterminada. La compilación de comprobación se abrió con datos independientes
- Prueba manual cerrada el 25/12/2026. Se realizaron los 35 pasos y se registraron las cinco respuestas de Alejandra.
- Tras reiniciar, Javier pudo consultar los 12 puntos de la ruta y las tres alarmas. Elena recuperó el hallazgo «Bloque 1» con su foto, descripción y prioridad alta.
- Queda por reproducir el solapamiento de P1 con el punto 10 al alejar el mapa (95). Según Alejandra, la falta de sonido de las alarmas solo ocurre en su ordenador (96).
- Las observaciones de usabilidad 97 a 100 quedan pendientes de valoración. Los fallos 88 y 93 ya constan en el registro del equipo.

## Preparación técnica

Se compiló EstacionTierra con sonido y se abrió con datos independientes. También se inició la compilación Debug del clon de entrega 5 desde Qt Creator. La sesión de Javier que se ve en la captura no figura en la base de datos independiente, donde solo consta la creación de la base. El código de la entrega se mantiene sin cambios.

- Al preparar la compilación, MinGW no localizó libwinpthread-1.dll. Se usó una copia temporal del compilador con la biblioteca de su propia instalación.
- MinGW emitió avisos en Navegacion.cpp (líneas 72 y 97) y en tst_logica.cpp (línea 3223). Quedan para revisar después.
- En la primera ejecución sin pantalla, Qt no encontraba las fuentes. Fallaron el ancho de «DRN-01», la división en líneas del aviso de un botón y la comprobación de opciones tapadas con nueve destinos sin GPS. Los tres casos pasaron al repetir con QT_QPA_FONTDIR apuntando a entrega5/app/letra. La aplicación no se ha modificado.
- Lógica en Windows con Inter, 233 pruebas superadas y ninguna fallida ni omitida. Qt enumera 231 casos más la inicialización y el cierre. El traspaso de Kyrylo indica 239. Falta contrastar los recuentos con el equipo.
- Interfaz en Windows con Inter, 87 pruebas superadas y ninguna fallida ni omitida. Qt enumera 85 casos más la inicialización y el cierre. El traspaso indica 93. Los dos archivos de pruebas compilados coinciden con los del clon.
- En la prueba laCasaEsUnCirculoConH, Qt mostró una vez «DelegateModel::cancel: index out range 10 0». La prueba pasó. En las capturas se distingue la H del punto de origen. Los solapamientos de los pasos 6, 25 y 35 se documentan por separado (95 y 99).
- En el paso 30 se abrió el PDF desde el histórico con Acrobat.
- Estos resultados técnicos se registran aparte de las observaciones de Alejandra.

## Antes de empezar
- El asistente compila la última versión y la abre (`entrega5/app/README.md`). Se cierran las copias antiguas, porque dos versiones se reparten el mismo dron.
- Sonido encendido.
- Se utilizaron los usuarios de prueba Javier y Elena, descritos en el README de la aplicación.
- Un vuelo dura unos dos minutos. Si termina, se aterriza y se empieza la misión otra vez.
- «Simular situación» pone los fallos. «Todo normal» los quita.
- La persona dice el número del paso, qué ha pulsado y qué ha visto, mejor con una captura. El asistente apunta cada fallo en `fallos.md`, desde el 95.
- **Con solo 20 minutos:** pasos 5, 9 y 10, y después la parte 4.

## 1. Acceso (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 1 | «Piloto» → un usuario que no existe → «Continuar» | El error explica qué hacer | Superado. Al introducir `prueba9472`, el campo se marca en rojo y aparece «No hay ningún piloto con ese usuario. Revíselo o vuelva atrás para cambiar de rol». |
| 2 | «Atrás» → «Registrarse» → «Piloto» → «Continuar» en gris | Sale «Falta: …» | Superado. En «Se registra como piloto», con ambos campos vacíos, «Continuar» aparece en gris y se muestra «Falta: nombre, usuario» debajo del botón y en el aviso emergente. |
| 3 | Rellenar los datos. Primero dos contraseñas distintas, después iguales, de 8 caracteres o más | Primero un error. Después se crea el usuario | Superado. Con contraseñas distintas se vacían ambos campos, se resalta el segundo en rojo y aparece «Las dos contraseñas no son iguales. Escríbalas otra vez». Con ambas iguales se crea el piloto `alejandra123` y se muestra «Usuario creado. Escriba la contraseña para entrar». |
| 4 | Entrar con él, salir con el icono de la puerta y entrar como `javier` | Se entra y se sale sin problemas | Superado. El CSV recoge el alta de «alejandra123» a las 21:14, el inicio y cierre de sesión de Alejandra a las 21:15 y el acceso de Javier como piloto a las 21:16. La captura muestra Inicio sin misión ni alarmas activas. |

**Comprobación adicional de acceso.** En «Entra como piloto», con el campo Usuario vacío, «Continuar» está en gris. Se ve «Falta: usuario» debajo del botón y en el aviso emergente situado encima.

## 2. Misión nueva (10 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 5 | «Nueva misión» → nombre, fecha de hoy, «Cargar archivo» → `entrega5/app/ejemplos/mision_ejemplo.geojson` → «Guardar y preparar» | La ruta y la zona salen en el mapa | Superado. Con 25-10-2026 aparece «La fecha ya ha pasado» y se conservan los datos y la ruta. Al corregir la fecha se abre «Preparar misión · Prueba Alejandra». Se ven los 6 puntos de ruta (H y 2 a 6), la geovalla y P1 y P2. Estimación inicial de 1,8 km, 2 min y 9 % de consumo. |
| 6 | Cambiar el zoom y mover el mapa | Los rótulos no tapan botones ni puntos | Con incidencia 95. Al ampliar se distinguen P1 y el waypoint 10. Al alejar, P1 oculta el número 10. No se aprecia que las marcas tapen botones. Alejandra indica que colocó dos puntos de emergencia casi en el mismo sitio por accidente. Ese solapamiento queda fuera de la incidencia. |
| 7 | «Waypoint»: añadir dos puntos, arrastrar uno, cambiar la altura de otro y borrar otro | Cambian la longitud y el consumo | Superado. Alejandra confirma que pudo arrastrar un waypoint, cambiar la altitud de otro y borrar otro. Los clics añadieron puntos de ruta. Al pasar de 6 a 11 puntos la estimación cambió de 1,8 km, 2 min y 9 % a 2,7 km, 3 min y 14 % antes del borrado. |
| 8 | «Punto de emergencia»: añadir dos más | Salen en la lista de la derecha | Superado. Se observan cuatro puntos de emergencia en lugar de dos. El panel muestra «P2 a 9 m · P1 a 53 m · P3 a 245 m y 1 más», según D51. Dos puntos se colocaron juntos por accidente. |
| 9 | «Comprobación prevuelo» → «Iniciar misión» en gris | Dice qué falta | Superado. En «Misión de ejemplo», con el mapa descargado, se abrió la confirmación de inicio. En «Prueba sin mapa» solo falló la comprobación del mapa offline. El panel indicó que faltaba descargarlo. Al pulsar «Iniciar misión» en gris apareció «No se puede iniciar: falta 1 comprobación» y la misión no se inició. |
| 10 | «Descargar mapa» → «Descargar» → «Volver a la misión» → «Comprobación prevuelo» → «Iniciar misión» → confirmar | El dron vuela en modo MANUAL | Superado. Tras el bloqueo por falta de mapa, la misión «Prueba sin mapa» se inició en modo MANUAL. La captura muestra «Estado: vuelo manual», WP 1 de 6, 11 m de altitud, 7,8 m/s de velocidad y ninguna alarma activa. |

**Observación del guion para los pasos 9 y 10.** El archivo `mision_ejemplo.geojson` incluye la referencia a `mapa_ejemplo.png`. La pantalla indica «Descargado · imagen de la misión». En este estado no aparece «Descargar mapa». Para comprobar el bloqueo por falta de mapa y la descarga se necesita una misión sin imagen y sin mapa descargado. Es una limitación del ejemplo elegido para la prueba.

## 3. Vuelo normal (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 11 | Mirar la telemetría de reojo | Se encuentra cada dato enseguida | Superado. Alejandra indica que le resulta fácil localizar de un vistazo la batería, la velocidad, la altitud, la posición y el modo de vuelo. |
| 12 | Pulsar el icono de la puerta | No deja salir: hay una misión en curso | Superado. Al pulsar la puerta, el vuelo continúa y aparece «No se puede cerrar la sesión: hay una misión en curso». |
| 13 | «Hover», esperar, «Salir de hover» | Se para, sale una foto en el mapa y sigue | Superado. Alejandra confirma que el dron se detuvo en Hover y reanudó el vuelo al salir. En la captura se ven el marcador de la foto en el mapa y el estado de vuelo manual. |
| 14 | «Aterrizar ya» → «Cancelar» | No pasa nada | Superado. Alejandra confirma que, tras pulsar «Aterrizar ya» y «Cancelar», el vuelo continuó. |

## 4. Alarmas y emergencias (20 min, lo más importante)
Antes de cada paso, menos el 19, se pulsa «Todo normal». Se escucha si hay sonido y si se calla con «Reconocer».

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 15 | «Fuera de la ruta» → «Volver a la ruta», sin «Reconocer» | La alarma queda reconocida sola | Superado. En «Misión de ejemplo» apareció la alarma de prioridad baja «Fuera de la ruta». Al pulsar «Volver a la ruta» quedó reconocida a las 21:49 y el dron pasó a modo GUIADO. Al recuperar la ruta, se cerró la alarma y volvió a modo MANUAL. |
| 16 | «Viento fuerte» → «Reconocer» | El sonido se calla | Con incidencia 96. Alejandra confirma que la alarma de viento aparece y pasa a «Reconocida» al pulsar el botón. No se oyó el aviso inicial y no se pudo comprobar el silenciamiento. |
| 17 | «Altitud máxima superada» | La banda dice que se baje con la emisora | Aviso visual superado. A 126 m se resaltó la altitud en naranja y la banda de prioridad media indicó «Altitud máxima superada · Descienda con la emisora». Alejandra confirma que tampoco se oyó esta alarma (incidencia 96). |
| 18 | «La batería no alcanza para volver» → «Reconocer» → «Elegir destino» → «Volver a casa» en gris | Explica lo de la batería. El dron no se mueve | Comprobación visual y de bloqueo superada. El dron quedó en hover automático a 0,0 m/s. La alarma de batería se reconoció y el panel indicó que Casa no estaba disponible. Al pulsar «Volver a casa» en gris apareció «Volver a casa: la batería no alcanza». El dron siguió en hover. La batería bajó del 19 % al 17 % y al 15 %. Alejandra indica que tampoco se oyó esta alarma de prioridad alta (incidencia 96). |
| 19 | Sin quitarla, añadir «Pérdida de GPS y recuperación». Después «Aterrizar aquí» y confirmar | La batería no sube. El dron aterriza | Aterrizaje comprobado. Al añadir la pérdida de GPS se ven dos alarmas y la última posición válida. La batería bajó del 15 % al 10 % y se mantuvo al 10 % al iniciar el descenso. No se oyó el aviso de GPS (incidencia 96). Tras confirmar «Aterrizar aquí», la altitud bajó de 112 a 108 m. En «Misión de ejemplo» el CSV recoge la orden a las 21:59, «aterrizado aquí» a las 22:00 y el cierre del vuelo a las 22:01. |
| 20 | Vuelo nuevo. «Pérdida de enlace y recuperación» → «Reconocer» → esperar más de 10 segundos → «Todo normal» | El dron vuelve solo a casa. Después se puede seguir el vuelo | Regreso automático y recuperación del enlace comprobados. En «Prueba Alejandra» (WP 1 de 10) se perdió el vídeo, se congeló la telemetría y se bloquearon las órdenes. A los 45 s la alarma ya figuraba como reconocida y el regreso se indicaba como previsto, sin confirmar. Al recuperarse el enlace al 100 % se confirmó el aterrizaje automático en casa. En «Prueba enlace» (WP 5 de 12, 22:10) el enlace pasó del 0 % al 95 %. Volvieron el vídeo y la telemetría, desapareció la alarma y el panel «Enlace recuperado» ofreció «Continuar el vuelo» durante el regreso automático en modo GUIADO a 60 m. Alejandra confirma que pudo retomar el vuelo en modo MANUAL. El CSV muestra el aterrizaje en casa a las 22:11 y un nuevo inicio en MANUAL ese mismo minuto. No permite verificar que retomara el control en ese mismo vuelo. El aviso sonoro sigue sin oírse (incidencia 96). |
| 21 | «Salida de la geovalla» → «Reconocer» → «Volver a la ruta» | La zona se pone roja y después normal | Superado en pantalla. En «Prueba enlace» (22:12) apareció la alarma de prioridad alta «Fuera de la zona permitida». La geovalla y la posición se marcaron en rojo y el dron se detuvo en hover (0,0 m/s). Tras la orden «Volver a la ruta», la geovalla recuperó el trazo discontinuo y apareció «Sin alarmas activas» durante el regreso guiado a 5,3 m/s. Alejandra confirma que los avisos siguen sin oírse (incidencia 96). |
| 22 | «Viento fuerte y batería que no alcanza» → «Ver 2 alarmas». Arrastrar la lista, elegir destino y aterrizar | No hay rombos sueltos (fallo 90) ni alarmas escondidas sin aviso (89) | Superado en la comprobación visual. En «Prueba enlace» (22:13), la alarma alta de batería tuvo prioridad sobre la media de viento. El dron se detuvo en hover. Tras reconocer la batería, el viento pasó al primer puesto. Se reconocieron las dos y se aterrizó en P1 a las 22:14. El vuelo se cerró como «Interrumpido» a las 22:17 al quedar parte de la ruta sin recorrer. En «Prueba compartida Alejandra.» (22:55) se activaron «Fuera de la ruta», «Batería baja» y «Viento fuerte». La lista mostró «Hay 1 alarma más abajo» y, al arrastrar, «Hay 1 alarma más arriba y 1 más abajo». No se ven rombos fuera de la lista ni avisos ocultos sin indicación en las dos posiciones capturadas (89 y 90). La segunda captura corresponde a una posición intermedia. El problema de sonido se registró como incidencia local (96). |

## 5. Históricos del piloto (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 23 | «Registro de eventos» → una alarma → «Abrir» | Qué significa y qué hacer | Superado. Se abrió el detalle de «La batería no alcanza para volver» en «Prueba enlace» (DRN-01, Javier). Muestra la hora de activación (22:13), el reconocimiento por Javier (22:14), la resolución (22:17) y la posición. Explica la causa (batería insuficiente para volver), la consecuencia (aterrizaje lejos del piloto) y la acción «Elija dónde aterrizar». |
| 24 | «Exportar» | El archivo se guarda | Superado. El aviso «Registro exportado» muestra Registro_25-12-2026_2.csv. Excel abre el archivo y separa los campos. Se han comprobado en el CSV los 174 eventos, todos con ocho campos y fecha y hora válidas. Los signos #### de la columna Hora en Excel se deben al ancho de visualización. El aviso de la aplicación abrevia la ruta de destino (observación 97). |
| 25 | «Histórico de vuelos» → un vuelo → «Abrir» | El camino volado y las alarmas | Superado. Se abrió la primera fila de «Prueba enlace» (vuelo de las 22:11). El mapa distingue la ruta prevista y la volada hasta P1. El panel indica 5 min, 1,1 km y 3 de 12 waypoints. Las cinco alarmas coinciden con las activaciones del CSV. Hubo una salida de ruta, una salida de la geovalla, dos avisos de viento fuerte y uno de batería insuficiente. El primero de viento se resolvió antes de activarse el segundo, ambos a las 22:13. Se anotan dos observaciones de legibilidad (98 y 99). |

## 6. Inspectora (15 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 26 | Entrar como `elena` → «Inspecciones» → «Línea MT tramo 3» → «Abrir». Cambiar los filtros | Lo elegido lleva ✓ | Superado. Elena abrió «Línea MT tramo 3» (Completada). El filtro activo se distingue por la marca ✓ y el borde grueso. «Todas» resalta los 12 hallazgos, «Alta» el 2, el 4, el 7 y el 10, «Media» el 1, el 5, el 8, el 9 y el 12 y «Baja» el 3, el 6 y el 11. Los demás puntos conservan el número sobre fondo blanco. |
| 27 | Abrir un hallazgo, escribir un comentario, guardar y «Añadir foto» | Se guarda todo | Superado. En el hallazgo 12 de «Línea MT tramo 3» se añadió h5.jpg y se guardó el comentario «Se recomienda revisar este elemento en la próxima inspección.». Se mostraron las confirmaciones «Foto añadida ✓» y «Comentario guardado ✓». Alejandra confirmó que, tras seleccionar el punto 5 y volver al 12, seguían visibles tanto la foto como el comentario. |
| 28 | Abrir otra vez la inspección → «Nuevo hallazgo desde foto» → rellenar y guardar | Sale el hallazgo nuevo | Superado. Elena creó «Bloque 13» en «Línea MT tramo 3» con h1.jpg, la descripción «Posible deterioro superficial pendiente de revisión.» y prioridad alta. El punto 13 aparece seleccionado en el lugar marcado y su ficha conserva la fotografía, la descripción y la prioridad. El total pasó de 12 a 13 y los de prioridad alta de 4 a 5. Se mantuvieron 5 de prioridad media y 3 de baja. |
| 29 | «Generar informe» → cambiar el orden con las flechas → «Pasar a firmar» → «Exportar PDF y JSON» en gris. Firmar con el ratón y exportar | Primero pide la firma. Después exporta | Superado. Elena situó el hallazgo 2 antes del 1 en la lista y la vista previa. «Exportar PDF y JSON» quedó deshabilitado hasta firmar. A las 22:39 se crearon Linea_MT_tramo_3_2.pdf y Linea_MT_tramo_3_2.json. Ambos conservan los 13 hallazgos en el orden elegido, el comentario del 12 y el nuevo «Bloque 13». En la tercera página del PDF se ven la foto del 13 y la firma de Elena. Observación 100 sobre el alcance indicado en la cabecera. |
| 30 | «Histórico de revisiones» → «Abrir informe» | Se abre el PDF con las fotos y la firma | Superado. En «Histórico de revisiones», «Línea MT tramo 3» figura como completada y asociada a Linea_MT_tramo_3_2.pdf. Al abrir el informe, Acrobat muestra la página 1 de 3 con los 13 hallazgos, el mapa y el hallazgo 2 en primer lugar. Las fotos y la firma de Elena en la última página se verificaron directamente en ese PDF en el paso 29. |
| 31 | «Nueva inspección» → sector → «Vincular ruta» → guardar → «Dar acceso» a Javier | Javier tiene acceso | Superado. Elena guardó «Prueba compartida Alejandra.» para el 25-12-2026 en Tramo 3, con «Bloques 1 a 12.» y una ruta de 2,0 km y 12 waypoints. El resumen de acceso indica a Javier como piloto y caducidad el 28-12-2026 a las 22:45 (72 h). Alejandra confirma que la misión aparece en la cuenta de Javier y permite descargar el mapa. |

## 7. Dos ventanas (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 32 | En la primera ventana, entrar como `javier` e iniciar la misión de Elena. Hay que descargar el mapa | El dron vuela | Superado. Tras descargar el mapa, Javier inició «Prueba compartida Alejandra.». La vista de vuelo muestra el DRN-01 en WP 1 de 12, a 50 m, con un 99 % de batería. La orden de hover de las 22:51 figura como enviada y se confirma el vuelo estacionario a 0,0 m/s. |
| 33 | Abrir una segunda instancia de EstacionTierra.exe con la misma carpeta de datos y entrar como `elena` | Se abre la segunda ventana | Superado. En Windows, Alejandra confirma que la ventana de Javier sigue abierta y que, al iniciar sesión como Elena en la segunda, aparece la inspección «Prueba compartida Alejandra.». Se abrió la segunda ventana antes del vuelo para preparar la prueba de supervisión. |
| 34 | Abrir en ella la misma inspección | Elena ve el vuelo, pero no lo maneja | Superado. Elena sigue la misma misión y ve la orden de hover de Javier de las 22:51. Coinciden la posición, el WP 1 de 12, el rumbo de 321°, la altitud de 50 m y la velocidad de 0,0 m/s. Se muestra «Solo lectura: el mando lo tiene Javier · Piloto» y no hay mandos de vuelo. Se ve el panel «Etiquetar hallazgo» con la foto de las 22:52. El botón «Guardar» está deshabilitado a falta de elemento y prioridad. Tras etiquetar la foto, el panel se cerró y apareció «Hallazgo guardado · 22:53». Elena seguía en modo de solo lectura para el vuelo, con Javier al mando y el dron en hover. La persistencia del hallazgo se comprobó en el paso 35. |
| 35 | Cerrar las dos y abrir la aplicación otra vez | Todo sigue guardado | Superado. Tras reiniciar, Elena ve «Prueba compartida Alejandra.» como completada el 25-12-2026 en Tramo 3 y a Javier como piloto con acceso. El único hallazgo, «Bloque 1», conserva la foto de las 22:52, la posición 39,46 N · 0,34 O, la prioridad alta y la descripción «Posible deterioro detectado durante el vuelo.». Javier ve el vuelo del DRN-01 completado en 11 min, con 2,1 km y 12 de 12 waypoints. El histórico mantiene la trayectoria con el desvío y los tres avisos de las 22:55 («Fuera de la ruta», «Batería baja» y «Viento fuerte»). En el mapa se vuelve a observar la superposición de marcadores descrita en el n.º 99. |

## Valoración final de Alejandra

1. **¿Se sabe en un segundo si todo va bien o hay una emergencia?** Sí.
2. **¿Está claro qué se pulsa primero?** Sí.
3. **¿Qué ha habido que leer dos veces?** Nada.
4. **¿Se lee junto a la ventana con el brillo al máximo?** No lo he probado.
5. **¿Qué falta y qué sobra?** Nada.

Alejandra aclara que «el problema de las alarmas es solo en mi ordenador». Los avisos aparecieron en pantalla y se pudieron reconocer. Al no oírse el aviso inicial, quedó sin verificar si el sonido se detiene al reconocer la alarma. La causa sigue sin determinarse.
