#!/usr/bin/env python3
"""Golden de loadCutSceneImage @0x470c0 (u-BM5.69). Espejo insn a insn
del asm: mode = (s16)*mode; 0 -> rama A (6 slots, effect_244/278/279/
33/208/209), 1 -> rama B (4 slots + quirk: chequea +0x10, escribe +0xc
con effect_294); slot != 0 salta la create. createImage 0x60280 como
doble que graba (off, path). Compila tests/raydlgcsi_golden.c +
raydlg.c.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/raydlgcsi_golden_bin"

PATHS_A = ["res/img/effect/effect_244.png",
           "res/img/effect/effect_278.png",
           "res/img/effect/effect_279.png",
           "res/img/effect/effect_33.png",
           "res/img/effect/effect_208.png",
           "res/img/effect/effect_209.png"]
PATHS_B = ["res/img/effect/effect_191.png",
           "res/img/effect/effect_290.png",
           "res/img/effect/effect_291.png",
           "res/img/effect/effect_292.png",
           "res/img/effect/effect_294.png"]

checks = 0


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def run(mode, handles, nullhook=0, bin_=BIN):
    args = [bin_, str(mode & 0xFFFF)] + [str(h) for h in handles] + \
           [str(nullhook)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def mirror(mode, handles, nullhook=0):
    mode = s16(mode)
    imgs = list(handles)
    calls = []
    if mode == 0:
        for i in range(6):
            if imgs[i] != 0:
                continue
            if not nullhook:
                calls.append((i * 4, PATHS_A[i]))
                imgs[i] = 0xCAFE + len(calls) - 1
    elif mode == 1:
        for i in range(4):
            if imgs[i] != 0:
                continue
            if not nullhook:
                calls.append((i * 4, PATHS_B[i]))
                imgs[i] = 0xCAFE + len(calls) - 1
        if imgs[4] != 0:
            pass
        elif not nullhook:
            calls.append((3 * 4, PATHS_B[4]))
            imgs[3] = 0xCAFE + len(calls) - 1
    out = "calls=%d" % len(calls)
    for off, p in calls:
        out += "|%d,%s" % (off, p)
    out += "|imgs=" + ",".join(str(v) for v in imgs)
    log = "".join("4" if p == PATHS_B[4] else str(off // 4)
                  for off, p in calls)
    out += "|log=" + log
    return out


def check(tag, mode, handles, nullhook=0):
    global checks
    got = run(mode, handles, nullhook)
    want = mirror(mode, handles, nullhook)
    assert got == want, (tag, mode, handles, nullhook, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "raydlgcsi_golden.c"),
         os.path.join(SRC, "raydlg.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "raster.c"), "-lm", "-o", BIN],
        capture_output=True, text=True)
    assert cc.returncode == 0, cc.stderr
    assert cc.stderr == "", cc.stderr

    # rama A: todos libres, todos ocupados, mezclas.
    check("A-all", 0, [0, 0, 0, 0, 0, 0])
    check("A-full", 0, [1, 2, 3, 4, 5, 6])
    check("A-mix", 0, [0, 7, 0, 0, 8, 0])
    check("A-mix2", 0, [9, 0, 0, 10, 0, 11])

    # rama B: incluye el quirk (imgs[4]==0 dispara create en imgs[3]).
    check("B-all", 1, [0, 0, 0, 0, 0, 0])
    check("B-full", 1, [1, 2, 3, 4, 5, 6])
    check("B-quirk", 1, [12, 13, 14, 0, 0, 15])
    check("B-quirk2", 1, [0, 0, 0, 0, 16, 0])
    check("B-block", 1, [17, 18, 19, 0, 20, 0])

    # modos invalidos: sin llamadas, handles intactos (incluye s16
    # negativos y 0x8000 que via ldrsh es -32768).
    for m in (2, 0xFFFF, 0x8000, 0x7FFF, 0x1234):
        check("bad-mode", m, [0, 0, 0, 0, 0, 0])

    # hooks NULL: sin llamadas ni cambios.
    check("null-A", 0, [0, 0, 0, 0, 0, 0], nullhook=1)
    check("null-B", 1, [0, 0, 0, 0, 0, 0], nullhook=1)

    # determinismo.
    assert run(0, [0] * 6) == run(0, [0] * 6)
    checks += 1

    # ASAN + UBSan.
    asan = subprocess.run(
        ["cc", "-O1", "-g", "-std=c99", "-fsanitize=address,undefined",
         "-I", SRC, os.path.join(TESTS, "raydlgcsi_golden.c"),
         os.path.join(SRC, "raydlg.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "raster.c"), "-lm", "-o", BIN + "_asan"],
        capture_output=True, text=True)
    assert asan.returncode == 0, asan.stderr
    for mode, handles in [(0, [0] * 6), (1, [0] * 6), (2, [0] * 6),
                          (1, [1, 2, 3, 4, 5, 6]), (0, [0, 9, 0, 0, 8, 0])]:
        r = subprocess.run([BIN + "_asan", str(mode)] +
                           [str(h) for h in handles] + ["0"],
                           capture_output=True, text=True)
        assert r.returncode == 0, (mode, r.stderr)
        assert "ERROR" not in r.stderr, r.stderr
        checks += 1

    print("raydlgcsi_test: %d checks OK" % checks)


main()
