# Estación de tierra para un dron de inspección

Proyecto de Interfaces Humano-Máquina de la Universitat Politècnica de València. El piloto planifica y supervisa el vuelo. La inspectora registra los hallazgos y genera el informe. Ambos pueden seguir la misma misión desde dos ventanas.

**Equipo**

Alejandra Franco Vicente (coordinadora de la entrega 5), Isaac Garrido, Kyrylo Korolov y Luisa Fernanda Arango Torres.

## Entrega 5. Aplicación

| Documento | PDF | Word |
| --- | --- | --- |
| Memoria final | [Ver memoria](entrega5/IHM_E5_Memoria_final.pdf) | [Memoria editable](entrega5/IHM_E5_Memoria_final.docx) |
| Manual de usuario | [Ver manual](entrega5/IHM_E5_Manual_de_usuario.pdf) | [Manual editable](entrega5/IHM_E5_Manual_de_usuario.docx) |

- [Guion de demostración](entrega5/IHM_E5_Guion_demostracion.pdf) para reproducir cinco fallos simulados en dos vuelos.
- [Código fuente](entrega5/app/) e [instrucciones técnicas](entrega5/app/README.md).
- [Prueba manual de 35 pasos](entrega5/revision/prueba_alejandra.md) y [registro de incidencias](entrega5/revision/fallos.md).

La [etiqueta `entrega5`](https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz/tree/entrega5) identifica el código probado. La memoria y el manual se añadieron después a `main`. El código fuente se puede descargar desde la [publicación de la entrega 5](https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz/releases/tag/entrega5).

## Compilar y ejecutar en Qt Creator

1. Instala Qt 6 con Qt Quick y Qt SQL. Para escuchar las alarmas, añade Qt Multimedia.
2. Descarga y descomprime el repositorio completo. Mantén las carpetas `app/` y `fotos/` dentro de `entrega5/` para que la aplicación encuentre las imágenes.
3. Abre [EstacionTierra.pro](entrega5/app/EstacionTierra.pro) en Qt Creator. Selecciona un kit de escritorio de Qt 6 con qmake y pulsa «Ejecutar».
4. Entra como piloto o inspectora con una de las [cuentas de prueba](entrega5/app/README.md). Para probar el vuelo, selecciona «Misión de ejemplo».

La aplicación utiliza un simulador propio en C++, una interfaz en QML, mapas e imágenes de ejemplo y una base de datos SQLite para los históricos.

## Entregas anteriores y diseño

- [Enunciado y entregas 1 a 3](docs/).
- [Documentación de la entrega 4](entrega4/) y [funciones del prototipo](entrega4/funciones_prototipo.md).
- [Diseño en Figma](https://www.figma.com/design/6ByJg2DvFKEdYnrBuQ6hVm/Drones_Interfaz).

El [prototipo de la entrega 4](prototipo_qml/README.md) se abre con `prototipo_qml/PrototipoDron.pro`. Para la entrega 5, abre `entrega5/app/EstacionTierra.pro`.

## Trabajo del equipo

[Guía rápida](guia/Guia_rapida.pdf) · [Registro](LOG.md) · [Tareas](BACKLOG.md) · [Lecciones](LECCIONES.md) · [Traspasos](traspaso/) · [Contexto](CLAUDE.md) · [Instrucciones para asistentes](AGENTS.md)

1. Avisa en el chat del grupo de que empiezas.
2. Actualiza la copia local con `git pull`.
3. Escribe en español los textos de Figma y de la aplicación.
4. Haz un commit con un mensaje breve y ejecuta `git push`.
5. Avisa en el chat de que has terminado y explica qué has hecho.

Mientras alguien trabaja, nadie toca su parte.
