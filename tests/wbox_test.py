#!/usr/bin/env python3
"""Golden de drawGameUIBaseWidthBox 0x61208 (u311): geometria del asm
(edge 0x1b, slice 0x20, tile 7, src (0,0), cap 0x3c) contra el port
grp_ui_width_box. Valores espejo calculados independientemente."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/wbox_golden_bin"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "wbox_golden.c"),
                         os.path.join(SRC, "grp.c"),
                         os.path.join(SRC, "raster.c"),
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
    lines = r.stdout.strip().splitlines()
    assert lines[0] == "painted 3200 checksum 6163488", lines[0]
    assert lines[1] == "10 31 2b 2b 4b", lines[1]
    print("OK 2 checks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
