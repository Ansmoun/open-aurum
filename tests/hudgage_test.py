#!/usr/bin/env python3
"""Golden de hud_draw_gage — drawGage @0x39d50 (ELF, insn-a-insn).

El espejo se calcula desde el ASM, no desde el C del port:
- FillBorderBox(x, y, w, len, 0x233145, 0x233145, align 0, mode 1)
  @0x39d6a (literal @0x39e1c): fill GL_FillRect(x+1,y+1,w-2,h-2) +
  borde helper 0x68f50, todo del mismo color 0x233145 a alpha 0xff.
- SetColor(0x38bde7) @0x39d6e/@0x39de0 (literal @0x39e20) y 9 FillBox
  mode 0 (GL_FillRect entero): filas (x+2,y+1..y+4,len,1) y pixeles
  (x+1,y+2)/(x+1,y+3)/(x+2+len,y+2)/(x+2+len,y+3).
- Orden de escritura: alpha 0xff => reemplazo; el fill claro pisa la
  caja oscura donde coinciden.

Compila tests/hudgage_golden.c + port/src/hud.c + port/src/grp.c +
port/src/raster.c + port/src/atlas.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/hudgage_golden_bin"

sys.path.insert(0, TESTS)

W, H = 48, 32
DARK = 0x233145
LIGHT = 0x38BDE7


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


class Mirror:
    def __init__(self):
        self.px = {}

    def fill_rect(self, x, y, w, h, color):
        """GL_FillRect a alpha 0xff: reemplazo puro (over con a=255)."""
        if w <= 0 or h <= 0:
            return
        r, g, b = (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF
        for j in range(h):
            for i in range(w):
                xx, yy = x + i, y + j
                if xx < 0 or yy < 0 or xx >= W or yy >= H:
                    continue
                self.px[(xx, yy)] = (r, g, b, 0xFF)

    def border_1px(self, x, y, w, h, color):
        """Helper 0x68f50 (borde 1px, esquinas vacias)."""
        self.fill_rect(x + 1, y, w - 2, 1, color)
        self.fill_rect(x + 1, y + h - 1, w - 2, 1, color)
        self.fill_rect(x, y + 1, 1, h - 2, color)
        self.fill_rect(x + w - 1, y + 1, 1, h - 2, color)

    def gage(self, x, y, w, le):
        # FillBorderBox mode 1 (fill + borde del mismo color DARK)
        self.fill_rect(x + 1, y + 1, w - 2, le - 2, DARK)
        self.border_1px(x, y, w, le, DARK)
        # 9 FillBox mode 0 LIGHT
        self.fill_rect(x + 2, y + 1, le, 1, LIGHT)
        self.fill_rect(x + 2, y + 2, le, 1, LIGHT)
        self.fill_rect(x + 2, y + 4, le, 1, LIGHT)
        self.fill_rect(x + 1, y + 2, 1, 1, LIGHT)
        self.fill_rect(x + 2 + le, y + 2, 1, 1, LIGHT)
        self.fill_rect(x + 2, y + 3, le, 1, LIGHT)
        self.fill_rect(x + 1, y + 3, 1, 1, LIGHT)
        self.fill_rect(x + 2 + le, y + 3, 1, 1, LIGHT)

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
                         os.path.join(TESTS, "hudgage_golden.c"),
                         os.path.join(SRC, "hud.c"),
                         os.path.join(SRC, "grp.c"),
                         os.path.join(SRC, "raster.c"),
                         os.path.join(SRC, "atlas.c"),
                         os.path.join(SRC, "uitext.c"),
                         os.path.join(SRC, "strtable.c"),
                         "-lm", "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        raise SystemExit("compilacion fallo:\n" + cc.stderr)
    if cc.stderr.strip():
        raise SystemExit("warnings de compilacion:\n" + cc.stderr)


def main():
    build()
    m = Mirror()
    lines = []
    # barrido de longitudes (fill creciente, como los callers 0x4c*p/t)
    for le in (0, 1, 2, 3, 5, 0x10, 0x2a, 0x4c):
        lines.append("gage 4 %d 80 %d" % (2 + 4 * (le % 3), le))
        m.gage(4, 2 + 4 * (le % 3), 0x50, le)
    # ancho grande y caja justa (w=len+4: fill llega al borde)
    for x, y, w, le in [(2, 20, 115, 111), (2, 26, 8, 4), (30, 26, 6, 10)]:
        lines.append("gage %d %d %d %d" % (x, y, w, le))
        m.gage(x, y, w, le)
    lines.append("dump")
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
    print("hudgage: OK (%d pixeles verificados, %d cmds)" % (npix,
                                                             len(lines)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
