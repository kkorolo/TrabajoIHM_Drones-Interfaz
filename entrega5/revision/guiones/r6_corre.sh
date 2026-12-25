#!/bin/bash
# Lanza un guion. Se usa así: TRABAJO=/carpeta/temporal ./r6_corre.sh guion [carpeta de datos]
# Busca $TRABAJO/g/guion.txt y, si no está, r6_guion.txt en esta carpeta.
# Capturas en $TRABAJO/cap, registro en $TRABAJO/log. Con la misma carpeta de datos se abren dos ventanas a la vez.
P=${TRABAJO:?Falta TRABAJO: la carpeta temporal de trabajo}
AQUI=$(cd "$(dirname "$0")" && pwd)
D=${2:-$1}
GUION=$P/g/$1.txt; [ -f "$GUION" ] || GUION=$AQUI/r6_$1.txt
mkdir -p "$P/cap/$1" "$P/dat/$D" "$P/sal/$D" "$P/log"
# En los guiones, @TRABAJO@ es la carpeta de trabajo.
sed "s#@TRABAJO@#$P#g" "$GUION" > "$P/log/$1.guion"
GUION="$P/log/$1.guion" CAPTURAS="$P/cap/$1" DATOS="$P/dat/$D" SALIDA="$P/sal/$D" QT_QPA_PLATFORM=offscreen \
    "$P/int/tst_interfaz.app/Contents/MacOS/r6" > "$P/log/$1.txt" 2>&1
echo "$1 -> $?" >> "$P/log/$1.txt"; sed -i '' 's/^qml: //' "$P/log/$1.txt"
