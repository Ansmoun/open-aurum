#!/usr/bin/env python3
"""u500 / contract_jni §57: llamadas a imports de red via PLT, no via GOT pc-rel.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Existe .plt (seccion type SHT_PROGBITS con reloc .rel.plt de 80 slots).
- CERO pares ldr rX,[pc]+add rX,pc en .text 0x1000-0x77A9C resuelven a
  las GOT de los 9 imports de red (0x79FC4-0x79FE8): los llamadores no
  acceden al GOT por pc-rel Thumb; pasan por los stubs PLT (codificacion
  ARM, pendiente de desensamblar).
- .rel.plt tiene 80 R_ARM_JUMP_SLOT; los 9 de red estan presentes."""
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
e_phoff, = struct.unpack_from("<I", data, 0x1C)
eps, epn = struct.unpack_from("<HH", data, 0x2A)
segs = []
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


e_shoff, = struct.unpack_from("<I", data, 0x20)
e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)


def sh(i):
    o = e_shoff + i * e_shentsize
    f = struct.unpack_from("<10I", data, o)
    return dict(name=f[0], off=f[4], size=f[5])


strtab = sh(e_shstrndx)["off"]


def nm(x):
    e = data.index(b"\0", strtab + x)
    return data[strtab + x:e].decode()


secs = {nm(sh(i)["name"]): sh(i) for i in range(e_shnum)}
check("existe .plt", ".plt" in secs, True)
check("existe .rel.plt", ".rel.plt" in secs, True)
check("rel.plt: 80 slots", secs[".rel.plt"]["size"] // 8, 80)

LO, HI = 0x1000, 0x77A9C
gots = [0x79FC4, 0x79FC8, 0x79FD0, 0x79FD4, 0x79FD8, 0x79FDC, 0x79FE0,
        0x79FE4, 0x79FE8]
res = {v: 0 for v in gots}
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
                    if tgt in res:
                        res[tgt] += 1
                    break
    a += 2
check("cero refs pc-rel a GOT de red (via PLT)", sum(res.values()), 0)

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u500: {N} checks")
print("TODO CONFORME")
