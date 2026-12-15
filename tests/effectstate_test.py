#!/usr/bin/env python3
"""Golden de effectstate.c (getEffectTotalFrame @0x66b58,
get/setMapParticleIndex @0x23b2c/0x23b1c,
get/setWeaponEffectDataIndex @0x66d60/0x66d50,
resetCutSceneAlphaEffect @0x466a4, skipMakeEffect @0x56a9c, ELF). El
espejo se calcula desde el asm (capstone): pares getter/setter puros
sobre u32, lectura u32 sin rango en tabla de frames, reset de 2 bytes
de alpha, y barrido de 4 entradas (stride 8) donde la ULTIMA entrada
con id matcheado decide: frame == e3 -> 0; si no (frame - e2) != 0
(idioma subs/sbcs del asm). Compila tests/effectstate_golden.c +
effectstate.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/effectstate_golden_bin"

NENT = 4  # entradas de la tabla skip (stride 8, hasta 0x20)


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


class Mirror:
    """Semantica del asm, independiente del C."""

    def __init__(self):
        self.mp = 0
        self.wp = 0
        self.alpha = [0, 0]
        self.tf = {}
        self.ent = [[0, 0, 0, 0] for _ in range(NENT)]
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "mp":
            self.mp = int(t[1], 0)
        elif c == "gmp":
            self.out.append("MP %d" % self.mp)
        elif c == "wp":
            self.wp = int(t[1], 0)
        elif c == "gwp":
            self.out.append("WP %d" % self.wp)
        elif c == "tf":
            self.tf[int(t[1], 0)] = int(t[2], 0) & 0xFFFFFFFF
        elif c == "gtf":
            i = int(t[1], 0)
            self.out.append("TF %d" % self.tf.get(i, 0))
        elif c == "alpha":
            self.alpha = [int(t[1]) & 0xFF, int(t[2]) & 0xFF]
        elif c == "reset":
            self.alpha = [0, 0]
        elif c == "skip":
            self.out.append("SK %d" % self.skip(int(t[1], 0), int(t[2], 0)))
        elif c == "ent":
            e = self.ent[int(t[1])]
            e[0] = s16(int(t[2], 0))
            e[1] = 0
            e[2] = s16(int(t[3], 0))
            e[3] = s16(int(t[4], 0))
        elif c == "dump":
            self.out.append("mp %d" % self.mp)
            self.out.append("wp %d" % self.wp)
            self.out.append("alpha %d %d" % tuple(self.alpha))

    def skip(self, wid, frame):
        ret = 0
        for e in self.ent:                    # 4 iteraciones, r4 += 8
            if wid != e[0]:                   # ldrsh s16
                continue
            if frame == e[3]:                 # ldrsh @+6
                ret = 0
                continue
            ret = 1 if (frame - e[2]) != 0 else 0  # subs/sbcs
        return ret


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
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "effectstate_golden.c"),
                         os.path.join(SRC, "effectstate.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # U1: getters iniciales (todo a 0 en .bss) y roundtrip de los dos
    # pares getter/setter con valores grandes y negativos.
    ok = run_case("roundtrip", ["gmp", "gwp", "mp 0x2a", "gmp",
                                "mp -3", "gmp", "wp 0x1357", "gwp",
                                "wp -1", "gwp", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # U2: getEffectTotalFrame — lectura u32 directa tabla[4*idx] sin
    # chequeo de rango (idx dentro de la tabla del driver).
    ok = run_case("total-frame", ["tf 0 0x3c", "tf 3 0x1e", "tf 17 0xff",
                                  "gtf 0", "gtf 3", "gtf 17", "gtf 5",
                                  "tf -1 0x77", "gtf -1"], Mirror(), checks)
    if not ok:
        return 1

    # U3: resetCutSceneAlphaEffect — strb 0 en los 2 bytes (con valores
    # previos no triviales y con el bit alto puesto).
    ok = run_case("reset-alpha", ["alpha 255 129", "dump", "reset",
                                  "dump", "alpha 1 2", "reset", "dump"],
                  Mirror(), checks)
    if not ok:
        return 1

    # U4: skipMakeEffect sin match -> 0 (r0 inicial de la 1a iteracion).
    ok = run_case("skip-sinmatch", ["ent 0 10 5 9", "ent 1 20 5 9",
                                    "skip 99 5", "skip 99 0"], Mirror(),
                  checks)
    if not ok:
        return 1

    # U5: skipMakeEffect match — frame == e3 -> 0; frame != e3 y
    # frame != e2 -> 1; frame == e2 -> 0 (idioma subs/sbcs = !=).
    ok = run_case("skip-match", ["ent 0 10 5 9", "skip 10 9", "skip 10 5",
                                 "skip 10 6", "skip 10 4", "skip 10 0",
                                 "skip 10 -5"], Mirror(), checks)
    if not ok:
        return 1

    # U6: skipMakeEffect con ids s16 negativos y la ULTIMA entrada
    # matcheada gana (dos entradas con el mismo id).
    ok = run_case("skip-ultimo", ["ent 0 -3 5 9", "ent 1 -3 7 9",
                                  "skip -3 9", "ent 1 4 7 9",
                                  "skip -3 7", "skip -3 0", "skip -3 8"],
                  Mirror(), checks)
    if not ok:
        return 1

    print("effectstate golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
