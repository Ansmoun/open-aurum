#!/usr/bin/env python3
"""u442 / contract_jni §20: desglose de los 132 callers de play.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- census bl halfword-crudo de play 0x58A20 en .text 0x1000-0x77A9C =
  132 sitios exactos (lista completa en la doc).
- Heurística de función contenedora (push {rX...,lr} más cercano hacia
  atrás, máx 0x600): ~112 funciones contenedoras; concentraciones:
  0x420B8 ×4, 0x4F8F0 ×4, 0x4FE0C ×4, 0x4F5B8 ×3 (cluster de menús/
  settings), 0x5B464 ×3; el resto 1-2 por función. La heurística es
  aproximada (literal pools pueden contener halfwords 0xB5xx); los
  conteos de sitio sí son exactos.

Corrección/precisión de §14.2: el censo de §14.2 decía "repartidos por
toda la lógica de juego" sin desglose; este §20 lo cuantifica.
"""
import struct
import sys

sys.path.insert(0, "tools")
from jni_u435_audit import rd, census

N = 0
fails = []


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(name)
        print(f"FALLA: {name}: got {got} want {want}")


def u16(a):
    return struct.unpack("<H", rd(a, 2))[0]


sites = sorted(census([0x58A20], 0x1000, 0x77A9C)[0x58A20])
check("play callers = 132", len(sites), 132)


def func_start(site, back=0x600):
    a = site
    lo = max(0x1000, site - back)
    while a > lo:
        hw = u16(a)
        if (hw & 0xFF00) == 0xB500 and (hw & 0x01FF) and (hw & 0x0100):
            return a
        a -= 2
    return lo


import collections

cl = collections.Counter(func_start(s) for s in sites)
check("cluster 0x420b8 ×4", cl[0x420B8], 4)
check("cluster 0x4f8f0 ×4", cl[0x4F8F0], 4)
check("cluster 0x4fe0c ×4", cl[0x4FE0C], 4)
check("cluster 0x4f5b8 ×3", cl[0x4F5B8], 3)
check("cluster 0x5b464 ×3", cl[0x5B464], 3)
check("funciones contenedoras ~112", len(cl), 112)

print(f"u442: {N} checks")
if fails:
    print("FALLAS:", len(fails))
    sys.exit(1)
print("TODO CONFORME")
