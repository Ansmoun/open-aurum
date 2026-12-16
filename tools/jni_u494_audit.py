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
- CORRECCIÓN u497: el parse original "<6I" leía 24 bytes por entrada de
  16 (Elf32_Sym = <IIIBBH) y clasificaba mal. Versión correcta:
  2422 definidas + 82 indefinidas, 39 gl*, 3 AndroidBitmap, 9 red,
  __android_log_print; CERO Java_* indefinidas y CERO imports del
  "motor": GL_*/GRP_*/decodeDataWithKey están DEFINIDAS en este .so."""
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
    name, _, _, _, _, shndx = struct.unpack_from("<IIIBBH", data,
                                                 dsym["off"] + i * 16)
    s = sname(name)
    if shndx == 0 and s:
        undef.add(s)
    elif s:
        defined += 1

check("dynsym: 2505 entradas", n, 2505)
check("definidas: 2422", defined, 2422)
check("indefinidas únicas: 82", len(undef), 82)
check("imports gl*: 39", len([s for s in undef if s.startswith("gl")]), 39)
check("AndroidBitmap: 3 imports",
      sorted(s for s in undef if s.startswith("AndroidBitmap")),
      ["AndroidBitmap_getInfo", "AndroidBitmap_lockPixels",
       "AndroidBitmap_unlockPixels"])
check("__android_log_print importado", "__android_log_print" in undef, True)
red = {"socket", "connect", "close", "select", "getsockopt", "fcntl",
       "send", "recv", "inet_addr"}
check("imports de red: 9 presentes", sorted(red - undef), [])
check("cero Java_* indefinidas (corrección u497)",
      [s for s in undef if s.startswith("Java_")], [])

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u494: {N} checks")
print("TODO CONFORME")
