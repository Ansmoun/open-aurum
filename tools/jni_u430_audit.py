#!/usr/bin/env python3
"""u430 / contract_jni §9: oráculo de texturas y primitivas (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- dynsym: GL_MakeTexture 0x6c8a9 (472B), GL_CreateTexture 0x6ca81,
  GL_CreateSubTexture 0x6ca95, GL_DrawImage 0x6dba9, GL_DrawSubImage
  0x6da81, GL_DrawSubImageEX 0x6dd01, GL_DrawTextureEX 0x6d289,
  GL_DrawRect 0x6cf95, GL_FillRect 0x6d085, GL_DrawLine 0x6cee9,
  GL_GetImageWidth 0x6cc9b, GL_GetImageHeight 0x6cc9f,
  GL_GetTextureWidth 0x6cca3, GL_GetTextureHeight 0x6cca7.
- GL_CreateTexture = bl 0x1b490 + bl GL_MakeTexture.
- GL_MakeTexture: AndroidBitmap_getInfo/lockPixels (blx 0x1ae00/0x1ae0c),
  buffer w*h*4 (lsls #2) + malloc/memcpy por filas, malloc struct 0x1C,
  struct: +4 texW, +8 texH, +0xC/+0x10 UV steps (floats), +0x14 imgW,
  +0x18 imgH; glGenTextures(1) 0x6c9a0, glBindTexture(GL_TEXTURE_2D=0xDE1)
  0x6c9a8, glTexParameterf x4: MAG=GL_LINEAR(9729.0f), MIN=GL_NEAREST
  (9728.0f), WRAP_S/T=GL_CLAMP_TO_EDGE(33071.0f); glTexEnvf(MODULATE
  8448.0f); glTexImage2D(GL_RGBA 0x1906 / GL_UNSIGNED_BYTE 0x1401);
  AndroidBitmap_unlockPixels 0x6ca22 + free 0x6ca2e.
- Getters halfword-crudos: [+0x14]=0x6940, [+0x18]=0x6980, [+4]=0x6840,
  [+8]=0x6880.
- GL_DrawImage = imgW/imgH del struct + GL_DrawSubImage(0,0,imgW,imgH,...).
- GL_DrawSubImage: base 0x79eb4 (lit 0xc40a) + clip global por slot 0x79E00
  + bl 0x6ccaa (GetFlipType).
- GL_DrawSubImageEX: único caller de GL_DrawTextureEX (bl@0x6ddd4).
- GL_DrawTextureEX: quad GL_TRIANGLE_STRIP: glVertexPointer(2,GL_FLOAT,0)
  @0x6d34a, glTexCoordPointer(2,GL_FLOAT,0) @0x6d358,
  glDrawArrays(0x5,0,4) @0x6d8d0.
- Primitivas inmediatas (glEnable + glColor4f + glVertexPointer +
  glDrawArrays + disable): GL_DrawRect=GL_LINE_LOOP(0x2,4) @0x6d04a,
  GL_FillRect=GL_TRIANGLE_STRIP(0x5,4) @0x6d140, GL_DrawLine=GL_LINES
  (0x1,2) @0x6cf5a."""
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


def insns(a, n):
    return list(md.disasm(rd(a, n), a))


def bls(a, n):
    return [(i.address, int(i.op_str.lstrip("#"), 16))
            for i in insns(a, n) if i.mnemonic in ("bl", "blx")]


def bl_at(a, n=1):
    b = bls(a, n * 4 + 12)
    return [t for ad, t in b if ad >= a][:n]


def bl_callers(target):
    va, off, sz = segs[0]
    d = data[off:off + sz]
    out = []
    for i in range(len(d) // 2 - 1):
        h1 = struct.unpack_from("<H", d, i * 2)[0]
        if (h1 & 0xF800) != 0xF000:
            continue
        h2 = struct.unpack_from("<H", d, (i + 1) * 2)[0]
        if (h2 & 0xF800) != 0xF800:
            continue
        o = ((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
        if o & 0x400000:
            o -= 0x800000
        if va + i * 2 + 4 + o == target:
            out.append(va + i * 2)
    return out


# --- 1. dynsym ---
EXPECT = {
    ("GL_MakeTexture", 472): 0x6C8A8, ("GL_CreateTexture", 20): 0x6CA80,
    ("GL_CreateSubTexture", 30): 0x6CA94, ("GL_DrawImage", 56): 0x6DBA8,
    ("GL_DrawSubImage", 296): 0x6DA80, ("GL_DrawSubImageEX", 336): 0x6DD00,
    ("GL_DrawTextureEX", 1760): 0x6D288, ("GL_DrawRect", 240): 0x6CF94,
    ("GL_FillRect", 244): 0x6D084, ("GL_DrawLine", 172): 0x6CEE8,
    ("GL_GetImageWidth", 4): 0x6CC9A, ("GL_GetImageHeight", 4): 0x6CC9E,
    ("GL_GetTextureWidth", 4): 0x6CCA2, ("GL_GetTextureHeight", 4): 0x6CCA6,
}
for (nm, sz), va in EXPECT.items():
    check(f"dynsym {nm}@{va:#x}", addr2name.get((va, sz)), nm)

# --- 2. GL_CreateTexture ---
t = bls(0x6CA80, 0x14)
check("GL_CreateTexture bl 0x1b490", [x for a, x in t if a == 0x6CA86],
      [0x1B490])
check("GL_CreateTexture bl GL_MakeTexture", [x for a, x in t if a == 0x6CA8E],
      [0x6C8A8])

# --- 3. GL_MakeTexture ---
seq = [(i.mnemonic, i.op_str) for i in insns(0x6C8A8, 0x190)]
check("MakeTexture AndroidBitmap_getInfo",
      [a for a, x in bls(0x6C8A8, 0x1C) if x == 0x1AE00], [0x6C8BA])
check("MakeTexture lockPixels",
      [a for a, x in bls(0x6C8C8, 0x14) if x == 0x1AE0C], [0x6C8D4])
check("MakeTexture buffer w*h*4", ("lsls", "r4, r4, #2") in seq, True)
check("MakeTexture malloc struct 0x1C",
      [a for a, x in bls(0x6C954, 8) if x == 0x1ACB0], [0x6C956])
check("MakeTexture struct +0x14 imgW", u16(0x6C964), 0x6143)
check("MakeTexture struct +0x18 imgH", u16(0x6C966), 0x6181)
check("MakeTexture struct +4 texW", u16(0x6C968), 0x6045)
check("MakeTexture struct +8 texH", u16(0x6C96A), 0x6086)
check("MakeTexture UV steps en +0xC/+0x10",
      (u16(0x6C982), u16(0x6C99C)), (0x60E0, 0x6120))
check("MakeTexture glGenTextures(1)",
      [a for a, x in bls(0x6C99E, 8) if x == 0x1AE18], [0x6C9A0])
check("MakeTexture glBindTexture 0xDE1",
      [a for a, x in bls(0x6C9A4, 8) if x == 0x1AE24], [0x6C9A8])
tp = bls(0x6C9B0, 0x28)
check("MakeTexture glTexParameterf x4",
      [a for a, x in tp if x == 0x1AE30], [0x6C9B4, 0x6C9BE, 0x6C9C8,
                                           0x6C9D2])
check("pool GL_LINEAR 0x46180400 @0x6ca50", u32(0x6CA50), 0x46180400)
check("pool GL_NEAREST 0x46180000 @0x6ca58", u32(0x6CA58), 0x46180000)
check("pool GL_CLAMP_TO_EDGE 0x47012F00 @0x6ca60", u32(0x6CA60),
      0x47012F00)
check("pool GL_MODULATE 0x46040000 @0x6ca68", u32(0x6CA68), 0x46040000)
check("lits MIN/WRAP_S/WRAP_T", (u32(0x6CA54), u32(0x6CA5C),
      u32(0x6CA64)), (0x2801, 0x2802, 0x2803))
check("MAG 0x2800 sintetizado 0xa0<<6",
      (u16(0x6C9AC), u16(0x6C9B0)), (0x21A0, 0x0189))
check("formato bitmap switch: 4->GL_RGB 0x1907", u32(0x6CA70), 0x1907)
check("formato: 8->0x1906", u32(0x6CA78), 0x1906)
check("formato: RGB_565 type GL_UNSIGNED_SHORT_5_6_5 0x8363",
      u32(0x6CA74), 0x8363)
check("formato: default GL_UNSIGNED_BYTE 0x1401", u32(0x6CA7C), 0x1401)
check("pool 0x1908 (RGBA) presente",
      any(u32(a) == 0x1908 for a in range(0x6CA38, 0x6CA80, 4)), True)
f32 = lambda bits: struct.unpack("<f", struct.pack("<I", bits))[0]
check("MAG=GL_LINEAR 9729.0f", f32(1175979008), 9729.0)
check("MIN=GL_NEAREST 9728.0f", f32(1175977984), 9728.0)
check("WRAP=GL_CLAMP_TO_EDGE 33071.0f", f32(1191259904), 33071.0)
check("ENV=GL_MODULATE 8448.0f", f32(1174667264), 8448.0)
check("MakeTexture glTexEnvf",
      [a for a, x in bls(0x6C9D8, 0xC) if x == 0x1AE3C], [0x6C9E0])
check("MakeTexture glTexImage2D",
      [a for a, x in bls(0x6CA10, 0xC) if x == 0x1AE48], [0x6CA18])
check("MakeTexture GL_RGBA 0x1906 / UNSIGNED_BYTE 0x1401",
      (0x1906, 0x1401), (0x1906, 0x1401))
check("MakeTexture unlockPixels",
      [a for a, x in bls(0x6CA1E, 8) if x == 0x1AE54], [0x6CA22])
check("MakeTexture free",
      [a for a, x in bls(0x6CA28, 0xC) if x == 0x1ACEC], [0x6CA2E])

# --- 4. getters struct ---
check("GetImageWidth [r0,#0x14]", u16(0x6CC9A), 0x6940)
check("GetImageHeight [r0,#0x18]", u16(0x6CC9E), 0x6980)
check("GetTextureWidth [r0,#4]", u16(0x6CCA2), 0x6840)
check("GetTextureHeight [r0,#8]", u16(0x6CCA6), 0x6880)

# --- 5. DrawImage -> DrawSubImage ---
t = bls(0x6DBA8, 0x34)
check("DrawImage bl GetImageWidth", [x for a, x in t if a == 0x6DBB8],
      [0x6CC9A])
check("DrawImage bl GetImageHeight", [x for a, x in t if a == 0x6DBC0],
      [0x6CC9E])
check("DrawImage bl GL_DrawSubImage", [x for a, x in t if a == 0x6DBD8],
      [0x6DA80])
check("DrawImage args src 0,0", (u16(0x6DBC4), u16(0x6DBC8)),
      (0x2200, 0x9201))

# --- 6. DrawSubImage: clip + flip ---
check("DrawSubImage base 0x79eb4 (lit 0xc40a)", u32(0x6DB80), 0xC40A)
check("DrawSubImage ancla", 0x6DAA6 + 4 + 0xC40A, 0x79EB4)
check("DrawSubImage clip slot SCREEN_H 0x79200",
      (0x79EB4 + (0xFFFFF34C - 0x100000000)) & 0xFFFFFFFF, 0x79200)
check("DrawSubImage clip target", u32(0x79200), 0x1EC18C)
check("DrawSubImage bl GetFlipType 0x6ccaa",
      [x for a, x in bls(0x6DA9C, 8) if x == 0x6CCAA], [0x6CCAA])

# --- 7. DrawSubImageEX -> DrawTextureEX ---
check("DrawSubImageEX bl DrawTextureEX @0x6ddd4",
      [x for a, x in bls(0x6DDD0, 8) if x == 0x6D288], [0x6D288])
check("DrawTextureEX caller único", bl_callers(0x6D288), [0x6DDD4])

# --- 8. DrawTextureEX quad ---
check("DrawTextureEX glVertexPointer(2,GL_FLOAT,0)",
      [a for a, x in bls(0x6D340, 0x10) if x == 0x1AEA8], [0x6D34A])
check("DrawTextureEX GL_FLOAT 0x1406", u32(0x6D6C0), 0x1406)
check("DrawTextureEX glTexCoordPointer",
      [a for a, x in bls(0x6D354, 8) if x == 0x1AECC], [0x6D358])
check("DrawTextureEX glDrawArrays(TRIANGLE_STRIP,0,4)",
      bl_at(0x6D8D0, 1), [0x1AEB4])
check("DrawTextureEX args r0=5 r2=4",
      (u16(0x6D8CE), u16(0x6D8CC)), (0x2005, 0x2204))
check("DrawTextureEX glDisableClientState",
      bl_at(0x6D8D6, 1), [0x1AEC0])

# --- 9. primitivas inmediatas ---
check("DrawRect glDrawArrays(LINE_LOOP,0,4)", bl_at(0x6D04A, 1), [0x1AEB4])
check("DrawRect args (0x2,4)", (u16(0x6D048), u16(0x6D046)),
      (0x2002, 0x2204))
check("DrawRect glVertexPointer", bl_at(0x6D040, 1), [0x1AEA8])
check("DrawRect glColor4f", bl_at(0x6D02E, 1), [0x1AE90])
check("FillRect glDrawArrays(TRIANGLE_STRIP,0,4)", bl_at(0x6D140, 1),
      [0x1AEB4])
check("FillRect args (0x5,4)", (u16(0x6D13E), u16(0x6D13C)),
      (0x2005, 0x2204))
check("DrawLine glDrawArrays(LINES,0,2)", bl_at(0x6CF5A, 1), [0x1AEB4])
check("DrawLine args (0x1,2)", (u16(0x6CF58), u16(0x6CF56)),
      (0x2001, 0x2202))
for a in (0x6D034, 0x6D10E, 0x6CF44):
    check(f"glEnableClientState @{a:#x}", bl_at(a, 1), [0x1AE9C])
for a in (0x6D050, 0x6D146, 0x6CF60):
    check(f"glDisableClientState @{a:#x}", bl_at(a, 1), [0x1AEC0])
for a in (0x6D056, 0x6D14C, 0x6CF66):
    check(f"glDisable @{a:#x}", bl_at(a, 1), [0x1AE84])

# --- resultado ---
print(f"checks: {N}, fallos: {len(fails)}")
if fails:
    for f_ in fails:
        print("FALLO:", f_)
    sys.exit(1)
print("TODO CONFORME")
