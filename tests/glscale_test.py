#!/usr/bin/env python3
"""Golden de GL_SetScale/GL_GetScale @0x6ce88/0x6ce98 (u-BM5.70).
Setter/getter de 1 palabra sobre *(GOT 0x79e78) = 0x1ec1ac (.bss
inicia 0). Compila tests/glscale_golden.c + grp.c."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/glscale_golden_bin"

checks = 0


def run(vals):
    r = subprocess.run([BIN] + [str(v) for v in vals],
                       capture_output=True, text=True)
    assert r.returncode == 0, (vals, r.stderr)
    return r.stdout.strip()


def mirror(vals):
    v = 0
    out = "init=0|"
    for x in vals:
        v = x
        out += "%d," % v
    return out + "done"


def check(tag, vals):
    global checks
    got = run(vals)
    want = mirror(vals)
    assert got == want, (tag, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "glscale_golden.c"),
         os.path.join(SRC, "grp.c"), os.path.join(SRC, "raster.c"),
         "-lm", "-o", BIN],
        capture_output=True, text=True)
    assert cc.returncode == 0, cc.stderr
    assert cc.stderr == "", cc.stderr

    check("basic", [5, 0, -3, 100])
    check("extremos", [0x7fffffff, -0x80000000, 0])
    check("negativos", [-1, -2, -1])

    # determinismo.
    assert run([7, 8]) == run([7, 8])
    checks += 1

    # ASAN + UBSan.
    asan = subprocess.run(
        ["cc", "-O1", "-g", "-std=c99", "-fsanitize=address,undefined",
         "-I", SRC, os.path.join(TESTS, "glscale_golden.c"),
         os.path.join(SRC, "grp.c"), os.path.join(SRC, "raster.c"),
         "-lm", "-o", BIN + "_asan"],
        capture_output=True, text=True)
    assert asan.returncode == 0, asan.stderr
    for vals in ([5, 0, -3], [0x7fffffff]):
        r = subprocess.run([BIN + "_asan"] + [str(v) for v in vals],
                           capture_output=True, text=True)
        assert r.returncode == 0, (vals, r.stderr)
        assert "ERROR" not in r.stderr, r.stderr
        checks += 1

    print("glscale_test: %d checks OK" % checks)


main()
