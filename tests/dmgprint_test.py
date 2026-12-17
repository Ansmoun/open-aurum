#!/usr/bin/env python3
"""Golden de drawDamagePrint @0x467c8 (u545, contract_combate §5.1).

El espejo se calcula desde el ASM, no desde el C del port:

- 20 records de 0xc sobre damagePrint (0x11009c); tipo < 0 o > 0xf ->
  siguiente record. Camara u16 (fieldMap +0x519e/+0x51a0), resta
  truncada a u16 y sxth en cada uso.
- Jumptable uhi @0x46812 verificada word a word:
  0 -> escala {8:5,7:15,6:10,5:8,4:5,resto:0} (GRP_SetScale 0x69240);
       sub<=2: strh rec[4]-=6 (MUTA el record, el draw usa el y original)
       + SetAlpha(0x28*(sub+1)); sub 3..4: SetAlpha(0xc8);
       NUM(valor, x, y, 4, sp0=0, 0, 3, 0).
  1/5/6/10/11/12/13 -> SetColor(0xff0000/0xff00/0xff/0x499aff/0xf03845/
       0xe8bb00/0x12c709) + NUM(valor, x, y, 4, sp0=4, 0, 3, 0).
       CORRECCION u545: 12/13 NO llevan bloque extra.
  2 -> sub<=2: SetAlpha(0x32*sub+0x37); SUB(x, y, 0x2f, 0x15,
       gpi[4], srcy=0x2f, 0, 0, 0).
  4 -> igual con srcy=0.
  7 -> sub<=2: SetAlpha(0x32*sub+0x37); IMG(gpi[5], x, y, 0, 0).
  8 -> idx {7:1,6:2,5:3,4:4,resto:5} sobre combatEffectImg;
       sub>3 -> SetAlpha(0xc8), si no SetAlpha(0x32*sub) (muls signed);
       IMGEX(cei[idx], x, y, 4, 7, 1). CORRECCION u545: r3=4, sp0=7.
  9 -> skip si (s8)sub<=4 y sub impar; ox=2*(10-sub);
       SUB(x-ox, y-ox, 0xc, 0xc, cei[14], 0, 0, 4, 0),
       SUB(x-ox, y+ox, ..., srcy=0xc), SUB(x+ox, y-ox, 0xd, 0xc, srcy
       0x18), SUB(x+ox, y+ox, 0xa, 0xc, srcy=0x25).
       CORRECCION u545: d1 es (x-ox, y-ox), no (x-ox, y).
  3 -> skip.
  14/15 -> SetColor + NUM(valor, x-0xf, y, 3, sp0=4, 0, 3, 0) +
       SUBEX(x-0x1e, y, 0xb, 0xb, gpi[0], 0x8b, 0, 3, 4, 0).
       CORRECCION u545: el bloque extra es exclusivo de 14/15 y r3=h=0xb.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/dmgprint_golden_bin"

FAILS = []

GPI = [0x1000 + i * 0x10 for i in range(8)]
CEI = [0x2000 + i * 0x10 for i in range(16)]

DRAW_COMMON = (4, 4, 0, 3, 0)     # r3=4, sp0=4, sp4=0, sp8=3, spc=0


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def sx(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def mirror(camx, camy, recs):
    table = [[0, 0, 0, 0, 0] for _ in range(20)]
    for i, rec in enumerate(recs):
        table[i] = list(rec)
    out = []
    for i, rec in enumerate(table):
        tipo, rx, ry, sub_u, val = rec
        t = s8(tipo)
        if t < 0 or t > 0xF:
            continue
        x = sx((rx & 0xFFFF) - (camx & 0xFFFF))
        y = sx((ry & 0xFFFF) - (camy & 0xFFFF))
        sub = s8(sub_u)
        val &= 0xFFFFFFFF
        if t == 0:
            sc = 5 if sub_u == 8 else {7: 0xF, 6: 0xA, 5: 8, 4: 5}.get(sub, 0)
            out.append("SETSCALE %d" % sc)
            if sub <= 2:
                table[i][2] = (ry & 0xFFFF) - 6 & 0xFFFF
                out.append("SETALPHA %d" % (0x28 * (sub + 1)))
            elif sub <= 4:
                out.append("SETALPHA 200")
            out.append("NUM %d %d %d %d %d %d %d %d" % (val, x, y, 4, 0,
                                                        0, 3, 0))
        elif t in (1, 5, 6, 10, 11, 12, 13):
            color = {1: 0xFF0000, 5: 0xFF00, 6: 0xFF, 10: 0x499AFF,
                     11: 0xF03845, 12: 0xE8BB00, 13: 0x12C709}[t]
            out.append("SETCOLOR %d" % color)
            out.append("NUM %d %d %d %d %d %d %d %d" % ((val, x, y) +
                                                        DRAW_COMMON))
        elif t == 2:
            if sub <= 2:
                out.append("SETALPHA %d" % (0x32 * sub + 0x37))
            out.append("SUB %d %d %d %d %d %d %d %d %d" %
                       (x, y, 0x2F, 0x15, GPI[4], 0x2F, 0, 0, 0))
        elif t == 4:
            if sub <= 2:
                out.append("SETALPHA %d" % (0x32 * sub + 0x37))
            out.append("SUB %d %d %d %d %d %d %d %d %d" %
                       (x, y, 0x2F, 0x15, GPI[4], 0, 0, 0, 0))
        elif t == 7:
            if sub <= 2:
                out.append("SETALPHA %d" % (0x32 * sub + 0x37))
            out.append("IMG %d %d %d %d %d" % (GPI[5], x, y, 0, 0))
        elif t == 8:
            if sub_u == 7:
                idx = 1
            elif sub == 6:
                idx = 2
            elif sub == 5:
                idx = 3
            elif sub == 4:
                idx = 4
            else:
                idx = 5
            if sub > 3:
                out.append("SETALPHA 200")
            else:
                out.append("SETALPHA %d" % (0x32 * sub))
            out.append("IMGEX %d %d %d %d %d %d" % (CEI[idx], x, y, 4, 7, 1))
        elif t == 9:
            if sub <= 4 and (sub_u & 1):
                continue
            ox = (0xA - sub) * 2
            out.append("SUB %d %d %d %d %d %d %d %d %d" %
                       (x - ox, y - ox, 0xC, 0xC, CEI[14], 0, 0, 4, 0))
            out.append("SUB %d %d %d %d %d %d %d %d %d" %
                       (x - ox, y + ox, 0xC, 0xC, CEI[14], 0xC, 0, 4, 0))
            out.append("SUB %d %d %d %d %d %d %d %d %d" %
                       (x + ox, y - ox, 0xD, 0xC, CEI[14], 0x18, 0, 4, 0))
            out.append("SUB %d %d %d %d %d %d %d %d %d" %
                       (x + ox, y + ox, 0xA, 0xC, CEI[14], 0x25, 0, 4, 0))
        elif t in (14, 15):
            out.append("SETCOLOR %d" % (0x499AFF if t == 14 else 0xF03845))
            out.append("NUM %d %d %d %d %d %d %d %d" %
                       (val, x - 0xF, y, 3, 4, 0, 3, 0))
            out.append("SUBEX %d %d %d %d %d %d %d %d %d %d" %
                       (x - 0x1E, y, 0xB, 0xB, GPI[0], 0x8B, 0, 3, 4, 0))
    out.append("END")
    for i in range(20):
        out.append("R %d %d" % (i, table[i][2] & 0xFFFF))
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
         os.path.join(TESTS, "dmgprint_golden.c"),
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

    for tipo in range(16):
        check("dp_t%d" % tipo, 0, 0, [(tipo, 100, 200, 5, 77)])
    check("dp_tneg", 0, 0, [(-1, 100, 200, 5, 77)])
    check("dp_t0x80", 0, 0, [(0x80, 100, 200, 5, 77)])
    check("dp_t16", 0, 0, [(16, 100, 200, 5, 77)])
    for sub in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xFF, 0x83):
        check("dp_t0_s%d" % sub, 50, 60, [(0, 100, 200, sub, 9)])
    for sub in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xFF):
        check("dp_t8_s%d" % sub, 0, 0, [(8, 30, 40, sub, 12)])
    for sub in (0, 1, 2, 3, 4, 5, 6, 10, 0xFF):
        check("dp_t9_s%d" % sub, 0, 0, [(9, 30, 40, sub, 1)])
    for sub in (0, 2, 3, 0xFF):
        for t in (2, 4, 7):
            check("dp_t%d_s%d" % (t, sub), 0, 0, [(t, 10, 20, sub, 5)])
    check("dp_cam", 300, 200, [(1, 400, 300, 5, 1), (14, 350, 250, 9, 2)])
    check("dp_wrap", 1, 1, [(8, -1, -1, 7, 3)])
    check("dp_wrapcam", 0xFFFF, 0xFFFF, [(9, 0, 0, 6, 4)])
    check("dp_valmax", 0, 0, [(15, 0, 0, 0xFF, 0xFFFFFFFF)])
    check("dp_s16lim", 0, 0, [(0, -32768, 32767, 8, 305419896)])
    check("dp_mut2", 0, 0, [(0, 100, 200, 2, 1), (0, 100, 200, 0, 1)])
    recs = [(i % 16, 100 + i * 11, 220 - i * 9, (i * 3) % 12, i * 999)
            for i in range(20)]
    check("dp_20rec", 130, 70, recs)

    print("%d fallos" % len(FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
