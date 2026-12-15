#!/usr/bin/env python3
"""Golden de searchItemFromStash @ELF 0x65708..0x65750 +
checkFullStashInven @0x65644..0x65708 + removeStashItem @0x627d8..0x62840
(u134). Espejo Python INDEPENDIENTE del port port/src/inventory.c
(inven_search_item_from_stash / inven_check_full_stash /
inven_remove_stash_item). Compila tests/inventory_golden.c + port/src
(inventory/item/question) con los modos ssearch/sfull/srm.

Fuente: desensamblado capstone + literales crudos (GOT base 0x79eb4).
Modelo verificado insn a insn:

searchItemFromStash @0x65708 (r0 = id):
  - r6 = (s8)*0x11ebc2 (count; ldr [pc] W 0x14116 @pool 0x65748 + pc
    0x65712 = 0x79828 -> 0x11ebc2; ldrb + sx @0x65712-1c).
  - r4 = *(0x7977c) = 0x11ebc4 (W 0x14060 @pool 0x6574c + pc 0x6571c).
  - for i: mientras (s8)i < (s8)count @0x6573a-40: rid = (s16)rec[i]
    (ldrh + sx @0x65722-2c); rid == id -> return arr + 0x6a*i (muls
    word @0x65732-6); agotado -> 0 @0x65742.

checkFullStashInven @0x65644 (r0 = id, r1 = n):
  - b5 = (s8)ITEM_DATA[id*9+5] (GOT 0x792e0; ldrb [r3,#5] + sx
    @0x65658-66).
  - b5 != 0 (@0x656d4): a = (s8)*0x11ebc3, b = (s8)*0x11ebc2; idioma
    asrs/lsrs/cmp/adcs/adds#2 @0x656e0-e8 -> r0 = 2 + (a<0) + (b<0) +
    ((u32)a >= (u32)b)). a == b -> carry 1 -> 3.
  - b5 == 0: cap0 = ldrh [0x11c934] @0x65674 (0x11c934 = tamano maximo
    de pila, u16, init 0x32 en initGamePlaying @0x5388e-96, leido por
    runResult @0x2709c para clampear); bl searchItemFromInven 0x6295c
    @0x65676; si != 0 bl getItemTotalCount 0x65018 @0x65690 con r0
    DESCARTADO (ASM literal); cap = (s16)cap0; q = n/cap (trunc, blx
    __divsi3 0x6e9b8 @0x6569e); rem (blx __aeabi_idivmod 0x6ea94
    @0x656a8); slots = (s8)(u8)(q + (rem != 0)) @0x656a4-c2; total =
    (s8)*0x11ebc3 + slots; return total > (s8)*0x11ebc2 ? 3 : 2
    @0x656c8-d2.

removeStashItem @0x627d8 (r0 = idx):
  - control ANTES del cuerpo (b 0x62802): mientras (idx + n) <
    (s8)*0x11ebc3 - 1 (cmp/blt @0x62816-8, cur releido cada pasada):
    memcpy(rec[idx+n], rec[idx+n+1], 0x6a) (blx PLT 0x1ad04 = memcpy,
    GOT 0x79ee4 @0x627fe).
  - cola @0x6281a-2e: si (s8)*0x11ebc3 > 0 -> *(u16*)(rec[(s8)cur-1]) =
    0xffff (strh @0x6282a; SOLO id, el count del record conserva su
    valor); *0x11ebc3 = (u8)(byte - 1) SIEMPRE (byte 0 -> 0xff).

ITEM usados (type, b5) leidos del binario (ITEM_DATA @0xeeaf0):
706 = (0x14, 0) cat 0; 713 = (0x1C, 0) cat 1; 700 = (0x16, 1) cat 0;
7 = (0x00, 1) cat 0; 644 = (0x12, 1) cat 2.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = "/tmp/inven_stash_golden_bin"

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


def mirror_ssearch(recs, count, rid):
    cnt = s8(count & 0xFF)
    arr = list(recs) + [(0, 0)] * 64
    i = 0
    while s8(i & 0xFF) < cnt:                   # @0x6573a-40
        r = arr[i] if i < len(arr) else (0, 0)
        if s16(r[0] & 0xFFFF) == s16(rid & 0xFFFF):
            return i
        i += 1
    return -1


def mirror_sfull(rid, n, count, cur, cap, nfmain, mainid):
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


def mirror_srm(recs, count, idx):
    arr = list(recs) + [(0, 0)] * 64
    cur = s8(count & 0xFF)
    n = 0
    while idx + n < cur - 1:                    # @0x62802-18
        arr[idx + n] = arr[idx + n + 1]         # memcpy 0x6a @0x627fe
        n += 1
    if cur > 0:                                 # @0x6281a-1c
        last = cur - 1
        arr[last] = (0xFFFF, arr[last][1] & 0xFFFF)     # strh @0x6282a
    newcur = (count & 0xFF) - 1                 # strb @0x6282e
    return newcur & 0xFF, arr


def run_c(mode, args):
    out = subprocess.run([BIN, mode] + [str(a) for a in args],
                         capture_output=True, text=True).stdout.strip()
    return out


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


# ---- ssearch ----------------------------------------------------------
def case_ssearch(name, recs, count, rid):
    exp = mirror_ssearch(recs, count, rid)
    got = run_c("ssearch", [rid, count] + [f"{a}:{b}" for a, b in recs])
    eq(name, str(exp), got)


case_ssearch("first", [(706, 5), (7, 1), (706, 2)], 3, 706)
case_ssearch("mid", [(7, 1), (706, 2), (713, 3)], 3, 706)
case_ssearch("last", [(7, 1), (713, 3), (706, 2)], 3, 706)
case_ssearch("notfound", [(706, 5), (7, 1)], 2, 999)
case_ssearch("empty", [], 0, 706)
case_ssearch("count_neg_s8", [(706, 5)], 0xFF, 706)     # (s8)count = -1
case_ssearch("dup_first", [(7, 1), (7, 2), (7, 3)], 3, 7)
case_ssearch("count_gt_recs", [(706, 1)], 5, 706)       # resto id 0
case_ssearch("id_neg", [(0xFFFB & 0xFFFF, 1), (706, 2)], 2, -5)

# ---- sfull ------------------------------------------------------------
def case_sfull(name, rid, n, count, cur, cap, nfmain=0, mainid=0):
    exp = mirror_sfull(rid, n, count, cur, cap, nfmain, mainid)
    got = run_c("sfull", [rid, n, count, cur, cap, nfmain, mainid])
    eq(name, str(exp), got)


case_sfull("b5_0_fit", 706, 120, 10, 5, 50)          # 5 + 3 = 8 <= 10 -> 2
case_sfull("b5_0_full", 706, 300, 10, 8, 50)         # 8 + 6 = 14 > 10 -> 3
case_sfull("b5_0_exact", 706, 250, 10, 8, 50)        # 8 + 5 = 13 > 10 -> 3
case_sfull("b5_0_zero_n", 706, 0, 10, 10, 50)        # slots 0; 10 > 10? no -> 2
case_sfull("b5_0_eq_cur_cnt", 706, 0, 7, 7, 50)      # 7 > 7 no -> 2
case_sfull("b5_0_rem_exact", 706, 100, 10, 6, 50)    # q=2 rem=0 -> 8 <= 10 -> 2
case_sfull("b5_0_cap_neg", 706, 12, 10, 5, 0xFFFB)   # cap (s16) = -5
case_sfull("b5_0_found_path", 706, 120, 10, 5, 50, 3, 706)
case_sfull("b5_1_full", 700, 1, 4, 4, 50)            # cur==cnt -> 3
case_sfull("b5_1_room", 700, 1, 4, 3, 50)            # 3 < 4 -> 2
case_sfull("b5_1_over", 700, 1, 4, 9, 50)            # 9 > 4 -> 3
case_sfull("b5_1_neg_cur", 700, 1, 0xFE, 0xFF, 50)   # a=-1 > b=-2 -> 5
case_sfull("b5_1_neg_room", 700, 1, 0xFF, 0xFE, 50)  # a=-2 <= b=-1 -> 4
case_sfull("b5_1_cat1", 713, 1, 3, 3, 50)            # b5=0 cat 1
case_sfull("b5_1_cat2", 644, 1, 3, 3, 50)            # b5=1 cat 2

# ---- srm --------------------------------------------------------------
def case_srm(name, recs, count, idx):
    exp_cur, exp_arr = mirror_srm(recs, count, idx)
    got = run_c("srm", [idx, count] + [f"{a}:{b}" for a, b in recs])
    parts = got.split()
    eq(name + ".cur", str(exp_cur), parts[0])
    want = []
    for i in range(len(recs)):
        rid, cnt = exp_arr[i]
        want.append(f"{s16(rid & 0xFFFF)}:{cnt & 0xFFFF}")
    eq(name + ".recs", " ".join(want), " ".join(parts[1:]))


case_srm("mid", [(10, 1), (11, 2), (12, 3), (13, 4)], 4, 1)
case_srm("head", [(10, 1), (11, 2), (12, 3)], 3, 0)
case_srm("tail", [(10, 1), (11, 2)], 2, 1)           # idx == cur-1
case_srm("single", [(10, 7)], 1, 0)                  # cur 1 -> 0
case_srm("count0", [], 0, 0)                         # cur 0 -> 0xff
case_srm("idx_beyond", [(10, 1), (11, 2)], 2, 5)     # sin memmove
case_srm("count_gt_recs", [(10, 1), (11, 2)], 5, 1)  # recs 2..4 = (0,0)
case_srm("keeps_cnt", [(10, 3), (11, 9)], 2, 0)      # ultimo conserva count
case_srm("four", [(1, 1), (2, 2), (3, 3), (4, 4), (5, 5)], 5, 2)

print(f"inven_stash: {checks} checks, {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
