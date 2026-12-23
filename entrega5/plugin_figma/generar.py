#!/usr/bin/env python3
"""Genera e5_final.js (el archivo que abre Figma): las fotos de entrega5/fotos en base64 y después e5.js.
El plugin no usa la red. Se ejecuta cada vez que cambia e5.js o una foto: python3 generar.py"""
import base64, json, pathlib
aqui = pathlib.Path(__file__).resolve().parent
fotos = {f.stem: base64.b64encode(f.read_bytes()).decode() for f in sorted((aqui.parent / 'fotos').glob('*.jpg'))}
sal = '// ARCHIVO GENERADO por generar.py. No se edita a mano: se cambia e5.js\nconst FOTOS64 = ' + json.dumps(fotos) + ';\n' + (aqui / 'e5.js').read_text('utf8')
(aqui / 'e5_final.js').write_text(sal, 'utf8')
print(len(fotos), 'fotos,', round(len(sal) / 1024), 'KB')
