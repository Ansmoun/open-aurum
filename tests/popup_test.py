#!/usr/bin/env python3
"""Golden de popup.c (cluster de popups). El espejo se calcula desde el
asm (capstone 0x277bc..0x2785c, 0x29e14..0x29e96, 0x2b334..0x2b394,
0x4b440..0x4b482). Los hooks del PopupEnv se cuentan igual que en el
driver C (btn/draw/dead/strln/ncnt/nidx/gp/na). Compila
tests/popup_golden.c + popup.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/popup_golden_bin"

sys.path.insert(0, TESTS)


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v >= 0x80000000 else v


INFO = 0x40  # info = base+0x40; next-step byte = base[0]


class Mirror:
    def __init__(self):
        self.base = bytearray(0x40 + 0x300)
        self.area = bytearray(0x40)
        self.clr1 = bytearray(0x18)
        self.clr2 = bytearray(0x24)
        self.proc = 0
        self.type_g = 0
        self.b11c3fa = 0
        self.scr_a = 0
        self.scr_b = 0
        self.ht = [0, 0, 0, 0]
        self.drawflag = 0
        self.keyg = 0
        self.toast = 0
        self.btn_v = self.btn_n = self.draw_v = self.draw_n = 0
        self.dead_n = 0
        self.strln_len = self.strln_w = self.strln_n = 0
        self.ncnt_n = 0
        self.nidx_v = self.nidx_n = 0
        self.gp_v = self.gp_n = 0
        self.na_ret = self.na_n = 0
        self.out = []

    # --- helpers ---
    def rint(self, buf, off):
        return struct.unpack_from("<i", buf, off)[0]

    def wint(self, buf, off, v):
        struct.pack_into("<i", buf, off, s32(v))

    def cstr(self, off):
        end = self.base.index(0, off)
        return self.base[off:end].decode("latin-1")

    # --- setPopupPos @0x277fc ---
    def set_pos(self, param):
        a = self.area
        h, v = self.scr_a, self.scr_b
        mid = v - (param >> 1)
        self.wint(a, 0x10, 0xF0)
        self.wint(a, 0x14, param)
        self.wint(a, 0x08, h - 0x78)
        self.wint(a, 0x00, h)
        self.wint(a, 0x04, v)
        self.wint(a, 0x0C, mid)
        self.wint(a, 0x30, 0x50)
        self.wint(a, 0x34, 0x16)
        self.wint(a, 0x1C, mid + param - 0x21)
        self.wint(a, 0x18, h - 0x28)
        self.wint(a, 0x20, h - 0x50)
        self.wint(a, 0x28, h + 0xF)
        self.wint(a, 0x24, mid + param - 0x21)

    # --- setPopupType @0x29e14 ---
    def set_type(self, ty):
        h = 0xB4
        self.type_g = s32(ty)
        if 0 <= ty - 0x17 <= 3:
            h = self.ht[ty - 0x17]
        self.set_pos(h)
        if ty == 0xB or ty == 9 or 0x11 <= ty <= 0x13:
            self.btn_v, self.btn_n = 0, self.btn_n + 1
            self.draw_v, self.draw_n = 0x3E, self.draw_n + 1
        elif ty == 6:
            self.dead_n += 1
        elif ty == 0:
            self.b11c3fa = 0
        elif ty == 0x1A:
            self.strln_len = len(self.cstr(INFO + 0x88).encode("latin-1"))
            self.strln_w = self.rint(self.area, 0x10) - 0x14
            self.strln_n += 1
            self.ncnt_n += 1
            self.nidx_v, self.nidx_n = 0, self.nidx_n + 1

    # --- setPopupInfo @0x2b334 (escrituras en orden asm) ---
    def set_info(self, t1, p2, t2, p4, p5, ty):
        self.wint(self.base, INFO + 0, p2)
        if t1 is not None:
            if len(t1.encode("latin-1")) > 0x80:
                return
            b = t1.encode("latin-1") + b"\0"
            self.base[INFO + 4:INFO + 4 + len(b)] = b
        self.wint(self.base, INFO + 0x84, p4)
        if t2 is not None:
            if len(t2.encode("latin-1")) > 0x200:
                return
            b = t2.encode("latin-1") + b"\0"
            self.base[INFO + 0x88:INFO + 0x88 + len(b)] = b
        struct.pack_into("<h", self.base, INFO + 0x288, s16(p5))
        self.set_type(ty)

    # --- eventPopupKey @0x4b440 ---
    def event_key(self):
        if self.drawflag == 0:
            return
        key = self.keyg
        if key != -5 and key != 0x35:
            return
        self.na_n += 1
        if self.na_ret == 0:
            return
        self.set_type(0)
        self.gp_v, self.gp_n = 1, self.gp_n + 1
        if s16(self.toast) < 0:
            self.toast = 0x14

    # --- initPopupInfo @0x2cb30 ---
    def init(self):
        self.base[0:0x38] = bytes(0x38)
        self.base[INFO:INFO + 0x28C] = bytes(0x28C)
        self.clr1[:] = bytes(0x18)
        self.clr2[:] = bytes(0x24)
        self.set_type(0)
        self.proc = 0
        self.base[0] = 0

    def cmd(self, tokens):
        c = tokens[0]
        if c == "screen":
            self.scr_a = int(tokens[1], 0)
            self.scr_b = int(tokens[2], 0)
        elif c == "ht":
            i, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= i < 4:
                self.ht[i] = v & 0xFF
        elif c == "pos":
            self.set_pos(int(tokens[1], 0))
        elif c == "type":
            self.set_type(int(tokens[1], 0))
        elif c == "info":
            p2, p4, p5, ty = (int(tokens[1], 0), int(tokens[2], 0),
                              int(tokens[3], 0), int(tokens[4], 0))
            s1 = tokens[5] if len(tokens) > 5 else "--"
            s2 = tokens[6] if len(tokens) > 6 else "--"
            self.set_info(None if s1 == "--" else s1, p2,
                          None if s2 == "--" else s2, p4, s16(p5), ty)
        elif c == "next":
            # setPopupNextStepType @0x277d8 (popup.c): strb (u8)v en
            # info[-0x40] @0x277de.
            self.base[0] = int(tokens[1], 0) & 0xFF
        elif c == "gettype":
            # getPopupType @0x277c8 (popup.c): *type_global (ldr @0x277ce).
            self.out.append("GPT %d" % s32(self.type_g))
        elif c == "getnext":
            # getPopupNextStepType @0x277e8 (popup.c): (s8)info[-0x40]
            # (ldrb + lsls/asrs 0x18 @0x277ee..f2).
            b = self.base[0]
            self.out.append("GPN %d" % (b - 0x100 if b >= 0x80 else b))
        elif c == "flag":
            self.drawflag = int(tokens[1], 0) & 0xFF
        elif c == "keyv":
            self.keyg = int(tokens[1], 0)
        elif c == "toast":
            self.toast = int(tokens[1], 0) & 0xFFFF
        elif c == "nalert":
            self.na_ret = int(tokens[1], 0)
        elif c == "key":
            self.event_key()
        elif c == "clr":
            w, i, v = int(tokens[1]), int(tokens[2], 0), int(tokens[3], 0)
            if w == 1 and 0 <= i < 0x18:
                self.clr1[i] = v & 0xFF
            if w == 2 and 0 <= i < 0x24:
                self.clr2[i] = v & 0xFF
        elif c == "proc":
            # setProcessingType @0x27c10 (popup.c): *(u8*)proc_type =
            # (u8)v (strb @0x27c14).
            self.proc = int(tokens[1], 0) & 0xFF
        elif c == "procv":
            self.proc = int(tokens[1], 0) & 0xFF
        elif c == "init":
            self.init()
        elif c == "dump":
            self.out.append("T %d" % self.type_g)
            self.out.append("N %d" % (self.base[0] - 0x100
                                      if self.base[0] >= 0x80
                                      else self.base[0]))
            self.out.append("A " + " ".join(
                str(self.rint(self.area, i * 4)) for i in range(14)))
            self.out.append("I p2=%d t1=%s p4=%d t2=%s p5=%d" % (
                self.rint(self.base, INFO + 0),
                self.cstr(INFO + 4),
                self.rint(self.base, INFO + 0x84),
                self.cstr(INFO + 0x88),
                struct.unpack_from("<h", self.base, INFO + 0x288)[0]))
            self.out.append(
                "C btn=%d,%d draw=%d,%d dead=%d strln=%d,%d,%d"
                " ncnt=%d nidx=%d,%d gp=%d,%d na=%d,%d b=%d" % (
                    self.btn_v, self.btn_n, self.draw_v, self.draw_n,
                    self.dead_n, self.strln_len, self.strln_w,
                    self.strln_n, self.ncnt_n, self.nidx_v, self.nidx_n,
                    self.gp_v, self.gp_n, self.na_ret, self.na_n,
                    self.b11c3fa))
            self.out.append("Z %d %d" % (
                sum(1 for b in self.clr1 if b),
                sum(1 for b in self.clr2 if b)))
            self.out.append("P %d" % self.proc)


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


T1 = "texto_corto"
T2 = "descripcion_del_popup"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "popup_golden.c"),
                         os.path.join(SRC, "popup.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: set_pos con pantalla 640x480, param=0xb4.
    ok = run_case("pos_basic", [
        "screen 640 480", "pos 0xb4"], Mirror(), checks)
    if not ok:
        return 1

    # S2: set_pos con param=0 y param negativo (shift aritmetico).
    ok = run_case("pos_zero_neg", [
        "screen 400 240", "pos 0",
        "screen 400 240", "pos -7"], Mirror(), checks)
    if not ok:
        return 1

    # S3: set_type default (altura 0xb4) sin hooks, tipos 0xc/0x14/0x15.
    ok = run_case("type_plain", [
        "screen 640 480", "type 0xc",
        "type 0x14", "type 0x15"], Mirror(), checks)
    if not ok:
        return 1

    # S4: set_type 0x17..0x1a toma altura de la tabla (4 bytes).
    ok = run_case("type_table", [
        "screen 640 480",
        "ht 0 0x90", "ht 1 0x98", "ht 2 0xa0", "ht 3 0xa8",
        "type 0x17", "type 0x18", "type 0x19", "type 0x1a"], Mirror(), checks)
    if not ok:
        return 1

    # S5: set_type 0x16 no es de tabla (0x17..0x1a) -> 0xb4.
    ok = run_case("type_16", ["screen 640 480", "ht 0 0x90",
                              "type 0x16"], Mirror(), checks)
    if not ok:
        return 1

    # S6: botones (9, 0xb, 0x11, 0x12, 0x13) -> btn(0)+draw(0x3e).
    ok = run_case("type_buttons", [
        "screen 640 480",
        "type 9", "type 0xb", "type 0x11", "type 0x12", "type 0x13"],
        Mirror(), checks)
    if not ok:
        return 1

    # S7: tipo 6 -> setDeadServerTime.
    ok = run_case("type_dead", ["screen 640 480", "type 6"], Mirror(), checks)
    if not ok:
        return 1

    # S8: tipo 0 -> borra byte_11c3fa, sin otros hooks.
    ok = run_case("type_zero", [
        "screen 640 480", "type 6", "type 0"], Mirror(), checks)
    if not ok:
        return 1

    # S9: tipo 0x1a -> checkStringLineNum(info+0x88, 0xf0-0x14=0xdc).
    ok = run_case("type_1a", [
        "screen 640 480", "ht 3 0xa8",
        "info 5 7 -1 0x1a -- " + T2], Mirror(), checks)
    if not ok:
        return 1

    # S10: tipo 0x1a con text2 vacio (len 0).
    ok = run_case("type_1a_empty", [
        "screen 640 480", "type 0x1a"], Mirror(), checks)
    if not ok:
        return 1

    # S11: set_info feliz (t1/t2, p2/p4/p5/type).
    ok = run_case("info_ok", [
        "screen 640 480", "info 0x11 0x22 0x7fff 9 " + T1 + " " + T2],
        Mirror(), checks)
    if not ok:
        return 1

    # S12: set_info con t1/t2 NULL: p2/p4/p5 se escriben, textos intactos.
    ok = run_case("info_null", [
        "screen 640 480", "info 1 1 0x7fff 9 " + T1 + " " + T2,
        "info 2 3 5 0xc -- --"], Mirror(), checks)
    if not ok:
        return 1

    # S13: strlen(t1) == 0x80 exacto -> OK.
    ok = run_case("info_t1_128", [
        "screen 640 480",
        "info 1 2 3 9 " + ("x" * 0x80) + " --"], Mirror(), checks)
    if not ok:
        return 1

    # S14: strlen(t1) == 0x81 -> early return (solo p2 escrito).
    ok = run_case("info_t1_129", [
        "screen 640 480", "info 1 2 3 9 " + T1 + " " + T2,
        "info 9 8 7 6 " + ("y" * 0x81) + " zz"], Mirror(), checks)
    if not ok:
        return 1

    # S15: strlen(t2) == 0x200 exacto -> OK.
    ok = run_case("info_t2_512", [
        "screen 640 480",
        "info 1 2 3 9 -- " + ("z" * 0x200)], Mirror(), checks)
    if not ok:
        return 1

    # S16: strlen(t2) == 0x201 -> early return tras p2/t1/p4 (sin p5/type).
    ok = run_case("info_t2_513", [
        "screen 640 480", "info 1 2 3 9 " + T1 + " " + T2,
        "info 4 5 6 0xc ww " + ("w" * 0x201)], Mirror(), checks)
    if not ok:
        return 1

    # S17: next-step byte con signo (-3 -> 0xfd -> -3).
    ok = run_case("next_s8", [
        "next 5", "next -3", "next 0x7f", "next 0x80"], Mirror(), checks)
    if not ok:
        return 1

    # S18: eventPopupKey con draw_flag=0 -> nada.
    ok = run_case("key_flag0", [
        "keyv -5", "nalert 1", "key"], Mirror(), checks)
    if not ok:
        return 1

    # S19: eventPopupKey con key que no es -5 ni 0x35 -> nada.
    ok = run_case("key_bad", [
        "flag 1", "keyv 0", "nalert 1", "key",
        "keyv 0x34", "key", "keyv 5", "key"], Mirror(), checks)
    if not ok:
        return 1

    # S20: key=-5 y nextAlert()==0 -> llama nextAlert, nada mas.
    ok = run_case("key_na0", [
        "flag 1", "keyv -5", "nalert 0", "key"], Mirror(), checks)
    if not ok:
        return 1

    # S21: key=0x35, nextAlert()==1 -> type 0 + gamePlaying(1), toast>=0.
    ok = run_case("key_ok", [
        "screen 640 480", "flag 1", "keyv 0x35", "nalert 1",
        "toast 3", "key"], Mirror(), checks)
    if not ok:
        return 1

    # S22: toast negativo -> se restaura a 0x14.
    ok = run_case("key_toast", [
        "screen 640 480", "flag 1", "keyv -5", "nalert 1",
        "toast 0xffff", "key"], Mirror(), checks)
    if not ok:
        return 1

    # S23: toast 0x8000 (s16 negativo) -> restaurado; flag=0 no entra.
    ok = run_case("key_toast16", [
        "flag 1", "keyv 0x35", "nalert 1", "toast 0x8000", "key",
        "flag 0", "key"], Mirror(), checks)
    if not ok:
        return 1

    # S: initPopupInfo borra AREA/INFO/clr1/clr2 y resetea type/next/proc.
    ok = run_case("init", [
        "pos 0xdc", "info 7 9 3 2 HOLA MUNDO", "next 5",
        "clr 1 3 0x55", "clr 2 0x10 0x77", "type 6", "init"],
        Mirror(), checks)
    if not ok:
        return 1

    # S2: init con buffers ya limpios (idempotente) y procbyte reseteado.
    ok = run_case("init_twice", ["info 1 2 5 9 A B", "procv 0x2a",
                                 "init", "init"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S24: getPopupType @0x277c8 (golden u81) - *type_global tras type.
    ok = run_case("gettype", [
        "type 0x14", "gettype", "type 6", "gettype", "gettype",
        "init", "gettype"], Mirror(), checks)
    if not ok:
        return 1

    # S25: getPopupNextStepType @0x277e8 (golden u81) - (s8)info[-0x40]
    # tras next; con signo (0x80 -> -128, 0x7f -> 127); init lo resetea.
    ok = run_case("getnext", [
        "next 5", "getnext", "next -3", "getnext", "next 0x7f",
        "getnext", "next 0x80", "getnext", "init", "getnext"],
        Mirror(), checks)
    if not ok:
        return 1

    # S26: gettype/getnext sin set previo (estado a 0).
    ok = run_case("get_defaults", ["gettype", "getnext"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S27: setPopupNextStepType @0x277d8 (golden u86) - strb (u8)v:
    # 0x1ff -> 0xff (-1 con signo), -1 -> 0xff, 0x80 -> -128.
    ok = run_case("setnext_cast", [
        "next 0x1ff", "getnext", "next -1", "getnext", "next 0x80",
        "getnext", "next 0x7f", "getnext"], Mirror(), checks)
    if not ok:
        return 1

    # S28: setProcessingType @0x27c10 (golden u86) - strb (u8)v:
    # 0x1ff -> 255, -1 -> 255, 0 -> 0 (dump P).
    ok = run_case("setproc_cast", [
        "proc 0x1ff", "proc -1", "proc 0"], Mirror(), checks)
    if not ok:
        return 1

    # --------------------------------- eventPopupTouch 0x4b3ba (u330)
    # Espejo capstone (54 B; NO portado, popup.h:56 — motor touch):
    # if (readyTouchPress() == 0 && closePointToRect(rec[0], rec[1],
    #     area[0x18], area[0x1c], area[0x30], area[0x34]))
    #     pressTouchKeyEvent(-5).
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    from elfread import Elf
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

    elf = Elf()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    md.skipdata = True
    code = elf.read(0x4B3BA, 54)
    insns = {i.address: i for i in md.disasm(code, 0x4B3BA)}

    def mn(addr, m, ops=None):
        ins = insns[addr]
        assert ins.mnemonic == m, (hex(addr), ins.mnemonic, ins.op_str)
        if ops is not None:
            assert ins.op_str == ops, (hex(addr), ins.op_str)
        checks[0] += 1

    mn(0x4B3BC, "bl", None)
    assert insns[0x4B3BC].op_str.startswith("#0x22e24")   # getTouchEvent
    mn(0x4B3C2, "bl", None)
    assert insns[0x4B3C2].op_str.startswith("#0x277bc")   # getPopupArea
    mn(0x4B3C8, "bl", None)
    assert insns[0x4B3C8].op_str.startswith("#0x22d60")   # readyTouchPress
    mn(0x4B3CC, "cmp", "r0, #0")
    mn(0x4B3CE, "bne", None)
    mn(0x4B3D0, "ldm", "r5!, {r0, r1}")                   # rec[0], rec[1]
    mn(0x4B3D2, "ldr", "r5, [r4, #0x30]")                 # rect h
    mn(0x4B3D4, "ldr", "r2, [r4, #0x18]")                 # rect x
    mn(0x4B3D6, "ldr", "r3, [r4, #0x1c]")                 # rect y
    mn(0x4B3DA, "ldr", "r4, [r4, #0x34]")                 # rect w
    mn(0x4B3DE, "bl", None)
    assert insns[0x4B3DE].op_str.startswith("#0x22fac")   # closePointToRect
    mn(0x4B3E2, "cmp", "r0, #0")
    mn(0x4B3E4, "beq", None)
    mn(0x4B3E6, "movs", "r0, #5")
    mn(0x4B3E8, "rsbs", "r0, r0, #0")                     # -5
    mn(0x4B3EA, "bl", None)
    assert insns[0x4B3EA].op_str.startswith("#0x22f88")   # pressTouchKeyEvent

    print("popup_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
