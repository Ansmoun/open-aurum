#!/usr/bin/env python3
"""Golden de sceneinput.c (cutSceneKey @0x47244 / cutSceneTouch @0x4720c /
dialogTouch @0x4aae8, ELF). El espejo se calcula desde el asm (capstone),
incluido el quirk de retorno del pop {r0,r1}: (x,y) originales en gates
tempranos, (0x4b,0x23) tras el rect de salto, (w,h) de pantalla tras el
segundo rect. Compila tests/sceneinput_golden.c + sceneinput.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/sceneinput_golden_bin"

sys.path.insert(0, TESTS)


class Mirror:
    def __init__(self):
        self.bk = 0
        self.kc = 0
        self.skip = 0
        self.w = 480
        self.h = 320
        self.ctr = 0
        self.f1 = 0
        self.f2 = 0
        self.store = 0
        self.st = 65
        self.nds = 0
        self.tx = self.ty = 0
        self.ready = 0
        self.rx = self.ry = 0
        self.out = []
        self.ptke = [0, 0]
        self.cae = 0
        self.ndsc = 0
        self.last_nds = 0
        self.cdb = 0
        self.pe = [0, 0, 0, 0, 0]
        self.sgsp = [0, 0]

    def in_rect(self, px, py, x, y, w, h):
        return x <= px < x + w and y <= py < y + h

    def ckey(self):
        if self.bk == 0:
            return
        if self.kc != 0x23:
            return
        self.skip = 1

    def ctouch(self, x, y):
        self.rx, self.ry = x, y
        if self.ready != 0:
            return
        self.rx, self.ry = 0x4B, 0x23
        if self.in_rect(self.tx, self.ty, self.w - 0x4B, 0, 0x4B, 0x23):
            self.out.append("PTKE %d" % 0x23)
            self.ptke = [self.ptke[0] + 1, 0x23]

    def dtouch(self, x, y):
        self.rx, self.ry = x, y
        if self.ready != 0:
            return
        if self.ctr > 0:
            return
        self.rx, self.ry = 0x4B, 0x23
        if self.in_rect(self.tx, self.ty, self.w - 0x4B, 0, 0x4B, 0x23):
            self.out.append("CAE")
            self.cae += 1
        else:
            self.rx, self.ry = self.w, self.h
            if not self.in_rect(self.tx, self.ty, 0, 0, self.w, self.h):
                return
            if self.f1 != 0:
                return
            if self.f2 != 0:
                return
            self.ndsc += 1
            self.last_nds = self.nds
            if self.nds == 0:
                return
        self.out.append("CDB")
        self.cdb += 1
        self.out.append("PE 2 6 9 %d" % self.store)
        self.pe = [self.pe[0] + 1, 2, 6, 9, self.store]
        self.out.append("SGSP %d" % (self.st - 256
                                     if self.st >= 128 else self.st))
        self.sgsp = [self.sgsp[0] + 1,
                     self.st - 256 if self.st >= 128 else self.st]

    def cmd(self, t):
        op = t[0]
        if op == "bk":
            self.bk = int(t[1], 0) & 0xFF
        elif op == "kc":
            self.kc = int(t[1], 0)
        elif op == "skip":
            self.skip = int(t[1], 0) & 0xFF
        elif op == "w":
            self.w = int(t[1])
        elif op == "h":
            self.h = int(t[1])
        elif op == "ctr":
            self.ctr = int(t[1])
        elif op == "f1":
            self.f1 = int(t[1]) & 0xFF
        elif op == "f2":
            self.f2 = int(t[1]) & 0xFF
        elif op == "store":
            self.store = int(t[1])
        elif op == "st":
            self.st = int(t[1], 0) & 0xFF
        elif op == "nds":
            self.nds = int(t[1])
        elif op == "tx":
            self.tx, self.ty, self.ready = int(t[1]), int(t[2]), int(t[3])
        elif op == "ckey":
            self.ckey()
        elif op == "ctouch":
            self.ctouch(int(t[1]), int(t[2]))
        elif op == "dtouch":
            self.dtouch(int(t[1]), int(t[2]))
        elif op == "dump":
            self.out.append("skip %d" % self.skip)
            self.out.append("rx %d ry %d" % (self.rx, self.ry))
            self.out.append("ptke %d %d" % tuple(self.ptke))
            self.out.append("cae %d" % self.cae)
            self.out.append("nds %d %d" % (self.ndsc, self.last_nds))
            self.out.append("cdb %d" % self.cdb)
            self.out.append("pe %d %d %d %d %d" % tuple(self.pe))
            self.out.append("sgsp %d %d" % tuple(self.sgsp))


def run_case(name, lines, m, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    m.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            m.cmd(t)
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "sceneinput_golden.c"),
                         os.path.join(SRC, "sceneinput.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: cutSceneKey — gates bKey y keycode 0x23; escribe skip = 1.
    ok = run_case("cskey", [
        "bk 1", "kc 0x23", "ckey", "dump",
        "skip 0", "bk 0", "ckey", "dump",
        "bk 1", "kc 5", "ckey", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S2: cutSceneTouch — gate readyTouchPress != 0 (retorno original);
    # miss (retorno 0x4b,0x23); hit en (w-0x4b,0,0x4b,0x23) -> PTKE 0x23.
    ok = run_case("cstouch", [
        "w 480", "tx 100 100 0", "ctouch 5 6", "dump",
        "tx 440 10 0", "ctouch 5 6", "dump",
        "tx 440 10 1", "ctouch 5 6", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S3: cutSceneTouch borde del rect (x = w-0x4b entra; x = w sale).
    ok = run_case("cstouch_borde", [
        "w 480", "tx 436 0 0", "ctouch 1 2", "dump",
        "tx 480 0 0", "ctouch 1 2", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S4: dialogTouch — rect1 hit -> CAE + cierre (retorno 0x4b,0x23).
    ok = run_case("dtouch_rect1", [
        "w 480", "h 320", "tx 440 10 0", "dtouch 1 2", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    # S5: dialogTouch — rect2 hit -> avance (nds 0 = return con retorno
    # (w,h)); nds 1 -> cierre completo.
    ok = run_case("dtouch_rect2", [
        "w 480", "h 320", "store 7", "st 200",
        "nds 0", "tx 100 100 0", "dtouch 1 2", "dump",
        "nds 1", "dtouch 1 2", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S6: dialogTouch — gates: readyTouchPress != 0 (retorno original),
    # counter > 0 (retorno original), f1/f2 != 0 (retorno (w,h), sin
    # cierre).
    ok = run_case("dtouch_gates", [
        "w 480", "h 320", "tx 100 100 1", "dtouch 5 6", "dump",
        "tx 100 100 0", "ctr 1", "dtouch 5 6", "dump",
        "ctr 0", "f1 1", "dtouch 5 6", "dump",
        "f1 0", "f2 1", "dtouch 5 6", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S7: dialogTouch — miss del rect2 imposible con (0,0,w,h) si el tap
    # esta en pantalla; con tap fuera de pantalla corta (retorno (w,h)).
    ok = run_case("dtouch_fuera", [
        "w 480", "h 320", "tx 500 400 0", "dtouch 1 2", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    # S8: status negativo (s8) en setGameStatusGamePlaying.
    ok = run_case("dtouch_status_neg", [
        "w 480", "h 320", "st 0x80", "tx 100 100 0", "dtouch 1 2",
        "dump"], Mirror(), checks)
    if not ok:
        return 1

    print("sceneinput golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
