#!/usr/bin/env python3
"""u448 / contract_jni §26: familia saveData/loadData — censo completo y
keys de los records restantes.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- saveData 0x6C214: 9 llamadores (0x1D498, 0x495C6, 0x499D6, 0x49D1E,
  0x49E0E, 0x4CE5A, 0x4CEE4, 0x4CF84, 0x4D406); loadData 0x6C220:
  8 (0x1D3F0, 0x49AFE, 0x49E88, 0x4D552, 0x4D614, 0x4D6AA, 0x4D9EC,
  0x4F10A).
- Keys estáticas por ldr-lit + add pc: 0x4CE5A → bladex.png (lit
  0x28AD3@0x4CE78 + pc 0x4CE5C = 0x7592F); 0x4CEE4 → tempdata (lit
  0x2A261@0x4CF08 + pc 0x4CEE6 = 0x77147); 0x4CF84 → shareData (lit
  0x27E87@0x4CFB4 + pc 0x4CF86 = 0x74E0D); 0x4D6AA (loadData) →
  shareData (lit 0x27799@0x4D744 + pc 0x4D674 = 0x74E0D); 0x4D9EC →
  clave sprintf "save%d" (lit 0x29774@0x4DCC0 + pc 0x4D9DC = 0x77150).
- Strings crudos: "tempdata"@0x77147, "save%d"@0x77150,
  "shareData"@0x74E0D, "bladex.png"@0x7592F, "shareGData"@0x76EA8,
  "joypadData"@0x76EB3.
- Keys dinámicas: 0x1D3F0/0x1D498 (par load/save de red) usan base +
  0xC19 (lits 0xC19@0x1D428/0x1D4C4); 0x4D406 usa sprintf a sp+0x14.
- Nuevo wrapper 0x6C240 (loadData+0x2C; HIPÓTESIS removeData): 6
  llamadores, 4 de ellos justo tras loadData de la familia
  (0x4D55A/0x4D61C/0x4D6B2/0x4D9F4) + 2 internos (0x6BE36/0x6BFE0)."""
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


def u32(a):
    return struct.unpack("<I", rd(a, 4))[0]


def cstr(a, n=32):
    return rd(a, n).split(b"\x00")[0].decode("utf-8", "replace")


t = census([0x6C214, 0x6C220, 0x6C240], 0x10000, 0x74000)
check("saveData 9 llamadores", t[0x6C214],
      [0x1D498, 0x495C6, 0x499D6, 0x49D1E, 0x49E0E, 0x4CE5A, 0x4CEE4,
       0x4CF84, 0x4D406])
check("loadData 8 llamadores", t[0x6C220],
      [0x1D3F0, 0x49AFE, 0x49E88, 0x4D552, 0x4D614, 0x4D6AA, 0x4D9EC,
       0x4F10A])
check("0x6c240 6 llamadores", t[0x6C240],
      [0x4D55A, 0x4D61C, 0x4D6B2, 0x4D9F4, 0x6BE36, 0x6BFE0])

check("lit bladex.png", u32(0x4CE78), 0x00028AD3)
check("key 0x4ce5a = bladex.png", 0x28AD3 + 0x4CE5C, 0x7592F)
check("lit tempdata", u32(0x4CF08), 0x0002A261)
check("key 0x4cee4 = tempdata", 0x2A261 + 0x4CEE6, 0x77147)
check("lit shareData save", u32(0x4CFB4), 0x00027E87)
check("key 0x4cf84 = shareData", 0x27E87 + 0x4CF86, 0x74E0D)
check("lit shareData load", u32(0x4D744), 0x00027799)
check("key 0x4d6aa = shareData", 0x27799 + 0x4D674, 0x74E0D)
check("lit fmt save%d", u32(0x4DCC0), 0x00029774)
check("fmt 0x4d9ec = save%d", 0x29774 + 0x4D9DC, 0x77150)
check("lit 0xc19 load red", u32(0x1D428), 0x00000C19)
check("lit 0xc19 save red", u32(0x1D4C4), 0x00000C19)

check("str tempdata", cstr(0x77147), "tempdata")
check("str save%d", cstr(0x77150), "save%d")
check("str shareData", cstr(0x74E0D), "shareData")
check("str bladex.png", cstr(0x7592F), "bladex.png")
check("str shareGData", cstr(0x76EA8), "shareGData")
check("str joypadData", cstr(0x76EB3), "joypadData")

print(f"u448: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
