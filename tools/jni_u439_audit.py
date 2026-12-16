#!/usr/bin/env python3
"""u439 / contract_jni §18: familia de records persistidos (getFileSize).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Puente JNI getFileSize 0x1C304: Attach [vtbl+0x10], env 0x791EC,
  GetStaticMethodID [env+0x1C4] (0x24E2/0x0092), name "getFileSize"
  @0x7484B, sig "(Ljava/lang/String;)I" @0x747E9.
- Wrapper 0x6C234: bl 0x1C304 @0x6C236 + mvns/lsrs #1 (0x43C0/0x0C40)
  = predicado fileSize >= 0.
- exists 0x6C00E(key, flag): fileSize >= 0 → 0 (truco
  subs/rsbs/adcs/subs con arg1=1); fileSize < 0 (ausente) → −1
  (movs 1 + rsbs). Llamadores (census): 0x229A8, 0x49ADA, 0x49E3C,
  0x4D51C, 0x4D5E2, 0x4D674, 0x4F0E2, 0x60702.
- Corrección honesta §17.4 paso 2: en 0x4F0D4 el bne 0xD165 envía al
  serializador cuando el registro está AUSENTE (r6 = −1), no cuando
  existe; la prosa de u438 invirtió la condición (bytes correctos).
- Familia saveData (census bl 0x6C214): 0x1D498, 0x495C6 (key vía slot
  0x799CC), 0x499D6 (opciones §16.4), 0x49D1E ("shareGData" @0x76EA8),
  0x49E0E ("joypadData" @0x76EB3), 0x4CE5A ("bladex.png" @0x7592F),
  0x4CEE4 ("tempdata" @0x77147), 0x4CF84 ("shareData" @0x74E0D),
  0x4D406 (key dinámica en stack).
- dex: Natives.getFileSize(String)I estático (IL, acc 9)."""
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


def u32(a):
    return struct.unpack("<I", rd(a, 4))[0]


def cstr(a):
    out = b""
    while True:
        c = rd(a, 1)[0]
        if c == 0:
            return out.decode()
        out += bytes([c])
        a += 1


# --- 1. puente JNI getFileSize 0x1c304 ---
check("gfs push", u16(0x1C304), 0xB5F7)
check("gfs lit vm", u32(0x1C384), 0xE9FCA)
check("gfs slot vm = 0x1062d8", (0x1C30E + 0xE9FCA) & 0xFFFFFFFF, 0x1062D8)
check("gfs lit env", u32(0x1C388), 0x5CED0)
check("gfs slot env = 0x791ec", (0x1C31C + 0x5CED0) & 0xFFFFFFFF, 0x791EC)
check("gfs GetStaticMethodID movs", u16(0x1C330), 0x24E2)
check("gfs GetStaticMethodID lsls", u16(0x1C332), 0x0064)
check("gfs lit name", u32(0x1C38C), 0x58511)
check("gfs name = 0x7484b", (0x1C33A + 0x58511) & 0xFFFFFFFF, 0x7484B)
check("gfs string name", cstr(0x7484B), "getFileSize")
check("gfs lit sig", u32(0x1C390), 0x584AD)
check("gfs sig = 0x747e9", (0x1C33C + 0x584AD) & 0xFFFFFFFF, 0x747E9)
check("gfs string sig", cstr(0x747E9), "(Ljava/lang/String;)I")

# --- 2. wrapper 0x6c234 ---
check("wpush", u16(0x6C234), 0xB508)
t = census([0x1C304], 0x6C234, 0x6C240)
check("wbl 0x1c304 @0x6c236", t[0x1C304], [0x6C236])
check("wmvns", u16(0x6C23A), 0x43C0)
check("wlsrs r0,r4,#31", u16(0x6C23C), 0x0FC0)
check("wpop", u16(0x6C23E), 0xBD08)

# --- 3. exists 0x6c00e ---
check("ex push", u16(0x6C00E), 0xB510)
check("ex adds r4,r1,#0", u16(0x6C010), 0x1C0C)
t = census([0x6C234], 0x6C00E, 0x6C024)
check("ex bl 0x6c234 @0x6c012", t[0x6C234], [0x6C012])
check("ex cmp", u16(0x6C016), 0x2800)
check("ex beq", u16(0x6C018), 0xD004)
check("ex subs r0,r4,#1", u16(0x6C01A), 0x1E60)
check("ex rsbs r4,r0,#0", u16(0x6C01C), 0x4244)
check("ex adcs r0,r4", u16(0x6C01E), 0x4160)
check("ex subs r0,#1", u16(0x6C020), 0x3801)
check("ex b", u16(0x6C022), 0xE001)
check("ex movs r0,#1", u16(0x6C024), 0x2001)
check("ex rsbs r0", u16(0x6C026), 0x4240)
check("ex pop", u16(0x6C028), 0xBD10)
t = census([0x6C00E], 0x1000, 0x77A9C)
check("ex llamadores (8)",
      t[0x6C00E],
      [0x229A8, 0x49ADA, 0x49E3C, 0x4D51C, 0x4D5E2, 0x4D674, 0x4F0E2,
       0x60702])

# --- 4. corrección §17.4: bne del guard en 0x4f0d4 ---
check("rec bne 0xd165 (r6!=0 → serializador)", u16(0x4F0E8), 0xD165)

# --- 5. familia saveData (census 0x6c214) ---
t = census([0x6C214], 0x1000, 0x77A9C)
check("save llamadores (9)",
      t[0x6C214],
      [0x1D498, 0x495C6, 0x499D6, 0x49D1E, 0x49E0E, 0x4CE5A, 0x4CEE4,
       0x4CF84, 0x4D406])
check("key slot sitio 0x495c6", u32(0x49618), 0xFFFFFB18)
check("key slot = 0x799cc", (0x79EB4 + 0xFFFFFB18) & 0xFFFFFFFF, 0x799CC)
check("key shareGData", cstr(0x76EA8), "shareGData")
check("key joypadData", cstr(0x76EB3), "joypadData")
check("key bladex.png", cstr(0x7592F), "bladex.png")
check("key tempdata", cstr(0x77147), "tempdata")
check("key shareData", cstr(0x74E0D), "shareData")

# --- 6. dex: getFileSize estático ---
import dexread
CLS = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
methods = {}
for idx, nm, shorty, acc, off, kind in dexread.class_methods(CLS):
    methods[nm] = (shorty, acc)
check("dex: getFileSize IL estático",
      methods.get("getFileSize", (None, None)), ("IL", 9))

print(f"u439: {N} checks")
if fails:
    print("FALLAS:", len(fails))
    sys.exit(1)
print("TODO CONFORME")
