#!/usr/bin/env python3
"""Golden de strhalf.c (getStrHalfHeight @0x62622). El espejo se
calcula desde el asm (capstone). Compila tests/strhalf_golden.c +
strhalf.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/strhalf_golden_bin"


class Mirror:
    def __init__(self):
        self.font = 0
        self.height = 0
        self.log = []
        self.out = []

    @staticmethod
    def _asr(v, n):
        return v >> n if v >= 0 else -(((-v - 1) >> n) + 1)

    def cmd(self, tokens):
        c = tokens[0]
        if c == "font":
            self.font = int(tokens[1], 0)
        elif c == "height":
            self.height = int(tokens[1], 0)
        elif c == "calc":
            max_w = int(tokens[1], 0)
            self.log.append("F")
            self.log.append("M %d %d" % (max_w, self.font))
            self.log.append("R %d" % self._asr(self.height, 1))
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
                         os.path.join(TESTS, "strhalf_golden.c"),
                         os.path.join(SRC, "strhalf.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    checks = [0]

    # S1: caso tipico (fuente 0, altura par).
    ok = run_case("typical", ["font 0", "height 28", "calc 0xdc"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S2: altura impar (asr redondea hacia abajo: 27 -> 13).
    ok = run_case("odd", ["font 1", "height 27", "calc 0xf0"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S3: altura negativa (asr aritmetico: -15 -> -8).
    ok = run_case("neg", ["font 2", "height -15", "calc 0x50"],
                  Mirror(), checks)
    if not ok:
        return 1

    # S4: secuencia de dos calls con fuentes distintas (log acumulado).
    ok = run_case("two", ["font 0", "height 28", "calc 0xdc",
                          "font 1", "height 12", "calc 0xdc"],
                  Mirror(), checks)
    if not ok:
        return 1

    print("strhalf_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
