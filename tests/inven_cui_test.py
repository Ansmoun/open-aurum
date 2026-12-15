#!/usr/bin/env python3
"""Espejo u145: checkUseStatInit @ELF 0x635b4..0x63614 (inven_cui_test).

INDEPENDIENTE del port port/src/inventory.c (inven_use_item). Compila
tests/inventory_golden.c + port/src (inventory/item/question/rng) con el
modo 'cui' y compara el retorno contra el modelo del binario:
  r2 = (s8)*(GOT 0x796cc -> 0x10ea51); wr = (GOT 0x79a9c = 0x100460) +
  r2*0xc (muls r2,r4 @0x635ce); cuatro checks (ldrsh espejo @0x635d2/
  0x635e2/0x635f0/0x63600 vs ldrsh wr+0/+2/+4/+6, cmp + bgt @0x635d8/
  0x635e8/0x635f6/0x63610 -> r0 = 1 @0x635d6); si todos <= movs r0,#0
  @0x6360e -> 0. Es decir: 1 si ALGUN espejo (s16) > su warp (s16).

Casos: todos menores -> 0; cada espejo > -> 1 (los 4 caminos bgt);
iguales -> 0 (bgt estricto); s16 con signo (0xFFCE = -50); overflow
s16 (0x7FFF vs 0x7FFF -> 0); records lvl 1..3; byte alto de lvl sin
testear (offset negativo sobre la tabla, fuera del golden).
"""

import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TESTS = HERE
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/inven_cui_golden_bin"

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(TESTS, "inventory_golden.c"),
                     os.path.join(SRC, "inventory.c"),
                     os.path.join(SRC, "item.c"),
                     os.path.join(SRC, "question.c"),
                     os.path.join(SRC, "rng.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
if cc.stderr.strip():
    print("WARNINGS:", cc.stderr)
    sys.exit(1)


def run(args):
    r = subprocess.run([BIN, "cui"] + args, capture_output=True, text=True)
    if r.returncode != 0:
        FAILS.append("RC %s: %s" % (args, r.returncode))
        return None
    ret = None
    for line in r.stdout.splitlines():
        if line.startswith("R "):
            ret = int(line.split()[1])
    return ret


def expect(args, want, tag):
    global checks
    checks += 1
    got = run(args)
    if got != want:
        FAILS.append("%s: args=%s want=%d got=%s" % (tag, args, want, got))


# todos menores que el record warp del lvl 0 -> 0 (movs r0,#0)
expect(["lvl=0", "m1=5", "m2=6", "m3=4", "m4=8",
        "w0=10", "w1=15", "w2=5", "w3=250"], 0, "all-lt")
# m1 > w0 -> 1 (primer bgt @0x635d8)
expect(["lvl=0", "m1=11", "m2=6", "m3=7", "m4=8",
        "w0=10", "w1=15", "w2=5", "w3=250"], 1, "m1-gt")
# m2 > w1 -> 1 (bgt @0x635e8)
expect(["lvl=0", "m1=10", "m2=16", "m3=7", "m4=8",
        "w0=10", "w1=15", "w2=5", "w3=250"], 1, "m2-gt")
# m3 > w2 -> 1 (bgt @0x635f6)
expect(["lvl=0", "m1=10", "m2=15", "m3=6", "m4=8",
        "w0=10", "w1=15", "w2=5", "w3=250"], 1, "m3-gt")
# m4 > w3 -> 1 (bgt final @0x63610)
expect(["lvl=0", "m1=10", "m2=15", "m3=5", "m4=251",
        "w0=10", "w1=15", "w2=5", "w3=250"], 1, "m4-gt")
# iguales -> 0 (bgt estricto en los cuatro checks)
expect(["lvl=0", "m1=10", "m2=15", "m3=5", "m4=250",
        "w0=10", "w1=15", "w2=5", "w3=250"], 0, "all-eq")
# s16 con signo: espejo -50 (0xFFCE) vs warp 100 -> no es > -> 0
expect(["lvl=0", "m1=0xFFCE", "m2=0", "m3=0", "m4=0",
        "w0=100", "w1=0", "w2=0", "w3=0"], 0, "neg-lt")
# s16 con signo: espejo -50 vs warp -60 (0xFFC4) -> -50 > -60 -> 1
expect(["lvl=0", "m1=0xFFCE", "m2=0", "m3=0", "m4=0",
        "w0=0xFFC4", "w1=0", "w2=0", "w3=0"], 1, "neg-gt")
# s16 overflow: 0x7FFF vs 0x7FFF -> igual -> 0 (con m2/m4 tambien al borde)
expect(["lvl=0", "m1=0x7FFF", "m2=0x7FFF", "m3=0x7FFF", "m4=0x7FFF",
        "w0=0x7FFF", "w1=0x7FFF", "w2=0x7FFF", "w3=0x7FFF"], 0, "s16-max")
# record lvl 1 de la tabla real 0x100460: (20,10,3,2)
expect(["lvl=1", "m1=20", "m2=10", "m3=3", "m4=2",
        "w0=20", "w1=10", "w2=3", "w3=2"], 0, "lvl1-real")
expect(["lvl=1", "m1=19", "m2=11", "m3=3", "m4=2",
        "w0=20", "w1=10", "w2=3", "w3=2"], 1, "lvl1-m2")
# record lvl 2 real: (5,8,20,2)
expect(["lvl=2", "m1=5", "m2=8", "m3=20", "m4=2",
        "w0=5", "w1=8", "w2=20", "w3=2"], 0, "lvl2-real")
expect(["lvl=2", "m1=5", "m2=8", "m3=21", "m4=2",
        "w0=5", "w1=8", "w2=20", "w3=2"], 1, "lvl2-m3")
# record lvl 3 real: (15,15,783,15)
expect(["lvl=3", "m1=15", "m2=15", "m3=783", "m4=15",
        "w0=15", "w1=15", "w2=783", "w3=15"], 0, "lvl3-real")
expect(["lvl=3", "m1=15", "m2=15", "m3=783", "m4=16",
        "w0=15", "w1=15", "w2=783", "w3=15"], 1, "lvl3-m4")
# primer check dominante: m1 > con el resto iguales en lvl 3
expect(["lvl=3", "m1=16", "m2=15", "m3=783", "m4=15",
        "w0=15", "w1=15", "w2=783", "w3=15"], 1, "lvl3-m1")

print("checks %d fails %d" % (checks, len(FAILS)))
for f in FAILS:
    print("FAIL:", f)
sys.exit(1 if FAILS else 0)
