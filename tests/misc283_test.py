#!/usr/bin/env python3
"""Golden de getNumberWidthCount @0x6bc90 y getWeaponStylePointIdx
@0x5b84c (u283).

Espejos desde el asm del ELF original (contract_events §29,
contract_inventario §13.3; tabla 0x11c5a2 leída del ELF). Compila
tests/misc283_golden.c + port/src/inventory.c + item.c + question.c +
rng.c + uitext.c.
"""
import os
import random
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/misc283_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))

checks = 0

# La tabla real (0x11c5a2, adyacente a heroID) vive en .bss y se rellena
# en runtime: no esta en el fichero ELF. El asm no depende de su
# contenido, asi que el golden usa una tabla sintética determinista.
STYLE_TABLE = bytes((i * 7 + 3) & 0xFF for i in range(0x100))
TABLE_HEX = STYLE_TABLE.hex()


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def u32(v):
    return v & 0xFFFFFFFF


def mirror_num(n):
    sign = (u32(n - 1) | u32(n)) >> 31
    cnt = 0
    while True:
        r = cnt + sign
        cnt += 1
        if n <= 0:
            return r
        n //= 10


def mirror_wp(weapon_byte):
    w = weapon_byte & 0xFF
    if s8(w) < 0:
        return -1
    idx = s8(w)
    val = (STYLE_TABLE[idx] + 5 * w) & 0xFF
    return struct.unpack("<b", struct.pack("<B", val))[0]


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "misc283_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         os.path.join(SRC, "uitext.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for n in (-2147483648, -2147483647, -123456, -100, -11, -10, -2, -1,
              0, 1, 5, 9, 10, 11, 99, 100, 101, 999, 1000, 12345,
              99999, 100000, 999999, 1000000, 2147483646, 2147483647):
        got = int(run("num", n))
        want = mirror_num(n)
        assert got == want, (n, got, want)
        checks += 1

    rng = random.Random(283)
    for _ in range(200):
        n = rng.randint(-2147483648, 2147483647)
        got = int(run("num", n))
        want = mirror_num(n)
        assert got == want, (n, got, want)
        checks += 1

    for w in list(range(0x78, 0x100)) + [0, 1, 2, 0x40, 0x7f]:
        got = int(run("wp", w, TABLE_HEX))
        want = mirror_wp(w)
        assert got == want, (w, got, want)
        checks += 1

    print("misc283_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
