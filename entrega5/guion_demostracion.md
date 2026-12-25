# Guion de la demostración con fallos simulados

Versión para entregar, con capturas: `IHM_E5_Guion_demostracion.pdf`.

La demostración enseña los cinco fallos del enunciado: viento fuerte, pérdida de GPS, pérdida de enlace, entrada en zona prohibida (geovalla) y batería baja. Dura unos 8 minutos y se hace en dos vuelos. Los fallos se provocan con el botón «Simular situación» de la pantalla «Vuelo». El menú solo provoca el fallo. La alarma la detecta la lógica normal de la aplicación.

El grupo usa un dron de demostración propio, hecho en C++, en lugar del simulador del profesor.

## 1. Preparación

1. Encender el sonido del ordenador.
2. Abrir la aplicación con una carpeta de datos nueva. Así se empieza con los datos de ejemplo: `./EstacionTierra.app/Contents/MacOS/EstacionTierra --datos /tmp/demo`. La compilación está explicada en `entrega5/app/README.md`.
3. Entrar como «Piloto» con el usuario de prueba `javier`. La contraseña está en `entrega5/app/README.md`, «Usuarios de prueba».
4. Pulsar «Elegir misión», la fila «Misión de ejemplo» y «Abrir».
5. Pulsar «Descargar mapa» y «Descargar». Esperar a «Descarga terminada» y pulsar «Volver a la misión».
6. Pulsar «Comprobación prevuelo». Tiene que poner «Todo superado». Parar aquí hasta que empiece la demostración.

## 2. Orden y tiempos

El minuto 0:00 es la pulsación de «Iniciar misión». Los tiempos se midieron en un recorrido con pausas cortas. Si se habla más, se alarga.

| Minuto | Qué se enseña | Alarma | Prioridad |
|---|---|---|---|
| 0:00 | Vuelo 1: «Iniciar misión» y confirmar con «Iniciar misión» | — | — |
| 0:20 | Viento fuerte | ALM-05 | Media |
| 1:00 | Pérdida de GPS | ALM-04 | Alta |
| 1:40 | Pérdida de enlace. El dron vuelve solo a casa y aterriza | ALM-03 | Alta |
| 2:50 | Vuelo 2: iniciar otra vez la misión | — | — |
| 4:00 | Salida de la geovalla | ALM-06 | Alta |
| 5:10 | Batería baja | ALM-02 | Media |
| 5:30 | La batería no alcanza para volver. El dron aterriza en P1 | ALM-01 | Alta |
| 7:10 | Registro de eventos e histórico de vuelos | — | — |
| 7:45 | Fin | — | — |

La ruta completa dura unos 3 minutos sin paradas. **Para hablar con calma, se pulsa «Hover»:** el dron se para. Antes del fallo siguiente se pulsa «Salir de hover». «Salida de la geovalla» no se puede provocar en hover.

Todas las alarmas cumplen el requisito RF10 (aviso visual y sonoro). Reconocerlas y los asistentes de emergencia son el RF11. Los números son los de la entrega 3.

## 3. Los cinco fallos

### 3.1. Viento fuerte (ALM-05)

**Qué se pulsa**
1. Esperar unos 20 segundos después de iniciar la misión.
2. «Simular situación» → «Viento fuerte».
3. «Hover», para explicarlo con el dron parado.
4. «Reconocer», en la banda.
5. «Simular situación» → «Todo normal».
6. «Salir de hover».

**Qué se ve y se oye.** La banda se pone naranja: «Viento fuerte · Valore «Volver a casa»». Suena el aviso de prioridad media. La barra PNR dice «recalculado por el viento» y «Volver a casa» queda resaltado.

**Qué hace el piloto.** Reconoce la alarma y valora si vuelve. Al reconocer, el sonido se calla, pero la alarma sigue en la banda.

**Cómo se recupera.** Con «Todo normal», la alarma se cierra sola en unos 3 segundos.

**Para decir al profesor.** «El viento cambia la batería que hace falta para volver, por eso el margen se calcula otra vez.»

### 3.2. Pérdida de GPS (ALM-04)

**Qué se pulsa**
1. «Simular situación» → «Pérdida de GPS y recuperación».
2. «Reconocer», en el panel de la derecha.
3. «Pasar a manual» → «Confirmar opción» → «Confirmar».
4. «Simular situación» → «Todo normal».

**Qué se ve y se oye.** La banda se pone roja: «Sin posición GPS». Suena el aviso de prioridad alta. El dron se queda en hover automático. El dato de posición pone «Sin señal» y el mapa enseña la «Última posición». «Volver a casa» queda deshabilitado, con el motivo «(sin GPS)».

**Qué hace el piloto.** Elige entre «Aterrizar aquí» y «Pasar a manual». En la demostración pasa a manual para seguir con el vuelo.

**Cómo se recupera.** Con «Todo normal» vuelve la posición y la alarma se cierra en unos 3 segundos.

**Para decir al profesor.** «Sin GPS el dron no puede volver solo, y la aplicación no ofrece esa opción y dice por qué.»

### 3.3. Pérdida de enlace (ALM-03)

**Qué se pulsa**
1. «Simular situación» → «Pérdida de enlace y recuperación».
2. Esperar unos 3 segundos y pulsar «Reconocer», en el panel.
3. Esperar a que el contador pase de 10 segundos.
4. «Simular situación» → «Todo normal».
5. «Seguir volviendo a casa».
6. Cuando ponga «Maniobra terminada», «Terminar e ir a Inicio».

**Qué se ve y se oye.** La banda se pone roja: «Sin enlace con el dron». Suena el aviso de prioridad alta. El vídeo pone «Sin señal de vídeo» y cada dato dice cuánto tiempo tiene, por ejemplo «hace 6 s». Los tres mandos quedan deshabilitados con «(sin enlace)». Al pasar de 10 segundos, el estado dice «sin confirmar · regreso a casa previsto».

**Qué hace el piloto.** Sigue los tres consejos del panel: revisar la antena, reducir la distancia al dron y tomar la emisora.

**Cómo se recupera.** Unos 2 segundos después de «Todo normal» sale «Enlace recuperado». El dron ya está volviendo a casa y el piloto elige si sigue, continúa el vuelo o aterriza.

**Para decir al profesor.** «Un dato viejo nunca parece actual, y a los 10 segundos sin enlace el dron vuelve solo por la protección a bordo.»

### 3.4. Salida de la geovalla (ALM-06)

**Empezar el vuelo 2**
1. «Elegir misión» → fila «Misión de ejemplo» → «Abrir».
2. «Comprobación prevuelo» → «Iniciar misión» → «Iniciar misión». El mapa ya está descargado.
3. Esperar a que «Misión» ponga «WP 4 de 12», unos 50 segundos. Mientras tanto se explica la telemetría.

**Qué se pulsa**
1. «Simular situación» → «Salida de la geovalla».
2. Esperar unos 20 segundos. Antes sale una alarma amarilla, «Fuera de la ruta» (ALM-07). Es normal y no hay que pulsar nada.
3. «Reconocer», en el panel.
4. Dejar elegido «Volver a la ruta» → «Confirmar opción» → «Confirmar».

**Qué se ve y se oye.** La banda se pone roja: «Fuera de la zona permitida». Suena el aviso de prioridad alta. El borde de la geovalla se pone rojo y más grueso. El dron para solo en hover.

**Qué hace el piloto.** Elige la salida: volver a la ruta (recomendada), volver a casa, aterrizar aquí o salir con la emisora.

**Cómo se recupera.** El dron vuelve al punto más cercano de la ruta y sigue la misión en modo MANUAL. No hace falta «Todo normal». Hay que esperar a que «Estado» ponga «vuelo manual», unos 30 segundos.

**Para decir al profesor.** «El dron se para solo y la aplicación propone la salida. Es el requisito RF16, que salió en la entrega 3.»

### 3.5. Batería baja (ALM-02) y batería que no alcanza (ALM-01)

**Qué se pulsa**
1. «Simular situación» → «Batería baja».
2. «Hover» y «Reconocer», en la banda.
3. Sin pulsar «Todo normal», «Simular situación» → «La batería no alcanza para volver».
4. «Reconocer», en el panel.
5. «Elegir destino». Dejar elegido el recomendado → «Confirmar destino» → «Confirmar».
6. Esperar alrededor de un minuto. Cuando ponga «Maniobra terminada», «Terminar e ir a Inicio».

**Qué se ve y se oye.** Primero la banda naranja, «Batería baja», con el aviso de prioridad media. Después la banda roja, «La batería no alcanza para volver», con el de prioridad alta. La barra PNR dice cuánto falta para volver. El mapa pone la batería con la que se llega a cada punto y, en casa, «no llega». «Volver a casa» queda deshabilitado con «(no llega)».

**Qué hace el piloto.** Compara los destinos y confirma uno. En el recorrido medido, el recomendado fue P1, con un 16 % al llegar. Puede cambiar según dónde esté el dron.

**Cómo se recupera.** El dron aterriza en el punto elegido. La batería gastada no sube, tampoco con «Todo normal».

**Para decir al profesor.** «Es el escenario 1 de la entrega 2 y el problema del encargo: el piloto sabe a dónde llega antes de decidir.»

## 4. Registro final

1. Pulsar «Registro de eventos». Están los fallos provocados, las alarmas, las órdenes y los estados del dron, con hora, posición y usuario.
2. En «Tipo», elegir «Alarma». Cada alarma aparece como «Activa», «Reconocida» y «Resuelta», con quién la reconoció.
3. Pulsar una alarma y «Abrir». Sale la causa, la consecuencia y qué hacer. «Cerrar».
4. Pulsar «Histórico de vuelos», la primera fila y «Abrir». Se ve el camino volado y el sitio de cada alarma. Pone «Interrumpido» porque el dron no terminó la ruta.

El histórico se guarda en SQLite, en el archivo `estacion.sqlite` de la carpeta de datos. La base no deja cambiar ni borrar eventos. Para verlo desde el terminal:

```
sqlite3 -header -column /tmp/demo/estacion.sqlite "SELECT hora, severidad, accion, resultado FROM eventos WHERE tipo='Alarma' ORDER BY id"
```

Las horas de la base están en hora universal. En España, en invierno, es una hora menos.

**Para decir al profesor.** «Todo queda guardado, también lo que ha hecho el piloto, y no se puede modificar.»

## 5. Si algo sale mal

| Qué pasa | Qué hacer |
|---|---|
| El dron termina la ruta | Se queda en hover sobre la casa. «Aterrizar ya» → «Confirmar» → «Terminar e ir a Inicio». Después se inicia la misión otra vez |
| Una situación está en gris | Leer el motivo que tiene debajo. Si está en hover, «Salir de hover». Si está en tierra, iniciar la misión |
| La batería ya está gastada | No se recupera en ese vuelo. Aterrizar e iniciar otro. Por eso la batería va la última |
| Sale «Fuera de la ruta» sin haberlo pedido | Pulsar «Volver a la ruta» y seguir |
| No se oye la alarma | Mirar el volumen. Si la aplicación se compiló sin Qt Multimedia, funciona sin sonido. Los avisos visuales son los mismos |
| Se ha pulsado otra situación | «Simular situación» → «Todo normal». Si el dron está fuera de la zona, hay que elegir la salida en el panel |
| Hay que empezar de cero | Cerrar la aplicación y abrirla con otra carpeta: `--datos /tmp/demo2`. Hay que repetir la preparación |
