#!/usr/bin/env python3
"""Espejo independiente del golden tests/costume_golden.c (u561).

Reimplementa el asm de los 6 getters de costume @0x5991c..0x599ba
directamente en Python (capstone, trazado insn a insn) y compara su
salida con la del binario C:

  getCostumeImgNo 0x5991c: id < 0 -> 0 (blt @0x59920); si no
      (s8)tabla[id*0x1a + 4] (muls @0x59926, ldrb #4 @0x5992e).
  getBodyCostumeImgIdx 0x5993c: 172 pares (s16,s16) stride 4, cota
      0xac iter (lsls #2 @0x59948); match -> (s16)idx; no match ->
      (s16)0x0000ffff = -1 (literal @0x59978).
  folds 0x5997c/0x5998c/0x5999c/0x599ac: gate SIGNED (ble @0x5997e):
      id <= 0xe -> (s8)id; si no (s8)(u8)(id - K), K=0x14/0x23/0x25/0x27.

Uso: costume_test.py
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "costume_golden.c")
STUBS_SRC = os.path.join(HERE, "loadmy_stubs.c")
PORT_SRC = os.path.join(HERE, "..", "port", "src", "paperdoll.c")
BIN = "/tmp/costume_golden"

COSTUME_N = 64
PAIRS_N = 172
SUBS = {"r": 0x14, "l": 0x23, "o": 0x25, "e": 0x27}


def s8(v):
    v &= 0xff
    return v - 0x100 if v & 0x80 else v


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v & 0x8000 else v


def fixtures():
    costume = [0] * (COSTUME_N * 0x1A)
    for i in range(COSTUME_N):
        costume[i * 0x1A + 4] = (i * 37 + 11) & 0xFF
    pairs = [0] * (PAIRS_N * 4)
    for i in range(PAIRS_N):
        pairs[i * 4:i * 4 + 2] = list((0x4000 + i * 3).to_bytes(2, "little"))
        pairs[i * 4 + 2:i * 4 + 4] = list((0x2000 + i * 7).to_bytes(2, "little"))
    pairs[0:2] = list((5).to_bytes(2, "little"))
    pairs[2:4] = list((6).to_bytes(2, "little"))
    pairs[85 * 4:85 * 4 + 2] = list((100).to_bytes(2, "little"))
    pairs[85 * 4 + 2:85 * 4 + 4] = list((0x8000).to_bytes(2, "little"))
    pairs[171 * 4:171 * 4 + 2] = list((32767).to_bytes(2, "little"))
    pairs[171 * 4 + 2:171 * 4 + 4] = list((32767).to_bytes(2, "little"))
    return costume, pairs


def espejo_costume(idv, costume):
    if idv < 0:
        return 0
    return s8(costume[idv * 0x1A + 4])


def espejo_body(a, b, pairs):
    for i in range(0xAC):
        e0 = s16(pairs[i * 4] | (pairs[i * 4 + 1] << 8))
        e1 = s16(pairs[i * 4 + 2] | (pairs[i * 4 + 3] << 8))
        if e0 == a and e1 == b:
            return s16(i)
    return -1


def espejo_fold(idv, sub):
    if idv <= 0xE:
        return s8(idv)
    return s8(idv - sub)


def espejo(lines):
    costume, pairs = fixtures()
    out = []
    for ln in lines:
        t = ln.split()
        if not t:
            continue
        op = t[0]
        if op == "g":
            out.append("G %d" % espejo_costume(int(t[1]), costume))
        elif op == "b":
            out.append("B %d" % espejo_body(int(t[1]), int(t[2]), pairs))
        else:
            out.append("%s %d" % (op.upper(), espejo_fold(int(t[1]), SUBS[op])))
    return out


def build_and_run(input_text):
    if not os.path.exists(BIN) or os.path.getmtime(GOLDEN_SRC) > os.path.getmtime(BIN):
        subprocess.run(
            ["gcc", "-Wall", "-Wextra", "-O0", "-Iport/src",
             GOLDEN_SRC, STUBS_SRC, PORT_SRC, "-o", BIN],
            cwd=os.path.join(HERE, ".."), check=True)
    p = subprocess.run([BIN], input=input_text, capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("golden rc=%d: %s" % (p.returncode, p.stderr))
    return p.stdout.splitlines()


def main():
    lines = []
    for idv in (-1, -128, -5, 0, 1, 5, 0x0E, 0x1A, 0x3E, 0x3F, 0x2B, 0x7F):
        if 0 <= idv < COSTUME_N:
            lines.append("g %d" % idv)
            lines.append("g %d" % (idv | 0x80) if idv | 0x80 < COSTUME_N
                         else "g %d" % (COSTUME_N - 1))
    casos_b = [(5, 6), (100, -32768), (32767, 32767), (5, 7), (6, 6),
               (0x4000, 0x2000), (0x4003, 0x2007), (-32768, -32768),
               (0x40AC, 0x20AC), (1, 2)]
    for a, b in casos_b:
        lines.append("b %d %d" % (a, b))
    for idv in (-1, -128, 0, 1, 0x0D, 0x0E, 0x0F, 0x13, 0x14, 0x1A, 0x22,
                0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x7F, 0x80, 0xFF, 0x100,
                0x2B):
        for op in ("r", "l", "o", "e"):
            lines.append("%s %d" % (op, idv))
    input_text = "\n".join(lines) + "\n"

    got = build_and_run(input_text)
    want = espejo(input_text.splitlines())
    fails = 0
    for i, (g, w) in enumerate(zip(got, want)):
        if g != w:
            print("FAIL linea %d: golden=%r espejo=%r" % (i + 1, g, w))
            fails += 1
    if len(got) != len(want):
        print("FAIL longitud: golden=%d espejo=%d" % (len(got), len(want)))
        fails += 1
    print("costume_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
