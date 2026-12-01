#!/usr/bin/env python3
"""Golden de inventory.c (getItemInvenType/searchItemFromInven/
getItemTotalCount/getItemTotalNum/checkFullInven). El espejo python se
calcula desde el ELF (ITEM_DATA @0xeeaf0, INVEN_CAT_TAB @0x779e8).
Compila tests/inventory_golden.c + port/src/inventory.c + port/src/item.c.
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
                         os.path.join(SRC, "item.c"), "-o", BIN],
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

    print("inventory golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
