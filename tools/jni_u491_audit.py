#!/usr/bin/env python3
"""u491 / contract_jni §53: inventario de la superficie JNI exportada.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- .dynsym tiene 2505 simbolos, exactamente 14 empiezan por "Java_".
- Los 14 son puntos de entrada Java→Nativo de la clase
  com/oddyarts/AurumBladeEXNative/Natives (la misma que JNI_OnLoad
  registra en FindClass, u467/u470): coherencia total del catálogo.
- Los wrappers 0x1Cxxx mapeados en §29-§49 son la direccion contraria
  (Nativo→Java vía env); estos 14 son Java→Nativo."""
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
jni = []
for i in range(n):
    name, _, _, _, _, _ = struct.unpack_from("<6I", data, dsym["off"] + i * 16)
    s = sname(name)
    if s.startswith("Java_"):
        jni.append(s)

check("dynsym: 2505 simbolos", n, 2505)
check("Java_*: 14 simbolos", len(jni), 14)
check("todos de la clase Natives",
      all(s.startswith("Java_com_oddyarts_AurumBladeEXNative_Natives_")
          for s in jni), True)
check("lista exacta (ordenada)", sorted(jni), sorted([
    "Java_com_oddyarts_AurumBladeEXNative_Natives_nativeStart",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkCloseSocket",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyPress",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyRelease",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkKeyRepeat",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLDraw",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLInit",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseInt",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseStr",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResumeStatus",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchDrag",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchPress",
    "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkTouchRelease",
]))

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u491: {N} checks")
print("TODO CONFORME")
