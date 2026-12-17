#!/usr/bin/env python3
"""Espejo golden de writeDataBuff @0x577bc + readDataBuff @0x577d4
(u552). Independiente del driver C (tests/databuff_golden.c); compara
tokens linea a linea."""

import os
import subprocess
import sys


class Sim:
    def __init__(self):
        self.rec = bytearray(16)
        self.rb = []
        self.ri = []
        self.out = []

    def run_write(self):
        self.out.append("WB %d" % self.rec[0])
        for off in (4, 8):
            v = int.from_bytes(self.rec[off:off + 4], "little", signed=True)
            self.out.append("WI %d" % v)

    def run_read(self):
        self.rec[0] = (self.rb.pop(0) if self.rb else 0) & 0xFF
        for off in (4, 8):
            v = self.ri.pop(0) if self.ri else 0
            self.rec[off:off + 4] = (v & 0xFFFFFFFF).to_bytes(4, "little")


CASES = []


def case(name, cmds):
    CASES.append((name, cmds))


case("write_basic", ["rec 1 300 -7", "w"])
case("write_zero", ["rec 0 0 0", "w"])
case("read_colas", ["rb 1 7", "ri 2 -99 1234", "r"])
case("read_vacios", ["r"])
case("read_bool_wrap", ["rb 1 256", "ri 1 -1", "r"])
case("write_neg", ["rec 255 -2147483648 2147483647", "w"])


def sim_run(cmds):
    sim = Sim()
    for line in cmds:
        t = line.split()
        if t[0] == "rec":
            sim.rec[0] = int(t[1], 0) & 0xFF
            for i, off in enumerate((4, 8)):
                sim.rec[off:off + 4] = (int(t[2 + i], 0) & 0xFFFFFFFF
                                        ).to_bytes(4, "little")
        elif t[0] == "rb":
            sim.rb = [int(x, 0) for x in t[2:2 + int(t[1], 0)]]
        elif t[0] == "ri":
            sim.ri = [int(x, 0) for x in t[2:2 + int(t[1], 0)]]
        elif t[0] == "w":
            sim.run_write()
            sim.out.append("R %d %d %d" % (
                sim.rec[0],
                int.from_bytes(sim.rec[4:8], "little", signed=True),
                int.from_bytes(sim.rec[8:12], "little", signed=True)))
            sim.out.append("END")
            sim.rec = bytearray(16)
        elif t[0] == "r":
            sim.run_read()
            sim.out.append("R %d %d %d" % (
                sim.rec[0],
                int.from_bytes(sim.rec[4:8], "little", signed=True),
                int.from_bytes(sim.rec[8:12], "little", signed=True)))
            sim.out.append("END")
            sim.rec = bytearray(16)
            sim.rb = []
            sim.ri = []
    return sim.out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    binp = os.path.join(here, "databuff_golden")
    if not os.path.exists(binp):
        src = os.path.join(here, "databuff_golden.c")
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
    print("databuff: %d casos OK" % len(CASES))


if __name__ == "__main__":
    main()
