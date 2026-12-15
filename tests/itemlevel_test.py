#!/usr/bin/env python3
"""Golden de item_set_level (setItemLevel @0x63bb0..0x64226, u279).

El espejo python se calcula desde el ELF original (ITEM_DATA @0xeeaf0,
ITEM_OPTION_DATA @0xe7bc2, ITEM_NAME @0xf69ad, WEAPON_TYPE_TAB @0x779f3,
WEAPON_TYPE_OPTION_DATA @0xd8d7b, ARMOR_TYPE_OPTION_DATA @0xd8d57), no
desde el C del port. El RNG se replica con el espejo lrand48 + xorshift
de tests/rng_test.py, con time() = 1000000 constante (el driver C
interpone time). Compila tests/itemlevel_golden.c + port/src/item.c +
port/src/rng.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/itemlevel_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
ITEM_OPTION_DATA = elf.read(0xE7BC2, 868 * 0x1A)
ITEM_NAME_RAW = elf.read(0xF69AD, 868 * 0x2D)
WEAPON_TYPE_TAB = list(struct.unpack("17b", elf.read(0x779F3, 17)))
WEP_OPT_TAB = elf.read(0xD8D7B, 36)
ARM_OPT_TAB = elf.read(0xD8D57, 36)

checks = 0

M48 = (1 << 48) - 1
A48 = 0x5DEECE66D
C48 = 0xB


class Lcg:
    def __init__(self):
        self.x = 0

    def srand48(self, seed):
        self.x = ((seed & 0xFFFFFFFF) << 16 | 0x330E) & M48

    def lrand48(self):
        self.x = (A48 * self.x + C48) & M48
        return self.x >> 17


lcg = Lcg()
STATE0 = list(struct.unpack("<16I", elf.read(0xB777C, 64)))
TIME_CONST = 1000000


class Rng:
    def __init__(self):
        self.tab = list(STATE0)
        self.idx = 0

    def urand(self):
        a = lcg.lrand48()
        b = lcg.lrand48()
        c = lcg.lrand48()
        return ((c & 0x7F) << 24) | ((b & 0xFFF) << 12) | (a & 0xFFF)

    def get(self, n):
        i = self.idx
        a = self.tab[i]
        b = self.tab[(i + 13) & 15]
        a = (a ^ ((a << 16) & 0xFFFFFFFF) ^ b) & 0xFFFFFFFF
        r6 = ((b << 15) ^ a) & 0xFFFFFFFF
        b = (b ^ (b >> 11)) & 0xFFFFFFFF
        t = (b ^ r6) & 0xFFFFFFFF
        j = (i + 15) & 15
        self.tab[i] = t
        self.idx = j
        tj = self.tab[j]
        out = ((tj << 2) ^ tj ^ r6 ^ t ^ ((b << 28) & 0xFFFFFFFF) ^
               (((t << 5) & 0xFFFFFFFF) & 0xDA442D20) ^ ((r6 << 18) & 0xFFFFFFFF)) & 0xFFFFFFFF
        self.tab[j] = out
        if n > 0:
            self.urand()
            lcg.srand48((TIME_CONST + out) & 0xFFFFFFFF)
            r = self.urand()
            return r % n
        return 0


def s16(v):
    if isinstance(v, (bytes, bytearray)):
        return struct.unpack("<h", bytes(v[:2]))[0]
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def tdiv(a, b):
    """Division con truncamiento hacia 0 (semantica C / __aeabi_idiv)."""
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


LEG_INC = [200, 300, 12, 15, 8, 30, 30, 30, 30, 5,
           5, 5, 5, 10, 8, 0, 5, 72, 8, 8,
           100, 40, 60, 98, 0, 98, 35, 35, 8, 0,
           11, 0, 0, 11]


def legend_bonus(base, level, stat_id):
    if level <= 99:
        return base
    if (stat_id & 0xFFFFFFFF) > 0x21:
        return base
    return base + LEG_INC[stat_id]


def weapon_type(item_id):
    if item_id < 0:
        return -1
    t = ITEM_DATA[item_id * 9]
    if t > 0x10:
        return -1
    return WEAPON_TYPE_TAB[t]


def weapon_sub(id_):
    return s8(ITEM_DATA[id_ * 9])


def set_level(b, id_, arg3, level, m):
    """Espejo insn-a-insn de setItemLevel @0x63bb0 (u279, con las 3
    correcciones binarias al contrato §6)."""
    def G(n):
        return m.get(n)

    opt = ITEM_OPTION_DATA
    b[0x10:0x12] = struct.pack("<h", level)
    b[0:2] = struct.pack("<h", id_ & 0xFFFF)
    b[2:4] = struct.pack("<h", 1)
    name = ITEM_NAME_RAW[id_ * 0x2D:(id_ + 1) * 0x2D].split(b"\x00")[0]
    b[0x2A:0x2A + len(name) + 1] = name + b"\x00"

    r = 0
    if id_ <= 0x363 and s16(opt[id_ * 0x1A + 0x18] | (opt[id_ * 0x1A + 0x19] << 8)) > 0:
        tipo = ITEM_DATA[id_ * 9 + 1]
        if tipo in (3, 4):
            r = G(3)
        else:
            r = G(100)
            if level <= 29:
                if r <= 0x32:
                    r = 0
                elif r - 0x33 <= 0x1D:
                    r = 1
                elif r - 0x51 <= 0x11:
                    r = 2
                else:
                    r = 3
            else:
                if r <= 0x28:
                    r = 0
                elif r - 0x29 <= 0x22:
                    r = 1
                elif r - 0x4C <= 0x13:
                    r = 2
                else:
                    r = 3
    b[4] = r & 0xFF

    for off in (6, 8, 0x0A):
        b[off:off + 2] = b"\xff\xff"
    b[0x0C:0x10] = b"\x00\x00\x00\x00"
    b[0x12] = arg3 & 0xFF
    sub1 = ITEM_DATA[id_ * 9 + 1]
    if s8(sub1) > 2:
        b[0x12] = sub1
    elif (ITEM_DATA[id_ * 9] & 0xFF) > 0x10:
        b[0x12] = sub1

    o = id_ * 0x1A
    b[0x14:0x16] = opt[o + 0x0A:o + 0x0C]
    b[0x16:0x18] = opt[o + 0x0E:o + 0x10]
    b[0x18] = opt[o + 0x10] & 0xFF
    b[0x19] = opt[o + 0x14] & 0xFF
    b[0x1A:0x1E] = b"\xff" * 4
    b[0x1E:0x20] = opt[o + 0x12:o + 0x14]
    b[0x20:0x22] = opt[o + 0x16:o + 0x18]
    b[0x22:0x2A] = b"\x00" * 8

    if b[0x12] in (3, 4):
        v = legend_bonus(s16(opt[o + 0x12] | (opt[o + 0x13] << 8)), level, s8(b[0x12]))
        b[0x1E:0x20] = struct.pack("<h", v)
        v = legend_bonus(s16(b[0x20:0x22]), level, s8(b[0x19]))
        b[0x20:0x22] = struct.pack("<h", v)

    lvl = level & 0xFFFF
    wt = weapon_type(id_)
    if wt == 0:
        t12 = b[0x12]
        if t12 == 1:
            lvl += 1
        elif t12 == 3:
            lvl += 2
        elif t12 in (2, 4):
            lvl += 3
        lvl &= 0xFFFF
        atk = tdiv(4 * lvl, 3) + 0x21
        lvl2 = (lvl * lvl) & 0xFFFFFFFF
        num = (0x23 * lvl2) & 0xFFFFFFFF
        if num >= 0x80000000:
            num -= 0x100000000
        atk += tdiv(num, 625)
        atk &= 0xFFFF
        b[0x16:0x18] = struct.pack("<H", atk)
        sub = weapon_sub(id_)
        if 0 <= sub <= 8:
            a = s16(atk)
            if sub == 0:
                a = a - tdiv(a, 10)
            elif sub == 1:
                a2 = a + tdiv(3 * a, 100)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(15 * a2, 100)
            elif sub == 2:
                a2 = a + tdiv(a, 50)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(a2, 20)
            elif sub == 3:
                a2 = a + tdiv(a, 20)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(15 * a2, 100)
            elif sub == 4:
                a2 = a + tdiv(46 * a, 100)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(15 * a2, 100)
            elif sub == 5:
                a2 = a + tdiv(48 * a, 100)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(a2, 20)
            elif sub == 6:
                a2 = a + tdiv(49 * a, 100)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(a2, 5)
            elif sub == 7:
                a2 = a + tdiv(27 * a, 100)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(15 * a2, 100)
            elif sub == 8:
                a2 = a + tdiv(a, 25)
                b[0x16:0x18] = struct.pack("<H", a2 & 0xFFFF)
                a = a2 - tdiv(a2, 10)
            b[0x14:0x16] = struct.pack("<H", a & 0xFFFF)
    elif wt == 1:
        sub = weapon_sub(id_)
        if 9 <= sub <= 16:
            if sub == 9:
                v = lvl + 6
                b[0x14:0x16] = struct.pack("<H", v & 0xFFFF)
                v = tdiv(lvl, 10) + 5
                b[0x16:0x18] = struct.pack("<H", v & 0xFFFF)
            elif sub == 10:
                v = tdiv(9 * lvl, 10) + 4
                b[0x14:0x16] = struct.pack("<H", v & 0xFFFF)
                b[0x16:0x18] = b"\x00\x00"
            elif sub in (11, 12, 13):
                v = tdiv(6 * lvl, 10) + 3
                b[0x14:0x16] = struct.pack("<H", v & 0xFFFF)
                b[0x16:0x18] = b"\x00\x00"
            elif sub == 14:
                v = (s16(lvl) + 10) * 2
                b[0x14:0x16] = struct.pack("<H", v & 0xFFFF)
                b[0x16:0x18] = b"\x00\x00"
            elif sub == 15:
                v = lvl * 10
                b[0x14:0x16] = struct.pack("<H", v & 0xFFFF)
                b[0x16:0x18] = b"\x00\x00"
            elif sub == 16:
                v = tdiv(lvl, 5) + 1
                b[0x14:0x16] = struct.pack("<H", v & 0xFFFF)
                b[0x16:0x18] = b"\x00\x00"
    if wt == -1:
        return

    dice = 0
    tipo = s8(b[0x12])
    if tipo == 1:
        dice = G(2) + 1
        q = tdiv(s16(b[0x16:0x18]), 100) & 0xFFFF
        r0 = s16(b[0x14:0x16])
        rr = G(s16(tdiv(r0, 100)))
        rr = s16(rr)
        rr += b[0x14:0x16][0] | (b[0x14:0x16][1] << 8)
        b[0x14:0x16] = struct.pack("<H", rr & 0xFFFF)
        rr = G(q)
        rr += b[0x16:0x18][0] | (b[0x16:0x18][1] << 8)
        b[0x16:0x18] = struct.pack("<H", rr & 0xFFFF)
    elif tipo in (2, 4):
        dice = G(3) + (3 if tipo == 2 else 1)
        d16 = s16(b[0x16:0x18])
        q = tdiv(d16 * 3, 100) & 0xFFFF
        d14 = b[0x14:0x16][0] | (b[0x14:0x16][1] << 8)
        rr = G(s16(tdiv(s16(d14) * 3, 100)))
        rr = s16(rr)
        rr += d14
        b[0x14:0x16] = struct.pack("<H", rr & 0xFFFF)
        rr = G(q)
        rr += b[0x16:0x18][0] | (b[0x16:0x18][1] << 8)
        b[0x16:0x18] = struct.pack("<H", rr & 0xFFFF)
    elif tipo == 3:
        q = tdiv(s16(b[0x16:0x18]), 50) & 0xFFFF
        d14 = b[0x14:0x16][0] | (b[0x14:0x16][1] << 8)
        rr = G(s16(tdiv(s16(d14), 50)))
        rr = s16(rr)
        rr += d14
        b[0x14:0x16] = struct.pack("<H", rr & 0xFFFF)
        rr = G(q)
        rr += b[0x16:0x18][0] | (b[0x16:0x18][1] << 8)
        b[0x16:0x18] = struct.pack("<H", rr & 0xFFFF)
        dice = 0

    if weapon_type(id_) == 0:
        d14 = s16(b[0x14:0x16])
        d16u = b[0x16:0x18][0] | (b[0x16:0x18][1] << 8)
        if d14 >= s16(d16u):
            v = (d16u - 1) & 0xFFFF
            b[0x14:0x16] = struct.pack("<H", v)

    assigned = 0
    for k in range(5):
        if s8(b[0x18 + k]) != -1:
            assigned += 1

    wt = weapon_type(id_)
    if wt == 0:
        tab = WEP_OPT_TAB
        i = 0
        opt_id = 0
        bound = s8(dice)
        while i < bound:
            t12 = b[0x12]
            if t12 == 1:
                opt_id = G(8)
            elif t12 == 2:
                opt_id = G(14)
            elif t12 in (3, 4):
                opt_id = G(18)
            n = tdiv(s16(b[0x10:0x12]), 10) + 1
            roll = G(n) & 0xFF
            n = tdiv(s16(b[0x10:0x12]), 10) + 1
            half = tdiv(n, 2)
            if s8(roll) < half:
                roll = half & 0xFF
            hit = False
            for j in range(assigned):
                if s8(b[0x18 + j]) == s8(tab[2 * opt_id]):
                    old = b[0x1E + 2 * j] | (b[0x1F + 2 * j] << 8)
                    val = (old + s8(tab[2 * opt_id + 1]) * s8(roll)) & 0xFFFF
                    b[0x1E + 2 * j] = val & 0xFF
                    b[0x1F + 2 * j] = (val >> 8) & 0xFF
                    hit = True
                    break
            if not hit:
                val = (s8(tab[2 * opt_id + 1]) * s8(roll)) & 0xFFFF
                b[0x18 + i] = tab[2 * opt_id] & 0xFF
                b[0x1E + 2 * i] = val & 0xFF
                b[0x1F + 2 * i] = (val >> 8) & 0xFF
                if val == 0:
                    val = 1
                    b[0x1E + 2 * i] = 1
                    b[0x1F + 2 * i] = 0
                assigned += 1
            i += 1
    elif wt == 1:
        tab = ARM_OPT_TAB
        i = 0
        opt_id = 0
        bound = s8(dice)
        while i < bound:
            t12 = b[0x12]
            if t12 == 1:
                opt_id = G(7)
            elif t12 == 2:
                opt_id = G(14)
            elif t12 in (3, 4):
                opt_id = G(18)
            n = tdiv(s16(b[0x10:0x12]), 10) + 1
            roll = G(n) & 0xFF
            n = tdiv(s16(b[0x10:0x12]), 10) + 1
            half = tdiv(n, 2)
            if s8(roll) < half:
                roll = half & 0xFF
            hit = False
            for j in range(assigned):
                if s8(b[0x18 + j]) == s8(tab[2 * opt_id]):
                    old = b[0x1E + 2 * j] | (b[0x1F + 2 * j] << 8)
                    val = (old + s8(tab[2 * opt_id + 1]) * s8(roll)) & 0xFFFF
                    b[0x1E + 2 * j] = val & 0xFF
                    b[0x1F + 2 * j] = (val >> 8) & 0xFF
                    hit = True
                    break
            if not hit:
                val = (s8(tab[2 * opt_id + 1]) * s8(roll)) & 0xFFFF
                b[0x18 + i] = tab[2 * opt_id] & 0xFF
                b[0x1E + 2 * i] = val & 0xFF
                b[0x1F + 2 * i] = (val >> 8) & 0xFF
                if val == 0:
                    val = 1
                    b[0x1E + 2 * i] = 1
                    b[0x1F + 2 * i] = 0
                assigned += 1
            i += 1


def mirror_sil(id_, arg3, level):
    b = bytearray(b"\xAA" * 87)
    set_level(b, id_, arg3, level, Rng())
    return bytes(b)


def mirror_set(id_):
    b = bytearray(b"\xAA" * 87)
    if weapon_type(id_) != -1:
        level = s16(ITEM_OPTION_DATA[id_ * 0x1A + 6] | (ITEM_OPTION_DATA[id_ * 0x1A + 7] << 8))
        set_level(b, id_, 0x5A, level, Rng())
        return bytes(b)
    b[2:4] = struct.pack("<h", 1)
    b[0:2] = struct.pack("<h", id_ & 0xFFFF)
    name = ITEM_NAME_RAW[id_ * 0x2D:(id_ + 1) * 0x2D].split(b"\x00")[0]
    b[0x2A:0x2A + len(name) + 1] = name + b"\x00"
    b[0x10:0x12] = struct.pack("<h", 0)
    b[0x12] = 0x5A
    b[4] = 0
    for off in (6, 8, 0x0A):
        b[off:off + 2] = b"\xff\xff"
    b[0x0C] = 0
    b[0x0E:0x10] = b"\x00\x00"
    b1 = ITEM_DATA[id_ * 9 + 1]
    b[0x14:0x16] = b"\xff\xff"
    b[0x16:0x18] = b"\xff\xff"
    b[0x12] = b1
    for off in range(0x18, 0x1E):
        b[off] = 0xFF
    for off in range(0x1E, 0x2A, 2):
        b[off:off + 2] = b"\x00\x00"
    return bytes(b)


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "itemlevel_golden.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    wsub = {}
    asub = {}
    for i in range(868):
        t = ITEM_DATA[i * 9]
        if t <= 8:
            wsub.setdefault(t, []).append(i)
        elif 9 <= t <= 16:
            asub.setdefault(t, []).append(i)

    print("subs arma:", {k: len(v) for k, v in sorted(wsub.items())})
    print("subs armor:", {k: len(v) for k, v in sorted(asub.items())})

    casos = []
    for sub in sorted(wsub):
        ids = wsub[sub]
        for i in (ids[0], ids[len(ids) // 2], ids[-1]):
            for lvl in (1, 29, 30, 55, 99, 100):
                casos.append((i, 0, lvl))
    for sub in sorted(asub):
        ids = asub[sub]
        for i in (ids[0], ids[len(ids) // 2], ids[-1]):
            for lvl in (1, 29, 30, 55, 99, 100):
                casos.append((i, 0, lvl))

    no_wep = [i for i in range(868) if weapon_type(i) == -1]
    for i in (no_wep[0], no_wep[len(no_wep) // 2], no_wep[-1]):
        for lvl in (10, 120):
            casos.append((i, 3, lvl))

    wep_any = wsub[sorted(wsub)[0]][0]
    arm_any = asub[sorted(asub)[0]][0]
    for i in (wep_any, arm_any):
        for arg3 in (0, 1, 2, 3, 4, 5, 0xFF):
            casos.append((i, arg3, 120))

    niveles = [s16(ITEM_OPTION_DATA[wep_any * 0x1A + 6] |
                   (ITEM_OPTION_DATA[wep_any * 0x1A + 7] << 8)),
               s16(ITEM_OPTION_DATA[arm_any * 0x1A + 6] |
                   (ITEM_OPTION_DATA[arm_any * 0x1A + 7] << 8))]
    for i, lv in zip((wep_any, arm_any), niveles):
        casos.append((i, 2, lv))
        casos.append((i, 4, lv))

    for (i, arg3, lvl) in casos:
        got = bytes.fromhex(run("sil", i, arg3, lvl))
        want = mirror_sil(i, arg3, lvl)
        assert got == want, ("sil", i, arg3, lvl, got.hex(), want.hex())
        checks += 1

    for i in (wep_any, arm_any, no_wep[0], no_wep[-1], 0, 757, 866, 867):
        got = bytes.fromhex(run("set", i))
        want = mirror_set(i)
        assert got == want, ("set", i, got.hex(), want.hex())
        checks += 1

    print("itemlevel golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
