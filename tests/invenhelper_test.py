#!/usr/bin/env python3
"""Golden del clúster cooltime/pos/set (u280): checkInvenItemUse @0x4f224,
setInvenSameGroupTypeCooltime @0x4f294, getEquipItemPosFromInvenItem
@0x639c4, getSetItemTypeId @0x639f0, contador @0x4f204/0x4f214.

El espejo se calcula desde el ELF original (ITEM_DATA @0xeeaf0,
SET_ITEM_DATA @0xe7a3e, POS_TABLE @0x77a0e), no desde el C del port.
Compila tests/invenhelper_golden.c + port/src/inventory.c + item.c +
question.c + rng.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/invenhelper_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
SET_ITEM_DATA = elf.read(0xE7A3E, 116)
POS_TABLE = elf.read(0x77A0E, 17)

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def mirror_get_equip_pos(item_id):
    t = ITEM_DATA[item_id * 9]
    if t > 0x10:
        return -1
    return s8(POS_TABLE[t])


def mirror_get_set_item_type_id(item_id):
    if s8(ITEM_DATA[item_id * 9 + 1]) != 3:
        return -1
    for i in range(29):
        start = s16(SET_ITEM_DATA[i * 4] | (SET_ITEM_DATA[i * 4 + 1] << 8))
        count = s16(SET_ITEM_DATA[i * 4 + 2] | (SET_ITEM_DATA[i * 4 + 3] << 8))
        if start > item_id:
            continue
        if item_id < start + count:
            return i
    return 0


def mirror_check_use(item_idx, recs, counter):
    for (t, v, c, e) in recs:
        if s8(t) == 3:
            continue
        if s8(ITEM_DATA[item_idx * 9]) != s8(ITEM_DATA[v * 9]):
            continue
        if s16(c) > 0:
            return 0
    group = s8(ITEM_DATA[item_idx * 9])
    if group != 0x1A:
        return 1
    c = counter
    return ((c | (c - 1)) & 0xFFFFFFFF) >> 31


def mirror_set_same_group(item_idx, recs, counter):
    found = False
    out = []
    for (t, v, c, e) in recs:
        t2, v2, c2, e2 = t, v, c, 0
        if s8(t) != 3 and s8(ITEM_DATA[v * 9]) == s8(ITEM_DATA[item_idx * 9]) \
                and s16(c) <= 0:
            c2 = 0x3C
            e2 = 0x3C
            found = True
        out.append((t2, v2, c2, e2))
    if not found:
        group = s8(ITEM_DATA[item_idx * 9])
        if group == 0x1A and counter == 0:
            counter = 0x3C
    return out, counter


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def parse_out(out):
    ret, cnt, tab = out.split("|")
    recs = []
    for part in tab.split(","):
        t, v, c, e = (int(x) for x in part.split(":"))
        recs.append((t, v, c, e))
    return int(ret), int(cnt), recs


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "invenhelper_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for i in range(868):
        got = int(run("pos", i))
        want = mirror_get_equip_pos(i)
        assert got == want, ("pos", i, got, want)
        checks += 1

    for i in range(868):
        got = int(run("setid", i))
        want = mirror_get_set_item_type_id(i)
        assert got == want, ("setid", i, got, want)
        checks += 1

    got = int(run("cnt", -5))
    assert got == -5, got
    checks += 1
    got = int(run("cnt", 0x3C))
    assert got == 0x3C, got
    checks += 1

    g1a = [i for i in range(868) if s8(ITEM_DATA[i * 9]) == 0x1A]
    otros = [i for i in range(868) if s8(ITEM_DATA[i * 9]) in (0, 9, 0x12)]
    idxs = [g1a[0], g1a[-1]] + otros

    escenarios = [
        [],
        [(3, 0, 0, 0)],
        [(1, idxs[0], 0, 0)],
        [(1, idxs[0], 5, 0)],
        [(1, idxs[0], 0, 0), (2, idxs[1], 0, 0)],
        [(1, idxs[0], 5, 0), (2, idxs[0], -1, 0)],
        [(1, otros[0], 0, 0), (3, 0, 0, 0)],
        [(0, idxs[0], 0, 0), (1, otros[2], 0, 0), (3, idxs[1], 1, 0)],
        [(2, otros[4], 60, 0), (1, otros[4], 0, 0)],
    ]
    for idx in idxs:
        for recs in escenarios:
            spec = ",".join("%d:%d:%d:%d" % (n, t, v, c)
                            for n, (t, v, c, e) in enumerate(recs)) or "0:0:0:0"
            recs8 = [(0, 0, 0, 0)] * 8
            for n, r in enumerate(recs):
                recs8[n] = r
            got = parse_out(run("use", idx, spec))
            want_ret = mirror_check_use(idx, recs8, 0)
            want_tab = recs8
            assert got[0] == want_ret, ("use ret", idx, recs, got, want_ret)
            assert got[1] == 0, ("use cnt", idx, recs, got)
            assert got[2] == want_tab, ("use tab", idx, recs, got)
            checks += 1

            got = parse_out(run("cool", idx, spec))
            want_tab, want_cnt = mirror_set_same_group(idx, recs8, 0)
            want_tab += [(0, 0, 0, 0)] * (8 - len(want_tab))
            assert got[0] == 0 and got[1] == want_cnt, \
                ("cool", idx, recs, got, want_cnt)
            assert got[2] == want_tab, ("cool tab", idx, recs, got, want_tab)
            checks += 1

    print("invenhelper golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
