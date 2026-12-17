#!/usr/bin/env python3
"""Espejo del golden resetMapBoard/clearUnitPosition (u537).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/resetmapboard_golden.c): clearUnitPosition @0x23624 con w=(s8)
board[0x5155] leido UNA vez, h=(s8)board[0x5156] releyendo por pasada,
DOS pasadas identicas (quirk verificado con capstone: r2=2,
subs/beq), board[0x472c + 0x33*i + j] = 0xff; resetMapBoard @0x2366c
escribe bytes +0x5155/+0x5156 y halfwords +0x5158/+0x515a = 0x12*x/y
antes de llamar a clearUnitPosition.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = "/tmp/resetmapboard_golden_bin"
SRC = os.path.join(ROOT, "port", "src")

BOARD = bytearray(0x5160)


def s8(v):
    return v - 0x100 if v >= 0x80 else v


def clear_unit_position():
    w = s8(BOARD[0x5155])
    for _ in range(2):
        base = 0
        for _i in range(w):
            h = s8(BOARD[0x5156])
            for j in range(h):
                BOARD[0x472c + base + j] = 0xFF
            base += 0x33


def reset_map_board(x, y):
    BOARD[0x5155] = x & 0xFF
    BOARD[0x5156] = y & 0xFF
    BOARD[0x5158:0x515A] = (0x12 * x & 0xFFFF).to_bytes(2, "little")
    BOARD[0x515A:0x515C] = (0x12 * y & 0xFFFF).to_bytes(2, "little")
    clear_unit_position()


def fresh(fill_occ):
    BOARD[:] = bytes([0x11]) * 0x5160
    if fill_occ:
        BOARD[0x472c:0x472c + 0x33 * 8 + 8] = bytes([0x77]) * (0x33 * 8 + 8)


def dump_occ(n):
    return ["OCC %d=%d" % (i, BOARD[0x472c + i]) for i in range(n)]


def dump_coord():
    return ["B %d=%d" % (i, BOARD[i]) for i in range(0x5155, 0x515C)]


def ref_case(cs):
    if cs == "clear3x2":
        fresh(True)
        BOARD[0x5155] = 3
        BOARD[0x5156] = 2
        clear_unit_position()
        return dump_occ(0x33 * 3 + 2) + dump_coord()
    if cs == "clear0":
        fresh(True)
        BOARD[0x5155] = 0
        BOARD[0x5156] = 4
        clear_unit_position()
        return dump_occ(4)
    if cs == "clearneg":
        fresh(True)
        BOARD[0x5155] = 0xFF
        BOARD[0x5156] = 3
        clear_unit_position()
        return dump_occ(0x33 + 3)
    if cs == "reset5x7":
        fresh(True)
        BOARD[0x5155] = 2
        BOARD[0x5156] = 1
        reset_map_board(5, 7)
        return dump_occ(0x33 * 5 + 7) + dump_coord()
    raise AssertionError("caso desconocido " + cs)


def build():
    srcs = ["resetmapboard_golden.c", "move.c", "event.c", "unitpool.c",
            "paperdoll.c", "unitstat.c", "atlas.c", "raster.c", "datfile.c"]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", srcs[0])] +
                        [os.path.join(SRC, s) for s in srcs[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def main():
    if build():
        return 1
    checks = 0
    for cs in ("clear3x2", "clear0", "clearneg", "reset5x7"):
        exp = ref_case(cs)
        p = subprocess.run([BIN, cs], capture_output=True, text=True)
        assert p.returncode == 0, "%s: rc=%d %s" % (cs, p.returncode,
                                                    p.stderr[:200])
        got = p.stdout.splitlines()
        assert got == exp, "%s:\n C  : %s\n ref: %s" % (
            cs, "\n C  : ".join(got[:12]), "\n ref: ".join(exp[:12]))
        checks += 1
    print("resetmapboard: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
