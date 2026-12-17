#!/usr/bin/env python3
"""Golden del cluster gemas-escritura (u522).

Espejo desde el asm del ELF original (contract_inventario §1.1-§1.5,
re-verificado insn-a-insn con capstone en u522):

- addGem @0x49cd0: *myGEM += n; si > 0x3e8 -> *myGEM = 0x3e8; retorna
  la suma SIN cap (quirk: el cap solo escribe memoria @0x49ce4).
- fakeSaveGemData @0x49cec: malloc(0x3e8), pos=4, wInt(myGEM) crudo,
  FILE_SaveNSData("shareGData", buf, 4), free.
- saveGemData2File @0x4cdd0: malloc(0x3e8), pos=8, 3 pares (byte
  (s8)getRandom(0x64) + int myGEM+0x2f4 / +0xed / -0xaa-0xff) + byte
  final de ruido (pos=24; el contrato u171 decia "4 pares"), encap,
  FILE_SaveNSData("bladex.png", buf, pos), free, fakeSaveGemData,
  return 1.
- saveTempGemFile @0x4ce7c: malloc(0x400), memset 0, pos=8, 62 ints
  (i=2..0x3f): i==0x3c -> (myGEM+0x603)<<1 (offset 0xf0), resto
  getRandom(myGEM+0x5c7); encap, FILE_SaveNSData("tempdata", buf, pos),
  free, return 1.
- saveGemData @0x4cf0c: s2f + temp; retorna 1.

getRandom = LCG determinista compartido con el driver C.
Compila tests/gemwrite_golden.c + port/src/save.c.
"""
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/gemwrite_golden_bin"

checks = 0
SEED = 12345


def run(*cmds):
    stdin = "".join("%s\n" % " ".join(str(x) for x in c) for c in cmds)
    r = subprocess.run([BIN], input=stdin, capture_output=True, text=True)
    assert r.returncode == 0, (cmds, r.stderr)
    return r.stdout.strip().split("\n")


class Rng:
    def __init__(self, seed):
        self.state = seed & 0xFFFFFFFF

    def rnd(self, n):
        self.state = (self.state * 1103515245 + 12345) & 0xFFFFFFFF
        return ((self.state >> 16) & 0x7FFF) % n


def encap(rng, p, size):
    b0 = size & 0x800000FF
    if b0 & 0x80000000:
        b0 = ((b0 - 1) | 0xFFFFFF00) + 1
    p[0] = b0 & 0xFF
    r1 = rng.rnd(0x7F)
    r2 = rng.rnd(0x7F)
    p[1] = (r1 + 1) & 0xFF
    p[2] = (r2 + 1) & 0xFF
    v = (size & 0xFFFFFFFF) >> 8
    p[4] = v & 0xFF
    p[5] = (v >> 8) & 0xFF
    p[6] = (v >> 16) & 0xFF
    p[7] = (v >> 24) & 0xFF
    acc = 0
    for i in range(4, size):
        b = p[i]
        acc ^= struct.unpack("<b", bytes([b]))[0]
        p[i] = (p[i % 3] ^ b ^ (i & 0xFF)) & 0xFF
    p[3] = acc & 0xFF
    return [r1, r2]


def w_int(p, pos, v):
    p[pos:pos + 4] = struct.pack("<i", v)
    return pos + 4


def w_byte(p, pos, v):
    p[pos] = v & 0xFF
    return pos + 1


def hx(p, n):
    return "".join("%02x" % b for b in p[:n])


def alloc_pattern(size):
    """Memoria 'no inicializada' determinista del driver: byte i = i&0xff."""
    return bytearray(i & 0xFF for i in range(size))


def case(cmds, want):
    global checks
    got = run(*cmds)
    assert got == want, (cmds, got, want)
    checks += 1


def add_case(gem, n):
    v = ((gem + n + 2**31) % 2**32) - 2**31  # aritmetica s32 del asm
    mem = 0x3E8 if v > 0x3E8 else v
    want = ["R %d" % v, "V %d" % mem]
    case([("rand", SEED), ("gem", gem), ("add", n)], want)


def fake_case(gem):
    rng = Rng(SEED)
    buf = alloc_pattern(0x3E8)
    pos = w_int(buf, 4, gem)          # el int cae en buf[4..7] (pos=4)
    assert pos == 8
    # FILE_SaveNSData guarda buf[0..3]: 4 bytes NO escritos (fake save)
    want = ["A 1000", "W shareGData 4 %s" % hx(buf, 4), "Z"]
    case([("rand", SEED), ("gem", gem), ("fake",)], want)


def s2f_case(gem):
    rng = Rng(SEED)
    fakebuf = alloc_pattern(0x3E8)
    p = bytearray(0x3E8)
    pos = 8
    gs = []
    for delta in (0x2F4, 0xED, -0xAA - 0xFF):
        r = rng.rnd(0x64)
        gs.append(r)
        pos = w_byte(p, pos, r)
        pos = w_int(p, pos, gem + delta)
    r = rng.rnd(0x64)
    gs.append(r)
    pos = w_byte(p, pos, r)
    er = encap(rng, p, pos)
    want = (["A 1000"]
            + ["G %d" % g for g in gs]
            + ["G %d" % e for e in er]
            + ["W bladex.png %d %s" % (pos, hx(p, min(pos, 32))), "Z",
               "A 1000", "W shareGData 4 %s" % hx(fakebuf, 4), "Z",
               "R 1"])
    case([("rand", SEED), ("gem", gem), ("s2f",)], want)


def temp_case(gem):
    rng = Rng(SEED)
    p = bytearray(0x400)
    pos = 8
    gs = []
    for i in range(2, 0x40):
        if i == 0x3C:
            pos = w_int(p, pos, (gem + 0x603) << 1)
        else:
            r = rng.rnd(gem + 0x5C7)
            gs.append(r)
            pos = w_int(p, pos, r)
    er = encap(rng, p, pos)
    want = (["A 1024"]
            + ["G %d" % g for g in gs]
            + ["G %d" % e for e in er]
            + ["W tempdata %d %s" % (pos, hx(p, min(pos, 32))), "Z",
               "R 1"])
    case([("rand", SEED), ("gem", gem), ("temp",)], want)


def sg_case(gem):
    rng = Rng(SEED)
    fakebuf = alloc_pattern(0x3E8)
    p1 = bytearray(0x3E8)
    pos = 8
    gs = []
    for delta in (0x2F4, 0xED, -0xAA - 0xFF):
        r = rng.rnd(0x64)
        gs.append(r)
        pos = w_byte(p1, pos, r)
        pos = w_int(p1, pos, gem + delta)
    r = rng.rnd(0x64)
    gs.append(r)
    pos = w_byte(p1, pos, r)
    er1 = encap(rng, p1, pos)
    p2 = bytearray(0x400)
    pos2 = 8
    for i in range(2, 0x40):
        if i == 0x3C:
            pos2 = w_int(p2, pos2, (gem + 0x603) << 1)
        else:
            r = rng.rnd(gem + 0x5C7)
            gs.append(r)
            pos2 = w_int(p2, pos2, r)
    er2 = encap(rng, p2, pos2)
    want = (["A 1000"]
            + ["G %d" % g for g in gs[:4]]
            + ["G %d" % e for e in er1]
            + ["W bladex.png %d %s" % (pos, hx(p1, min(pos, 32))), "Z",
               "A 1000", "W shareGData 4 %s" % hx(fakebuf, 4), "Z"]
            + ["A 1024"]
            + ["G %d" % g for g in gs[4:]]
            + ["G %d" % e for e in er2]
            + ["W tempdata %d %s" % (pos2, hx(p2, min(pos2, 32))), "Z", "R 1"])
    case([("rand", SEED), ("gem", gem), ("sg",)], want)


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I", SRC,
                         os.path.join(ROOT, "tests", "gemwrite_golden.c"),
                         os.path.join(SRC, "save.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for gem in (0, 1, 999, 1000, 1001, 5000, 0x7FFFFFFF):
        for n in (0, 1, 5, 1000, -1, -5000):
            add_case(gem, n)
    add_case(-2000000000, -2000000000)  # overflow s32: mismo UB en ambos

    for gem in (0, 1, 123, 999, 0x7FFFFFFF, -1, -123456):
        fake_case(gem)

    for gem in (0, 1, 100, 999, 1000, 0x3E8, -1):
        s2f_case(gem)

    for gem in (0, 1, 100, 999, 1000, 0x1234):
        temp_case(gem)

    for gem in (0, 5, 777, 1000):
        sg_case(gem)

    print("gemwrite_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
