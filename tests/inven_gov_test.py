#!/usr/bin/env python3
"""Golden de gatherOverlapItem @ELF 0x65964..0x65a3c (u137). Espejo
Python INDEPENDIENTE del port port/src/inventory.c
(inven_gather_overlap_item). Compila tests/inventory_golden.c + port/src
(inventory/item/question) con el modo gov.

Fuente: desensamblado capstone + literales crudos (GOT base 0x79eb4,
ITEM_DATA via literal W 0x13948 @0x65a3c + pc 0x65998 = 0x792e0).

gatherOverlapItem @0x65964 (r0 = arr, r1 = n):
  - n <= 0 -> return @0x65968-6a.
  - entries = malloc(6*n) blx 0x1acb0 @0x65974; memset 0xff blx 0x1ad10
    @0x65980.
  - Fase 1 @0x65984-ce: para i en [0,n): id = (s16)rec[0] @0x65992;
    b5 = (s8)ITEM_DATA[id*9+5] @0x65996-a4; b5 != 0 -> saltar; b5 == 0 ->
    entry r4 = (idx u16 = i @0x659b2, id u16 @0x659ba, count u16
    @0x659c0); r4 = (u16)(r4+1) @0x659b6-be.
  - r4 == 0 -> free bl 0x6bfc4 @0x65a34 y return @0x659d0-2.
  - Fase 2 @0x659d4-a2 DESCENDENTE (entry r4-1 .. 0): id = (s16)e[2..3],
    count = (s16)e[4..5], idx = (s8)e[0]; removeItemFromInvenUseIdx(id,
    count, idx) bl 0x62f88 @0x65a02 — opera sobre la array de la
    CATEGORIA del id (getItemInvenType interno), NO sobre arr.
  - Fase 3 @0x65a0c-30 ASCENDENTE: putItemToInven(id, count, 0) bl
    0x65178 @0x65a24.
  - Cola: free bl 0x6bfc4 @0x65a34.

El espejo modela removeItemFromInvenUseIdx @0x62f88 (port u108):
idx<0/id<0 -> 0; rec = arr_cat[idx]; rid != id -> 0; b5==0 -> rest =
(u16)(cnt-n) escrito en rec[2], (s16)rest <= 0 -> rec[2] = 0 y
removeCopyItem (compactacion izquierda en [idx,cur) + id 0xffff en
rec[cur-1] conservando count + cur-1); b5!=0 -> removeCopyItem directo.
Reutiliza mirror_type/mirror_put/item_set_bytes de inventory_test.py.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/inven_gov_golden_bin"

sys.path.insert(0, TESTS)
sys.path.insert(0, os.path.join(ROOT, "tools"))
import inventory_test as IT

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(TESTS, "inventory_golden.c"),
                     os.path.join(SRC, "inventory.c"),
                     os.path.join(SRC, "item.c"),
                     os.path.join(SRC, "question.c"),
                     os.path.join(SRC, "rng.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
if cc.stderr.strip():
    print("WARNINGS:", cc.stderr)
    sys.exit(1)

MAXV = 10
STUFF_SEED = [(713, 2), (700, 1), (0, 0), (0, 0)]
CARD_SEED = [(644, 1), (0, 0), (0, 0), (0, 0)]
STUFF_CUR = 2
CARD_CUR = 1


def run_c(*args):
    return subprocess.run([BIN] + [str(a) for a in args],
                          capture_output=True, text=True).stdout.strip()


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def s16(v):
    return v - 0x10000 if v > 0x7FFF else v


def seed_slots(recs):
    slots = bytearray(112 * 0x6A)
    for i, (rid, cnt) in enumerate(recs):
        struct.pack_into("<Hh", slots, i * 0x6A, rid & 0xFFFF, cnt)
    return slots


def mirror_remove_use_idx(slots3, curs3, idv, n, idx):
    """removeItemFromInvenUseIdx @0x62f88 sobre slots3[cat] (112 recs)."""
    if idx < 0 or idv < 0:
        return
    cat = IT.mirror_type(idv)
    if cat not in (0, 1, 2):
        return
    arr = slots3[cat]
    base = idx * 0x6A
    rid = s16(struct.unpack_from("<H", arr, base)[0])
    if rid != idv:
        return
    b5 = struct.unpack_from("<b", IT.ITEM_DATA, idv * 9 + 5)[0]
    cnt = struct.unpack_from("<H", arr, base + 2)[0]
    if b5 == 0:
        rest = (cnt - n) & 0xFFFF
        struct.pack_into("<H", arr, base + 2, rest)
        if s16(rest) <= 0:
            struct.pack_into("<H", arr, base + 2, 0)
            compact(slots3, curs3, cat, idx)
    else:
        compact(slots3, curs3, cat, idx)


def compact(slots3, curs3, cat, idx):
    """removeCopyItem @0x62d60 fase 2 + cola (cur = curs3[cat])."""
    cur = curs3[cat]
    arr = slots3[cat]
    for i in range(idx, cur - 1):
        arr[i * 0x6A:(i + 1) * 0x6A] = arr[(i + 1) * 0x6A:(i + 2) * 0x6A]
    if cur > 0:
        struct.pack_into("<H", arr, (cur - 1) * 0x6A, 0xFFFF)
        curs3[cat] = cur - 1


def mirror_gov(recs):
    slots3 = [seed_slots(recs), seed_slots(STUFF_SEED),
              seed_slots(CARD_SEED)]
    curs3 = [len(recs), STUFF_CUR, CARD_CUR]
    ents = []
    for i, (rid, cnt) in enumerate(recs):
        idv = s16(rid & 0xFFFF)
        if idv < 0:
            continue
        b5 = struct.unpack_from("<b", IT.ITEM_DATA, idv * 9 + 5)[0]
        if b5 != 0:
            continue
        ents.append((i, rid & 0xFFFF, cnt & 0xFFFF))
    for idx, rid, cnt in reversed(ents):
        mirror_remove_use_idx(slots3, curs3, s16(rid), cnt, idx)
    for idx, rid, cnt in ents:
        ret, curf, _h = IT.mirror_put(s16(rid), cnt, 0, MAXV,
                                      curs3[IT.mirror_type(s16(rid))],
                                      slots3[IT.mirror_type(s16(rid))])
        if ret == 0:
            curs3[IT.mirror_type(s16(rid))] = curf
    return curs3, slots3


def fmt(recs_slots, nrec):
    out = []
    for i in range(nrec):
        rid, cnt = struct.unpack_from("<Hh", recs_slots, i * 0x6A)
        out.append(f"{s16(rid)}:{cnt & 0xFFFF}")
    return " ".join(out)


def case_gov(name, recs):
    curs3, slots3 = mirror_gov(recs)
    got = run_c("gov", len(recs), *[f"{a}:{b}" for a, b in recs])
    parts = got.split()
    eq(name + ".curs", " ".join(str(c) for c in curs3),
       " ".join(parts[0:3]))
    eq(name + ".main", fmt(slots3[0], 6), " ".join(parts[3:9]))
    eq(name + ".stuff", fmt(slots3[1], 4), " ".join(parts[9:13]))
    eq(name + ".card", fmt(slots3[2], 4), " ".join(parts[13:17]))


case_gov("merge2", [(706, 3), (700, 1), (706, 2)])
case_gov("none", [(700, 1)])
case_gov("single", [(706, 4)])
case_gov("cat_quirk", [(713, 2), (706, 1)])
case_gov("dups3", [(706, 1), (706, 1), (706, 1), (700, 2)])
case_gov("nonstack", [(700, 1), (700, 2)])

print(f"inven_gov: {checks} checks, {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
