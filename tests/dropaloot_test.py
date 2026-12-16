#!/usr/bin/env python3
"""Golden de checkAutoLootItem 0x4f070 + setAutoLootState 0x4edcc (u300).
Espejo independiente desde el asm: getItemTotalCount 0x65018 (suma u16 de
counts de records 0x6a con id s16 == r2), (r0 != 0) ? 1 : 0 (asrs #31 /
subs r0,r3,r0 / lsrs #31 @0x4f088..8c), strb -> m_bAutoLoot 0x1101e1."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/dropaloot_golden_bin"

checks = 0


def s8(v):
    return ((v & 0xff) ^ 0x80) - 0x80


def s16(v):
    return ((v & 0xffff) ^ 0x8000) - 0x8000


def build(scen):
    """Buffer sintetico: 112 records de 0x6a; id s16 @+0, count u16 @+2."""
    recs = {}
    size = 0
    if scen == 1:
        size, recs = 1, {0: (0x312, 1)}
    elif scen == 2:
        size, recs = 1, {0: (0x312, 0)}
    elif scen == 3:
        size, recs = 8, {3: (0x312, 5)}
    elif scen == 4:
        size, recs = 5, {1: (0x312, 3), 4: (0x312, 2)}
    elif scen == 5:
        size, recs = 1, {0: (0x312, 0x100)}
    elif scen == 6:
        size, recs = 0x80, {0: (0x312, 4)}
    elif scen == 7:
        size, recs = 1, {0: (0x311, 9)}
    elif scen == 8:
        size, recs = 2, {5: (0x312, 2)}
    elif scen == 9:
        size, recs = 1, {0: (0x312, 0)}
    elif scen == 10:
        size, recs = 3, {0: (0x312, 1), 2: (0x312, 0x2ff)}
    return size, recs


def mirror(scen):
    if scen == 11:
        return 0xff
    size, recs = build(scen)
    total = 0
    i = 0
    while s8(i) < s8(size):
        rid, cnt = recs.get(i, (0, 0))
        if s16(rid) == 0x312:
            total = (total + (cnt & 0xffff)) & 0xffff
        i = (i + 1) & 0xff
    return 1 if total != 0 else 0


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "dropaloot_golden.c"),
                         os.path.join(SRC, "drop.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for scen in range(12):
        r = subprocess.run([BIN, str(scen)], capture_output=True,
                           text=True)
        assert r.returncode == 0, (scen, r.stderr)
        got = int(r.stdout.strip())
        want = mirror(scen)
        assert got == want, (scen, got, want)
        checks += 1
    print("OK %d escenarios" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
