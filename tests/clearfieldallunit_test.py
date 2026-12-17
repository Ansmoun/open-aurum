#!/usr/bin/env python3
"""Espejo del golden clearFieldAllUnit (u532).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/clearfieldallunit_golden.c): counts/indices LCG 1103515245/12345,
clearFieldAllUnit con la semantica REAL del asm (grupo 0 se limpia solo
con mode >= 1; CORRECCION u532 — el contrato lo tenia invertido),
returnUnitToPool como hook R <entrada>, y spawnUnit = 0 al final.
Compara el dump completo contra el binario C.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys_path = sys_path  # noqa: F841

BIN = "/tmp/clearfieldallunit_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismo hook, mismo orden."""

    def __init__(self, seed, mode):
        self.lcg = seed & 0xFFFFFFFF
        self.log = []
        self.counts = [0, 0, 0, 0]
        self.index = [0] * (3 * 0x28)
        for i in range(3):
            self.counts[i] = self.rnd() % 6
            for j in range(self.counts[i]):
                self.index[i * 0x28 + j] = self.rnd() % 0x28
        self.spawn = 0x1234
        self.mode = mode

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def run(self):
        flag = 1 if self.mode >= 1 else 0
        for g in range(3):
            if g == 0 and flag == 0:
                continue
            count = self.counts[g]
            if count >= 128:
                count -= 256
            for j in range(0, count):
                self.log.append("R %d" % self.index[g * 0x28 + j])
            self.counts[g] = 0
        self.spawn = 0

    def dump(self):
        out = list(self.log)
        out.append("COUNTS %d %d %d" % tuple(self.counts[:3]))
        out.append("INDEX" + "".join(" %d" % v for v in self.index))
        out.append("SPAWN %d" % self.spawn)
        return out


def build():
    srcs = ["clearfieldallunit_golden.c"] + [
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


def run_case(name, seed, mode):
    ref = Ref(seed, mode)
    ref.run()
    exp = ref.dump()
    p = subprocess.run([BIN, str(seed), str(mode)],
                       capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = p.stdout.splitlines()
    assert got == exp, "%s:\n C  : %s\n ref: %s" % (
        name, "\n C  : ".join(got[:12]), "\n ref: ".join(exp[:12]))
    return 1


def main():
    checks = 0
    if build():
        return 1
    for seed in (1, 12345, 0xBEEF):
        for mode in (0, 1, 2):
            checks += run_case("m%d_%d" % (mode, seed), seed, mode)
    print("clearfieldallunit: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
