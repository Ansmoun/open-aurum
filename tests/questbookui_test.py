#!/usr/bin/env python3
"""Golden de questbookui.c (inGameMenuQuestBookKey @0x33e5c /
inGameMenuQuestBookTouch @0x33c54 / drawInGameMenuQuestBook @0x34144, ELF).
El espejo se calcula desde el asm (capstone); hallazgo clave: kc -3 =
cursor-5 (ASM 0x33ec2 beq 0x33f28), el pdc lo presenta como no-op. Quirk:
clamps de teclado usan pages*5 y el touch pages*6. El POPUP/pi imprime el
puntero como offset respecto a popup_31 (id*0x31). Compila
tests/questbookui_golden.c + questbookui.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/questbookui_golden_bin"

sys.path.insert(0, TESTS)


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def cdiv(a, b):
    """division con truncamiento C (divsi3)"""
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def cmod(a, b):
    return a - cdiv(a, b) * b


class Mirror:
    def __init__(self):
        self.total = 0
        self.src = [0] * 64
        self.sel = 0
        self.row = 0
        self.flag = 0
        self.sidx = 0
        self.sval = 0
        self.comp = [0] * 64
        self.prog1 = [0] * (64 * 8)
        self.prog2 = [0] * (64 * 6)
        self.names = [""] * 64
        self.pop = [""] * 64
        self.c1 = [""] * 64
        self.c2 = [""] * 64
        self.text = ""
        self.scrw = 480
        self.scrh = 320
        self.screa = 320
        self.kc = 0
        self.bk = 1
        self.locs = {}
        self.imgs = [0] * 64
        self.out = []
        # registro (volcado por dump)
        self.pc = 0
        self.plid = 0
        self.plfl = 0
        self.cc = 0
        self.clst = 0
        self.clin = 0
        self.gm = 0
        self.ck = 0
        self.ckid = 0
        self.pi = 0
        self.pia = 0
        self.pib = 0
        self.pistr = "-"
        self.pic = 0
        self.pid = 0
        self.pie = 0

    # --- helpers del port ---
    def pages(self, count):
        q = cdiv(count, 6)
        if cmod(count, 6) > 0:
            q += 1
        return q

    def play(self, i):
        self.out.append("PLAY %d %d" % (i, 0))
        self.pc += 1
        self.plid = i
        self.plfl = 0

    def color_of(self, qid):
        return 0xF5B802 if self.comp[qid] == 0 else 0x68A5F1

    # --- inGameMenuQuestBookKey @0x33e5c ---
    def key(self):
        count = s16(self.total)
        pages = self.pages(count)
        if self.bk == 0:
            return
        kc = self.kc
        if kc in (-1, 0x32):
            b = self.sel
            if b != 0 and b < 0x80:  # (int32)(b<<24) > 0
                self.sel = (b - 1) & 0xFF
            return
        if kc in (-2, 0x38):
            p5 = pages * 5
            b = (self.sel + 1) & 0xFF
            self.sel = b  # strb incondicional
            if s8(b) >= p5:
                self.sel = (p5 - 1) & 0xFF
            return
        if kc in (-3, 0x34):
            b = self.sel
            if s8(b) > 4:
                self.sel = (b - 5) & 0xFF
            return
        if kc in (-4, 0x36):
            if s8(self.sel) + 5 < pages * 5:
                self.sel = (self.sel + 5) & 0xFF
            return
        if kc in (-0x10, 0x30):
            self.out.append("CHANGE %d %d" % (0x1C, 0))
            self.cc += 1
            self.clst = 0x1C
            self.clin = 0
            self.row = 5
            self.play(0x1C)
            return
        if kc in (-5, 0x35):
            s = s8(self.sel)
            if s >= count:
                return
            qid = s16(self.src[s])
            self.out.append("CHECK %d" % qid)
            self.ck += 1
            self.ckid = qid
            flag = self.flag
            name = self.names[qid]
            text = name
            if flag != 0:
                idx = s16(self.sidx)
                if flag == 1:
                    required = s16(self.prog1[idx * 8 + 6])
                else:
                    required = s16(self.prog2[idx * 6 + 4])
                value = s16(self.sval)
                qid = s16(self.src[s])
                name = self.names[qid]
                if value < required:
                    if flag == 1:
                        off = s16(self.prog1[idx * 8 + 2])
                        condp = self.c1[off]
                    else:
                        off = s16(self.prog2[idx * 6 + 2])
                        condp = self.c2[off]
                    text = "%s|`1%s|( %d/%d )$" % (name, condp, value,
                                                   required)
                else:
                    text = "%s|`3-완료-$" % name
                self.text = text
            self.pia = qid * 0x31
            self.pib = self.color_of(qid)
            self.pistr = text
            self.pic = 0xFFF9D7
            self.pid = -1
            self.pie = 0x17
            self.out.append("POPUP %x %x %s %x %d %d" % (
                self.pia, self.pib, text, self.pic, self.pid, self.pie))
            self.pi += 1
            self.play(0x1B)
            return
        return

    # --- inGameMenuQuestBookTouch @0x33c54 ---
    def touch(self, x, y, ready):
        if ready:
            return
        sel_entry = self.sel
        if 10 <= x < 10 + 0x28 and 0x10A <= y < 0x10A + 0x28:
            if s8(self.sel) > 5:
                self.sel = (self.sel - 6) & 0xFF
            return
        if 0xD7 <= x < 0xD7 + 0x28 and 0x10A <= y < 0x10A + 0x28:
            count = s16(self.total)
            pages = self.pages(count)
            if s8(self.sel) + 6 < pages * 6:
                self.sel = (self.sel + 6) & 0xFF
            return
        for i in range(6):
            ry = 0x36 + i * 0x25
            if not (0x14 <= x < 0x14 + 0xDC and ry <= y < ry + 0x21):
                continue
            qid = s16(self.src[i])
            if qid < 0:
                return
            self.row = i
            self.sel = (i + cdiv(s8(sel_entry), 6) * 6) & 0xFF
            return
        if (self.scrw - 0x28) <= x < self.scrw and 0 <= y < 0x28:
            self.out.append("SGM %d" % 4)
            self.gm = 4
            self.out.append("CHANGE %d %d" % (0x1C, 0))
            self.cc += 1
            self.clst = 0x1C
            self.clin = 0
            self.row = 6
            self.play(0x1C)

    # --- drawInGameMenuQuestBook @0x34144 ---
    def draw(self):
        count = s16(self.total)
        pages = cdiv(count, 6)
        sel = s8(self.sel)
        page = cdiv(sel, 6)
        rem = cmod(sel, 6)
        if cmod(count, 6) > 0:
            pages += 1
        self.out.append("B 0 0 %d %d 0 2" % (self.scrw, self.scrh))
        self.out.append("W 4 4 70 0 17")
        self.out.append("C 94a6c4")
        self.out.append("FT 2")
        self.out.append("T KEY_STR_94 39 14 4")
        self.out.append("FT 1")
        self.out.append("C 313958")
        self.out.append("F %d 40 %d %d 313958 2" % (
            self.screa + 10, (self.scrw >> 1) - 0x14, self.scrh - 0x41))
        base = page * 6
        for i in range(6):
            y = 0x37 + i * 0x25
            self.out.append("C 233145")
            self.out.append("F 20 %d 220 21 233145 2" % y)
            if i == rem:
                self.out.append("C 4263a6")
                self.out.append("F 20 %d 220 21 4263a6 2" % y)
            if base + i < count:
                rid = s16(self.src[base + i])
                if rid >= 0:
                    self.out.append("C %x" % self.color_of(rid))
                    self.out.append("S %s 130 %d 1" % (
                        self.pop[rid], y + 3))
        if sel < count:
            x2 = self.screa + (self.screa >> 1)
            w2 = (self.scrw >> 1) - 0x50
            qid = s16(self.src[sel])
            self.out.append("CHECK %d" % qid)
            self.ck += 1
            self.ckid = qid
            c = self.color_of(qid)
            self.out.append("D %s %d 60 %d 5 1 %x" % (
                self.pop[qid], x2, w2, c))
            flag = self.flag
            if flag == 0:
                buf = self.names[qid]
            else:
                idx = s16(self.sidx)
                if flag == 1:
                    required = s16(self.prog1[idx * 8 + 6])
                else:
                    required = s16(self.prog2[idx * 6 + 4])
                value = s16(self.sval)
                s1 = self.locs.get(self.names[qid], self.names[qid])
                if value < required:
                    if flag == 1:
                        off = s16(self.prog1[idx * 8 + 2])
                        condp = self.c1[off]
                    else:
                        off = s16(self.prog2[idx * 6 + 2])
                        condp = self.c2[off]
                    s2 = self.locs.get(condp, condp)
                    buf = "%s\n%s\n ( %d/%d )" % (s1, s2, value, required)
                else:
                    s2 = self.locs.get("KEY_STR_2025", "KEY_STR_2025")
                    buf = "%s\n%s" % (s1, s2)
                self.text = buf
            self.out.append("D %s %d 100 %d 5 1 fff9d7" % (
                buf.replace("\n", "~"), x2, w2))
        dx = pages * -4 + 0x82
        npages = 1 if pages == 0 else pages
        cur = cdiv(sel, 6)
        dots = self.imgs[4]
        cx = dx
        for k in range(npages):
            active = cur == k
            px = dx + k * 10 if active else cx
            off = 6 if active else 0
            self.out.append("SI %d 283 6 6 %x %d 0 0 1" % (px, dots, off))
            cx += 10
        self.out.append("I %x 30 286 4 1" % self.imgs[0x26])
        self.out.append("I %x 235 286 4 1" % self.imgs[0x27])

    # --- comandos del driver ---
    def cmd(self, t):
        op = t[0]
        if op == "total":
            self.total = int(t[1], 0) & 0xFFFF
        elif op == "lsrc":
            self.src[int(t[1])] = int(t[2], 0) & 0xFFFF
        elif op == "sel":
            self.sel = int(t[1], 0) & 0xFF
        elif op == "row":
            self.row = int(t[1], 0) & 0xFF
        elif op == "flag":
            self.flag = int(t[1], 0) & 0xFFFF
        elif op == "sidx":
            self.sidx = int(t[1], 0) & 0xFFFF
        elif op == "sval":
            self.sval = int(t[1], 0) & 0xFFFF
        elif op == "comp":
            self.comp[int(t[1])] = int(t[2], 0) & 0xFF
        elif op == "prog1":
            i = int(t[1])
            self.prog1[i * 8 + 2] = int(t[2], 0) & 0xFF
            self.prog1[i * 8 + 3] = (int(t[2], 0) >> 8) & 0xFF
            self.prog1[i * 8 + 6] = int(t[3], 0) & 0xFF
            self.prog1[i * 8 + 7] = (int(t[3], 0) >> 8) & 0xFF
        elif op == "prog2":
            i = int(t[1])
            self.prog2[i * 6 + 2] = int(t[2], 0) & 0xFF
            self.prog2[i * 6 + 3] = (int(t[2], 0) >> 8) & 0xFF
            self.prog2[i * 6 + 4] = int(t[3], 0) & 0xFF
            self.prog2[i * 6 + 5] = (int(t[3], 0) >> 8) & 0xFF
        elif op == "name":
            self.names[int(t[1])] = t[2]
        elif op == "pop":
            self.pop[int(t[1])] = t[2]
        elif op == "c1":
            self.c1[int(t[1])] = t[2]
        elif op == "c2":
            self.c2[int(t[1])] = t[2]
        elif op == "scr":
            self.scrw, self.scrh, self.screa = (int(v) for v in t[1:4])
        elif op == "tx":
            self._tx = (int(t[1]), int(t[2]), int(t[3]))
        elif op == "kc":
            self.kc = int(t[1], 0)
        elif op == "bk":
            self.bk = int(t[1])
        elif op == "loc":
            self.locs[t[1]] = t[2]
        elif op == "img":
            self.imgs[int(t[1], 0)] = int(t[2], 16)
        elif op == "key":
            self.key()
        elif op == "touch":
            x, y, ready = self._tx
            self.touch(x, y, ready)
        elif op == "draw":
            self.draw()
        elif op == "dump":
            self.out.append("sel %d" % self.sel)
            self.out.append("row %d" % self.row)
            self.out.append("buf %s" % self.text.replace("\n", "~"))
            self.out.append("pc %d %d %d" % (self.pc, self.plid, self.plfl))
            self.out.append("cc %d %d %d" % (self.cc, self.clst, self.clin))
            self.out.append("gm %d" % self.gm)
            self.out.append("ck %d %d" % (self.ck, self.ckid))
            self.out.append("pi %d %x %x %s %x %d %d" % (
                self.pi, self.pia, self.pib, self.pistr, self.pic, self.pid,
                self.pie))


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
                         os.path.join(TESTS, "questbookui_golden.c"),
                         os.path.join(SRC, "questbookui.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: key -2/0x38 (cursor+1, strb incondicional + clamp pages*5).
    ok = run_case("down_clamp", [
        "total 7", "lsrc 0 3", "sel 9", "kc -2", "key", "dump",
        "sel 0", "kc 0x38", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S2: key -1/0x32 (cursor-1 solo si 0 < (s8)sel; 0x80 es s8 negativo).
    ok = run_case("up_edge", [
        "total 7", "sel 5", "kc -1", "key", "dump",
        "sel 0", "key", "dump",
        "sel 128", "key", "dump",
        "sel 3", "kc 0x32", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S3: hallazgo kc -3 = cursor-5 (misma rama que 0x34).
    ok = run_case("kc_minus3", [
        "total 7", "sel 7", "kc -3", "key", "dump",
        "sel 3", "key", "dump",
        "sel 9", "kc 0x34", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S4: key -4/0x36 (cursor+5 solo si (s8)sel+5 < pages*5).
    ok = run_case("pgdn", [
        "total 7", "sel 0", "kc -4", "key", "dump",
        "sel 6", "kc 0x36", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S5: volver (-0x10 y 0x30): CHANGE 28 0 + row 5 + PLAY 28.
    ok = run_case("back", [
        "total 7", "kc -0x10", "key", "dump",
        "kc 0x30", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S6: bKey 0 -> toda la funcion retorna sin efecto.
    ok = run_case("bk0", [
        "total 7", "bk 0", "sel 4", "kc -2", "key", "dump"], Mirror(),
        checks)
    if not ok:
        return 1

    # S7: seleccion flag 0 (texto = nombre; color por completed).
    ok = run_case("sel_flag0", [
        "total 7", "lsrc 0 3", "lsrc 1 5", "name 3 QUEST_EXP_3",
        "name 5 QUEST_EXP_5", "pop 3 KEY_STR_1623", "pop 5 KEY_STR_1625",
        "comp 3 1", "sel 0", "kc -5", "key", "dump",
        "sel 1", "kc 0x35", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S8: seleccion flag 1 en progreso (fmt KEY_PROG con cond1) + gate
    # (s8)sel >= count.
    ok = run_case("sel_prog1", [
        "total 7", "lsrc 0 3", "name 3 Q3", "pop 3 P3",
        "flag 1", "sidx 2", "sval 4", "prog1 2 5 10", "c1 5 KEY_STR_261",
        "sel 0", "kc -5", "key", "dump",
        "sel 7", "kc -5", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S9: seleccion flag 2 completado (fmt KEY_DONE; color completada) y
    # flag 2 en progreso con cond2.
    ok = run_case("sel_flag2", [
        "total 7", "lsrc 0 3", "name 3 Q3", "pop 3 P3",
        "flag 2", "sidx 1", "sval 12", "prog2 1 3 10",
        "c2 3 KEY_STR_753", "sel 0", "kc -5", "key", "dump",
        "sval 2", "kc -5", "key", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S10: touch flechas prev/next (clamps (s8) con pages*6), fila valida,
    # fila con id<0, miss total y cierre.
    ok = run_case("touch_nav", [
        "total 7", "lsrc 0 3", "lsrc 1 5", "scr 480 320 320",
        "sel 8", "tx 20 266 1", "touch", "dump",
        "tx 215 266 1", "touch", "dump",
        "tx 100 100 1", "touch", "dump",
        "tx 20 60 1", "touch", "dump",
        "tx 100 100 0", "touch", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S11: touch cierre (SGM 4 + CHANGE + row 6 + PLAY) y ready=1 no-op.
    ok = run_case("touch_close", [
        "total 7", "scr 480 320 320",
        "tx 460 10 1", "touch", "dump",
        "tx 460 10 0", "touch", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S12: draw pagina 0 con 7 quests (highlight fila 0, colores, dots x2).
    ok = run_case("draw_p0", [
        "total 7", "lsrc 0 3", "lsrc 1 5", "lsrc 2 8", "comp 3 1",
        "pop 3 KEY_STR_1623", "pop 5 KEY_STR_1625", "pop 8 KEY_STR_1628",
        "img 4 0xabcd", "img 0x26 0x11aa", "img 0x27 0x11bb",
        "sel 0", "flag 0", "draw", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S13: draw sel en pagina 1 (rem 2, highlight fila 2, dots activos k=1)
    # y detalle flag 1 en progreso con locs.
    ok = run_case("draw_p1_prog", [
        "total 7", "lsrc 0 3", "lsrc 1 5", "lsrc 2 8", "lsrc 3 9",
        "lsrc 4 10", "lsrc 5 11", "lsrc 6 12",
        "pop 3 P3", "pop 5 P5", "pop 8 P8", "pop 9 P9", "pop 10 P10",
        "pop 11 P11", "pop 12 P12",
        "name 12 QUEST_EXP_12", "c1 4 COND4",
        "flag 1", "sidx 4", "sval 3", "prog1 4 4 9",
        "loc QUEST_EXP_12 Nombre12", "loc COND4 Cond4",
        "img 4 0xabcd", "img 0x26 0x11aa", "img 0x27 0x11bb",
        "sel 8", "draw", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S14: draw flag 2 completado (KEY_STR_2025, fmt2), count 0 (npages 1,
    # sin detalle ni filas de texto) y sel fuera de count.
    ok = run_case("draw_flag2_empty", [
        "total 7", "lsrc 0 3", "name 3 Q3", "pop 3 P3",
        "flag 2", "sidx 1", "sval 9", "prog2 1 3 8",
        "img 4 0xabcd", "img 0x26 0x11aa", "img 0x27 0x11bb",
        "sel 0", "draw", "dump",
        "total 0", "draw", "dump",
        "total 7", "sel 9", "draw", "dump"], Mirror(), checks)
    if not ok:
        return 1

    # S15: quirk del clamp de teclado (pages*5) vs touch (pages*6):
    # total 7 -> pages 2; teclado no pasa de sel 9, touch si llega a 12.
    ok = run_case("quirk_5_vs_6", [
        "total 7", "lsrc 6 12", "scr 480 320 320",
        "sel 9", "kc -2", "key", "dump",
        "tx 215 266 1", "touch", "dump"], Mirror(), checks)
    if not ok:
        return 1

    print("questbookui golden: %d casos OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
