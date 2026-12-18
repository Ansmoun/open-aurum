#!/usr/bin/env python3
"""Espejo Python del golden de GameMainInit @0x23098 (u-D7; §105).

Reimplementa el slice observable (orden GL_Init/GL_FontInit/startGameInit,
mapeo de locale y estados) y lo compara contra tests/gamemaininit_golden
para cada caso. Uso: python3 tests/gamemaininit_test.py
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")

GOLDEN = "tests/gamemaininit_golden"

CASES = {
    "ko": ("ko_KR", 480, 320, 480, 320),
    "ja": ("ja_JP", 480, 320, 480, 320),
    "en": ("en_US", 480, 320, 480, 320),
    "sizes": ("ko", 800, 480, 854, 480),
}


def locale_type(lang):
    if lang in ("ko_KR", "ko"):
        return 1
    if lang in ("ja_JP", "ja"):
        return 2
    return 0


def espejo(caso):
    lang, w, h, lw, lh = CASES[caso]
    out = ["GL_INIT %d %d %d %d" % (w, h, lw, lh), "GL_FONT_INIT"]
    loc = locale_type(lang)
    out.append("STATE %s locale=%d menu=%d play=%d"
               % (caso, loc, 1 if loc == 1 else 4, 1))
    return out


def main():
    subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(ROOT, "tests", "gamemaininit_golden.c"),
         os.path.join(SRC, "boot.c"),
         os.path.join(SRC, "raster.c"),
         os.path.join(SRC, "uitext.c"),
         os.path.join(SRC, "strtable.c"),
         os.path.join(SRC, "datfile.c"),
         os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "openimgs.c"),
         os.path.join(SRC, "rng.c"),
         os.path.join(SRC, "atlas.c"),
         os.path.join(SRC, "settings.c"),
         "-lm", "-o", GOLDEN],
        check=True)
    fallos = 0
    for caso in sorted(CASES):
        r = subprocess.run([GOLDEN, caso], capture_output=True, text=True)
        if r.returncode != 0:
            print("FALLO %s: rc=%d %s" % (caso, r.returncode, r.stderr))
            fallos += 1
            continue
        got = r.stdout.splitlines()
        want = espejo(caso)
        if got == want:
            print("OK %s: %s" % (caso, " | ".join(got)))
        else:
            fallos += 1
            print("FALLO %s:\n  esperado %s\n  obtenido %s"
                  % (caso, want, got))
    total = len(CASES)
    print("gamemaininit: %d/%d casos OK" % (total - fallos, total))
    return 1 if fallos else 0


if __name__ == "__main__":
    sys.exit(main())
