#!/usr/bin/env python3
"""Golden del cluster granada + arma actual (u-BM5.82, contract_combate
§14). El espejo se calcula desde el asm (capstone): updateGrenade
0x525ec (2 records de 0x24) y getCurrentWeaponType 0x5b338. Compila
tests/grenadewtype_golden.c + combat.c + skill.c + deps."""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/grenadewtype_golden_bin"


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def u32(v):
    return v & 0xFFFFFFFF


class Mirror:
    """Semantica del asm 0x525ec y 0x5b338 (trazado capstone fresco)."""

    def __init__(self):
        self.gren = bytearray(0x48)
        self.units = [bytearray(0x1E0) for _ in range(4)]
        self.table2 = [None] * 8
        self.count2 = 0
        self.t18 = [0, 0]
        self.t1c = [0, 0]
        self.dirs = [0] * 16
        self.tmp = [0, 0]
        self.lbc = 0
        self.out = []
        self.equip = {}
        self.items = {}
        self.cur = 0
        self.hero = 0
        self.style = {}

    def cmd(self, t):
        c = t[0]
        if c == "gr":
            i = int(t[1]) * 0x24
            for off, v in zip((0, 1, 2, 3, 4, 5), t[2:8]):
                self.gren[i + off] = int(v, 0) & 0xFF
            for off, v in zip((6, 8, 0xA, 0xC, 0xE, 0x10), t[8:14]):
                self.gren[i + off:i + off + 2] = (
                    s16(int(v, 0)).to_bytes(2, "little", signed=True))
        elif c == "unit":
            u = int(t[1])
            self.units[u][0x92:0x94] = s16(int(t[2], 0)).to_bytes(
                2, "little", signed=True)
            self.units[u][0x94:0x96] = s16(int(t[3], 0)).to_bytes(
                2, "little", signed=True)
            self.units[u][0x96] = int(t[4]) & 0xFF
        elif c == "ut2":
            self.table2[int(t[1], 0)] = int(t[2], 0)
        elif c == "count2":
            self.count2 = int(t[1])
        elif c == "tgt18":
            self.t18[int(t[1])] = int(t[2]) + 1
        elif c == "tgt1c":
            self.t1c[int(t[1])] = int(t[2]) + 1
        elif c == "dy":
            self.dirs[int(t[1])] = s8(int(t[2], 0))
        elif c == "eq":
            self.equip[int(t[1], 0)] = s16(int(t[2], 0))
        elif c == "it":
            self.items[int(t[1], 0)] = int(t[2], 0)
        elif c == "cur":
            self.cur = int(t[1], 0)
        elif c == "hero":
            self.hero = int(t[1])
        elif c == "st":
            self.style[int(t[1], 0)] = int(t[2], 0)
        elif c == "call":
            if t[1] == "g":
                self.grenade()
            elif t[1] == "w":
                self.out.append("WT %d" % self.wtype())
        elif c == "dump":
            self.dump()
        elif c == "tmp":
            self.out.append("TX %d" % self.tmp[0])
            self.out.append("TY %d" % self.tmp[1])
        elif c == "lbc":
            self.out.append("LBC %d" % self.lbc)

    @staticmethod
    def within_range(x1, y1, x2, y2):
        return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)

    @staticmethod
    def close_pt(px, py, w, h, ux, uy):
        if px <= ux <= px + w and py <= uy:
            v = (s32(py + h) >> 31) - (s32(uy) >> 31)
            if uy <= s32(u32(py + h)):
                v += 1
            return v & 0xFF
        return 0

    @staticmethod
    def get_dir(x1, y1, x2, y2):
        dy = y2 - y1
        if x2 == x1:
            return 4 if dy < 0 else 0
        if x2 - x1 < 1:
            if dy < 1:
                return 3 - (1 if dy == 0 else 0)
            return 1
        if dy < 1:
            return 6 - (1 if dy != 0 else 0)
        return 7

    def rec(self, i):
        return self.gren[i * 0x24:(i + 1) * 0x24]

    def dump(self):
        for i in range(2):
            r = self.rec(i)
            self.out.append(
                "REC %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d"
                % (i, r[0], r[1], r[2], r[3], s8(r[4]), s8(r[5]),
                   s16(int.from_bytes(r[6:8], "little")),
                   s16(int.from_bytes(r[8:10], "little")),
                   s16(int.from_bytes(r[10:12], "little")),
                   s16(int.from_bytes(r[12:14], "little")),
                   s16(int.from_bytes(r[14:16], "little")),
                   s16(int.from_bytes(r[16:18], "little")),
                   s16(int.from_bytes(r[18:20], "little")),
                   s16(int.from_bytes(r[20:22], "little"))))
            self.out.append("TGT %d %d %d" % (i, self.t18[i],
                                              self.t1c[i]))

    def grenade(self):
        for i in range(2):
            o = i * 0x24
            r = self.gren[o:o + 0x24]
            if r[0] == 0:
                continue
            self.gren[o + 0x12:o + 0x14] = r[0xE:0x10]
            self.gren[o + 0x14:o + 0x16] = r[0x10:0x12]
            self.gren[o + 0xE:o + 0x10] = r[6:8]
            self.gren[o + 0x10:o + 0x12] = r[8:10]
            x = s16(int.from_bytes(r[6:8], "little"))
            y = s16(int.from_bytes(r[8:10], "little"))
            hit = 0
            for k in range(self.count2):
                if hit:
                    break
                u = self.units[self.table2[k]]
                if s8(u[0x96]) == 4:
                    continue
                d = self.within_range(
                    x, y, s16(int.from_bytes(u[0x92:0x94], "little")),
                    s16(int.from_bytes(u[0x94:0x96], "little")) - 0x14)
                if d <= 0x270:
                    hit = 1
            tgt = self.t1c[i]
            if not hit:
                if tgt:
                    u = self.units[tgt - 1]
                    if s8(u[0x96]) == 4:
                        self.t1c[i] = 0
                    elif self.within_range(
                            x, y,
                            s16(int.from_bytes(u[0x92:0x94], "little")),
                            s16(int.from_bytes(u[0x94:0x96],
                                               "little")) - 0x14) <= 0x270:
                        hit = 1
                elif self.close_pt(
                        x, y, 0x26, 0x26,
                        s16(int.from_bytes(r[10:12], "little")),
                        s16(int.from_bytes(r[12:14], "little"))) != 0:
                    hit = 1
            self.gren[o + 1] = (r[1] + 1) & 0xFF
            if s8(self.gren[o + 1]) > 0x1E or hit:
                ex = s16(int.from_bytes(self.gren[o + 6:o + 8], "little"))
                ey = s16(int.from_bytes(self.gren[o + 8:o + 10],
                                        "little"))
                self.out.append("SH 2 4")
                self.tmp = [ex, ey]
                self.out.append("ETF 24")
                self.out.append("CEO %d %d 1 0 24 7" % (ex, ey))
                self.out.append("HTL %d %d 4225 %d"
                                % (ex, ey, self.t18[i]))
                self.gren[o] = 0
                self.lbc = 1
                continue
            d = s8(r[3])
            nx = u32(int.from_bytes(self.gren[o + 6:o + 8], "little"))
            nx = s16(nx + s8(r[4]) * self.dirs[d * 2])
            self.gren[o + 6:o + 8] = nx.to_bytes(2, "little",
                                                 signed=True)
            ny = u32(int.from_bytes(self.gren[o + 8:o + 10], "little"))
            ny = s16(ny + s8(r[5]) * self.dirs[d * 2 + 1])
            self.gren[o + 8:o + 10] = ny.to_bytes(2, "little",
                                                  signed=True)
            self.gren[o + 2] = (r[2] - 1) & 0xFF
            if s8(self.gren[o + 2]) >= 0:
                continue
            tgt = self.t1c[i]
            if tgt:
                u = self.units[tgt - 1]
                d = self.get_dir(x + 0xF, y + 0xF,
                                 s16(int.from_bytes(u[0x92:0x94],
                                                    "little")),
                                 s16(int.from_bytes(u[0x94:0x96],
                                                    "little")))
            else:
                d = self.get_dir(x + 0xF, y + 0xF,
                                 s16(int.from_bytes(r[10:12],
                                                    "little")),
                                 s16(int.from_bytes(r[12:14],
                                                    "little")))
            self.gren[o + 3] = d & 0xFF
            self.out.append("R 2")
            self.gren[o + 2] = 2

    def wtype(self):
        t1 = self.equip.get(0x13E, 0)
        a1 = self.items.get(t1, 0) if t1 >= 0 else 0xFF
        t2 = self.equip.get(0x1A8, 0)
        a2 = self.items.get(t2, 0) if t2 >= 0 else 0xFF

        def st(v):
            return self.style.get(s8(v), -1)

        s1 = st(a1)
        if s1 == -1:
            r4 = 0xFF
        else:
            s1 = st(a1)
            if s1 == 2:
                r4 = 2
            elif st(a2) == 3:
                r4 = 0
            else:
                s1 = st(a1)
                if s1 in (0, 1):
                    r4 = s1
                    if a2 != 0xFF:
                        if s1 == 1:
                            r4 = 4
                        else:
                            r4 = 4 if st(a2) == 1 else 3
                else:
                    r4 = 0xFF
        old = s8(self.cur)
        if s8(r4) == old:
            return r4
        if r4 == 0xFF:
            if old >= 0:
                self.out.append("F %d" % (s8(self.hero) * 5 + old))
            return r4
        if old >= 0:
            self.out.append("F %d" % (s8(self.hero) * 5 + old))
        self.out.append("S %d" % (s8(self.hero) * 5 + r4))
        self.out.append("L")
        return r4


def run_case(name, lines, mir, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode,
                                              r.stderr))
        return False
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [x for x in r.stdout.splitlines() if x.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s"
              % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        srcs = ["combat.c", "skill.c", "blade.c", "move.c",
                "unitpool.c", "event.c", "paperdoll.c", "unitstat.c",
                "unitstatus.c", "rng.c", "atlas.c", "raster.c",
                "datfile.c", "boot.c", "grp.c", "uitext.c",
                "strtable.c", "effectstate.c"]
        binp = BIN + ("_san" if "sanitize" in " ".join(flags) else "")
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS,
                                         "grenadewtype_golden.c")] +
                            [os.path.join(SRC, s) for s in srcs] +
                            ["-lm", "-o", binp],
                            capture_output=True, text=True)
        if cc.returncode != 0:
            print(cc.stderr)
            return 1
        if cc.stderr.strip():
            print("WARNINGS:\n" + cc.stderr)
            return 1
        if not cases(binp):
            return 1
    print("grenadewtype golden: OK en 2 configs")
    return 0


def cases(binp):
    global run_case
    checks = [0]
    mir = Mirror()
    base = ["count2 2", "ut2 0 0", "ut2 1 1", "unit 0 200 300 0",
            "unit 1 120 260 0"]

    def rc(name, lines):
        global BIN
        old = BIN
        BIN = binp
        ok = run_case(name, lines, Mirror(), checks)
        BIN = old
        return ok

    # U1: granada sin target — hit por tabla 2, explota (hooks con
    # orden exacto), libera record y deja launcherBulletCount = 1.
    ok = rc("granada-hit", base + [
        "gr 0 1 0 5 0 2 3 205 290 10 20 1 2",
        "call g", "dump", "tmp", "lbc"])
    if not ok:
        return False

    # U2: unidad muerta (status 4) se salta; distancia fuera del
    # umbral 0x270 -> sin hit; timer > 0x1e explota igual.
    ok = rc("granada-timer", base + [
        "unit 0 400 500 0", "gr 0 1 0x1e 5 0 2 3 205 290 10 20 1 2",
        "call g", "dump", "tmp",
        "gr 0 1 0x1f 5 0 2 3 205 290 10 20 1 2",
        "call g", "dump"])
    if not ok:
        return False

    # U3: target fijo (+0x1c) — withinRange <= 0x270 da hit; target
    # muerto se limpia a 0 y sin target cae al barrido de caja
    # (closeUnitBetweenPoint con x como primer arg).
    ok = rc("granada-target", base + [
        "gr 0 1 0 5 0 2 3 205 290 30 40 1 2",
        "tgt1c 0 0", "call g", "dump",
        "gr 1 1 0 5 0 2 3 205 290 30 40 1 2",
        "tgt1c 1 1", "unit 1 400 500 4",
        "call g", "dump",
        "gr 0 1 0 5 0 2 3 205 290 30 40 1 2",
        "call g", "dump"])
    if not ok:
        return False

    # U4: avance sin hit — historial (+0xe/+0x10/+0x12/+0x14),
    # desplazamiento con directionResult, pasos--, re-target con
    # getTargetDirection (target y fallback sub[2]/sub[4]) y rand.
    ok = rc("granada-avance", base + [
        "dy 0 1", "dy 1 -1", "dy 2 1", "dy 3 1",
        "gr 0 1 0 1 0 2 3 100 100 90 80 70 60",
        "call g", "dump",
        "gr 1 1 0 1 4 2 3 100 100 90 80 70 60",
        "tgt1c 1 0", "call g", "dump"])
    if not ok:
        return False

    # U5: record inactivo se salta (sin historial ni timer).
    ok = rc("granada-inactiva", base + [
        "gr 1 0 9 9 9 9 9 999 999 999 999 999 999",
        "call g", "dump"])
    if not ok:
        return False

    # U6: arma — combinaciones del estilo (mapeo inyectado): -1,
    # 2 sin mirar style2, style2==3 -> 0, 0/1 con a2 0xff, 4s y 3.
    ok = rc("arma-estilos", [
        "st 1 0", "st 2 1", "st 3 2", "st 4 3", "st 5 3",
        "it 10 1", "it 20 2", "it 30 3", "it 40 4", "it 50 5",
        "eq 0x13e 10", "eq 0x1a8 20", "call w",
        "eq 0x13e 30", "eq 0x1a8 40", "call w",
        "eq 0x13e 10", "eq 0x1a8 50", "call w",
        "eq 0x13e 40", "eq 0x1a8 20", "call w",
        "eq 0x13e 20", "eq 0x1a8 40", "call w",
        "eq 0x1a8 -1", "call w",
        "eq 0x13e -1", "eq 0x1a8 40", "call w",
        "eq 0x13e 10", "cur 0xff", "call w"])
    if not ok:
        return False

    # U7: arma — rama update: cambio de estilo con old >= 0 hace
    # free(old) + set(new) + load; igual no recarga; old < 0 no free.
    ok = rc("arma-update", [
        "st 1 0", "st 2 1", "it 10 1", "it 20 2",
        "eq 0x13e 10", "hero 3", "cur 0", "call w",
        "call w",
        "eq 0x13e 20", "cur 0xff", "call w",
        "eq 0x13e 10", "cur 2", "call w"])
    if not ok:
        return False

    print("grenadewtype golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
