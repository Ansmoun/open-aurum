#!/usr/bin/env python3
"""Golden de resetstat (resetMyStat @0x5d174, pdc 0x6d174, FASE A).

Referencia independiente en Python: re-parsea MAP_DATA y
BLADE_DUNGEON_DATA del ELF y replica el pseudocodigo
(extracted/pdc/resetMyStat.c) verificado contra el asm
(0x5d174-0x5d91c: preambulo + nivel por maptype del mapa SIGUIENTE +
check maptype 6 del mapa ACTUAL + exp por kind + elemento u[0x82] +
formulas de clase, jumptable uhi @0x5d424). El tail LAB_0006d91e y
FUN_0006d95e son hooks contados (fun devuelve 0x4321).

Compara el buffer completo de 0x1e0 bytes de la unidad (pre-llenado con
0xAB) y los contadores de hooks contra el CLI C `resetstat`.

Uso: python3 tests/resetstat_test.py   (desde la raiz del repo)
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")


def vaddr_to_off(data, vaddr):
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from(
            "<6I", data, o)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)


def load_data():
    data = open(SO, "rb").read()
    off = vaddr_to_off(data, 0xbe2d6)
    map_data = data[off:off + 278 * 0x24]
    off = vaddr_to_off(data, 0xc378e)
    blade = data[off:off + 1920]
    return map_data, blade


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def s8(v):
    v &= 0xFF
    return v - 0x100 if v & 0x80 else v


def i32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v & 0x80000000 else v


def mul32(a, b):
    return i32((a * b) & 0xFFFFFFFF)


def cdiv(a, b):
    q = abs(a) // abs(b)
    if (a < 0) != (b < 0):
        q = -q
    return q


class Ref:
    def __init__(self, map_data, blade):
        self.map_data = map_data
        self.blade = blade

    def map_rec(self, m):
        return self.map_data[m * 0x24:(m + 1) * 0x24]

    def u16_at(self, buf, off):
        return struct.unpack_from("<H", buf, off)[0]

    def w32(self, u, off, v):
        struct.pack_into("<I", u, off, v & 0xFFFFFFFF)

    def w16(self, u, off, v):
        struct.pack_into("<H", u, off, v & 0xFFFF)

    def reset(self, u, env, hooks):
        a6 = s16(self.u16_at(u, 0xa6))
        if a6 == 1:
            r2 = 1
        else:
            r2 = hooks["fun"](u)
        u[0xda] = 0
        u[0xdb] = 0
        self.w32(u, 0x20, 10)
        self.w32(u, 0x28, 10)
        for o in (0x34, 0x38, 0x3c, 0x40):
            self.w32(u, o, r2)
        for o in range(0x44, 0x64, 4):
            self.w32(u, o, 0)
        for o in (0x70, 0x78, 0x7a, 0x7c):
            self.w16(u, o, r2 & 0xFFFF)
        for o in (0x64, 0x66, 0x68, 0x6a, 0x7e, 0x80):
            self.w16(u, o, 0)

        cur = self.map_rec(env["curmap"])
        nxt = self.map_rec(env["nextmap"])
        self.w16(u, 0x90, s16(s8(cur[8])) & 0xFFFF)
        level = cur[8]
        if env["hardcore"]:
            level = (cur[8] + 0x46) & 0xFFFF
            self.w16(u, 0x90, level)

        next_type = s16(self.u16_at(nxt, 0))
        common = False
        if next_type == 1:
            g = s8(env["b6"])
            cls = s8(env["b9"])
            t = s16(self.u16_at(self.blade, (g * 0x14 + cls) * 0x10 + 4))
            if cls > 0x13:
                t = s16(self.u16_at(self.blade,
                                    ((g + 1) * 0x14 - 1) * 0x10 + 4))
            level = cur[8] - 1 + t
            common = True
        elif next_type == 2:
            level = self.u16_at(env["party"], 0x90) + self.u16_at(nxt, 8)
            common = True
        elif next_type == 4:
            if s8(u[0x12]) != 0xA:
                level = (self.u16_at(env["party"], 0x90) +
                         self.u16_at(nxt, 8)) & 0xFFFF
                self.w16(u, 0x90, level)
                if s16(level) > 199:
                    self.w16(u, 0x90, 199)
                u[0x12] = 4
        elif next_type == 5:
            level = (self.u16_at(env["party"], 0x90) +
                     self.u16_at(nxt, 8) + env["wave5"])
            common = True
        if common:
            level &= 0xFFFF
            self.w16(u, 0x90, level)
            if s16(level) > 199:
                self.w16(u, 0x90, 199)

        if s16(self.u16_at(cur, 0)) == 6:
            level = env["wave6"]
            self.w16(u, 0x90, level)
            u[0x83] = 2

        lvl_mem = s16(self.u16_at(u, 0x90))
        if lvl_mem == 1:
            exp = 0 if ((u[0x12] - 9) & 0xFF) <= 1 else 2
        else:
            kind = s8(u[0x12])
            if (kind & 0xFFFFFFFF) > 10:
                exp = 5 * (lvl_mem - 1)
            elif kind in (3, 4, 5, 7):
                exp = 20 * (lvl_mem - 1)
            elif kind == 6:
                exp = 50 * (lvl_mem - 1)
            elif kind == 8:
                exp = 4 * (lvl_mem - 1)
            elif kind in (9, 10):
                exp = 0
            else:
                exp = 5 * (lvl_mem - 1)
        self.w32(u, 0x88, exp)

        sv5 = sv25 = sv37 = sv6 = 0
        e = s8(u[0x82])
        if ((e - 1) & 0xFFFFFFFF) <= 3:
            b = cdiv(s16(level), 10) * 5 + 50
            if e == 1:
                self.w16(u, 0x68, 300)
                sv5 = b
            elif e == 2:
                self.w16(u, 0x6a, 300)
                sv25 = b
            elif e == 3:
                self.w16(u, 0x66, 300)
                sv37 = b
            else:
                self.w16(u, 0x64, 300)
                sv6 = b

        if u[0x12] > 10:
            hooks["tail"](u)
            return

        lvl = s16(level)
        d27 = cdiv(mul32(lvl, 0x1B), 10)
        d30 = cdiv(lvl, 0x1E)
        d5 = cdiv(lvl, 5)
        sq = mul32(lvl + 2, lvl + 2)
        kind = u[0x12]

        def v40():
            return d27 + mul32(d5, d30) + mul32(lvl, 3) + 0x14

        def hp():
            return cdiv(mul32(d27 + mul32(d5, d30) + mul32(lvl, 3),
                              0x12) + 0x168, 10)

        if kind in (0, 8, 9):
            a = cdiv(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10)
            self.w32(u, 0x20, a + 100)
            self.w32(u, 0x1c, a + 100)
            self.w32(u, 0x28, lvl)
            self.w32(u, 0x24, lvl)
            def_ = v40() - lvl - 3
            self.w32(u, 0x40, v40())
            self.w32(u, 0x38, v40())
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
            self.w16(u, 0x70, cdiv(sq + 0x32, 0xF) & 0xFFFF)
            self.w16(u, 0x78, 0x50)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 100)
        elif kind == 1:
            a = cdiv(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10)
            b = cdiv(mul32(a, 0xF) + 0x5DC, 10)
            self.w32(u, 0x20, b)
            self.w32(u, 0x1c, b)
            self.w32(u, 0x28, lvl)
            self.w32(u, 0x24, lvl)
            v38 = v40()
            def_ = v38 - lvl - 3
            self.w32(u, 0x40, v38)
            self.w32(u, 0x38, v38)
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
            self.w16(u, 0x70, cdiv(sq + 0x32, 0xF) & 0xFFFF)
            self.w16(u, 0x78, 0x3C)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 200)
        elif kind == 2:
            a = cdiv(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10)
            b = cdiv(a + 100, 2)
            self.w32(u, 0x20, b)
            self.w32(u, 0x1c, b)
            self.w32(u, 0x28, lvl)
            self.w32(u, 0x24, lvl)
            v36 = v40()
            self.w32(u, 0x40, v36)
            self.w32(u, 0x38, v36)
            def_ = v36 - lvl - 3
            self.w16(u, 0x70, cdiv(sq + 0x32, 0xF) & 0xFFFF)
            self.w16(u, 0x78, 0x3C)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 100)
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
        elif kind == 3:
            a = cdiv(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10)
            b = mul32(a + 100, 5)
            self.w32(u, 0x20, b)
            self.w32(u, 0x1c, b)
            self.w32(u, 0x28, lvl)
            self.w32(u, 0x24, lvl)
            self.w32(u, 0x40, hp())
            self.w32(u, 0x38, hp())
            def_ = hp() - lvl - 3
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
            self.w16(u, 0x70, cdiv(sq + 0x32, 0xF) & 0xFFFF)
            self.w16(u, 0x78, 0x50)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 100)
        elif kind in (4, 7):
            a = cdiv(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10)
            m = cdiv(mul32(a, 0xF) + 0x5DC, 10)
            b = mul32(m, 5)
            self.w32(u, 0x20, b)
            self.w32(u, 0x1c, b)
            self.w32(u, 0x28, lvl)
            self.w32(u, 0x24, lvl)
            self.w32(u, 0x40, hp())
            self.w32(u, 0x38, hp())
            def_ = hp() - lvl - 3
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
            self.w16(u, 0x70, cdiv(sq + 0x32, 0xF) & 0xFFFF)
            self.w16(u, 0x78, 0x3C)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 200)
        elif kind == 5:
            a = cdiv(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10)
            b = mul32(cdiv(a + 100, 2), 5)
            self.w32(u, 0x20, b)
            self.w32(u, 0x1c, b)
            self.w32(u, 0x28, lvl)
            self.w32(u, 0x24, lvl)
            self.w32(u, 0x40, hp())
            self.w32(u, 0x38, hp())
            def_ = hp() - lvl - 3
            self.w16(u, 0x70, cdiv(sq + 0x32, 0xF) & 0xFFFF)
            self.w16(u, 0x78, 0x3C)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 100)
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
        elif kind == 6:
            x = mul32(cdiv(mul32(mul32(lvl, lvl), 0x69) + 0x1D4C, 10), 10)
            self.w32(u, 0x20, x)
            self.w32(u, 0x1c, x)
            if lvl < 0x14:
                self.w32(u, 0x20, cdiv(x, 3))
            x = cdiv(mul32(struct.unpack_from("<I", u, 0x20)[0], 7), 10)
            self.w32(u, 0x20, x)
            self.w32(u, 0x1c, x)
            self.w32(u, 0x40, hp())
            self.w32(u, 0x38, hp())
            def_ = hp() - lvl - 3
            self.w32(u, 0x3c, def_)
            self.w32(u, 0x34, def_)
            t = cdiv(mul32(mul32(lvl, 0x12) + 0x24, lvl + 2), 10)
            self.w16(u, 0x70, cdiv(t + 100, 0x28) & 0xFFFF)
            self.w16(u, 0x78, 0x50)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x7e, 200)
        else:  # kind == 10
            for o in (0x20, 0x1c, 0x28, 0x24):
                self.w32(u, o, 1)
            def_ = cdiv(s16(self.u16_at(env["party"], 0x20)), 5)
            self.w32(u, 0x34, def_)
            self.w32(u, 0x38, def_)
            self.w16(u, 0x70, 0)
            self.w16(u, 0x7c, 0)
            self.w16(u, 0x78, 100)
            self.w16(u, 0x7e, 200)

        self.w32(u, 0x48, cdiv(mul32(def_, sv37), 100))
        self.w32(u, 0x44, cdiv(mul32(def_, sv6), 100))
        self.w32(u, 0x4c, cdiv(mul32(def_, sv5), 100))
        self.w32(u, 0x50, cdiv(mul32(def_, sv25), 100))

        hooks["tail"](u)


def run_cli(args):
    out = subprocess.run([BIN, "x", "resetstat"] + [str(a) for a in args],
                         capture_output=True, text=True)
    if out.returncode != 0:
        raise RuntimeError("CLI fallo: %s" % out.stderr)
    lines = out.stdout.strip().split("\n")
    fun = int(lines[0].split()[1])
    tail = int(lines[1].split()[1])
    uhx = lines[2].split()[1]
    return fun, tail, uhx


def main():
    map_data, blade = load_data()
    ref = Ref(map_data, blade)
    passed = failed = 0

    def check(name, a6, hardcore, curmap, nextmap, b6, b9, party90, party20,
              wave5, wave6, u2, u12, u82):
        nonlocal passed, failed
        u = bytearray([0xAB] * 0x1E0)
        struct.pack_into("<h", u, 2, u2 & 0xFFFF)
        struct.pack_into("<H", u, 0xa6, a6 & 0xFFFF)
        u[0x12] = u12 & 0xFF
        u[0x82] = u82 & 0xFF
        party = bytearray(0x100)
        struct.pack_into("<H", party, 0x90, party90 & 0xFFFF)
        struct.pack_into("<H", party, 0x20, party20 & 0xFFFF)
        b9arr = bytearray([b9 & 0xFF] * 8)
        hooks = {"fun": 0, "tail": 0}

        def fun_h(_u):
            hooks["fun"] += 1
            return 0x4321

        def tail_h(_u):
            hooks["tail"] += 1

        env = {"curmap": curmap, "nextmap": nextmap, "hardcore": hardcore,
               "b6": b6, "b9": b9, "party": party, "wave5": wave5,
               "wave6": wave6}
        ref.reset(u, env, {"fun": fun_h, "tail": tail_h})
        want = "%d %d %s" % (hooks["fun"], hooks["tail"], bytes(u).hex())
        got = "%d %d %s" % run_cli([a6, hardcore, curmap, nextmap, b6, b9,
                                    party90, party20, wave5, wave6, u2,
                                    u12, u82])
        if got == want:
            passed += 1
        else:
            failed += 1
            print("FALLO %s\n  want %s\n  got  %s" % (name, want, got))

    nt = {0: 9, 1: 152, 2: 199, 3: 253, 4: 228, 5: 239, 6: 246}

    for a6 in (0, 1):
        for kind in range(11):
            check("kind%d a6=%d" % (kind, a6), a6, 0, 9, 9, 0, 2, 30, 77, 3,
                  12, 1, kind, 2)

    for t in (1, 2, 4, 5):
        for p90 in (1, 30, 210):
            check("nt%d p90=%d" % (t, p90), 1, 0, 9, nt[t], 0, 2, p90, 77, 3,
                  12, 1, 3, 2)
    for t in (0, 6):
        check("nt%d" % t, 1, 0, 9, nt[t], 0, 2, 30, 77, 3, 12, 1, 3, 2)

    for cur in (246, 70):
        for hard in (0, 1):
            for t in (0, 1, 6):
                check("cur%d h%d nt%d" % (cur, hard, t), 1, hard, cur, nt[t],
                      0, 2, 30, 77, 3, 12, 1, 3, 2)

    for e in (0, 1, 2, 3, 4, 5, 0x80):
        check("elem%d" % e, 1, 0, 9, 9, 0, 2, 30, 77, 3, 12, 1, 3, e)

    for k in (11, 0x80, 0xFF):
        check("tailkind%d" % k, 1, 0, 9, 9, 0, 2, 30, 77, 3, 12, 1, k, 2)

    check("mt4 skip kind10", 1, 0, 9, nt[4], 0, 2, 30, 77, 3, 12, 1, 0xA, 2)

    for b6 in (0, 3):
        for b9 in (0, 5, 19, 20, 25):
            check("mt1 g%d c%d" % (b6, b9), 1, 0, 9, nt[1], b6, b9, 30, 77, 3,
                  12, 1, 3, 2)

    for a6 in (0, 1):
        check("case10 p20neg a6=%d" % a6, a6, 0, 9, 9, 0, 2, 30, -77, 3, 12,
              1, 10, 2)

    for kind in range(11):
        check("lvl74 kind%d" % kind, 1, 0, 74, 9, 0, 2, 30, 77, 3, 12, 1,
              kind, 2)

    print("resetstat golden: %d checks, %d fallos" % (passed + failed, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
