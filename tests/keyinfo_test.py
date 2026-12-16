#!/usr/bin/env python3
"""Golden de drawKeyInfo 0x3d2bc (u307): gate touch + tabla 23 bytes
@0x77819 + GRP_DrawSubImage 11x11 con sub-rect (off*11, 0)."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/keyinfo_golden_bin"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "keyinfo_golden.c"),
                         os.path.join(SRC, "minimap.c"),
                         os.path.join(SRC, "grp.c"),
                         os.path.join(SRC, "raster.c"),
                         os.path.join(SRC, "uitext.c"),
                         os.path.join(SRC, "rng.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "unitstatus.c"), "-o", BIN],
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
