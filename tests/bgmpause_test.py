#!/usr/bin/env python3
"""Espejo Python del golden de BGM_PlayMusic/BGM_PauseMusic (u-D10; §108).

BGM_PlayMusic @0x6c0fe = wrapper de JNI_StartBGMSound @0x1c470; el hook
sustituye al JNI (no observable en host). BGM_PauseMusic @0x6c106 =
bx lr (no-op). Uso: python3 tests/bgmpause_test.py
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(ROOT, "tests", "bgmpause_golden")

CASES = {
    "play": ["JNI_START_BGM_SOUND", "DONE"],
    "pause": ["DONE"],
}


def build(extra):
    bin_i = BIN + ("_san" if any("fsanitize" in e for e in extra) else "")
    r = subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests", "bgmpause_golden.c"),
                        os.path.join(SRC, "audio.c"), "-o", bin_i,
                        "-lm"] + extra, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr)
        sys.exit(1)
    return bin_i


def main():
    fails = 0
    total = 0
    for extra in (["-O2"], ["-O1", "-g", "-fsanitize=address,undefined"]):
        bin_i = build(extra)
        for name, exp in CASES.items():
            total += 1
            r = subprocess.run([bin_i, name], capture_output=True, text=True)
            got = r.stdout.strip().splitlines()
            if got != exp:
                fails += 1
                print("%s FALLO\n  esperado: %s\n  obtenido: %s" % (
                    name, exp, got))
            else:
                print("OK %s" % name)
    print("bgmpause: %d/%d casos OK" % (total - fails, total))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
