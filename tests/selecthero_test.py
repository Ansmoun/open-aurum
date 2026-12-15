#!/usr/bin/env python3
"""Golden de selecthero.c (selectWeaponKey @0x3a938 + selectHeroTouch
@0x3a7b0, adaptacion del selector de heroe, estado 0x17).

El espejo python se calcula desde el ELF original, no desde el C del port:
- selectWeaponKey 0x3a938..0x3aa4a (304 B, 1 pool 0x3aa4c): gate byte
  *(u8*)*(GOT) != 0; switch key: -3/0x34 izq (sel==0 -> 2, si no sel-1),
  -4/0x36 der (sel==2 -> 0, si no sel+1), -5/0x35 confirm
  (dialogImgNumber=0 + freeDialogHeadImg + deleteUnit preview +
  selectUnitId=sel + setLoadType(1) + play(0x1b,0)), -0x10/0x30 cancel
  (idem liberacion + setGameStatusGameMenu(8) + play(0x1c,0)).
  El bloque comun de flechas (0x3a840 en touch / 0x3a9a0 en key) escribe
  selectHeroIdx Y dialogImgNumber = nuevo idx y regenera la preview via
  addNewUnit(6*idx,0) — en el port eso lo hace rayapp (SELH_CHANGED).
- selectHeroTouch: 4 rects (contract_unidades §11) con closePointToRect
  0x22fac: x<=px<=x+w && y<=py<=y+h (coordenadas no negativas; verificado
  insn-a-insn: cmp/bgt x2 + carry adcs @0x22fc4..cc, u8 @0x22fce..d0).
  Orden: der, izq, confirm (sin sfx), cancel (play 0x1c).
Compila tests/selecthero_golden.c + port/src/selecthero.c (y deps
atlas/grp/strtable/uitext; audioPlaySfx stubbed en el driver).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/selecthero_golden_bin"

checks = 0

SELH_NONE, SELH_CHANGED, SELH_CONFIRM, SELH_CANCEL = 0, 1, 2, 3


def run(*args):
    r = subprocess.run([BIN, ROOT_SRC_ARG, *map(str, args)],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.returncode, r.stderr)
    out = {}
    for part in r.stdout.strip().split():
        k, v = part.split("=", 1)
        out[k] = v
    return out["ret"], int(out["sel"]), out["sfx"]


ROOT_SRC_ARG = os.path.join(ROOT, "extracted", "assets", "res")


def mirror_key(key, sel):
    """selectWeaponKey @0x3a938 (sin el gate de tecla global: vive en el
    caller del motor; rayapp solo llama con tecla pulsada)."""
    if key in (-3, 0x34):
        return (str(SELH_CHANGED), 2 if sel == 0 else sel - 1, "-")
    if key in (-4, 0x36):
        return (str(SELH_CHANGED), 0 if sel == 2 else sel + 1, "-")
    if key in (-5, 0x35):
        return (str(SELH_CONFIRM), sel, "1b")
    if key in (-0x10, 0x30):
        return (str(SELH_CANCEL), sel, "1c")
    return (str(SELH_NONE), sel, "-")


def in_rect(px, py, x, y, w, h):
    return x <= px <= x + w and y <= py <= y + h


def mirror_touch(tx, ty, w, h, sel):
    """selectHeroTouch §11: 4 rects en orden; CY = h/2 (SCRHEIGHT/2)."""
    cy = h // 2
    if in_rect(tx, ty, w - 0x4B, cy + 0x32, 0x28, 0x28):
        return (str(SELH_CHANGED), 0 if sel == 2 else sel + 1, "-")
    if in_rect(tx, ty, w - 0xF5, cy + 0x32, 0x28, 0x28):
        return (str(SELH_CHANGED), 2 if sel == 0 else sel - 1, "-")
    if in_rect(tx, ty, w - 0xF0, cy + 0x6E, 0xC8, 0x20):
        return (str(SELH_CONFIRM), sel, "-")
    if in_rect(tx, ty, w - 0x1F, 0, 0x1F, 0x1F):
        return (str(SELH_CANCEL), sel, "1c")
    return (str(SELH_NONE), sel, "-")


def main():
    global checks
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(ROOT, "tests", "selecthero_golden.c"),
         os.path.join(SRC, "selecthero.c"), os.path.join(SRC, "atlas.c"),
         os.path.join(SRC, "grp.c"), os.path.join(SRC, "strtable.c"),
         os.path.join(SRC, "uitext.c"), os.path.join(SRC, "raster.c"),
         os.path.join(SRC, "settings.c"), os.path.join(SRC, "paperdoll.c"),
         os.path.join(SRC, "datfile.c"),
         "-o", BIN, "-lm"],
        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    W, H = 480, 320

    # 1) enter: case 0x17 de setGameStatusGameMenu @0x2a0b8 -> sel = 0.
    ret, sel, sfx = run("enter")
    assert sel == 0, sel
    checks += 1

    # 2) key: 8 codigos del switch + no-manejada, sel 0..2.
    for key in (-3, 0x34, -4, 0x36, -5, 0x35, -0x10, 0x30, 7):
        for sel0 in (0, 1, 2):
            er, esel, esfx = mirror_key(key, sel0)
            ret, sel, sfx = run("key", key, sel0)
            assert (ret, sel, sfx) == (er, esel, esfx), \
                (key, sel0, (ret, sel, sfx), (er, esel, esfx))
            checks += 1

    # 3) touch: bordes y esquinas de los 4 rects (inclusive) + fuera.
    rects = [
        (W - 0x4B, 160 + 0x32, 0x28, 0x28),   # der
        (W - 0xF5, 160 + 0x32, 0x28, 0x28),   # izq
        (W - 0xF0, 160 + 0x6E, 0xC8, 0x20),   # confirm
        (W - 0x1F, 0, 0x1F, 0x1F),            # cancel
    ]
    pts = []
    for (x, y, w, h) in rects:
        pts += [(x, y), (x + w, y), (x, y + h), (x + w, y + h),
                (x + w // 2, y + h // 2), (x - 1, y), (x, y - 1),
                (x + w + 1, y + h // 2), (x + w // 2, y + h + 1)]
    pts += [(0, 0), (W - 1, H - 1), (W // 2, H // 2)]
    for (tx, ty) in pts:
        for sel0 in (0, 1, 2):
            er, esel, esfx = mirror_touch(tx, ty, W, H, sel0)
            ret, sel, sfx = run("touch", tx, ty, W, H, sel0)
            assert (ret, sel, sfx) == (er, esel, esfx), \
                (tx, ty, sel0, (ret, sel, sfx), (er, esel, esfx))
            checks += 1

    # 4) precedencia y borde exclusivo: (x+w+1, y+h+1) del rect der cae
    #    fuera (closePointToRect es inclusivo en x+w/y+h, verificado).
    ret, sel, sfx = run("touch", W - 0x4B + 0x28 + 1, 160 + 0x32 + 0x28 + 1,
                        W, H, 1)
    assert ret == str(SELH_NONE), (ret, sel, sfx)
    checks += 1

    print(f"OK selecthero: {checks} checks")
    return 0


if __name__ == "__main__":
    sys.exit(main())
