#!/usr/bin/env python3
"""Espejo del golden del bloque §1 experiencia + auto-loot (u534).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/initdropitem_golden.c): LCG 1103515245/12345, initDropItem
(15 records de 0x54: SOLO halfword +0x00 = -1 y word +0x1c = -1, no
memset completo) + setAutoLootState(0), y los wrappers de experiencia
(set/get byte 0x1066ae + stub checkExperienceNotRegist = 0).
Compara el dump completo contra el binario C.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys.path.insert(0, sys_path)

BIN = "/tmp/initdropitem_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismo orden."""

    def __init__(self, seed):
        self.lcg = seed & 0xFFFFFFFF
        self.drop = [self.rnd() % 256 for _ in range(0x4EC)]
        self.loot = self.rnd() % 256
        self.reg = self.rnd() % 256

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def run(self):
        for i in range(0, 0x4EC, 0x54):
            self.drop[i] = 0xFF
            self.drop[i + 1] = 0xFF
            for j in range(0x1C, 0x20):
                self.drop[i + j] = 0xFF
        self.loot = 0

    def dump(self):
        return [
            "DROP" + "".join("%02x" % b for b in self.drop),
            "LOOT %d" % self.loot,
            "REG %d" % self.reg,
            "CHK 0",
        ]


def build():
    srcs = ["initdropitem_golden.c"] + [
        "drop.c", "save.c", "inventory.c", "item.c", "question.c",
        "rng.c"]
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
    ref.run()
    exp = ref.dump()
    p = subprocess.run([BIN, str(seed)], capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = p.stdout.splitlines()
    if got != exp:
        for i, (g, e) in enumerate(zip(got, exp)):
            if g != e:
                if g.startswith("DROP"):
                    for j in range(0, len(e), 2):
                        if g[4 + j:6 + j] != e[4 + j:6 + j]:
                            raise AssertionError(
                                "%s: DROP byte %#x C=%s ref=%s" %
                                (name, j // 2, g[4 + j:6 + j],
                                 e[4 + j:6 + j]))
                raise AssertionError("%s: linea %d\n C  : %s\n ref: %s" %
                                     (name, i, g[:120], e[:120]))
        raise AssertionError("%s: %d lineas C vs %d ref" %
                             (name, len(got), len(exp)))
    return 1


def main():
    checks = 0
    if build():
        return 1
    for seed in (1, 12345, 0xBEEF):
        checks += run_case("seed%d" % seed, seed)
    print("initdropitem: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
