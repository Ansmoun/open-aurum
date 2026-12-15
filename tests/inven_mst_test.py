#!/usr/bin/env python3
"""Golden de moveItemStashToInven @ELF 0x6537c..0x654dc (u136). Espejo
Python INDEPENDIENTE del port port/src/inventory.c
(inven_move_item_stash_to_inven). Compila tests/inventory_golden.c +
port/src (inventory/item/question) con el modo mst.

Fuente: desensamblado capstone + literales crudos (GOT base 0x79eb4,
verificados con script; triplos cat identicos a inven_pick):
  cat 0: max 0x123b48 (GOT 0x792f8), cur 0x123b49 (0x792e4), arr
         0x123b4a (0x792e8)
  cat 1: max 0x122e06 (GOT 0x794a8), cur 0x122e07 (0x794ac), arr
         0x122e08 (0x7961c)
  cat 2: max 0x120644 (GOT 0x79310), cur 0x120645 (0x794b0), arr
         0x120646 (0x79314)

moveItemStashToInven @0x6537c (r0 = idx):
  - rec = 0x11ebc4 + 0x6a*idx @0x65386-90; *0x10ea58 = rec @0x65398
    (GOT 0x79624) ANTES de los gates; id = (s16)rec[0] @0x6539a-aa;
    count = (s16)rec[2] @0x6539c-a0.
  - idx < 0 -> 0 @0x653a2-6; id < 0 -> 1 @0x653ae-b2.
  - cat = getItemInvenType bl 0x62930 @0x653b6 (tabla @0x779e8 via
    ITEM_DATA[id*9], GOT 0x792e0); 1/2/0 eligen triplo; otro -> 0
    @0x653c6-8.
  - checkFullInven bl 0x65074 @0x65416 != 2 -> 0 @0x6541a-1c.
  - b5 = (s8)ITEM_DATA[id*9+5] @0x6541e-2e.
    b5 == 0: ret = putItemToInven(id, count, 0) bl 0x65178 @0x65438;
    return (ret == 0) via rsbs/adcs @0x6543c-3e (cur SIN tocar).
    b5 != 0: empty = fn_627ae(arr, (s8)max) bl 0x627ae @0x6544a; < 0 ->
    0 @0x6544e-50; setItem(rec[empty], id, (s8)(*0x10ea58)[0x12]) bl
    0x64230 @0x65468; memcpy(rec[empty], rec_stash, 0x6a) blx PLT
    0x1ad04 @0x65472 SOBREESCRIBE el record; *cur = (u8)(*cur+1)
    @0x65476-9c solo en la cat elegida; return 1 @0x6549e.

Reutiliza los espejos verificados de tests/inventory_test.py
(mirror_type / mirror_check_full / mirror_put / item_set_bytes).
Precondicion del golden: stash con vacios id 0xffff; categorias con
max 10, cur 3 y un hueco dentro de [0,cur). DESVIO: setItem weapon
(getWeaponItemType != -1) llama setItemLevel @0x73bb0 (PENDIENTE,
no-op): goldens solo ids no-weapon (706/713 b5=0, 700/644 b5=1).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/inven_mst_golden_bin"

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


def run_c(*args):
    out = subprocess.run([BIN] + [str(a) for a in args],
                         capture_output=True, text=True).stdout.strip()
    return out


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


MAXV = 10
CURV = 3
# (id, cnt) por slot 0..3 de cada categoria (estado fijo del golden mst)
SEED = {
    0: [(700, 2), (0xFFFF, 0), (713, 1), (0, 0)],
    1: [(713, 2), (700, 1), (0xFFFF, 0), (0, 0)],
    2: [(644, 1), (0xFFFF, 0), (706, 1), (0, 0)],
}


def seed_cat(cat):
    slots = bytearray(112 * 0x6A)
    for i, (rid, cnt) in enumerate(SEED[cat]):
        struct.pack_into("<Hh", slots, i * 0x6A,
                         rid & 0xFFFF, cnt)
    return slots


def mirror_mst(idx, seeds):
    stash = [(0xFFFF, 0)] * 64
    for i, (r, c) in enumerate(seeds):
        stash[i] = (r & 0xFFFF, c & 0xFFFF)
    if idx >= len(stash) or idx < 0:
        return None
    rec = stash[idx]
    idv = struct.unpack("<h", struct.pack("<H", rec[0]))[0]
    cntv = struct.unpack("<h", struct.pack("<H", rec[1]))[0]
    if idv < 0:
        return 1, None
    cat = IT.mirror_type(idv)
    if cat not in (0, 1, 2):
        return 0, None
    slots = seed_cat(cat)
    if IT.mirror_check_full(idv, cntv, MAXV, CURV, slots) != 2:
        return 0, (cat, slots, CURV)
    b5 = struct.unpack_from("<b", IT.ITEM_DATA, idv * 9 + 5)[0]
    if b5 == 0:
        ret, curf, _hook = IT.mirror_put(idv, cntv, 0, MAXV, CURV,
                                         slots)
        cur_final = curf if ret == 0 else CURV
        return (1 if ret == 0 else 0), (cat, slots, cur_final)
    empty = -1
    for k in range(MAXV):
        rid = struct.unpack_from("<h", slots, k * 0x6A)[0]
        if rid < 0:
            empty = k
            break
    if empty < 0:
        return 0, (cat, slots, CURV)
    for off, val in IT.item_set_bytes(idv, 0):
        slots[empty * 0x6A + off] = val
    for j in range(0x6A):
        slots[empty * 0x6A + j] = 0
    struct.pack_into("<hh", slots, empty * 0x6A, rec[0], rec[1])
    return 1, (cat, slots, CURV + 1)


def case_mst(name, idx, seeds):
    exp = mirror_mst(idx, seeds)
    got = run_c("mst", idx, len(seeds),
                *[f"{a}:{b}" for a, b in seeds])
    parts = got.split()
    if exp is None:
        eq(name + ".ub", "NO_UB", parts[0])
        return
    ret, st = exp
    eq(name + ".ret", str(ret), parts[0])
    if st is None:
        return
    cat, slots, cur_final = st
    curs = [CURV, CURV, CURV]
    curs[cat] = cur_final
    eq(name + ".curs", " ".join(str(c) for c in curs),
       " ".join(parts[1:4]))
    want = []
    for c in range(3):
        for i in range(4):
            if c == cat:
                rid, cnt = struct.unpack_from("<Hh", slots, i * 0x6A)
            else:
                rid, cnt = SEED[c][i]
            rid = struct.unpack("<h", struct.pack("<H",
                                                 rid & 0xFFFF))[0]
            want.append(f"{rid}:{cnt & 0xFFFF}")
    eq(name + ".recs", " ".join(want), " ".join(parts[4:]))


# cat 0 (main): 706 type 0x14 -> tab[2]=0; 700 type 0x16 -> tab[4]=0
case_mst("stack_main", 0, [(706, 5)])
case_mst("nonstack_main", 0, [(700, 2)])
case_mst("gate_full_main", 0, [(700, 9)])       # 3 + 9 > 10 -> 0
case_mst("merge_main", 0, [(706, 5), (700, 1)])  # idx 1: 700 no apilable
# cat 1 (stuff): 713 type 0x1c -> tab[10]=1
case_mst("stack_stuff", 0, [(713, 3)])           # merge con 713:2
case_mst("nonstack_main2", 0, [(700, 1), (713, 3)])
# cat 2 (card): 644 type 0x12 -> tab[0]=2
case_mst("nonstack_card", 0, [(644, 1)])
case_mst("card_from_idx1", 1, [(706, 1), (644, 2)])
# gates
case_mst("id_neg", 0, [(0xFFFB & 0xFFFF, 1)])    # -> 1, sin estado
case_mst("empty_slot_rec", 0, [(706, 0)])        # count 0 apilable

print(f"inven_mst: {checks} checks, {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
