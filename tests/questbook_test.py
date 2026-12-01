#!/usr/bin/env python3
"""Golden de questbook.c (checkShowQuest @0x33dbc / getQuestList
@0x29910). El espejo se calcula desde el asm (capstone). El searchItem
simulado del driver (items[i][0..1] == id, valor en it[2..3]) se
reproduce aqui. Compila tests/questbook_golden.c + questbook.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/questbook_golden_bin"

sys.path.insert(0, TESTS)


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


class Mirror:
    items = []  # items simulados del driver: (id, hi, val)

    def __init__(self):
        self.main = [[0, 0, 0, 0] for _ in range(0x49)]
        self.side = [[0, 0, 0] for _ in range(0x26)]
        self.vt = [0] * 0x100
        self.total = 0
        self.src = [0] * 0x100
        self.lout = [0] * 6
        self.flag = self.index = self.value = 0
        self.out = []

    # --- checkShowQuest @0x33dbc ---
    def check(self, qid):
        self.flag = 0
        for i in range(0x49):
            rec = self.main[i]
            if s16(rec[0]) != qid:
                continue
            self.flag = 1
            self.index = i & 0xFFFF
            self.value = self.vt[s16(rec[2])] & 0xFFFF
            return
        for i in range(0x26):
            rec = self.side[i]
            if s16(rec[0]) != qid:
                continue
            self.flag = 2
            self.index = i & 0xFFFF
            it = self.search(s16(rec[1]))
            self.value = 0 if it is None else (it[2] | (it[3] << 8))
            return

    def search(self, qid):
        # items del driver fake: iid en [0..1], u16 leible en [2..3]
        for iid, hi, v in self.items:
            if iid == qid:
                return [0, 0, v, hi]
        return None

    # --- getQuestList @0x29910 ---
    def get_list(self, page):
        self.lout = [0xFFFF] * 6
        base = page * 6
        for k in range(6):
            if base + k >= s16(self.total):
                break
            self.lout[k] = self.src[base + k]

    def cmd(self, tokens):
        c = tokens[0]
        if c == "mrec":
            i = int(tokens[1])
            vals = [int(t, 0) for t in tokens[2:6]]
            if 0 <= i < 0x49:
                self.main[i] = vals
        elif c == "srec":
            i = int(tokens[1])
            vals = [int(t, 0) for t in tokens[2:5]]
            if 0 <= i < 0x26:
                self.side[i] = vals
        elif c == "vt":
            i, v = int(tokens[1], 0), int(tokens[2], 0)
            if 0 <= i < 0x100:
                self.vt[i] = v & 0xFFFF
        elif c == "itm":
            i, iid, val = (int(tokens[1]), int(tokens[2], 0),
                           int(tokens[3], 0))
            if 0 <= i < 8:
                self.items = list(getattr(self, "items", []))
                while len(self.items) <= i:
                    self.items.append((0, 0, 0))
                self.items[i] = (iid & 0xFFFF, 0, val & 0xFFFF)
        elif c == "total":
            self.total = int(tokens[1], 0) & 0xFFFF
        elif c == "lsrc":
            i, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= i < 0x100:
                self.src[i] = v & 0xFFFF
        elif c == "check":
            self.items = getattr(self, "items", [])
            self.check(int(tokens[1], 0))
        elif c == "list":
            self.get_list(int(tokens[1]))
        elif c == "dump":
            self.out.append("F %d I %d V %d" % (self.flag, self.index,
                                                self.value))
            self.out.append("L " + " ".join(
                str(s16(x)) for x in self.lout))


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
                         os.path.join(TESTS, "questbook_golden.c"),
                         os.path.join(SRC, "questbook.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: quest main hallado (id en rec[i][0], valor via value_table).
    ok = run_case("main_hit", [
        "mrec 5 60 0xb4 36 0xf",
        "vt 36 0x1234", "check 60"], Mirror(), checks)
    if not ok:
        return 1

    # S2: main sin match y side tampoco -> flag 0.
    ok = run_case("none", [
        "mrec 0 60 0 0 0", "srec 0 9 0x2d8 1", "check 99"], Mirror(), checks)
    if not ok:
        return 1

    # S3: side hallado con item presente -> value = *(u16*)(it+2).
    ok = run_case("side_hit", [
        "itm 0 0x2d8 0x77", "srec 3 9 0x2d8 1", "check 9"],
        Mirror(), checks)
    if not ok:
        return 1

    # S4: side hallado pero searchItem -> NULL -> value 0.
    ok = run_case("side_null", [
        "srec 3 9 0x2d8 1", "check 9"], Mirror(), checks)
    if not ok:
        return 1

    # S5: main tiene prioridad sobre side.
    ok = run_case("priority", [
        "itm 0 0x2d8 0x77",
        "mrec 2 9 0 7 0", "srec 0 9 0x2d8 1", "vt 7 0x55", "check 9"],
        Mirror(), checks)
    if not ok:
        return 1

    # S6: ids negativos (s16) matchean.
    ok = run_case("neg_id", [
        "mrec 4 0x8001 0 2 0", "vt 2 0x11", "check -32767"], Mirror(), checks)
    if not ok:
        return 1

    # S7: check repetido resetea flag primero.
    ok = run_case("recheck", [
        "mrec 1 60 0 1 0", "srec 7 60 0 0",
        "check 60", "check 60"], Mirror(), checks)
    if not ok:
        return 1

    # S8: getQuestList pagina 0 con total 8.
    ok = run_case("list_p0", [
        "total 8",
        "lsrc 0 100", "lsrc 1 101", "lsrc 2 102", "lsrc 3 103",
        "lsrc 4 104", "lsrc 5 105", "lsrc 6 106", "lsrc 7 107",
        "list 0"], Mirror(), checks)
    if not ok:
        return 1

    # S9: pagina 1 (solo 2 quedan) y pagina 2 (fuera de rango -> 0xffff).
    ok = run_case("list_p1_p2", [
        "total 8",
        "lsrc 0 100", "lsrc 1 101", "lsrc 2 102", "lsrc 3 103",
        "lsrc 4 104", "lsrc 5 105", "lsrc 6 106", "lsrc 7 107",
        "list 1", "list 2"], Mirror(), checks)
    if not ok:
        return 1

    # S10: total 0 -> todo 0xffff; total negativo (s16) -> igual.
    ok = run_case("list_empty", [
        "total 0", "lsrc 0 100", "list 0",
        "total 0xffff", "list 0"], Mirror(), checks)
    if not ok:
        return 1

    # S11: tabla main real (primeros records @0xcb904: id 60..63,
    # vidx 0x24..0x27) contra vt cargada.
    ok = run_case("real_main", [
        "mrec 0 60 0xb4 0x24 0xf", "mrec 1 61 0xb6 0x24 0xf",
        "mrec 2 62 0xb7 0x24 0xf", "mrec 3 63 0xb8 0x24 0xf",
        "vt 0x24 0x2a", "check 62"], Mirror(), checks)
    if not ok:
        return 1

    # S12: tabla side real (records @0xcb820: {9,0x2d8,1}, {16,0x2d9,1},
    # {35,0x2de,1}) con item 0x2d9 presente.
    ok = run_case("real_side", [
        "itm 0 0x2d9 0x33",
        "srec 0 9 0x2d8 1", "srec 1 16 0x2d9 1", "srec 2 35 0x2de 1",
        "check 16"], Mirror(), checks)
    if not ok:
        return 1

    print("questbook_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
