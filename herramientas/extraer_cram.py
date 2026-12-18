#!/usr/bin/env python3
"""Saca cram_limpia.bin (los 512 KB de Chip RAM) de un estado guardado de WinUAE (.uss).

Uso:
    python extraer_cram.py faceoff.uss [cram_limpia.bin]
"""
import struct
import sys
import zlib

CHIP_RAM = 512 * 1024


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    entrada = sys.argv[1]
    salida = sys.argv[2] if len(sys.argv) > 2 else "cram_limpia.bin"

    with open(entrada, "rb") as f:
        datos = f.read()

    idx = datos.find(b"CRAM")
    if idx < 0:
        print("Error: no hay bloque CRAM en el archivo. ¿Es un estado guardado de WinUAE (.uss)?")
        return 1
    tam = struct.unpack(">I", datos[idx + 4:idx + 8])[0]
    bloque = datos[idx + 8:idx + 8 + tam]

    # WinUAE puede poner una pequeña cabecera antes del flujo zlib
    ram = None
    for desplazamiento in range(32):
        try:
            ram = zlib.decompress(bloque[desplazamiento:])
            break
        except zlib.error:
            pass
    if ram is None:
        ram = bloque   # no estaba comprimido

    if len(ram) < CHIP_RAM:
        print(f"Error: la Chip RAM del estado tiene {len(ram)} bytes y hacen falta {CHIP_RAM}.")
        return 1

    with open(salida, "wb") as f:
        f.write(ram[:CHIP_RAM])
    print(f"Listo: {salida} ({CHIP_RAM} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
