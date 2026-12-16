#!/usr/bin/env python3
"""Golden de checkNewFreePowerDungeon @0x49f5c (u-BM5.67). Espejo insn a
insn del asm: getCurrentTime -> ldm 3 ints de 0x10fff0 ->
loadJoypadFromFile -> si flag(ft[3]) > 0 return 0 -> comparacion
lexicografica firma campo a campo (solo avanza si el campo previo es
igual; un campo estrictamente mayor dispara update, menor o igual
return 0; los 3 iguales return 0) -> update: ft[0..2] = t, ft[3] = 1,
saveJoypad2File, return 1. Compila tests/zonefree_golden.c + zone.c.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/zonefree_golden_bin"

checks = 0


def run(t, ft, mode=0, nullhooks=0):
    args = [BIN] + [str(v) for v in t] + [str(v) for v in ft] + \
           [str(mode), str(nullhooks)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def mirror(t, ft, mode=0, nullhooks=0):
    """Espejo insn a insn del asm (bgt/ble firmados)."""
    tk = list(ft)
    log = ""
    if not nullhooks:
        log += "tl"
    if mode == 1:
        tk = [0x11111, 0x22222, 0x33333, 0]
    elif mode == 2:
        tk = [tk[0], tk[1], tk[2], 1]
    ret = 0
    if tk[3] <= 0:
        update = None
        if tk[0] != t[0]:
            update = t[0] > tk[0]
        elif tk[1] != t[1]:
            update = t[1] > tk[1]
        elif tk[2] != t[2]:
            update = t[2] > tk[2]
        if update:
            tk = [t[0], t[1], t[2], 1]
            if not nullhooks:
                log += "s"
            ret = 1
    return "ret=%d|ft=%d,%d,%d,%d|log=%s" % (ret, tk[0], tk[1], tk[2],
                                             tk[3], log)


def check(tag, t, ft, mode=0, nullhooks=0):
    global checks
    got = run(t, ft, mode, nullhooks)
    want = mirror(t, ft, mode, nullhooks)
    assert got == want, (tag, t, ft, mode, nullhooks, got, want)
    checks += 1
    return got


def main():
    global checks
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "zonefree_golden.c"),
         os.path.join(SRC, "zone.c"), os.path.join(SRC, "unitstatus.c"),
         os.path.join(SRC, "rng.c"), "-lm", "-o", BIN],
        capture_output=True, text=True)
    assert cc.returncode == 0, cc.stderr
    assert cc.stderr == "", cc.stderr

    t = (5, 0, 0)

    # flag > 0: return 0 sin update ni save (cualquier flag > 0).
    for flag in (1, 2, 0x7fffffff):
        check("flag", t, (1, 2, 3, flag))

    # t0 estrictamente mayor -> update (aunque el resto sea menor).
    check("t0>", t, (4, 9, 9, 0))
    check("t0>", (6, -5, -5), (5, 9, 9, 0))
    # t0 menor -> 0.
    check("t0<", (3, 9, 9), (4, 0, 0, 0))
    # t0 igual, t1 mayor/menor.
    check("t1>", (4, 10, 0), (4, 9, 9, 0))
    check("t1<", (4, 8, 9), (4, 9, 9, 0))
    # t0/t1 iguales, t2 mayor/menor.
    check("t2>", (4, 9, 10), (4, 9, 9, 0))
    check("t2<", (4, 9, 8), (4, 9, 9, 0))
    # los 3 iguales: return 0 sin update.
    check("eq", (4, 9, 9), (4, 9, 9, 0))

    # comparacion firmada (bgt/ble): negativos.
    check("neg0<", (-1, 0, 0), (0, 0, 0, 0))
    check("neg0>", (0, 0, 0), (-1, -1, -1, 0))
    check("neg2>", (0, 0, -5), (0, 0, -6, 0))
    check("neg2<", (0, 0, -7), (0, 0, -6, 0))
    check("negflag", (9, 9, 9), (-1, -1, -1, -1))

    # mode 1: la carga trae otro ticket; la comparacion usa el cargado.
    got = check("load1>", (0x20000, 0, 0), (1, 1, 1, 0), mode=1)
    assert "ft=131072,0,0,1" in got and "|log=tls" in got, got
    got = check("load1<", (0x10000, 0, 0), (1, 1, 1, 0), mode=1)
    assert "ft=69905,139810,209715,0|log=tl" in got, got

    # mode 2: la carga trae flag = 1 -> siempre 0.
    got = check("load2", (9, 9, 9), (0, 0, 0, 0), mode=2)
    assert "ret=0" in got and "ft=0,0,0,1" in got, got

    # nullhooks: sin log, sin save, pero el update interno ocurre.
    got = check("null>", t, (4, 9, 9, 0), nullhooks=1)
    assert got == "ret=1|ft=5,0,0,1|log=", got
    got = check("null<", (3, 9, 9), (4, 0, 0, 0), nullhooks=1)
    assert got == "ret=0|ft=4,0,0,0|log=", got

    # determinismo: dos corridas identicas del caso de update.
    a = run(t, (4, 9, 9, 0))
    b = run(t, (4, 9, 9, 0))
    assert a == b, (a, b)
    checks += 1

    # ASAN + UBSan en una baraja representativa.
    asan = subprocess.run(
        ["cc", "-O1", "-g", "-std=c99", "-fsanitize=address,undefined",
         "-I", SRC, os.path.join(TESTS, "zonefree_golden.c"),
         os.path.join(SRC, "zone.c"), os.path.join(SRC, "unitstatus.c"), os.path.join(SRC, "rng.c"), "-lm", "-o", BIN + "_asan"],
        capture_output=True, text=True)
    assert asan.returncode == 0, asan.stderr
    for t_, ft_, mode, nh in [((5, 0, 0), (4, 9, 9, 0), 0, 0),
                              ((3, 9, 9), (4, 0, 0, 2), 0, 0),
                              ((9, 9, 9), (0, 0, 0, 0), 2, 0),
                              ((5, 0, 0), (4, 9, 9, 0), 0, 1),
                              ((0x20000, 0, 0), (1, 1, 1, 0), 1, 0),
                              ((4, 9, 9), (4, 9, 9, 0), 0, 0)]:
        args = [BIN + "_asan"] + [str(v) for v in t_] + \
               [str(v) for v in ft_] + [str(mode), str(nh)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (args, r.stderr)
        assert "ERROR" not in r.stderr, r.stderr
        checks += 1

    print("zonefree_test: %d checks OK" % checks)


main()
