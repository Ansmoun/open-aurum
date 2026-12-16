#!/usr/bin/env python3
"""Golden de getSetNameDefineIdx 0x5c258 (u316, Fase 2 [C05]): espejo
independiente de las cadenas de bloque del asm (dispatch por unit[0x96],
tail 0x5c5d8/0x5c5e0, default 0x5c6be = bloque 0 fijo). Compila
gsdi_golden.c contra paperdoll.c y compara state x dir x is_hero en 3
configs de longitudes de bloque."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/gsdi_golden_bin"

NB = 24
STATES = [0, 1, 2, 3, 4, 5, 6, 0xB, 0xC, 0xE, 0x2D]

ALL = [3] * NB
ONLY0 = [2] + [0] * (NB - 1)
HOLES = [2, 2, 2, 2, 0, 0, 0, 0, 2, 2, 2, 2,
         0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2]


def block_len(lens, b):
    return lens[b] if 0 <= b < NB else 0


def mirror(state, d, hero, lens):
    """Cadenas del asm 0x5c258 (modo -1), insn a insn."""
    def L(b):
        return block_len(lens, b)

    if state == 1 or state == 3:            # 0x5c35a
        b = d + 4
        if L(b) == 0: b = 4                 # 0x5c3e0 (lit 4)
        if L(b) == 0: b = d                 # 0x5c40c
        if L(b) == 0: b = 0                 # 0x5c430
    elif state == 2:                        # 0x5c38e
        b = d + 8
        if L(b) == 0: b = 8
        if L(b) == 0: b = d + 4
        if L(b) == 0: b = 4
        if L(b) == 0: b = d
        if L(b) == 0: b = 0
    elif state == 4:                        # 0x5c482
        b = 12
        if L(b) == 0: b = 0
    elif state == 5:                        # 0x5c568
        if hero:
            b = d
            if L(b) == 0: b = 0
        else:
            b = d + 12
            if L(b) == 0: b = 12
            if L(b) == 0: b = d
            if L(b) == 0: b = 0
    elif state == 0xB or state == 0xC:      # 0x5c31a / 0x5c69c: sin fallback
        b = d + 16
    elif state == 0xE:                      # 0x5c4e4
        b = d + 12
        if L(b) == 0: b = 0
    elif state == 0 or state == 0x2D:       # 0x5c2e2
        b = d
        if L(b) == 0: b = 0
    else:                                   # default 0x5c6be: bloque 0 fijo
        b = 0
    return b


def main():
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(ROOT, "tests", "gsdi_golden.c"),
         os.path.join(SRC, "paperdoll.c"), os.path.join(SRC, "datfile.c"),
         os.path.join(SRC, "atlas.c"), os.path.join(SRC, "raster.c"),
         "-o", BIN, "-lm"],
        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    r = subprocess.run([BIN], capture_output=True, text=True)
    assert r.returncode == 0, r.stderr or r.stdout

    got = {}
    for line in r.stdout.strip().splitlines():
        tag, st, d, hero, b = line.split()
        got[(tag, int(st), int(d), int(hero))] = int(b)

    checks = 0
    for tag, lens in (("A", ALL), ("B", ONLY0), ("C", HOLES)):
        for hero in (1, 0):
            for st in STATES:
                for d in range(4):
                    exp = mirror(st, d, hero, lens)
                    g = got[(tag, st, d, hero)]
                    assert g == exp, (tag, st, d, hero, g, exp)
                    checks += 1

    print(f"OK {checks} checks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
