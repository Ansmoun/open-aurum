#!/usr/bin/env python3
"""Espejo del golden del cluster contract_combate §12 (u540).

Reimplementa en python, sin mirar el C: checkAndRemoveWarUnitToTarget
@0x47088 (grupo 1, i < (s8)counts[1], return_unit_to_pool, counts[1]=0),
destroyMonster @0x49338 (grupo 1 desde el SLOT 1, i con wrap u8,
setUnitStatus(u, 4)), y closeUnitBetweenO/UP @0x47b22/0x47cd0
(cuerpos identicos: 1 si radio^2 >= (u92-x)^2 + (u94-y)^2 via truco
adcs).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = "/tmp/cluster12_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


def s8(v):
    return v - 0x100 if v >= 0x80 else v


def war(counts1, entries):
    out = []
    for i in range(s8(counts1)):
        out.append("R %d" % entries[i])
    out.append("CNT 0")
    return out


def dm(counts1, entries):
    out = []
    i = 1
    while s8(i & 0xFF) < s8(counts1):
        out.append("S %d 4" % entries[i])
        i = (i + 1) & 0xFF
    return out


def close_calls():
    ux, uy = 100, 50
    args = [(100, 50, 10), (110, 50, 10), (100, 50, 0),
            (80, 60, 25), (300, 300, 1)]
    out = []
    for x, y, r in args:
        d2 = (ux - x) ** 2 + (uy - y) ** 2
        rad2 = r * r
        carry = 1 if (rad2 & 0xFFFFFFFF) >= (d2 & 0xFFFFFFFF) else 0
        v = (((d2 & 0xFFFFFFFF) >> 31) + (rad2 >> 31) + carry) & 0xFF
        out.append("O %d" % v)
        out.append("UP %d" % v)
    return out


def build():
    srcs = ["cluster12_golden.c", "unitpool.c", "combat.c", "paperdoll.c",
            "unitstat.c", "atlas.c", "raster.c", "datfile.c", "skill.c",
            "move.c", "event.c", "unitstatus.c", "rng.c", "item.c",
            "question.c", "blade.c", "effectstate.c"]
    seen = []
    for s in srcs:
        if s not in seen:
            seen.append(s)
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", seen[0])] +
                        [os.path.join(SRC, s) for s in seen[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def main():
    if build():
        return 1
    checks = 0
    cases = [
        ("war3", war(3, [5, 7, 9])),
        ("war0", war(0, [])),
        ("warneg", war(0xFF, [])),
        ("dm4", dm(4, [1, 2, 3, 4])),
        ("dm0", dm(0, [])),
        ("close", close_calls()),
    ]
    for name, exp in cases:
        p = subprocess.run([BIN, name], capture_output=True, text=True)
        assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                    p.stderr[:300])
        got = p.stdout.splitlines()
        assert got == exp, "%s:\n C  : %s\n ref: %s" % (
            name, "\n C  : ".join(got[:10]), "\n ref: ".join(exp[:10]))
        checks += 1
    print("cluster12: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
