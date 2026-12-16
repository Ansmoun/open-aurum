#!/usr/bin/env python3
"""u450 / contract_jni §28: corrección del wrapper 0x6C240 (5 checks).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- 0x6C240 NO es removeData (HIPÓTESIS de §26 refutada): es un wrapper
  trivial de getFileSize — push {r3,lr} (0xB508) @0x6C240, bl 0x1C304
  (Natives.getFileSize, u439) @0x6C242, pop {r3,pc} (0xBD08)
  @0x6C246; sin tocar registros de argumentos (r0 pasa directo).
- Los 4 llamadores tras loadData (0x4D55A, 0x4D61C, 0x4D6B2, 0x4D9F4)
  son verificaciones de tamaño del registro recién cargado, no
  borrados. Los otros 2 (0x6BE36, 0x6BFE0) son internos de la propia
  capa adaptadora 0x6Bxxx-0x6Cxxx (existe el censo bl de 0x1C304 con
  sitio único @0x6C242 en esa ventana)."""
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


check("0x6c240 push {r3,lr}", u16(0x6C240), 0xB508)
check("0x6c242 bl hw1", u16(0x6C242), 0xF7B0)
check("0x6c246 pop {r3,pc}", u16(0x6C246), 0xBD08)
t = census([0x1C304], 0x6C240, 0x6C248)
check("bl 0x1c304 (getFileSize) @0x6c242", t[0x1C304], [0x6C242])
t2 = census([0x6C240], 0x10000, 0x74000)[0x6C240]
check("llamadores de 0x6c240", t2,
      [0x4D55A, 0x4D61C, 0x4D6B2, 0x4D9F4, 0x6BE36, 0x6BFE0])

print(f"u450: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
