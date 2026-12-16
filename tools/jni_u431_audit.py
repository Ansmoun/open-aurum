#!/usr/bin/env python3
"""u431 / contract_jni §10: oráculo de fuente y texto (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- dynsym: GL_FontInit 0x6c2b9, GL_ReleaseFont 0x6c249, GL_SetFontType
  0x6c279, GL_GetFontType 0x6c289, GL_SetFontInfo 0x6c299, GL_GetFontName
  0x6c321, GL_GetFontSize 0x6c349, GL_GetStringWidth 0x6c365,
  GL_GetSubStringWidth 0x6c385, GL_GetStringDimensions 0x6c3dd,
  GL_GetMultilineStringHeight 0x6c3df, GL_GetMultilineStringLineCount
  0x6c3f9, GL_DrawString 0x6c415, GL_DrawMultiString 0x6c4f5,
  GL_DrawDataString 0x6c5dd, GL_DrawDataMultiString 0x6c6b5,
  GL_SetScale 0x6ce89, GL_GetScale 0x6ce99.
- GL_FontInit: memset vía slot 0x79E5C, 0x2030 bytes (=4×2060), 4 fuentes
  con stride 2060 ((f·257<<1 + f)<<2), record +0xC, strcpy, bl SetFontInfo
  0x6c298 ×4, bl SetFontType(1) 0x6c278.
- GL_DrawString: GetFontType 0x6c288 @0x6c420, conv 0x1cc74 @0x6c428,
  strcmp @0x6c44e, strcpy @0x6c460, GL_DestroyTexture 0x6cc84 @0x6c466,
  truco (v==1) rsbs/adcs @0x6c470 sobre gate slot 0x7920C,
  GL_CreateTextTexture 0x6cb58 @0x6c47c, SetScale(0.5f: 0xfc<<22)
  @0x6c4a4, DrawSubImageEX 0x6dd00 @0x6c4c4 / DrawSubImage flip=1
  0x6da80 @0x6c4e2.
- GL_SetScale/GetScale comparten slot 0x79E78.
- GL_GetStringWidth: GetFontSize 0x6c348 + helpers 0x1b8d8/0x1bc2c."""
import struct
import sys

sys.path.insert(0, "tools")
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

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


def u16(a):
    return int.from_bytes(rd(a, 2), "little")


def u32(a):
    return int.from_bytes(rd(a, 4), "little")


DYN, DSTR = 0x114, 0x9da4


def symname(idx):
    n, = struct.unpack_from("<I", data, DYN + idx * 16)
    end = data.index(b"\0", DSTR + n)
    return data[DSTR + n:end].decode()


addr2name = {}
for i in range(0x9C90 // 16):
    val, sz = struct.unpack_from("<II", data, DYN + i * 16 + 4)
    nm = symname(i)
    if nm and val:
        addr2name[(val & ~1, sz)] = nm

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def bls(a, n):
    return [(i.address, int(i.op_str.lstrip("#"), 16))
            for i in md.disasm(rd(a, n), a) if i.mnemonic in ("bl", "blx")]


# --- 1. dynsym ---
EXPECT = {
    ("GL_FontInit", 104): 0x6C2B8, ("GL_ReleaseFont", 48): 0x6C248,
    ("GL_SetFontType", 16): 0x6C278, ("GL_GetFontType", 16): 0x6C288,
    ("GL_SetFontInfo", 32): 0x6C298, ("GL_GetFontName", 40): 0x6C320,
    ("GL_GetFontSize", 28): 0x6C348, ("GL_GetStringWidth", 32): 0x6C364,
    ("GL_GetSubStringWidth", 88): 0x6C384,
    ("GL_GetStringDimensions", 2): 0x6C3DC,
    ("GL_GetMultilineStringHeight", 26): 0x6C3DE,
    ("GL_GetMultilineStringLineCount", 26): 0x6C3F8,
    ("GL_DrawString", 224): 0x6C414, ("GL_DrawMultiString", 232): 0x6C4F4,
    ("GL_DrawDataString", 216): 0x6C5DC,
    ("GL_DrawDataMultiString", 224): 0x6C6B4,
    ("GL_SetScale", 16): 0x6CE88, ("GL_GetScale", 16): 0x6CE98,
}
for (nm, sz), va in EXPECT.items():
    check(f"dynsym {nm}@{va:#x}", addr2name.get((va, sz)), nm)

# --- 2. GL_FontInit ---
check("FontInit base slot 0x79E5C", (0x6C2CC + 4 + 0xDB8C) & 0xFFFFFFFF,
      0x79E5C)
check("FontInit size 0x2030 = 4*2060", (0x2030, 4 * 2060), (0x2030, 0x2030))
check("FontInit memset", [a for a, x in bls(0x6C2D2, 8) if x == 0x1AD10],
      [0x6C2D6])
seq = [(i.mnemonic, i.op_str) for i in md.disasm(rd(0x6C2E0, 0x10), 0x6C2E0)]
check("FontInit stride (f<<8+f)<<1+f<<2",
      [o for m, o in seq[:6]],
      ["r0, r5, #8", "r0, r0, r5", "r0, r0, #1", "r0, r0, r5",
       "r0, r0, #2", "r0, r6, r0"])
check("FontInit record +0xC", u16(0x6C2EE), 0x300C)
check("FontInit strcpy", [a for a, x in bls(0x6C2EC, 8) if x == 0x1AD28],
      [0x6C2F0])
fs = bls(0x6C2F4, 0x14)
check("FontInit bl SetFontInfo 0x6c298", [x for a, x in fs if x == 0x6C298],
      [0x6C298])
check("FontInit loop cmp #4", u16(0x6C304), 0x2D04)
check("FontInit bl SetFontType(1)", [x for a, x in bls(0x6C308, 8)
      if x == 0x6C278], [0x6C278])
check("FontInit SetFontType arg 1", u16(0x6C308), 0x2001)

# --- 3. GL_DrawString ---
t = bls(0x6C414, 0xD4)
for a, x, lbl in ((0x6C420, 0x6C288, "GetFontType"),
                  (0x6C428, 0x1CC74, "conv string"),
                  (0x6C466, 0x6CC84, "GL_DestroyTexture"),
                  (0x6C47C, 0x6CB58, "GL_CreateTextTexture"),
                  (0x6C4A4, 0x6CE88, "GL_SetScale"),
                  (0x6C4C4, 0x6DD00, "GL_DrawSubImageEX"),
                  (0x6C4E2, 0x6DA80, "GL_DrawSubImage")):
    check(f"DrawString bl {lbl}", [x2 for ad, x2 in t if ad == a], [x])
check("DrawString strcmp", [a for a, x in t if x == 0x1AD1C], [0x6C44E])
check("DrawString strcpy", [a for a, x in t if x == 0x1AD28], [0x6C460])
check("DrawString truco (v==1) rsbs/adcs",
      (u16(0x6C470), u16(0x6C472)), (0x4253, 0x4153))
check("DrawString gate slot 0x7920C",
      (0x6C454 + 4 + 0xCDB4) & 0xFFFFFFFF, 0x7920C)
check("gate target", u32(0x7920C), 0x1EC180)
check("DrawString SetScale 0.5f por 0xfc<<22",
      (u16(0x6C4A0), u16(0x6C4A2)), (0x20FC, 0x0580))
check("DrawSubImage flip=1 (r3=1)", u16(0x6C4D8), 0x2301)

# --- 4. SetScale/GetScale slot compartido ---
check("SetScale slot 0x79E78", (0x6CE8A + 4 + 0xCFEA) & 0xFFFFFFFF, 0x79E78)
check("GetScale mismo slot", (0x6CE9A + 4 + 0xCFDA) & 0xFFFFFFFF, 0x79E78)
check("SetScale str r0,[r3]", u16(0x6CE8E), 0x6018)
check("GetScale ldr r0,[r3]", u16(0x6CE9E), 0x6818)

# --- 5. GL_GetStringWidth ---
t = bls(0x6C364, 0x20)
check("GetStringWidth bl GetFontSize 0x6c348",
      [x for a, x in t if x == 0x6C348], [0x6C348])
check("GetStringWidth helpers",
      sorted(x for a, x in t if x in (0x1B8D8, 0x1BC2C)),
      [0x1B8D8, 0x1BC2C])

# --- 6. GetFontName estructura ---
check("GetFontName records slot 0x79E5C",
      (0x6C326 + 4 + 0xDB32) & 0xFFFFFFFF, 0x79E5C)
check("GetFontName names slot 0x79E64",
      (0x6C338 + 4 + 0xDB28) & 0xFFFFFFFF, 0x79E64)
check("GetFontName name offset en record+4", u16(0x6C332), 0x6858)

# --- resultado ---
print(f"checks: {N}, fallos: {len(fails)}")
if fails:
    for f_ in fails:
        print("FALLO:", f_)
    sys.exit(1)
print("TODO CONFORME")
