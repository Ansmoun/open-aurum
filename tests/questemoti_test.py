#!/usr/bin/env python3
"""Golden de questemoti.c (questEmoticonCheck @0x24e74). El espejo se
calcula desde el asm (capstone 0x24e74..0x25054) reproduciendo tambien el
parseo de event_set_parse y el quirk de searchDialogCheck (escaneo desde
short base+15: nunca matchea con el layout real; aqui se fabrica con el
campo A/F/G de una instruccion). checkEvent se espeja solo para
ncond==0 / tipo 3 (el resto ya esta golden-testeado en event_test.py);
compila tests/questemoti_golden.c + questemoti.c + event.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/questemoti_golden_bin"

sys.path.insert(0, TESTS)


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def u16(v):
    return v & 0xFFFF


def ev_op(op, left, right):
    return {0: left == right, 1: left != right, 2: left >= right,
            3: left > right, 4: left <= right, 5: left < right}.get(op, True)


class Mirror:
    def __init__(self):
        self.nunits = 8
        self.units = bytearray(8 * 0x1E0)
        self.uptrs = [i * 0x1E0 for i in range(8)]
        self.pm = [0] * 8
        self.board = bytearray(0x5400)
        self.qt = [0] * 128
        self.globals = [0] * 64
        self.recs = []
        self.parsed = []
        self.count = 0

    def ubyt(self, u, off):
        return self.units[u + off]

    def cmd(self, tokens):
        c = tokens[0]
        if c == "units":
            n = int(tokens[1])
            self.units = bytearray(8 * 0x1E0)
            self.nunits = max(0, min(8, n))
        elif c == "ub":
            u, off, v = int(tokens[1]), int(tokens[2], 16), int(tokens[3], 0)
            if 0 <= u < 8 and 0 <= off < 0x1E0:
                self.units[u * 0x1E0 + off] = v & 0xFF
        elif c == "ub16":
            u, off, v = int(tokens[1]), int(tokens[2], 16), int(tokens[3], 0)
            if 0 <= u < 8 and 0 <= off < 0x1DF:
                self.units[u * 0x1E0 + off] = v & 0xFF
                self.units[u * 0x1E0 + off + 1] = (v >> 8) & 0xFF
        elif c == "pmcount":
            self.pm[2] = int(tokens[1]) & 0xFF
        elif c == "uptr":
            i, u = int(tokens[1]), int(tokens[2])
            if 0 <= i < 8 and 0 <= u < 8:
                self.uptrs[i] = u * 0x1E0
        elif c == "bd":
            off, v = int(tokens[1], 16), int(tokens[2], 0)
            if 0 <= off < 0x5400:
                self.board[off] = v & 0xFF
        elif c == "qt":
            qid, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= qid < 128:
                self.qt[qid] = v & 0xFFFF
        elif c == "glob":
            idx, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= idx < 64:
                self.globals[idx] = v & 0xFFFF
        elif c == "rec":
            n = int(tokens[1])
            vals = [int(t, 0) for t in tokens[2:2 + n]]
            self.recs.append([s16(v) for v in vals])
        elif c == "run":
            self.run()
        elif c == "dump":
            self.out.append("E n=%d" % self.count)
            for i in range(self.nunits):
                base = i * 0x1E0
                c8 = s8(self.units[base + 0xC8])
                a6 = s16(u16(self.units[base + 0xA6]
                             | (self.units[base + 0xA7] << 8)))
                self.out.append("U %d c8=%d a6=%d" % (i, c8, a6))

    # --- event_set_parse (espejo exacto: fail -> count=0) ---
    def run(self):
        self.parsed = []
        for s in self.recs:
            n = len(s)
            if n < 8 or n > 128:
                self.parsed = None
                break
            ncond = s[6]
            if ncond < 0 or ncond > 12 or 7 + ncond * 10 >= n:
                self.parsed = None
                break
            limit = s[7 + ncond * 10]
            if limit < 0 or limit > 16 or 8 + (ncond + limit) * 10 > n:
                self.parsed = None
                break
            self.parsed.append((s, ncond, limit))
        if self.parsed is None:
            self.count = 0
            return
        self.count = len(self.parsed)
        self.quest()

    # --- checkEvent @0x34890 (espejo limitado a lo ejercitado) ---
    def check_event(self, idx):
        s, ncond, _ = self.parsed[idx]
        for j in range(ncond):
            o = 8 + j * 10
            ctype, b, op, a = s[o], s[o + 1], s[o + 4], s[o + 7]
            if ctype == 3:
                if not ev_op(op, self.globals[b] if 0 <= b < 64 else 0, a):
                    return False
            else:
                raise AssertionError("escenario usa cond tipo %d" % ctype)
        return True

    # --- searchDialogCheck @0x34d40 (con el quirk del escaneo base+15) ---
    def search_dialog(self, p2, p3):
        for i in range(self.count):
            s, ncond, limit = self.parsed[i]
            if s[0] != 2:
                continue
            t1 = s[1]
            if u16(t1 - 1) >= 2:
                continue
            if not self.check_event(i):
                continue
            base = (abs(ncond) if ncond < 0 else ncond) * 10
            for j in range(limit):
                o = base + 15 + j * 10
                if o + 2 >= len(s):
                    continue
                if s[o] != 9 or s[o + 1] != p2 or s[o + 2] != p3:
                    continue
                off = 0x4728 + 4 + s[3] * 0x33 + s[4] if t1 == 1 \
                    else 0x4727 + 4 + s[3] * 0x33 + s[4]
                occ = s8(self.board[off])
                if occ != -1:
                    return s8(self.units[occ * 0x1E0])
        return -1

    # --- questEmoticonCheck @0x24e74 ---
    def quest(self):
        for i in range(s8(self.pm[2])):
            base = self.uptrs[i]
            if s8(self.units[base + 0xC8]) <= 1:
                self.units[base + 0xC8] = 0xFF
        for i in range(self.count):
            s, ncond, limit = self.parsed[i]
            trig = s[:6]
            t1 = trig[1]
            if trig[0] != 2:
                continue
            if u16(t1 - 1) >= 2 and t1 != 6:
                continue
            if not self.check_event(i):
                continue
            c = -1
            for j in range(limit):
                o = 8 + ncond * 10 + j * 10
                B, clo, D, F = s[o + 1], s[o + 2], s[o + 5], s[o + 8]
                do_apply = False
                if B == 3 and D == 0:
                    if F == 2:
                        c = 1 if c != 0 else 0
                        do_apply = True
                    elif F == 3:
                        qid = s16(u16(clo))
                        qv = self.qt[qid] if 0 <= qid < 128 else 0
                        if s16(u16(qv)) == 2:
                            c = 3
                            do_apply = True
                if not do_apply and c == -1:
                    continue
                self.apply(trig, c)

    def apply(self, trig, c):
        t1 = trig[1]
        if t1 == 2:
            occ = s8(self.board[trig[3] * 0x33 + trig[4] + 0x4727 + 4])
            if occ != -1:
                u = occ * 0x1E0
                if s8(self.units[u + 0xC8]) != 0:
                    self.units[u + 0xC8] = c & 0xFF
        elif t1 == 6:
            t = self.search_dialog(trig[4], trig[5])
            if t >= 0:
                u = t * 0x1E0
                a6 = s16(u16(self.units[u + 0xA6] | (self.units[u + 0xA7] << 8)))
                if a6 == 2 and s8(self.units[u + 0xC8]) != 0:
                    self.units[u + 0xC8] = c & 0xFF
        elif t1 == 1:
            occ = s8(self.board[trig[3] * 0x33 + trig[4] + 0x4728 + 4])
            if occ != -1:
                u = occ * 0x1E0
                a6 = s16(u16(self.units[u + 0xA6] | (self.units[u + 0xA7] << 8)))
                if a6 == 2 and s8(self.units[u + 0xC8]) != 0:
                    self.units[u + 0xC8] = c & 0xFF


def rec(trig0, trig1, ty=0, tx=0, conds=(), instrs=(("f2",),), limit=None):
    """Construye la lista de shorts de un record. instrs: tupla de dicts."""
    ncond = len(conds)
    if limit is None:
        limit = len(instrs)
    s = [trig0, trig1, 0, ty, tx, 0]
    s.append(ncond)
    for cn in conds:
        s.extend(cn)
    s.append(limit)                      # short[7+ncond*10]
    for ins in instrs:
        s.extend(ins)
    return s


def ins(t=0, b=0, c=0, op=0, d=0, e=0, a=0, f=0, g=0):
    return [t, b, c & 0xFFFF, (c >> 16) & 0xFFFF, op, d, e, a, f, g]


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
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "questemoti_golden.c"),
                         os.path.join(SRC, "questemoti.c"),
                         os.path.join(SRC, "event.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]
    m = Mirror()

    # S1: reset loop (c8 0/1 -> 0xff, 2/3 intactos).
    ok = run_case("reset", [
        "units 5", "pmcount 4",
        "uptr 0 0", "uptr 1 1", "uptr 2 2", "uptr 3 3",
        "ub 0 c8 0", "ub 1 c8 1", "ub 2 c8 2", "ub 3 c8 3",
        "run"], Mirror(), checks)
    m = Mirror()
    if not ok:
        return 1

    # S2: sub1 basico (grid 0x472c, a6==2, c8!=0 -> escribe c=1).
    m = Mirror()
    ok = run_case("sub1_ok", [
        "units 4",
        "ub 1 0 7",                 # u[0] = tipo 7 (irrelevante aqui)
        "ub 1 a6 2",
        "ub 1 c8 1",
        "bd 472c 1",                # ty=0, tx=0
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S3: sub1 con a6 != 2 -> sin escritura.
    m = Mirror()
    ok = run_case("sub1_a6", [
        "units 4",
        "ub 1 a6 1",
        "ub 1 c8 1",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S4: sub2 (grid 0x472b) SIN check de a6.
    m = Mirror()
    ok = run_case("sub2_noa6", [
        "units 4",
        "ub 2 a6 7",
        "ub 2 c8 2",
        "bd 472b 2",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 2, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S5: F==3 con questType==2 -> escribe 3.
    m = Mirror()
    ok = run_case("f3_quest", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "qt 5 2",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (),
                                 (ins(t=1, b=3, c=5, d=0, f=3),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S6: F==3 con questType != 2 y c==-1 -> nada.
    m = Mirror()
    ok = run_case("f3_noquest", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "qt 5 0",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (),
                                 (ins(t=1, b=3, c=5, d=0, f=3),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S7: F==1 (ni 2 ni 3) -> apply_check con c==-1 -> nada.
    m = Mirror()
    ok = run_case("f1", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=1),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S8: persistencia de c (instr0 F==2 aplica; instr1 B==0 re-aplica).
    m = Mirror()
    ok = run_case("persist", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 4",
        "bd 472c 1",
        "rec 28 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (),
                                 (ins(t=1, b=3, d=0, f=2),
                                  ins(t=9),
                                  ins(t=9)))),
        "run"], m, checks)
    if not ok:
        return 1

    # S9: trig[1]==6 via quirk de searchDialogCheck (A/F/G fabricados).
    m = Mirror()
    ok = run_case("sub6_quirk", [
        "units 6",
        "bd 472e 4",                # occ = unidad 4 (ty=0, tx=2)
        "ub 4 0 3",                 # la unidad hallada devuelve u[0]=3
        "ub 3 a6 2",
        "ub 3 c8 6",
        "rec 28 " + " ".join(str(v) for v in
                             rec(2, 6, 0, 2, (),
                                 (ins(t=1, b=3, d=0, a=9, f=2, g=3),
                                  ins(t=9),
                                  ins(t=9)))),
        "run"], m, checks)
    if not ok:
        return 1

    # S9b: quirk pero checkEvent del record falla -> nada.
    m = Mirror()
    ok = run_case("sub6_cond", [
        "units 6",
        "glob 5 0",
        "bd 472e 4",
        "ub 4 0 3",
        "ub 3 a6 2",
        "ub 3 c8 6",
        "rec 38 " + " ".join(str(v) for v in
                             rec(2, 6, 0, 2, ([3, 5, 0, 0, 0, 0, 0, 7, 0, 0],),
                                 (ins(t=1, b=3, d=0, a=9, f=2, g=3),
                                  ins(t=9),
                                  ins(t=9)))),
        "run"], m, checks)
    if not ok:
        return 1

    # S10: checkEvent falso (global 5 == 7 con globals[5]=0).
    m = Mirror()
    ok = run_case("cond_false", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 1",
        "rec 28 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, ([3, 5, 0, 0, 0, 0, 0, 7, 0, 0],),
                                 (ins(t=1, b=3, d=0, f=2),
                                  ins(t=9)))),
        "run"], m, checks)
    if not ok:
        return 1

    # S11: checkEvent verdadero (globals[5]=7).
    m = Mirror()
    ok = run_case("cond_true", [
        "units 4",
        "glob 5 7",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 1",
        "rec 28 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, ([3, 5, 0, 0, 0, 0, 0, 7, 0, 0],),
                                 (ins(t=1, b=3, d=0, f=2),
                                  ins(t=9)))),
        "run"], m, checks)
    if not ok:
        return 1

    # S12: trig[0] != 2 -> skip.
    m = Mirror()
    ok = run_case("not2", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(1, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S13: trig[1] = 3 (fuera de {1,2,6}) -> skip.
    m = Mirror()
    ok = run_case("sub3", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 3, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S14: occ == -1 (0xff) -> sin escritura.
    m = Mirror()
    ok = run_case("occ_ff", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 255",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S15: target con c8 == 0 -> sin escritura.
    m = Mirror()
    ok = run_case("c8_0", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 0",
        "bd 472c 1",
        "rec 18 " + " ".join(str(v) for v in
                             rec(2, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))),
        "run"], m, checks)
    if not ok:
        return 1

    # S16: record invalido (n < 8) -> parse falla -> count=0.
    m = Mirror()
    ok = run_case("badrec", [
        "units 4",
        "ub 1 a6 2",
        "ub 1 c8 5",
        "bd 472c 1",
        "rec 4 2 1 0 0",
        "run"], m, checks)
    if not ok:
        return 1

    # S17: dos records (count desde board+0x5368 = ev->set.count).
    m = Mirror()
    r1 = rec(2, 1, 0, 0, (), (ins(t=1, b=3, d=0, f=2),))
    r2 = rec(2, 2, 1, 2, (), (ins(t=1, b=3, d=0, f=2),))
    ok = run_case("two_recs", [
        "units 6",
        "ub 1 a6 2", "ub 1 c8 1",
        "ub 3 c8 9",
        "bd 472c 1",
        "bd " + hex(0x472b + 1 * 0x33 + 2) + " 3",
        "rec %d " % len(r1) + " ".join(str(v) for v in r1),
        "rec %d " % len(r2) + " ".join(str(v) for v in r2),
        "run"], m, checks)
    if not ok:
        return 1

    print("questemoti_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
