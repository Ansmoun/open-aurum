#!/usr/bin/env python3
"""Golden de hud_draw_touch_effect (drawTouchEffect @0x22e6c, ELF).
El espejo se calcula desde el asm (capstone, u-BM5.80): gate game
status **(GOT 0x793d0) = 0x106758 == 4 -> return; gate contador de
press *(GOT 0x7932c -> 0x1066d0) campo +0x14, (cnt-1) unsigned > 3 ->
return; switch (cnt-1) con tabla uqi @0x22e92 = 02 04 09 06: caso 0 ->
img draw[0x30], 1 -> draw[0x34], 2 -> draw[0x38] sin alpha, 3 ->
GRP_SetAlpha(0x7d) y draw[0x38]; cierre GRP_DrawImageEX(img, x, y, 4,
7, 1) con x/y de touch[0]/touch[4] (ldm r5!). Compila
tests/hudtouch_golden.c + hud.c + deps.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/hudtouch_golden_bin"


class Mirror:
    """Semantica del asm 0x22e6c..0x22eb6, independiente del C."""

    def __init__(self):
        self.gs = 0
        self.cnt = 0
        self.x = 0
        self.y = 0
        self.imgs = [0, 0, 0]
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "gs":
            self.gs = int(t[1])
        elif c == "cnt":
            self.cnt = int(t[1], 0)
        elif c == "txy":
            self.x = int(t[1], 0)
            self.y = int(t[2], 0)
        elif c == "img":
            self.imgs = [int(v, 0) & 0xFFFFFFFF for v in t[1:4]]
        elif c == "call":
            self.call()

    def call(self):
        if self.gs == 4:
            return
        idx = (self.cnt - 1) & 0xFFFFFFFF
        if idx > 3:
            return
        if idx == 0:
            img = self.imgs[0]
        elif idx == 1:
            img = self.imgs[1]
        elif idx == 2:
            img = self.imgs[2]
        else:
            self.out.append("A %d" % 0x7D)
            img = self.imgs[2]
        self.out.append("DX %d %d %d %d %d %d"
                        % (img, self.x, self.y, 4, 7, 1))


def run_case(name, lines, mir, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [x for x in r.stdout.splitlines() if x.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def build():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I", SRC,
                         os.path.join(TESTS, "hudtouch_golden.c"),
                         os.path.join(SRC, "hud.c"),
                         os.path.join(SRC, "grp.c"),
                         os.path.join(SRC, "raster.c"),
                         os.path.join(SRC, "atlas.c"),
                         os.path.join(SRC, "uitext.c"),
                         os.path.join(SRC, "strtable.c"),
                         "-lm", "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1
    return 0


def main():
    if build():
        return 1

    checks = [0]
    mir = Mirror()

    # U1: gate game status == 4 -> return (con contador y imgs validos).
    ok = run_case("gate-status",
                  ["gs 4", "cnt 1", "img 0x11 0x22 0x33", "call",
                   "gs 3", "call", "gs 5", "call"], Mirror(), checks)
    if not ok:
        return 1

    # U2: gate contador — 0, 5 y -1 (congelado) -> return; 1..4 dibujan.
    ok = run_case("gate-contador",
                  ["gs 2", "cnt 0", "call", "cnt 5", "call", "cnt -1",
                   "call", "cnt 1", "call", "cnt 2", "call", "cnt 3",
                   "call", "cnt 4", "call"], Mirror(), checks)
    if not ok:
        return 1

    # U3: bordes del gate unsigned — 0x80000000 (idx 0x7fffffff) y
    # 0x100000000 encajan fuera; 4 es el ultimo valido.
    ok = run_case("gate-unsigned",
                  ["gs 2", "cnt 0x80000000", "call", "cnt 4", "call"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U4: selector de imagen por caso (tabla 02 04 09 06) — caso 2 usa
    # draw[0x38] SIN SetAlpha; caso 3 hace SetAlpha(0x7d) y draw[0x38].
    ok = run_case("casos",
                  ["gs 2", "cnt 1", "img 0xa1 0xb2 0xc3", "call",
                   "cnt 2", "call", "cnt 3", "call", "cnt 4", "call"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U5: coords del touch (ldm r5! {r1,r2}) y literales del DrawImageEX
    # (r3=4, [sp]=7, [sp+4]=1), incluidas coords negativas.
    ok = run_case("coords",
                  ["gs 2", "cnt 2", "img 0x15 0x16 0x17",
                   "txy 120 84", "call", "txy -3 -7", "call"],
                  Mirror(), checks)
    if not ok:
        return 1

    print("hudtouch golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
