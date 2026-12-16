#!/usr/bin/env python3
"""u488 / contract_jni §51: cierre del enigma stopVibrator.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Ningun wrapper JNI de la familia (startVibrator, stopVibrator,
  requestPurchaseItem, checkNetworkStatus, isPlayingBGM,
  createBitmapBuffer) aparece como literal de 4 bytes en .text
  0x1000-0x77A9C: todo llamador nativo usa bl directo, no pools.
- Censo bl a stopVibrator 0x1C9D8 == 0: SIN llamador nativo. El wrapper
  es punto de entrada JNI llamado solo desde Java (contraste con
  startVibrator, 1 bl desde 0x60CBC, u455/u457).
- Censo bl a startVibrator 0x1C968 == 1 en 0x60CEC (corrección honesta
  de u455: 0x60CBC es la ENTRADA de la función triple gate §33, el bl
  real está en 0x60CEC). Cuando estado==0 el gate llama al helper
  0x60CA0 @0x60CE6, que solo resetea flags (strb #0 al pendiente y
  str #0 al estado, bx lr) — SIN llamada JNI.
- bl al helper 0x60CA0 == 1 en 0x60CE6; cuerpo del helper verificado
  (movs r2,#0, strb r2, str r2, bx lr)."""
import struct
import sys

fails = []
N = 0


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


SO = "extracted/lib/armeabi/libGameNDKLIB.so"
data = open(SO, "rb").read()
segs = []
e_phoff, = struct.unpack_from("<I", data, 0x1C)
eps, epn = struct.unpack_from("<HH", data, 0x2A)
for i in range(epn):
    o = e_phoff + i * eps
    t, off, va, _, fsz, _ = struct.unpack_from("<6I", data, o)
    if t == 1:
        segs.append((va, off, fsz))


def rd(a, n=4):
    for va, off, sz in segs:
        if va <= a < va + sz:
            return data[off + a - va:off + a - va + n]
    raise ValueError(f"dirección {a:#x} fuera de segmentos")


LO, HI = 0x1000, 0x77A9C
blob = rd(LO, HI - LO)

# --- 1. literales: ningun wrapper en pools ---
wrappers = {
    "startVibrator": 0x1C968,
    "stopVibrator": 0x1C9D8,
    "requestPurchaseItem": 0x1C8C4,
    "checkNetworkStatus": 0x1C704,
    "isPlayingBGM": 0x1C4E0,
    "createBitmapBuffer": 0x1CBD8,
}
for name, val in wrappers.items():
    hits = [LO + i for i in range(0, len(blob) - 3, 4)
            if int.from_bytes(blob[i:i + 4], "little") == val]
    check(f"literal {name} {val:#x} en .text = 0", hits, [])

# --- 2. censo bl ---
def census(target, lo=LO, hi=HI):
    b = rd(lo, hi - lo)
    hits = []
    for i in range(0, len(b) - 2, 2):
        hw = int.from_bytes(b[i:i + 2], "little")
        if (hw & 0xF800) != 0xF000:
            continue
        hw2 = int.from_bytes(b[i + 2:i + 4], "little")
        if (hw2 & 0xD000) != 0xD000:
            continue
        s = (hw >> 10) & 1
        j1 = (hw2 >> 13) & 1
        j2 = (hw2 >> 11) & 1
        i1 = 1 - (j1 ^ s)
        i2 = 1 - (j2 ^ s)
        off = (s << 24) | (i1 << 23) | (i2 << 22) | \
              ((hw & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
        if s:
            off -= 1 << 25
        if (lo + i + 4 + off) & 0xFFFFFFFF == target:
            hits.append(lo + i)
    return hits


check("censo bl stopVibrator 0x1C9D8 = 0", census(0x1C9D8), [])
check("censo bl startVibrator 0x1C968 = [0x60CEC]", census(0x1C968),
      [0x60CEC])
hits_ca0 = census(0x60CA0)
check("bl al helper 0x60CA0 desde el gate @0x60CE6", 0x60CE6 in hits_ca0,
      True)
check("helper 0x60CA0: movs r2,#0 @0x60CA2", rd(0x60CA2, 2), b"\x00\x22")
check("helper 0x60CA0: strb r2,[r3] @0x60CA8", rd(0x60CA8, 2), b"\x1a\x70")
check("helper 0x60CA0: str r2,[r3] @0x60CB0", rd(0x60CB0, 2), b"\x1a\x60")
check("helper 0x60CA0: bx lr @0x60CB2", rd(0x60CB2, 2), b"\x70\x47")

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u488: {N} checks")
print("TODO CONFORME")
