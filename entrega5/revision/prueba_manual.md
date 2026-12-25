# Prueba a mano de la aplicación

Para una persona con ratón, teclado y altavoces. Las pruebas automáticas ya pasan. Aquí se mira lo que no pueden ver: si suena, si se entiende y si es cómodo.

**Antes de empezar**
- Usuarios: `javier` (piloto) y `elena` (inspectora). Las contraseñas están en `entrega5/app/README.md`, «Usuarios de prueba».
- Los casos van en orden. Los del bloque B se pueden hacer en el mismo vuelo.
- Si el dron termina la ruta o se queda sin batería, se aterriza y se empieza otro vuelo. Una misión interrumpida se puede volar otra vez.
- «Simular situación» → «Todo normal» quita el fallo simulado.
- En «Resultado» se pone **Bien**, **Mal** o **Raro** (funciona, pero cuesta entenderlo). Si no es «Bien», una frase: qué se ha pulsado y qué ha salido.

**Si hay poco tiempo:** P04, P06, P08, P09 y P15.

## A. Entrar y preparar (piloto)

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| P01 | «Piloto». Escribir un usuario que no existe y «Continuar». Después `javier` y una contraseña mala. Después la buena | Cada error sale en rojo debajo de su campo y dice qué hacer. Al final se entra en «Inicio» y arriba pone «Javier · Piloto» | |
| P02 | «Elegir misión» → pulsar «Misión de ejemplo» | Los botones de la fila no salen hasta que se pulsa. Sale «Abrir» | |
| P03 | «Abrir» → «Comprobación prevuelo» | El mapa enseña la ruta, la geovalla, P1 y P2. En el prevuelo falla el mapa offline y «Iniciar misión» está deshabilitado | |
| P04 | «Descargar mapa» → «Descargar» → «Volver a la misión» → «Comprobación prevuelo» → «Iniciar misión» y confirmar | Todo superado. Se abre «Vuelo», el dron se mueve por la ruta y el modo es MANUAL | |

## B. Volar y emergencias (piloto)

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| P05 | Mapa: rueda, arrastrar y el botón de centrar. Mirar la telemetría unos segundos | El mapa responde bien. La batería, la altitud y la velocidad cambian según el vuelo | |
| P06 | «Hover». Esperar unos segundos. «Salir de hover» | El dron para. Sale «Foto guardada» y una marca en el mapa. Después sigue la ruta | |
| P07 | «Simular situación» → «Viento fuerte». Escuchar. «Reconocer». Después «Todo normal» | Suena la alarma media, dos notas más graves. Al reconocer, calla | |
| P08 | «Pérdida de enlace y recuperación». Escuchar. «Reconocer». Esperar más de 10 s. «Todo normal». «Continuar el vuelo» | Suena la alarma alta, tres pitidos agudos. Los datos dicen cuánto hace que no llegan. Al volver el enlace, el dron estaba volviendo solo a casa y el panel deja elegir | |
| P09 | «Salida de la geovalla». Esperar a la alarma y no reconocerla. «Pérdida de GPS y recuperación». «Reconocer» una vez. Mirar el panel. «Reconocer» otra vez | La geovalla se pone roja y el dron para. La banda y el panel enseñan siempre la misma alarma. Se reconoce una cada vez, también con doble clic | |
| P10 | «Pérdida de GPS y recuperación» otra vez para quitarla. En el panel, «Volver a la ruta» y confirmar | El dron vuelve a la ruta, la alarma se cierra y la geovalla deja de estar en rojo | |
| P11 | «Viento fuerte y batería que no alcanza». «Ver 2 alarmas». «Reconocer» en el panel. «Elegir dónde aterrizar», P2 y confirmar | Se ven las dos alarmas. El destino que no alcanza no se puede elegir. El dron aterriza en P2 y sale «Terminar e ir a Inicio» | |
| P12 | Otro vuelo. «Aterrizar ya» → «Cancelar». Después «Volver a casa» | Cancelar no manda nada. Al volver a casa, el vídeo pasa a «Cámara fija» y el dron aterriza en casa | |

## C. Misión nueva (piloto)

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| P13 | «Nueva misión». Nombre, fecha de hoy y «Cargar archivo»: `entrega5/app/ejemplos/mision_ejemplo.geojson`. «Guardar y preparar» | Se abre el diálogo del sistema. La ruta y la geovalla del archivo salen en el mapa | |
| P14 | En esa misión: «Waypoint» y dos clics en el mapa. Arrastrar un punto. Pulsar uno y cambiar su altitud. «Borrar waypoint» | Cada clic pone un punto. La longitud, la duración y el consumo cambian solos | |

## D. Inspectora

Con el dron en tierra: icono de la puerta y entrar como `elena`.

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| P15 | «Inspecciones» → «Línea MT tramo 3» → «Abrir». Pulsar el hallazgo 4. Escribir un comentario y guardarlo | Se ven la foto, la anterior y los datos. Sale «Comentario guardado ✓» | |
| P16 | Filtros «Alta» y «Todas». «Añadir foto» en el hallazgo 12 con una foto propia | Los que no pasan el filtro dejan de ir rellenos. La foto sale en el hallazgo | |
| P17 | «Inspecciones» → abrir otra vez → «Nuevo hallazgo desde foto». Pulsar en el mapa si la foto no trae posición. Rellenar y guardar | La marca se ve antes de guardar. El mapa no se mueve al pulsar. El hallazgo 13 queda en el mapa | |
| P18 | «Generar informe». Cambiar el orden con ▲ y ▼. «Pasar a firmar». Firmar con el ratón. «Exportar PDF y JSON». Abrir el PDF | Sin firma no se puede exportar. El PDF tiene el orden elegido, las fotos y la firma | |
| P19 | «Inspecciones» → «Nueva inspección». Sector, «Vincular ruta» y guardar. Pulsar la fila → «Dar acceso» a Javier. Salir y entrar como `javier` | La inspección queda Pendiente. Javier la ve en «Elegir misión» | |

## E. Dos ventanas

El piloto se abre primero: el dron lo lleva la primera ventana. La segunda se abre desde el terminal con `open -n` y la misma aplicación.

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| P20 | Javier vuela la misión de P19. En la otra ventana, Elena abre esa inspección. El piloto hace «Hover» | Elena ve el vuelo sin mandos. Puede etiquetar la foto. No oye las alarmas | |

## F. Históricos y cierre

| N.º | Qué hacer | Qué tiene que pasar | Resultado |
|---|---|---|---|
| P21 | Como Javier: «Histórico de vuelos» → un vuelo → «Abrir» | Sale el camino volado y las alarmas de ese vuelo | |
| P22 | «Registro de eventos». Filtrar por tipo. «Exportar» | Están las alarmas y las órdenes de hoy. El archivo se guarda | |
| P23 | Cerrar el programa y abrirlo otra vez | Las misiones, los vuelos y los hallazgos siguen | |

## Preguntas para el piloto
1. ¿Se sabe en un segundo si todo va bien o hay una emergencia?
2. Con una alarma, ¿está claro qué pulsar primero?
3. ¿Hay algún texto que haya que leer dos veces?
4. ¿Se lee con mucha luz? Probar cerca de una ventana y con el brillo al máximo.
5. ¿Falta algún dato que un piloto mira siempre? ¿Sobra alguno?
