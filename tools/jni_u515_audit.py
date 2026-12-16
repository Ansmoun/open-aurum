#!/usr/bin/env python3
"""u515 / contract_jni §62: posición de los 14 Java_* en .dynsym.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Los 13 ndk* ocupan índices NO contiguos 23-49 (interpuestos con
  símbolos del motor); nativeStart va aparte en el índice 82.
- Orden exacto de (índice, nombre corto) verificado lista a lista."""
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
dsym, dstr = secs[".dynsym"], secs[".dynstr"]


def sname(x):
    e = data.index(b"\0", dstr["off"] + x)
    return data[dstr["off"] + x:e].decode()


n = dsym["size"] // 16
idx = []
for i in range(n):
    name, _, _, _, _, _ = struct.unpack_from("<IIIBBH", data,
                                             dsym["off"] + i * 16)
    s = sname(name)
    if s.startswith("Java_"):
        idx.append((i, s.split("_Natives_")[1]))

want = [(23, "ndkOpenGLInit"), (27, "ndkSurfaceChanged"),
        (29, "ndkOpenGLDraw"), (35, "ndkTouchPress"),
        (37, "ndkTouchRelease"), (39, "ndkTouchDrag"),
        (41, "ndkKeyPress"), (42, "ndkKeyRelease"), (43, "ndkKeyRepeat"),
        (44, "ndkCloseSocket"), (45, "ndkResultPurchaseInt"),
        (47, "ndkResultPurchaseStr"), (49, "ndkResumeStatus"),
        (82, "nativeStart")]
check("posición exacta de los 14 Java_*", idx, want)
check("13 ndk* en 23-49, nativeStart aparte @82",
      all(23 <= i <= 49 for i, s in idx if s != "nativeStart")
      and [i for i, s in idx if s == "nativeStart"] == [82], True)

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u515: {N} checks")
print("TODO CONFORME")
