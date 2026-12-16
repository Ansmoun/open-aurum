#!/usr/bin/env python3
"""u512 / contract_jni §61: helper "externos" son DEFINIDOS en este .so.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so (parse <IIIBBH,
u497): las 10 funciones que u494 clasificó mal como imports están
DEFINIDAS aquí (shndx=7, .text), con dirección:

- getLocalizedString 0x1CC75 (Thumb → 0x1CC74): es exactamente el
  "wrapper getLocalizedStr" de u483 — era el símbolo exportado, no un
  wrapper anónimo.
- JNI_GetResourceData 0x1BF05, JNI_CreateANSITextImage 0x1BA5D.
- decodeDataWithKey 0x6E879, encodeDataWithKey 0x6E7BD, setLocaleType
  0x1CDB9, NET_TCPConnect1 0x6B29D, GRP_DrawSubImage 0x69619,
  GL_DrawTexture 0x6D179, GL_CreateDataMultiTextTexture 0x6CC31."""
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
want = {"GL_CreateDataMultiTextTexture": 0x6CC31,
        "GL_DrawTexture": 0x6D179,
        "GRP_DrawSubImage": 0x69619,
        "JNI_CreateANSITextImage": 0x1BA5D,
        "JNI_GetResourceData": 0x1BF05,
        "decodeDataWithKey": 0x6E879,
        "encodeDataWithKey": 0x6E7BD,
        "getLocalizedString": 0x1CC75,
        "setLocaleType": 0x1CDB9,
        "NET_TCPConnect1": 0x6B29D}
got = {}
for i in range(n):
    name, val, _, _, _, shndx = struct.unpack_from("<IIIBBH", data,
                                                   dsym["off"] + i * 16)
    s = sname(name)
    if s in want:
        got[s] = (val, shndx)
check("las 10 presentes en .dynsym", sorted(got), sorted(want))
check("todas DEFINIDAS en .text (shndx=7)",
      sorted(s for s, (v, sh) in got.items() if sh == 7), sorted(want))
for s, v in sorted(want.items()):
    check(f"{s} = {v:#x}", got[s][0], v)

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u512: {N} checks")
print("TODO CONFORME")
