#!/usr/bin/env python3
"""Espejo del golden optionskey (u-D5): pagina GAME de optionDataKey
@0x2d660 segun el trazado §102 de docs/c05_fase2_retrazado.md.

Semantica asm (GAME page):
- -3/0x34 CONFIRMO PLANO: toggles de filas 0..3 (0x106749 vibration,
  0x10e99a minimap, 0x10673e music, 0x10673d sfx) SIN llamadas de audio;
  fila 4: no-op (solo el ajuste togglea 0x106739 = entrar a PORT).
- -5/-4/0x35/0x36 AJUSTE: mismos toggles + efectos: fila 2 apagando
  music -> BGM_StopMusic; encendiendola -> play(track,1) (gate
  (s8)0x10ea41==9 del asm, siempre cierto en el contexto options del
  port — adaptacion documentada); fila 3 encendida -> play(0x1b);
  fila 4 -> 0x106739 (pagina PORT del port).
- -0x10/0x30 BACK: saveOption + play(0x1c) + pending=1 (port; el asm
  ramifica por gamePlayStatus — errata 6, adaptacion).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/optionskey_golden_bin"

CASES = {
    "plano_vib": dict(row=0, key=-3, music=0,
                      exp=["STATE plano_vib vib=1 minimap=0 music=0 sfx=0 "
                           "page=0 pending=0 cursor=0"]),
    "plano_music": dict(row=2, key=0x34, music=1,
                        exp=["STATE plano_music vib=0 minimap=0 music=0 "
                             "sfx=0 page=0 pending=0 cursor=2"]),
    "plano_fila4": dict(row=4, key=-3, music=0,
                        exp=["STATE plano_fila4 vib=0 minimap=0 music=0 "
                             "sfx=0 page=0 pending=0 cursor=4"]),
    "ajuste_36_music_off": dict(row=2, key=0x36, music=1,
                                exp=["STOP_BGM",
                                     "STATE ajuste_36_music_off vib=0 "
                                     "minimap=0 music=0 sfx=0 page=0 "
                                     "pending=0 cursor=2"]),
    "ajuste_neg4_sfx": dict(row=3, key=-4, music=0,
                            exp=["SFX 27",
                                 "STATE ajuste_neg4_sfx vib=0 minimap=0 "
                                 "music=0 sfx=1 page=0 pending=0 cursor=3"]),
    "ajuste_35_fila4": dict(row=4, key=0x35, music=0,
                            exp=["STATE ajuste_35_fila4 vib=0 minimap=0 "
                                 "music=0 sfx=0 page=1 pending=0 cursor=0"]),
    "back_neg10": dict(row=1, key=-0x10, music=0,
                       exp=["SFX 28",
                            "STATE back_neg10 vib=0 minimap=0 music=0 sfx=0 "
                            "page=0 pending=1 cursor=1"]),
    "back_0x30": dict(row=0, key=0x30, music=0,
                      exp=["SFX 28",
                           "STATE back_0x30 vib=0 minimap=0 music=0 sfx=0 "
                           "page=0 pending=1 cursor=0"]),
}


def build(extra):
    bin_i = BIN + ("asan" if any("fsanitize" in e for e in extra) else "")
    r = subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests", "optionskey_golden.c"),
                        os.path.join(SRC, "optionsmenu.c"), "-o", bin_i,
                        "-lm"] + extra, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr)
        sys.exit(1)
    return bin_i


def main():
    fails = 0
    for extra in (["-O2"], ["-O1", "-g", "-fsanitize=address,undefined"]):
        bin_i = build(extra)
        for name, cfg in CASES.items():
            r = subprocess.run([bin_i, name], capture_output=True, text=True)
            got = r.stdout.strip().splitlines()
            exp = []
            row, key = cfg["row"], cfg["key"]
            vib = mm = 0
            music = cfg["music"]
            sfx = 0
            page = 0
            pending = 0
            if key in (-3, 0x34):
                if row == 0:
                    vib ^= 1
                elif row == 1:
                    mm ^= 1
                elif row == 2:
                    music ^= 1
                elif row == 3:
                    sfx ^= 1
            elif key in (-5, 0x35, -4, 0x36):
                if row == 0:
                    vib ^= 1
                elif row == 1:
                    mm ^= 1
                elif row == 2:
                    music ^= 1
                    if not music:
                        exp.append("STOP_BGM")
                    else:
                        exp.append("PLAY_BGM 0")
                elif row == 3:
                    sfx ^= 1
                    if sfx:
                        exp.append("SFX 27")
                elif row == 4:
                    page = 1
                    row = 0
            elif key in (-0x10, 0x30):
                exp.append("SAVE")
                exp.append("SFX 28")
                pending = 1
            exp.append("STATE %s vib=%d minimap=%d music=%d sfx=%d page=%d "
                       "pending=%d cursor=%d" % (name, vib, mm, music, sfx,
                                                 page, pending, row))
            if got != exp:
                fails += 1
                print("%s FALLO\n  esperado: %s\n  obtenido: %s" % (
                    name, exp, got))
            else:
                print("%s OK" % name)
    print("optionskey: %d/%d casos OK x2 configs" % (16 - fails, 16))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
