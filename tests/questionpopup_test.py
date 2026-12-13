#!/usr/bin/env python3
"""Golden de questionpopup.c (drawLeftRightQuestionPopup @0x27f50 /
leftRightQuestionPopupTouch @0x2af78, ELF). El espejo se calcula desde el
asm (capstone): orden de dibujo B/I/D/W/W/C/S/S/I con cursor según
(s8)*0x10ede0; touch con rects izq/der/cerrar, wearItem + setPopupType(0)
y play(0x1c,0) solo en cerrar. Compila tests/questionpopup_golden.c +
questionpopup.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/questionpopup_golden_bin"

sys.path.insert(0, TESTS)


class Mirror:
    def __init__(self):
        self.side = 0
        self.item = 0
        self.sort = 0
        self.area = [0] * 20
        self.color = 0
        self.str = ""
        self.info_off = 0
        self.tx = self.ty = 0
        self.ready = 0
        self.sidx = 0
        self.wear = [0, 0, 0, 0]               # count, item, sort, hand
        self.spt = [0, 0]
        self.play = [0, 0, 0]
        self.out = []
        self.log = []        # qp_log del port (sin color en "D")
        self.hook = []       # stdout de los hooks del driver

    def in_rect(self, px, py, x, y, w, h):
        return x <= px < x + w and y <= py < y + h

    def draw(self):
        if self.info_off:
            return
        a = self.area
        e = "B %d %d %d %d 0 1" % (a[2], a[3], a[4], a[5])
        self.log.append(e)
        self.hook.append(e)
        e = "I %x %d %d 0 1" % (a[0x11], a[2] + a[4] - 0x19, a[3] + 8)
        self.log.append(e)
        self.hook.append(e)
        h = (a[4] - 0x14) // 4                 # h_shh del driver: w/4
        y = a[1] - (a[5] >> 3) - h
        # stdout del hook (con color) vs qp_log de draw (sin color)
        self.hook.append("D %s %d %d %d 3 1 %x" % (self.str, a[0], y,
                                                   a[4] - 0x28, self.color))
        self.log.append("D %s %d %d %d 3 1" % (self.str, a[0], y,
                                               a[4] - 0x28))
        for e in ("W %d %d %d 0 16" % (a[8], a[9], a[0xc]),
                  "W %d %d %d 0 16" % (a[0xa], a[0xb], a[0xc]),
                  "C cccccc",
                  "S KEY_STR_1977 %d %d 4" % ((a[0xc] >> 1) + a[8],
                                              (a[0xd] >> 1) + a[9]),
                  "S KEY_STR_1978 %d %d 4" % ((a[0xc] >> 1) + a[0xa],
                                              (a[0xd] >> 1) + a[0xb])):
            self.log.append(e)
            self.hook.append(e)
        if (self.side << 24) >> 24 == 0:
            bx, by = a[8], a[9]
        else:
            bx, by = a[0xa], a[0xb]
        e = "I %x %d %d 0 0" % (a[6], bx + a[0xc] - 0x14, by + a[0xd] - 10)
        self.log.append(e)
        self.hook.append(e)
        self.out.extend(self.hook)  # draw_log del driver se acumula

    def touch(self):
        if self.ready != 0:
            return
        a = self.area
        if self.in_rect(self.tx, self.ty, a[8], a[9], a[0xc], a[0xd]):
            hand = 3
        elif self.in_rect(self.tx, self.ty, a[0xa], a[0xb], a[0xc], a[0xd]):
            hand = 4
        elif self.in_rect(self.tx, self.ty, a[2] + a[4] - 0x19, a[3] + 8,
                          0x28, 0x28):
            self.spt = [self.spt[0] + 1, 0]
            self.out.append("SPT 0")
            self.play = [self.play[0] + 1, 0x1c, 0]
            self.out.append("PLAY 28 0")
            return
        else:
            return
        s = (self.sort << 24) >> 24
        r = self.sidx & 0xFF
        if r >= 128:
            r -= 256                 # (int8_t) del asm
        self.wear = [self.wear[0] + 1, self.item, r, hand]
        self.out.append("WEAR %d %d %d" % (self.item, r, hand))
        self.spt = [self.spt[0] + 1, 0]
        self.out.append("SPT 0")

    def cmd(self, t):
        op = t[0]
        if op == "side":
            self.side = int(t[1], 0) & 0xFF
        elif op == "item":
            self.item = int(t[1], 0)
        elif op == "sort":
            self.sort = int(t[1], 0) & 0xFF
        elif op == "area":
            self.area[int(t[1], 0)] = int(t[2], 0)
        elif op == "info":
            self.color = int(t[1], 0)
            self.str = t[2]
        elif op == "infooff":
            self.info_off = int(t[1], 0)
        elif op == "tx":
            self.tx, self.ty, self.ready = int(t[1]), int(t[2]), int(t[3])
        elif op == "sidx":
            self.sidx = int(t[1], 0)
        elif op == "draw":
            self.draw()
        elif op == "touch":
            self.touch()
        elif op == "dump":
            self.out.append("wear %d %d %d %d" % tuple(self.wear))
            self.out.append("spt %d %d" % tuple(self.spt))
            self.out.append("play %d %d %d" % tuple(self.play))
            self.out.append("log %d%s" % (len(self.log),
                             "".join("|" + e for e in self.log)))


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


AREA = ["area 0 100", "area 1 60", "area 2 40", "area 3 30", "area 4 200",
        "area 5 32", "area 8 45", "area 9 40", "area 10 150", "area 11 40",
        "area 12 90", "area 13 20", "area 0x11 0xdead", "area 6 0xbeef"]


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "questionpopup_golden.c"),
                         os.path.join(SRC, "questionpopup.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # Q1: draw base (side 0) — orden y valores exactos del asm 0x27f54..
    # 0x2805e; y del texto = area[1] - (area[5]>>3) - h con h = shh(str,
    # area[4]-0x14) = (area[4]-0x14)/4 (hook del driver).
    ok = run_case("draw_base", AREA + [
        "info 0xffffff Hola", "draw", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # Q2: draw side 1 — cursor sobre la caja der (a[0xa],a[0xb]); color
    # tomado de info+0x84.
    ok = run_case("draw_side1", ["side 1"] + AREA + [
        "info 0xff8040 Hola", "draw", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # Q3: draw con valores grandes del area (a[5] impar: >>3 asr).
    ok = run_case("draw_impares", AREA + [
        "area 5 31", "area 0xd 21", "info 0x123456 Xy", "draw", "dump"],
        Mirror(), checks)
    if not ok:
        return 1

    # Q4: gate del draw @0x27f66 — solo falla con info+0x88 == 0
    # (info = -0x88); sin hooks de dibujo ni log; al liberar el gate el
    # estado queda a cero.
    ok = run_case("draw_gate", [
        "infooff 1", "draw", "dump",
        "infooff 0", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # Q5: touch — gate readyTouchPress != 0 corta sin efectos.
    ok = run_case("touch_ready", AREA + [
        "item 77", "sidx -3", "tx 50 45 1", "touch", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    # Q6: touch rect IZQ (a[8],a[9],a[0xc],a[0xd]) -> wearItem(item,
    # (s8)getSortIndex, 3) + setPopupType(0); sidx negativo (s8).
    ok = run_case("touch_izq", AREA + [
        "item 77", "sidx -3", "tx 50 45 0", "touch", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    # Q7: touch rect DER (a[0xa],a[0xb],...) -> hand 4; sidx 200 -> (s8)
    # -56; borde x = a[0xa]+a[0xc]-1 entra.
    ok = run_case("touch_der", AREA + [
        "item 77", "sidx 200", "tx 239 59 0", "touch", "dump",
        "tx 240 50 0", "touch", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # Q8: touch rect cerrar (a[2]+a[4]-0x19, a[3]+8, 0x28, 0x28) ->
    # setPopupType(0) + play(0x1c,0), sin wearItem.
    ok = run_case("touch_cerrar", AREA + [
        "item 77", "sidx 1", "tx 250 50 0", "touch", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    # Q9: touch miss total (fuera de los 3 rects) -> sin efectos.
    ok = run_case("touch_miss", AREA + [
        "item 77", "sidx 1", "tx 5 5 0", "touch", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # Q10: prioridad de rects — punto en interseccion der/cerrar cae en
    # der (orden de evaluacion del asm: izq -> der -> cerrar).
    ok = run_case("touch_prioridad", AREA + [
        "item 9", "sidx 2", "tx 230 45 0", "touch", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    print("questionpopup golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
