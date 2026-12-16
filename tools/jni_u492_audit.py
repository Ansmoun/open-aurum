#!/usr/bin/env python3
"""u492 / contract_jni §54: CORRECCIÓN de u467/u470/§40 — 0x1C81C es
nativeStart, NO JNI_OnLoad.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- NINGÚN símbolo de .dynsym contiene "OnLoad": la librería NO exporta
  JNI_OnLoad. El callback automático del loader no existe aquí.
- El símbolo Java_com_oddyarts_AurumBladeEXNative_Natives_nativeStart
  vale 0x1C81D (Thumb → función en 0x1C81C): exactamente la función que
  u467/u470 etiquetaron como "JNI_OnLoad".
- La cadena verificada en u467 (llamada vía [r0]+0x36C, FindClass de la
  clase Natives, ExceptionCheck, guarda jclass en 0x1062DC, llama
  0x1C778 con la clave recibida) pertenece a nativeStart: inicialización
  EXPLÍCITA invocada desde Java con la clave como argumento, no callback
  de carga. El nombre de función de las checks de u467 era semántica
  inferida; la codificación verificada sigue en pie.
- Los 14 exports Java_* siguen siendo exactamente 14 (u491)."""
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
onload = []
java = []
for i in range(n):
    name, val, _, _, _, _ = struct.unpack_from("<6I", data,
                                               dsym["off"] + i * 16)
    s = sname(name)
    if "OnLoad" in s:
        onload.append(s)
    if s.startswith("Java_"):
        java.append((s, val))

check("cero símbolos con 'OnLoad' (sin JNI_OnLoad)", onload, [])
val_ns = [v for s, v in java
          if s.endswith("_Natives_nativeStart")]
check("nativeStart existe", len(val_ns), 1)
check("nativeStart = 0x1C81D (Thumb, función 0x1C81C)", val_ns[0], 0x1C81D)
check("Java_* sigue siendo 14", len(java), 14)

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u492: {N} checks")
print("TODO CONFORME")
