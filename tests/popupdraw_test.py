#!/usr/bin/env python3
"""Golden de popupdraw.c (drawSimplePopup @0x278b8 / drawMutiBoxPopup
@0x27910). El espejo se calcula desde el asm (capstone). Compila
tests/popupdraw_golden.c + popupdraw.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/popupdraw_golden_bin"

sys.path.insert(0, TESTS)


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


class Mirror:
    def __init__(self):
        self.area = [0] * 14
        self.touchrec = [0] * 0x11   # record 0x1066d0 (u97)
        self.tflag = 0               # 0x1066b4
        self.targ = 0                # 0x10edf1
        self.p2 = 0
        self.p4 = 0
        self.half = 0
        self.p5 = 0
        self.flag = 0
        self.key = 0
        self.ptype = 0
        self.psa = 0
        self.psb = 0
        self.tick = 0
        self.mainf = {}
        self.tbl = {}
        self.arrp = {}
        self.log = []
        self.out = []

    def simple(self):
        a = self.area
        self.log.append("BG OK")
        h10 = a[4]           # area[0x10] -> indice 4
        self.log.append("h %d" % (h10 - 0x14))
        y = a[1] - self._asr(a[5], 3) - self.half
        self.log.append("D %d %d %d %d %d %d" % (
            a[0], y, h10 - 0x28, 5, 1, self.p4))

    def mutibox(self):
        a = self.area
        self.log.append("BG OK")
        if self.p2 != -1:
            self.log.append("C %d" % self.p2)
            self.log.append("S %d %d %d" % (a[0], a[3] + 0xC, 1))
        h10 = a[4]
        self.log.append("h %d" % (h10 - 0xF))
        y = a[1] - self.half - 0x1E
        self.log.append("D %d %d %d %d %d %d" % (
            a[0], y, h10 - 0x1E, 3, 1, self.p4))

    def basebg(self):
        a = self.area
        self.log.append("B %d %d %d %d %d %d" % (
            a[2], a[3], a[4], a[5], 0, 1))
        self.log.append("W %d %d %d %d %d" % (a[6], a[7], a[12], 0, 0x10))
        self.log.append("A %d %d %d %d %d %d %d" % (
            self._asr(a[12], 1) + a[6], self._asr(a[13], 1) + a[7],
            4, 0, 1, 0, 0))

    def question(self):
        a = self.area
        self.log.append("X 0")
        self.log.append("B %d %d %d %d %d %d" % (
            a[2], a[3], a[4], a[5], 0, 1))
        h10 = a[4]
        self.log.append("h %d" % (h10 - 0x14))
        y = a[1] - self._asr(a[5], 3) - self.half - 5
        self.log.append("D %d %d %d %d %d %d" % (
            a[0], y, h10 - 0x28, 3, 1, self.p4))
        self.log.append("W %d %d %d %d %d" % (a[8], a[9], a[12], 0, 0x10))
        self.log.append("W %d %d %d %d %d" % (a[10], a[11], a[12], 0, 0x10))
        self.log.append("A %d %d %d %d %d %d %d" % (
            self._asr(a[12], 1) + a[8], self._asr(a[13], 1) + a[9],
            4, 0, 1, 0, 0))
        self.log.append("A %d %d %d %d %d %d %d" % (
            self._asr(a[12], 1) + a[10], self._asr(a[13], 1) + a[11],
            4, 0, 1, 0, 0))

    # --- drawImagePopup @0x2797c ---
    def image(self):
        a = self.area
        self.basebg()
        if self.p2 != -1:
            self.log.append("C %d" % self.p2)
            self.log.append("S %d %d %d" % (a[0], a[3] + 0xF, 1))
        y = a[1] + self._asr(a[5], 4) - 0x23
        self.log.append("C %d" % self.p4)
        self.log.append("S %d %d %d" % (a[0], y, 1))
        p5 = s16(self.p5)
        if p5 == -1:
            return
        y2 = a[1] + self._asr(a[5], 4)
        self.log.append("G %d %d %d %d %d" % (
            self.mainf.get(0x8C, 0), a[0], y2, 4, 0))
        if p5 == 2000:
            self.log.append("G %d %d %d %d %d" % (
                self.mainf.get(0xAC, 0), a[0], y2, 4, 0))
            return
        e3 = s8(self.tbl.get((p5, 3), 0))
        e8 = s8(self.tbl.get((p5, 8), 0))
        self.log.append("U %d %d %d %d %d %d %d %d %d" % (
            a[0], y2, 0x12, 0x12, self.arrp.get(e8, 0),
            e3 * 0x12, 0, 4, 0))

    # --- drawProcessingPopup @0x27c34 ---
    def processing(self, text, with_ani):
        h, v = self.psa, self.psb
        self.log.append("B %d %d %d %d %d %d" % (
            h - 0x50, v - 0x3A, 0xA0, 0x75, 0, 1))
        if text is not None:
            t = self.tick & 3
            c3 = " " if t == 0 else "."
            c4 = " " if t in (0, 1) else "."
            c5 = " " if t == 2 else "."
            self.log.append("C %d" % 0xFF7E69)
            self.log.append("S %d %d %d" % (h + 5, v - 0xF, 4))
        if with_ani != 0:
            self.log.append("N %d %d" % (h, v + 0x19))

    # --- totalPopupKey @0x2b294 / drawBasePopup @0x2b2d8 ---
    def total_key(self):
        if self.flag == 0:
            return 0
        if self.key in (0x30, 0x35, -5, -0x10):
            self.log.append("T0")
            return 1
        return 0

    def tail(self):
        # totalPopupTouch @0x27a78 con la cadena real (u97):
        # readyTouchPress @0x22d60 -> hit @0x22fac -> pressTouchKeyEvent
        # @0x22f88 (flag 0, key -5).
        if self.touchrec[0x10] == 0:
            tx = int.from_bytes(bytes(self.touchrec[0:4]), 'little', signed=True)
            ty = int.from_bytes(bytes(self.touchrec[4:8]), 'little', signed=True)
            a = self.area
            if a[6] <= tx <= a[6] + a[12] and a[7] <= ty <= a[7] + a[13]:
                if self.tflag == 0:
                    self.tflag, self.targ = 1, -5
        return self.total_key()

    def base(self):
        t = self.ptype
        if t == 0:
            self.out.append("rb=0")
            return
        self.log.append("X 0")
        if t == 1:
            self.simple()
            self.out.append("rb=%d" % self.tail())
            return
        if t in (2, 0x17):
            self.mutibox()
        elif t == 3:
            self.image()
            self.out.append("rb=%d" % self.tail())
            return
        if t <= 0x17 and ((1 << t) & 0x80000E):
            self.out.append("rb=%d" % self.tail())
            return
        self.out.append("rb=0")

    @staticmethod
    def _asr(v, n):
        return v >> n if v >= 0 else -(((-v - 1) >> n) + 1)

    def cmd(self, tokens):
        c = tokens[0]
        if c == "setarea":
            i, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= i < 14:
                self.area[i] = v
        elif c == "p2":
            self.p2 = int(tokens[1], 0)
        elif c == "p4":
            self.p4 = int(tokens[1], 0)
        elif c == "half":
            self.half = int(tokens[1], 0)
        elif c == "p5":
            self.p5 = int(tokens[1], 0)
        elif c == "mainf":
            self.mainf[int(tokens[1], 0)] = int(tokens[2], 0)
        elif c == "tbl":
            i = int(tokens[1])
            self.tbl[(i, 3)] = int(tokens[2], 0) & 0xFF
            self.tbl[(i, 8)] = int(tokens[3], 0) & 0xFF
        elif c == "arrp":
            self.arrp[int(tokens[1])] = int(tokens[2], 0)
        elif c == "flag":
            self.flag = int(tokens[1], 0) & 0xFF
        elif c == "keyv":
            self.key = int(tokens[1], 0)
        elif c == "tready":
            self.touchrec[0x10] = int(tokens[1], 0) & 0xFF
        elif c == "treci":
            o = int(tokens[1], 0)
            v = int(tokens[2], 0)
            self.touchrec[o:o + 4] = list(v.to_bytes(4, 'little', signed=True))
        elif c == "tflag":
            self.tflag = int(tokens[1], 0) & 0xFF
        elif c == "targ":
            self.targ = int(tokens[1], 0)
        elif c == "tdump":
            self.out.append("tf=%d ta=%d" % (self.tflag, self.targ))
        elif c == "ptype":
            self.ptype = int(tokens[1], 0)
        elif c == "procscr":
            self.psa = int(tokens[1], 0)
            self.psb = int(tokens[2], 0)
        elif c == "tick":
            self.tick = int(tokens[1], 0)
        elif c == "procpop":
            s = None if tokens[1] == "--" else tokens[1]
            self.processing(s, int(tokens[2]))
        elif c == "base":
            self.base()
        elif c == "basebg":
            self.basebg()
        elif c == "simple":
            self.simple()
        elif c == "mutibox":
            self.mutibox()
        elif c == "question":
            self.question()
        elif c == "image":
            self.image()
        elif c == "dump":
            self.out.extend(self.log)
            self.log = []


def run_case(name, lines, m, checks):
    inp = "\n".join(lines) + "\ndump\n"
    r = subprocess.run([BIN], input=inp, capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    m.out = exp
    for ln in lines:
        m.cmd(ln.split())
    m.cmd(["dump"])
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "popupdraw_golden.c"),
                         os.path.join(SRC, "popupdraw.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]
    base = ["setarea 0 0x1e", "setarea 1 0xdc", "setarea 3 0x82",
            "setarea 4 0xf0", "setarea 5 0xb4", "p4 0x2a", "half 7"]

    # S1: drawSimplePopup con area tipica (setPopupPos ya escrito).
    ok = run_case("simple", base + ["simple"], Mirror(), checks)
    if not ok:
        return 1

    # S2: drawSimplePopup con area[0x14] negativo (asr aritmetico).
    ok = run_case("simple_neg", base + [
        "setarea 5 -16", "setarea 1 5", "simple"], Mirror(), checks)
    if not ok:
        return 1

    # S3: drawMutiBoxPopup con p2 >= 0 (side-effect + draw_string).
    ok = run_case("mutibox_full", base + ["p2 5", "mutibox"], Mirror(),
                  checks)
    if not ok:
        return 1

    # S4: drawMutiBoxPopup con p2 == -1 (sin side-effect ni draw_string).
    ok = run_case("mutibox_skip", base + ["p2 -1", "mutibox"], Mirror(),
                  checks)
    if not ok:
        return 1

    # S5: half = 0 y valores de area en los limites del setPopupPos.
    ok = run_case("edges", base + [
        "half 0", "setarea 1 0", "setarea 5 0x7fffffff", "p2 0",
        "mutibox", "simple"], Mirror(), checks)
    if not ok:
        return 1

    # S6: secuencia simple + mutibox (log acumulado).
    ok = run_case("both", base + ["p2 3", "simple", "mutibox"], Mirror(),
                  checks)
    if not ok:
        return 1

    # S7: drawSimpleBaseBGPopup con area del setPopupPos real.
    ok = run_case("basebg", base + ["setarea 12 0x50", "setarea 13 0x16",
                                    "basebg"], Mirror(), checks)
    if not ok:
        return 1

    # S8: basebg con area[0x30]/area[0x34] negativos (asr).
    ok = run_case("basebg_neg", base + [
        "setarea 12 -9", "setarea 13 -1", "setarea 6 0x28",
        "setarea 7 0x5a", "basebg"], Mirror(), checks)
    if not ok:
        return 1

    # S9: drawQuestionPopup con area tipica (YES/NO centrados).
    ok = run_case("question", base + ["setarea 8 0x1c", "setarea 9 0x9a",
                                      "setarea 10 0xc8", "setarea 11 0x9a",
                                      "setarea 12 0x50",
                                      "setarea 13 0x16", "question"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S10: drawQuestionPopup con area[0x14] negativo y half 0 (asr + -5).
    ok = run_case("question_neg", base + [
        "half 0", "setarea 5 -16", "setarea 1 5", "question"],
        Mirror(), checks)
    if not ok:
        return 1

    # S11: drawImagePopup con p2 >= 0, p5 con entrada de tabla y array.
    ok = run_case("image", base + ["p2 5", "setarea 8 0x1c",
                                   "mainf 0x8c 0x77", "p5 2",
                                   "tbl 2 3 2", "arrp 2 0x4242",
                                   "image"], Mirror(), checks)
    if not ok:
        return 1

    # S12: drawImagePopup con p5 == 2000 (segundo GRP_DrawImage).
    ok = run_case("image_2000", base + ["p2 -1", "p5 2000",
                                        "mainf 0x8c 0x11",
                                        "mainf 0xac 0x22",
                                        "image"], Mirror(), checks)
    if not ok:
        return 1

    # S13: drawImagePopup con p5 == -1 (sin draws GRP).
    ok = run_case("image_skip", base + ["p5 -1", "image"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S14: drawImagePopup con area[0x14] negativo, entry[3] con signo
    # (0xfb -> -5) y entry[8] positivo (s8 en el offset, no en el idx).
    ok = run_case("image_neg", base + ["setarea 5 -32", "p5 1",
                                       "tbl 1 0xfb 3",
                                       "arrp 3 0x777", "image"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S15: drawBasePopup t=1 (simple) con accept 0x30 -> rb=1.
    ok = run_case("base_t1", base + ["flag 1", "keyv 0x30", "ptype 1",
                                     "base"], Mirror(), checks)
    if not ok:
        return 1

    # S16: drawBasePopup t=2 y t=0x17 (mutibox + mascara) y t=3 (image).
    ok = run_case("base_t2_t17_t3", base + [
        "flag 1", "p2 3", "ptype 2", "base",
        "ptype 0x17", "base", "ptype 3", "p5 1", "mainf 0x8c 0x9",
        "tbl 1 0 1", "arrp 1 0x31", "base"], Mirror(), checks)
    if not ok:
        return 1

    # S17: drawBasePopup t=0, t>0x17 y mascara falla; key invalida.
    ok = run_case("base_zero", base + [
        "ptype 0", "base", "ptype 0x18", "base", "ptype 5", "base",
        "flag 1", "keyv 0x36", "ptype 1", "base"], Mirror(), checks)
    if not ok:
        return 1

    # S18: totalPopupKey con gate 0 (rb=0 aunque dibuje) y key -5/-0x10.
    ok = run_case("base_gate", base + [
        "flag 0", "ptype 1", "half 3", "base",
        "flag 1", "keyv -5", "base", "keyv -0x10", "base",
        "keyv 0x35", "base", "keyv 0", "base"], Mirror(), checks)
    if not ok:
        return 1

    # S19: drawProcessingPopup con texto, tick 1..4 (puntos) y ani.
    ok = run_case("proc", ["procscr 0x1e0 0x2a0", "tick 1",
                           "procpop HOLA 0", "tick 2", "procpop HOLA 0",
                           "tick 3", "procpop HOLA 0", "tick 4",
                           "procpop HOLA 1", "tick 7", "procpop -- 1"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S20: drawProcessingPopup sin texto (solo box + ani opcional).
    ok = run_case("proc_notext", ["procscr 0x140 0x1e0",
                                  "procpop -- 0",
                                  "procpop -- 1"], Mirror(), checks)
    if not ok:
        return 1

    # S21 (u97): totalPopupTouch via base t=1: hit centro -> tflag 1,
    # targ -5; tdump visible.
    ok = run_case("touch_hit", base + [
        "ptype 1", "flag 0", "half 3",
        "treci 0 5", "treci 4 5",
        "setarea 6 0", "setarea 7 0", "setarea 12 10", "setarea 13 10",
        "base", "tdump"], Mirror(), checks)
    if not ok:
        return 1

    # S22 (u97): ready (trec[0x10] != 0) -> sin efecto.
    ok = run_case("touch_ready", base + [
        "ptype 1", "flag 0", "half 3",
        "tready 1", "treci 0 5", "treci 4 5",
        "setarea 6 0", "setarea 7 0", "setarea 12 10", "setarea 13 10",
        "base", "tdump"], Mirror(), checks)
    if not ok:
        return 1

    # S23 (u97): fuera de zona (x > zx+w) + borde inclusivo (tx == zx+w)
    # y flag pre-fijado (arg intacto).
    ok = run_case("touch_out_border", base + [
        "ptype 1", "flag 0", "half 3",
        "treci 0 11", "treci 4 5",
        "setarea 6 0", "setarea 7 0", "setarea 12 10", "setarea 13 10",
        "base", "tdump",
        "tflag 0", "targ 0", "treci 0 10", "base", "tdump",
        "tflag 0", "targ 0", "treci 0 5", "tflag 1", "targ 42",
        "base", "tdump"], Mirror(), checks)
    if not ok:
        return 1

    # --------------------------------- drawProcessingAni 0x61c98 (u329)
    # Espejo capstone: spinner de 12 tiles 4x4 en anillo (tablas A/B en
    # rodata 0x77900/0x77930), contador g_nGameCounter % 0x18 / 2 y
    # re-draw de 7 tiles con GRP_SetAlpha(C[i]) rotando (i+half)%12.
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    from elfread import Elf
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
    import struct as _s

    elf = Elf()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    md.skipdata = True
    code = elf.read(0x61C98, 260)
    insns = {i.address: i for i in md.disasm(code, 0x61C98)}

    def mn(addr, m, ops=None):
        ins = insns[addr]
        assert ins.mnemonic == m, (hex(addr), ins.mnemonic, ins.op_str)
        if ops is not None:
            assert ins.op_str == ops, (hex(addr), ins.op_str)
        checks[0] += 1

    def word_at(vaddr):
        return _s.unpack("<i", elf.read(vaddr, 4))[0]

    # GOT slots: contador g_nGameCounter y struct baseImg
    assert _s.unpack("<I", elf.read(0x61D8C, 4))[0] == 0x15C4C   # base tablas
    assert _s.unpack("<I", elf.read(0x61D94, 4))[0] == 0x1755A
    assert _s.unpack("<I", elf.read(0x61D90, 4))[0] == 0x175CA
    assert elf.word(0x1755A + 0x61CF6) == 0x1EA100, "g_nGameCounter"
    assert elf.word(0x175CA + 0x61CF2) == 0x11C7B4, "baseImg"
    checks[0] += 6

    # tablas rodata (base 0x778F4 = 0x15c4c + pc 0x61ca8)
    A = [word_at(0x77900 + 4 * i) for i in range(12)]
    B = [word_at(0x77930 + 4 * i) for i in range(12)]
    C = [word_at(0x77960 + 4 * i) for i in range(7)]
    assert A == [0, 6, 10, 12, 10, 6, 0, -6, -10, -12, -10, -6]
    assert B == [-12, -10, -6, 0, 6, 10, 12, 10, 6, 0, -6, -10]
    assert C == [25, 51, 102, 127, 153, 204, 255]
    checks[0] += 3

    # half = (g_nGameCounter % 0x18) / 2 (idivmod blx 0x6ea94 @0x61cf8)
    mn(0x61CE6, "movs", "r1, #0x18")
    mn(0x61CF8, "blx", None)
    assert insns[0x61CF8].op_str.startswith("#0x6ea94")
    mn(0x61CFC, "lsrs", "r3, r1, #0x1f")
    mn(0x61D02, "asrs", "r1, r1, #1")

    # loop 1: 12 tiles (r5 paso 4, cmp 0x30) GRP_DrawSubImage 0x69618
    mn(0x61D08, "ldr", "r0, [r5, r3]")
    mn(0x61D10, "ldr", "r3, [r4, #0x54]")
    mn(0x61D12, "subs", "r0, r6, r0")
    mn(0x61D22, "subs", "r1, r6, r1")
    mn(0x61D2A, "adds", "r5, r5, r7")
    mn(0x61D34, "cmp", "r5, #0x30")
    mn(0x61D36, "bne", None)
    assert insns[0x61D30].op_str.startswith("#0x69618")
    mn(0x61D30, "bl", None)

    # GRP_SetColor 0x69228(0x889188)
    assert word_at(0x61D98) == 0x889188
    mn(0x61D3A, "bl", None)
    assert insns[0x61D3A].op_str.startswith("#0x69228")

    # loop 2: 7 tiles (cmp 7), k = (i + half) % 0xc, SetAlpha(C[i]) 0x69230
    mn(0x61D42, "movs", "r1, #0xc")
    mn(0x61D44, "adds", "r0, r4, r5")
    mn(0x61D46, "blx", None)
    assert insns[0x61D46].op_str.startswith("#0x6ea94")
    mn(0x61D54, "bl", None)
    assert insns[0x61D54].op_str.startswith("#0x69230")
    mn(0x61D66, "ldr", "r3, [r6, #0x54]")
    mn(0x61D6A, "adds", "r4, #1")
    mn(0x61D82, "cmp", "r4, #7")
    mn(0x61D84, "bne", None)
    mn(0x61D7E, "bl", None)
    assert insns[0x61D7E].op_str.startswith("#0x69618")

    print("popupdraw_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
