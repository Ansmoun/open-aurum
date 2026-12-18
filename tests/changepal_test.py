#!/usr/bin/env python3
"""Espejo del golden createChangePaletteImage (u-D4).

Reimplementa en python, sin mirar el C, createChangePaletteImage @0x601d4
segun el trazado insn a insn (capstone, 0x601d4..0x6027e): palId < 0 ->
JNI_CreateImage(res_png, res_png); si no, FILE_GetResourceData(res_png) ->
handle, FILE_GetResourceData(res_map) -> mapa; pos = PLTE_POS (walk de
chunks desde 8); count = chunk_len/3; mapa: n = (s8)map[4], record k en
5+5k (id (s8), off = BE32 @5k+6 con primer byte CON signo), sin match ->
off = 0; memcpy(png+pos+8, map+off, 3*count); CRC-32 zlib sobre
'PLTE'+data escrito BE tras el data; JNI_CreateDataImage(png, handle);
UTIL_ByteToInt(map, 0) descartado; knlFree(map); knlFree(png).
"""
import os
import subprocess
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/changepal_golden_bin"

SIG = b"\x89PNG\r\n\x1a\n"


def be32(p, off):
    return (p[off] << 24) | (p[off + 1] << 16) | (p[off + 2] << 8) | p[off + 3]


def build_png(c0, c1):
    p = bytearray(59)
    p[0:8] = SIG
    p[8:12] = (13).to_bytes(4, "big")
    p[12:16] = b"IHDR"
    p[33:37] = (6).to_bytes(4, "big")
    p[37:41] = b"PLTE"
    p[41:44] = bytes(c0)
    p[44:47] = bytes(c1)
    p[51:55] = b"IEND"
    return p


def build_map(n, ids, offs, pals):
    m = bytearray(64)
    m[0:4] = b"PALM"
    m[4] = n & 0xFF
    for i in range(n):
        m[5 + 5 * i] = ids[i] & 0xFF
        m[6 + 5 * i:10 + 5 * i] = offs[i].to_bytes(4, "big")
    m[16:16 + len(pals)] = pals
    return m


def s8(v):
    return v - 0x100 if v >= 0x80 else v


def mirror(res_map, res_png, pal_id, log):
    """Replica el flujo del ELF; devuelve (out, log)."""
    if pal_id < 0:
        log.append("CREATE_IMAGE %d %d" % (1, 1))
        return 0x1111
    png = bytearray(res_png)
    handle = 55
    log.append("RES png")
    log.append("RES map")
    pos = 8
    while True:
        if png[pos + 4:pos + 8] == b"PLTE":
            break
        pos += be32(png, pos) + 12
    chunk_len = be32(png, pos)
    count = chunk_len // 3
    n = s8(res_map[4])
    off = 0
    for k in range(n):
        if s8(res_map[5 + 5 * k]) == pal_id:
            off = be32(res_map, 6 + 5 * k)
            break
    png[pos + 8:pos + 8 + 3 * count] = res_map[off:off + 3 * count]
    crc = zlib.crc32(bytes(png[pos + 4:pos + 8 + chunk_len])) & 0xFFFFFFFF
    png[pos + 8 + chunk_len:pos + 12 + chunk_len] = crc.to_bytes(4, "big")
    log.append("CREATE_DATA_IMAGE handle=%d pos=%d len=%d plte=%s" % (
        handle, pos, chunk_len, png[pos + 4:pos + 8 + chunk_len].hex()))
    log.append("FREE map")
    log.append("FREE png")
    return 0x2222


PALS = bytes([0x10, 0x20, 0x30, 0x40, 0x50, 0x60,
              0xAA, 0xBB, 0xCC, 0x01, 0x02, 0x03,
              0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x11])

CASES = {
    "match": dict(png=(0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00),
                  map=(2, [1, 0], [16, 22]), pal=1),
    "fallback": dict(png=(0x01, 0x02, 0x03, 0x04, 0x05, 0x06),
                     map=(2, [1, 0], [16, 22]), pal=9),
    "neg": dict(png=(0, 0, 0, 0, 0, 0),
                map=(3, [1, 0, -2], [16, 22, 28]), pal=-2),
    "negpal": dict(png=(0, 0, 0, 0, 0, 0),
                   map=(2, [1, 0], [16, 22]), pal=-3),
}


def run_case(bin_path, name, cfg):
    c0 = cfg["png"][0:3]
    c1 = cfg["png"][3:6]
    ids, offs = cfg["map"][1], cfg["map"][2]
    res_png = build_png(c0, c1)
    res_map = build_map(cfg["map"][0], ids, offs, PALS)
    exp = ["RES png", "RES map"] if cfg["pal"] >= 0 else \
        ["CREATE_IMAGE 1 1"]
    if cfg["pal"] >= 0:
        log = []
        mirror(res_map, res_png, cfg["pal"], log)
        exp = log
    r = subprocess.run([bin_path, name], capture_output=True, text=True)
    got = r.stdout.strip().splitlines()
    if got != exp:
        print("%s FALLO\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return 1
    print("%s OK (%d lineas)" % (name, len(got)))
    return 0


def run_all(bin_path):
    return sum(run_case(bin_path, name, cfg) for name, cfg in CASES.items())


def main():
    fails = 0
    for extra in (["-O2"], ["-O1", "-g", "-fsanitize=address,undefined"]):
        global BIN
        bin_i = BIN + ("asan" if any("fsanitize" in e for e in extra) else "")
        subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests", "changepal_golden.c"),
                        os.path.join(SRC, "atlas.c"), "-o", bin_i, "-lm"] +
                       extra, check=True)
        fails += run_all(bin_i)
    print("changepal: %d/4 casos OK x2 configs" % (4 - fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
