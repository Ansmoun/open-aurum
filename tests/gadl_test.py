#!/usr/bin/env python3
"""Espejo del golden de getArrayDataLength @0x55d30 (paperdoll.c).

getArrayDataLength @0x55d30 cuenta bytes hasta el primer 0xff con tope
param_2: devuelve el indice del terminador, o param_2 si no hay
terminador dentro del tope. Quirk del while inicial del asm: con
param_2 <= 0 la condicion param_2 <= 0 corta antes de leer y devuelve
param_2 tal cual (negativo incluido). Sin comprobacion de bordes: los
callers pasan tablas estaticas con len >= cap. El driver expone la op
combo gadl (gbuf= hex, gcap=); este espejo replica la semantica y
compara la linea GADL del binario.
"""
import os
import subprocess
import sys

BIN = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                   "..", "port", "build", "paperdoll")
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                    "..", "extracted", "assets", "res")


def ref_array_data_length(buf, cap):
    i = 0
    while True:
        if cap <= i:
            return cap
        if buf[i] == 0xff:
            return i
        i += 1


CASES = [
    ("aabbffcc", 0x42),
    ("aabbccdd", 4),
    ("ff", 8),
    ("00ff", 8),
    ("aabbccddeeff0102", 0x42),
    ("ffffff", 3),
    ("ab", 1),
    ("abcd", 0),
    ("abcd", -5),
]


def main():
    fails = 0
    for bufhex, cap in CASES:
        buf = [int(bufhex[i:i + 2], 16)
               for i in range(0, len(bufhex), 2)]
        exp = "GADL %d" % ref_array_data_length(buf, cap)
        out = subprocess.run(
            [BIN, ROOT, "combo", "gadl", "gbuf=%s" % bufhex,
             "gcap=%d" % cap],
            capture_output=True, text=True).stdout
        got = next((l for l in out.splitlines() if l.startswith("GADL ")),
                   "<sin linea GADL>")
        if got == exp:
            print("OK gadl cap=%d buf=%s" % (cap, bufhex))
        else:
            fails += 1
            print("FALLA gadl cap=%d buf=%s" % (cap, bufhex))
            print("  esperado '%s'" % exp)
            print("  obtenido '%s'" % got)
    print("---")
    if fails:
        print("FALLAS: %d" % fails)
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
