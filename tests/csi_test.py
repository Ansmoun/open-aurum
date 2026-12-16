#!/usr/bin/env python3
"""Golden de freeCutSceneImage 0x471d8 (u308): 6 slots de cutSceneImage
0x110008 + tick 0x10670c a 0."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/csi_golden_bin"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "csi_golden.c"),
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
    assert r.returncode == 0, r.stderr or r.stdout
    assert r.stdout.strip().startswith("OK"), r.stdout
    print(r.stdout.strip())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
