#!/usr/bin/env python3
"""Golden de drawImageNumber @0x6084c (0x7084c, 320 B).

El espejo replica el asm insn a insn (trazado u-BM5.67):
  - contador de digitos 0x6bc90: r5 = (num | (num-1)) >> 31 (1 si num <= 0),
    do-while con r3 = r4 + r5; r4++; si num > 0 num = num/10 (__divsi3);
  - estilos via jt uqi @0x60888 (bytes 05 29 29 0b 29 11 17 1d 23; salto =
    tabla + 2*byte): 0 -> tbl_a[15] w8 h9; 3 -> tbl_b[1] w14 h17;
    5 -> tbl_b[12] w4 h7; 6 -> tbl_b[2] w21 h20; 7 -> tbl_b[11] w5 h7;
    8 -> tbl_b[10] w6 h7; 1/2/4 y >8 -> default (w=h=0, handle 0);
  - spc = spacing + spacing*scale/10 y dwe = w + w*scale/10 (__divsi3,
    truncado C); total = count*(dwe+spc) - spc;
  - GRP_SetAlign @0x7ccaa (tabla 1:1) y x += total @0x6091a;
  - por digito i (unidades primero, digito = idivmod con signo 0x6ea94):
    GRP_SetAlpha(alpha) @0x69230, GRP_SetScale(scale) @0x69240, acc += dwe +
    (i==0 ? 0 : spc), GRP_DrawSubImageEX @0x69668 (x-acc, y, w, h, img,
    digit*w, 0, 0, a4, a5). El wrapper 0x69668 con handle 0 no dibuja:
    GRP_SetScale(0) + GRP_SetAlpha(0xff) @0x69676-84.
  - GL_DrawSubImageEX @0x6dd00: dw = (int)(w*factor), factor = n*0.1f+1.0f
    (f32); muestreo con clamp de borde y mezcla a = s[3]*g_alpha/255;
    reset final g_alpha=0xff y factor 1.0 @0x7dd5x (replicado del port).
"""
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/killnum_golden_bin"

STRIDE = 210
W, H = 220, 90


def build():
    subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "killnum_golden.c"),
         os.path.join(SRC, "kill.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "raster.c"), "-lm", "-o", BIN],
        check=True)


def f32(x):
    return struct.unpack("f", struct.pack("f", x))[0]


def factor(n):
    return f32(f32(f32(n) * f32(0.1)) + 1.0)


def c_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def c_mod(a, b):
    return a - c_div(a, b) * b


def set_align(x, y, w, h, align):
    if align - 1 >= 8 or align < 1:
        return x, y
    if align in (1, 4, 5, 7):
        x -= w >> 1
    if align in (2, 8):
        x -= w
    if align in (4, 5, 3):
        y -= h >> 1
    if align in (6, 7, 8):
        y -= h
    return x, y


def clampi(v, lo, hi):
    return lo if v < lo else (hi if v > hi else v)


def atlas_new(cw, h):
    img = bytearray(STRIDE * 20 * 4)
    for d in range(10):
        for v in range(h):
            for u in range(cw):
                o = (v * STRIDE + d * cw + u) * 4
                a = 0 if (u + v + d) % 16 == 0 else 128 + (u * 3 + v) % 64
                img[o] = (d * 25 + u * 7 + v * 3) % 256
                img[o + 1] = (d * 11 + v * 5) % 256
                img[o + 2] = (u * 13) % 256
                img[o + 3] = a
    return bytes(img)


def num_digits(num):
    r5 = 1 if num <= 0 else 0
    r4 = 0
    r3 = 0
    while True:
        r3 = r4 + r5
        r4 += 1
        if num > 0:
            num = c_div(num, 10)
        if not num > 0:
            return r3


STYLES = {0: ("a", 0x3C >> 2, 8, 9), 3: ("b", 4 >> 2, 14, 17),
          5: ("b", 0x30 >> 2, 4, 7), 6: ("b", 8 >> 2, 21, 20),
          7: ("b", 0x2C >> 2, 5, 7), 8: ("b", 0x28 >> 2, 6, 7)}


class Mirror:
    def __init__(self):
        self.px = {}
        self.g_alpha = 255
        self.g_scale = 1.0

    def blit_one(self, s, xx, yy):
        a = (s[3] * self.g_alpha) // 255
        if a <= 0:
            return
        if xx < 0 or yy < 0 or xx >= W or yy >= H:
            return
        dst = self.px.get((xx, yy), (0, 0, 0))
        if a >= 255:
            self.px[(xx, yy)] = (s[0], s[1], s[2])
        else:
            self.px[(xx, yy)] = ((s[0] * a + dst[0] * (255 - a)) // 255,
                                 (s[1] * a + dst[1] * (255 - a)) // 255,
                                 (s[2] * a + dst[2] * (255 - a)) // 255)

    def draw_subimage_ex(self, img, iw, ih, x, y, w, h, sx, sy, align):
        if not img or w <= 0 or h <= 0:
            return
        dw = int(f32(w * self.g_scale))
        dh = int(f32(h * self.g_scale))
        x, y = set_align(x, y, dw, dh, align)
        for j in range(max(y, 0), min(y + dh, H)):
            v = clampi(sy + c_div((j - y) * h, dh), 0, ih - 1)
            for i in range(max(x, 0), min(x + dw, W)):
                u = clampi(sx + c_div((i - x) * w, dw), 0, iw - 1)
                o = (v * STRIDE + u) * 4
                self.blit_one(img[o:o + 4], i, j)
        self.g_alpha = 0xFF
        self.g_scale = 1.0

    def draw_image_number(self, tbl_a, tbl_b, num, x, y, a3, a4, a5,
                          style, spacing, scale, alpha):
        if style in STYLES:
            which, idx, w, h = STYLES[style]
            img = tbl_a[idx] if which == "a" else tbl_b[idx]
        else:
            img = None
            w = h = 0
        count = num_digits(num)
        spc = spacing + c_div(spacing * scale, 10)
        dwe = w + c_div(w * scale, 10)
        total = count * (dwe + spc) - spc
        x, y = set_align(x, y, total, h, a3)
        x += total
        acc = 0
        for i in range(count):
            self.g_alpha = alpha
            self.g_scale = factor(scale)
            acc += dwe + (0 if i == 0 else spc)
            dx = x - acc
            digit = c_mod(num, 10)
            if img:
                self.draw_subimage_ex(img, a4, a5 & 0xFF, dx, y, w, h,
                                      digit * w, 0, 0)
            else:
                self.g_scale = factor(0)
                self.g_alpha = 0xFF
            num = c_div(num, 10)

    def dump(self):
        out = ["C %d %d" % (W, H)]
        for j in range(H):
            for i in range(W):
                if (i, j) in self.px:
                    r, g, b = self.px[(i, j)]
                    out.append("P %d %d %d %d %d" % (i, j, r, g, b))
        out.append("END")
        return out


SCENARIOS = [
    (123, 100, 30, 2, 9, 0, 0, 0, 255),
    (456, 150, 40, 0, 20, 6, 0, 0, 255),
    (7, 60, 10, 1, 17, 3, 0, 0, 255),
    (0, 50, 50, 2, 7, 5, 0, 0, 255),
    (999, 90, 30, 8, 7, 8, 0, 0, 255),
    (12, 70, 20, 2, 7, 7, 0, 0, 255),
    (5, 40, 15, 2, 0, 1, 0, 0, 255),
    (5, 40, 15, 2, 0, 4, 0, 0, 255),
    (-4, 40, 15, 2, 9, 0, 0, 0, 255),
    (1234, 20, 8, 1, 20, 6, 3, 2, 255),
    (86, 200, 60, 8, 9, 0, 0, 3, 200),
    (50, -10, -5, 2, 9, 0, 0, 0, 255),
    (1000000, 10, 5, 0, 9, 0, 0, 0, 255),
    (2, 100, 30, 2, 9, 0, 2, 1, 255),
    (60, 110, 45, 1, 20, 6, 5, 3, 128),
    (456, 150, 40, 0, 20, 6, 0, 0, 255),
]


def main():
    build()
    tbl_a = [None] * 16
    tbl_b = [None] * 16
    atl = {0: atlas_new(8, 9), 3: atlas_new(14, 17), 6: atlas_new(21, 20),
           5: atlas_new(4, 7), 7: atlas_new(5, 7), 8: atlas_new(6, 7)}
    tbl_a[0x3C >> 2] = atl[0]
    tbl_b[4 >> 2] = atl[3]
    tbl_b[8 >> 2] = atl[6]
    tbl_b[0x30 >> 2] = atl[5]
    tbl_b[0x2C >> 2] = atl[7]
    tbl_b[0x28 >> 2] = atl[8]

    cmds = []
    exp = []
    m = Mirror()
    for sc in SCENARIOS:
        num, x, y, a3, a5, style, spacing, scale, alpha = sc
        a4 = 210
        cmds.append("draw %d %d %d %d %d %d %d %d %d %d" %
                    (num, x, y, a3, a4, a5, style, spacing, scale, alpha))
        cmds.append("dump")
        m.draw_image_number(tbl_a, tbl_b, num, x, y, a3, a4, a5, style,
                            spacing, scale, alpha)
        exp.append(m.dump())

    r = subprocess.run([BIN], input="\n".join(cmds) + "\n",
                       capture_output=True, text=True, check=True)
    lines = r.stdout.split("\n")
    checks = 0
    pos = 0
    for want in exp:
        n = len(want)
        got = lines[pos:pos + n]
        checks += 1
        if got != want:
            for k, (a, b) in enumerate(zip(got, want)):
                if a != b:
                    raise SystemExit(
                        "FALLO escenario %d linea %d: port %r vs espejo %r" %
                        (checks, k, a, b))
            raise SystemExit("FALLO escenario %d: %d vs %d lineas" %
                             (checks, len(got), n))
        pos += n
    print("OK %d/%d escenarios" % (checks, checks))


if __name__ == "__main__":
    main()
