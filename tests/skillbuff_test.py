#!/usr/bin/env python3
"""Espejo golden de setSkillAffectedBuff @0x57838 (u551). Independiente
del driver C (tests/skillbuff_golden.c); compara tokens linea a linea."""

import os
import subprocess
import sys


def s8(v):
    v &= 0xFF
    return v - 0x100 if v > 0x7F else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v > 0x7FFF else v


class Sim:
    def __init__(self):
        self.reset()
        self.out = []

    def reset(self):
        self.target = bytearray(0x200)
        self.my = [0] * 0x40
        self.add = [0] * 0x40
        self.tft = [0] * 256
        self.skill = 0x39
        self.idx = -1
        self.hero = 0
        self.tot = 5

    def s16t(self, off):
        return s16(int.from_bytes(self.target[off:off + 2], "little"))

    def run(self):
        if self.idx < 0:
            return
        lvl = 1
        if self.hero != 0:
            lvl = s8(self.my[self.skill]) + s8(self.add[self.skill])
        self.out.append("TTC %d %d" % (self.skill, lvl))
        total = self.tot
        off = self.idx * 0xC
        self.target[off + 0x1A8] = 1
        self.target[off + 0x1AC:off + 0x1B0] = (-1 & 0xFFFFFFFF).to_bytes(
            4, "little")
        self.target[off + 0x1B0:off + 0x1B4] = (total & 0xFFFFFFFF).to_bytes(
            4, "little")
        if self.skill != 0x37 and self.skill != 0x38:
            return
        x = self.s16t(0x92)
        y = self.s16t(0x94)
        d = s8(self.target[0x97])
        self.out.append("FX %d %d 1 %d 180 %d" % (x, y, d, self.tft[0xB4]))
        t2 = 0xB5 if self.skill == 0x37 else 0xB6
        self.out.append("FX %d %d 1 %d %d %d" % (x, y, d, t2,
                                                 self.tft[t2]))


CASES = []


def case(name, cmds):
    CASES.append((name, cmds))


case("idx_neg", ["idx -1", "end"])
case("no_hero", ["idx 2", "tot 5", "end"])
case("hero_lvl", ["idx 0", "hero 1", "my 7 3", "add 7 2", "skill 7",
                  "tot 9", "end"])
case("quirk_37", ["idx 1", "skill 55", "tgt 100 200 3", "tft 180 12",
                  "tft 181 15", "end"])
case("quirk_38", ["idx 1", "skill 56", "tgt -50 300 254", "tft 180 7",
                  "tft 182 21", "end"])
case("no_visual", ["idx 3", "skill 57", "end"])
case("neg_lvl_wraps", ["idx 0", "hero 1", "my 57 130", "add 57 -3",
                       "tot -2", "end"])


def sim_run(cmds):
    sim = Sim()
    for line in cmds:
        t = line.split()
        if t[0] == "tgt":
            sim.target[0x92:0x94] = (int(t[1], 0) & 0xFFFF).to_bytes(
                2, "little")
            sim.target[0x94:0x96] = (int(t[2], 0) & 0xFFFF).to_bytes(
                2, "little")
            sim.target[0x97] = int(t[3], 0) & 0xFF
        elif t[0] == "skill":
            sim.skill = int(t[1], 0)
        elif t[0] == "idx":
            sim.idx = int(t[1], 0)
        elif t[0] == "hero":
            sim.hero = int(t[1], 0)
        elif t[0] == "my":
            sim.my[int(t[1], 0)] = int(t[2], 0)
        elif t[0] == "add":
            sim.add[int(t[1], 0)] = int(t[2], 0)
        elif t[0] == "tot":
            sim.tot = int(t[1], 0)
        elif t[0] == "tft":
            sim.tft[int(t[1], 0)] = int(t[2], 0)
        elif t[0] == "end":
            sim.run()
            if sim.idx >= 0:
                off = sim.idx * 0xC
                act = sim.target[off + 0x1A8]
                timer = int.from_bytes(sim.target[off + 0x1AC:
                                                  off + 0x1B0], "little",
                                       signed=True)
                total = int.from_bytes(sim.target[off + 0x1B0:
                                                  off + 0x1B4], "little",
                                       signed=True)
                sim.out.append("B %d %d %d %d" % (sim.idx, act, timer,
                                                  total))
            sim.out.append("END")
            sim.reset()
    return sim.out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    binp = os.path.join(here, "skillbuff_golden")
    if not os.path.exists(binp):
        src = os.path.join(here, "skillbuff_golden.c")
        inc = os.path.join(here, "..", "port", "src")
        deps = ["combat", "skill", "move", "event", "unitpool", "paperdoll",
                "unitstat", "atlas", "raster", "datfile", "blade",
                "unitstatus", "rng", "item", "question", "effectstate"]
        cmd = ["gcc", "-Wall", "-Wextra", "-O1", "-o", binp, src]
        cmd += [os.path.join(here, "..", "port", "src", d + ".c")
                for d in deps]
        cmd += ["-I", inc, "-lm"]
        subprocess.run(cmd, check=True)
    fails = 0
    for name, cmds in CASES:
        inp = "\n".join(cmds) + "\n"
        got = subprocess.run([binp], input=inp, capture_output=True,
                             text=True).stdout.splitlines()
        want = sim_run(cmds)
        if got != want:
            fails += 1
            print("FALLO %s" % name)
            for i in range(max(len(got), len(want))):
                g = got[i] if i < len(got) else "<falta>"
                w = want[i] if i < len(want) else "<falta>"
                if g != w:
                    print("  C   %s" % g)
                    print("  PY  %s" % w)
        else:
            print("OK %s (%d tokens)" % (name, len(got)))
    if fails:
        sys.exit(1)
    print("skillbuff: %d casos OK" % len(CASES))


if __name__ == "__main__":
    main()
