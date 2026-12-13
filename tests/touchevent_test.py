#!/usr/bin/env python3
"""Golden de touchevent.c (familia touch-event: initTouchEvent @0x22e50 /
pressGameTouchEvent @0x22d74 / releaseGameTouchEvent @0x22dec /
dragGameTouchEvent @0x22db8 / pressTouchEvent @0x23104 /
releaseTouchEvent @0x2318c / dragTouchEvent @0x23204, ELF). El espejo se
calcula desde el asm (capstone). Diferencias estructurales verificadas:
press gatea readyTouchPress()!=0 (procede con !=0), drag no gatea
readyTouchPress, release no gatea checkReturnKey; en vista 2 el mirror
copia y sin restar (quirk ASM). Compila tests/touchevent_golden.c +
touchevent.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/touchevent_golden_bin"

sys.path.insert(0, TESTS)


def cdiv(a, b):
    """division con truncamiento C (divsi3)"""
    if b == 0:
        return 0
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


class Mirror:
    def __init__(self):
        self.t = [0] * 0x20
        self.vt = 0
        self.crk = 0
        self.rtp = 0
        self.pad = 0
        self.sf = 0
        self.sx = 1
        self.sw = 1
        self.sy = 1
        self.sh = 1
        self.smw = 480
        self.out = []
        self.utc = 0
        self.gpt = [0, 0, 0, 0]
        self.gpt4 = [0, 0, 0, 0]
        self.grt = [0, 0, 0]
        self.grt4 = [0, 0, 0]

    def escala(self, x, y):
        if self.sf != 0:
            x = cdiv(x * self.sx, self.sw)
            y = cdiv(y * self.sy, self.sh)
        return x, y

    def eje(self, x, y):
        # (axis, mirror): vista 2 = swap sin espejo (quirk ASM: mirror = y)
        if self.vt == 2:
            return x, y
        return y, self.smw - x

    def store32(self, off, v):
        v = s32(v)
        for k in range(4):
            self.t[off + k] = (v >> (8 * k)) & 0xFF

    # --- pressGameTouchEvent @0x22d74 ---
    def press_game(self, x, y):
        axis, mirror = self.eje(x, y)
        self.t[0x10] = 0
        self.store32(0, axis)
        self.t[0x11] = 1
        self.store32(4, mirror)
        self.store32(8, axis)
        self.store32(0xC, mirror)
        self.store32(0x14, 0)

    # --- releaseGameTouchEvent @0x22dec ---
    def release_game(self, x, y):
        axis, mirror = self.eje(x, y)
        self.store32(0, axis)
        self.store32(4, mirror)
        self.t[0x11] = 0

    # --- dragGameTouchEvent @0x22db8 ---
    def drag_game(self, x, y):
        axis, mirror = self.eje(x, y)
        self.store32(0, axis)
        self.store32(4, mirror)

    # --- initTouchEvent @0x22e50 ---
    def init(self):
        self.out.append("UTC")
        self.utc += 1
        if self.t[0x10] == 0:
            self.t[0x10] = 1

    # --- pressTouchEvent @0x23104 ---
    def press(self, x, y):
        if self.crk != 0:
            return
        x, y = self.escala(x, y)
        if self.rtp == 0:
            return
        self.press_game(x, y)
        if self.pad != 0:
            self.out.append("GPT4 %d %d %d" % (x, y, 0))
            self.gpt4 = [self.gpt4[0] + 1, x, y, 0]
        else:
            self.out.append("GPT %d %d %d" % (x, y, 0))
            self.gpt = [self.gpt[0] + 1, x, y, 0]

    # --- releaseTouchEvent @0x3318c ---
    def release(self, x, y):
        x, y = self.escala(x, y)
        self.release_game(x, y)
        if self.pad != 0:
            self.out.append("GRT4 %d %d" % (x, y))
            self.grt4 = [self.grt4[0] + 1, x, y]
        else:
            self.out.append("GRT %d %d" % (x, y))
            self.grt = [self.grt[0] + 1, x, y]

    # --- dragTouchEvent @0x33204 ---
    def drag(self, x, y):
        if self.crk != 0:
            return
        x, y = self.escala(x, y)
        self.drag_game(x, y)
        if self.pad != 0:
            self.out.append("GPT4 %d %d %d" % (x, y, 1))
            self.gpt4 = [self.gpt4[0] + 1, x, y, 1]
        else:
            self.out.append("GPT %d %d %d" % (x, y, 1))
            self.gpt = [self.gpt[0] + 1, x, y, 1]

    def cmd(self, t):
        op = t[0]
        if op == "vt":
            self.vt = int(t[1], 0)
        elif op == "crk":
            self.crk = int(t[1], 0)
        elif op == "rtp":
            self.rtp = int(t[1], 0)
        elif op == "pad":
            self.pad = int(t[1], 0)
        elif op == "sf":
            self.sf = int(t[1], 0)
        elif op == "sx":
            self.sx = int(t[1], 0)
        elif op == "sw":
            self.sw = int(t[1], 0)
        elif op == "sy":
            self.sy = int(t[1], 0)
        elif op == "sh":
            self.sh = int(t[1], 0)
        elif op == "smw":
            self.smw = int(t[1], 0)
        elif op == "init":
            self.init()
        elif op == "pg":
            self.press_game(int(t[1], 0), int(t[2], 0))
        elif op == "rg":
            self.release_game(int(t[1], 0), int(t[2], 0))
        elif op == "dg":
            self.drag_game(int(t[1], 0), int(t[2], 0))
        elif op == "press":
            self.press(int(t[1], 0), int(t[2], 0))
        elif op == "release":
            self.release(int(t[1], 0), int(t[2], 0))
        elif op == "drag":
            self.drag(int(t[1], 0), int(t[2], 0))
        elif op == "dump":
            self.out.append("t " + " ".join(str(b) for b in self.t[:0x18]))
            self.out.append("utc %d" % self.utc)
            self.out.append("gpt %d %d %d %d" % tuple(self.gpt))
            self.out.append("gpt4 %d %d %d %d" % tuple(self.gpt4))
            self.out.append("grt %d %d %d" % tuple(self.grt))
            self.out.append("grt4 %d %d %d" % tuple(self.grt4))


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
                         os.path.join(TESTS, "touchevent_golden.c"),
                         os.path.join(SRC, "touchevent.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: pressGameTouchEvent vista normal (espejo = smw - x; copies).
    ok = run_case("pg_normal", [
        "vt 0", "smw 480", "pg 100 200", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S2: pressGameTouchEvent vista 2 (swap; quirk: mirror = y sin restar).
    ok = run_case("pg_view2", [
        "vt 2", "pg 100 200", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S3: releaseGameTouchEvent y dragGameTouchEvent (no tocan t[0x10],
    # drag no toca t[0x11]; release deja 0x11 = 0).
    ok = run_case("rg_dg", [
        "vt 0", "smw 480", "init", "pg 100 200",
        "dg 150 210", "dump",
        "pg 100 200", "rg 300 220", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S4: initTouchEvent (UTC + t[0x10] 0->1; segunda vez no reescribe
    # pero si cuenta UTC).
    ok = run_case("init", [
        "init", "dump", "init", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S5: pressTouchEvent gates: crk != 0 bloquea; rtp == 0 bloquea.
    ok = run_case("press_gates", [
        "vt 0", "crk 1", "rtp 1", "press 100 200", "dump",
        "crk 0", "rtp 0", "press 100 200", "dump",
        "crk 0", "rtp 1", "press 100 200", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S6: pressTouchEvent normal (pad 0) y 4iPad (pad 1): handler con e=0.
    ok = run_case("press_dispatch", [
        "vt 0", "rtp 1", "press 100 200", "dump",
        "pad 1", "press 100 200", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S7: escala (sf=1): x*sx/sw y y*sy/sh con truncamiento C.
    ok = run_case("press_escala", [
        "vt 0", "rtp 1", "sf 1", "sx 3", "sw 2", "sy 7", "sh 4",
        "smw 480", "press 101 202", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S8: dragTouchEvent (crk gate, sin rtp; handler e=1) y bloqueo por crk.
    ok = run_case("drag", [
        "vt 0", "smw 480", "drag 100 200", "dump",
        "crk 1", "drag 100 200", "dump",
        "crk 0", "pad 1", "drag 100 200", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S9: releaseTouchEvent SIN gate crk (unico de la familia); handlers
    # de 2 args; escala aplica igual.
    ok = run_case("release", [
        "vt 0", "smw 480", "sf 1", "sx 3", "sw 2", "sy 7", "sh 4",
        "crk 1", "release 101 202", "dump",
        "pad 1", "release 101 202", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S10: ciclo completo press->drag->release en vista 0 y vista 2
    # (estado final de la struct touch 1:1).
    ok = run_case("ciclo", [
        "vt 0", "smw 480", "rtp 1", "init",
        "press 100 200", "drag 150 210", "release 300 220", "dump",
        "vt 2", "press 100 200", "drag 150 210", "release 300 220",
        "dump"], Mirror(), checks)
    if not ok:
        return 1

    print("touchevent golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
