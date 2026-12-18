#!/usr/bin/env python3
"""Espejo del golden paintgame (u-D6): paintGame2 @0x22ec4 + paintGame
@0x230e4 segun el trazado §104 de docs/c05_fase2_retrazado.md.

Semantica asm: switch sobre (gamePlayStatus 0x106758) - 1 (case_uqi,
tabla @0x22ede = 26 02 05 08): 1 -> openPaint 0x40ccc; 2 ->
gamePlayingPaint 0x55f80; 3 -> drawLoadStatus 0x22a00; 4 -> arbol sobre
*(u8*)0x10ea41: gameMenuPaint 0x420b8 si el byte ∈ {0,1,2,4,5,0x15,0x1b,
0x1d,0x21,0x22}, si no gamePlayingPaint; default: nada. SIEMPRE despues:
drawFrontScreenEffect 0x67a04; fade 0x106701: si !=0 decrementa, y al ser
0 (tambien si ya era 0) pone 0x106700 = 0; 0x110004 = 1; 0x1066f8 = 0;
drawTouchEffect 0x22e6c; initTouchEvent 0x22e50; play2 0x58b64.
paintGame: paintGame2 + si flag 0x10fedc != 0 -> 0 y spawnMyUnit 0x5b898.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/paintgame_golden_bin"

MENU_SET = {0, 1, 2, 4, 5, 0x15, 0x1B, 0x1D, 0x21, 0x22}

CASES = [
    ("ps1", dict(ps=1, mode=0, fade=0, b6700=0, flag=0, wrapper=True)),
    ("ps2", dict(ps=2, mode=0, fade=0, b6700=0, flag=0, wrapper=False)),
    ("ps3", dict(ps=3, mode=0, fade=0, b6700=0, flag=0, wrapper=False)),
    ("ps4_menu", dict(ps=4, mode=7, fade=0, b6700=0, flag=0, wrapper=False)),
    ("ps4_playing", dict(ps=4, mode=3, fade=0, b6700=0, flag=0,
                         wrapper=False)),
    ("ps4_menu15", dict(ps=4, mode=0x15, fade=0, b6700=0, flag=0,
                        wrapper=True)),
    ("ps_default", dict(ps=0, mode=0, fade=0, b6700=0, flag=0,
                        wrapper=False)),
    ("fade1", dict(ps=3, mode=0, fade=1, b6700=9, flag=0, wrapper=False)),
    ("fade3", dict(ps=3, mode=0, fade=3, b6700=9, flag=0, wrapper=False)),
    ("spawn_on", dict(ps=1, mode=0, fade=0, b6700=0, flag=1, wrapper=True)),
    ("spawn_off", dict(ps=1, mode=0, fade=0, b6700=0, flag=0, wrapper=True)),
]

TAIL = ["DRAW_FRONT_SCREEN_EFFECT", "DRAW_TOUCH_EFFECT", "INIT_TOUCH_EVENT",
        "PLAY2"]


def mirror(cfg, name):
    log = []
    ps = cfg["ps"]
    if ps - 1 == 0:
        log.append("OPEN_PAINT")
    elif ps - 1 == 1:
        log.append("GAME_PLAYING_PAINT")
    elif ps - 1 == 2:
        log.append("DRAW_LOAD_STATUS")
    elif ps - 1 == 3:
        log.append("GAME_MENU_PAINT" if cfg["mode"] in MENU_SET
                   else "GAME_PLAYING_PAINT")
    log.extend(TAIL)
    fade = cfg["fade"]
    b6700 = cfg["b6700"]
    if fade:
        fade -= 1
    if not fade:
        b6700 = 0
    flag = cfg["flag"]
    if cfg["wrapper"] and flag:
        flag = 0
        log.append("SPAWN_MY_UNIT")
    log.append("STATE %s ps=%d fade=%d b6700=%d b110004=%d popup=%d flag=%d"
               % (name, ps, fade, b6700, 1, 0, flag))
    return log


def build(extra):
    bin_i = BIN + ("asan" if any("fsanitize" in e for e in extra) else "")
    r = subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests", "paintgame_golden.c"),
                        os.path.join(SRC, "boot.c"),
                        os.path.join(SRC, "raster.c"),
                        os.path.join(SRC, "uitext.c"),
                        os.path.join(SRC, "strtable.c"),
                        os.path.join(SRC, "datfile.c"),
                        os.path.join(SRC, "grp.c"),
                        os.path.join(SRC, "openimgs.c"),
                        os.path.join(SRC, "rng.c"),
                        os.path.join(SRC, "atlas.c"),
                        "/tmp/audiostub.c",
                        "-o", bin_i, "-lm"] +
                       extra, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr)
        sys.exit(1)
    return bin_i


def main():
    fails = 0
    total = 0
    for extra in (["-O2"], ["-O1", "-g", "-fsanitize=address,undefined"]):
        bin_i = build(extra)
        for name, cfg in CASES:
            total += 1
            r = subprocess.run([bin_i, name], capture_output=True, text=True)
            got = r.stdout.strip().splitlines()
            exp = mirror(cfg, name)
            if got != exp:
                fails += 1
                print("%s FALLO\n  esperado: %s\n  obtenido: %s" % (
                    name, exp, got))
            else:
                print("%s OK" % name)
    print("paintgame: %d/%d casos OK x2 configs" % (total - fails, total))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
