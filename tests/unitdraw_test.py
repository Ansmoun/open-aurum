#!/usr/bin/env python3
"""Golden u-BM5.86: halo y unidad alpha (contract_combate §13.2/§13.3).

Espejo Python INDEPENDIENTE de combat_draw_unit_halo / combat_draw_alpha_unit
(combat.c): 1:1 con el trazado capstone fresco (ELF 0x46eb8..0x46f2c y
0x5ca54..0x5ca92). Construye el driver C en 2 configs (cc -O2 base +
ASAN/UBSan) y compara la salida hook a hook.

Confirmaciones del trazado fresco (erratas sobre el contrato §13):
- §13.2: img = combat_imgs[tipo + 6] (el contrato decía "idx+6"); el tipo
  0x68 (idx 0x15, tabla 0x00) SÍ dibuja (el contrato decía que no).
- §13.2: SetAlpha es de 1 arg (el contrato decía "(alpha, 200)"; r1 en el
  bl es 10*t residual) y DrawImageEX es (img, x, y, 4, 7, 1) (el contrato
  decía "(x, y, img, ...)").
- §13.2: alpha = 10*t + 0x64 si t <= 9 (bgt con signo: incluye t < 0),
  si no 0x12c - 10*t; t = ((s8)u[0] + contador) % 0x14 con C trunc.
- §13.3: drawUnit(unit, x, y, -1) con 4 args (u-BM5.53); u[0xc9] = 3 dentro
  de la llamada y 0 al volver; *(int*)(u+0xcc) = 0x64.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "tests")
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(TESTS, "unitdraw_golden")

SRCS = ("unitpool.c", "unitstat.c", "blade.c", "skill.c", "combat.c",
        "move.c", "event.c", "paperdoll.c", "unitstatus.c", "rng.c",
        "atlas.c", "raster.c", "datfile.c", "boot.c", "grp.c",
        "uitext.c", "strtable.c",
        "effectstate.c")

HALO_TABLE = [0x00, 0x04, 0x02, 0x03, 0xFF, 0x02, 0x00, 0x02, 0x00, 0x02,
              0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02,
              0x04, 0x00]


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def c_mod(a, b):
    r = abs(a) % abs(b)
    return -r if a < 0 else r


class Mirror:
    def __init__(self):
        self.gc = 0
        self.imgs = [0] * 16
        self.sx = 0
        self.sy = 0
        self.u = [[0] * 0x1E0, [0] * 0x1E0]
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "gc":
            self.gc = int(t[1], 0)
        elif c == "img":
            self.imgs[int(t[1], 0)] = int(t[2], 0)
        elif c == "sx":
            self.sx = s16(int(t[1], 0))
        elif c == "sy":
            self.sy = s16(int(t[1], 0))
        elif c == "ub":
            self.u[int(t[1], 0)][int(t[2], 0)] = int(t[3], 0) & 0xFF
        elif c == "uw":
            u = self.u[int(t[1], 0)]
            off = int(t[2], 0)
            v = int(t[3], 0)
            u[off] = v & 0xFF
            u[off + 1] = (v >> 8) & 0xFF
        elif c == "call":
            if t[1] == "halo":
                self.halo(int(t[2], 0), int(t[3], 0), int(t[4], 0))
            elif t[1] == "alpha":
                self.alpha_unit(int(t[2], 0))
        elif c == "dump":
            self.out.append("G %d %d %d" % (self.gc, self.sx, self.sy))
            self.out.append("U " + " ".join(
                "%d/%d" % (self.u[j][0xC9], self.cc(j)) for j in range(2)))

    def cc(self, j):
        u = self.u[j]
        return u[0xCC] | (u[0xCD] << 8) | (u[0xCE] << 16) | (u[0xCF] << 24)

    def halo(self, idx, x, y):
        u = self.u[idx]
        typ = u[2] | (u[3] << 8)
        i = (typ - 0x53) & 0xFFFF
        if i > 0x15:
            return
        ht = HALO_TABLE[i]
        ht = ht - 0x100 if ht >= 0x80 else ht
        if ht == -1:
            return
        t = c_mod(s8(u[0]) + self.gc, 0x14)
        alpha = 0xA * t + 0x64 if t <= 9 else 0x12C - 0xA * t
        self.out.append("SA %d" % alpha)
        self.out.append("DIEX %d %d %d %d %d %d"
                        % (self.imgs[ht + 6], x, y, 4, 7, 1))

    def alpha_unit(self, idx):
        u = self.u[idx]
        u[0xC9] = 3
        u[0xCC] = 0x64
        x = s16(u[0x92] | (u[0x93] << 8)) - self.sx
        y = s16(u[0x94] | (u[0x95] << 8)) - self.sy
        self.out.append("DU %d %d %d %d %d" % (u[0], u[0xC9], x, y, -1))
        u[0xC9] = 0


def run_case(name, lines, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode,
                                              r.stderr))
        return False
    mir = Mirror()
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [x for x in r.stdout.splitlines() if x.strip()]
    if got != exp:
        for i, (a, b) in enumerate(zip(exp, got)):
            if a != b:
                print("FALLO %s (linea %d):\n  esperado: %s\n"
                      "  obtenido: %s" % (name, i, a, b))
                break
        else:
            print("FALLO %s: longitud %d vs %d" % (name, len(exp),
                                                   len(got)))
        return False
    checks[0] += 1
    return True


def main():
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = BIN + ("_san" if "sanitize" in " ".join(flags) else "")
        srcs = [os.path.join(SRC, s) for s in SRCS]
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS,
                                         "unitdraw_golden.c")] +
                            srcs + ["-lm", "-o", binp],
                            capture_output=True, text=True)
        if cc.returncode != 0:
            print(cc.stderr)
            return 1
        if cc.stderr.strip():
            print("WARNINGS:\n" + cc.stderr)
            return 1
        if not cases(binp):
            return 1
    print("unitdraw golden: OK en 2 configs")
    return 0


def cases(binp):
    checks = [0]

    def rc(name, lines):
        old = BIN
        globals()["BIN"] = binp
        ok = run_case(name, lines, checks)
        globals()["BIN"] = old
        return ok

    # H1: pulso t <= 9 en dos tipos con tabla (img = tipo+6: 6 y 8);
    # dump confirma estado intacto.
    ok = rc("halo-pulso-bajo", [
        "ub 0 0 3", "uw 0 2 0x53", "ub 1 0 1", "uw 1 2 0x55",
        "img 6 601", "img 8 801", "gc 4",
        "call halo 0 12 34", "call halo 1 56 78", "dump"])
    if not ok:
        return False

    # H2: pulso t > 9 (alpha = 0x12c - 10*t) y t negativo ((s8)u[0] = -128,
    # C trunc: -128 % 20 = -8 -> rama t <= 9, alpha = 20).
    ok = rc("halo-pulso-alto", [
        "ub 0 0 2", "uw 0 2 0x54", "img 6 601",
        "gc 9", "call halo 0 1 2",
        "ub 0 0 0x80", "gc 0", "call halo 0 3 4"])
    if not ok:
        return False

    # H3: tipo 0x57 (tabla -1) no dibuja; tipos fuera de rango (0x52 por
    # debajo y 0x69 por encima) tampoco.
    ok = rc("halo-sin", [
        "uw 0 2 0x57", "call halo 0 5 6",
        "uw 0 2 0x52", "call halo 0 5 6",
        "uw 0 2 0x69", "call halo 0 5 6", "dump"])
    if not ok:
        return False

    # H4: tipo 0x68 (idx 0x15, tabla 0x00) SÍ dibuja con img[6] (errata
    # del contrato).
    ok = rc("halo-tipo-0x68", [
        "uw 0 2 0x68", "img 6 601", "call halo 0 9 8", "dump"])
    if not ok:
        return False

    # A1: drawAlphaUnit — u[0xc9] = 3 dentro del hook DU y 0 al volver;
    # *(int*)(u+0xcc) = 100; x/y con scroll de board (s16).
    ok = rc("alpha-unit", [
        "ub 0 0 7", "uw 0 0x92 0x145", "uw 0 0x94 0x267",
        "sx 0x11", "sy 0x22",
        "call alpha 0", "dump"])
    if not ok:
        return False

    # A2: scroll negativo (ldrsh) suma; segunda llamada reinicia c9.
    ok = rc("alpha-unit-neg", [
        "uw 0 0x92 5", "uw 0 0x94 0xffff",
        "sx -5", "sy -2",
        "call alpha 0", "call alpha 0", "dump"])
    if not ok:
        return False

    print("unitdraw golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
