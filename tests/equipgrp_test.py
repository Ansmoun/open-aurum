#!/usr/bin/env python3
"""Golden del clúster equip-group + equiplimitvalue (u281).

Espejo desde el ELF (ITEM_DATA @0xeeaf0, ITEM_OPTION_DATA @0xe7bc2) +
RNG espejo de itemlevel_test (lrand48 + xorshift, time = 1000000).
Compila tests/equipgrp_golden.c + inventory.c + item.c + question.c +
rng.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/equipgrp_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from itemlevel_test import Rng

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
ITEM_OPTION_DATA = elf.read(0xE7BC2, 868 * 0x1A)

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def check_equip(t):
    return 1 if (t & 0xFF) <= 0x10 else 0


def grp_mirrors(rh, lh, type_):
    both = 0
    if rh >= 0 and s8(ITEM_DATA[rh * 9]) == s8(type_ & 0xFF):
        both = 1
    else:
        if lh >= 0:
            both = 1 if s8(ITEM_DATA[lh * 9]) == s8(type_ & 0xFF) else 0
    right = 0
    if rh >= 0:
        right = 1 if s8(ITEM_DATA[rh * 9]) == s8(type_ & 0xFF) else 0
    left = 0
    if lh >= 0:
        left = 1 if s8(ITEM_DATA[lh * 9]) == s8(type_ & 0xFF) else 0
    return both, right, left


def mirror_gid(group, sub):
    count = 0
    for i in range(868):
        rec = ITEM_DATA[i * 9:i * 9 + 9]
        if not check_equip(rec[0]):
            continue
        if s8(rec[1]) != s8(group & 0xFF):
            continue
        if s8(rec[2]) != s8(sub & 0xFF):
            continue
        count = (count + 1) & 0xFFFF
    if count == 0:
        return -1
    pick = Rng().get(count) + 1
    count = 0
    for i in range(0x364):
        if i >= 868:
            rec = b"\x00" * 9  # fuera de la tabla: el asm leería OOB;
            # el loop no llega: 0x364 == 868 exacto
            raise AssertionError(i)
        rec = ITEM_DATA[i * 9:i * 9 + 9]
        if not check_equip(rec[0]):
            continue
        if group >= 0 and s8(rec[1]) != s8(group & 0xFF):
            continue
        if s8(rec[2]) != s8(sub & 0xFF):
            continue
        count = (count + 1) & 0xFFFF
        if s16(count) == pick:
            return s16(i)
    return -1


def mirror_lim(item_id, kind):
    if kind < 0:
        return 0
    if kind <= 0x63:
        v = ITEM_OPTION_DATA[item_id * 0x1A + 2] | \
            (ITEM_OPTION_DATA[item_id * 0x1A + 3] << 8)
        return s16(v)
    req = s8(ITEM_DATA[item_id * 9])
    base = (4 * (kind - 1)) // 3
    if req == 9:
        r = ((base + 0xA) // 3) + 1
    else:
        r = base + 0xA
    return s16(r & 0xFFFF)


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "equipgrp_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    manos = [-1, 0, 5, 100, 318, 767, 768, 776, 866, 867]
    tipos = [0, 1, 9, 0x12, 0x1a, 0x1c, 30]
    for rh in manos:
        for lh in manos:
            for t in tipos:
                got = [int(x) for x in run("grp", rh, lh, t).split()]
                want = grp_mirrors(rh, lh, t)
                assert got == list(want), ("grp", rh, lh, t, got, want)
                checks += 3

    # (group, sub) reales del ITEM_DATA + comodines + sin match
    pairs = {(g, s) for g in range(0, 31) for s in range(0, 4)}
    casos = sorted(pairs) + [(-1, 0), (-1, 1), (-1, 2), (99, 0), (0, 9),
                             (0x1a, 0), (0x1a, 1), (0x1a, 2)]
    for (g, s) in casos:
        got = int(run("gid", g, s))
        want = mirror_gid(g, s)
        assert got == want, ("gid", g, s, got, want)
        checks += 1

    kinds = [-1, 0, 1, 0x63, 0x64, 100, 150, 255, 1000]
    for i in range(0, 868, 7):
        for k in kinds:
            got = int(run("lim", i, k))
            want = mirror_lim(i, k)
            assert got == want, ("lim", i, k, got, want)
            checks += 1

    print("equipgrp golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
