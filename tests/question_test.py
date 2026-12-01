#!/usr/bin/env python3
"""Golden de question.c (questionPopupKey @0x2b1f8 / drawEventPopup
@0x4b388). El espejo se calcula desde el asm (capstone). Compila
tests/question_golden.c + question.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/question_golden_bin"

sys.path.insert(0, TESTS)

TOGGLE = (0x34, 0x36, -3, -4)
ACCEPT = (0x30, 0x35, -5, -0x10)


class Mirror:
    def __init__(self):
        self.flag = 0
        self.key = 0
        self.conf = 0
        self.ptype = 0
        self.out = []
        self.log = []

    def qkey(self):
        if self.flag == 0:
            self.out.append("qk=0")
            return
        key = self.key
        if key in TOGGLE:
            self.conf ^= 1
            self.out.append("qk=0")
            return
        if key in ACCEPT:
            self.log.append("T0")
            if key == 0x30 or key == -0x10:
                self.conf = 1
            self.out.append("qk=1")
            return
        self.out.append("qk=0")

    def qdraw(self):
        if self.ptype == 1:
            self.log.append("S")
        elif self.ptype in (2, 0x17):
            self.log.append("M")
        elif self.ptype == 3:
            self.log.append("I")

    def cmd(self, tokens):
        c = tokens[0]
        if c == "flag":
            self.flag = int(tokens[1], 0) & 0xFF
        elif c == "keyv":
            self.key = int(tokens[1], 0)
        elif c == "conf":
            self.conf = int(tokens[1], 0) & 0xFF
        elif c == "ptype":
            self.ptype = int(tokens[1], 0)
        elif c == "qkey":
            self.qkey()
        elif c == "qdraw":
            self.qdraw()
        elif c == "dump":
            self.out.append("C %d" % self.conf)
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
                         os.path.join(TESTS, "question_golden.c"),
                         os.path.join(SRC, "question.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: gate draw_flag = 0 -> return 0 para toda tecla.
    ok = run_case("gate0", [
        "keyv 0x35", "conf 1", "qkey", "qkey"],
        Mirror(), checks)
    if not ok:
        return 1

    # S2: teclas de toggle (0x34, 0x36, -3, -4) -> conf ^= 1, return 0.
    ok = run_case("toggle", [
        "flag 1", "keyv 0x34", "qkey", "keyv 0x36", "qkey",
        "keyv -3", "qkey", "keyv -4", "qkey"], Mirror(), checks)
    if not ok:
        return 1

    # S3: teclas de aceptar (0x30, 0x35, -5, -0x10) -> setPopupType(0),
    # return 1; solo 0x30 y -0x10 ponen conf = 1.
    ok = run_case("accept", [
        "flag 1", "conf 0",
        "keyv 0x30", "qkey",
        "keyv 0x35", "qkey",
        "keyv -5", "qkey",
        "keyv -0x10", "qkey"], Mirror(), checks)
    if not ok:
        return 1

    # S4: teclas invalidas -> return 0 sin tocar nada.
    ok = run_case("invalid", [
        "flag 1", "conf 5",
        "keyv 0", "qkey", "keyv 1", "qkey", "keyv -1", "qkey",
        "keyv 0x37", "qkey", "keyv -6", "qkey", "keyv 0x33", "qkey"],
        Mirror(), checks)
    if not ok:
        return 1

    # S5: qkey con conf previa y toggle dos veces (xor idempotente).
    ok = run_case("toggle2", [
        "flag 1", "conf 1", "keyv 0x34", "qkey", "qkey", "qkey"],
        Mirror(), checks)
    if not ok:
        return 1

    # S6: drawEventPopup: tipos 0, 1, 2, 3, 0x17, 9.
    ok = run_case("draw", [
        "ptype 0", "qdraw", "ptype 1", "qdraw", "ptype 2", "qdraw",
        "ptype 3", "qdraw", "ptype 0x17", "qdraw", "ptype 9", "qdraw"],
        Mirror(), checks)
    if not ok:
        return 1

    # S7: accept con key -0x10 pone conf aunque viniera de otro valor.
    ok = run_case("accept_neg10", [
        "flag 1", "conf 0", "keyv -0x10", "qkey",
        "conf 0", "keyv 0x35", "qkey"], Mirror(), checks)
    if not ok:
        return 1

    print("question_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
