#!/usr/bin/env python3
"""Espejo golden de getPlusAbilityByBuf @0x58018 (u553). Independiente
del driver C (tests/plusability_golden.c); compara tokens linea a
linea."""

import os
import subprocess
import sys


def s8(v):
    v &= 0xFF
    return v - 0x100 if v > 0x7F else v


class Sim:
    def __init__(self):
        self.reset()
        self.out = []

    def reset(self):
        self.unit = [0, 0]
        self.my = [0] * 0x40
        self.add = [0] * 0x40
        self.hero = 0
        self.chk = 0
        self.val = 9
        self.buf = 0x2C

    def run(self):
        lvl = 1
        if self.hero != 0:
            lvl = s8(self.my[self.buf]) + s8(self.add[self.buf])
            if lvl <= 0:
                return
        if self.buf == 0x35 or self.buf == 0x2C or \
                0 <= (self.buf - 0x2F) <= 3:
            if self.chk == 0:
                return
            self.out.append("VAL %d %d" % (self.buf, lvl))
            return
        if 0 <= (self.buf - 0x51) <= 2:
            hp, hpmax = self.unit
            thr = (hpmax * 0x28 & 0xFFFFFFFF) // 100
            if hp > thr:
                return
            self.out.append("VAL %d %d" % (self.buf, lvl))
            return


CASES = []


def case(name, cmds):
    CASES.append((name, cmds))


case("no_hero_lvl1", ["chk 1", "end"])
case("hero_lvl_sum", ["hero 1", "my 44 2", "add 44 3", "chk 1", "end"])
case("hero_lvl_zero", ["hero 1", "my 44 1", "add 44 -1", "chk 1", "end"])
case("chk_zero", ["chk 0", "end"])
case("hp_gate_pass", ["buf 81", "unit 39 100", "end"])
case("hp_gate_fail", ["buf 81", "unit 41 100", "end"])
case("other_buf", ["buf 0", "chk 1", "end"])
case("buf_53_edge", ["buf 83", "unit 40 0", "end"])
case("neg_lvl_s8", ["hero 1", "my 44 200", "add 44 0", "chk 1", "end"])


def sim_run(cmds):
    sim = Sim()
    for line in cmds:
        t = line.split()
        if t[0] == "unit":
            sim.unit = [int(t[1], 0) & 0xFFFFFFFF, int(t[2], 0) & 0xFFFFFFFF]
        elif t[0] == "hero":
            sim.hero = int(t[1], 0)
        elif t[0] == "my":
            sim.my[int(t[1], 0)] = int(t[2], 0)
        elif t[0] == "add":
            sim.add[int(t[1], 0)] = int(t[2], 0)
        elif t[0] == "chk":
            sim.chk = int(t[1], 0)
        elif t[0] == "val":
            sim.val = int(t[1], 0)
        elif t[0] == "buf":
            sim.buf = int(t[1], 0)
        elif t[0] == "end":
            ret = 0
            lvl = 1
            emit = False
            if sim.hero != 0:
                lvl = s8(sim.my[sim.buf]) + s8(sim.add[sim.buf])
                if lvl <= 0:
                    lvl = None
            if lvl is not None:
                if sim.buf == 0x35 or sim.buf == 0x2C or \
                        0 <= (sim.buf - 0x2F) <= 3:
                    if sim.chk != 0:
                        ret = sim.val
                        emit = True
                elif 0 <= (sim.buf - 0x51) <= 2:
                    hp, hpmax = sim.unit
                    thr = (hpmax * 0x28 & 0xFFFFFFFF) // 100
                    if hp <= thr:
                        ret = sim.val
                        emit = True
            if emit:
                sim.out.append("VAL %d %d" % (sim.buf, lvl))
            sim.out.append("P %d" % ret)
            sim.out.append("END")
            sim.reset()
    return sim.out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    binp = os.path.join(here, "plusability_golden")
    if not os.path.exists(binp):
        src = os.path.join(here, "plusability_golden.c")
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
    print("plusability: %d casos OK" % len(CASES))


if __name__ == "__main__":
    main()
