#!/usr/bin/env python3
"""Golden de alert.c (isAlert @0x4b30c / putNewAlert @0x4b350 /
nextAlert @0x4b3f0). El espejo se calcula desde el asm (capstone).
Compila tests/alert_golden.c + alert.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/alert_golden_bin"

sys.path.insert(0, TESTS)


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


class Mirror:
    def __init__(self):
        self.params = [0] * 17
        self.types = [0] * 17
        self.r = 0
        self.w = 0
        self.out = []
        self.log = []

    def set_event_popup(self, idx):
        ty = s8(self.types[idx])
        p = self.params[idx] - 0x100000000 \
            if self.params[idx] >= 0x80000000 else self.params[idx]
        self.log.append("P ty=%d p=%d p3=%d p4=1" % (ty, p, idx * 4))

    # --- putNewAlert @0x4b350 ---
    def put(self, param, ty):
        idx = self.w
        self.params[idx] = param & 0xFFFFFFFF
        self.types[idx] = ty & 0xFF
        idx += 1
        self.w = idx
        if idx > 0x10:
            self.w = 0

    # --- isAlert @0x4b30c ---
    def is_alert(self):
        if self.r == self.w:
            self.out.append("is=0")
            return
        self.set_event_popup(self.r)
        self.out.append("is=1")

    # --- nextAlert @0x4b3f0 ---
    def next_alert(self):
        self.r += 1
        if self.r > 0x10:
            self.r = 0
        if self.r == self.w:
            self.out.append("next=1")
            return
        self.set_event_popup(self.r)
        self.out.append("next=0")

    def cmd(self, tokens):
        c = tokens[0]
        if c == "put":
            self.put(int(tokens[1], 0), int(tokens[2], 0))
        elif c == "is":
            self.is_alert()
        elif c == "next":
            self.next_alert()
        elif c == "setw":
            self.w = int(tokens[1], 0)
        elif c == "setr":
            self.r = int(tokens[1], 0)
        elif c == "pt":
            i, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= i < 17:
                self.params[i] = v & 0xFFFFFFFF
        elif c == "ty":
            i, v = int(tokens[1]), int(tokens[2], 0)
            if 0 <= i < 17:
                self.types[i] = v & 0xFF
        elif c == "dump":
            self.out.append("R %d W %d" % (self.r, self.w))
            self.out.append("P " + " ".join(
                str(x - 0x100000000 if x >= 0x80000000 else x)
                for x in self.params))
            self.out.append("T " + " ".join(str(x) for x in self.types))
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
                         os.path.join(TESTS, "alert_golden.c"),
                         os.path.join(SRC, "alert.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: isAlert en cola vacia -> 0 sin hook.
    ok = run_case("empty_is", ["is", "is"], Mirror(), checks)
    if not ok:
        return 1

    # S2: nextAlert en cola vacia AVANZA readIdx (quirk) y devuelve 1.
    ok = run_case("empty_next", ["next", "next"], Mirror(), checks)
    if not ok:
        return 1

    # S3: put + isAlert muestra entry[readIdx] SIN avanzar readIdx.
    ok = run_case("put_is", [
        "put 0x2a 3", "put 0x2b 4", "is", "is", "is"], Mirror(), checks)
    if not ok:
        return 1

    # S4: put + nextAlert avanza y muestra; segunda llamada vacia -> 1.
    ok = run_case("put_next", [
        "put 7 1", "put 8 2", "next", "next", "next"], Mirror(), checks)
    if not ok:
        return 1

    # S5: type con signo (0x80 -> -128) y param negativo (0xffffffff -> -1).
    ok = run_case("signs", [
        "put 0xffffffff 0x80", "is", "next"], Mirror(), checks)
    if not ok:
        return 1

    # S6: wrap de writeIdx: 17 puts -> w=0; el put 18 sobrescribe slot 0.
    lines = ["put %d %d" % (i + 1, i) for i in range(17)]
    ok = run_case("put_wrap", lines, Mirror(), checks)
    if not ok:
        return 1

    # S7: put 18 -> w vuelve a 1, slot 0 sobrescrito.
    lines = ["put %d %d" % (i + 1, i) for i in range(18)]
    ok = run_case("put_overwrite", lines, Mirror(), checks)
    if not ok:
        return 1

    # S8: wrap de readIdx: setw 0x10 + next -> r=0x11>0x10 -> 0.
    ok = run_case("next_wrap", [
        "setw 2", "setr 0x10", "next", "next", "next"], Mirror(), checks)
    if not ok:
        return 1

    # S9: readIdx crudo con entradas pre-cargadas (ty raw).
    ok = run_case("raw_state", [
        "pt 3 0x1234", "ty 3 0x7f", "setw 4", "setr 3", "is", "next"],
        Mirror(), checks)
    if not ok:
        return 1

    # S10: isAlert no consume; nextAlert si; alternancia.
    ok = run_case("mix", [
        "put 1 0", "put 2 1", "put 3 2",
        "is", "next", "is", "next", "next", "next"], Mirror(), checks)
    if not ok:
        return 1

    print("alert_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
