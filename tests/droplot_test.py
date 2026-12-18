#!/usr/bin/env python3
"""Espejo golden de handleLootDropItem @0x4e9b0 (u555). Independiente
del driver C (tests/droplot_golden.c); compara tokens linea a linea.
Asm: loop 15 records (0x54); dentro si withinRange(x, y, px, py) <=
0x384; getDropItem(rec, 0); ret != 0 -> found=1 y si (u8)combo > 0x7f
-> play(0x1e, 0); retorna found."""

import os
import subprocess
import sys

SLOTS = 15


class Sim:
    def __init__(self):
        self.reset()

    def reset(self):
        self.px = [0] * SLOTS
        self.py = [0] * SLOTS
        self.ret = 0
        self.combo = 0
        self.out = []

    def within(self, x1, y1, x2, y2):
        return (x1 - x2) ** 2 + (y1 - y2) ** 2

    def loot(self, x, y):
        found = 0
        for i in range(SLOTS):
            d = self.within(x, y, self.px[i], self.py[i])
            self.out.append("WR %d %d %d %d %d"
                            % (x, y, self.px[i], self.py[i], d))
            if d > 0x384:
                continue
            self.out.append("GI %d %d" % (i, self.ret))
            if self.ret == 0:
                continue
            found = 1
            if self.combo > 0x7F:
                self.out.append("PLAY 30 0")
        self.out.append("R %d" % found)


CASES = []


def case(name, cmds):
    CASES.append((name, cmds))


case("vacio", ["loot 10 10"])
case("dentro_sin_consumir",
     ["id 3 100", "px 3 12", "py 3 14", "ret 0", "loot 10 10"])
case("dentro_consumido",
     ["id 3 100", "px 3 12", "py 3 14", "ret 1", "loot 10 10"])
case("dentro_consumido_combo",
     ["id 3 100", "px 3 12", "py 3 14", "ret 1", "comb 0x80",
      "loot 10 10"])
case("borde_384",
     ["id 0 7", "px 0 10", "py 0 22", "ret 1", "loot 10 10"])
case("fuera_385",
     ["id 0 7", "px 0 10", "py 0 23", "ret 1", "loot 10 10"])
case("dos_drops_primer_fuera",
     ["id 0 7", "px 0 500", "py 0 0", "id 1 9", "px 1 10", "py 1 10",
      "ret 1", "comb 0xff", "loot 10 10"])
case("negativos",
     ["id 2 5", "px 2 0", "py 2 0", "ret 1", "loot -19 -19"])


def sim_run(cmds):
    sim = Sim()
    for line in cmds:
        t = line.split()
        if t[0] == "px":
            sim.px[int(t[1])] = int(t[2], 0)
        elif t[0] == "py":
            sim.py[int(t[1])] = int(t[2], 0)
        elif t[0] == "ret":
            sim.ret = int(t[1], 0)
        elif t[0] == "comb":
            sim.combo = int(t[1], 0) & 0xFF
        elif t[0] == "loot":
            sim.loot(int(t[1], 0), int(t[2], 0))
    return sim.out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    binp = os.path.join(here, "droplot_golden")
    if not os.path.exists(binp):
        src = os.path.join(here, "droplot_golden.c")
        inc = os.path.join(here, "..", "port", "src")
        cmd = ["gcc", "-Wall", "-Wextra", "-O1", "-o", binp, src,
               os.path.join(here, "droplot_stubs.c"),
               os.path.join(here, "..", "port", "src", "drop.c"),
               "-I", inc, "-lm"]
        subprocess.run(cmd, check=True)
    fails = 0
    for name, cmds in CASES:
        sim = Sim()
        sim.reset()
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
    print("droplot: %d casos OK" % len(CASES))


if __name__ == "__main__":
    main()
