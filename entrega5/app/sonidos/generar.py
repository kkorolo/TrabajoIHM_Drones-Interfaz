# Crea los dos sonidos de las alarmas (D28). Son propios: solo tonos calculados aquí, sin archivos de terceros.
# Uso: python3 generar.py   (escribe alta.wav y media.wav en esta carpeta)
import math
import struct
import wave
from pathlib import Path

MUESTRAS = 22050      # por segundo
VOLUMEN = 0.6


def tono(frecuencia, segundos):
    n = int(MUESTRAS * segundos)
    rampa = MUESTRAS * 0.008      # sube y baja poco a poco para que no haga «clic»
    return [VOLUMEN * min(1, i / rampa, (n - 1 - i) / rampa) * math.sin(2 * math.pi * frecuencia * i / MUESTRAS)
            for i in range(n)]


def silencio(segundos):
    return [0.0] * int(MUESTRAS * segundos)


def guardar(nombre, muestras):
    with wave.open(str(Path(__file__).parent / nombre), "wb") as archivo:
        archivo.setnchannels(1)
        archivo.setsampwidth(2)
        archivo.setframerate(MUESTRAS)
        archivo.writeframes(b"".join(struct.pack("<h", round(m * 32767)) for m in muestras))


# Alta: tres pitidos agudos y seguidos, una vez por segundo.
guardar("alta.wav", (tono(988, 0.12) + silencio(0.06)) * 3 + silencio(0.46))
# Media: un aviso de dos notas más graves, cada dos segundos y medio.
guardar("media.wav", tono(659, 0.2) + tono(523, 0.25) + silencio(2.05))
