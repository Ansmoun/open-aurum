#!/usr/bin/env python3
"""Golden de newgameunit (newGameUnit @0x58c80, fin 0x58cd2).

Referencia independiente en Python que replica el asm insn a insn
(tools/fase0_dis.py 0x58c80 0x58d24, contract_unidades §3, u529):

  - words +0x14..+0x28 = 1 (6 stores); byte +0x11 = 0.
  - bytes +0x2c = 1, +0x2d = 1, +0x2e = 0; byte +0x83 = 9.
  - word +0x88 = 0; WORD +0x8c = 0xa (CORRECCION u529: el contrato
    decía byte; el str también limpia +0x8d..+0x8f).
  - bytes +0x96 = 0, +0x97 = 0; byte +0xc8 = 0xff.
  - comboCount (0x11c48c) = 0 (slot 0x79c2c, doble indirección).
  - u[0] = type; halfword +0x90 = 1; words +0xc0/+0xc4 = 0.

Compara contra el CLI C `newgameunit <fill> <type>`
(tests/newgameunit_golden.c): NGU <hex 0x1e0> CC <combo>.

Uso: python3 tests/newgameunit_test.py   (desde la raiz del repo)
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/newgameunit_golden_bin"


def ref(fill, typ):
    u = bytearray([fill & 0xFF]) * 0x1e0
    combo = 0x77
    u = bytearray([fill & 0xFF] * 0x1e0)
    u[0] = 0

    def w32(off, v):
        for i in range(4):
            u[off + i] = (v >> (8 * i)) & 0xFF

    def w16(off, v):
        u[off] = v & 0xFF
        u[off + 1] = (v >> 8) & 0xFF

    for off in (0x14, 0x18, 0x1c, 0x20, 0x24, 0x28):
        w32(off, 1)                                # 0x58c8a-94
    u[0x11] = 0                                    # 0x58c96
    u[0x2c] = 1                                    # 0x58c9a
    u[0x2d] = 1                                    # 0x58c9c
    u[0x2e] = 0                                    # 0x58c9e
    u[0x83] = 9                                    # 0x58ca2
    w32(0x88, 0)                                   # 0x58ca8
    w32(0x8c, 0xa)                                 # WORD @0x58caa
    u[0x96] = 0                                    # 0x58cac
    u[0x97] = 0                                    # 0x58cae
    u[0xc8] = 0xff                                 # 0x58cb4
    combo = 0                                      # 0x58cbc
    u[0] = typ & 0xFF                              # 0x58cbe
    w16(0x90, 1)                                   # 0x58cc4
    w32(0xc0, 0)                                   # 0x58ccc
    w32(0xc4, 0)                                   # 0x58cce
    return "NGU" + "".join("%02x" % b for b in u) + " CC %d" % combo


def main():
    srcs = ["newgameunit_golden.c", "unitpool.c", "paperdoll.c",
            "unitstat.c", "atlas.c", "raster.c", "datfile.c"]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", srcs[0])] +
                        [os.path.join(SRC, s) for s in srcs[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    checks = 0
    for fill in (0, 0x11, 0xff, 0xa5):
        for typ in (0, 1, 0xa, 0xff):
            want = ref(fill, typ)
            p = subprocess.run([BIN, "newgameunit", str(fill), str(typ)],
                               capture_output=True, text=True)
            assert p.returncode == 0, (fill, typ, p.stderr[:200])
            got = p.stdout.strip()
            assert got == want, (fill, typ, got[:80], want[:80])
            checks += 1
    print("newgameunit_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
