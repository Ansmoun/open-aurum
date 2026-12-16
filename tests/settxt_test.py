#!/usr/bin/env python3
"""Golden de settingDisplayTxt 0x48ff8 (u309): productor de la cola de
3 paginas (msg 0x110a3a / timers 0x110ad0 / shift 0x110adc)."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/settxt_golden_bin"


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "settxt_golden.c"),
                         os.path.join(SRC, "war.c"),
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
