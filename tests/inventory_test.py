#!/usr/bin/env python3
"""Golden de inventory.c (getItemInvenType/searchItemFromInven/
getItemTotalCount/getItemTotalNum/checkFullInven). El espejo python se
calcula desde el ELF (ITEM_DATA @0xeeaf0, INVEN_CAT_TAB @0x779e8).
Compila tests/inventory_golden.c + port/src/inventory.c + port/src/item.c
+ port/src/question.c (question_sort_flag/tab, u111).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = "/tmp/inventory_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
INVEN_CAT_TAB = list(elf.read(0x779E8, 11))
WEAPON_TYPE_TAB = list(struct.unpack("17b", elf.read(0x779F3, 17)))

checks = 0


def mirror_type(item_id):
    t = ITEM_DATA[item_id * 9]
    d = (t - 0x12) & 0xFF
    return INVEN_CAT_TAB[d] if d <= 0x0A else 0


def mirror_totals(slots, size, item_id):
    num = 0
    total = 0
    for i in range(size):
        rid = struct.unpack_from("<h", slots, i * 0x6A)[0]
        if rid == struct.unpack("<h", struct.pack("<H", item_id & 0xFFFF))[0]:
            num = (num + 1) & 0xFFFF
            cnt = struct.unpack_from("<H", slots, i * 0x6A + 2)[0]
            total = (total + cnt) & 0xFFFF
    return num, total


def mirror_check_full(item_id, count, maxv, curv, slots):
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]
    if b5 == 0:
        if curv != maxv:
            return 2
        num, total = mirror_totals(slots, maxv, item_id)
        libre = 0x32 * num - total
        return 3 if libre < count else 2
    return 3 if curv + count > maxv else 2


def mirror_search(item_id, maxv, slots):
    for i in range(maxv):
        rid = struct.unpack_from("<h", slots, i * 0x6A)[0]
        if rid == struct.unpack("<h", struct.pack("<H", item_id & 0xFFFF))[0]:
            return i
    return -1


def mirror_put(item_id, count, param2, maxv, curv, slots):
    """Espejo de putItemToInven @0x65178 con los desvios documentados
    (fallback fuera de [0,max) -> -1; idx<0 corta el bucle; hooks no-op).
    slots = bytearray mutuable (se actualiza); devuelve (ret, cur_impreso,
    hook): el asm solo escribe *curp en el bloque comun (strb @0x652ee),
    nunca en los retornos parciales 0x65290..a6."""
    if item_id < 0:
        return 1, curv, 0
    cat = mirror_type(item_id)
    cap = maxv
    used = curv
    if mirror_check_full(item_id, count, maxv, curv, slots) != 2:
        return 3, curv, 0
    hook = 1 if item_id == 0x312 else 0
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]
    recs = [list(slots[i * 0x6A:(i + 1) * 0x6A]) for i in range(112)]

    def rec_id(k):
        return struct.unpack("<h", bytes(recs[k][0:2]))[0]

    def set_count(k, v):
        recs[k][2] = v & 0xFF
        recs[k][3] = (v >> 8) & 0xFF

    total = count
    if b5 != 0:
        idx = -1
        for k in range(cap):
            if rec_id(k) < 0:
                idx = k
                break
        if idx < 0:
            return 1, curv, hook
        used += 1
        for off, val in item_set_bytes(item_id, param2):
            recs[idx][off] = val
        set_count(idx, count & 0xFFFF)
    else:
        restante = count & 0xFFFF
        while True:
            idx = -1
            for k in range(cap):
                if rec_id(k) == struct.unpack("<h", struct.pack("<H", item_id))[0] \
                        and struct.unpack("<h", bytes(recs[k][2:4]))[0] <= 0x31:
                    idx = k
                    break
            if idx < 0:
                for k in range(cap):
                    if rec_id(k) < 0:
                        idx = k
                        break
            if idx < 0:
                break
            if rec_id(idx) >= 0:
                old = struct.unpack("<H", bytes(recs[idx][2:4]))[0]
                s = (restante + old) & 0xFFFF
                set_count(idx, s)
                if struct.unpack("<h", struct.pack("<H", s))[0] <= 0x31:
                    restante = 0
                    break
                restante = (s - 0x32) & 0xFFFF
                set_count(idx, 0x32)
            else:
                for off, val in item_set_bytes(item_id, param2):
                    recs[idx][off] = val
                if restante > 0x31:
                    restante = (restante - 0x32) & 0xFFFF
                    set_count(idx, 0x32)
                else:
                    set_count(idx, restante)
                    restante = 0
                used += 1
            if struct.unpack("<h", struct.pack("<H", restante))[0] <= 0:
                break
        if struct.unpack("<h", struct.pack("<H", restante))[0] > 0:
            return 1, curv, hook
        total = 0
        for k in range(used):
            if rec_id(k) == struct.unpack("<h", struct.pack("<H", item_id))[0]:
                total = (total + struct.unpack("<H", bytes(recs[k][2:4]))[0]) & 0xFFFF
    for k in range(112):
        slots[k * 0x6A:(k + 1) * 0x6A] = bytes(recs[k])
    return 0, used, hook


def item_set_bytes(item_id, param2):
    """Espejo de item_set sobre un record 0x6a (solo los campos que el
    golden imprime: id y count). Rama weapon (getWeaponItemType != -1):
    el asm retorna sin tocar el record, aqui no escribe nada."""
    if item_id >= 0:
        t = ITEM_DATA[item_id * 9]
        if t <= 0x10 and WEAPON_TYPE_TAB[t] != -1:
            return []
    return [(0, item_id & 0xFF), (1, (item_id >> 8) & 0xFF),
            (2, 1 & 0xFF), (3, 0)]


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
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
        return 1

    tipos = {}
    for i in range(868):
        tipos.setdefault(ITEM_DATA[i * 9], i)

    for i in range(868):
        got = int(run("type", i))
        want = mirror_type(i)
        assert got == want, ("type", i, got, want)
        checks += 1

    b5 = lambda i: struct.unpack_from("<b", ITEM_DATA, i * 9 + 5)[0]
    stackable = next(i for i in range(868) if b5(i) == 0 and mirror_type(i) == 0)
    nostack = next(i for i in range(868) if b5(i) != 0 and mirror_type(i) == 0)
    card_id = next(i for i in range(868) if mirror_type(i) == 2)
    stuff_id = next(i for i in range(868) if mirror_type(i) == 1)

    for cat, sid in ((0, stackable), (1, stuff_id), (2, card_id)):
        for scenario in (
            (5, 5, 5, 10, sid, 150),
            (5, 5, 5, 10, sid, 151),
            (5, 5, 0, 0, sid, 1),
            (10, 3, 0, 0, sid, 1),
        ):
            maxv, curv, nfilled, countper, item_id, count = scenario
            slots = bytearray(112 * 0x6A)
            for k in range(nfilled):
                struct.pack_into("<hh", slots, k * 0x6A, item_id, countper)
            want = mirror_check_full(item_id, count, maxv, curv, slots)
            got = int(run("check", cat, maxv, curv, nfilled, countper, item_id, count))
            assert got == want, ("check", scenario, got, want)
            checks += 1

    slots = bytearray(112 * 0x6A)
    want = mirror_check_full(stackable, 1, 112, 5, slots)
    got = int(run("check", 0, 112, 5, 0, 0, stackable, 1))
    assert got == want == 2, ("check 112", got, want)
    checks += 1

    for cat, item_id in ((0, stackable), (0, nostack), (1, stuff_id), (2, card_id)):
        want = mirror_search(item_id, 5, bytes(bytearray(112 * 0x6A)))
        got = int(run("search", cat, 5, 5, 0, 0, item_id))
        assert got == want, ("search vacio", cat, item_id, got, want)
        checks += 1

        slots = bytearray(112 * 0x6A)
        for k in range(3):
            struct.pack_into("<hh", slots, k * 0x6A, item_id, 10)
        want = mirror_search(item_id, 5, slots)
        got = int(run("search", cat, 5, 5, 3, 10, item_id))
        assert got == want, ("search lleno", cat, item_id, got, want)
        checks += 1

        num, total = mirror_totals(slots, 5, item_id)
        got_num, got_cnt = map(int, run("totals", cat, 5, 5, 3, 10, item_id).split())
        assert (got_num, got_cnt) == (num, total), ("totals", cat, item_id)
        checks += 2

    # putItemToInven: escenarios con caminos definidos (sin depender de la
    # region OOB del fallback del asm)
    put_cases = [
        # (max, cur, nA, countA, nB, countB, nEmpty, id, count, param2)
        (5, 5, 3, 40, 2, 10, 0, stackable, 60, 7),      # parcial, sin vacios
        (5, 5, 5, 10, 0, 0, 0, stackable, 100, 7),      # merge exacto
        (5, 5, 5, 10, 0, 0, 0, stackable, 250, 7),      # merge + falta
        (10, 7, 5, 10, 0, 0, 5, stackable, 45, 7),      # merge + vacio
        (10, 7, 5, 10, 0, 0, 5, stackable, 400, 7),     # multi-vacio, parcial
        (10, 3, 3, 1, 0, 0, 7, nostack, 5, 9),          # no apilable a vacio
        (10, 3, 3, 1, 0, 0, 7, nostack, 0, 9),          # count 0
        (3, 3, 3, 1, 0, 0, 0, nostack, 5, 9),           # sin vacio -> 1
        (5, 5, 3, 40, 2, 10, 0, nostack, 60, 9),        # checkFull 3 -> 3
        (10, 3, 3, 1, 0, 0, 7, 786, 2, 9),              # item 0x312: hook byte
        (5, 5, 0, 0, 0, 0, 0, -1, 1, 0),                # id<0 -> 1
    ]
    for case in put_cases:
        maxv, curv, nA, cA, nB, cB, nE, item_id, count, param2 = case
        slots = bytearray(112 * 0x6A)
        for k in range(nA):
            struct.pack_into("<hh", slots, k * 0x6A, item_id, cA)
        for k in range(nB):
            struct.pack_into("<hh", slots, (nA + k) * 0x6A, item_id + 1, cB)
        for k in range(nE):
            struct.pack_into("<hh", slots, (nA + nB + k) * 0x6A, -1, 0)
        cat = mirror_type(item_id) if item_id >= 0 else 0
        ret, cur_final, hook = mirror_put(item_id, count, param2,
                                          maxv, curv, slots)
        want = [str(ret), str(cur_final)]
        for k in range(maxv):
            rid = struct.unpack_from("<h", slots, k * 0x6A)[0]
            c = struct.unpack_from("<H", slots, k * 0x6A + 2)[0]
            want.append("%d:%d" % (rid, c))
        want.append(str(hook))
        got = run("put", cat, maxv, curv, nA, cA, nB, cB, nE, item_id,
                  count, param2).split()
        assert got == want, ("put", case, got, want)
        checks += 1

    print("inventory golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
