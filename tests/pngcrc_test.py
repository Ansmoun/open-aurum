#!/usr/bin/env python3
"""Golden de PNG_Write_CRC @0x6bf3c (0x7bf3c): sello CRC32 de chunk PNG.

El espejo replica el asm insn a insn (trazado u-BM5.65):
  - make_crc_table @0x6be3c: tabla 256 u32, poly 0xedb88320, semilla r6=1,
    8 iteraciones (bit = c&1; c >>= 1; si bit c ^= poly); tabla en .bss
    (slot GOT 0x79e50 -> 0x1e9d00), puesta a 0 con memset 0x400 por el
    wrapper @0x6be7a;
  - crc32 @0x6bf0c: r4 = -1; por byte: r6 = (byte ^ r4) & 0xff;
    r4 = (r4 >> 8) ^ tabla[r6]; retorno ~r4 (mvns) -> CRC32 zlib canonico;
  - PNG_Write_CRC @0x6bf3c: clen = BE32(png+pos) (0x6bea8);
    crc = crc32(png+pos+4, clen+4); BE32(crc) en png+pos+8+clen (0x6be94).

El port (atlas.c, png_crc32 + sello en load_png_with_variant) usa el mismo
CRC32 bitwise; se contrasta espejo == port == zlib.crc32.
"""
import os
import random
import struct
import subprocess
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/pngcrc_golden_bin"


def build():
    subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(TESTS, "pngcrc_golden.c"), "-lm", "-o", BIN],
        check=True)


def make_crc_table():
    poly = 0xEDB88320
    table = []
    for i in range(256):
        c = i
        for _ in range(8):
            bit = c & 1
            c >>= 1
            if bit:
                c ^= poly
        table.append(c & 0xFFFFFFFF)
    return table


TABLE = make_crc_table()


def asm_crc32(data):
    r4 = 0xFFFFFFFF
    for b in data:
        r6 = (b ^ r4) & 0xFF
        r4 = ((r4 >> 8) ^ TABLE[r6]) & 0xFFFFFFFF
    return (~r4) & 0xFFFFFFFF


def be32(buf, pos):
    return struct.unpack(">I", buf[pos:pos + 4])[0]


def asm_wrap(png, pos):
    clen = be32(png, pos)
    crc = asm_crc32(png[pos + 4:pos + 4 + clen + 4])
    out = bytearray(png)
    need = pos + 8 + clen + 4
    if len(out) < need:
        out.extend(b"\x00" * (need - len(out)))
    out[pos + 8 + clen:pos + 12 + clen] = struct.pack(">I", crc)
    return bytes(out[:need])


def run(stdin_text):
    r = subprocess.run([BIN], input=stdin_text, capture_output=True,
                       text=True, check=True)
    return r.stdout.strip().splitlines()


def chunk(ctype, data):
    return struct.pack(">I", len(data)) + ctype + data


def main():
    build()
    checks = 0

    def ok(cond, label):
        nonlocal checks
        checks += 1
        if not cond:
            raise SystemExit("FALLO: %s" % label)

    cmds = []
    expects = []

    # 1. valor de check canonico CRC-32
    cmds.append("crc 313233343536373839")
    expects.append(("crc", b"123456789", 0))

    # 2. buffer vacio
    cmds.append("crc ")
    expects.append(("crc", b"", 0))

    # 3. cuerpo de chunk real (IHDR de 13 bytes)
    ihdr = chunk(b"IHDR", struct.pack(">IIBBBBB", 4, 4, 8, 3, 0, 0, 0))
    cmds.append("crc " + ihdr.hex())
    expects.append(("crc", ihdr, 0))

    # 4. fuzz de crc contra zlib
    rng = random.Random(65)
    for _ in range(30):
        blob = bytes(rng.randrange(256) for _ in range(rng.randrange(65)))
        cmds.append("crc " + blob.hex())
        expects.append(("crc", blob, 0))

    # 5. wrap: mini-PNG con IHDR + PLTE, sello en ambos chunks
    sig = bytes.fromhex("89504e470d0a1a0a")
    plte = chunk(b"PLTE", bytes(rng.randrange(256) for _ in range(9)))
    trst = chunk(b"tRNS", b"\x00\x01\x02")
    png = sig + ihdr + plte + trst
    for pos in (8, 8 + len(ihdr)):
        cmds.append("wrap %d %s" % (pos, png.hex()))
        expects.append(("wrap", png, pos))

    # 6. wrap de chunk de longitud 0
    zlen = chunk(b"tEXt", b"")
    mini = sig + zlen
    cmds.append("wrap 8 " + mini.hex())
    expects.append(("wrap", mini, 8))

    out = run("\n".join(cmds) + "\n")
    ok(len(out) == len(cmds), "lineas de salida %d != %d" % (len(out), len(cmds)))

    for line, (kind, blob, wpos) in zip(out, expects):
        if kind == "crc":
            want = asm_crc32(blob)
            ok(line == "CRC %08x" % want, "crc espejo %r" % line)
            ok(want == zlib.crc32(blob) & 0xFFFFFFFF, "crc zlib %r" % line)
        else:
            ok(line == asm_wrap(blob, wpos).hex(), "wrap espejo")
            clen = be32(blob, wpos)
            want = struct.pack(
                ">I", zlib.crc32(blob[wpos + 4:wpos + 4 + clen + 4]) & 0xFFFFFFFF)
            got = bytes.fromhex(line)[wpos + 8 + clen:wpos + 12 + clen]
            ok(got == want, "crc en chunk %r != %r" % (got.hex(), want.hex()))
            sealed = bytes.fromhex(line)
            ok(sealed[:wpos] == blob[:wpos],
               "wrap toca fuera del crc en pos %d" % wpos)

    print("OK %d/%d checks" % (checks, checks))


if __name__ == "__main__":
    main()
