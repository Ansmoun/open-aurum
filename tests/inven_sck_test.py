#!/usr/bin/env python3
"""Golden de checkBlockSocketItem @ELF 0x642d0..0x64316 y
checkEmptySocketItem @ELF 0x64320..0x64366 (u140). Espejo Python
INDEPENDIENTE del port port/src/item.c (item_check_block_socket /
item_check_empty_socket). Compila tests/inventory_golden.c + port/src
(inventory/item/question) con el modo sck.

Fuente: desensamblado capstone.
checkBlockSocketItem @0x642d0: rec == NULL -> 0 (subs/beq @0x642d4-6);
id = (s16)rec[0] (ldrsh @0x642dc); checkEquipItem((s8)ITEM_DATA[id*9])
bl 0x63b3c @0x642e8, beq 0x64314 -> 0; sockets = (s8)rec[4] (ldrsb
@0x64304); lim = (s16)ITEM_OPTION_DATA[id*0x1a + 0x18] (muls 0x1a
@0x642f8, GOT 0x795f0 -> 0xe7bc2, ldrsh [r3,0x18] @0x64308); r0 = 1
@0x642fe, cmp/blt @0x6430a-c -> 1 si sockets < lim, si no 0 (movs
@0x6430e); retorno (u8) @0x64310-2.

checkEmptySocketItem @0x64320: rec == NULL -> 0; id < 0 -> 0 (cmp/blt
@0x6432e-30); checkEquipItem == 0 -> 0 (bl 0x63b3c @0x6433e); n =
(s8)rec[4] (ldrsb @0x64348); loop b cond 0x6435a (cmp r3,r2; blt
0x6434e): adds r4,#2 + ldrsh r1,[r4,#4] -> slot = (s16)rec[6 + 2k];
slot < 0 -> return 1 (blt 0x64362 @0x64356); agotado -> 0 (movs
@0x6435e).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/inven_sck_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
ITEM_OPTION_DATA = elf.read(0xE7BC2, 868 * 0x1A)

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
    return int(out)


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v > 0x7FFF else v


def mirror_check_equip(item_type):
    return 1 if (item_type & 0xFF) <= 0x10 else 0


def mirror_cbs(rec):
    if rec is None:
        return 0
    item_id = s16(rec[0] | (rec[1] << 8))
    if mirror_check_equip(ITEM_DATA[item_id * 9]) == 0:
        return 0
    sockets = s8(rec[4])
    off = item_id * 0x1A
    lim = s16(ITEM_OPTION_DATA[off + 0x18] |
              (ITEM_OPTION_DATA[off + 0x19] << 8))
    return 1 if sockets < lim else 0


def mirror_ces(rec):
    if rec is None:
        return 0
    item_id = s16(rec[0] | (rec[1] << 8))
    if item_id < 0:
        return 0
    if mirror_check_equip(ITEM_DATA[item_id * 9]) == 0:
        return 0
    n = s8(rec[4])
    for k in range(n):
        slot = s16(rec[6 + 2 * k] | (rec[7 + 2 * k] << 8))
        if slot < 0:
            return 1
    return 0


def rec_bytes(item_id, sockets=0, slots=()):
    b = bytearray(0x40)
    for i in range(len(b)):
        b[i] = 0x55
    b[0] = item_id & 0xFF
    b[1] = (item_id >> 8) & 0xFF
    b[4] = sockets & 0xFF
    for k, v in enumerate(slots):
        b[6 + 2 * k] = v & 0xFF
        b[7 + 2 * k] = (v >> 8) & 0xFF
    return bytes(b)


def find_id(pred):
    for item_id in range(868):
        if pred(item_id):
            return item_id
    raise AssertionError("sin id para el caso")


EQUIP = lambda item_id: (ITEM_DATA[item_id * 9] & 0xFF) <= 0x10
NOEQUIP = lambda item_id: (ITEM_DATA[item_id * 9] & 0xFF) > 0x10


def cbs_lim(item_id):
    off = item_id * 0x1A
    return s16(ITEM_OPTION_DATA[off + 0x18] |
               (ITEM_OPTION_DATA[off + 0x19] << 8))


# --- checkBlockSocketItem ---

id_ne = find_id(NOEQUIP)
case = ("cbs_no_equip", rec_bytes(id_ne, sockets=9))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

id_lt = find_id(lambda item_id: EQUIP(item_id) and cbs_lim(item_id) == 3)
case = ("cbs_below", rec_bytes(id_lt, sockets=2))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

id_eq = find_id(lambda item_id: EQUIP(item_id) and cbs_lim(item_id) == 3)
case = ("cbs_equal", rec_bytes(id_eq, sockets=3))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

id_gt = find_id(lambda item_id: EQUIP(item_id) and cbs_lim(item_id) == 3)
case = ("cbs_above", rec_bytes(id_gt, sockets=5))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

id_neg_lim = find_id(lambda item_id: EQUIP(item_id) and cbs_lim(item_id) == -1)
case = ("cbs_neg_lim", rec_bytes(id_neg_lim, sockets=0))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

case = ("cbs_neg_lim_neg_sockets", rec_bytes(id_neg_lim, sockets=0xFF))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

id_zero = find_id(EQUIP)
case = ("cbs_id0_sockets0", rec_bytes(id_zero, sockets=0))
eq(case[0], mirror_cbs(case[1]), run_c("sck", "cbs", *case[1]))

# --- checkEmptySocketItem ---

case = ("ces_neg_id", rec_bytes(0xFFFF, sockets=3))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_no_equip", rec_bytes(id_ne, sockets=2, slots=(-1, -1)))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_empty_first", rec_bytes(id_zero, sockets=1, slots=(-1,)))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_empty_second",
        rec_bytes(id_zero, sockets=2, slots=(3, -1)))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_full", rec_bytes(id_zero, sockets=2, slots=(0, 7)))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_zero_sockets", rec_bytes(id_zero, sockets=0))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_neg_sockets", rec_bytes(id_zero, sockets=0x80))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_three_mixed",
        rec_bytes(id_zero, sockets=3, slots=(5, -2, 9)))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

case = ("ces_zero_slot_counts",
        rec_bytes(id_zero, sockets=3, slots=(0, 0, 0)))
eq(case[0], mirror_ces(case[1]), run_c("sck", "ces", *case[1]))

print(f"inven_sck {checks} checks {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA:", f)
sys.exit(1 if FAILS else 0)
