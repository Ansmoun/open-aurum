#!/usr/bin/env python3
"""Espejo golden de createSkillScreenEffect @0x56ad8 + createSkillEffect
@0x56b5c (u550). Independiente del driver C (tests/skillexec_golden.c);
compara tokens linea a linea."""

import os
import subprocess
import sys

NSKILL = 10
DEFSF = [-1] * 15          # start_frame: bmi = return
DEFNEG = [-1] * 0x28       # frame_data: bmi = return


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
        self.unit = bytearray(0x100)
        self.sd = [0] * 3
        self.sf = list(DEFSF)
        self.cg = [0] * 15
        self.cs = [0] * 8
        self.al = [0] * 15
        self.tt = [0] * 15
        self.fd = list(DEFNEG) + [-1] * (NSKILL * 0x28 - len(DEFNEG))
        self.td = [0] * (NSKILL * 0x28)
        self.mv = [0] * (NSKILL * 0x28)
        self.ht = [0] * (NSKILL * 0x12)
        self.vw = [0] * (NSKILL * 0x28)
        self.tft = [0] * 256
        self.skip = [0] * 32
        self.frame = 4
        self.fx_mode = 0
        self.fx_counter = 0

    def u32(self, off):
        return int.from_bytes(self.unit[off:off + 4], "little", signed=True)

    def set_u32(self, off, v):
        self.unit[off:off + 4] = (v & 0xFFFFFFFF).to_bytes(4, "little")

    def screen_effect(self):
        u = self.unit
        skill = self.u32(4)
        fila = 3
        for i in range(3):
            if s8(self.sd[i]) == skill:
                fila = i
                break
        if fila == 3:
            return
        col = 5
        for i in range(5):
            b = s8(self.sf[fila * 5 + i])
            if b < 0:
                return
            if b == self.frame:
                col = i
                break
        if col == 5:
            return
        idx = fila * 5 + col
        color = self.cs[s8(self.cg[idx])]
        alpha = s16(self.al[idx])
        total = s8(self.tt[idx])
        self.out.append("SCR 0 0 %d %d %d" % (color, alpha, total))

    def skip_make_effect(self, sid, frame):
        ret = 0
        for i in range(4):
            e = self.skip[i * 4:i * 4 + 4]
            if sid != e[0]:
                continue
            if frame == e[3]:
                ret = 0
                continue
            ret = int((frame - e[2]) != 0)
        return ret

    def skill_effect(self):
        u = self.unit
        r7 = u[0x30]
        self.screen_effect()
        skill = self.u32(4)
        if skill == 3 or skill == 0x14:
            r7 = 0
        for i in range(0x28):
            f = s8(self.fd[skill * 0x28 + i])
            if f < 0:
                return
            if f != self.frame:
                continue
            typ = s16(self.td[skill * 0x28 + i])
            if s8(u[0xD]) > 0 and self.skip_make_effect(skill, typ) != 0:
                continue
            if typ == 0x7B and (u[0xC] & 1) != 0:
                continue
            if typ == 0x7C and (u[0xC] & 1) == 0:
                continue
            total = s8(self.mv[skill * 0x28 + i])
            if total <= 1:
                total = s16(self.ht[skill * 0x12]) - f
            else:
                total = self.tft[typ]
            view = self.vw[skill * 0x28 + i] & 0xFF
            h = -1 if self.fx_mode else self.fx_counter
            if not self.fx_mode:
                self.fx_counter += 1
            self.out.append("FX %d %d %d %d %d %d %d" % (
                self.u32(0x20), self.u32(0x24), view, s8(u[0xC]), typ,
                total, h))
            if h < 0:
                return
            if (self.mv[skill * 0x28 + i] & 1) == 0:
                off = (s8(r7) + 0xC) * 4
                self.set_u32(off + 4, h)
            else:
                continue
            if s8(r7) == 9:
                r7 = 0
            else:
                r7 = (r7 + 1) & 0xFF
            u[0x30] = r7 & 0xFF


def scr(sd, fila0=None, fila1=None, fila2=None, cg=None, al=None, tt=None):
    sf = (fila0 or []) + (fila1 or []) + (fila2 or [])
    sf += [-1] * (15 - len(sf))
    cg = (cg or []) + [0] * (15 - len(cg or []))
    al = (al or []) + [0] * (15 - len(al or []))
    tt = (tt or []) + [0] * (15 - len(tt or []))
    v = list(sd) + sf + cg + al + tt
    return "scr " + " ".join(str(x) for x in v)


def eff(skill, fd=None, td=None, mv=None, ht=None, vw=None):
    fd = (fd or []) + list(DEFNEG)[len(fd or []):]
    td = (td or []) + [0] * (0x28 - len(td or []))
    mv = (mv or []) + [0] * (0x28 - len(mv or []))
    ht = (ht or []) + [0] * (0x12 - len(ht or []))
    vw = (vw or []) + [0] * (0x28 - len(vw or []))
    v = [skill] + fd + td + mv + ht + vw
    return "eff " + " ".join(str(x) for x in v)


CASES = []


def case(name, cmds):
    CASES.append((name, cmds))


c = scr([7, 8, 15], fila0=[4, -1, -1, -1, -1],
                 cg=[2, 0, 1, 0, 2, 0, 1, 2, 0, 1, 0, 1, 2, 0, 1],
                 al=[-10] + [0] * 14, tt=[9] + [0] * 14)
case("scr_match", ["u 0 0 0 0 100 200", c, eff(0, fd=[4], td=[0x30],
                                                 mv=[0], ht=[0x64],
                                                 vw=[5]), "end"])

c = scr([7, 8, 15], fila0=[4, -1, 6], cg=[1])
case("scr_bmi_return", ["u 0 3 1 0 100 200", c,
                        eff(0, fd=[6], td=[0x40], mv=[0], ht=[0x50],
                            vw=[3]), "end"])

c = scr([7, 8, 15], fila0=[4], cg=[3], al=[-7], tt=[5])
case("scr_no_skill", ["u 9 2 0 0 100 200", c, eff(9, fd=[-1]), "end"])

c = scr([7, 8, 15], fila0=[4], cg=[3], al=[-7], tt=[5])
case("eff_reset_r7_skill3", ["u 3 7 1 0 100 200", c,
                             eff(3, fd=[4], td=[30], mv=[0], ht=[99],
                                 vw=[5]), "end"])

c = scr([7, 8, 15], fila0=[4], cg=[3], al=[-7], tt=[5])
case("eff_mirror_7b7c_bit1", ["u 0 2 1 0 300 400", c,
                              eff(0, fd=[4, 4], td=[0x7B, 0x7C], mv=[0, 0],
                                  ht=[40], vw=[1, 2]), "end"])

case("eff_mirror_7b7c_bit0", ["u 0 2 0 0 300 400", c,
                              eff(0, fd=[4, 4], td=[0x7B, 0x7C], mv=[0, 0],
                                  ht=[40], vw=[1, 2]), "end"])

case("eff_skipmake_and_neghandle", ["u 0 1 0 5 300 400", c,
                                    eff(0, fd=[4], td=[90], mv=[0],
                                        ht=[0x21]),
                                    "skip 0 0 90 34", "fx 1", "end"])

case("eff_moving_odd_and_wrap", ["u 0 9 0 0 300 400", c,
                                 eff(0, fd=[4], td=[55], mv=[3], ht=[0]),
                                 "tft 55 21", "end"])


def sim_run(cmds):
    sim = Sim()
    for line in cmds:
        t = line.split()
        if t[0] == "u":
            sim.set_u32(4, int(t[1], 0))
            sim.unit[0x30] = int(t[2], 0) & 0xFF
            sim.unit[0xC] = int(t[3], 0) & 0xFF
            sim.unit[0xD] = int(t[4], 0) & 0xFF
            sim.set_u32(0x20, int(t[5], 0))
            sim.set_u32(0x24, int(t[6], 0))
        elif t[0] == "scr":
            v = [int(x, 0) for x in t[1:]]
            sim.sd = v[0:3]
            sim.sf = v[3:18]
            sim.cg = v[18:33]
            sim.al = v[33:48]
            sim.tt = v[48:63]
        elif t[0] == "eff":
            k = int(t[1], 0)
            v = [int(x, 0) for x in t[2:]]
            sim.fd[k * 0x28:k * 0x28 + 0x28] = v[0:0x28]
            sim.td[k * 0x28:k * 0x28 + 0x28] = v[0x28:0x50]
            sim.mv[k * 0x28:k * 0x28 + 0x28] = v[0x50:0x78]
            sim.ht[k * 0x12:k * 0x12 + 0x12] = v[0x78:0x8A]
            sim.vw[k * 0x28:k * 0x28 + 0x28] = v[0x8A:0xB2]
        elif t[0] == "f":
            sim.frame = int(t[1], 0)
        elif t[0] == "skip":
            i = int(t[1], 0)
            sim.skip[i * 4] = int(t[2], 0)
            sim.skip[i * 4 + 2] = int(t[3], 0)
            sim.skip[i * 4 + 3] = int(t[4], 0)
        elif t[0] == "tft":
            sim.tft[int(t[1], 0)] = int(t[2], 0)
        elif t[0] == "fx":
            sim.fx_mode = int(t[1], 0)
        elif t[0] == "end":
            sim.skill_effect()
            sim.out.append("R30 %d" % sim.unit[0x30])
            hs = [int.from_bytes(sim.unit[0x34 + i * 4:0x38 + i * 4],
                                 "little", signed=True) for i in range(10)]
            sim.out.append("RH " + " ".join(str(h) for h in hs))
            sim.out.append("END")
            sim.reset()
    return sim.out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    binp = os.path.join(here, "skillexec_golden")
    if not os.path.exists(binp):
        src = os.path.join(here, "skillexec_golden.c")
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
    print("skillexec: %d casos OK" % len(CASES))


if __name__ == "__main__":
    main()
