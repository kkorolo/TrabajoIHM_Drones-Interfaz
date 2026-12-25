#!/bin/bash
# Hace la herramienta ampliada. Se usa así: TRABAJO=/carpeta/temporal ./r6_hacer.sh
# En $TRABAJO/int tiene que estar ya compilada pruebas_interfaz (qmake y make).
TRABAJO=${TRABAJO:?Falta TRABAJO: la carpeta temporal de trabajo}
AQUI=$(cd "$(dirname "$0")" && pwd)
APP=$(cd "${APP:-$AQUI/../../app}" && pwd)
cd "$TRABAJO/int" || exit 1
python3 "$AQUI/r6_herramienta.py" "$APP/pruebas_interfaz/tst_interfaz.cpp" "$TRABAJO/int/tst_r6.cpp" || exit 1
# h.sh son las órdenes que make usa para tst_interfaz, con otro nombre de programa.
[ -f h.sh ] || make -n -W "$APP/pruebas_interfaz/tst_interfaz.cpp" | grep -v "^ *cd " \
    | sed -e 's#[^ ]*/tst_interfaz\.cpp#tst_r6.cpp#g' -e 's#tst_interfaz\.o#tst_r6.o#g' -e 's#tst_interfaz\.moc#tst_r6.moc#g' -e 's#MacOS/tst_interfaz#MacOS/r6#g' > h.sh
bash h.sh > h.log 2>&1; bien=$?
grep "error\|warning" h.log | head
exit $bien
