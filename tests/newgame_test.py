#!/usr/bin/env python3
"""Espejo Python del golden de drawNewGame @0x3af70 (u-D9; §107).

Reimplementa la secuencia ELF (titulo, 3 slots con savePos s16 == -1 ->
"Empty", bucle de resaltado con el byte 0x10edf1 releido, cancel) y la
compara contra tests/newgame_golden. Uso: python3 tests/newgame_test.py
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(ROOT, "tests", "newgame_golden")

CASES = {
    "full": dict(cx=480, cy=320, sp=[5, 12, 30], hl=0),
    "empty1": dict(cx=480, cy=320, sp=[5, -1, 30], hl=1),
    "hl2": dict(cx=480, cy=320, sp=[5, -1, 30], hl=2),
}


def espejo(cfg):
    name = [n for n, c in CASES.items() if c is cfg][0]
    cx, cy = cfg["cx"], cfg["cy"]
    out = ["WBOX 0 20 150 0 17",
           "COLOR 0x94a6c4",
           "FONT 3",
           "STR KEY_STR_0 75 30 4",
           "FONT 2"]
    for i in range(3):
        y = cy - 0x71 + i * 0x54
        out.append("UIBOX %d %d 320 80 0 0" % (cx - 0xA0, y))
        out.append("COLOR 0xffffff")
        if cfg["sp"][i] != -1:
            out.append("SAVE_SLOT %d %d %d" % (cx, y + 0xC, i))
        else:
            out.append("STR Empty %d %d 4" % (cx, y + 0x28))
    for i in range(3):
        if i == cfg["hl"]:
            out.append("DRAW_IMG 1 %d %d 0" % (cx - 0x74,
                                               cy - 0x2B + i * 0x54))
    out.append("CANCEL_BUTTON")
    out.append("STATE %s hl=%d" % (name, cfg["hl"]))
    return out


def build(extra):
    bin_i = BIN + ("_san" if any("fsanitize" in e for e in extra) else "")
    r = subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests", "newgame_golden.c"),
                        os.path.join(SRC, "mainmenu.c"),
                        os.path.join(SRC, "grp.c"),
                        os.path.join(SRC, "strtable.c"),
                        os.path.join(SRC, "uitext.c"),
                        os.path.join(SRC, "raster.c"),
                        os.path.join(SRC, "datfile.c"),
                        os.path.join(SRC, "openimgs.c"),
                        os.path.join(SRC, "rng.c"),
                        os.path.join(SRC, "atlas.c"),
                        os.path.join(SRC, "settings.c"),
                        "-o", bin_i,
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
    print("newgame: %d/%d casos OK" % (total - fails, total))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
