#!/usr/bin/env python3
"""Golden de levelup.c contra el asm verificado (levelUp @0x6fca4,
checkLevelUp @0x6fd48, getExp @0x6fd74; curva, gates, caps y quirk del
clobber de resetMyStat). Compila tests/levelup_golden.c + port/src/levelup.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/levelup_golden_bin"

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(ROOT, "tests", "levelup_golden.c"),
                     os.path.join(SRC, "levelup.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
r = subprocess.run([BIN], capture_output=True, text=True)
print(r.stdout, end="")
sys.exit(r.returncode)
