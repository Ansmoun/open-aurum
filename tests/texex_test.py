#!/usr/bin/env python3
"""Golden de texex.c (GL_DrawTextureEX @0x6d288, ELF).

Dos capas:
  1. ELF: re-decodifica el binario y compara las tablas/literales/slots
     que el port imita (switch1 u16 x8 @0x6d36c, flip u8 x8 @0x6d778,
     lits 90/180/270/-1.0 @0x6d93c..48, GL_SRC_ALPHA @0x6d934, slots
     m_f* GOT 0x79e68/6c/70/74, pools COMBINE 0x77a7c/0x77a8c, primario
     @0x6d710/14/18, dynsym nombre+size, caller unico 0x6ddd4).
  2. Espejo Python INDEPENDIENTE de texex.c: mismo pipeline (quad
     centrado dx=w*escala*0.5, UVs §36.8.6, transform por flip §36.8.5,
     blend por argA §36.8.1) sobre las mismas imagenes sinteticas;
     compara el canvas completo.
Compila tests/texex_golden.c + port/src/texex.c + port/src/raster.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/texex_golden_bin"
SO = os.path.join(ROOT, "extracted", "lib", "armeabi",
                  "libGameNDKLIB.so")

fails = []
oks = 0


def check(name, got, want):
    global oks
    if got == want:
        oks += 1
    else:
        fails.append("%s: got %r want %r" % (name, got, want))


# ---------- capa 1: ELF ----------
# vaddr->file offset via PT_LOAD (.got/.data tienen off = addr - 0x1000)
e = open(SO, "rb").read()
e_phoff, = struct.unpack_from("<I", e, 0x1C)
_pesz, _pnum = struct.unpack_from("<HH", e, 0x2A)
SEGS = []
for _i in range(_pnum):
    _o = e_phoff + _i * _pesz
    p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from(
        "<6I", e, _o)
    if p_type == 1:
        SEGS.append((p_vaddr, p_offset, p_filesz))


def off(v):
    for va, fo, fsz in SEGS:
        if va <= v < va + fsz:
            return fo + (v - va)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % v)


e_shoff, = struct.unpack_from("<I", e, 0x20)
esz, shn, shx = struct.unpack_from("<HHH", e, 0x2E)
secs = [struct.unpack_from("<10I", e, e_shoff + i * esz)
        for i in range(shn)]
sh = secs[shx]


def secname(n):
    s = e[sh[4] + n:]
    return s[:s.index(b"\0")].decode()


DS = [s for s in secs if secname(s[0]) == ".dynstr"][0]
DY = [s for s in secs if secname(s[0]) == ".dynsym"][0]


def word(v):
    return struct.unpack_from("<I", e, off(v))[0]


def half(v):
    return struct.unpack_from("<H", e, off(v))[0]


def slot(v):
    """Valor final de un slot GOT: addend de la reloc R_ARM_RELATIVE
    que lo cubre (word en el archivo via mapeo PT_LOAD)."""
    return word(v)


dyn = {}
for i in range(DY[5] // 16):
    so = DY[4] + i * 16
    n, v, sz, info = struct.unpack_from("<IIIB", e, so)
    if info & 0xF == 2 and v:
        s = e[DS[4] + n:]
        dyn[v & ~1] = (s[:s.index(b"\0")].decode(), sz)

check("dynsym GL_DrawTextureEX", dyn.get(0x6D288),
      ("GL_DrawTextureEX", 1760))

t1 = [half(0x6D36C + 2 * i) for i in range(8)]
check("tabla switch1", t1,
      [0x01F6, 0x0199, 0x0008, 0x0077, 0x0199, 0x0199, 0x01F2, 0x01F2])
check("destinos switch1", [hex(0x6D36C + 2 * v) for v in t1],
      ["0x6d758", "0x6d69e", "0x6d37c", "0x6d45a",
       "0x6d69e", "0x6d69e", "0x6d750", "0x6d750"])
t2 = list(e[0x6D778:0x6D780])
check("tabla flip", t2, [0x04, 0x13, 0x22, 0x31, 0x44, 0x58, 0x6E, 0x8B])
check("destinos flip", [hex(0x6D778 + 2 * b) for b in t2],
      ["0x6d780", "0x6d79e", "0x6d7bc", "0x6d7da",
       "0x6d800", "0x6d828", "0x6d854", "0x6d88e"])
check("lit 90.0", hex(word(0x6D93C)), "0x42b40000")
check("lit 180.0", hex(word(0x6D940)), "0x43340000")
check("lit 270.0", hex(word(0x6D944)), "0x43870000")
check("lit -1.0", hex(word(0x6D948)), "0xbf800000")
check("lit GL_SRC_ALPHA", hex(word(0x6D934)), "0x302")
check("GOT 0x79e68 -> m_fRed", hex(slot(0x79E68)), "0x1ec1b8")
check("GOT 0x79e6c -> m_fGreen", hex(slot(0x79E6C)), "0x1ec1b4")
check("GOT 0x79e70 -> m_fBlue", hex(slot(0x79E70)), "0x1ec1b0")
check("GOT 0x79e74 -> m_fAlpha", hex(slot(0x79E74)), "0x1ec1bc")
check("pool COMBINE A", [hex(word(0x77A7C + 4 * i)) for i in range(4)],
      ["0x3f800000", "0x3f800000", "0x3f800000", "0x3f000000"])
check("pool COMBINE B", [hex(word(0x77A8C + 4 * i)) for i in range(4)],
      ["0x3f99999a", "0x3f800000", "0x3f4ccccd", "0x3f800000"])
check("primario r", hex(word(0x6D710)), "0x3f256042")
check("primario g", hex(word(0x6D714)), "0x3f4b4396")
check("primario b", hex(word(0x6D718)), "0x3f0e978d")

# caller único: bl 0x6d288 desde GL_DrawSubImageEX 0x6dd00 @0x6ddd4
def bl_target(addr):
    hi, lo = struct.unpack_from("<HH", e, addr)
    S = (hi >> 10) & 1
    imm10 = hi & 0x3FF
    J1 = (lo >> 13) & 1
    J2 = (lo >> 11) & 1
    imm11 = lo & 0x7FF
    I1 = (~(J1 ^ S)) & 1
    I2 = (~(J2 ^ S)) & 1
    x = (S << 24) | (I1 << 23) | (I2 << 22) | (imm10 << 12) | (imm11 << 1)
    if x & (1 << 24):
        x -= 1 << 25
    return (addr + 4 + x) & 0xFFFFFFFF


check("caller bl @0x6ddd4 -> 0x6d288", hex(bl_target(0x6DDD4)), "0x6d288")

# ---------- capa 2: driver C + espejo ----------
r = subprocess.run(["cc", "-O1", "-std=c99", "-I", SRC,
                    "-o", BIN,
                    os.path.join(TESTS, "texex_golden.c"),
                    os.path.join(SRC, "texex.c"),
                    os.path.join(SRC, "raster.c")],
                   capture_output=True, text=True)
if r.returncode != 0:
    print("compilacion fallo:\n" + r.stderr)
    sys.exit(1)
check("cc warnings", r.stderr.strip(), "")


def f32(v):
    return struct.unpack("<f", struct.pack("<f", v))[0]


def f32b(bits):
    return struct.unpack("<f", struct.pack("<I", bits))[0]


def clamp01(v):
    return 0.0 if v < 0.0 else (1.0 if v > 1.0 else v)


def mirror_canvas(cmds, W, H):
    """Espejo independiente del pipeline (§33/§36.8)."""
    st = {"r": 1.0, "g": 1.0, "b": 1.0, "a": 1.0, "flip": 0, "pend": 0}
    cv = [[[0, 0, 0, 0] for _ in range(W)] for _ in range(H)]
    img = None
    iw = ih = 0

    def clamp255(v):
        return 0 if v < 0 else (255 if v > 255 else int(v))

    for ln in cmds:
        p = ln.split()
        if p[0] == "color":
            st["r"], st["g"], st["b"], st["a"] = (
                f32(int(p[1]) / 255.0), f32(int(p[2]) / 255.0),
                f32(int(p[3]) / 255.0), f32(int(p[4]) / 255.0))
        elif p[0] == "flip":
            st["flip"] = int(p[1])
        elif p[0] == "fill":
            for j in range(H):
                for i in range(W):
                    cv[j][i] = [int(p[1]), int(p[2]), int(p[3]), int(p[4])]
        elif p[0] == "img":
            iw, ih, seed = int(p[1]), int(p[2]), int(p[3])
            img = [[[(i * 37 + seed * 11) & 0xff,
                     (j * 53 + seed * 29) & 0xff,
                     (i * 13 + j * 7 + seed * 3) & 0xff,
                     ((i + j + seed) % 5) * 63]
                    for i in range(iw)] for j in range(ih)]
        elif p[0] == "draw":
            x, y, w, h, sa, sb = (int(v) for v in p[1:7])
            escala = f32(float(p[7]))
            argA = int(p[8])
            dx = f32(f32(w * escala) * 0.5)
            dy = f32(f32(h * escala) * 0.5)
            if dx <= 0 or dy <= 0:
                continue
            flip = st["flip"]
            if flip in (3, 5, 6, 7):
                tx = f32(x + dy)
                ty = f32(f32(y + dy) - dx)
            else:
                tx = f32(x + dx)
                ty = f32(y + dy)

            def fwd(lx, ly):
                if flip == 1:
                    return -lx, ly
                if flip == 2:
                    return lx, -ly
                if flip == 3:
                    return ly, -lx
                if flip == 4:
                    return -lx, -ly
                if flip == 5:
                    return -ly, lx
                if flip == 6:
                    return ly, lx
                if flip == 7:
                    return -ly, -lx
                return lx, ly

            corners = [fwd(-dx, -dy), fwd(dx, -dy),
                       fwd(-dx, dy), fwd(dx, dy)]
            xs = [f32(c[0] + tx) for c in corners]
            ys = [f32(c[1] + ty) for c in corners]
            for j in range(max(0, int(min(ys))),
                           min(H, int(max(ys)) + 1)):
                for i in range(max(0, int(min(xs))),
                               min(W, int(max(xs)) + 1)):
                    X = f32(i - tx)
                    Y = f32(j - ty)
                    if flip == 0:
                        lx, ly = X, Y
                    elif flip == 1:
                        lx, ly = -X, Y
                    elif flip == 2:
                        lx, ly = X, -Y
                    elif flip == 3:
                        lx, ly = -Y, X
                    elif flip == 4:
                        lx, ly = -X, -Y
                    elif flip == 5:
                        lx, ly = Y, -X
                    elif flip == 6:
                        lx, ly = Y, X
                    else:
                        lx, ly = -Y, -X
                    if lx < -dx or lx > dx or ly < -dy or ly > dy:
                        continue
                    col = sa + int((lx + dx) / (2.0 * dx) * w)
                    row = sb + int((ly + dy) / (2.0 * dy) * h)
                    col = max(sa, min(sa + w - 1, col))
                    row = max(sb, min(sb + h - 1, row))
                    src = img[row][col]
                    d = cv[j][i]
                    if argA in (2, 3):
                        prim = (f32b(0x3F256042), f32b(0x3F4B4396),
                                f32b(0x3F0E978D), 0.5)
                        t = [src[k] / 255.0 for k in range(3)]
                        p0 = [t[k] * 0.5 + 0.5 for k in range(3)]
                        dd = sum((p0[k] - 0.5) * (prim[k] - 0.5)
                                 for k in range(3))
                        dd = clamp01(4.0 * dd)
                        if argA == 2:
                            s_r = s_g = s_b = int(clamp01(dd) * 255.0 + 0.5)
                            s_a = src[3]
                        else:
                            env_b = (1.2, 1.0, 0.8)
                            s_r = int(clamp01(env_b[0] * dd) * 255.0 + 0.5)
                            s_g = int(clamp01(env_b[1] * dd) * 255.0 + 0.5)
                            s_b = int(clamp01(env_b[2] * dd) * 255.0 + 0.5)
                            s_a = src[3]
                        d[0] = clamp255((s_r * s_a + d[0] * (255 - s_a)) // 255)
                        d[1] = clamp255((s_g * s_a + d[1] * (255 - s_a)) // 255)
                        d[2] = clamp255((s_b * s_a + d[2] * (255 - s_a)) // 255)
                        d[3] = clamp255(s_a + d[3] * (255 - s_a) // 255)
                    elif argA in (6, 7):
                        mr = mg = mb = 1.0
                        ma = st["a"]
                        k = (src[3] / 255.0) * ma
                        d[0] = clamp255(int(d[0] + src[0] * mr * k + 0.5))
                        d[1] = clamp255(int(d[1] + src[1] * mg * k + 0.5))
                        d[2] = clamp255(int(d[2] + src[2] * mb * k + 0.5))
                        d[3] = clamp255(int(d[3] + src[3] * k + 0.5))
                    else:
                        if argA in (1, 4, 5):
                            mr, mg, mb, ma = st["r"], st["g"], st["b"], st["a"]
                        else:
                            mr = mg = mb = 1.0
                            ma = st["a"]
                        s_a = clamp255(int(src[3] * ma + 0.5))
                        s_r = clamp255(int(src[0] * mr + 0.5))
                        s_g = clamp255(int(src[1] * mg + 0.5))
                        s_b = clamp255(int(src[2] * mb + 0.5))
                        d[0] = clamp255((s_r * s_a + d[0] * (255 - s_a)) // 255)
                        d[1] = clamp255((s_g * s_a + d[1] * (255 - s_a)) // 255)
                        d[2] = clamp255((s_b * s_a + d[2] * (255 - s_a)) // 255)
                        d[3] = clamp255(s_a + d[3] * (255 - s_a) // 255)
    return cv


def run(cmds):
    r = subprocess.run([BIN], input="\n".join(cmds) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError("driver fallo: " + r.stderr)
    return r.stdout.strip().splitlines()


CASES = []
for mode in (0, 1, 4, 5, 6, 7, 8, 2, 3):
    CASES.append((mode, 0))
for fl in range(8):
    CASES.append((7, fl))
for fl in (3, 5, 6, 7):
    CASES.append((0, fl))

for mode, flip in CASES:
    W, H = 24, 20
    cmds = ["canvas %d %d" % (W, H)]
    if mode in (6, 7):
        cmds.append("fill 10 20 30 255")
    if mode in (2, 3):
        cmds.append("fill 30 40 50 255")
    cmds += ["img 8 8 2",
             "color 200 120 60 220",
             "flip %d" % flip,
             "draw 4 3 8 6 0 0 1.0 %d" % mode,
             "dump", "pend"]
    out = run(cmds)
    mv = mirror_canvas(cmds[:-2], W, H)
    got = {}
    for ln in out:
        p = ln.split()
        if p[0] == "PX":
            got[(int(p[1]), int(p[2]))] = tuple(int(v) for v in p[3:7])
        elif p[0] == "PD":
            pend = int(p[1])
    want = {}
    for j in range(H):
        for i in range(W):
            want[(i, j)] = tuple(mv[j][i])
    ok = got == want
    oks += 1 if ok else 0
    if not ok:
        diff = [(k, got.get(k), want[k]) for k in want
                if got.get(k) != want[k]][:5]
        fails.append("caso argA=%d flip=%d: %d px difieren, ej. %s"
                     % (mode, flip, sum(1 for k in want
                                        if got.get(k) != want[k]), diff))
    if mode in (2, 3):
        check("pend argA=%d" % mode, pend, 0)
    elif mode in (0, 1, 4, 5, 6, 7, 8):
        check("pend argA=%d" % mode, pend, 0)

print("texex golden: %d/%d OK" % (oks, oks + len(fails)))
for f in fails:
    print("  FALLA:", f)
sys.exit(1 if fails else 0)
