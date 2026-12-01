#!/usr/bin/env python3
"""Golden de reward.c (getRewardFromTarget @0x50d9c, primera mitad:
quests + drops + getExp/acumulador). El espejo python se calcula desde el
ELF (QUEST_TABLE @0xcb904, DROP_TABLE @0xcbb4c, MAP_DATA @0xbe2d6,
ITEM_DATA, INVEN_CAT_TAB @0x779e8) y reutiliza los espejos ya validados
drop_test.Mirror (subsistema de drops) y rng_test.Rng (RNG real).
Compila tests/reward_golden.c + reward.c + drop.c + item.c + inventory.c
+ rng.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/reward_golden_bin"

sys.path.insert(0, TESTS)
sys.path.insert(0, os.path.join(ROOT, "tools"))
import drop_test
import rng_test
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
INVEN_CAT_TAB = list(elf.read(0x779E8, 11))
QUEST_TABLE = elf.read(0xCB904, 584)
DROP_TABLE = elf.read(0xCBB4C, 130)
MAP_DATA = elf.read(0xBE2D6, 10008)

SLOTS = 15
STRIDE = 0x54

checks = 0


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


ENEMY_TAB = [0, 0, 0, 1, 1, 1, 2, 4, 0, 3, 3]   # @0x778e7


class RewardMirror:
    def __init__(self):
        self.out = []
        self.cur = 0
        self.drop = drop_test.Mirror()
        self.qtype = {}
        self.qkill = {}
        self.act = self.q = self.cnt = self.tim = 0
        self.acc = 0
        self.bonus = 0
        self.hexp = 0
        self.kills = 0
        self.cash = 0
        self.u = {}
        self.inven_max = self.inven_cur = 0
        self.inven = bytearray(112 * 0x6A)
        self.rng = None

    def line(self, s):
        self.out.append(s)

    def cmd(self, tokens):
        c = tokens[0]
        if c == "map":
            self.drop.cmd(tokens)
        elif c == "block" or c == "unblock":
            self.drop.cmd(tokens)
        elif c == "curmap":
            self.cur = int(tokens[1])
        elif c == "qtype":
            self.qtype[int(tokens[1])] = int(tokens[2])
        elif c == "qkill":
            self.qkill[int(tokens[1])] = int(tokens[2])
        elif c == "bonus":
            self.bonus = int(tokens[1])
        elif c == "acc":
            self.acc = int(tokens[1])
        elif c == "inven":
            mx, cu, n, iid, cnt = (int(t) for t in tokens[1:6])
            self.inven_max, self.inven_cur = mx, cu
            self.inven = bytearray(112 * 0x6A)
            for i in range(n):
                struct.pack_into("<hH", self.inven, i * 0x6A, iid, cnt)
        elif c == "dropreset":
            self.drop = drop_test.Mirror()
            self.drop.mapw, self.drop.maph = 0, 0
        elif c == "rngreset":
            self.rng = rng_test.Rng()
        elif c == "unit":
            self.u = dict(a6=int(tokens[1]), d9=int(tokens[2]),
                          grp=int(tokens[3]), x92=int(tokens[4]),
                          x94=int(tokens[5]), exp=int(tokens[6]),
                          kind=int(tokens[7]))
        elif c == "reward":
            self.reward()
        elif c == "dump":
            parts = ["RS cur=%d act=%d q=%d cnt=%d tim=%d acc=%d v=%d "
                     "hexp=%d kills=%d cash=%d" % (
                         self.cur, self.act, self.q, self.cnt, self.tim,
                         self.acc, self.bonus, self.hexp, self.kills,
                         self.cash)]
            for i in range(150):
                parts.append(" %d" % s16(self.qtype.get(i, 0)))
            for i in range(40):
                parts.append(" %d" % s16(self.qkill.get(i, 0)))
            for rec in self.drop.recs:
                rid = struct.unpack_from("<h", rec, 0)[0]
                px, py, count = struct.unpack_from("<3I", rec, 4)
                parts.append(" %d,%d,%d,%d" % (rid, px, py, count))
            self.line("".join(parts))

    def enemy_type(self):
        k = self.u["kind"]
        return -1 if k > 0xA else ENEMY_TAB[k]

    def decide_rate(self, rate):
        if self.rng is None:
            self.rng = rng_test.Rng()
        return self.rng.decide(rate)

    def search_inven(self, item_id):
        t = ITEM_DATA[item_id * 9]
        d = (t - 0x12) & 0xFF
        cat = INVEN_CAT_TAB[d] if d <= 0x0A else 0
        if cat == 0:
            arr, mx = self.inven, self.inven_max
        elif cat == 1:
            arr, mx = None, 0
        else:
            arr, mx = None, 0
        for i in range(mx):
            rid = struct.unpack_from("<h", arr, i * 0x6A)[0]
            if rid == struct.unpack("<h", struct.pack("<H",
                                                      item_id & 0xFFFF))[0]:
                return i
        return None

    def set_drop_item(self, item, px, py, count):
        before = len(self.drop.out)
        self.drop.set_item(item, px, py, count)
        self.out.extend(self.drop.out[before:])

    def reward(self):
        B = MAP_DATA[self.cur * 0x24] & 0xFF
        if s16(self.u["a6"]) != 1:
            return
        self.kills += 1
        self.line("KILL")
        if self.u["d9"] != 0:
            return
        if B <= 1:
            egid = s16(self.u["grp"])
            for i in range(73):
                eid, egrp, kidx, req = struct.unpack_from(
                    "<4h", QUEST_TABLE, i * 8)
                if egrp != egid:
                    continue
                if s16(self.qtype.get(eid, 0)) != 2:
                    continue
                old = self.qkill.get(kidx, 0) & 0xFFFF
                if s16(old) >= req:
                    continue
                new = (old + 1) & 0xFFFF
                self.qkill[kidx] = new
                self.act = 1
                self.tim = 0x14
                self.q = i
                self.cnt = new
                if s16(new) >= req:
                    self.line("EMO")
                break
            if B == 0:
                for i in range(13):
                    eid, egrp = struct.unpack_from("<2h", DROP_TABLE, i * 10)
                    item, need, rate = struct.unpack_from(
                        "<3h", DROP_TABLE, i * 10 + 4)
                    if egrp != egid:
                        continue
                    if s16(self.qtype.get(eid, 0)) != 2:
                        continue
                    rec = self.search_inven(item)
                    if rec is not None:
                        cnt = struct.unpack_from(
                            "<H", self.inven, rec * 0x6A + 2)[0]
                        if s16(cnt) >= need:
                            break
                    if not self.decide_rate(rate):
                        continue
                    self.set_drop_item(item, s16(self.u["x92"]),
                                       s16(self.u["x94"]), 1)
                    break
        t = self.enemy_type()
        if B == 2 and (t == 4 or t == 1):
            self.line("PEV 2 12 0 0")
            self.line("EPT")
            self.cash = 0
        if self.cur == 1:
            return
        sb = s8(B)
        if sb < 0 or sb > 5:
            return
        exp = s32(self.u["exp"])
        prod = (exp * self.bonus) & 0xFFFFFFFF
        q = prod // 100
        amount = s32(exp + q)
        if sb in (0, 2, 3, 4):
            self.line("EXP %d" % amount)
            self.hexp += amount
        elif sb == 1:
            self.acc += s16(amount)
        elif sb == 5:
            self.line("EXP %d" % amount)
            self.hexp += amount
            self.line("BOSS")


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "reward_golden.c"),
                         os.path.join(SRC, "reward.c"),
                         os.path.join(SRC, "drop.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    equip_id = next(i for i in range(868) if ITEM_DATA[i * 9] < 0x11)
    q0 = struct.unpack_from("<4H", QUEST_TABLE, 0)
    d0 = struct.unpack_from("<5H", DROP_TABLE, 0)

    common = ["map 30 30", "dropreset", "rngreset"]
    scenarios = [
        common + ["curmap 0", "unit 0 0 180 100 200 50 0", "reward", "dump"],
        common + ["curmap 0", "unit 1 0 180 100 200 50 0", "reward", "dump"],
        common + ["curmap 0", "unit 1 1 180 100 200 50 0", "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0],
                  "unit 1 0 %d 100 200 50 0" % q0[1], "reward", "reward",
                  "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0], "qkill %d 14" % q0[2],
                  "unit 1 0 %d 100 200 50 0" % q0[1], "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0], "qkill %d 15" % q0[2],
                  "unit 1 0 %d 100 200 50 0" % q0[1], "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % d0[0], "qkill %d 3" % d0[0],
                  "unit 1 0 %d 100 200 50 0" % d0[1], "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % d0[0], "qkill %d 3" % d0[0],
                  "inven 112 1 1 %d 5" % d0[2],
                  "unit 1 0 %d 100 200 50 0" % d0[1], "reward", "dump"],
        common + ["curmap 199", "unit 1 0 180 100 200 50 7", "reward",
                  "dump"],
        common + ["curmap 199", "unit 1 0 180 100 200 50 3", "reward",
                  "dump"],
        common + ["curmap 199", "unit 1 0 180 100 200 50 0", "reward",
                  "dump"],
        common + ["curmap 1", "qtype %d 2" % q0[0],
                  "unit 1 0 %d 100 200 50 0" % q0[1], "reward", "dump"],
        common + ["curmap 152", "qtype %d 2" % q0[0],
                  "unit 1 0 %d 100 200 50 7" % q0[1], "reward", "dump"],
        common + ["curmap 152", "bonus -30",
                  "unit 1 0 1 1 1 100000 0", "reward", "dump"],
        common + ["curmap 0", "bonus 150",
                  "unit 1 0 1 1 1 2147483647 0", "reward", "dump"],
        common + ["curmap 253", "unit 1 0 180 100 200 50 0", "reward",
                  "dump"],
        common + ["curmap 228", "unit 1 0 180 100 200 50 0", "reward",
                  "dump"],
        common + ["curmap 239", "unit 1 0 180 100 200 50 0", "reward",
                  "dump"],
        common + ["curmap 246", "unit 1 0 180 100 200 50 0", "reward",
                  "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0], "qkill %d 0" % q0[2],
                  "unit 1 0 %d 100 200 50 0" % q0[1],
                  "qtype %d 2" % d0[0],
                  "unit 1 0 %d 100 200 50 0" % d0[1], "reward", "dump"],
    ]

    for scenario in scenarios:
        m = RewardMirror()
        m.drop.mapw, m.drop.maph = 30, 30
        for ln in scenario:
            m.cmd(ln.split())
        r = subprocess.run([BIN], input="\n".join(scenario) + "\n",
                           capture_output=True, text=True)
        assert r.returncode == 0, (scenario, r.stderr)
        got = r.stdout.rstrip("\n").split("\n") if r.stdout.strip() else []
        assert got == m.out, (scenario, got[:8], m.out[:8])
        checks += len(m.out)

    print("reward_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
