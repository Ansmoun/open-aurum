#!/usr/bin/env python3
"""Golden de zone.c (setGameStatusGamePlaying @0x4a8c4 + updateGamePlaying
modo 0 @0x55718 + teleport @0x2639a + warp-gate @0x26adc).
El espejo se calcula desde el asm (capstone). Compila
tests/zone_golden.c + zone.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/zone_golden_bin"


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def cotp(v):
    return v * 18 + 9


def cpto(v):
    return int(v / 18) if v < 0 else v // 18


class Mirror:
    """Espejo 1:1 del asm: los stores son s8/u8/s16/s32 segun la instruccion."""

    def __init__(self):
        self.cur = 0
        self.next = 0
        self.paso = 0
        self.mode = 0
        self.tick = 0
        self.tmpel = 0
        self.aux = 0
        self.b74b = 0
        self.b74a = 0
        self.b11f05 = 0
        self.b10fb20 = 0
        self.b10fddc = 0
        self.b10fee0 = 0
        self.b106731 = 0
        self.b106738 = 0
        self.b10fdcc = 0
        self.p110a12 = 0
        self.p106739 = 0
        self.budgetalt = 0
        self.w11c3fc = 0
        self.w11c41c = 0
        self.p106734 = 0
        self.p110a34 = 0
        self.pcaseb = 0
        self.p110f03 = 0
        self.p10fdc8 = 0
        self.s10698c = 0
        self.p106744 = 0
        self.p110a1c = 0
        self.p110a1a = 0
        self.p110a18 = 0
        self.p875c = 0
        self.budget = 0
        self.gate = 0
        self.wmap = 0
        self.wpx = 0
        self.wpy = 0
        self.uid = 0
        self.upx = 0
        self.upy = 0
        self.intro = 0
        self.gren0 = 0
        self.gren24 = 0
        self.gflag = 0
        self.cus = 0
        self.ust = 0
        self.uac = 0
        self.rready = 0
        self.rrand = 0
        self.rhave = 0
        self.r49 = 0
        self.r46 = 0
        self.r34 = 0
        self.md = {}
        self.log = []
        self.out = []

    def mds(self, idx, off):
        return s16(self.md.get((idx, off), 0))

    def set_var(self, name, v):
        if name == "cur":
            self.cur = s16(v)
        elif name == "next":
            self.next = s16(v)
        elif name == "paso":
            self.paso = v & 0xFF
        elif name == "mode":
            self.mode = v & 0xFF
        elif name == "tick":
            self.tick = v
        elif name == "tmpel":
            self.tmpel = v & 0xFF
        elif name == "aux":
            self.aux = v & 0xFF
        elif name == "b74b":
            self.b74b = v & 0xFF
        elif name == "b74a":
            self.b74a = v & 0xFF
        elif name == "b11f05":
            self.b11f05 = v & 0xFF
        elif name == "b10fb20":
            self.b10fb20 = v & 0xFF
        elif name == "b10fddc":
            self.b10fddc = v & 0xFF
        elif name == "b10fee0":
            self.b10fee0 = v & 0xFF
        elif name == "b106731":
            self.b106731 = v & 0xFF
        elif name == "b106738":
            self.b106738 = v & 0xFF
        elif name == "b10fdcc":
            self.b10fdcc = v & 0xFF
        elif name == "p110a12":
            self.p110a12 = v & 0xFF
        elif name == "p106739":
            self.p106739 = v & 0xFF
        elif name == "budgetalt":
            self.budgetalt = v & 0xFF
        elif name == "w11c3fc":
            self.w11c3fc = v
        elif name == "w11c41c":
            self.w11c41c = v
        elif name == "p106734":
            self.p106734 = v
        elif name == "p110a34":
            self.p110a34 = v
        elif name == "pcaseb":
            self.pcaseb = v
        elif name == "p110f03":
            self.p110f03 = v
        elif name == "p10fdc8":
            self.p10fdc8 = v
        elif name == "s10698c":
            self.s10698c = s16(v)
        elif name == "p106744":
            self.p106744 = s16(v)
        elif name == "p110a1c":
            self.p110a1c = s16(v)
        elif name == "p110a1a":
            self.p110a1a = s16(v)
        elif name == "p110a18":
            self.p110a18 = s16(v)
        elif name == "p875c":
            self.p875c = s8(v)
        elif name == "budget":
            self.budget = v & 0xFFFFFFFF
        elif name == "gate":
            self.gate = v & 0xFF
        elif name == "wmap":
            self.wmap = s16(v)
        elif name == "wpx":
            self.wpx = s16(v)
        elif name == "wpy":
            self.wpy = s16(v)
        elif name == "uid":
            self.uid = v & 0xFF
        elif name == "upx":
            self.upx = s16(v)
        elif name == "upy":
            self.upy = s16(v)
        elif name == "intro":
            self.intro = v & 0xFF
        elif name == "gr0":
            self.gren0 = v & 0xFF
        elif name == "gr24":
            self.gren24 = v & 0xFF
        elif name == "gflag":
            self.gflag = v & 0xFF
        elif name == "cus":
            self.cus = v & 0xFF
        elif name == "ust":
            self.ust = v & 0xFF
        elif name == "uac":
            self.uac = v & 0xFFFF
        elif name == "rready":
            self.rready = v
        elif name == "rrand":
            self.rrand = v
        elif name == "rhave":
            self.rhave = v
        elif name == "r49":
            self.r49 = v
        elif name == "r46":
            self.r46 = v
        elif name == "r34":
            self.r34 = v

    # ---------- setGameStatusGamePlaying @0x4a8c4 ----------
    def status(self, p):
        m = s8(self.mode)
        r3 = m if (m != 0 and m != 2) else self.aux
        if p == 0xA and self.p10fdc8 == 3:
            p = 1
        if p == 0:
            self.aux = r3 & 0xFF
            self.mode = 0
            self.b74b = 8
            self.paso = 0
            self.log.append("B")
            self.log.append("s")
            self.w11c3fc = -1
            self.log.append("r %d" % 0x42)
            self.b10fb20 = self.rrand & 0xFF
            self.log.append("Y 2")
        elif p == 1:
            self.aux = r3 & 0xFF
            self.mode = 1
            self.b11f05 = 8
            self.b74a = 0
            self.w11c41c = 1
            self.b10fddc = 0
            self.log.append("j")
        elif p == 2:
            self.mode = 2
            self.aux = r3 & 0xFF
            self.log.append("K")
        elif p == 5:
            self.aux = r3 & 0xFF
            self.mode = 5
            self.p110a34 = 0x1E
            self.log.append("v %d %d" % (0xC, 0))
        elif p == 0xA:
            self.mode = 0xA
            self.aux = r3 & 0xFF
        elif p == 0xB:
            self.aux = r3 & 0xFF
            self.mode = 0xB
            self.pcaseb = 0
            self.log.append("J 0 %d" % 0x76FCC)
            self.log.append("J 1 %d" % 0x76FE1)
            self.log.append("v 9 1")
        elif p == 0xC:
            self.aux = r3 & 0xFF
            self.mode = 0xC
            self.b10fdcc = 0
            self.b10fdcc = 0
            self.pcaseb = 0
        else:
            self.mode = p & 0xFF
            self.aux = r3 & 0xFF
            self.log.append("M %d" % p)

    # ---------- updateGamePlaying modo 0 @0x55718 ----------
    def step(self):
        mode = s8(self.mode)
        if mode > 6:
            return
        if mode != 0:
            self.log.append("N %d" % mode)
            return
        idx = (self.paso - 1) & 0xFFFFFFFF  # unsigned idx en el asm
        if idx > 7:
            self.paso = (self.paso + 1) & 0xFF
            return
        if idx == 0:  # paso 1 @0x5576a
            self.log.append("c")
            self.log.append("g")
            if self.rready == 0:
                self.log.append("n")
            elif self.rready == 1:
                self.log.append("d %d" % s8(self.intro))
            self.log.append("f")
            self.log.append("i")
            self.log.append("u 0")
            self.log.append("t %d" % 1)
            self.tick = 0
        elif idx == 1:  # paso 2 @0x557ae
            self.tick = 0
            self.log.append("L %d %d" % (s16(self.next), 1))
        elif idx == 2:  # paso 3 @0x557c8
            self.tick = 0
            self.log.append("T %d" % 1)
        elif idx == 3:  # paso 4 @0x557d8
            self.tick = 0
            self.log.append("P")
        elif idx == 4:  # paso 5 @0x557e4
            self.tick = 0
            self.log.append("O %d" % 1)
            self.log.append("E %d" % 1)
        elif idx == 5:  # paso 6 @0x557fe
            self.tick = 0
            self.log.append("F %d" % 1)
        elif idx == 6:  # paso 7 @0x5580e
            self.log.append("A %d" % 1)
            self.log.append("C %d %d %d %d" % (2, -1, 3, s8(self.uid)))
            self.log.append("U %d" % 1)
            self.cur = s16(self.next)
            cur = s16(self.cur)
            self.set_can_use_skill_map(cur)  # bl 0x4f3e0 @0x55846
            if cur == 0:
                self.log.append("Z")
            if self.mds(cur, 0x16) == 5:
                self.log.append("r 4")
                self.tmpel = (self.rrand + 1) & 0xFF
            self.log.append("p %d %d %d %d" % (2, 4, 0, 0))
            self.log.append("h")
            if self.rhave != 0:
                self.log.append("R")
            self.log.append("q %d" % 1)
            self.log.append("m 1")
            self.log.append("m 0")
            self.log.append("D %d" % (cur * 0x31))
            self.s10698c = s16(-1)
            self.b10fee0 = 0xFF
            self.log.append("6")
            self.b106731 = 0xFF
            self.w11c41c = 1
            self.b10fddc = 0
            self.reset_grenade()  # bl 0x4b9d8 @0x558ea
            self.log.append("S")
            self.log.append("W")
        elif idx == 7:  # paso 8 @0x559cc
            self.paso = 8
            self.log.append("x")
            self.status(1)
            self.log.append("9")
            if self.r49 != 0:
                self.log.append("a 1 %d" % 0x15)
            self.log.append("b")
            r4 = s8(self.intro)
            if r4 == 1:
                self.log.append("b")
                self.intro = 2
                self.log.append("y 2")
                self.status(1)
                self.log.append("e %d" % 0x708)
                self.budget = 0xE1 << 6
                if self.budgetalt != 0:
                    self.budget = 0x4650
                self.log.append("p %d %d %d %d" % (2, 0x1A, 0, 0))
            if s16(self.p106744) == 1:
                self.p106744 = 2
                self.log.append("e %d" % 0x4B0)
                self.log.append("p %d %d %d %d" % (2, 0x1C, 0, 0))
            if s16(self.p106744) == 2:
                cur = s16(self.cur)
                if self.mds(cur, 0x16) == 5:
                    if s16(self.p110a1c) == cur:
                        if self.p110a12 == 0:
                            self.log.append("4 %d %d" % (self.mds(cur, 6), 1))
                            r4v = self.r46
                            self.log.append("X %d %d %d" % (
                                s16(self.p110a1a), s16(self.p110a18), s8(r4v)))
                            self.log.append("o %d %d %d %d" % (
                                s16(self.p110a1a), s16(self.p110a18),
                                s8(r4v) & 0xFF, 1))
                            self.log.append("5 %d %d" % (r4v, 0xA))
            if self.p106739 != 0:
                if self.b106738 == 0:
                    self.log.append("3")
                    if self.r34 != 0:
                        if self.p106734 - self.p110f03 > 0xC8:
                            self.log.append("7 %d" % s8(self.p875c))
                            self.log.append("8")
                            self.log.append("v %d %d" % (0x1B, self.b106738))
                            self.log.append("w %d %d" % (0, 0xAAAAAA))
                            self.p106734 = self.p110f03
            self.b106738 = 0
        self.paso = (self.paso + 1) & 0xFF

    # ---------- resetGrenade @0x4b9d8 ----------
    def reset_grenade(self):
        self.gren0 = 0
        self.gren24 = 0
        if self.ust != 0:  # setUnitStatus(u,0): prev != 0 -> u16@0xac = 0
            self.uac = 0
        self.ust = 0
        self.gflag = 0

    # ---------- setCanUseSkillMap @0x4f3e0 ----------
    def set_can_use_skill_map(self, map_id):
        v = 1
        if (map_id not in (0x5c, 0x2b, 0x44, 0x18, 0x6e) and
                (map_id < 0x6e or ((map_id - 0xdd) & 0xFFFFFFFF) > 6)):
            if (s16(self.md.get((map_id, 2), 0)) < 0 and
                    s16(self.md.get((map_id, 4), 0)) < 0 and
                    s16(self.md.get((map_id, 6), 0)) < 0):
                v = 0
        self.cus = v

    # ---------- teleport @0x2639a ----------
    def tele(self, map_id, tx, ty):
        self.next = s16(map_id)
        uid = self.uid
        otx = cpto(self.upx)
        oty = cpto(self.upy)
        self.log.append("V %d %d %d" % (otx, oty, uid))
        self.upx = s16(cotp(tx))
        self.upy = s16(cotp(ty))
        if s16(self.cur) == s16(self.next):
            dtx = cpto(self.upx)
            dty = cpto(self.upy)
            self.log.append("o %d %d %d %d" % (dtx, dty, uid, 0))
            r0 = 1
        else:
            r0 = 0
        self.status(r0)

    # ---------- warp-gate @0x26adc ----------
    def warp(self):
        if self.gate == 0:
            return
        self.next = s16(self.wmap)
        self.upx = s16(self.wpx)
        self.upy = s16(self.wpy)
        self.gate = 0
        self.log.append("y 2")
        self.status(0)

    def dump(self):
        self.out.append("S %d %d %d %d %d %d" % (
            s16(self.cur), s16(self.next), self.paso, self.mode, self.tick,
            self.tmpel))
        self.out.append("X %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
                        "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
                        "%d %d %d" % (
            self.aux, self.b74b, self.b74a, self.b11f05, self.b10fb20,
            self.b10fddc, self.b10fee0, self.b106731, self.b106738,
            self.b10fdcc, self.p110a12, self.p106739, self.budgetalt,
            self.w11c3fc, self.w11c41c, self.p106734, self.p110a34,
            self.pcaseb, self.p110f03, self.p10fdc8, self.s10698c,
            self.p106744, self.p110a1c, self.p110a1a, self.p110a18,
            self.p875c, self.budget & 0xFFFFFFFF, self.budgetalt, self.gate,
            s16(self.wmap), s16(self.wpx), s16(self.wpy), self.uid,
            s16(self.upx), s16(self.upy), self.intro))
        self.out.append("R %d %d %d %d %d %d" % (
            self.gren0, self.gren24, self.gflag, self.cus, self.ust,
            self.uac))
        self.out.extend(self.log)
        self.log = []


def run_case(name, script, mirror, checks):
    inp = "\n".join(script) + "\ndump\n"
    r = subprocess.run([BIN], input=inp, capture_output=True, text=True,
                       timeout=60)
    if r.returncode != 0:
        print("%s: el binario falla (rc=%d): %s" % (name, r.returncode,
                                                    r.stderr.strip()))
        return False
    if r.stderr.strip():
        print("%s: stderr inesperado: %s" % (name, r.stderr.strip()))
        return False
    m = mirror
    for line in script:
        t = line.split()
        c = t[0]
        if c == "md":
            m.md[(int(t[1], 0), int(t[2], 0))] = s16(int(t[3], 0))
        elif c == "status":
            m.status(int(t[1], 0))
        elif c == "tele":
            m.tele(int(t[1], 0), int(t[2], 0), int(t[3], 0))
        elif c == "warp":
            m.warp()
        elif c == "step":
            for _ in range(int(t[1], 0) if len(t) > 1 else 1):
                m.step()
        elif c == "cotp":
            m.out.append("O %d" % cotp(int(t[1], 0)))
        elif c == "cpto":
            m.out.append("O %d" % cpto(int(t[1], 0)))
        elif c == "rg":
            m.reset_grenade()
        elif c == "scus":
            m.set_can_use_skill_map(int(t[1], 0))
        else:
            m.set_var(t[0], int(t[1], 0) if len(t) > 1 else 0)
    m.dump()
    want = [l for l in m.out]
    m.out = []
    got = r.stdout.splitlines()
    if got != want:
        print("%s: DIFF" % name)
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: C=%s  PY=%s" % (i, g, w))
        return False
    checks[0] += 1
    return True


def build():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I", SRC,
                         os.path.join(TESTS, "zone_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return False
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return False
    return True


def main():
    if not build():
        return 1
    checks = [0]

    # S1: cOtP/cPtO (0x60d04/0x60d10).
    if not run_case("conv", ["cotp 0", "cotp 7", "cotp -3", "cpto 9",
                             "cpto 37", "cpto -9", "cpto 0"],
                    Mirror(), checks):
        return 1

    # S2: setGameStatusGamePlaying casos 0/1/2/default (0x4a8c4).
    if not run_case("status", ["mode 1", "aux 5", "status 0", "status 1",
                               "status 2", "mode 0", "status 1", "status 7",
                               "p10fdc8 3", "status 10"],
                    Mirror(), checks):
        return 1

    # S3: maquina de recarga completa paso 1..9 (0x55718).
    if not run_case("load", ["cur 4", "next 7", "paso 0", "rready 1",
                             "rhave 1", "step 10"],
                    Mirror(), checks):
        return 1

    # S4: rama getGameReadyStatus==0 y ==1 (0x55772..0x5578a).
    if not run_case("ready0", ["paso 1", "rready 0", "step", "step"],
                    Mirror(), checks):
        return 1
    if not run_case("ready2", ["paso 1", "rready 2", "step"], Mirror(), checks):
        return 1

    # S5: paso 7 con elemento 5 (tmpElement = getRandom(4)+1) y paso 8 con
    # r4==1 (budget + putEvent 0x1a) y bloque de spawn (0x55a66).
    if not run_case("paso78", ["next 9", "paso 7", "md 9 0x16 5", "rrand 3",
                               "rhave 0", "intro 1", "r49 1",
                               "p106744 1", "p110a1c 9", "p110a12 0",
                               "p110a1a 100", "p110a18 200", "md 9 6 44",
                               "r46 77", "step 2"],
                    Mirror(), checks):
        return 1

    # S6: bloque final del paso 8 (0x55ae4): gates + diferencia 0xc8 + copia.
    if not run_case("final", ["paso 8", "p106739 1", "b106738 0", "r34 1",
                              "p110f03 5", "p106734 300", "p875c -2",
                              "step"],
                    Mirror(), checks):
        return 1
    if not run_case("final_no", ["paso 8", "p106739 1", "b106738 1", "r34 1",
                                 "p110f03 5", "p106734 300", "step"],
                    Mirror(), checks):
        return 1
    if not run_case("final_diff", ["paso 8", "p106739 1", "b106738 0", "r34 1",
                                   "p110f03 5", "p106734 200", "step"],
                    Mirror(), checks):
        return 1

    # S7: teleport mismo mapa (dropUnit + status 1) y otro mapa (status 0).
    if not run_case("tele_same", ["cur 4", "next 4", "uid 6", "upx 37",
                                  "upy 55", "tele 4 7 17"],
                    Mirror(), checks):
        return 1
    if not run_case("tele_diff", ["cur 4", "next 4", "uid 6", "upx 37",
                                  "upy 55", "tele 8 2 3"],
                    Mirror(), checks):
        return 1

    # S8: warp-gate con gate 0 (no hace nada) y gate != 0.
    if not run_case("warp0", ["gate 0", "wmap 3", "wpx 40", "wpy 60", "warp"],
                    Mirror(), checks):
        return 1
    if not run_case("warp1", ["gate 1", "wmap 3", "wpx 40", "wpy 60", "warp"],
                    Mirror(), checks):
        return 1

    # S9: cola del loader con paso fuera de rango (u8, wrap en 0xff).
    if not run_case("cola", ["paso 250", "step 10"], Mirror(), checks):
        return 1

    # S10: modos 1..6 (hook on_mode) y > 6 (retorno directo).
    if not run_case("modos", ["mode 1", "step", "mode 3", "step", "mode 7",
                              "step", "mode 255", "step"],
                    Mirror(), checks):
        return 1

    # S11: resetGrenade @0x4b9d8 (A[0], A[0x24], setUnitStatus(0), flag).
    if not run_case("gren", ["gr0 7", "gr24 9", "gflag 1", "ust 3",
                             "uac 43981", "rg"], Mirror(), checks):
        return 1
    if not run_case("gren_prev0", ["gflag 1", "uac 22136", "ust 0", "rg"],
                    Mirror(), checks):
        return 1

    # S12: setCanUseSkillMap @0x4f3e0: excepciones directas, rango 0xdd..0xe3
    # y record MAP_DATA (3 shorts negativos -> 0; parcial -> 1).
    if not run_case("scus_exc", ["scus 0x5c", "scus 0x2b", "scus 0x44",
                                 "scus 0x18", "scus 0x6e", "scus 0xdd",
                                 "scus 0xe3"], Mirror(), checks):
        return 1
    if not run_case("scus_rec0", ["md 3 2 -1", "md 3 4 -2", "md 3 6 -3",
                                  "scus 3", "scus 0x6f", "scus 0xe4"],
                    Mirror(), checks):
        return 1
    if not run_case("scus_rec1", ["md 4 2 -1", "md 4 4 5", "md 4 6 -1",
                                  "scus 4"], Mirror(), checks):
        return 1

    print("zone_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
