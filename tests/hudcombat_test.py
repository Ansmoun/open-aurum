#!/usr/bin/env python3
"""Golden del cluster HUD de combate (u-BM5.81, contract_combate §5 +
§6.4). El espejo se calcula desde el asm (capstone): drawDamagePrint
0x467c8 (20 records de 0xc, switch uhi @0x46812 con 16 casos),
drawCriticalPrint 0x48c50 (10 records, solo tipo 0), drawGrenade
0x4b5a8 (2 records de 0x24) y drawMissile 0x4b620 (10 records de
0x14), mas getElementDamageType 0x47698. Compila tests/
hudcombat_golden.c + hud.c + combat.c + deps."""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/hudcombat_golden_bin"


def u16(v):
    return v & 0xFFFF


def s16(v):
    v = u16(v)
    return v - 0x10000 if v >= 0x8000 else v


def u32(v):
    return v & 0xFFFFFFFF


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def cmod(a, b):
    r = abs(a) % abs(b)
    return r if a >= 0 else -r


class Mirror:
    """Semantica del asm 0x467c8/0x48c50/0x4b5a8/0x4b620/0x47698."""

    def __init__(self):
        self.dmg = bytearray(0xF0)
        self.crit = bytearray(0x78)
        self.gren = bytearray(0x48)
        self.miss = bytearray(0x140)
        self.cell = {}
        self.scroll = (0, 0)
        self.gcnt = 0
        self.pslots = {}
        self.cslots = {}
        self.eslots = {}
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "dm":
            self.poke(self.dmg, 0xC, int(t[1], 0), int(t[2], 0),
                      int(t[3], 0), int(t[4], 0), int(t[5], 0),
                      int(t[6], 0))
        elif c == "cm":
            self.poke(self.crit, 0xC, int(t[1], 0), int(t[2], 0),
                      int(t[3], 0), int(t[4], 0), int(t[5], 0),
                      int(t[6], 0))
        elif c == "gr":
            i = int(t[1], 0) * 0x24
            self.gren[i] = int(t[2], 0) & 0xFF
            self.gren[i + 1] = int(t[3], 0) & 0xFF
            self.gren[i + 6:i + 8] = s16(int(t[4], 0)).to_bytes(
                2, "little", signed=True)
            self.gren[i + 8:i + 10] = s16(int(t[5], 0)).to_bytes(
                2, "little", signed=True)
        elif c == "ms":
            i = int(t[1], 0) * 0x14
            for off, v in ((0, t[2]), (2, t[3]), (4, t[4]), (0xa, t[5])):
                self.miss[i + off:i + off + 2] = s16(
                    int(v, 0)).to_bytes(2, "little", signed=True)
        elif c == "cell":
            self.cell[int(t[1], 0)] = s16(int(t[2], 0))
        elif c == "scroll":
            self.scroll = (int(t[1], 0) & 0xFFFF, int(t[2], 0) & 0xFFFF)
        elif c == "gcnt":
            self.gcnt = int(t[1], 0)
        elif c == "pi":
            self.pslots[int(t[1], 0)] = int(t[2]) + 1
        elif c == "ci":
            self.cslots[int(t[1], 0)] = int(t[2]) + 1
        elif c == "ei":
            self.eslots[int(t[1], 0)] = int(t[2]) + 1
        elif c == "ed":
            self.ed(int(t[1], 0), int(t[2], 0), int(t[3], 0),
                    int(t[4], 0), int(t[5], 0))
        elif c == "call":
            w = t[1]
            if w == "d":
                self.damage()
            elif w == "c":
                self.critical()
            elif w == "g":
                self.grenade()
            elif w == "m":
                self.missile()

    @staticmethod
    def poke(buf, stride, i, tipo, x, y, sub, val):
        o = i * stride
        buf[o] = tipo & 0xFF
        buf[o + 2:o + 4] = s16(x).to_bytes(2, "little", signed=True)
        buf[o + 4:o + 6] = s16(y).to_bytes(2, "little", signed=True)
        buf[o + 6] = sub & 0xFF
        buf[o + 8:o + 12] = u32(val).to_bytes(4, "little")
        return o

    def ed(self, d1, d2, d3, d4, elem):
        elem = s8(elem)
        if u32(elem - 1) > 3:
            self.out.append("ED 0")
            return
        v = {0: 3 if d1 > 0 else 0,
             1: 1 if d3 > 0 else 0,
             2: 4 if d2 > 0 else 0,
             3: 2 if d4 > 0 else 0}[elem - 1]
        self.out.append("ED %d" % v)

    def damage(self):
        for i in range(20):
            o = i * 0xC
            rec = self.dmg[o:o + 0xC]
            tipo = s8(rec[0])
            x = s16(u16(int.from_bytes(rec[2:4], "little")) -
                    self.scroll[0])
            y = s16(u16(int.from_bytes(rec[4:6], "little")) -
                    self.scroll[1])
            sub = s8(rec[6])
            val = u32(int.from_bytes(rec[8:12], "little"))
            if tipo < 0 or tipo > 0xF:
                continue
            if tipo == 0:
                sc = {8: 5, 7: 0xF, 6: 0xA, 5: 8, 4: 5}.get(
                    rec[6] if rec[6] == 8 else sub, 0)
                self.out.append("SC %d" % sc)
                if sub <= 2:
                    sy = u16(int.from_bytes(rec[4:6], "little") - 6)
                    self.dmg[o + 4:o + 6] = sy.to_bytes(2, "little")
                    self.out.append("A %d" % ((sub + 1) * 0x28))
                elif sub <= 4:
                    self.out.append("A %d" % 0xC8)
                self.out.append("N %d %d %d 4 0 0 3 0" % (val, x, y))
            elif tipo in (1, 5, 6, 10, 11, 12, 13):
                col = {1: 0xFF0000, 5: 0xFF00, 6: 0xFF, 10: 0x499AFF,
                       11: 0xF03845, 12: 0xE8BB00, 13: 0x12C709}[tipo]
                self.out.append("C %d" % col)
                self.out.append("N %d %d %d 4 4 0 3 0" % (val, x, y))
            elif tipo in (2, 4):
                img = self.pslots.get(4, 0)
                if sub <= 2:
                    self.out.append("A %d" % (sub * 0x32 + 0x37))
                self.out.append("SI %d %d 47 21 %d 0 0 0 0"
                                % (x, y, img))
            elif tipo == 3:
                pass
            elif tipo == 7:
                img = self.pslots.get(5, 0)
                if sub <= 2:
                    self.out.append("A %d" % (sub * 0x32 + 0x37))
                self.out.append("I %d %d %d 0 0" % (img, x, y))
            elif tipo == 8:
                if sub == 7:
                    idx, a = 1, 0xC8
                elif sub == 6:
                    idx, a = 2, 0xC8
                elif sub == 5:
                    idx, a = 3, 0xC8
                elif sub == 4:
                    idx, a = 4, 0xC8
                elif sub > 3:
                    idx, a = 5, 0xC8
                else:
                    idx, a = 5, sub * 0x32
                self.out.append("A %d" % a)
                img = self.cslots.get(idx, 0)
                self.out.append("X %d %d %d 4 7 1" % (img, x, y))
            elif tipo == 9:
                if sub <= 4 and (rec[6] & 1):
                    continue
                ox = (0xA - sub) * 2
                img = self.cslots.get(14, 0)
                for dx, dy, w, sx in ((-ox, -ox, 0xC, 0),
                                      (-ox, ox, 0xC, 0xC),
                                      (ox, -ox, 0xD, 0x18),
                                      (ox, ox, 0xA, 0x25)):
                    self.out.append("SI %d %d %d 12 %d %d 0 4 0"
                                    % (x + dx, y + dy, w, img, sx))
            elif tipo in (14, 15):
                col = 0x499AFF if tipo == 14 else 0xF03845
                self.out.append("C %d" % col)
                self.out.append("N %d %d %d 3 4 0 3 0"
                                % (val, x - 0xF, y))
                img = self.pslots.get(0, 0)
                self.out.append("SX %d %d 11 11 %d 139 0 3 4 0"
                                % (x - 0x1E, y, img))

    def critical(self):
        for i in range(10):
            o = i * 0xC
            rec = self.crit[o:o + 0xC]
            tipo = s8(rec[0])
            sub = s8(rec[6])
            if tipo != 0:
                continue
            if sub == 9:
                self.out.append("SH 7 5")
                px = s16(int.from_bytes(rec[2:4], "little"))
                py = s16(int.from_bytes(rec[4:6], "little"))
                self.out.append("P %d %d 1 0 0" % (px, py))
            scale = 0xA - sub
            self.out.append("SC %d" % scale)
            if scale > 6:
                self.out.append("A %d" % 0x96)
            x = s16(u16(int.from_bytes(rec[2:4], "little")) -
                    self.scroll[0])
            y2 = s16(u16(int.from_bytes(rec[4:6], "little")) -
                     self.scroll[1]) - 0x2D
            icon = self.cslots.get(0, 0)
            self.out.append("X %d %d %d 4 0 0"
                            % (icon, x, y2 - scale * 6))
            self.out.append("SC 5")
            if scale > 6:
                self.out.append("A %d" % 0x96)
            val = u32(int.from_bytes(rec[8:12], "little"))
            self.out.append("N %d %d %d 4 0 0 3 0" % (val, x, y2))

    def grenade(self):
        for i in range(2):
            o = i * 0x24
            rec = self.gren[o:o + 0x24]
            if rec[0] == 0:
                continue
            if s8(rec[1]) <= 2:
                continue
            frame = cmod(self.gcnt, 3)
            img = self.eslots.get(frame + 0x37, 0)
            x = s16(s16(int.from_bytes(rec[6:8], "little")) -
                    s16(self.scroll[0]))
            y = s16(s16(int.from_bytes(rec[8:10], "little")) -
                    s16(self.scroll[1]))
            self.out.append("I %d %d %d 4 1" % (img, x, y))

    def missile(self):
        self.out.append("C %d" % 0xFF0000)
        for i in range(10):
            o = i * 0x14
            rec = self.miss[o:o + 0x14]
            mid = s16(int.from_bytes(rec[0:2], "little"))
            if mid == -0x64:
                continue
            tile = s16(int.from_bytes(rec[0xA:0xC], "little"))
            ctype = self.cell.get(tile, 0)
            x = s16(s16(int.from_bytes(rec[2:4], "little")) -
                    s16(self.scroll[0]))
            y = s16(s16(int.from_bytes(rec[4:6], "little")) -
                    s16(self.scroll[1])) - 0x12
            img = self.pslots.get(58, 0)
            sx = 0x10 if ctype == 0 else 0
            self.out.append("SI %d %d 16 16 %d %d 0 1 1"
                            % (x, y, img, sx))


def run_case(name, lines, mir, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [x for x in r.stdout.splitlines() if x.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        srcs = ["hud.c", "combat.c", "blade.c", "move.c", "skill.c",
                "unitpool.c", "event.c", "paperdoll.c", "unitstat.c",
                "unitstatus.c", "rng.c", "atlas.c", "raster.c",
                "datfile.c", "boot.c", "grp.c", "uitext.c",
                "strtable.c", "effectstate.c"]
        binp = BIN + ("_san" if "sanitize" in " ".join(flags) else "")
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS, "hudcombat_golden.c")] +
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
    print("hudcombat golden: OK en 2 configs")
    return 0


def cases(binp):
    global run_case
    checks = [0]
    mir = Mirror()
    base = ["scroll 40 20", "pi 4 1", "pi 5 2", "pi 0 3",
            "pi 58 4", "ci 0 5", "ci 14 6", "ei 55 7"]

    def rc(name, lines):
        global BIN
        old = BIN
        BIN = binp
        ok = run_case(name, lines, Mirror(), checks)
        BIN = old
        return ok

    # U1: caso 1 (SetColor + comun), caso 3 (skip), caso 5, 6, 10-13
    # (colores) y tipo fuera de rango.
    ok = rc("colores", base + [
        "dm 0 1 100 90 8 77", "dm 1 3 100 90 8 77",
        "dm 2 5 100 90 8 77", "dm 3 6 100 90 8 77",
        "dm 4 10 100 90 8 77", "dm 5 11 100 90 8 77",
        "dm 6 12 100 90 8 77", "dm 7 13 100 90 8 77",
        "dm 8 16 100 90 8 77", "dm 9 0xff 100 90 8 77",
        "call d"])
    if not ok:
        return False

    # U2: caso 0 — escala por rec[6], alpha, mutacion persistente de
    # rec[4] (la 2a llamada dibuja 6 px mas arriba) y draw con la y
    # original.
    ok = rc("caso0", base + [
        "dm 0 0 100 90 8 77", "dm 1 0 100 90 7 77",
        "dm 2 0 100 90 2 77", "dm 3 0 100 90 3 77",
        "dm 4 0 100 90 4 77", "dm 5 0 100 90 5 77",
        "dm 6 0 100 90 0 77", "call d", "call d"])
    if not ok:
        return False

    # U3: casos 2/4/7 — alpha 0x32*sub+0x37 si sub<=2 e imagenes de
    # gamePlayingImg +0x10/+0x14.
    ok = rc("casos247", base + [
        "dm 0 2 100 90 0 77", "dm 1 2 100 90 3 77",
        "dm 2 4 100 90 2 77", "dm 3 7 100 90 1 77",
        "dm 4 7 100 90 5 77", "call d"])
    if not ok:
        return False

    # U4: caso 8 — idx 7->1, 6->2, 5->3, 4->4, >3->5 (alpha 0xc8),
    # <=3->5 (alpha 0x32*sub).
    ok = rc("caso8", base + [
        "dm 0 8 100 90 7 77", "dm 1 8 100 90 6 77",
        "dm 2 8 100 90 5 77", "dm 3 8 100 90 4 77",
        "dm 4 8 100 90 9 77", "dm 5 8 100 90 2 77",
        "dm 6 8 100 90 0 77", "call d"])
    if not ok:
        return False

    # U5: caso 9 — cruz diagonal con skip (sub<=4 && impar), ox con
    # sub negativo y 4 draws con srcx 0/0xc/0x18/0x25.
    ok = rc("caso9", base + [
        "dm 0 9 100 90 5 77", "dm 1 9 100 90 4 77",
        "dm 2 9 100 90 3 77", "dm 3 9 100 90 6 77",
        "call d"])
    if not ok:
        return False

    # U6: casos 14/15 — numero en x-0xf con (3,4,0,3,0) + recorte SX.
    ok = rc("casos1415", base + [
        "dm 0 14 100 90 8 77", "dm 1 15 100 90 8 77", "call d"])
    if not ok:
        return False

    # U7: critical — solo tipo 0; sub 9 da shake+particula con coords
    # crudas; icono SIN indice, y-0x2d-6*scale; numero en y-0x2d;
    # SetAlpha 0x96 si scale>6 y repetido tras SetScale(5).
    ok = rc("critical", base + [
        "cm 0 0 100 90 9 77", "cm 1 0 100 90 1 77",
        "cm 2 0 100 90 5 77", "cm 3 1 100 90 0 77",
        "cm 4 0xff 100 90 0 77", "call c"])
    if not ok:
        return False

    # U8: grenade — gates rec[0] y (s8)rec[1]>2; frame = gcnt%3 (con
    # contador negativo, modulo C); scroll ldrsh (s16).
    ok = rc("grenade", base + [
        "gcnt 10", "gr 0 1 3 -30 -46", "gr 1 1 2 0 0",
        "call g", "gcnt -7", "call g",
        "gr 1 0 5 10 10", "scroll 0xfff0 0xfff4", "call g"])
    if not ok:
        return False

    # U9: missile — SetColor inicial, skip id==-0x64, celda via tile
    # (srcx 0x10 con ctype 0, 0 con resto), y-0x12, coords s16.
    ok = rc("missile", base + [
        "cell 3 0", "cell 4 7",
        "ms 0 1 100 90 3", "ms 1 2 100 90 4", "ms 2 -100 0 0 0",
        "ms 3 3 -70 -80 -1", "call m"])
    if not ok:
        return False

    # U10: getElementDamageType — signo > 0 estricto (errata §6.4),
    # mapeo cruzado y gates (elem 0/5/-128).
    ok = rc("elemento", [
        "ed 5 -1 0 2 1", "ed 0 1 1 1 1", "ed -3 1 1 1 1",
        "ed 1 1 4 1 2", "ed 1 1 0 1 2", "ed 1 9 1 1 3",
        "ed 1 0 1 1 3", "ed 1 1 1 3 4", "ed 1 1 1 -2 4",
        "ed 1 1 1 1 0", "ed 1 1 1 1 5", "ed 1 1 1 1 -128",
        "ed 1 1 1 1 0x101"])
    if not ok:
        return False

    print("hudcombat golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
