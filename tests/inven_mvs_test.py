#!/usr/bin/env python3
"""Golden de moveItemInvenToStash @ELF 0x65750..0x65965 (u135). Espejo
Python INDEPENDIENTE del port port/src/inventory.c
(inven_move_item_inven_to_stash). Compila tests/inventory_golden.c +
port/src (inventory/item/question) con el modo mvs.

Fuente: desensamblado capstone + literales crudos (GOT base 0x79eb4).

moveItemInvenToStash @0x65750 (r0 = arr inven, r1 = idx):
  - rec = arr + 0x6a*idx ([sp,#8] @0x6575a-e); *0x10ea58 = rec (str @0x65768,
    GOT 0x79624).
  - id = (s16)rec[0] (ldrsh @0x6576e); count = (s16)rec[2] ([sp,#0x10]
    @0x65778-80).
  - id < 0 -> 1 (r4 = 1 @0x65764; cmp/blt @0x65772-6).
  - checkFullStashInven bl 0x65644 @0x65782; != 2 -> 0 (r4 = 0 @0x65786).
  - b5 = (s8)ITEM_DATA[id*9+5] -> [sp,#4] @0x6578e-9e (GOT 0x792e0).
  - b5 != 0 -> NO apilable @0x658f8: empty = find_empty(stash, (s8)*0x11ebc3)
    bl 0x627ae @0x65906; < 0 -> 0 (blt @0x6590c); setItem(rec[empty], id,
    (s8)(*0x10ea58)[0x12]) bl 0x64230 @0x65922; memcpy(rec[empty], rec,
    0x6a) blx PLT 0x1ad04 = memcpy (GOT 0x79ee4) @0x6592c SOBREESCRIBE el
    record completo (el setItem queda tapado); *0x11ebc3 += 1 @0x65930-8;
    return 1 @0x6593a.
  - b5 == 0 -> apilable @0x657a6: stackmax = (u16)*0x11c934 (ldrh @0x657ac,
    GOT 0x795ac); hit = searchItemFromStash(id) bl 0x65708 @0x657b0.
    hit != 0 (merge) @0x658ea: k = 0; mientras (s16)k < count @0x658ea-f4:
      e = itemCountPlusIdx(stash, (s8)*0x11ebc3, id) bl 0x65144 @0x658a4;
      rid = (s16)[stash + 0x6a*e] (ldrsh @0x658ac);
      rid >= 0 (bge @0x658b0->0x658dc): *(u16*)(rec+2) += 1 @0x658de-82;
      si no @0x658b2: empty = find_empty bl 0x627ae @0x658ba; setItem
      (count = 1, SIN overwrite posterior) bl 0x64230 @0x658cc;
      *0x11ebc3 += 1 @0x658d0-d8; k++ @0x658e4-8; return 1 @0x6593a.
    hit == 0 @0x657c2: q = (s8)(count / (s16)stackmax) blx __divsi3 0x6e9b8
      @0x657cc (sx @0x657d0-4); q > 0 @0x657d6-8: empty = find_empty
      bl 0x627ae @0x657ea UNA vez; j = 0 (r4 reutilizado); loop @0x657fa:
      empty + j < 0 -> 0 (adds/bpl @0x657fc-fe -> 0x6593e); setItem
      (rec[empty+j], id, (s8)(*0x10ea58)[0x12]) bl 0x64230 @0x65812;
      *(u16*)(rec[empty+j]+2) = stackmax (ldrh @0x65828 + strh @0x6582a);
      *0x11ebc3 += 1 @0x6582c-34; j++ @0x65826; mientras (s8)j < q
      @0x65836-3c. Resto @0x65840: rem = __aeabi_idivmod(count,
      (s16)stackmax) blx 0x6ea94 @0x65844; rem = (u16)rem @0x65848-4a;
      (s16)rem <= 0 -> 1 (r4 = 1 @0x65852); empty2 = find_empty
      bl 0x627ae @0x6586c; < 0 -> 0 (cmp/blt @0x65870-2); setItem
      bl 0x64230 @0x65886; *(u16*)(rec[empty2]+2) = rem strh @0x6588e;
      *0x11ebc3 += 1 @0x65930-8; return 1.

Precondicion del golden: slots vacios del stash con id 0xffff (el estado
que deja removeStashItem @0x6282a); los casos cubren tambien vacios en 0
(find_empty falla -> 0). DESVIO: setItem weapon (getWeaponItemType != -1)
llama setItemLevel @0x73bb0 (PENDIENTE, no-op en el port): goldens solo con
ids no-weapon (706 b5=0, 713 b5=0, 700 b5=1, 644 b5=1; evitado id 7).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = "/tmp/inven_mvs_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(ROOT, "tests", "inventory_golden.c"),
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


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    return v - 0x10000 if v > 0x7FFF else v


def trunc_div(n, d):
    q = abs(n) // abs(d)
    if (n < 0) != (d < 0):
        q = -q
    return q


def mirror_check_full(rid, n, count, cur, cap):
    b5 = s8(ITEM_DATA[rid * 9 + 5])
    if b5 != 0:
        a = s8(cur & 0xFF)
        b = s8(count & 0xFF)
        return 2 + (1 if a < 0 else 0) + (1 if b < 0 else 0) + \
            (1 if (a & 0xFFFFFFFF) >= (b & 0xFFFFFFFF) else 0)
    capv = s16(cap & 0xFFFF)
    q = trunc_div(n, capv)
    rem = n - q * capv
    r4 = q & 0xFF
    if rem != 0:
        r4 = (q + 1) & 0xFF
    total = s8(cur & 0xFF) + s8(r4)
    return 3 if total > s8(count & 0xFF) else 2


def mirror_mvs(rid, rcnt, p12, scount, scur, smax, seeds):
    arr = [(0xFFFF, 0)] * 64                   # vacios id 0xffff
    for i, (r, c) in enumerate(seeds):
        arr[i] = (r & 0xFFFF, c & 0xFFFF)
    count_b = scount & 0xFF
    cur_b = scur & 0xFF
    stackmax = smax & 0xFFFF
    inven_rec = (rid & 0xFFFF, rcnt & 0xFFFF)
    idv = s16(inven_rec[0])
    cntv = s16(inven_rec[1])

    def find_empty():
        i = 0
        while s8(i & 0xFF) < s8(cur_b):
            if s16(arr[i][0]) < 0:
                return i
            i += 1
        return -1

    def item_set(slot):
        arr[slot] = (idv & 0xFFFF, 1)           # count = 1 @0x64230 f_02

    if idv < 0:                                 # @0x65772-6
        return 1, cur_b, arr
    if mirror_check_full(idv, cntv, count_b, cur_b,
                         stackmax) != 2:        # bl 0x65644 @0x65782
        return 0, cur_b, arr
    b5 = s8(ITEM_DATA[idv * 9 + 5])             # @0x6578e-9e
    if b5 != 0:                                 # @0x658f8
        e = find_empty()                        # bl 0x627ae @0x65906
        if e < 0:
            return 0, cur_b, arr
        arr[e] = inven_rec                      # memcpy 0x6a @0x6592c
        return 1, (cur_b + 1) & 0xFF, arr
    hit = -1                                    # searchItemFromStash 0x65708
    i = 0
    while s8(i & 0xFF) < s8(count_b):
        if s16(arr[i][0]) == idv:
            hit = i
            break
        i += 1
    if hit >= 0:                                # merge @0x658ea
        k = 0
        while s16(k & 0xFFFF) < cntv:
            e = -1
            i = 0                               # itemCountPlusIdx 0x65144
            while s8(i & 0xFF) < s8(cur_b):
                if s16(arr[i][0]) == idv and s16(arr[i][1]) <= 0x31:
                    e = i
                    break
                i += 1
            if e < 0:
                i = 0                           # fallback find_empty
                while s8(i & 0xFF) < s8(cur_b):
                    if s16(arr[i][0]) < 0:
                        e = i
                        break
                    i += 1
                else:
                    e = -1
            rid2 = s16(arr[e][0])               # ldrsh @0x658ac
            if rid2 >= 0:                       # bge @0x658b0
                arr[e] = (arr[e][0], (arr[e][1] + 1) & 0xFFFF)
            else:                               # @0x658b2
                em = find_empty()
                if em < 0:
                    raise AssertionError("caso UB: rec[-1]")
                item_set(em)                    # count = 1
                cur_b = (cur_b + 1) & 0xFF
            k += 1
        return 1, cur_b, arr
    q = s8(trunc_div(cntv, s16(stackmax)) & 0xFF)   # blx 0x6e9b8 @0x657cc
    if q > 0:                                   # @0x657d6-8
        empty = find_empty()                    # bl 0x627ae @0x657ea
        j = 0
        while True:
            if empty + j < 0:                   # adds/bpl @0x657fc-fe
                return 0, cur_b, arr
            item_set(empty + j)
            arr[empty + j] = (idv & 0xFFFF, stackmax)   # strh @0x6582a
            cur_b = (cur_b + 1) & 0xFF
            j += 1
            if s8(j & 0xFF) >= q:
                break
    rem = cntv - trunc_div(cntv, s16(stackmax)) * s16(stackmax)
    rem &= 0xFFFF                               # @0x65848-4a
    if s16(rem) <= 0:                           # @0x65852-6
        return 1, cur_b, arr
    e2 = find_empty()                           # bl 0x627ae @0x6586c
    if e2 < 0:
        return 0, cur_b, arr
    item_set(e2)
    arr[e2] = (idv & 0xFFFF, rem)               # strh @0x6588e
    return 1, (cur_b + 1) & 0xFF, arr


def run_c(mode, args):
    out = subprocess.run([BIN, mode] + [str(a) for a in args],
                         capture_output=True, text=True).stdout.strip()
    return out


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def case_mvs(name, rid, rcnt, p12, scount, scur, smax, seeds):
    ret, cur, arr = mirror_mvs(rid, rcnt, p12, scount, scur, smax, seeds)
    got = run_c("mvs", [0, rid, rcnt, p12, scount, scur, smax, len(seeds)] +
                [f"{a}:{b}" for a, b in seeds])
    parts = got.split()
    eq(name + ".ret", str(ret), parts[0])
    eq(name + ".cur", str(cur), parts[1])
    want = []
    for i in range(10):
        r, c = arr[i]
        want.append(f"{s16(r & 0xFFFF)}:{c & 0xFFFF}")
    eq(name + ".recs", " ".join(want), " ".join(parts[2:]))


# ---- merge (hit != 0) --------------------------------------------------
# find_empty / itemCountPlusIdx solo escanean [0, (s8)cur): los huecos
# (id 0xffff) deben estar dentro de cur; checkFullStashInven exige
# (s8)cur + slots <= (s8)count.
case_mvs("merge1", 706, 1, 7, 3, 1, 50, [(706, 5), (700, 1), (0xFFFF, 0)])
case_mvs("merge3", 706, 3, 7, 3, 1, 50, [(706, 5), (700, 1), (0xFFFF, 0)])
case_mvs("merge_to_31", 706, 1, 7, 3, 1, 50, [(706, 0x30), (700, 1)])
case_mvs("merge_newslot", 706, 2, 7, 3, 2, 50,
         [(706, 0x31), (0xFFFF, 0), (713, 2)])
case_mvs("merge_cnt0", 706, 0, 7, 2, 1, 50, [(706, 5), (0xFFFF, 0)])
case_mvs("merge_cur_gt", 706, 1, 7, 5, 3, 50,
         [(706, 1), (700, 2), (0xFFFF, 0)])

# ---- pila completa (hit == 0) -------------------------------------------
case_mvs("stack_q2", 706, 100, 7, 5, 2, 50, [(700, 1), (0xFFFF, 0)])
case_mvs("stack_exact", 706, 100, 7, 5, 2, 50, [(0xFFFF, 0), (0xFFFF, 0)])
case_mvs("stack_rem", 706, 120, 7, 5, 2, 50, [(0xFFFF, 0), (0xFFFF, 0)])
case_mvs("stack_q0", 706, 10, 7, 3, 2, 50, [(0xFFFF, 0), (0xFFFF, 0)])
case_mvs("stack_q1", 713, 60, 7, 4, 2, 50, [(0xFFFF, 0), (0xFFFF, 0)])
case_mvs("stack_noempty", 706, 50, 7, 2, 1, 50, [(700, 1)])
case_mvs("rem_noempty", 706, 10, 7, 3, 2, 50, [(700, 1), (700, 1)])

# ---- no apilable (b5 != 0) ----------------------------------------------
case_mvs("nonstack", 700, 1, 9, 3, 2, 50, [(706, 5), (0xFFFF, 0)])
case_mvs("nonstack_644", 644, 4, 9, 3, 2, 50, [(706, 5), (0xFFFF, 0)])
case_mvs("nonstack_no_room", 700, 1, 9, 3, 2, 50, [(706, 5), (713, 2)])

# ---- gates ---------------------------------------------------------------
case_mvs("id_neg", 0xFFFB & 0xFFFF, 1, 7, 2, 1, 50, [(706, 5)])
case_mvs("full_gate", 706, 100, 7, 1, 0, 50, [(0xFFFF, 0)])
case_mvs("zero_empties", 706, 100, 7, 5, 2, 50,
         [(700, 1), (700, 1)] + [(0, 0)] * 8)
case_mvs("merge_zero_empties", 706, 1, 7, 3, 1, 50,
         [(706, 0x31)] + [(0, 0)] * 9)

print(f"inven_mvs: {checks} checks, {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
