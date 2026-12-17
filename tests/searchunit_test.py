#!/usr/bin/env python3
"""Espejo del golden searchUnit/searchUnitByPos/setGameReadyStatus (u536).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/searchunit_golden.c): pool de 40 records con tipos y
posiciones LCG 1103515245/12345, busquedas por tipo (type s16 <= 0xe
se trata como vacio) y por posicion (cPtO = trunc division s16/0x12),
y el byte de estado 0x1101e0. Compara el dump contra el binario C.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys.path.insert(0, sys_path)

BIN = "/tmp/searchunit_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


def c_pto(px):
    return int(px / 0x12)


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismo orden."""

    def __init__(self, seed):
        self.lcg = seed & 0xFFFFFFFF
        self.recs = []
        for _ in range(0x28):
            self.recs.append({"type": self.rnd() % 0x40,
                              "x": self.rnd() % 0x280,
                              "y": self.rnd() % 0x280})
        self.ready = 0

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def search_type(self, want):
        for i, r in enumerate(self.recs):
            t = r["type"]
            if t >= 0x8000:
                t -= 0x10000
            if t <= 0xE:
                t = 0
            if t == want:
                return i
        return -1

    def search_pos(self, x, y):
        for i, r in enumerate(self.recs):
            if c_pto(r["x"]) == x and c_pto(r["y"]) == y:
                return i
        return -1

    def dump(self):
        out = ["FIND" + "".join(
            " %d" % self.search_type(i) for i in range(0x40))]
        out.append("FINDPOS" + "".join(
            " %d" % self.search_pos(i - 4, i // 2) for i in range(0x18)))
        self.ready = 0x7F & 0xFF
        self.ready = 0x180 & 0xFF
        out.append("READY %d" % self.ready)
        return out


def build():
    srcs = ["searchunit_golden.c"] + [
        "unitpool.c", "paperdoll.c", "unitstat.c", "atlas.c", "raster.c",
        "datfile.c"]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", srcs[0])] +
                        [os.path.join(SRC, s) for s in srcs[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def run_case(name, seed):
    ref = Ref(seed)
    exp = ref.dump()
    p = subprocess.run([BIN, str(seed)], capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = p.stdout.splitlines()
    assert got == exp, "%s:\n C  : %s\n ref: %s" % (
        name, "\n C  : ".join(got[:4]), "\n ref: ".join(exp[:4]))
    return 1


def main():
    checks = 0
    if build():
        return 1
    for seed in (1, 12345, 0xBEEF, 7):
        checks += run_case("seed%d" % seed, seed)
    print("searchunit: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
