#!/usr/bin/env python3
"""Golden de optionDataTouch @0x2d7e8 (u521).

El espejo se calcula desde el asm del ELF original (contract_save §6,
re-verificado insn-a-insn con capstone en u521):

- getTouchEvent 0x22e24 -> r4 = {s32 x; s32 y;}; CX = *(0x1ec188),
  CY = *(0x1ec184); readyTouchPress 0x22d60 != 0 -> return.
- loop 1 (i = 0..4): closePointToRect 0x22fac(x, y, CX+0x28,
  CY-0x48 + i*0x24, 0x46, 0x1e). Hit -> *selIndex = (u8)i +
  pressTouchKeyEvent 0x22f88(-5) (r0 = 5, rsbs @0x2d8a0); return.
- sin hit: (s8)inGameStatus == 9 && isPad 0x6c090 != 0 ->
  rect (CX-0xa, CY+0x6c, 0x78, 0x1e); hit -> changeInGameMenu 0x2cbb0
  (0x25, r1-quirk = resultado del ULTIMO rect del loop 1, siempre 0);
  return sin sonido.
- sin hit: esquina sup. derecha (SCRWIDTH-0x1f, 0, 0x1f, 0x1f)
  (SCRWIDTH = literal 480 @0x2d8b0); hit -> pressTouchKeyEvent(-0x10).

Compila tests/opttouch_golden.c + port/src/optiontouch.c.
"""
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/opttouch_golden_bin"

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def mirror(cx, cy, status, scrwidth, rtp, pad, px, py, sel0, rets):
    """Devuelve (log, sel) segun el asm.

    rets va por numero de llamada a closePointToRect: 0..4 filas, 5 =
    rect del pad (solo si se llega), siguiente = esquina.
    """
    log = ["t", "p%d" % rtp]
    sel = sel0 & 0xFF
    if rtp != 0:
        return "|".join(log), sel
    ri = 0
    for i in range(5):
        ret = rets[i]
        ri = i + 1
        log.append("c%d,%d,%d,%d,%d,%d:%d" % (px, py, cx + 0x28,
                                              cy - 0x48 + i * 0x24,
                                              0x46, 0x1e, ret))
        if ret != 0:
            log.append("k-5")
            return "|".join(log), i
    if s8(status) == 9:
        log.append("d%d" % pad)
        if pad != 0:
            ret = rets[ri]
            ri += 1
            log.append("c%d,%d,%d,%d,%d,%d:%d" % (px, py, cx - 0xa,
                                                  cy + 0x6c, 0x78, 0x1e,
                                                  ret))
            if ret != 0:
                log.append("m%d,0" % 0x25)
                return "|".join(log), sel
    ret = rets[ri]
    log.append("c%d,%d,%d,%d,%d,%d:%d" % (px, py, scrwidth - 0x1f, 0,
                                          0x1f, 0x1e, ret))
    if ret != 0:
        log.append("k-16")
    return "|".join(log), sel


def case(cx, cy, status, scrwidth, rtp, pad, px, py, sel0, rets):
    global checks
    args = (cx, cy, status, scrwidth, rtp, pad, px, py, sel0) + tuple(rets)
    got = run(*args).split("|")
    want_log, want_sel = mirror(cx, cy, status, scrwidth, rtp, pad,
                                px, py, sel0, rets)
    want = want_log.split("|") + [str(want_sel)]
    assert got == want, (args, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "opttouch_golden.c"),
                         os.path.join(SRC, "optiontouch.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    w = 480

    # gate readyTouchPress
    for rtp in (0, 1):
        case(100, 200, 9, w, rtp, 1, 90, 140, 0xAA,
             [1, 0, 0, 0, 0, 0, 0])

    # loop 1: hit en cada fila
    for i in range(5):
        rets = [0] * 5 + [0, 0]
        rets[i] = 1
        case(50, 300, 0, w, 0, 0, 78, 300 - 0x48 + i * 0x24, 3, rets)
    # sin hit en ninguna fila
    case(50, 300, 0, w, 0, 0, 5000, 5000, 7, [0] * 7)

    # pad: (s8)status == 9
    for status in (9, 0x109, 0x100 | 9, 10, 0xFF, 0xF9, 0):
        for pad in (0, 1):
            for rpad in (0, 1):
                rets = [0] * 5 + [rpad, 0]
                case(0x120, 0x1f4, status, w, 0, pad, 0x120, 0x1f4 + 0x6c,
                     2, rets)
    # r1-quirk: mismo caso con py dentro del rect del pad
    case(0x120, 0x1f4, 9, w, 0, 1, 0x120 + 4, 0x1f4 + 0x6c + 4, 2,
         [0] * 5 + [1, 0])

    # esquina
    for scrw in (480, 320, 0x1f, 0x40):
        for rc in (0, 1):
            rets = [0] * 6 + [rc]
            case(0, 0, 0, scrw, 0, 0, scrw - 8, 8, 1, rets)
            case(0, 0, 0, scrw, 0, 0, 0, 0, 1, rets)

    # coordenadas de fila exactas: el token c... ya compara x,y,w,h
    cx, cy = 0x1e0, 0x258
    for i in range(5):
        rets = [0] * 7
        rets[i] = 2
        case(cx, cy, 5, w, 0, 0, cx + 0x28, cy - 0x48 + i * 0x24, 0, rets)

    # sel preservado si no hay hit
    case(0, 0, 0, w, 0, 0, -50, -50, 0xBD, [0] * 7)

    rng = random.Random(521)
    for _ in range(500):
        cx = rng.choice([0, 0x78, 0x1e0, 0x120, 400, -20])
        cy = rng.choice([0, 0x100, 0x258, 0x1f4, 600, -40])
        status = rng.choice([0, 1, 9, 10, 0xFF, 0x109, 0x100 | 9, 0xF9])
        scrw = rng.choice([480, 320, 640, 0x1f])
        rtp = rng.choice([0, 0, 0, 1])
        pad = rng.choice([0, 1])
        px = rng.choice([0, 8, 0x148, 0x2c0, 5000, -5])
        py = rng.choice([0, 0x10, 0x210, 0x2a0, 5000, -5])
        sel0 = rng.choice([0, 1, 4, 0xAA, 0xFF])
        rets = [rng.choice([0, 0, 0, 1, 2]) for _ in range(7)]
        case(cx, cy, status, scrw, rtp, pad, px, py, sel0, rets)

    print("opttouch_test: %d checks OK" % checks)


if __name__ == "__main__":
    raise SystemExit(main())
