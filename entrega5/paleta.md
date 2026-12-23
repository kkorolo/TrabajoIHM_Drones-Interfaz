# Paleta · Azul técnico

Elegida por Kyrylo el 2026-12-23 entre tres propuestas (azul, petróleo e índigo). Tema claro, porque el portátil se usa a pleno sol.

| Nombre | Color | Uso |
|---|---|---|
| Fondo de pantalla | `#CBD7E3` | Fondo de todas las pantallas, detrás de las tarjetas |
| Fondo | `#FFFFFF` | Tarjetas, paneles, campos y banda sin alarmas |
| Panel | `#EAF1F8` | Cabeceras de tabla, fila elegida, botón deshabilitado y dato atenuado |
| Relleno | `#C9D6E2` | Vídeo sin señal, hueco sin foto y parte llena del PNR |
| Borde | `#7C8FA1` | Líneas y bordes de elementos deshabilitados |
| Texto secundario | `#33475B` | Etiquetas y textos deshabilitados |
| Texto | `#0E1B2A` | Texto principal |
| Acento | `#0B4A82` | Acción principal, elemento elegido, ruta, dron y modo MANUAL |
| Barra | `#0A2A4A` | Barra de estado, con texto blanco |

## Alarmas
Solo para alarmas, con una excepción: los errores de los formularios van en rojo (`#B00020`), siempre con icono y texto.

| Prioridad | Fondo | Texto | Contraste |
|---|---|---|---|
| Alta | `#B00020` | `#FFFFFF` | 7,3:1 |
| Media | `#FF8C00` | `#111111` | 8,1:1 |
| Baja | `#FFD400` | `#111111` | 13,2:1 |

## Contraste comprobado
Blanco sobre acento 9,1:1. Acento sobre panel 8,0:1. Blanco sobre barra 14,6:1. Texto secundario sobre panel 8,4:1. Texto sobre panel 15,3:1. Texto sobre fondo de pantalla 11,9:1. Rojo de error sobre blanco 7,3:1. Todos cumplen 7:1 (RNF02).

Sobre el fondo de pantalla solo va el color Texto. Ahí no cumplen 7:1 el texto secundario (6,6:1), el acento (6,2:1) ni el rojo (5,0:1). Esos van dentro de una tarjeta blanca.

La prioridad se escribe siempre con palabras. El color solo la refuerza.
