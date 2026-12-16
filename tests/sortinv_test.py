#!/usr/bin/env python3
"""Golden de sortItemInven 0x65a40 (u303). Espejo independiente desde el
asm: selection sort ascendente sobre (s16)rec[0] con swap de records
0x6a cuando elem_m > elem_ij (ldrsh @0x65ad6/da, cmp/ble @0x65adc-de);
count SE RELEE de la global de la categoria (jt uqi @0x6e990 tabla
{02,04,06,08} @0x65a7c -> 0x123b49/0x122e07/0x120645/0x11ebc3, kind>3
-> 0 por bhi @0x65a74); indices paralelos u16 (no observables, se
liberan). El count de la global nunca cambia (el sort no escribe
globals). NOTA u304: el caller real pasa gather_n = (s8)count actual;
aqui gather_n es arbitrario con ids no apilables (gather no-op
demostrable por ITEM_DATA[id*9+5]=1)."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/sortinv_golden_bin"

NSLOT = 8
checks = 0


def s8(v):
    return ((v & 0xff) ^ 0x80) - 0x80


def s16(v):
    return ((v & 0xffff) ^ 0x8000) - 0x8000


def mirror(recs, cur, kind, gather_n):
    """recs: lista de 8 (id, cnt); devuelve (recs, cur) tras el asm."""
    if kind > 3:
        count = 0
    else:
        count = s8(cur)
    if kind not in (3,) and not kind > 3 and gather_n > 0:
        # esc. 8: ids 5..9 con ITEM_DATA[id*9+5]=1 (no apilables, verificado
        # contra la DB real del port) -> gather no colecta nada y sale por
        # r4==0 -> MC_knlFree + return @0x659d0-2: no-op demostrable.
        for (rid, _c) in recs[:5]:
            if rid in (5, 6, 7, 8, 9):
                continue
            raise AssertionError("escenario con gather no modelado aqui")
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
    0: (0, 0, 5, [(5, 1), (0xfffe, 2), (5, 3), (0, 4), (3, 5)] +
        [(0, 0)] * 3),
    1: (1, 0, 3, [(9, 1), (1, 2), (9, 3)] + [(0, 0)] * 5),
    2: (2, 0, 2, [(7, 1), (0xffff, 2)] + [(0, 0)] * 6),
    3: (3, 3, 3, [(0x2c2, 1), (4, 2), (0x2c2, 3)] + [(0, 0)] * 5),
    4: (7, 3, 3, [(9, 1), (1, 2), (5, 3)] + [(0, 0)] * 5),
    5: (0, 0, 0x80, [(9, 1)] + [(0, 0)] * 7),
    6: (0, 0, 4, [(2, 1), (3, 2), (2, 3), (1, 4)] + [(0, 0)] * 4),
    7: (0, 0, 4, [(0, 0), (0, 0), (7, 9), (0, 0)] + [(0, 0)] * 4),
    8: (0, 5, 3, [(9, 1), (8, 2), (7, 3), (6, 4), (5, 5)] +
        [(0, 0)] * 3),
    9: (0, 0, 1, [(4, 2)] + [(0, 0)] * 7),
    10: (0, 0, 5, [(0x2c2, 1), (0x2c2, 2), (0x2c2, 3), (0x2c2, 4),
                   (0x2c2, 5)] + [(0, 0)] * 3),
}


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "sortinv_golden.c"),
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

    for scen in range(11):
        r = subprocess.run([BIN, str(scen)], capture_output=True,
                           text=True)
        assert r.returncode == 0, (scen, r.stderr)
        lines = r.stdout.strip().split("\n")
        got = [tuple(int(x) for x in ln.split())
               for ln in lines[0].split("  ") if ln.strip()]
        got = []
        toks = lines[0].split()
        for k in range(0, len(toks), 2):
            got.append((int(toks[k]), int(toks[k + 1])))
        cur = int(lines[1].split("=")[1])

        kind, gather_n, cur0, recs0 = SCEN[scen]
        want, want_cur = mirror(recs0, cur0, kind, gather_n)
        assert got == [tuple(x) for x in want], (scen, got, want)
        assert cur == want_cur, (scen, cur, want_cur)
        checks += 2
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
