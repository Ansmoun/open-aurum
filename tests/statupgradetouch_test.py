#!/usr/bin/env python3
"""Golden de statUpgradeTouch @0x30cb0 (u525).

El espejo se calcula desde el asm del ELF original (contract_ingamemenu
§10, re-verificado insn-a-insn con capstone + pools en u525):

- getTouchEvent 0x22e24; CX = *(0x1ec188), CY = *(0x1ec184);
  readyTouchPress 0x22d60 != 0 -> return.
- loop 1 (i = 0..3): closePointToRect 0x22fac(t.x, t.y, CX+0x23,
  CY-0x46 + i*0x26, 0xaa, 0x1e) (CORRECCION u525: arg5 w=0xaa,
  arg6 h=0x1e); resultado guardado en last_rect CADA iteracion.
  Hit -> lider = *0x11181c; pts = *(s32*)(lider+0xc0); pts <= 0 ->
  return; stat = heroStr1/Dex/Int/Vit 0x11c59c/596/590/58a segun i;
  (s16)stat > 399 -> return (max alcanzable 400); stat += 1;
  pts -= 1; resetMyStat(lider); play(0x1e, 0); return.
- botón A (0x30d5a): rect (CX+0x21, CY+0x50, 0x50, 0x23); hit ->
  tempHeroX = heroX1 (Str/Dex/Int/Vit), setPopupType(last_rect = 0,
  quirk del slot del loop 1), play(0x1c, last_rect = 0); return.
- botón B (0x30db6): rect (CX+0x7f, CY+0x50, 0x50, 0x23); sin hit ->
  return; hit -> por stat Str/Dex/Int/Vit: diff += (s16)heroX1 -
  (s16)tempHeroX (ANTES de sobrescribir); heroX1 = tempHeroX;
  pts += diff; resetMyStat; setPopupType(1); play(0x1c, 1).

Compila tests/statupgradetouch_golden.c + port/src/ingamemenu.c.
"""
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/statupgradetouch_golden_bin"

checks = 0


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def u16(v):
    return v & 0xFFFF


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout


def mirror(px, py, rtp, cx, cy, pend, tmp, pts, rets):
    """Devuelve (pend, tmp, pts, resets, plays, popup, log)."""
    pend = list(pend)
    tmp = list(tmp)
    plays = []
    resets = 0
    popup = -1
    log = ["t", "p%d" % rtp]
    if rtp != 0:                               # bne @0x30cd4
        return pend, tmp, pts, resets, plays, popup, log
    y = cy - 0x46                              # @0x30cde
    last = 0
    for i in range(4):
        ret = rets[i]
        log.append("c%d,%d,%d,%d,%d,%d:%d" % (px, py, cx + 0x23, y,
                                              0xaa, 0x1e, ret))
        last = ret                             # str [sp+0x14] @0x30cfa
        if ret != 0:
            if pts <= 0:                       # cmp/bgt @0x30d0c
                return pend, tmp, pts, resets, plays, popup, log
            if s16(pend[i]) > 399:             # @0x30d30-3a
                return pend, tmp, pts, resets, plays, popup, log
            pend[i] = u16(pend[i] + 1)         # @0x30d3e-40
            pts -= 1                           # @0x30d3c/42
            resets += 1                        # bl 0x5d174 @0x30d44
            log.append("R")
            plays.append((0x1E, 0))            # @0x30d48-4c
            return pend, tmp, pts, resets, plays, popup, log
        y += 0x26                              # @0x30d52
    ret = rets[4]                              # boton A @0x30d72
    log.append("c%d,%d,%d,%d,%d,%d:%d" % (px, py, cx + 0x21, cy + 0x50,
                                          0x50, 0x23, ret))
    if ret != 0:
        for i in range(4):                     # @0x30d7a-aa
            tmp[i] = pend[i]
        popup = last                           # quirk: siempre 0
        plays.append((0x1C, last))             # @0x30dac-b4
        return pend, tmp, pts, resets, plays, popup, log
    ret = rets[5]                              # boton B @0x30dc4
    log.append("c%d,%d,%d,%d,%d,%d:%d" % (px, py, cx + 0x7f, cy + 0x50,
                                          0x50, 0x23, ret))
    if ret == 0:                               # beq @0x30dca
        return pend, tmp, pts, resets, plays, popup, log
    diff = 0
    for i in range(4):                         # @0x30dda-30e44
        diff += s16(pend[i]) - s16(tmp[i])
        pend[i] = u16(tmp[i])
    pts += diff                                # str @0x30e42
    resets += 1                                # bl 0x5d174 @0x30e46
    log.append("R")
    popup = 1                                  # setPopupType(r6) @0x30e4c
    plays.append((0x1C, 1))                    # @0x30e50-54
    return pend, tmp, pts, resets, plays, popup, log


def case(px, py, rtp, cx, cy, pend, tmp, pts, rets):
    global checks
    out = run(px, py, rtp, cx, cy, *pend, *tmp, pts, *rets)
    lines = out.strip().split("\n")
    gp = [int(x) for x in lines[0].split()[0][5:].split(",")]
    gt = [int(x) for x in lines[0].split()[1][5:].split(",")]
    gpts = int(lines[0].split()[2][4:])
    gres = int(lines[0].split()[3][6:])
    gplay = [int(x) for x in lines[0].split()[4][5:].split(",")]
    gpop = int(lines[0].split()[5][6:])
    glog = lines[1][4:].split("|")
    wp, wt, wpts, wres, wplays, wpop, wlog = mirror(px, py, rtp, cx, cy,
                                                    pend, tmp, pts, rets)
    pid, pflag = (wplays[-1] if wplays else (0, 0))
    want0 = ("pend=%d,%d,%d,%d temp=%d,%d,%d,%d pts=%d reset=%d "
             "play=%d,%d,%d popup=%d" % (wp[0], wp[1], wp[2], wp[3],
                                         wt[0], wt[1], wt[2], wt[3],
                                         wpts, wres, len(wplays), pid,
                                         pflag, wpop))
    want = [want0, "log=" + "|".join(wlog)]
    got = ["pend=%d,%d,%d,%d temp=%d,%d,%d,%d pts=%d reset=%d "
           "play=%d,%d,%d popup=%d" % (gp[0], gp[1], gp[2], gp[3],
                                       gt[0], gt[1], gt[2], gt[3],
                                       gpts, gres, gplay[0], gplay[1],
                                       gplay[2], gpop),
           "log=" + "|".join(glog)]
    assert got == want, (px, py, rtp, cx, cy, pend, tmp, pts, rets,
                         got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests",
                                      "statupgradetouch_golden.c"),
                         os.path.join(SRC, "ingamemenu.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    cx, cy = 480, 320

    # gate readyTouchPress
    for rtp in (0, 1):
        case(100, 200, rtp, cx, cy, [10, 20, 30, 40], [5, 6, 7, 8], 5,
             [1, 0, 0, 0, 0, 0])

    # celda i: hit en cada una
    for i in range(4):
        rets = [0] * 6
        rets[i] = 1
        case(320, 200, 0, cx, cy, [10, 20, 30, 40], [5, 6, 7, 8], 5,
             rets)
    # sin hit en celdas -> botones
    case(320, 200, 0, cx, cy, [10, 20, 30, 40], [5, 6, 7, 8], 5,
         [0] * 6)

    # gate pts <= 0
    for pts in (0, -1, -100):
        case(320, 200, 0, cx, cy, [10, 20, 30, 40], [5, 6, 7, 8], pts,
             [1, 0, 0, 0, 0, 0])
    # cap 399: (s16)stat > 399
    for v in (399, 400, 0x185, 0x186, 0x8000, 0xFFFF):
        case(320, 200, 0, cx, cy, [v, 20, 30, 40], [5, 6, 7, 8], 5,
             [1, 0, 0, 0, 0, 0])

    # botón A: copia pend->temp, popup/play con last_rect (quirk 0)
    case(320, 400, 0, cx, cy, [10, 20, 30, 40], [5, 6, 7, 8], 5,
         [0, 0, 0, 0, 1, 0])
    case(320, 400, 0, cx, cy, [0xFFFF, 0x8000, 0, 1], [1, 2, 3, 4], 5,
         [0, 0, 0, 0, 1, 0])
    # botón B sin hit
    case(320, 400, 0, cx, cy, [10, 20, 30, 40], [5, 6, 7, 8], 5,
         [0, 0, 0, 0, 0, 0])
    # botón B: diff positivo, cero y negativo
    case(320, 400, 0, cx, cy, [100, 50, 30, 10], [90, 45, 25, 5], 7,
         [0, 0, 0, 0, 0, 1])
    case(320, 400, 0, cx, cy, [90, 45, 25, 5], [90, 45, 25, 5], 7,
         [0, 0, 0, 0, 0, 1])
    case(320, 400, 0, cx, cy, [5, 6, 7, 8], [90, 45, 25, 5], 7,
         [0, 0, 0, 0, 0, 1])
    # botón B con (s16) negativos
    case(320, 400, 0, cx, cy, [0xFFFF, 0x8000, 0x8001, 0xFFFB],
         [1, 0x7FFF, 0, 3], 7, [0, 0, 0, 0, 0, 1])

    # geometría de rects: los tokens c ya comparan x,y,w,h exactos
    for ccx in (0, 320, 480, 0x1f):
        for ccy in (0, 0x46, 0x100, 320):
            case(10, 10, 0, ccx, ccy, [10, 20, 30, 40], [5, 6, 7, 8], 5,
                 [0] * 6)

    # aleatorio
    rng = random.Random(525)
    for _ in range(500):
        px = rng.choice([0, 10, 320, 520, -5])
        py = rng.choice([0, 200, 274, 400, 500, -5])
        rtp = rng.choice([0, 0, 0, 1])
        pend = [rng.choice([0, 1, 5, 399, 400, 0x8000, 0xFFFF])
                for _ in range(4)]
        tmp = [rng.choice([0, 1, 5, 90, 0x7FFF, 0xFFFF])
               for _ in range(4)]
        pts = rng.choice([0, 1, 5, 7, -3, 1000000])
        rets = [rng.choice([0, 0, 0, 1]) for _ in range(6)]
        case(px, py, rtp, 480, 320, pend, tmp, pts, rets)

    print("statupgradetouch_test: %d checks OK" % checks)


if __name__ == "__main__":
    raise SystemExit(main())
