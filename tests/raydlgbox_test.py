#!/usr/bin/env python3
"""Golden de drawGameUIDialogueBox @0x618ac (u-BM5.68). Espejo insn a
insn del asm: grp_set_align real sobre (x,y) con align=a5; byte
+0x20 = 0 y +0x24 = 0xff en st_box; si a6 == 0xe config completa
(+8=0x14, +0xc=0x30, +0=0, +4=0, +0x10=7, +0x14=0x18, +0x18=6,
+0x28=0x2d2e59, +0x1c=0x10, +0x24=0xcc); off/mode segun a7 (1:
(0x1e*w)//100 + 42 con division firmada, 2: (0x46*w)//100 - 42, otro:
0/0); inner(x, y, w, h, aux8, st_box, x + off - (mode >> 1), mode).
Compila tests/raydlgbox_golden.c + raydlg.c + grp.c + raster.c.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/raydlgbox_golden_bin"

checks = 0


def run(x, y, w, h, a5, a6, a7, aux8=0x5150, nullhooks=0, bin_=BIN):
    args = [bin_, str(x), str(y), str(w), str(h), str(a5), str(a6),
            str(a7), str(aux8), str(nullhooks)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def set_align(x, y, w, h, align):
    """Espejo 1:1 de grp_set_align (grp.c, GRP_SetAlign 0x6ccaa)."""
    if align - 1 >= 8 or align < 0:
        return x, y
    if align == 1:
        return x - (w >> 1), y
    if align == 2:
        return x - w, y
    if align == 4 or align == 5:
        return x - (w >> 1), y - (h >> 1)
    if align == 7:
        return x - (w >> 1), y - h
    if align == 8:
        return x - w, y - h
    if align == 3:
        return x, y - (h >> 1)
    if align == 6:
        return x, y - h
    return x, y


def sdiv(a, b):
    """__divsi3: division firmada con truncado hacia 0 (C)."""
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def mirror(x, y, w, h, a5, a6, a7, aux8, nullhooks):
    x, y = set_align(x, y, w, h, a5)
    box = [0] * 16
    box[13] = -777
    box[8] &= ~0xFF  # el byte +0x20 se pone a 0
    box[8] = box[8] & ~0xFF
    box[9] = 0xFF
    if a6 == 0xE:
        box[2] = 0x14
        box[3] = 0x30
        box[0] = 0
        box[1] = 0
        box[4] = 7
        box[5] = 0x18
        box[6] = 6
        box[10] = 0x2D2E59
        box[7] = 0x10
        box[9] = 0xCC
    if a7 == 1:
        off = sdiv(0x1E * w, 0x64) + 0x2A
        mode = 0x17
    elif a7 == 2:
        off = sdiv(0x46 * w, 0x64) - 0x2A
        mode = 0x17
    else:
        mode = 0
        off = 0
    if nullhooks:
        return "box=" + ",".join(str(v) for v in box) + "|n=0|"
    ia = [x, y, w, h, aux8, 0, x + off - (mode >> 1), mode]
    return "box=" + ",".join(str(v) for v in box) + "|n=8|" + \
        ",".join(str(v) for v in ia)


def check(tag, x, y, w, h, a5, a6, a7, aux8=0x5150, nullhooks=0):
    global checks
    got = run(x, y, w, h, a5, a6, a7, aux8, nullhooks)
    want = mirror(x, y, w, h, a5, a6, a7, aux8, nullhooks)
    assert got == want, (tag, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "raydlgbox_golden.c"),
         os.path.join(SRC, "raydlg.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "raster.c"), "-lm", "-o", BIN],
        capture_output=True, text=True)
    assert cc.returncode == 0, cc.stderr
    assert cc.stderr == "", cc.stderr

    # a7 = 1/2/otro, con a6 == 0xe y sin el.
    for a7 in (0, 1, 2, 3, 0x7fffffff, -1):
        for a6 in (0xE, 0, 0xD, 0xF, 0x7fffffff):
            check("base", 100, 50, 200, 80, 4, a6, a7)

    # todos los aligns validos (1..8) y algunos invalidos (0, 9, -1,
    # 0x80000000 que en el asm cae por el unsigned check).
    for a5 in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, -1, 0x7fffffff):
        check("align", 37, -11, 66, 24, a5, 0xE, 1)

    # w negativos y multiples de 100: division firmada truncada.
    for w in (-200, -99, -100, 0, 100, 99, 300, 7, -7):
        check("w", 10, 10, w, 40, 3, 0, 2)
        check("w1", 10, 10, w, 40, 3, 0, 1)
        check("w0", 10, 10, w, 40, 3, 0, 0)

    # x/y negativos y post-align.
    check("neg", -50, -25, 120, 60, 8, 0xE, 2)
    check("zero", 0, 0, 0, 0, 4, 0xE, 1)

    # aux8 distinto: viaja sin tocar al 5o arg del inner.
    check("aux", 5, 5, 100, 50, 2, 0, 1, aux8=-12345)

    # hooks NULL: mismo box, sin inner.
    check("null", 100, 50, 200, 80, 4, 0xE, 1, nullhooks=1)
    check("null2", 100, 50, 200, 80, 4, 0, 3, nullhooks=1)

    # determinismo.
    a = run(100, 50, 200, 80, 4, 0xE, 1)
    b = run(100, 50, 200, 80, 4, 0xE, 1)
    assert a == b, (a, b)
    checks += 1

    # ASAN + UBSan.
    asan = subprocess.run(
        ["cc", "-O1", "-g", "-std=c99", "-fsanitize=address,undefined",
         "-I", SRC, os.path.join(TESTS, "raydlgbox_golden.c"),
         os.path.join(SRC, "raydlg.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "raster.c"), "-lm", "-o", BIN + "_asan"],
        capture_output=True, text=True)
    assert asan.returncode == 0, asan.stderr
    for case in [(100, 50, 200, 80, 4, 0xE, 1),
                 (0, 0, 0, 0, 9, 0, 0),
                 (-50, -25, -200, -80, 8, 0xE, 2),
                 (100, 50, 200, 80, 4, 0xE, 1)]:
        r = subprocess.run([BIN + "_asan"] + [str(v) for v in case] +
                           ["0x5150", "0"],
                           capture_output=True, text=True)
        assert r.returncode == 0, (case, r.stderr)
        assert "ERROR" not in r.stderr, r.stderr
        checks += 1

    print("raydlgbox_test: %d checks OK" % checks)


main()
