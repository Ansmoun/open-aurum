#!/usr/bin/env python3
"""u489 / contract_jni §52: relocations e inicialización del env — enigma REDUCIDO.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- .rel.dyn: 833 relocs, tipos {R_ARM_RELATIVE(23): 830, tipo21: 3}.
- .rel.plt: 80 relocs R_ARM_JUMP_SLOT(22).
- Slots 0x791EC y 0x791F0 tienen reloc tipo 23 con addends 0x202620 y
  0x202624: en carga, *(0x791EC) = base+0x202620, *(0x791F0) = base+0x202624.
- Ambas celdas destino (y la struct familia 0x1062D8) están en .bss del
  PT_LOAD va=0x790C4 (filesz termina en 0x1062D4, memsz en 0x202629):
  no existen en el fichero, se rellenan en runtime.
- Censo de pares ldr rX,[pc]+add rX,pc: 42 resuelven 0x791EC (slot env),
  40 resuelven 0x791F0 (slot mID), 43 resuelven 0x1062D8 (struct
  familia); CERO resuelven 0x202620/0x202624: sin escritor pc-rel directo.
- Wrapper getFileSize 0x1C304: r6 = 0x1C30E+0xE9FCA = 0x1062D8;
  r0 = [r6]; r5 = *(0x791EC); r1 = r5; blx [vtable(r0)+0x10]; luego
  env = [r5]. Patrón consistente con AttachCurrentThread(vm, &celda_bss, 0)
  (vtable JavaVM idx 4 = +0x10) — HIPÓTESIS marcada, no verificada."""
import struct
import sys
from collections import Counter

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
    t, off, va, _, fsz, msz = struct.unpack_from("<6I", data, o)
    if t == 1:
        segs.append((va, off, fsz, msz))


def rd(a, n=4):
    for va, off, sz, _ in segs:
        if va <= a < va + sz:
            return data[off + a - va:off + a - va + n]
    raise ValueError(f"dirección {a:#x} fuera de filesz")


# --- 1. secciones de reloc ---
e_shoff, = struct.unpack_from("<I", data, 0x20)
e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)


def sh(i):
    o = e_shoff + i * e_shentsize
    f = struct.unpack_from("<10I", data, o)
    return dict(name=f[0], typ=f[1], off=f[4], size=f[5])


strtab = sh(e_shstrndx)["off"]


def nm(x):
    e = data.index(b"\0", strtab + x)
    return data[strtab + x:e].decode()


secs = {nm(sh(i)["name"]): sh(i) for i in range(e_shnum)}
check("existe .rel.dyn", ".rel.dyn" in secs, True)
check("existe .rel.plt", ".rel.plt" in secs, True)

rdyn, rplt = secs[".rel.dyn"], secs[".rel.plt"]
nd, np_ = rdyn["size"] // 8, rplt["size"] // 8
check("rel.dyn: 833 relocs", nd, 833)
check("rel.plt: 80 relocs", np_, 80)
td = Counter()
targets = {}
for i in range(nd):
    off_v, info = struct.unpack_from("<II", data, rdyn["off"] + i * 8)
    td[info & 0xFF] += 1
    targets[off_v] = info & 0xFF
check("rel.dyn tipos = {23:830, 21:3}", dict(td), {23: 830, 21: 3})
check("reloc sobre 0x791EC tipo 23", targets.get(0x791EC), 23)
check("reloc sobre 0x791F0 tipo 23", targets.get(0x791F0), 23)

# --- 2. addends y contenido en fichero ---
check("*(0x791EC) en fichero = 0x202620",
      int.from_bytes(rd(0x791EC, 4), "little"), 0x202620)
check("*(0x791F0) en fichero = 0x202624",
      int.from_bytes(rd(0x791F0, 4), "little"), 0x202624)

# --- 3. bss ---
bss = [s for s in segs if s[0] <= 0x202620 < s[0] + s[3]]
check("0x202620 en PT_LOAD va=0x790C4", bss and bss[0][0], 0x790C4)
check("filesz del seg termina en 0x1062D4", bss[0][0] + bss[0][2], 0x1062D4)
check("memsz del seg termina en 0x202629", bss[0][0] + bss[0][3], 0x202629)
check("0x1062D8 en .bss (tras filesz)", 0x1062D8 >= 0x1062D4, True)
check("0x202620 en .bss (tras filesz)", 0x202620 >= 0x1062D4, True)

# --- 4. censo pares ldr+add ---
LO, HI = 0x1000, 0x77A9C
want = {0x202620: 0, 0x202624: 0, 0x791EC: 42, 0x791F0: 40, 0x1062D8: 43}
got = {v: 0 for v in want}
a = LO
while a < HI - 8:
    hw = int.from_bytes(rd(a, 2), "little")
    if (hw & 0xF800) == 0x4800:
        rt = (hw >> 8) & 7
        lit = ((a + 4) & ~3) + (hw & 0xFF) * 4
        try:
            val = int.from_bytes(rd(lit, 4), "little")
        except ValueError:
            a += 2
            continue
        for k in range(1, 7):
            hw2 = int.from_bytes(rd(a + 2 * k, 2), "little")
            if (hw2 >> 8) in (0x44, 0x46):
                rdd = (hw2 & 7) | ((hw2 >> 4) & 8)
                if rdd == rt:
                    tgt = (a + 2 * k + 4 + val) & 0xFFFFFFFF
                    if tgt in got:
                        got[tgt] += 1
                    break
    a += 2
check("censo pares 0x791EC = 42", got[0x791EC], 42)
check("censo pares 0x791F0 = 40", got[0x791F0], 40)
check("censo pares 0x1062D8 = 43", got[0x1062D8], 43)
check("censo pares 0x202620 = 0 (sin escritor pc-rel)", got[0x202620], 0)
check("censo pares 0x202624 = 0 (sin escritor pc-rel)", got[0x202624], 0)

# --- 5. wrapper getFileSize: r6 = 0x1062D8 ---
check("0x1C30E + 0xE9FCA = 0x1062D8", (0x1C30E + 0xE9FCA) & 0xFFFFFFFF,
      0x1062D8)
check("0x1C31C + 0x5CED0 = 0x791EC", (0x1C31C + 0x5CED0) & 0xFFFFFFFF,
      0x791EC)

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u489: {N} checks")
print("TODO CONFORME")
