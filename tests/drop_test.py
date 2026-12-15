#!/usr/bin/env python3
"""Golden de drop.c (setDropItem @0x4e6ec, dropValidCheck @0x4e0f4,
checkDropObjOk @0x4e078, cPtO @0x60d10, cOtP @0x60d04). El espejo python
se calcula desde el ELF (ITEM_DATA @0xeeaf0, ITEM_NAME @0xf69ad,
ITEM_OPTION_DATA @0xe7bc2, pre-pad 0xeead0/0xe7ba2). Compila
tests/drop_golden.c + port/src/drop.c + port/src/item.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/drop_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
ITEM_NAME_RAW = elf.read(0xF69AD, 868 * 0x2D)
ITEM_OPTION_DATA = elf.read(0xE7BC2, 868 * 0x1A)
ITEM_DATA_PRE = elf.read(0xEEAD0, 32)
ITEM_OPTION_DATA_PRE = elf.read(0xE7B92, 48)

SLOTS = 15
STRIDE = 0x54

checks = 0


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def c_pto(v):
    return s16((v & 0xFFFFFFFF) // 18)


def c_otp(x):
    return s16(x * 18 + 9)


def data_at(off):
    if off >= 0:
        return ITEM_DATA[off]
    if off < -32:
        off = -32
    return ITEM_DATA_PRE[32 + off]


def option_at(off):
    raw = ITEM_OPTION_DATA if off >= 0 else ITEM_OPTION_DATA_PRE
    o = off if off >= 0 else 48 + off
    return struct.unpack_from("<H", raw, o)[0]


def name_of(item_id):
    rec = ITEM_NAME_RAW[item_id * 0x2D:(item_id + 1) * 0x2D]
    return rec.split(b"\0")[0].decode("ascii")


class Mirror:
    def __init__(self):
        self.out = []
        self.flag = 0
        self.recs = [bytearray(STRIDE) for _ in range(SLOTS)]
        self.mapw = 0
        self.maph = 0
        self.blocked = set()

    def line(self, s):
        self.out.append(s)

    def cmd(self, tokens):
        c = tokens[0]
        if c == "map":
            self.mapw, self.maph = int(tokens[1]), int(tokens[2])
            self.blocked = set()
        elif c == "block":
            self.blocked.add((int(tokens[1]), int(tokens[2])))
        elif c == "unblock":
            self.blocked.discard((int(tokens[1]), int(tokens[2])))
        elif c == "reset":
            self.flag = 0
            self.recs = [bytearray(STRIDE) for _ in range(SLOTS)]
        elif c == "free":
            struct.pack_into("<h", self.recs[int(tokens[1])], 0, -1)
        elif c == "seed":
            struct.pack_into("<h", self.recs[int(tokens[1])], 0,
                             int(tokens[2]))
        elif c == "rawxy":
            s = int(tokens[1])
            struct.pack_into("<I", self.recs[s], 4, int(tokens[2]) & 0xFFFFFFFF)
            struct.pack_into("<I", self.recs[s], 8, int(tokens[3]) & 0xFFFFFFFF)
        elif c == "set":
            self.set_item(int(tokens[1]), int(tokens[2]), int(tokens[3]),
                          int(tokens[4]))
        elif c == "valid":
            r = self.valid_check(int(tokens[1]))
            self.line("R %d" % r)
        elif c == "clear":
            # clearDropItem @0x4e038: id = -1 (strh ANTES del test @0x4e04a);
            # si +0x1c >= 0 (@0x4e04c) -> free + +0x1c = -1 (@0x4e054);
            # dropItemCheckFlag = 0 (@0x4e066).
            for rec in self.recs:
                part = struct.unpack_from("<h", rec, 0x1C)[0]
                struct.pack_into("<h", rec, 0, -1)
                if part >= 0:
                    struct.pack_into("<h", rec, 0x1C, -1)
            self.flag = 0
        elif c == "dump":
            parts = ["ST %d" % self.flag]
            for rec in self.recs:
                rid = struct.unpack_from("<h", rec, 0)[0]
                px, py, count = struct.unpack_from("<3I", rec, 4)
                f14 = struct.unpack_from("<I", rec, 0x14)[0]
                f18 = struct.unpack_from("<I", rec, 0x18)[0]
                f10 = rec[0x10]
                particle = struct.unpack_from("<h", rec, 0x1C)[0]
                f20 = struct.unpack_from("<H", rec, 0x20)[0]
                name = rec[0x22:0x54].split(b"\0")[0].decode("ascii")
                parts.append("%d,%d,%d,%d,%d,%d,%d,%d,%d,%s" % (
                    rid, px, py, count, f10, f14, f18, particle, f20, name))
            self.line(" ".join(parts))

    def check_obj_ok(self, self_idx, tx, ty):
        if ty < 0 or tx < 0:
            return 0
        if tx >= (self.mapw - 256 if self.mapw >= 128 else self.mapw):
            return 0
        if ty >= (self.maph - 256 if self.maph >= 128 else self.maph):
            return 0
        if (tx, ty) in self.blocked:
            return 0
        for i in range(SLOTS):
            rec = self.recs[i]
            rid = struct.unpack_from("<h", rec, 0)[0]
            if rid == -1 or i == self_idx:
                continue
            if c_pto(struct.unpack_from("<I", rec, 4)[0]) == tx and \
               c_pto(struct.unpack_from("<I", rec, 8)[0]) == ty:
                return 0
        return 1

    def valid_check(self, slot):
        rec = self.recs[slot]
        tx = c_pto(struct.unpack_from("<I", rec, 4)[0])
        ty = c_pto(struct.unpack_from("<I", rec, 8)[0])
        rid = struct.unpack_from("<h", rec, 0)[0]
        found = None
        if not self.check_obj_ok(slot, tx, ty):
            for r in range(1, 5):
                xl, xr = tx - r, tx + r
                yl, yr = ty - r, ty + r
                for x in range(xl, xr + 1):
                    if self.check_obj_ok(slot, x, yl):
                        found = (x, yl)
                        break
                if found:
                    break
                for y in range(yl, yr + 1):
                    if self.check_obj_ok(slot, xl, y):
                        found = (xl, y)
                        break
                if found:
                    break
                for x in range(xl, xr + 1):
                    if self.check_obj_ok(slot, x, yr):
                        found = (x, yr)
                        break
                if found:
                    break
                for y in range(yl, yr + 1):
                    if self.check_obj_ok(slot, xr, y):
                        found = (xr, y)
                        break
                if found:
                    break
            if not found:
                return 0
            fx, fy = found
            struct.pack_into("<I", rec, 4, c_otp(fx) & 0xFFFFFFFF)
            struct.pack_into("<I", rec, 8, c_otp(fy) & 0xFFFFFFFF)
        if rid < 0:
            return 1
        t = ITEM_DATA[rid * 9]
        if not (t <= 0x10):
            return 1
        sub = data_at(rid * 9 + 1)
        if sub == 3:
            kind = 2
        elif sub == 4:
            kind = 1
        else:
            return 1
        px = struct.unpack_from("<I", rec, 4)[0]
        py = struct.unpack_from("<I", rec, 8)[0]
        self.line("PT %d %d %d" % (px, py - 0x12, kind))
        struct.pack_into("<i", rec, 0x1C, s16(kind))
        return 1

    def set_item(self, item_id, px, py, count):
        if item_id == -1:
            return
        if item_id >= 0 and ITEM_DATA[item_id * 9] <= 0x10:
            self.line("EQ %d -1 -1 -1 %d %d 1" % (item_id, px, py))
            return
        for i in range(SLOTS):
            rec = self.recs[i]
            if struct.unpack_from("<h", rec, 0)[0] != -1:
                continue
            struct.pack_into("<H", rec, 0, item_id & 0xFFFF)
            struct.pack_into("<I", rec, 4,
                             c_otp(c_pto(px)) & 0xFFFFFFFF)
            struct.pack_into("<I", rec, 8,
                             c_otp(c_pto(py)) & 0xFFFFFFFF)
            struct.pack_into("<I", rec, 0x18, 0xF0)
            struct.pack_into("<I", rec, 0x14, 0x19)
            struct.pack_into("<I", rec, 0x0C, s16(count) & 0xFFFFFFFF)
            rec[0x10] = data_at(item_id * 9 + 1)
            struct.pack_into("<H", rec, 0x20, option_at(item_id * 0x1A + 6))
            if item_id != -2:
                nm = name_of(item_id).encode("ascii")
                rec[0x22:0x22 + len(nm) + 1] = nm + b"\0"
            self.valid_check(i)
            self.flag = 1
            return


def run(scenario):
    r = subprocess.run([BIN], input="\n".join(scenario) + "\n",
                       capture_output=True, text=True)
    assert r.returncode == 0, (scenario, r.stderr)
    return r.stdout


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "drop_golden.c"),
                         os.path.join(SRC, "drop.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    equip_id = next(i for i in range(868) if ITEM_DATA[i * 9] < 0x11)
    plain_id = next(i for i in range(868) if ITEM_DATA[i * 9] >= 0x11)
    sub3 = next(i for i in range(868) if ITEM_DATA[i * 9] < 0x11
                and ITEM_DATA[i * 9 + 1] == 3)
    sub4 = next(i for i in range(868) if ITEM_DATA[i * 9] < 0x11
                and ITEM_DATA[i * 9 + 1] == 4)
    subx = next(i for i in range(868) if ITEM_DATA[i * 9] < 0x11
                and ITEM_DATA[i * 9 + 1] not in (3, 4))

    scenarios = []

    scenarios.append([
        "map 30 30", "dump",
        "set %d 99 99 1" % plain_id, "dump",
        "set %d 99 99 3" % equip_id, "dump",
        "set -1 50 50 2", "dump",
    ])

    scenarios.append([
        "map 30 30",
        "set -2 9 9 5", "dump",
        "set -2 -18 -18 300", "dump",
        "set %d 162 99 65535" % plain_id, "dump",
        "set %d 234 -9 7" % plain_id, "dump",
    ])

    scenarios.append([
        "map 10 10",
        "free 0", "free 1", "free 2",
        "set %d 9 9 1" % plain_id, "dump",
        "set %d 9 9 1" % plain_id, "dump",
        "set %d 9 9 1" % plain_id, "dump",
        "set %d 9 9 1" % plain_id, "dump",
    ])

    scenarios.append([
        "map 10 10", "free 0",
        "block 5 5",
        "set %d 99 99 2" % plain_id, "dump",
        "unblock 5 5", "block 4 4", "block 4 5",
        "set %d 99 99 2" % plain_id, "dump",
    ])

    scenarios.append([
        "map 10 10", "free 0",
        "seed 1 %d" % plain_id, "rawxy 1 9 9",
        "set %d 9 9 1" % plain_id, "dump",
        "block 3 3", "block 3 4", "block 3 5", "block 4 3",
        "block 4 5", "block 5 3", "block 5 4", "block 5 5",
        "set %d 9 9 1" % plain_id, "dump",
    ])

    scenarios.append([
        "map 10 10", "free 0",
        "block 5 5", "block 6 5", "block 5 6", "block 6 6",
        "set %d 99 99 1" % plain_id, "dump",
        "reset",
        "free 0", "set -2 99 99 1", "dump",
    ])

    for s in (sub3, sub4, subx, plain_id, -2):
        scenarios.append([
            "map 10 10",
            "seed 0 %d" % s, "rawxy 0 9 9", "valid 0", "dump",
            "rawxy 0 45 99", "valid 0", "dump",
            "seed 1 %d" % equip_id, "rawxy 1 9 9", "valid 1", "dump",
        ])

    scenarios.append([
        "map 10 10",
        "set %d 9 9 1" % plain_id,
        "free 1", "free 2", "free 3", "free 4", "free 5", "free 6",
        "free 7", "free 8", "free 9", "free 10", "free 11", "free 12",
        "free 13", "free 14",
        "set %d 9 9 1" % plain_id,
        "set %d 9 9 1" % plain_id,
        "dump",
        "set %d 27 27 1" % plain_id,
        "dump",
    ])

    # clearDropItem @0x4e038 (u278): id = -1 en los 15; +0x1c >= 0 -> -1;
    # flag = 0. Un set previo deja +0x1c >= 0 via hook PT (kind 1/2);
    # "free" conserva el +0x1c viejo >= 0 (tambien se limpia).
    scenarios.append([
        "map 10 10",
        "set %d 9 9 1" % plain_id,
        "set %d 27 27 1" % plain_id,
        "free 5",
        "seed 6 -2",
        "dump",
        "clear",
        "dump",
        "set %d 9 9 1" % plain_id,
        "dump",
    ])

    for scenario in scenarios:
        m = Mirror()
        for ln in scenario:
            m.cmd(ln.split())
        got = run(scenario).rstrip("\n").split("\n")
        want = m.out
        assert got == want, (scenario, got[:6], want[:6])
        checks += len(want)

    print("drop_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
