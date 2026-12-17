#!/usr/bin/env python3
"""Golden de drawCriticalPrint @0x48c50 (u544, contract_combate §5.2).

El espejo se calcula desde el ASM, no desde el C del port:

- Bucle de 10 records de 0xc sobre criticalPrint (0x110024 via GOT
  0x79970; literal crudo 0x30d16 @0x48d24, base 0x48c5a), fin +0x78.
- SOLO tipo == 0 dibuja (bmi @0x48c66 + cmp r5,#0 / bne @0x48c7e-80):
  corrección (1) al contrato ("tipo >= 0 dibuja" era incorrecto).
- subtipo (s8)rec[6] == 9 -> setShake(7,5) + createParticleObject con
  (s16)rec[2]/(s16)rec[4], 1, 0, 0.
- scale = 0xa - subtipo; GRP_SetScale(scale); scale > 6 ->
  GRP_SetAlpha(0x96).
- x = (s16)((u16)rec[2] - camx) @0x48cc0-c2; y = (s16)((u16)rec[4] -
  camy) - 0x2d @0x48cc4-cc: corrección (2), el -0x2d es sobre Y.
- icono = combatEffectImg[0] (ldr r0,[r3] @0x48cdc sin offset):
  corrección (3); el "índice scale*2" del contrato es el offset Y del
  icono: y_icono = y - 6*scale ((scale - scale*4) << 1 @0x48cd0-da).
- GRP_SetScale(5); scale > 6 -> GRP_SetAlpha(0x96).
- drawImageNumber(valor u32 rec[8], x, y, 4, 0, 0, 3, 0): corrección
  (4), r3 = 4 y el 3 va en sp+8 (@0x48d00-06).

Compila tests/critprint_golden.c + port/src/combat.c y sus deps.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/critprint_golden_bin"

FAILS = []


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def mirror(camx, camy, recs):
    out = []
    icons = 0
    table = [(0, 0, 0, 0, 0)] * 10      # el buffer inicia a cero: tipo 0
    for i, rec in enumerate(recs):      # dibuja (como el .bss del binario)
        table[i] = rec
    for (tipo, rx, ry, sub, val) in table:
        t = s8(tipo)
        if t < 0 or t != 0:
            continue
        x16 = s16(rx)
        y16 = s16(ry)
        sb = s8(sub)
        if sb == 9:
            out.append("SHAKE 7 5")
            out.append("PART %d %d 1 0 0" % (x16, y16))
        scale = 0xA - sb
        out.append("SCALE %d" % scale)
        if scale > 6:
            out.append("ALPHA 150")
        x = s16((rx & 0xFFFF) - (camx & 0xFFFF))
        y = s16((ry & 0xFFFF) - (camy & 0xFFFF)) - 0x2D
        out.append("ICON 4096 %d %d 4 0 0" % (x, y - 6 * scale))
        out.append("SCALE 5")
        if scale > 6:
            out.append("ALPHA 150")
        out.append("NUM %d %d %d 4 0 0 3 0" % (val & 0xFFFFFFFF, x, y))
        icons += 1
    out.append("END %d" % icons)
    return out


def run(camx, camy, recs):
    lines = ["cam %d %d" % (camx, camy)]
    for i, (tipo, rx, ry, sub, val) in enumerate(recs):
        lines.append("rec %d %d %d %d %d %d" % (i, tipo, rx, ry, sub, val))
    lines.append("end")
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    assert r.returncode == 0, (lines, r.stderr)
    return r.stdout.splitlines()


def check(name, camx, camy, recs):
    got = run(camx, camy, recs)
    want = mirror(camx, camy, recs)
    if got != want:
        FAILS.append(name)
        print("FALLO %s" % name)
        for i, (g, w) in enumerate(zip(got + [None] * len(want),
                                       want + [None] * len(got))):
            if g != w:
                print("  linea %d: C=%r espejo=%r" % (i, g, w))
        return
    print("ok %s" % name)


def main():
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(TESTS, "critprint_golden.c"),
         os.path.join(SRC, "combat.c"), os.path.join(SRC, "skill.c"),
         os.path.join(SRC, "move.c"), os.path.join(SRC, "event.c"),
         os.path.join(SRC, "unitpool.c"), os.path.join(SRC, "paperdoll.c"),
         os.path.join(SRC, "unitstat.c"), os.path.join(SRC, "atlas.c"),
         os.path.join(SRC, "raster.c"), os.path.join(SRC, "datfile.c"),
         os.path.join(SRC, "blade.c"), os.path.join(SRC, "unitstatus.c"),
         os.path.join(SRC, "rng.c"), os.path.join(SRC, "item.c"),
         os.path.join(SRC, "question.c"),
         os.path.join(SRC, "effectstate.c"),
         "-o", BIN, "-lm"], capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    check("cp_vacio", 0, 0, [])
    check("cp_basico", 0, 0, [(0, 100, 200, 5, 1234)])
    check("cp_sub9", 0, 0, [(0, 50, 60, 9, 7)])
    check("cp_alpha", 0, 0, [(0, 10, 20, 3, 99)])
    check("cp_scale10", 0, 0, [(0, 10, 20, 0, 1)])
    check("cp_subeq4", 0, 0, [(0, 10, 20, 4, 1)])
    check("cp_subneg", 0, 0, [(0, 10, 20, 0xFF, 1)])
    check("cp_tipo1", 0, 0, [(1, 10, 20, 5, 1)])
    check("cp_tiponeg", 0, 0, [(0xFF, 10, 20, 5, 1)])
    check("cp_cam", 300, 200, [(0, 400, 300, 5, 42)])
    # wrap u16 de la resta con camara: x=-1, cam=1 -> (s16)(0xfffe) = -2
    check("cp_wrap", 1, 1, [(0, -1, -1, 5, 9)])
    check("cp_wrapcam", 0xFFFF, 0xFFFF, [(0, 0, 0, 5, 0)])
    check("cp_valmax", 0, 0, [(0, 0, 0, 9, 0xFFFFFFFF)])
    check("cp_s16lim", 0, 0, [(0, -32768, 32767, 9, 305419896)])
    recs = []
    for i in range(10):
        recs.append((0 if i % 3 == 0 else (1 if i % 3 == 1 else 0xFE),
                     100 + i * 13, 200 - i * 7, (i * 2) % 12, i * 1111))
    check("cp_10rec", 150, 90, recs)

    print("%d fallos" % len(FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
