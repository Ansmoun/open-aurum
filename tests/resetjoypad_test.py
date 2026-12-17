#!/usr/bin/env python3
"""Espejo del golden del layout de joypad iPad (u535).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/resetjoypad_golden.c): resetJoyPad4iPad (tabla de words en
paralelo sobre joypadData/JOYPAD_DATA con el quirk +0x10/+0x1c) y
resetJoyPadTouchdata4iPad (8 pares calcScaledSize con imágenes
gamePlayingImg[0x47]/[0x1e]/[0x14]/[0x20], escalas +8..+0x5c).
calcScaledSize replicado float32 paso a paso (@0x4fa5c).
Compara el dump completo contra el binario C.
"""
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys.path.insert(0, sys_path)

BIN = "/tmp/resetjoypad_golden_bin"
SRC = os.path.join(ROOT, "port", "src")


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def calc_scaled_size(size, scale):
    # calcScaledSize @0x4fa5c (paperdoll.c): float32 paso a paso.
    f = f32(f32(f32(scale) * f32(0.1)) + 1.0)
    return int(f32(f32(size) * f))


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismo orden."""

    def __init__(self, w, h):
        self.lcg = (w * 0x10000 + h) & 0xFFFFFFFF
        self.w = w
        self.h = h
        self.jp = [0] * 24
        self.jd = [0] * 24
        for i in range(24):
            self.jp[i] = self.rnd()
            self.jd[i] = self.rnd()
        self.td = [self.rnd() for _ in range(16)]
        self.imgs = []
        for _ in range(4):
            self.imgs.append({5: self.rnd() % 0x100,
                              6: self.rnd() % 0x100})
        self.log = []

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def run_layout(self):
        w, h = self.w, self.h
        jp, jd = self.jp, self.jd
        for a in (jp, jd):
            a[0] = 0x50
            a[1] = h - 0x50
            a[2] = 1
            a[3] = w - 0x3C
            a[5] = 1
            a[6] = w - 0xE6
            a[8] = 1
            a[9] = w - 0xA8
            a[10] = h - 0x32
            a[11] = 1
            a[12] = w - 0x93
            a[13] = h - 0x69
            a[14] = 1
            a[15] = w - 0x69
            a[16] = h - 0x93
            a[17] = 1
            a[18] = w - 0x32
            a[19] = h - 0xA8
            a[20] = 1
            a[21] = w - 0x32
            a[22] = h - 0xD4
            a[23] = 1
        jd[4] = h - 0x3C
        jp[4] = h - 0x2D
        jd[7] = h - 0x2D
        self.log.append("L")

    def run_touchdata(self):
        jp = self.jp
        imgs = self.imgs
        pairs = [
            (imgs[0], 2), (imgs[1], 5), (imgs[2], 8), (imgs[3], 11),
            (imgs[3], 14), (imgs[3], 17), (imgs[3], 20), (imgs[3], 23)]
        for k, (img, sidx) in enumerate(pairs):
            self.td[2 * k] = calc_scaled_size(img[5], jp[sidx])
            self.td[2 * k + 1] = calc_scaled_size(img[6], jp[sidx])

    def dump(self):
        return [
            "L",
            "JP" + "".join(" %x" % v for v in self.jp),
            "JD" + "".join(" %x" % v for v in self.jd),
            "TD" + "".join(" %x" % v for v in self.td),
        ]


def build():
    srcs = ["resetjoypad_golden.c"] + [
        "ingamemenu.c", "paperdoll.c", "unitstat.c", "atlas.c",
        "raster.c", "datfile.c"]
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


def run_case(name, w, h):
    ref = Ref(w, h)
    ref.run_layout()
    ref.run_touchdata()
    exp = ref.dump()
    p = subprocess.run([BIN, str(w), str(h)], capture_output=True,
                       text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = p.stdout.splitlines()
    assert got == exp, "%s:\n C  : %s\n ref: %s" % (
        name, "\n C  : ".join(got[:6]), "\n ref: ".join(exp[:6]))
    return 1


def main():
    checks = 0
    if build():
        return 1
    checks += run_case("ipad", 480, 320)
    checks += run_case("otra", 640, 480)
    checks += run_case("peq", 320, 240)
    print("resetjoypad: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
