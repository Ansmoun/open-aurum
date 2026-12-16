#!/usr/bin/env python3
"""Golden de drawGameUIBase4EdgeBox 0x60ea8 (u312): geometria del asm
(esquinas 10x10, fill, tiras pares, restos 1px) contra el port grp_ui_box.
Valores espejo calculados independientemente."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/ebox_golden_bin"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "ebox_golden.c"),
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
    assert lines[0] == "painted 2332 checksum 2661762", lines[0]
    assert lines[1] == "10 24 10 24 04 10", lines[1]
    print("OK 2 checks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
