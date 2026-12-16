#!/usr/bin/env python3
"""Golden de grp.c: GRP_FillBox @0x69370 y GRP_DrawBox @0x69468 (ELF).

El espejo se calcula desde el ASM (capstone, direcciones ELF reales del
binario), NO desde el C del port:
- GL_FillRect 0x6d084 = mezcla "over" con el color/alpha de estado GL.
- GRP_SetAlign 0x7ccaa: tabla de offsets.
- GRP_FillBox 0x69370: jt uqi 0x6e990; mode 0 = fill entero (bl 0x6d084
  @0x6945a); mode 1 = helper 0x68f9e; mode 2 = helper 0x6906c; mode 3 =
  inline @0x693f0..0x6945a (7 fills); >3 = sin dibujo (bhi @0x693ba);
  cierre GRP_SetAlpha(0xff) @0x6945e siempre.
- GRP_DrawBox 0x69468: jt uqi; mode 0 = GL_DrawRect 0x6cf94 (contorno
  software de 4 franjas, esquinas compartidas); mode 1 = helper 0x68f50;
  mode 2 = helper 0x68fd6; mode 3 = helper 0x690c8; >3 = sin dibujo (bhi
  @0x694b2); cierre GRP_SetAlpha(0xff) @0x694e0 siempre.

Compila tests/grpbox_golden.c + port/src/grp.c + port/src/raster.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/grpbox_golden_bin"

sys.path.insert(0, TESTS)

W, H = 48, 32


def set_align(x, y, w, h, align):
    """GRP_SetAlign @0x7ccaa (tabla 1:1 del binario)."""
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


def over(dst, src, a):
    """fill_rect_alpha: cada termino se trunca por separado (division C)."""
    r = ((src >> 16) & 0xFF) * a // 255 + dst[0] * (255 - a) // 255
    g = ((src >> 8) & 0xFF) * a // 255 + dst[1] * (255 - a) // 255
    b = (src & 0xFF) * a // 255 + dst[2] * (255 - a) // 255
    return (r, g, b, 0xFF)


class Mirror:
    """Canvas RGBA + grp_fill_box/grp_draw_box desde el ASM."""

    def __init__(self):
        self.px = {}
        self.color = 0
        self.alpha = 255

    def fill_rect(self, x, y, w, h):
        if w <= 0 or h <= 0:
            return
        for j in range(h):
            for i in range(w):
                xx, yy = x + i, y + j
                if xx < 0 or yy < 0 or xx >= W or yy >= H:
                    continue
                self.px[(xx, yy)] = over(self.px.get((xx, yy), (0, 0, 0, 0)),
                                         self.color, self.alpha)

    def fill_box(self, x, y, w, h, align, mode):
        x, y = set_align(x, y, w, h, align)
        if mode == 0:
            self.fill_rect(x, y, w, h)
        elif mode == 1:      # helper 0x68f9e
            self.fill_rect(x + 1, y, w - 2, 1)
            self.fill_rect(x, y + 1, w, h - 2)
            self.fill_rect(x + 1, y + h - 1, w - 2, 1)
        elif mode == 2:      # helper 0x6906c
            self.fill_rect(x + 2, y, w - 4, 1)
            self.fill_rect(x + 1, y + 1, w - 2, 1)
            self.fill_rect(x, y + 2, w, h - 4)
            self.fill_rect(x + 1, y + h - 2, w - 2, 1)
            self.fill_rect(x + 2, y + h - 1, w - 4, 1)
        elif mode == 3:      # inline @0x693f0
            self.fill_rect(x + 3, y, w - 6, 1)
            self.fill_rect(x + 2, y + 1, w - 4, 1)
            self.fill_rect(x + 1, y + 2, w - 2, 1)
            self.fill_rect(x, y + 3, w, h - 6)
            self.fill_rect(x + 1, y + h - 3, w - 2, 1)
            self.fill_rect(x + 2, y + h - 2, w - 4, 1)
            self.fill_rect(x + 3, y + h - 1, w - 6, 1)
        self.alpha = 0xFF    # GRP_SetAlpha(0xff) @0x6945e

    def draw_box(self, x, y, w, h, align, mode):
        x, y = set_align(x, y, w, h, align)
        if mode == 0:        # GL_DrawRect 0x6cf94 (contorno software)
            self.fill_rect(x, y, w, 1)
            self.fill_rect(x, y + h - 1, w, 1)
            self.fill_rect(x, y, 1, h)
            self.fill_rect(x + w - 1, y, 1, h)
        elif mode == 1:      # helper 0x68f50
            self.fill_rect(x + 1, y, w - 2, 1)
            self.fill_rect(x + 1, y + h - 1, w - 2, 1)
            self.fill_rect(x, y + 1, 1, h - 2)
            self.fill_rect(x + w - 1, y + 1, 1, h - 2)
        elif mode == 2:      # helper 0x68fd6
            self.fill_rect(x + 2, y, w - 4, 1)
            self.fill_rect(x + 2, y + h - 1, w - 4, 1)
            self.fill_rect(x, y + 2, 1, h - 4)
            self.fill_rect(x + w - 1, y + 2, 1, h - 4)
            self.fill_rect(x + 1, y + 1, 1, 1)
            self.fill_rect(x + 1, y + h - 2, 1, 1)
            self.fill_rect(x + w - 2, y + 1, 1, 1)
            self.fill_rect(x + w - 2, y + h - 2, 1, 1)
        elif mode == 3:      # helper 0x690c8
            self.fill_rect(x + 3, y, w - 6, 1)
            self.fill_rect(x + 3, y + h - 1, w - 6, 1)
            self.fill_rect(x, y + 3, 1, h - 6)
            self.fill_rect(x + w - 1, y + 3, 1, h - 6)
            self.fill_rect(x + 1, y + 2, 1, 1)
            self.fill_rect(x + 2, y + 1, 1, 1)
            self.fill_rect(x + 1, y + h - 3, 1, 1)
            self.fill_rect(x + 2, y + h - 2, 1, 1)
            self.fill_rect(x + w - 3, y + 1, 1, 1)
            self.fill_rect(x + w - 2, y + 2, 1, 1)
            self.fill_rect(x + w - 2, y + h - 3, 1, 1)
            self.fill_rect(x + w - 3, y + h - 2, 1, 1)
        self.alpha = 0xFF    # GRP_SetAlpha(0xff) @0x694e0

    def fill_border_box(self, x, y, w, h, fill, border, align, mode):
        """GRP_FillBorderBox @0x694ea (tabla @0x69544 = [02,16,2a,3e])."""
        x, y = set_align(x, y, w, h, align)
        if mode in (0, 1):   # fill GL_FillRect(x+1,y+1,w-2,h-2)
            self.color = fill
            self.fill_rect(x + 1, y + 1, w - 2, h - 2)
            self.color = border
            if mode == 0:    # borde GL_DrawRect 0x6cf94
                self.fill_rect(x, y, w, 1)
                self.fill_rect(x, y + h - 1, w, 1)
                self.fill_rect(x, y, 1, h)
                self.fill_rect(x + w - 1, y, 1, h)
            else:            # borde helper 0x68f50
                self.fill_rect(x + 1, y, w - 2, 1)
                self.fill_rect(x + 1, y + h - 1, w - 2, 1)
                self.fill_rect(x, y + 1, 1, h - 2)
                self.fill_rect(x + w - 1, y + 1, 1, h - 2)
        elif mode == 2:      # fill 0x68f9e + borde 0x68fd6
            self.color = fill
            self.fill_rect(x + 1, y, w - 2, 1)
            self.fill_rect(x, y + 1, w, h - 2)
            self.fill_rect(x + 1, y + h - 1, w - 2, 1)
            self.color = border
            self.fill_rect(x + 2, y, w - 4, 1)
            self.fill_rect(x + 2, y + h - 1, w - 4, 1)
            self.fill_rect(x, y + 2, 1, h - 4)
            self.fill_rect(x + w - 1, y + 2, 1, h - 4)
            self.fill_rect(x + 1, y + 1, 1, 1)
            self.fill_rect(x + 1, y + h - 2, 1, 1)
            self.fill_rect(x + w - 2, y + 1, 1, 1)
            self.fill_rect(x + w - 2, y + h - 2, 1, 1)
        elif mode == 3:      # fill 0x6906c + borde 0x690c8
            self.color = fill
            self.fill_rect(x + 2, y, w - 4, 1)
            self.fill_rect(x + 1, y + 1, w - 2, 1)
            self.fill_rect(x, y + 2, w, h - 4)
            self.fill_rect(x + 1, y + h - 2, w - 2, 1)
            self.fill_rect(x + 2, y + h - 1, w - 4, 1)
            self.color = border
            self.fill_rect(x + 3, y, w - 6, 1)
            self.fill_rect(x + 3, y + h - 1, w - 6, 1)
            self.fill_rect(x, y + 3, 1, h - 6)
            self.fill_rect(x + w - 1, y + 3, 1, h - 6)
            self.fill_rect(x + 1, y + 2, 1, 1)
            self.fill_rect(x + 2, y + 1, 1, 1)
            self.fill_rect(x + 1, y + h - 3, 1, 1)
            self.fill_rect(x + 2, y + h - 2, 1, 1)
            self.fill_rect(x + w - 3, y + 1, 1, 1)
            self.fill_rect(x + w - 2, y + 2, 1, 1)
            self.fill_rect(x + w - 2, y + h - 3, 1, 1)
            self.fill_rect(x + w - 3, y + h - 2, 1, 1)
        self.alpha = 0xFF    # GRP_SetAlpha(0xff) @0x695e6

    def dump(self):
        out = ["C %d %d" % (W, H)]
        for j in range(H):
            for i in range(W):
                if (i, j) in self.px:
                    p = self.px[(i, j)]
                    out.append("P %d %d %d %d %d" % (i, j, p[0], p[1], p[2]))
        out.append("END")
        return out


def run_driver(lines):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True, timeout=60)
    if r.returncode != 0:
        raise SystemExit("driver rc=%d: %s" % (r.returncode, r.stderr))
    return r.stdout.splitlines()


def build():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I", SRC,
                         os.path.join(TESTS, "grpbox_golden.c"),
                         os.path.join(SRC, "grp.c"),
                         os.path.join(SRC, "raster.c"),
                         "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        raise SystemExit("compilacion fallo:\n" + cc.stderr)
    if cc.stderr.strip():
        raise SystemExit("warnings de compilacion:\n" + cc.stderr)


def main():
    build()
    m = Mirror()
    lines = []

    def cmd(s):
        lines.append(s)

    def color(c):
        m.color = c
        cmd("color %#x" % c)

    # 1) FillBox modos 0..3 + no-op mode 7, colores distintos, zonas disjuntas
    escenas = [
        ("fb", 2, 2, 20, 12, 0, 0, 0x102030),
        ("fb", 26, 2, 20, 12, 0, 1, 0x204060),
        ("fb", 2, 18, 20, 12, 0, 2, 0x305070),
        ("fb", 26, 18, 20, 12, 0, 3, 0x406080),
        ("fb", 2, 2, 20, 12, 0, 7, 0xFF00FF),   # >3: sin dibujo
    ]
    for op, x, y, w, h, a, mo, c in escenas:
        color(c)
        cmd("%s %d %d %d %d %d %d" % (op, x, y, w, h, a, mo))
        if mo <= 3:
            getattr(m, "fill_box" if op == "fb" else "draw_box")(x, y, w, h,
                                                                 a, mo)

    # 2) DrawBox modos 0..3 + no-op, cajas 1px dentro de las zonas de fill
    cajas = [
        ("db", 4, 4, 16, 8, 0, 0, 0xFFFF00),
        ("db", 28, 4, 16, 8, 0, 1, 0x00FF00),
        ("db", 4, 20, 16, 8, 0, 2, 0x00FFFF),
        ("db", 28, 20, 16, 8, 0, 3, 0xFF8000),
        ("db", 4, 4, 16, 8, 0, 9, 0xABCDEF),    # >3: sin dibujo
    ]
    for op, x, y, w, h, a, mo, c in cajas:
        color(c)
        cmd("%s %d %d %d %d %d %d" % (op, x, y, w, h, a, mo))
        if mo <= 3:
            getattr(m, "fill_box" if op == "fb" else "draw_box")(x, y, w, h,
                                                                 a, mo)

    # 3) aligns 1/2/5/8 en cajas pequenas (todas dentro de pantalla)
    aligns = [(24, 8, 8, 6, 1), (40, 8, 8, 6, 2), (24, 24, 8, 6, 5),
              (44, 30, 6, 4, 8)]
    for x, y, w, h, a in aligns:
        color(0x5500AA)
        cmd("db %d %d %d %d %d 1" % (x, y, w, h, a))
        m.draw_box(x, y, w, h, a, 1)

    # 4) alpha 0x80: mezcla over + reset de alpha a 0xff tras la llamada
    color(0xE07030)
    cmd("alpha 0x80")
    m.alpha = 0x80
    cmd("fb 2 2 20 12 0 0")
    m.fill_box(2, 2, 20, 12, 0, 0)
    cmd("fb 2 2 20 12 0 0")     # alpha ya reseteada: reemplazo completo
    m.fill_box(2, 2, 20, 12, 0, 0)

    # 5) FillBorderBox modos 0..3 + no-op (fill/borde de colores distintos)
    fbb = [
        (4, 4, 16, 8, 0x112233, 0xAABBCC, 0, 0),
        (28, 4, 16, 8, 0x223344, 0xBBCCDD, 0, 1),
        (4, 20, 16, 8, 0x334455, 0xCCDDEE, 0, 2),
        (28, 20, 16, 8, 0x445566, 0xDDEEFF, 0, 3),
        (4, 4, 16, 8, 0x010203, 0x040506, 0, 4),    # >3: sin dibujo
        (24, 24, 10, 6, 0x123456, 0x654321, 5, 2),  # align 5
    ]
    for x, y, w, h, fc, bc, a, mo in fbb:
        cmd("fbb %d %d %d %d %#x %#x %d %d" % (x, y, w, h, fc, bc, a, mo))
        m.fill_border_box(x, y, w, h, fc, bc, a, mo)

    # 6) bordes en cajas pequenas (w/h 1..3: inner dims <= 0, sin crash)
    for x, y, w, h in [(0, 0, 1, 1), (2, 0, 2, 2), (5, 0, 3, 3),
                       (9, 0, 4, 1), (0, 5, 1, 4)]:
        color(0x00AAFF)
        for mo in (1, 2, 3):
            cmd("db %d %d %d %d 0 %d" % (x, y, w, h, mo))
            m.draw_box(x, y, w, h, 0, mo)
            cmd("fb %d %d %d %d 0 %d" % (x, y, w, h, mo))
            m.fill_box(x, y, w, h, 0, mo)

    cmd("dump")
    m.dump()
    got = run_driver(lines)
    want = m.dump()
    if got != want:
        gset, wset = set(got), set(want)
        miss = sorted(wset - gset)[:10]
        extra = sorted(gset - wset)[:10]
        raise SystemExit("FALLA: dump difiere (%d vs %d lineas)\n"
                         "faltan: %s\nsobran: %s"
                         % (len(got), len(want), miss, extra))
    npix = sum(1 for l in got if l.startswith("P "))
    print("grpbox: OK (%d pixeles verificados, %d cmds)" % (npix, len(lines)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
