#!/usr/bin/env python3
"""Golden de unitstatus.c (setUnitStatus @0x58df0, setSimpleInfo @0x4bf24,
endEvenPlayTime @0x261c8, getCashDungeonPlayStruct @0x50d90). El espejo
python se escribe desde el asm (capstone), NO desde el C del port. El RNG
es el real (rng_test.Rng, xorshift + decide; el driver usa rngreset).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/unitstatus_golden_bin"

sys.path.insert(0, TESTS)
import rng_test

DAT_68EC8 = 0x00FFFFFF          # word crudo @0x58ec8 (ff ff ff 00)

checks = 0


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


class Mirror:
    def __init__(self):
        self.out = []
        self.u = bytearray(0x100)
        self.buf = bytearray(0x80)
        self.ef = bytearray(8)
        self.cash = 0
        self.hero = 0
        self.hero_flag = 0
        self.rng = None

    def line(self, s):
        self.out.append(s)

    def cmd(self, tokens):
        c = tokens[0]
        if c == "uinit":
            self.u = bytearray(0x100)
        elif c == "ub":
            self.u[int(tokens[1])] = int(tokens[2], 0) & 0xFF
        elif c == "uh":
            off = int(tokens[1])
            v = int(tokens[2], 0) & 0xFFFF
            self.u[off] = v & 0xFF
            self.u[off + 1] = v >> 8
        elif c == "uw":
            off = int(tokens[1])
            v = int(tokens[2], 0) & 0xFFFFFFFF
            for k in range(4):
                self.u[off + k] = (v >> (8 * k)) & 0xFF
        elif c == "hero":
            self.hero = int(tokens[1])
        elif c == "heroflag":
            self.hero_flag = int(tokens[1]) & 0xFF
        elif c == "rngreset":
            self.rng = rng_test.Rng()
        elif c == "setst":
            self.set_status(int(tokens[1], 0))
        elif c == "bwe":
            self.set_bwe(int(tokens[1], 0))
        elif c == "si":
            txt = tokens[1].encode()
            self.buf = bytearray(0x80)
            self.buf[0:len(txt)] = txt
            self.buf[0x40:0x44] = (0x23).to_bytes(4, "little")
        elif c == "eeptset":
            self.ef = bytearray(8)
            self.ef[0] = int(tokens[1]) & 0xFF
            self.ef[4:8] = (int(tokens[2]) & 0xFFFFFFFF).to_bytes(4, "little")
        elif c == "eept":
            self.ef[0] = 0
            self.ef[4:8] = b"\0\0\0\0"
        elif c == "cashset":
            self.cash = int(tokens[1], 0) & 0xFFFFFFFF
        elif c == "cashget":
            self.line("CASH %d" % self.cash)
        elif c == "dump":
            self.line("US ac=%d c9=%d ca=%d cc=%d d0=%d d4=%d d5=%d x14=%d "
                      "st=%d hf=%d ef=%d,%d cash=%d buf=%s" % (
                          self.u[0xac] | (self.u[0xad] << 8), self.u[0xc9],
                          self.u[0xca], int.from_bytes(self.u[0xcc:0xd0],
                                                       "little", signed=True),
                          int.from_bytes(self.u[0xd0:0xd4],
                                         "little", signed=True),
                          self.u[0xd4], self.u[0xd5],
                          int.from_bytes(self.u[0x14:0x18],
                                         "little", signed=True),
                          s8(self.u[0x96]), self.hero_flag, self.ef[0],
                          int.from_bytes(self.ef[4:8], "little", signed=True),
                          self.cash, self.buf[:0x44].hex()))

    def set_bwe(self, effect):
        # setBaseWeaponEffect @0x47712: u[0xd4] = effect; si 0x22:
        # u[0xc9] = 0 + setUnitStatus(u, 0x2d) + u[0xd5] = 0x1e.
        self.u[0xD4] = effect & 0xFF
        if effect != 0x22:
            return
        self.u[0xC9] = 0
        self.set_status(0x2D)
        self.u[0xD5] = 0x1E

    def decide(self, rate):
        if self.rng is None:
            self.rng = rng_test.Rng()
        return self.rng.decide(rate)

    def set_status(self, status):
        if s8(self.u[0x96]) != status:
            self.u[0xac] = 0
            self.u[0xad] = 0
        self.u[0x96] = status & 0xFF
        if status == 5:
            if (self.u[0xac] | (self.u[0xad] << 8)) != 0:
                return
            b = self.u[0xc9]
            if b == 2 or b == 4:
                return
            self.u[0xca] = b
            self.u[0xd0:0xd4] = self.u[0xcc:0xd0]
            if b > 7:
                return
            bit = 1 << b
            if bit & 0xB9:
                self.u[0xc9] = 4
                self.u[0xcc:0xd0] = (DAT_68EC8).to_bytes(4, "little")
            else:
                if not (bit & 6):
                    return
                self.u[0xc9] = 2
                self.u[0xcc:0xd0] = (10).to_bytes(4, "little")
            return
        if status != 4 and status != 0xB:
            if status != 0x2D:
                return
            if int.from_bytes(self.u[0xcc:0xd0], "little") == DAT_68EC8:
                self.u[0xc9] = 0
            return
        if self.hero:
            self.hero_flag = 0
        if s8(self.u[0x96]) == 4 and s8(self.u[0x12]) == 0x0A and \
                self.decide(0x5A):
            self.u[0x14:0x18] = b"\0\0\0\0"


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "unitstatus_golden.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    D = "dump"
    scenarios = [
        # status 5: b = u[0xc9] decide el camino (mascaras 0xb9 y 6).
        ["uinit", "ub 204 0", "uw 204 34", "uw 208 0x11223344",
         "rngreset", "setst 5", D],
        ["uinit", "ub 204 1", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 2", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 3", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 4", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 5", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 6", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 7", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 8", "uw 204 34", "rngreset", "setst 5", D],
        ["uinit", "ub 204 0xff", "uw 204 34", "rngreset", "setst 5", D],
        # status 5 con (s16)u[0xac] != 0 -> return temprano.
        ["uinit", "uh 172 0x1234", "ub 201 7", "rngreset", "setst 5", D],
        # el clear de 0xac ocurre solo si prev != status.
        ["uinit", "uh 172 0x1234", "ub 150 5", "setst 5", D],
        ["uinit", "uh 172 0x1234", "ub 150 2", "setst 2", D],
        # status 4: flag de heroe + decide(0x5a) solo si kind==0xa.
        ["uinit", "ub 18 10", "heroflag 7", "hero 1", "rngreset",
         "setst 4", D],
        ["uinit", "ub 18 10", "heroflag 7", "hero 0", "rngreset",
         "setst 4", D],
        ["uinit", "ub 18 5", "heroflag 7", "hero 1", "rngreset",
         "setst 4", D],
        ["uinit", "ub 18 10", "heroflag 7", "hero 1", "rngreset",
         "setst 4", "setst 4", D],
        # status 0xb: flag de heroe, nunca toca x14 ((s8)st != 4).
        ["uinit", "ub 18 10", "heroflag 7", "hero 1", "rngreset",
         "setst 11", D],
        # status 0x2d: reset de c9 solo con cc == 0x00ffffff.
        ["uinit", "ub 201 9", "uw 204 0x00ffffff", "setst 45", D],
        ["uinit", "ub 201 9", "uw 204 1234", "setst 45", D],
        # truncamiento: status 0x104 guarda (u8)4 en u[0x96] y no toca mas.
        ["uinit", "uh 172 0x1234", "ub 201 3", "uw 204 55", "setst 260",
         D],
        # status sin caso: solo el clear condicional y el store.
        ["uinit", "ub 150 1", "setst 1", D],
        # setBaseWeaponEffect @0x47712: effect != 0x22 solo escribe d4.
        ["uinit", "bwe 5", D],
        ["uinit", "bwe 0x22", D],
        # bwe 0x22 con cc == 0x00ffffff: setUnitStatus(0x2d) resetea c9
        # (que bwe ya habia puesto a 0) y d5 = 0x1e.
        ["uinit", "uw 204 0x00ffffff", "bwe 0x22", D],
        # bwe 0x22 con cc != 0x00ffffff: c9 queda 0, d5 = 0x1e.
        ["uinit", "uw 204 1234", "ub 201 7", "bwe 0x22", D],
        # bwe 0x22 con status previo 4 y kind 0xa: consume decide(0x5a)
        # del rng real (camino 4/0xb NO se toma desde 0x2d, pero el
        # reset de 0xac por prev != status si ocurre).
        ["uinit", "ub 150 4", "ub 18 10", "uh 172 0x1234",
         "heroflag 7", "hero 1", "rngreset", "bwe 0x22", D],
        # setSimpleInfo / endEvenPlayTime / getCashDungeonPlayStruct.
        ["si New_Boar_King_Spawned!", D],
        ["si A", "si B", D],
        ["eeptset 1 4660", "eept", D],
        ["eeptset 0 0", "eept", D],
        ["cashset 305419896", "cashget", D],
        ["cashset 0", "cashget", D],
    ]

    for scenario in scenarios:
        m = Mirror()
        lines = []
        for ln in scenario:
            lines.append(ln)
            m.cmd(ln if isinstance(ln, list) else ln.split())
        r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                           capture_output=True, text=True)
        assert r.returncode == 0, (scenario, r.stderr)
        got = r.stdout.rstrip("\n").split("\n") if r.stdout.strip() else []
        assert got == m.out, (scenario, got[:8], m.out[:8])
        checks += len(m.out)

    print("unitstatus_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
