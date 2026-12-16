#!/usr/bin/env python3
"""Golden de sortAllItemInven 0x65b78 (u304). Espejo independiente del
asm: gate with_stash (beq @0x65b7e-80), orden stash/main/stuff/card
(bl 0x65a40 @0x65b92/65ba6/65bba/65bce), gather_n = (s8)count de cada
global (ldrsb @0x65b8e/65ba2/65bb6/65bca), maxn 0x40/0x70/0x20/0x60,
kinds 3/0/1/2; sort = selection sort ascendente (s16)rec[0] de u303.
Gather no-op demostrable: ids 0,1,5..9,0x312 tienen ITEM_DATA[id*9+5]=1
(DB real verificada) -> fase 1 de gather no colecta -> r4==0 ->
free+return @0x659d0-2. El stash (kind 3) nunca llama gather (beq
@0x65a64): escenario 2 con ids apilables 0x2c2 en el stash."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/sortall_golden_bin"

NSLOT = 8
checks = 0


def s8(v):
    return ((v & 0xff) ^ 0x80) - 0x80


def s16(v):
    return ((v & 0xffff) ^ 0x8000) - 0x8000


def sort_mirror(recs, cur, kind, gather_n):
    """replica sortItemInven; gather demostrado no-op en los ids usados."""
    count = s8(cur) if kind <= 3 else 0
    assert gather_n == count  # caller pasa (s8)cur: no-op demostrable
    recs = list(recs)
    m = 0
    while m < count:
        i = (m + 1) & 0xffff
        j = 0
        while i + j < count:
            if s16(recs[m][0]) > s16(recs[i + j][0]):
                recs[m], recs[i + j] = recs[i + j], recs[m]
            j += 1
        m += 1
    return [(s16(i), c) for (i, c) in recs], cur


SCEN = {
    0: (1, [(0x312, 1), (9, 2), (5, 3), (0x312, 4)],
        [(9, 1), (1, 2), (5, 3)], [(0x312, 2), (9, 1)],
        [(4, 1), (1, 2)]),
    1: (0, [(0x312, 1), (9, 2), (5, 3), (0x312, 4)],
        [(9, 1), (1, 2), (5, 3)], [(0x312, 2), (9, 1)],
        [(4, 1), (1, 2)]),
    2: (1, [], [], [], [(0x2c2, 1), (4, 2), (0x2c2, 3)]),
    3: (1, [(9, 1), (1, 2)], [], [], []),
}


def pad(recs):
    return list(recs) + [(0, 0)] * (NSLOT - len(recs))


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "sortall_golden.c"),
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

    for scen in range(4):
        r = subprocess.run([BIN, str(scen)], capture_output=True,
                           text=True)
        assert r.returncode == 0, (scen, r.stderr)
        lines = r.stdout.strip().split("\n")

        with_stash, mrecs, srecs, crecs, krecs = SCEN[scen]
        want = {}
        for key, recs, kind in (("M:", mrecs, 0), ("S:", srecs, 1),
                                ("C:", crecs, 2), ("K:", krecs, 3)):
            cur = (0x80 if key == "M:" and scen == 3 else
                   len(recs))
            if key == "K:" and not with_stash:
                want[key] = (pad(recs), cur)
            else:
                want[key] = sort_mirror(pad(recs), cur, kind,
                                        s8(cur))

        for ln in lines:
            tag = ln[:2]
            toks = ln[2:].split()
            got = [(int(toks[k]), int(toks[k + 1]))
                   for k in range(0, len(toks) - 1, 2)]
            cur = int(toks[-1].split("=")[1])
            wrecs, wcur = want[tag]
            assert got == wrecs, (scen, tag, got, wrecs)
            assert cur == wcur, (scen, tag, cur, wcur)
            checks += 2
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
