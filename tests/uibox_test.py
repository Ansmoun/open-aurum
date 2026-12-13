#!/usr/bin/env python3
"""Golden de uibox.c (drawGameUIBaseDialogueBox @0x6131c, ELF). El espejo
se calcula desde el asm (capstone): 4 esquinas + fill condicional con
marcador de hablante (0x2d2e59) + 5 loops de bordes con division
truncada (__divsi3/idivmod) y restos de 1px. Compila tests/uibox_golden.c
+ uibox.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/uibox_golden_bin"

sys.path.insert(0, TESTS)

SPEAKER = 0x2D2E59


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def cmod(a, b):
    return a - cdiv(a, b) * b


class Mirror:
    def __init__(self):
        self.p6 = [0] * 11
        self.draw = 0
        self.fill = 0
        self.dbox = 0
        self.color = 0
        self.alpha = 0
        self.out = []
        self.log = []

    def _log(self, e):
        if len(self.log) < 96:      # tope del anillo del port
            self.log.append(e)

    def ds(self, x, y, w, h, sx, sy, align, f):
        self.draw += 1
        self.alpha = self.p6[9]
        e = "S %d %d %d %d %d %d %d %d" % (x, y, w, h, sx, sy, align, f)
        self.out.append(e)
        self._log(e)

    def fb(self, x, y, w, h):
        self.fill += 1
        self.alpha = self.p6[9]
        e = "F %d %d %d %d 0 0" % (x, y, w, h)
        self.out.append(e)
        self._log(e)

    def box(self, x, y, w, h, p7, p8):
        p = self.p6
        f = ((p[8] & 0xFF) ^ 0x80) - 0x80        # (char)p6[8]
        iw = w - p[4] * 2
        ih = h - p[5] * 2
        self.ds(x, y, p[4], p[5], p[0], p[1], 0, f)
        self.ds(x + w, y, p[4], p[5], p[0] + p[2] - p[4], p[1], 2, f)
        self.ds(x, y + h, p[4], p[5], p[0], p[1] + p[3] - p[5], 6, f)
        self.ds(x + w, y + h, p[4], p[5], p[0] + p[2] - p[4],
                p[1] + p[3] - p[5], 8, f)
        if f == 0:
            self.color += 1
            self.out.append("C %d" % p[10])
            self._log("C %d" % p[10])
            self.fb(x + p[4], y + p[5], iw, ih)
            if p8 > 0:
                self.color += 1
                self.out.append("C %d" % SPEAKER)
                self.log.append("C %d" % SPEAKER)
                self.fb(p7, y + h - p[5], 0x17, 0x14)
        q1 = cdiv(iw, p[6])
        for i in range(q1):
            self.ds(x + p[4] + i * p[6], y, p[6], p[5], p[4] + p[0],
                    p[1], 0, f)
        r1 = cmod(iw, p[6])
        for i in range(r1):
            self.ds(x + p[4] + q1 * p[6] + i, y, 1, p[5], p[4] + p[0],
                    p[1], 0, f)
        for i in range(iw):
            self.ds(x + p[4] + i, y + h - p[5], 1, p[5], p[4] + p[0],
                    p[1] + p[3] - p[5], 0, f)
        q2 = cdiv(ih, p[7])
        for i in range(q2):
            self.ds(x, y + p[5] + i * p[7], p[4], p[7], p[0],
                    p[5] + p[1], 0, f)
            self.ds(x + w - p[4], y + p[5] + i * p[7], p[4], p[7],
                    p[0] + p[2] - p[4], p[1] + p[5], 0, f)
        r2 = cmod(ih, p[7])
        for i in range(r2):
            self.ds(x, y + p[5] + q2 * p[7] + i, p[4], 1, p[0],
                    p[5] + p[1], 0, f)
            self.ds(x + w - p[4], y + p[5] + q2 * p[7] + i, p[4], 1,
                    p[0] + p[2] - p[4], p[1] + p[5], 0, f)

    def mapbox(self, x, y, w, h, alpha):
        self.color += 1
        self.alpha = alpha
        e = "C %d" % 0x2B2B2B
        self.out.append(e)
        self._log(e)
        e = "F %d %d %d %d 0 2" % (x, y, w, h)
        self.fill += 1
        self.out.append(e)
        self._log(e)
        self.color += 1
        self.alpha = alpha
        e = "C %d" % 0xC6C6C6
        self.out.append(e)
        self._log(e)
        e = "D %d %d %d %d 0 1" % (x + 1, y + 1, w - 2, h - 2)
        self.dbox += 1
        self.out.append(e)
        self._log(e)

    def fillbox(self, x, y, w, h):
        self.color += 1
        e = "C %d" % 0xFFFFE3
        self.out.append(e)
        self._log(e)
        e = "F %d %d %d %d 0 0" % (x + 0xB, y + 0xB, w - 0x16, h - 0x16)
        self.fill += 1
        self.out.append(e)
        self._log(e)

    def cmd(self, t):
        op = t[0]
        if op == "p6":
            self.p6[int(t[1])] = int(t[2], 0)
        elif op == "mapbox":
            self.mapbox(int(t[1]), int(t[2]), int(t[3]), int(t[4]),
                        int(t[5], 0))
        elif op == "fillbox":
            self.fillbox(int(t[1]), int(t[2]), int(t[3]), int(t[4]))
        elif op == "box":
            self.box(int(t[1]), int(t[2]), int(t[3]), int(t[4]),
                     int(t[5]), int(t[6]))
        elif op == "dump":
            self.out.append("counts %d %d %d %d %d"
                            % (self.draw, self.fill, self.dbox, self.color,
                               self.alpha))
            self.out.append("log %d%s"
                            % (len(self.log),
                               "".join("|" + e for e in self.log)))


def run_case(name, lines, m, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    m.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            m.cmd(t)
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


P6 = ["p6 0 0x20", "p6 1 0", "p6 2 0x3c", "p6 3 0x1e", "p6 4 10",
      "p6 5 10", "p6 6 10", "p6 7 10", "p6 8 0", "p6 9 0xff",
      "p6 10 0x040f1f"]


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "uibox_golden.c"),
                         os.path.join(SRC, "uibox.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # U1: caja 100x60 exacta — 4 esquinas (aligns 0/2/6/8), fill ON
    # (p6[8]=0) y bordes sin restos (iw=80, ih=40 multiples de tile 10).
    ok = run_case("exacta", P6 + ["box 0 0 100 60 0 0", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U2: restos en ambos ejes (iw=83 -> 8 tiles + 3 px; ih=47 -> 4 tiles
    # + 7 px) — loops de 1px arriba/abajo e izq/der.
    ok = run_case("restos", P6 + ["box 5 7 103 67 0 0", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U3: marcador de hablante — p8 > 0 anade SetColor(0x2d2e59) +
    # FillBox(p7, y+h-e_h, 0x17, 0x14) tras el fill del interior.
    ok = run_case("hablante", P6 + ["box 0 0 100 60 33 1", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U4: p6[8] != 0 — sin fill ni marcador (solo 4 esquinas + bordes).
    ok = run_case("sinfill", P6 + ["p6 8 1", "box 0 0 100 60 33 1",
                                   "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U5: sin restos verticales (ih multiple del tile) y con marcador.
    ok = run_case("sinrestov", P6 + ["box 10 20 120 60 44 2", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U6: alpha de p6[9] se propaga como ultima SetAlpha (registro).
    ok = run_case("alpha", P6 + ["p6 9 0xb2", "box 0 0 100 60 0 0",
                                 "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U7: drawGameUIMapBox @0x61a98 — SetColor(0x2b2b2b) + SetAlpha(a) +
    # FillBox(x,y,w,h,0,2); SetColor(0xc6c6c6) + SetAlpha(a) +
    # DrawBox(x+1,y+1,w-2,h-2,0,1).
    ok = run_case("mapbox", ["mapbox 8 12 96 72 0xd8", "dump",
                             "mapbox 0 0 1 1 0xff", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U8: drawMapBox @0x392ec — SetColor(0xffffe3) + FillBox(x+0xb,
    # y+0xb, w-0x16, h-0x16, 0, 0); margen fijo 0xb/0x16.
    ok = run_case("fillbox", ["fillbox 0 0 100 100", "dump",
                              "fillbox 5 3 27 25", "dump"], Mirror(),
                  checks)
    if not ok:
        return 1

    print("uibox golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
