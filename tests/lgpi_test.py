#!/usr/bin/env python3
"""Golden de loadGamePlayingImgs 0x606a0 (u306): gemelo de
freeGamePlayingImgs (u286) — orden fijo 1..5 de los 5 load*."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/lgpi_golden_bin"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "lgpi_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    r = subprocess.run([BIN], capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    got = r.stdout.strip()
    assert got == "1,2,3,4,5", got
    print("OK 1 check")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
