#!/usr/bin/env python3
"""Golden de map_obj_anchor (loadImageGameObject @0x55d4c): offset px del
objeto id sobre tileInfo @ELF 0xbaaca (725 B, 5 B/id: [fp i8][b1 i8]
[xoff i8][yoff i8][solid u8]).

Referencia independiente en Python que lee tileInfo del propio .so y
replica obj_offset (rama fp 1..6 con clamp, xoff/yoff con signo,
oy = yoff - img_h + TILE). Compara contra el CLI C `objanchor`.

Uso: python3 tests/objanchor_test.py   (desde la raiz del repo)
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

TILEINFO_ELF = 0xBAACA      # tileInfo, 725 B (5 B/id, 145 ids)
TILEINFO_N = 145
TILE = 18                   # map.c:22


def vaddr_to_off(data, vaddr):
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from(
            "<6I", data, o)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)


def s8(v):
    return v - 256 if v >= 128 else v


def load_tileinfo():
    data = open(SO, "rb").read()
    off = vaddr_to_off(data, TILEINFO_ELF)
    return data[off:off + 5 * TILEINFO_N]


def obj_offset(ti, oid, img_h):
    """loadImageGameObject @0x55d4c -> (ok, ox, oy)."""
    fp = s8(ti[oid * 5])
    if fp < 1:
        return 0, 0, 0
    if fp == 1:
        adj = 0
    elif fp in (2, 3, 4):
        adj = fp - 2
    elif fp == 5:
        adj = fp - 4
    elif fp == 6:
        adj = fp - 6
    else:
        adj = 0
    if adj < 0:
        adj = 0
    ox = (adj >> 1) * TILE + s8(ti[oid * 5 + 2])
    oy = s8(ti[oid * 5 + 3]) - img_h + TILE
    return 1, ox, oy


def main():
    ti = load_tileinfo()
    total = 0
    fails = 0
    img_hs = (0, TILE, 36, 96)
    for oid in range(TILEINFO_N):
        for img_h in img_hs:
            ok, ox, oy = obj_offset(ti, oid, img_h)
            out = subprocess.run(
                [BIN, "x", "objanchor", str(oid), str(img_h)],
                capture_output=True, text=True).stdout.strip()
            f = out.split()
            got = (int(f[1]), int(f[3]), int(f[4]))
            want = (ok, ox, oy)
            total += 1
            if got != want:
                fails += 1
                if fails <= 5:
                    print("FALLO oid=%d img_h=%d: C=%s py=%s"
                          % (oid, img_h, got, want))
    print("objanchor golden: %d checks, %d fallos" % (total, fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
