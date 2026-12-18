# Entrega 4 · Qué funciona en el prototipo QML

Para la memoria. Dice qué se puede pulsar en cada pantalla y qué no responde. El prototipo es navegable y **no tiene lógica**: los datos son de ejemplo y no hay dron ni simulador. Comprobado con clics reales sobre el programa el 2026-12-18.

## 1. Recorridos para probarlo
| Recorrido | Pasos |
|---|---|
| **CU1 · La batería no alcanza** (piloto) | Entrar → Volver al vuelo → esperar 5 s → Reconocer → Elegir destino → P2, P1 o Aterrizar aquí → Confirmar destino → Confirmar → la maniobra avanza sola → Terminar e ir a Inicio |
| **CU2 · Foto en vuelo** (piloto) | Después de CU1: Volver al vuelo → Hover → esperar 5 s → «Foto guardada» → Salir de hover |
| **CU3 · Dar acceso** (inspectora) | Inspector → Entrar → Inspecciones → «Dar acceso» en la fila Peñaltar → Siguiente → Confirmar |
| **CU4 · Revisar y hacer el informe** (inspectora) | Inspecciones → «Abrir» en la fila Línea MT tramo 3 → Alta (4) → marcador 4 → Generar informe → Pasar a firmar → pulsar la caja de firma → Exportar PDF y JSON → Ir al histórico |

Para ir directo al informe: Inspector → Entrar → «Abrir» en la fila Línea MT tramo 3 → Generar informe.

## 2. Barra de arriba
| Elemento | Qué hace |
|---|---|
| «Inicio» y los enlaces del navegador | Abren su pantalla. «Vuelo» vuelve al punto donde estaba el vuelo |
| «Cerrar sesión» | Vuelve a «Iniciar sesión» y lo deja todo como al principio. En «Vuelo» y con una alarma está en gris y no se pulsa |
| Banda de alarmas | Solo informa. No se pulsa |

## 3. Pantallas del piloto
| Pantalla | Funciona | Está dibujado, pero no responde |
|---|---|---|
| Iniciar sesión | «Piloto», «Inspector», «Entrar». Se puede escribir en los campos | No se comprueba el usuario ni la contraseña |
| Inicio | «Volver al vuelo». «Elegir misión» abre el aviso «Esta pantalla no forma parte de la prueba» | «Elegir misión» está deshabilitado con una alarma |
| Vuelo, sin alarma | «Hover» y «Salir de hover». «Volver a casa». «Aterrizar ya» pide confirmación. «Cancelar» y «Abortar y quedar en hover». «Cambiar a cámara…» | Botones del mapa (+, −, centrar) |
| Vuelo, con la alarma | «Reconocer», «Elegir destino», las opciones P2, P1 y Aterrizar aquí, «Confirmar destino», «Confirmar», «Volver», «Cancelar», «Abortar y elegir otro destino», «Aterrizar ya», «Cambiar a cámara…» | «Casa · no llega» y «Volver a casa (no llega)», deshabilitados a propósito. «Salir de hover» en gris con la alarma. Botones del mapa |
| Registro de eventos | La tabla cambia con lo que ha pasado: alarma, reconocimiento, orden y aterrizaje | Desplegables Fecha, Tipo, Severidad y Misión. «Exportar» |
| Histórico de vuelos | «Reutilizar ruta» abre el aviso «Esta pantalla no forma parte de la prueba» | Desplegable Dron. «Reutilizar ruta» está deshabilitado con una alarma |

«Cambiar a cámara…» cambia el título del vídeo y el texto del botón. No hay imagen. Hay tres vistas del vídeo y cada una recuerda su cámara: el vuelo sin panel, el panel del asistente y la maniobra. La maniobra empieza con la cámara fija.

Tres cosas pasan solas: la alarma sale a los 5 s del primer vuelo de la sesión, la foto se guarda a los 5 s del hover, y la maniobra cambia de fase cada 2,5 s.

## 4. Pantallas de la inspectora
| Pantalla | Funciona | Está dibujado, pero no responde |
|---|---|---|
| Inicio | «Abrir» en Línea MT tramo 3 abre su revisión. Los otros «Abrir» abren el aviso «Esta pantalla no forma parte de la prueba» | — |
| Inspecciones | «Dar acceso» en Peñaltar y «Abrir» en Línea MT tramo 3. «Nueva inspección» y los botones de las otras filas abren el aviso | Filtros «Pendiente», «En curso» y «Completada» |
| Dar acceso (diálogo) | «Siguiente», «Atrás», «Confirmar», «Cancelar». Se pueden escribir la fecha y la hora, pero no cambian el resumen | Desplegables Usuario y Rol |
| Revisar inspección | Filtros Todas, Alta, Media y Baja. El marcador 4 abre el hallazgo, con el filtro Todas o Alta. «Generar informe» siempre | Los otros 11 marcadores. Los botones de prioridad del hallazgo. «Guardar comentario» (se puede escribir, no se guarda) |
| Informe | «Pasar a firmar», la caja de firma, «Exportar PDF y JSON» (cuando está firmado), «Atrás», «Volver a la revisión», «Cerrar», «Ir al histórico» | Flechas para ordenar los hallazgos y «Cambiar» carpeta. No se crea ningún archivo |
| Histórico de revisiones | «Abrir» en Línea MT tramo 3 abre su revisión. Los otros «Abrir» abren el aviso. Después de exportar, la tabla enseña el archivo del informe | Filtros «Pendiente» y «Completada» |
| Registro de eventos | Solo lectura, siempre con los mismos datos | Desplegables y «Exportar» |

## 5. Qué no está en el prototipo
Preparar la misión, la comprobación prevuelo y crear una inspección no tienen pantalla. Sus botones llevan al aviso «Esta pantalla no forma parte de la prueba», con un botón «Volver». Tampoco hay sonido de alarma. Todo esto queda para la entrega 5.

## 6. Diferencias entre Figma y el QML
Los dos tienen las mismas pantallas, los mismos textos y las mismas transiciones. Cambia esto:
- **Color.** Figma es gris. En el QML la banda de alarma alta va en rojo, porque E3 reserva el color para las alarmas.
- **Letra.** Figma usa Inter. El QML usa la letra del sistema, con los mismos tamaños.
- **Memoria.** Figma no recuerda lo que se ha elegido. Enseña siempre el registro con el aterrizaje en P2 y el dron «en vuelo» al volver a algunas pantallas. El QML sí lo recuerda.

Asistente: Claude Code (Kyrylo).
