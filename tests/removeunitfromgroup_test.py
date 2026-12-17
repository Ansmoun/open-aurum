#!/usr/bin/env python3
"""Espejo del golden removeUnitFromGroup (u533).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/removeunitfromgroup_golden.c): counts/indices LCG
1103515245/12345, removeUnitFromGroup con returnUnitToPool como hook
R <entrada>, compactacion j = slot+1 .. (s8)count-1 y store
(u8)(count-1) — quirk: count=0 -> 0xff. Compara el dump completo
contra el binario C.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys.path.insert(0, sys_path)

BIN = "/tmp/removeunitfromgroup_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


def s8(v):
    v &= 0xFF
    return v - 256 if v >= 128 else v


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismo hook, mismo orden."""

    def __init__(self, seed, group, slot, do_return):
        self.lcg = seed & 0xFFFFFFFF
        self.log = []
        self.counts = [0, 0, 0, 0]
        self.index = [0] * (3 * 0x28)
        self.counts[0] = self.rnd() % 8
        self.counts[1] = self.rnd() % 8
        self.counts[2] = self.rnd() % 8
        for i in range(3 * 0x28):
            self.index[i] = self.rnd() % 0x28
        self.group = group
        self.slot = slot
        self.do_return = do_return

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def run(self):
        g, slot = self.group, self.slot
        if self.do_return != 0:
            self.log.append("R %d" % self.index[g * 0x28 + slot])
        count = self.counts[g]
        j = slot + 1
        while j < s8(count):
            self.index[g * 0x28 + j - 1] = self.index[g * 0x28 + j]
            j += 1
        self.counts[g] = (count - 1) & 0xFF

    def dump(self):
        out = list(self.log)
        out.append("COUNTS %d %d %d" % tuple(self.counts[:3]))
        out.append("INDEX" + "".join(" %d" % v for v in self.index))
        return out


def build():
    srcs = ["removeunitfromgroup_golden.c"] + [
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


def run_case(name, seed, group, slot, do_return):
    ref = Ref(seed, group, slot, do_return)
    ref.run()
    exp = ref.dump()
    p = subprocess.run([BIN, str(seed), str(group), str(slot),
                        str(do_return)], capture_output=True, text=True)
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
    for seed in (1, 12345):
        for group in (0, 1, 2):
            checks += run_case("g%d_%d" % (group, seed), seed, group, 1, 1)
    checks += run_case("sin_return", 7, 1, 0, 0)
    checks += run_case("slot_final", 7, 2, 5, 1)
    checks += run_case("count0", 7, 0, 0, 0)
    checks += run_case("count0_ret", 7, 0, 0, 1)
    print("removeunitfromgroup: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
