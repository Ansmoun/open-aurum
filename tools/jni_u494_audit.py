#!/usr/bin/env python3
"""u494 / contract_jni §55: imports de .dynsym — dependencia de motor externo.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- .dynsym: 2505 entradas = 2423 definidas + 81 indefinidas (imports).
- 29 imports GL* (OpenGL ES 1.x + OES framebuffers/renderbuffers).
- 9 imports del motor (GL_CreateDataMultiTextTexture, GL_DrawTexture,
  GL_DrawTextureEX, GL_GetRotate, GL_GetTextureHeight, GL_MakeTexture,
  GRP_DrawSubImage, JNI_CreateANSITextImage, JNI_GetResourceData):
  viven en OTRA librería del juego — la lógica de render/recursos/QRG
  está fuera de este .so.
- 4 imports de soporte de datos: decodeDataWithKey, encodeDataWithKey,
  getLocalizedString, setLocaleType — el cifrado de datos y la
  localización residen en el motor externo.
- 8 imports de red (NET_TCPConnect1, connect, socket, close, select,
  getsockopt, fcntl, connect_nonblocking mangled).
- 3 entradas Java_* aparecen también como indefinidas (ndkOpenGLDraw,
  ndkResultPurchaseStr, ndkSurfaceChanged): duplicados de .dynsym, las
  14 definidas de u491 no cambian."""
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
undef = set()
defined = 0
for i in range(n):
    name, _, _, _, _, shndx = struct.unpack_from("<6I", data,
                                                 dsym["off"] + i * 16)
    s = sname(name)
    if shndx == 0 and s:
        undef.add(s)
    elif s:
        defined += 1

check("dynsym: 2505 entradas", n, 2505)
check("definidas: 2423", defined, 2423)
check("indefinidas únicas: 81", len(undef), 81)
check("imports GL*: 29", len([s for s in undef if s.startswith("gl")]), 29)
engine = {"GL_CreateDataMultiTextTexture", "GL_DrawTexture",
          "GL_DrawTextureEX", "GL_GetRotate", "GL_GetTextureHeight",
          "GL_MakeTexture", "GRP_DrawSubImage", "JNI_CreateANSITextImage",
          "JNI_GetResourceData"}
check("imports del motor: 9 presentes", sorted(engine - undef), [])
soporte = {"decodeDataWithKey", "encodeDataWithKey", "getLocalizedString",
           "setLocaleType"}
check("imports soporte de datos: 4 presentes", sorted(soporte - undef), [])
red = {"NET_TCPConnect1", "connect", "socket", "close", "select",
       "getsockopt", "fcntl", "_Z12connect_nonbiPK8sockaddrii"}
check("imports de red: 8 presentes", sorted(red - undef), [])
check("3 Java_* duplicadas como indefinidas",
      sorted(s for s in undef if s.startswith("Java_")),
      sorted(["Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLDraw",
              "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseStr",
              "Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged"]))

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u494: {N} checks")
print("TODO CONFORME")
