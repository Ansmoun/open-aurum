#!/usr/bin/env python3
"""Golden de reward.c (getRewardFromTarget @0x50d9c completo: primera
mitad + bloque boss @0x50fe2 + tail @0x51152..0x515e8). El espejo python
se calcula desde el ELF (QUEST_TABLE @0xcb904, DROP_TABLE @0xcbb4c,
MAP_DATA @0xbe2d6, REWARD_* @0x7788e/0x7789e/0x7ed6e..0x7ee46, GRP_TABLE
@0xd91c8) y reutiliza los espejos ya validados drop_test.Mirror (drops) y
rng_test.Rng (RNG real; TIME_CONST=1000000 interpola time() en el driver).
Divisiones __divsi3 @0x6e9b8: CON signo truncando hacia cero (tdiv).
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
CASH_TABLE = elf.read(0xC357E, 22 * 0x18)
DROP_TABLE = elf.read(0xCBB4C, 130)
MAP_DATA = elf.read(0xBE2D6, 10008)
B4_ITEMS = [struct.unpack_from("<H", elf.read(0x7788E, 16), i * 2)[0]
            for i in range(8)]
B2_ITEMS = [struct.unpack_from("<H", elf.read(0x7789E, 20), i * 2)[0]
            for i in range(10)]
WTS = elf.read(0x7ED86, 0xC0)
KIND_TAB = list(elf.read(0x7ED80, 6))
OPT_KIND = list(elf.read(0x7ED6E, 2))
OPT_BASE = [struct.unpack_from("<H", elf.read(0x7ED70, 16), i * 2)[0]
            for i in range(8)]
GRP = elf.read(0xD91C8, 6708)

EQ_A = [0x284, 0x28B, 0x292, 0x299, 0x2A0, 0x2A7, 0x2AE, 0x2B5]
EQ_B = [0x285, 0x28C, 0x293, 0x29A, 0x2A1, 0x2A8, 0x2AF, 0x2B6]
WOFF = [0x90, 0x30, 0x60, 0x00]     # B'0 -> +0x90, B'1 -> +0x30, ...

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


def u16at(buf, off):
    return buf[off] | (buf[off + 1] << 8)


def tdiv(a, b):
    """__divsi3 @0x6e9b8: division CON signo, trunca hacia cero."""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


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
        self.kill_kind = 0
        self.kframe = 0
        self.kill_last = 0
        self.kill_counters = {}
        self.kcash = [0] * 0x17
        self.kstreak = 0
        self.ksa = 0
        self.kff = 0
        self.u = {}
        self.inven_max = self.inven_cur = 0
        self.inven = bytearray(112 * 0x6A)
        self.rng = None
        self.bfa = 0
        self.bfd = 0
        self.bump = 0
        self.bb = 0
        self.ba = 0
        self.bseed = 0
        self.b4st = 0
        self.altf = 0
        self.lt = 0
        self.ptime = 0x101D0
        self.moneyv = 0
        self.party_n = 0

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
        elif c == "bseed":
            self.bseed = int(tokens[1], 0) & 0xFFFF
        elif c == "b4state":
            self.b4st = int(tokens[1], 0) & 0xFF
        elif c == "altflag":
            self.altf = int(tokens[1], 0) & 0xFF
        elif c == "ptime":
            self.ptime = int(tokens[1], 0)
        elif c == "moneyv":
            self.moneyv = int(tokens[1], 0)
        elif c == "party":
            self.party_n = int(tokens[1], 0)
        elif c == "unit":
            self.u = dict(a6=int(tokens[1]), d9=int(tokens[2]),
                          grp=int(tokens[3]), x92=int(tokens[4]),
                          x94=int(tokens[5]), exp=int(tokens[6]),
                          kind=int(tokens[7]), x90=int(tokens[8]))
        elif c == "reward":
            self.reward()
        elif c == "kind":
            self.kill_kind = int(tokens[1], 0) & 0xFF
        elif c == "kframe":
            self.kframe = int(tokens[1], 0)
        elif c == "cashinit":
            self.kcash = [0] * 0x17
            for i in range(22):
                self.kcash[i + 1] = CASH_TABLE[i * 0x18 + 2]
        elif c == "cashtotal":
            idx = -1
            for i in range(22):
                if s16(int.from_bytes(CASH_TABLE[i * 0x18:i * 0x18 + 2],
                                      "little")) == int(tokens[1]):
                    idx = i
            self.kcash[0] = idx & 0xFF
            self.line("TOT %d" % s8(self.kcash[idx + 1]))
        elif c == "kdump":
            self.line("KS streak=%u sa=%u ff=%u cnt=%d cash=%u,%u,%u" % (
                self.kstreak, self.ksa, self.kff,
                self.kill_counters.get(s8(self.kill_kind), 0),
                self.kcash[0], self.kcash[1], self.kcash[2]))
        elif c == "dump":
            parts = ["RS cur=%d act=%d q=%d cnt=%d tim=%d acc=%d v=%d "
                     "hexp=%d kills=%d cash=%d bA=%d bB=%d bump=%d fa=%d "
                     "fd=%d seed=%d b4=%d alt=%d lt=%d pt=%d mv=%d" % (
                         self.cur, self.act, self.q, self.cnt, self.tim,
                         self.acc, self.bonus, self.hexp, self.kills,
                         self.cash, self.ba, self.bb, self.bump, self.bfa,
                         self.bfd, self.bseed, self.b4st, self.altf,
                         self.lt, self.ptime, self.moneyv)]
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

    def rget(self, n):
        if self.rng is None:
            self.rng = rng_test.Rng()
        return self.rng.get(n)

    def decide_rate(self, rate):
        if self.rng is None:
            self.rng = rng_test.Rng()
        return self.rng.decide(rate)

    def fluct(self, n):
        if self.rng is None:
            self.rng = rng_test.Rng()
        return self.rng.fluct(n)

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

    def kill_add_inline(self):
        """addKill @0x5af28 via kill_add (kill.c)."""
        kind_cash = s8(self.kcash[0])
        v = self.kcash[kind_cash + 1]
        if s8(v) > 0:
            self.kcash[kind_cash + 1] = (v - 1) & 0xFF
        kind = s8(self.kill_kind)
        self.kill_counters[kind] = self.kill_counters.get(kind, 0) + 1
        cur = self.kframe
        if cur != self.kill_last:
            self.kill_last = cur
            self.kstreak = 1
        else:
            s = (getattr(self, "kstreak", 0) + 1) & 0xFFFF
            self.kstreak = s
            if s16(s) > 1:
                self.ksa = s & 0xFF
                self.kff = 0xF

    def set_drop_item(self, item, px, py, count):
        before = len(self.drop.out)
        self.drop.set_item(item, px, py, count)
        self.out.extend(self.drop.out[before:])

    def eq(self, a, b, c, d, e, f, g):
        self.line("EQ %d %d %d %d %d %d %d" % (a, b, c, d, e, f, g))

    def boss(self):
        """Bloque boss @0x50fe2: todos sus caminos retornan."""
        if self.enemy_type() != 1:
            return
        self.bfa = 0
        r4 = self.bseed & 0xFFFF
        rnd = self.rget(4)
        r4 = (r4 + 0x10000 - 0xEE + rnd) & 0xFFFF
        self.bseed = r4
        if s16(r4) > 5:
            r4 = (r4 - 6) & 0xFFFF
            self.bseed = r4
        r0 = (r4 + 0xEF) & 0xFFFF
        self.bseed = r0
        idx = s16(r0) - 0xEF
        if 0 <= idx <= 5:
            av = [0x16, 0x19, 0x1B, 0x14, 0x1B, 0x26]
            bv = [0x18, 0x1A, 0x16, 0x1A, 0x20, 0x19]
            self.ba = av[idx]
            self.bb = bv[idx]
        self.bfd = 0
        self.bump = (self.bump + 2) & 0xFFFF
        self.line("SI New Boar King Spawned!")
        r4 = self.bseed & 0xFFFF
        r7 = s8(self.rget(4) + 5)
        while r7 > s16(r4):
            r4 = (r4 + 1) & 0xFFFF
            self.eq(-1, 0, 1, s16(self.u["x90"]), s16(self.u["x92"]),
                    s16(self.u["x94"]), 1)
        for k in range(self.party_n):
            self.line("ST %d 4" % k)

    def tail(self, sb, t):
        """Tail comun @0x51152..0x515e8."""
        if t == 0 and self.decide_rate(0x28):
            return
        if sb == 4:
            st = self.b4st
            r0 = s8(st)
            if s8(st) == 8:
                r0 = self.rget(8)
            if (r0 & 0xFFFFFFFF) > 7:
                r4 = 0xFFFF
            else:
                r4 = B4_ITEMS[r0]
            if self.decide_rate(0x1E):
                r4 = (r4 + 1) & 0xFFFF
            if s8(st) == 8:
                r4 = (r4 + 1) & 0xFFFF
            self.set_drop_item(s16(r4), s16(self.u["x92"]),
                               s16(self.u["x94"]), 1)
            return
        if self.ptime < 0:
            if sb == 2:
                r0 = self.rget(10)
                item = B2_ITEMS[r0] if r0 <= 9 else 0x311
                self.set_drop_item(s16(item), s16(self.u["x92"]),
                                   s16(self.u["x94"]), 1)
                self.ptime = 0x3840
                if self.altf != 0:
                    self.ptime = 0x7530
            else:
                self.set_drop_item(0x311, s16(self.u["x92"]),
                                   s16(self.u["x94"]), 1)
                self.ptime = 0x101D0
        if t == 0:
            limit = (self.rget(2) + 1) & 0xFF
        elif t in (1, 4):
            limit = (self.rget(3) + 4) & 0xFF
            t = 1
        elif t == 2:
            limit = 10
        elif t == 3:
            limit = 1
        else:
            limit = 0
        self.lt = t & 0xFF
        count = 0
        i = 0
        prev = 0
        row = s8(t) * 12
        slot20 = sb
        while limit > s16(i):
            roll = self.rget(0x65)
            bp = slot20
            acc = 0
            j = 0
            kind = prev
            while True:
                if (bp & 0xFFFFFFFF) <= 3:
                    acc += s16(u16at(WTS, WOFF[bp] + row + j * 2))
                if roll <= acc:
                    kind = KIND_TAB[j]
                    break
                j += 1
                if j == 6:
                    kind = prev
                    break
            if kind > 5:
                i = (i + 1) & 0xFFFF
                prev = kind
                continue
            r4 = 0xFFFF
            if kind == 0:
                r4 = 0xFFFE
            elif kind == 1:
                self.eq(-1, slot20, s8(t), s16(self.u["x90"]),
                        s16(self.u["x92"]), s16(self.u["x94"]),
                        s16(count))
                i = (i + 1) & 0xFFFF
                prev = kind
                continue
            elif kind == 2:
                o2 = s8(t) * 2
                p1 = s16(OPT_BASE[o2])
                p2 = s16(OPT_BASE[o2 + 1])
                if self.decide_rate(p1):
                    choice = 0
                elif self.decide_rate(tdiv(p2 * 100, 100 - p1)):
                    choice = 1
                else:
                    choice = -1
                if choice >= 0 and OPT_KIND[choice] == 0:
                    r = self.rget(8)
                    r4 = EQ_A[r] if r <= 7 else 0xFFFF
                elif choice >= 0 and OPT_KIND[choice] == 1:
                    r = self.rget(8)
                    r4 = EQ_B[r] if r <= 7 else 0xFFFF
                else:
                    r4 = 0xFFFF
                if choice >= 0:
                    v = u16at(GRP, s16(self.u["grp"]) * 0x1A)
                    if ((v - 3) & 0xFFFF) <= 2:
                        r4 = (r4 + 1) & 0xFFFF
                    elif s16(v) == 7:
                        r4 = (r4 + 1) & 0xFFFF
                    elif s16(v) == 6:
                        r4 = (r4 + 2) & 0xFFFF
                u90 = s16(self.u["x90"])
                if u90 > 0x3C:
                    r4 = (r4 + self.rget(3)) & 0xFFFF
                elif u90 > 0x1E:
                    r4 = (r4 + self.rget(2)) & 0xFFFF
                if slot20 == 2:
                    r4 = (r4 + self.rget(3)) & 0xFFFF
            elif kind == 3:
                if not self.decide_rate(10):
                    i = (i + 1) & 0xFFFF
                    prev = kind
                    continue
                r4 = u16at(GRP, s16(self.u["grp"]) * 0x1A + 0xE)
            elif kind == 4:
                if self.decide_rate(0x32):
                    r4 = 0x31B
                else:
                    i = (i + 1) & 0xFFFF
                    prev = kind
                    continue
            elif kind == 5:
                r4 = u16at(GRP, s16(self.u["grp"]) * 0x1A + 0xC)
            item = s16(r4)
            if item == -1:
                i = (i + 1) & 0xFFFF
                prev = kind
                continue
            slot20 = item
            count = 1
            if item == -2:
                c = (self.u["x90"] + 2) & 0xFFFF
                q1 = tdiv(s16(c), 10)
                f = self.fluct(q1)
                c = (c + f) & 0xFFFF
                v = s16(self.moneyv)
                prod = s16(c) * v
                q2 = tdiv(prod, 100)
                c = (c + q2) & 0xFFFF
                count = c
            if kind != 1:
                self.set_drop_item(item, s16(self.u["x92"]),
                                   s16(self.u["x94"]), s16(count))
            i = (i + 1) & 0xFFFF
            prev = kind

    def reward(self):
        B = MAP_DATA[self.cur * 0x24] & 0xFF
        if s16(self.u["a6"]) != 1:
            return
        self.kills += 1
        self.line("KILL")
        self.kill_add_inline()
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
                    eid, egrp = struct.unpack_from("<2h", DROP_TABLE,
                                                   i * 10)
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
        exp = s32(self.u["exp"])
        prod = s32((exp * self.bonus) & 0xFFFFFFFF)
        q = tdiv(prod, 100)
        amount = s32(exp + q)
        if sb < 0 or sb > 5:
            self.tail(sb, t)
            return
        if sb in (0, 2, 3, 4):
            self.line("EXP %d" % amount)
            self.hexp += amount
        elif sb == 1:
            self.acc = s32(self.acc + s16(amount))
            self.tail(sb, t)
            return
        elif sb == 5:
            self.line("EXP %d" % amount)
            self.hexp += amount
            self.boss()
            return
        self.tail(sb, t)


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "reward_golden.c"),
                         os.path.join(SRC, "reward.c"),
                         os.path.join(SRC, "drop.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "rng.c"),
                         os.path.join(SRC, "kill.c"),
                         os.path.join(SRC, "grp.c"),
                         os.path.join(SRC, "raster.c"),
                         os.path.join(SRC, "question.c"),
                                            # question_sort_flag (u111)
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    q0 = struct.unpack_from("<4H", QUEST_TABLE, 0)
    d0 = struct.unpack_from("<5H", DROP_TABLE, 0)

    def grp_with_v(*vs):
        for g in range(258):
            if s16(u16at(GRP, g * 0x1A)) in vs:
                return g
        return 180

    g_v3 = grp_with_v(3, 4, 5)
    g_v6 = grp_with_v(6)
    g_v7 = grp_with_v(7)

    common = ["map 30 30", "dropreset", "rngreset"]
    U = "unit 1 0 180 100 200 50"
    scenarios = [
        common + ["curmap 0", U + " 0 0", "reward", "dump"],
        common + ["curmap 0", U + " 0 1", "reward", "dump"],
        common + ["curmap 0", U + " 1 1", "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0],
                  "unit 1 0 %d 100 200 50 0 0" % q0[1], "reward", "reward",
                  "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0], "qkill %d 14" % q0[2],
                  "unit 1 0 %d 100 200 50 0 0" % q0[1], "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0], "qkill %d 15" % q0[2],
                  "unit 1 0 %d 100 200 50 0 0" % q0[1], "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % d0[0], "qkill %d 3" % d0[0],
                  "unit 1 0 %d 100 200 50 0 0" % d0[1], "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % d0[0], "qkill %d 3" % d0[0],
                  "inven 112 1 1 %d 5" % d0[2],
                  "unit 1 0 %d 100 200 50 0 0" % d0[1], "reward", "dump"],
        common + ["curmap 199", U + " 7 0", "reward", "dump"],
        common + ["curmap 199", U + " 3 0", "reward", "dump"],
        common + ["curmap 199", U + " 0 0", "reward", "dump"],
        common + ["curmap 1", "qtype %d 2" % q0[0],
                  "unit 1 0 %d 100 200 50 0 0" % q0[1], "reward", "dump"],
        common + ["curmap 152", "qtype %d 2" % q0[0],
                  "unit 1 0 %d 100 200 50 7 0" % q0[1], "reward", "dump"],
        common + ["curmap 152", "bonus -30",
                  "unit 1 0 1 1 1 100000 0 0", "reward", "dump"],
        common + ["curmap 0", "bonus 150",
                  "unit 1 0 1 1 1 2147483647 0 0", "reward", "dump"],
        common + ["curmap 253", U + " 0 0", "reward", "dump"],
        common + ["curmap 228", U + " 0 0", "reward", "dump"],
        common + ["curmap 239", U + " 0 0", "reward", "dump"],
        common + ["curmap 246", U + " 0 0", "reward", "dump"],
        common + ["curmap 0", "qtype %d 2" % q0[0], "qkill %d 0" % q0[2],
                  "unit 1 0 %d 100 200 50 0 0" % q0[1],
                  "qtype %d 2" % d0[0],
                  "unit 1 0 %d 100 200 50 0 0" % d0[1], "reward", "dump"],
        # kill_add real: contadores por kind y racha en el mismo frame.
        common + ["curmap 0", "kind 7", U + " 0 0", "reward", "reward",
                  "kdump", "kframe 1", U + " 0 0", "reward", "kdump",
                  "dump"],
        # kill_add + cash dungeon: cashtotal siembra counts[0]=0 (mapa idx 0)
        # y cada reward decrementa el restante del mapa (15 -> 13).
        common + ["curmap 0", "cashinit", "cashtotal 199",
                  "kind 3", U + " 0 0", "reward", "reward", "reward",
                  "kdump", "dump"],
        # kill_add: kind invalido (0xff -> -1) incrementa el contador -1.
        common + ["curmap 0", "kind 0xff", U + " 0 0", "reward", "kdump",
                  "dump"],
        # ---- tail: rama B==4 (curmap 228), b4state fijo y 8 ----
        common + ["curmap 228", "b4state 3", U + " 10 0", "reward",
                  "reward", "reward", "dump"],
        common + ["curmap 228", "b4state 8", U + " 10 0", "reward",
                  "reward", "reward", "dump"],
        common + ["curmap 228", "b4state 8", "unit 1 0 180 100 200 50 "
                  "10 61", "reward", "dump"],
        # ---- tail: *pTime < 0, rama B==2 (REWARD_B2_ITEMS + resets) ----
        common + ["curmap 199", "ptime -1", U + " 3 0", "reward", "reward",
                  "dump"],
        common + ["curmap 199", "ptime -1", "altflag 1", U + " 3 0",
                  "reward", "dump"],
        common + ["curmap 199", "ptime -1", U + " 7 0", "reward", "dump"],
        common + ["curmap 0", "ptime -1", U + " 3 0", "reward", "dump"],
        # ---- tail: switch type y loop multi-drop con u90 variado ----
        common + ["curmap 152", U + " 3 0", "reward", "reward", "dump"],
        common + ["curmap 152", "unit 1 0 180 100 200 50 3 31", "reward",
                  "dump"],
        common + ["curmap 152", "unit 1 0 180 100 200 50 3 61", "reward",
                  "dump"],
        common + ["curmap 0", U + " 0 0", "reward", "reward", "reward",
                  "dump"],
        common + ["curmap 0", "moneyv 3", "unit 1 0 180 100 200 50 0 100",
                  "reward", "reward", "reward", "reward", "reward", "dump"],
        common + ["curmap 152", "unit 1 0 %d 100 200 50 3 0" % g_v3,
                  "reward", "reward", "dump"],
        common + ["curmap 152", "unit 1 0 %d 100 200 50 3 61" % g_v6,
                  "reward", "dump"],
        common + ["curmap 152", "unit 1 0 %d 100 200 50 3 61" % g_v7,
                  "reward", "dump"],
        # ---- bloque boss: B==5 (curmap 239), type 1 ----
        common + ["curmap 239", "bseed 0xee", "party 3",
                  U + " 3 0", "reward", "dump"],
        common + ["curmap 239", "bseed 0xee", "party 3",
                  "unit 1 0 180 100 200 50 3 90", "reward", "dump"],
        common + ["curmap 239", "bseed 0xec", U + " 3 0", "reward", "dump"],
        common + ["curmap 239", "bseed 0x1a2", U + " 3 0", "reward",
                  "dump"],
        common + ["curmap 239", U + " 0 0", "reward", "dump"],
        common + ["curmap 246", "bseed 0xee", U + " 3 0", "reward", "dump"],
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
