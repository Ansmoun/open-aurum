#!/usr/bin/env python3
"""Golden de freeGamePlayingImgs @0x606b8 (u286).

Espejo desde el asm (capstone + dynsym, u286): 5 bl en orden fijo a
load* 0x603cc/0x6048c/0x60504/0x6057c/0x605f4. Compila
tests/gpi_golden.c + port/src/zone.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/gpi_golden_bin"

checks = 0


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "gpi_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    r = subprocess.run([BIN], capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    got = r.stdout.strip()
    want = "1,2,3,4,5"
    assert got == want, (got, want)
    checks += 1
    print("gpi_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
