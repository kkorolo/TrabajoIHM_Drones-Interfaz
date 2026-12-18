# Entrega 4 · Evaluación simulada del prototipo (2026-12-18)

## 1. Qué es y qué no es
- **No es una prueba con usuarios.** No ha participado ninguna persona. La prueba de `plan_evaluacion.md` no se hizo por falta de tiempo.
- Es un recorrido de las tareas T1–T4 hecho por Claude Code sobre el prototipo QML, tal como estaba el 2026-12-17 (igual que Figma). En cada paso se miró qué haría un perfil de usuario y qué respondía la interfaz. Los clics se ejecutaron de verdad en el programa.
- Por eso no hay tiempos, notas SUS ni comentarios de participantes. Esos datos solo salen de personas reales.
- El enunciado pide una evaluación con al menos 3 usuarios. **Este documento no cumple ese punto.** Sirve para encontrar errores antes de la prueba.

## 2. Perfiles simulados
| Perfil | De dónde sale | Tareas |
|---|---|---|
| Piloto con experiencia | Persona 1 de E1 | T1, T2 |
| Inspectora | Persona 2 de E1 (Elena) | T3, T4 |
| Persona sin experiencia con drones, que pulsa también fuera del camino | Supuesto de esta evaluación | T1–T4 |

## 3. Resultado por tarea (antes de los cambios)
| Tarea | Por el camino previsto | Fuera del camino previsto |
|---|---|---|
| T1 · Batería | Llega al final | Falla: P1–P6 |
| T2 · Hover y foto | Llega al final | Un dato incoherente: P7 |
| T3 · Dar acceso | Llega al final | Un dato incoherente: P11 |
| T4 · Informe | Llega al final | Dos botones y un marcador sin respuesta: P10. Un dato incoherente: P12 |

## 4. Problemas y cambios en el QML
Gravedad: 3 = afecta a la seguridad del vuelo, 2 = confunde, 1 = detalle.

| ID | Problema encontrado | Gravedad | Cambio hecho | Pantalla | Error o requisito |
|---|---|---|---|---|---|
| P1 | Al elegir P1 no pasa nada y se confirma P2 | 3 | Las opciones se pueden elegir. La confirmación, el mapa y la orden siguen al destino elegido | F07c, F07d, F07e | E08, R08 |
| P2 | Al salir a «Inicio» con la alarma activa, la banda dice «Sin alarmas activas». Al volver, la alarma ha desaparecido | 3 | La banda sigue visible en «Inicio» y F00. Al volver, el vuelo sigue donde estaba. «Cerrar sesión» en gris mientras hay alarma | F02, F00 | E02, R03 |
| P3 | Con la alarma, «Aterrizar ya» está resaltado pero no responde | 3 | Pide confirmar el aterrizaje en la vertical del dron | F07b–F07e | E07, R08 |
| P4 | Con la alarma, «Volver a casa» parece disponible aunque la batería no llega | 3 | Deshabilitado, con el texto «no llega» | F07b–F07e | E05, R05 |
| P5 | Sin alarma, «Volver a casa» y «Aterrizar ya» enseñan la alarma de batería y llevan a P2 | 3 | «Volver a casa» va a casa. «Aterrizar ya» aterriza en la vertical. Sin alarma falsa | F07d, F07e | E08, R10 |
| P6 | La maniobra se queda en «Regreso» y a los 5 s salta a «Inicio», que dice «En curso». No se sabe si el dron ha aterrizado | 3 | Tres fases visibles: Regreso, Aterrizando, Aterrizado. El piloto cierra con «Terminar e ir a Inicio». La tarjeta dice dónde está el dron | F07e, F02 | E10, E11, R10, R11 |
| P7 | Con el dron en hover la velocidad es 8,4 m/s. En F07h el modo dice «GUIADO» y con la alarma «GUIADO · hover» | 2 | 0,0 m/s en hover y el mismo texto de modo | F07b–F07i | E04, R09 |
| P8 | Al elegir destino falta la distancia | 2 | Distancia en cada opción. La de P1 (0,9 km) es un valor de ejemplo | F07c | E06, R06 |
| P9 | El texto gris secundario no llega a 7:1 sobre los fondos grises. «Casa · no llega» casi no se lee | 2 | Gris más oscuro en todo el texto secundario y deshabilitado | Todas | R01, RNF02 |
| P10 | Los filtros «Media» y «Baja» no responden. El hallazgo 4 no se abre sin filtrar antes | 2 | Los cuatro filtros funcionan y el hallazgo 4 se abre con cualquiera | F14a–F14c | CU4 |
| P11 | La inspección «Peñaltar» es del 21-12, pero el acceso caduca el 18-12 | 1 | Fecha 17-12 | F11a | CU3 |
| P12 | El informe se firma a las 10:12 y la foto es de las 10:31 del mismo día | 1 | Firma a las 12:10 | F15c, F15d | CU4 |

## 5. Comprobación después de los cambios
Los recorridos se repitieron con clics automáticos: CU1–CU4, los otros destinos, abortar, cancelar, salir con la alarma y el doble clic en «Confirmar destino». Todos acaban en la pantalla prevista y sin avisos de QML.

## 6. Lo que queda abierto
- «Salir de hover» con la alarma activa no respondía. **Resuelto:** está en gris hasta resolver la alarma (decisión de Kyrylo).
- «+1 alarma» no dice cuál es la segunda alarma ni se puede abrir. Ya no parece un botón.
- Los filtros por estado de «Inspecciones» y los demás hallazgos no responden.
- No hay sonido de alarma (R02). Queda para E5.
- Lo que solo puede decir una persona: si entiende «PNR», si se pierde cuando el mapa se mueve al salir la alarma y si la pantalla se lee a pleno sol.

Cerrado el 2026-12-18: «Generar informe» está siempre visible en «Revisar inspección». Los cambios están en Figma y en el QML.

Asistente: Claude Code (Kyrylo). Recorrido, análisis y cambios en el código QML.
