#!/usr/bin/env python3
"""Golden de bladeSimpleInfoKey @0x32c9c / bladeSimpleInfoTouch @0x32d48
(u524).

El espejo se calcula desde el asm del ELF original (contract_combate
§2.3/§2.4, re-verificado insn-a-insn con capstone en u524):

- key: bKey = **(0x1066f8); si 0 -> nada. kc = **(0x1066f4):
  kc == -5 || kc == 0x35 -> bloque 0x32cc8 (CORRECCION u524: ambas
  teclas caen en el mismo bloque; el reparto lo hace idx2, no la tecla):
    idx2 == 3 -> selectBlade = idx (0x7d808) + setPopupType(0) +
    play(0x1b, 0).
    idx2 != 3 -> lvl = bladeLevel[idx] (0x11bc09); (s8)lvl <= 1 ->
    solo play(0x1b, 0); si no bladeLevel[idx] = lvl-1 +
    bladePoints[idx*3 + (s8)idx2] += 1 (CORRECCION u524: +idx3, errata
    del "stride 4") + play(0x1b, 0).
  kc+5 > 0: kc == 0x30 -> setPopupType(0) + play(0x1c, 0); resto nada.
  kc+5 <= 0 (y != -5): kc == -0x10 -> cerrar igual; resto nada.
- touch: getTouchEvent 0x22e24; readyTouchPress 0x22d60 != 0 -> nada;
  closePointToRect 0x22fac(t.x, t.y, 0x136, SCRHEIGHT-0x41, 0x64, 0x23)
  (hipotesis §2.4 resuelta); hit -> selectBlade = idx + setPopupType(0)
  + play(0x1b, 0).

Compila tests/blsimpleinfo_golden.c + port/src/ingamemenu.c.
"""
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/blsimpleinfo_golden_bin"

checks = 0
NPTSL = 32


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def u8(v):
    return v & 0xFF


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def hx(v):
    return "".join("%02x" % b for b in v)


def mirror_key(bkey, kc, idx2, idx, lvl0, pts):
    """Devuelve (sel, popup, plays, lvl_tabla, pts) segun el asm."""
    lvl = [1] * 6
    lvl[idx] = u8(lvl0)
    pts = list(pts)
    plays = []
    popup = -1
    sel = 0
    if bkey == 0:
        return sel, popup, plays, lvl, pts
    if kc == -5 or kc == 0x35:                     # @0x32cb2/@0x32cc6
        if idx2 == 3:                              # @0x32cd6
            sel = u8(idx)                          # strb @0x32ce2
            popup = 0                              # bl 0x29e14 @0x32ce4
            plays.append((0x1B, 0))                # @0x32d12
        else:
            l = u8(lvl[idx])                       # ldrb @0x32cf4
            if s8(l) <= 1:                         # @0x32cf6-fc
                plays.append((0x1B, 0))            # @0x32d12
            else:
                lvl[idx] = u8(l - 1)               # strb @0x32d0c
                off = idx * 3 + s8(idx2)           # @0x32d04-08
                pts[off] = u8(pts[off] + 1)        # @0x32d0a-10
                plays.append((0x1B, 0))
    elif kc + 5 > 0:                               # bgt @0x32cb8
        if kc == 0x30:                             # @0x32cc0
            popup = 0                              # @0x32d16
            plays.append((0x1C, 0))
    else:
        if kc + 0x10 == 0:                         # @0x32cba
            popup = 0
            plays.append((0x1C, 0))
    return sel, popup, plays, lvl, pts


def mirror_touch(px, py, rtp, scrh, idx, cret):
    lvl = [1] * 6
    sel = 0
    plays = []
    popup = -1
    cptr = (px, py, 0x136, scrh - 0x41, 0x64, 0x23, cret)
    if rtp != 0:                                   # bne @0x32d56
        return sel, popup, plays, lvl, None
    if cret == 0:                                  # beq @0x32d76
        return sel, popup, plays, lvl, cptr
    sel = u8(idx)                                  # strb @0x32d88
    popup = 0                                      # bl 0x29e14 @0x32d8a
    plays.append((0x1B, 0))                        # @0x32d92
    return sel, popup, plays, lvl, cptr


def case_key(bkey, kc, idx2, idx, lvl0, pts):
    global checks
    got = run("key", bkey, kc, idx2, idx, lvl0, hx(pts)).split(" ")
    sel, popup, plays, lvl, npts = mirror_key(bkey, kc, idx2, idx, lvl0,
                                              pts)
    pid, pflag = (plays[-1] if plays else (0, 0))
    want = ["sel=%d" % sel, "popup=%d" % popup,
            "play=%d,%d,%d" % (len(plays), pid, pflag),
            "lvl=" + hx(lvl), "pts=" + hx(npts)]
    assert got == want, (bkey, kc, idx2, idx, lvl0, hx(pts), got, want)
    checks += 1


def case_touch(px, py, rtp, scrh, idx, cret):
    global checks
    got = run("touch", px, py, rtp, scrh, idx, cret)
    got = got.replace("\n", " ").split(" ")
    sel, popup, plays, lvl, cptr = mirror_touch(px, py, rtp, scrh, idx,
                                                cret)
    tok = ["t", "p%d" % rtp]
    if rtp == 0:
        tok.append("c%d,%d,%d,%d,%d,%d:%d" % cptr)
        if cptr[6] != 0:
            tok.append("T0")
            tok.append("Y27,0")
    pid, pflag = (plays[-1] if plays else (0, 0))
    want = ["sel=%d" % sel, "popup=%d" % popup,
            "play=%d,%d,%d" % (len(plays), pid, pflag),
            "lvl=" + hx(lvl)]
    want.append("log=" + "|".join(tok))
    assert got == want, (px, py, rtp, scrh, idx, cret, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests",
                                      "blsimpleinfo_golden.c"),
                         os.path.join(SRC, "ingamemenu.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    # gate bKey
    for bkey in (0, 1):
        for kc in (-5, 0x35, 0x30, -0x10, 0x36):
            case_key(bkey, kc, 3, 2, 5, [0] * NPTSL)

    # teclas de seleccion y cierre
    for kc in (-5, 0x35):
        for idx2 in (0, 1, 2, 3, 4, 5):
            for idx in (0, 3, 5):
                case_key(1, kc, idx2, idx, 5, [0] * NPTSL)
    for kc in (0x30, -0x10, -0x0f, -0x11, 0x31, 0x2f, 0x36, 1, -6, -4,
               0, 0x34, 0x39):
        case_key(1, kc, 1, 1, 5, [0] * NPTSL)

    # niveles: (s8)lvl <= 1 solo play; lvl > 1 resta y suma punto
    for lvl0 in (0, 1, 2, 3, 5, 0x7F, 0x80, 0x81, 0xFF):
        for idx2 in (0, 3):
            case_key(1, -5, idx2, 2, lvl0, [0] * NPTSL)

    # offset idx*3 + (s8)idx2 sobre bladePoints
    for idx in (0, 1, 2, 3, 4, 5):
        for idx2 in (0, 1, 2):
            pts = [0] * NPTSL
            pts[idx * 3 + s8(idx2)] = 0x10
            case_key(1, -5, idx2, idx, 5, pts)
    pts = [0] * NPTSL
    pts[1] = 0xFE
    case_key(1, -5, 1, 0, 9, pts)                  # wrap u8 -> 0xFF
    pts = [0xFF] * NPTSL
    case_key(1, -5, 2, 1, 4, pts)                  # wrap u8 -> 0x00

    # touch: gates y rect (SCRHEIGHT parametrizable)
    for rtp in (0, 1):
        case_touch(0x140, 0x100, rtp, 320, 2, 1)
    for scrh in (320, 480, 240, 0, 0x41):
        for cret in (0, 1, 2):
            case_touch(0x136, scrh - 0x41, 0, scrh, 4, cret)
    case_touch(0x135, 0x100, 0, 320, 1, 1)         # fuera del rect
    case_touch(0, 0, 0, 320, 0, 0)                 # sin hit
    case_touch(0x136, 320 - 0x41, 0, 320, 3, 1)    # esquina exacta

    # aleatorio
    rng = random.Random(524)
    for _ in range(400):
        bkey = rng.choice([0, 1, 0xFF])
        kc = rng.choice([-5, 0x35, 0x30, -0x10, 0x36, 1, -6, -0x11,
                         -0x0f, 0x31, 0x2f, rng.randint(-300, 300)])
        idx2 = rng.choice([0, 1, 2, 3, 4, 5])
        idx = rng.randint(0, 5)
        lvl0 = rng.choice([0, 1, 2, 3, 5, 0x7F, 0x80, 0xFF])
        pts = [rng.choice([0, 1, 0x0F, 0xFE, 0xFF]) for _ in range(NPTSL)]
        case_key(bkey, kc, idx2, idx, lvl0, pts)
    for _ in range(150):
        scrh = rng.choice([0, 240, 320, 480, 0x41])
        px = rng.choice([0, 0x135, 0x136, 0x199, -5])
        py = rng.choice([0, scrh - 0x41, scrh - 0x40, -5])
        case_touch(px, py, rng.choice([0, 0, 1]), scrh,
                   rng.randint(0, 5), rng.choice([0, 1, 2]))

    print("blsimpleinfo_test: %d checks OK" % checks)


if __name__ == "__main__":
    raise SystemExit(main())
