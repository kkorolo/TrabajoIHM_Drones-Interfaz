# Lista de la prueba a mano, completa

Lista elegida por Kyrylo (2026-12-25). Es la tarea de la próxima sesión: probar todo el sistema y corregir. Dura una hora, más o menos. Se puede hacer por partes.

`prueba_manual.md` tiene más casos. No hace falta repetirlos: esta lista es la principal.

**Estado:** sin empezar. Versión probada: `[Por confirmar]`, la última de `main` ese día.

## Antes de empezar
- El asistente compila la última versión y la abre (`entrega5/app/README.md`). Se cierran las copias antiguas, porque dos versiones se reparten el mismo dron.
- Sonido encendido.
- Piloto: `javier` / `piloto-2026`. Inspectora: `elena` / `inspectora-2026`. Son usuarios de prueba.
- Un vuelo dura unos dos minutos. Si termina, se aterriza y se empieza la misión otra vez.
- «Simular situación» pone los fallos. «Todo normal» los quita.
- La persona dice el número del paso, qué ha pulsado y qué ha visto, mejor con una captura. El asistente apunta cada fallo en `fallos.md`, desde el 94.
- **Con solo 20 minutos:** pasos 5, 9 y 10, y después la parte 4.

## 1. Acceso (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 1 | «Piloto» → un usuario que no existe → «Continuar» | El error explica qué hacer | |
| 2 | «Atrás» → «Registrarse» → «Piloto» → «Continuar» en gris | Sale «Falta: …» | |
| 3 | Rellenar los datos. Primero dos contraseñas distintas, después iguales, de 8 caracteres o más | Primero un error. Después se crea el usuario | |
| 4 | Entrar con él, salir con el icono de la puerta y entrar como `javier` | Se entra y se sale sin problemas | |

## 2. Misión nueva (10 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 5 | «Nueva misión» → nombre, fecha de hoy, «Cargar archivo» → `entrega5/app/ejemplos/mision_ejemplo.geojson` → «Guardar y preparar» | La ruta y la zona salen en el mapa | |
| 6 | Cambiar el zoom y mover el mapa | Los rótulos no tapan botones ni puntos | |
| 7 | «Waypoint»: añadir dos puntos, arrastrar uno, cambiar la altura de otro y borrar otro | Cambian la longitud y el consumo | |
| 8 | «Punto de emergencia»: añadir dos más | Salen en la lista de la derecha | |
| 9 | «Comprobación prevuelo» → «Iniciar misión» en gris | Dice qué falta | |
| 10 | «Descargar mapa» → «Descargar» → «Volver a la misión» → «Comprobación prevuelo» → «Iniciar misión» → confirmar | El dron vuela en modo MANUAL | |

## 3. Vuelo normal (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 11 | Mirar la telemetría de reojo | Se encuentra cada dato enseguida | |
| 12 | Pulsar el icono de la puerta | No deja salir: hay una misión en curso | |
| 13 | «Hover», esperar, «Salir de hover» | Se para, sale una foto en el mapa y sigue | |
| 14 | «Aterrizar ya» → «Cancelar» | No pasa nada | |

## 4. Alarmas y emergencias (20 min, lo más importante)
Antes de cada paso, menos el 19, se pulsa «Todo normal». Se escucha si hay sonido y si se calla con «Reconocer».

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 15 | «Fuera de la ruta» → «Volver a la ruta», sin «Reconocer» | La alarma queda reconocida sola | |
| 16 | «Viento fuerte» → «Reconocer» | El sonido se calla | |
| 17 | «Altitud máxima superada» | La banda dice que se baje con la emisora | |
| 18 | «La batería no alcanza para volver» → «Reconocer» → «Elegir destino» → «Volver a casa» en gris | Explica lo de la batería. El dron no se mueve | |
| 19 | Sin quitarla, añadir «Pérdida de GPS y recuperación». Después «Aterrizar aquí» y confirmar | La batería no sube. El dron aterriza | |
| 20 | Vuelo nuevo. «Pérdida de enlace y recuperación» → «Reconocer» → esperar más de 10 segundos → «Todo normal» | El dron vuelve solo a casa. Después se puede seguir el vuelo | |
| 21 | «Salida de la geovalla» → «Reconocer» → «Volver a la ruta» | La zona se pone roja y después normal | |
| 22 | «Viento fuerte y batería que no alcanza» → «Ver 2 alarmas». Arrastrar la lista, elegir destino y aterrizar | No hay rombos sueltos (fallo 90) ni alarmas escondidas sin aviso (89) | |

## 5. Históricos del piloto (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 23 | «Registro de eventos» → una alarma → «Abrir» | Qué significa y qué hacer | |
| 24 | «Exportar» | El archivo se guarda | |
| 25 | «Histórico de vuelos» → un vuelo → «Abrir» | El camino volado y las alarmas | |

## 6. Inspectora (15 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 26 | Entrar como `elena` → «Inspecciones» → «Línea MT tramo 3» → «Abrir». Cambiar los filtros | Lo elegido lleva ✓ | |
| 27 | Abrir un hallazgo, escribir un comentario, guardar y «Añadir foto» | Se guarda todo | |
| 28 | Abrir otra vez la inspección → «Nuevo hallazgo desde foto» → rellenar y guardar | Sale el hallazgo nuevo | |
| 29 | «Generar informe» → cambiar el orden con las flechas → «Pasar a firmar» → «Exportar PDF y JSON» en gris. Firmar con el ratón y exportar | Primero pide la firma. Después exporta | |
| 30 | «Histórico de revisiones» → «Abrir informe» | Se abre el PDF con las fotos y la firma | |
| 31 | «Nueva inspección» → sector → «Vincular ruta» → guardar → «Dar acceso» a Javier | Javier tiene acceso | |

## 7. Dos ventanas (5 min)
| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| 32 | En la primera ventana, entrar como `javier` e iniciar la misión de Elena. Hay que descargar el mapa | El dron vuela | |
| 33 | Abrir otra ventana con `open -n EstacionTierra.app`, desde la carpeta de compilación, y entrar como `elena` | Se abre la segunda ventana | |
| 34 | Abrir en ella la misma inspección | Elena ve el vuelo, pero no lo maneja | |
| 35 | Cerrar las dos y abrir la aplicación otra vez | Todo sigue guardado | |

## Preguntas al terminar
- ¿Se sabe en un segundo si todo va bien o hay una emergencia?
- ¿Está claro qué se pulsa primero?
- ¿Qué ha habido que leer dos veces?
- ¿Se lee junto a la ventana con el brillo al máximo?
- ¿Qué falta y qué sobra?

**Ya se sabe, no hace falta apuntarlo:** el fallo 93. Si no se puede exportar el registro, el programa pide elegir otra carpeta, pero ahí no se puede.
