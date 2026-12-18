#!/usr/bin/env python3
"""Espejo Python del golden de drawMainMenuOption @0x2d8bc (u-D8; §106).

Reimplementa la secuencia ELF (box, color, fonts, string, cancel, gate
optionMenuDepth==1, drawOptionData con offsets 0x8c/0x54 y ldrsb con
signo, optionDataTouch/Key con puntero) y la compara contra
tests/optmainmenu_golden. Uso: python3 tests/optmainmenu_test.py
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(ROOT, "tests", "optmainmenu_golden")

CASES = {
    "depth1": dict(depth=1, cx=480, cy=320, arg=2),
    "depth0": dict(depth=0, cx=480, cy=320, arg=2),
    "neg_arg": dict(depth=1, cx=480, cy=320, arg=0xFB),
}


def s8(v):
    return v - 256 if v >= 128 else v


def espejo(cfg):
    name = [n for n, c in CASES.items() if c is cfg][0]
    out = ["BOX 0 20 150 0 17",
           "COLOR 0x94a6c4",
           "FONT 3",
           "STR Y_STR_2 75 30 4",
           "FONT 2",
           "CANCEL_BUTTON"]
    if cfg["depth"] == 1:
        sel = s8(cfg["arg"])
        out.append("OPT_DATA %d %d %d"
                   % (cfg["cx"] - 0x8c, cfg["cy"] - 0x54, sel))
        out.append("OPT_TOUCH ptr=1 val=%d" % cfg["arg"])
        out.append("OPT_KEY ptr=1 val=%d" % cfg["arg"])
    out.append("STATE %s depth=%d" % (name, cfg["depth"]))
    return out


def build(extra):
    bin_i = BIN + ("_san" if any("fsanitize" in e for e in extra) else "")
    r = subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests", "optmainmenu_golden.c"),
                        os.path.join(SRC, "optionsmenu.c"), "-o", bin_i,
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
        for name, cfg in CASES.items():
            total += 1
            r = subprocess.run([bin_i, name], capture_output=True, text=True)
            got = r.stdout.strip().splitlines()
            exp = espejo(cfg)
            if got != exp:
                fails += 1
                print("%s FALLO\n  esperado: %s\n  obtenido: %s" % (
                    name, exp, got))
            else:
                print("OK %s" % name)
    print("optmainmenu: %d/%d casos OK" % (total - fails, total))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
