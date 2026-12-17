#!/usr/bin/env python3
"""Espejo del golden createNewUnitImage (u539).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/createnewunitimage_golden.c): createNewUnitImage @0x434e4 con la
semantica CORREGIDA (contract_unidades §16 u539): T = BE s32 @0 es el
OFFSET del header (no el count); count = BE s16 @[T], cw = @[T+2],
ch = @[T+4]; por i < count: w = BE s16 @[T+6+4i], h = @[T+8+4i];
GL_CreateSubTextureByImage(slot i (puntero avanza), img, (i%5)*cw,
(i/5)*ch, w, h); MC_knlFree(buf) al final.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = "/tmp/createnewunitimage_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


def be_s32(b, off):
    v = (b[off] << 24) | (b[off + 1] << 16) | (b[off + 2] << 8) | b[off + 3]
    return v - 0x100000000 if v >= 0x80000000 else v


def be_s16(b, off):
    v = (b[off] << 8) | b[off + 1]
    return v - 0x10000 if v >= 0x8000 else v


def make_res(count, cw, ch, t=8, pairs=True):
    r = bytearray(64 if count <= 7 else 96)
    r[0:4] = be_s32_bytes(t)
    r[t:t + 2] = be_s16_bytes(count)
    r[t + 2:t + 4] = be_s16_bytes(cw)
    r[t + 4:t + 6] = be_s16_bytes(ch)
    if pairs:
        for i in range(max(count, 0)):
            r[t + 6 + 4 * i:t + 8 + 4 * i] = be_s16_bytes(10 + i)
            r[t + 8 + 4 * i:t + 10 + 4 * i] = be_s16_bytes(20 + i)
    return bytes(r)


def be_s32_bytes(v):
    return bytes([(v >> 24) & 0xFF, (v >> 16) & 0xFF, (v >> 8) & 0xFF,
                  v & 0xFF])


def be_s16_bytes(v):
    return bytes([(v >> 8) & 0xFF, v & 0xFF])


def run_case(name, res):
    out = ["RES"]
    t = be_s32(res, 0)
    count = be_s16(res, t)
    cw = be_s16(res, t + 2)
    ch = be_s16(res, t + 4)
    for i in range(count):
        w = be_s16(res, t + 6 + 4 * i)
        h = be_s16(res, t + 8 + 4 * i)
        out.append("CTX %d %d %d %d %d" % (i, (i % 5) * cw, (i // 5) * ch,
                                           w, h))
    out.append("FREE")
    p = subprocess.run([BIN, name], capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:300])
    got = p.stdout.splitlines()
    assert got == out, "%s:\n C  : %s\n ref: %s" % (
        name, "\n C  : ".join(got[:10]), "\n ref: ".join(out[:10]))
    return 1


def build():
    srcs = ["createnewunitimage_golden.c", "atlas.c", "datfile.c",
            "raster.c"]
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
    checks += run_case("g7", make_res(7, 20, 24))
    checks += run_case("g12", make_res(12, 16, 16))
    checks += run_case("g0", make_res(0, 20, 24, pairs=False))
    checks += run_case("gneg", make_res(-1, 20, 24, pairs=False))
    print("createnewunitimage: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
