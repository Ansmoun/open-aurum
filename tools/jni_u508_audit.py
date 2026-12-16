#!/usr/bin/env python3
"""u508 / contract_jni §60: getFileSize está entre los 42 lectores del slot env.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- El censo de pares ldr rX,[pc]+add rX,pc que resuelven 0x791EC
  (42 sitios, u489) incluye el par del wrapper getFileSize
  (ldr @0x1C312, add @0x1C318) verificado en u485.
- También incluye el primer sitio 0x1b08c (checked en u489) y el patrón
  idéntico (ldr r5,[r5] = doble indirección) en 0x1b094."""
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
pares = []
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
                    if (a + 2 * k + 4 + val) & 0xFFFFFFFF == 0x791EC:
                        pares.append((a, a + 2 * k))
                    break
    a += 2

check("42 pares al slot 0x791EC", len(pares), 42)
check("par de getFileSize (0x1C312, 0x1C318) incluido",
      (0x1C312, 0x1C318) in pares, True)
check("primer sitio (0x1b08c, 0x1b092) incluido",
      (0x1B08C, 0x1B092) in pares, True)
check("doble indirección en primer sitio: ldr r5,[r5] @0x1b094",
      rd(0x1B094, 2), b"\x2d\x68")
check("doble indirección en getFileSize: ldr r5,[r5] @0x1c31a",
      rd(0x1C31A, 2), b"\x2d\x68")

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u508: {N} checks")
print("TODO CONFORME")
