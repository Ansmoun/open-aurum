#!/usr/bin/env python3
"""Espejo independiente del golden tests/herochs_golden.c (u564).

Reimplementa el asm de setHeroCharSetNumber @0x46cf4..0x46d51
directamente en Python (trazado insn a insn) y compara su salida con la
del binario C:

  Por heroe i en [0,15) (cmp #0xf / bne @0x46d4c):
    cs = (s8)heroes_tbl[i] (ldrsb @0x46d12)
    c = cidef + 0x16*cs (muls @0x46d18)
    out[+0] (s16) = u16 en c+0 (ldrh @0x46d1a, strh @0x46d20)
    setname = (s16)out[+0] (lsls/asrs 0x10 @0x46d22)
    arg0 = (s16)*(u16*)(0x7b8f8 + 0x14*setname + 4) (ldrsh @0x46d2c)
    arg1 = (s8)c[6] (ldrb + lsls24/asrs24 @0x46d2e)
    out[+4] (s16) = getBodyCostumeImgIdx(arg0, arg1) (bl 0x5993c,
        strh @0x46d3a; -1 si no hay match)
    out[+2] (u8) = byte bajo de *(u16*)(0x7b8f8 + 0x14*idx + 2)
        (ldrh @0x46d40, strb @0x46d42)
    out += 8 @0x46d46

ERRATA de contract_paperdoll §7: arg0 sale de la tabla 0x14 indexada
por cidef[cs].u16[+0], NO de cidef[cs].s16[+4].

Uso: herochs_test.py
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "herochs_golden.c")
STUBS_SRC = os.path.join(HERE, "loadmy_stubs.c")
PORT_SRC = os.path.join(HERE, "..", "port", "src", "paperdoll.c")
BIN = "/tmp/herochs_golden"

HEROES_N = 15
CIDEF_LO = -130
CIDEF_HI = 128
CPAD = -CIDEF_LO * 0x16
CN = CIDEF_HI * 0x16
BODY_LO = -21
BODY_HI = 172
BPAD = -BODY_LO * 0x14
BN = BODY_HI * 0x14
PAIRS_N = 172

HEROES = [0, 1, 2, 3, 4, 5, 6, 7, 0xFF, 0xFE, 0x0A, 0x0B, 0x0C, 0x0D, 0x80]


def s8(v):
    v &= 0xFF
    return v - 0x100 if v & 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def c_mod30(q):
    return q - 30 * int(q / 30)   # truncado como el % de C99


def fixtures():
    cidef = [0] * (CPAD + CN)
    body = [0] * (BPAD + BN)
    pairs = [0] * (PAIRS_N * 4)
    for r in range(CIDEF_LO, CIDEF_HI):
        c = CPAD + r * 0x16
        setname = (c_mod30(r * 7 + 11) - 5) & 0xFFFF
        cidef[c] = setname & 0xFF
        cidef[c + 1] = (setname >> 8) & 0xFF
        cidef[c + 6] = 77
    for j in range(BODY_LO, BODY_HI):
        t = BPAD + j * 0x14
        a = (j * 5 - 3) & 0xFFFF
        b = (j * 13 + 5) & 0xFFFF
        body[t + 4] = a & 0xFF
        body[t + 5] = (a >> 8) & 0xFF
        body[t + 2] = b & 0xFF
        body[t + 3] = (b >> 8) & 0xFF
    for i in range(PAIRS_N):
        pairs[i * 4] = i & 0xFF
        pairs[i * 4 + 1] = (i >> 8) & 0xFF
        pairs[i * 4 + 2] = 77
        pairs[i * 4 + 3] = 0
    return cidef, body, pairs


def body_pair_idx(a, b, pairs):
    for i in range(0xAC):
        e0 = s16(pairs[i * 4] | (pairs[i * 4 + 1] << 8))
        e1 = s16(pairs[i * 4 + 2] | (pairs[i * 4 + 3] << 8))
        if e0 == a and e1 == b:
            return i
    return -1


def run_all(cidef, body, pairs):
    out = [0] * (HEROES_N * 8)
    for i in range(0xF):
        cs = s8(HEROES[i])
        cb = CPAD + 0x16 * cs
        setname = s16(cidef[cb] | (cidef[cb + 1] << 8))
        out[i * 8] = setname & 0xFF
        out[i * 8 + 1] = (setname >> 8) & 0xFF
        tb = BPAD + 0x14 * setname
        a = s16(body[tb + 4] | (body[tb + 5] << 8))
        b = s8(cidef[cb + 6])
        idx = body_pair_idx(a, b, pairs)
        out[i * 8 + 4] = idx & 0xFF
        out[i * 8 + 5] = (idx >> 8) & 0xFF
        ti = BPAD + 0x14 * idx
        out[i * 8 + 2] = (body[ti + 2] | (body[ti + 3] << 8)) & 0xFF
    return out


def dump(out):
    lines = []
    for i in range(HEROES_N):
        v0 = s16(out[i * 8] | (out[i * 8 + 1] << 8))
        v2 = out[i * 8 + 2]
        v4 = s16(out[i * 8 + 4] | (out[i * 8 + 5] << 8))
        lines.append("R %d %d %d %d" % (i, v0, v2, v4))
    return lines


def espejo(lines):
    cidef, body, pairs = fixtures()
    out = []
    for ln in lines:
        t = ln.split()
        if not t:
            continue
        op = t[0]
        if op in ("a", "A"):
            out.extend(dump(run_all(cidef, body, pairs)))
        elif op == "p":
            i, a, b = int(t[1]), s16(int(t[2])), s16(int(t[3]))
            pairs[i * 4] = a & 0xFF
            pairs[i * 4 + 1] = (a >> 8) & 0xFF
            pairs[i * 4 + 2] = b & 0xFF
            pairs[i * 4 + 3] = (b >> 8) & 0xFF
            out.append("P %d %d %d" % (i, a, b))
    return out


def build_and_run(input_text):
    if not os.path.exists(BIN):
        subprocess.run(
            ["gcc", "-O2", "-std=c99", "-Wall", "-Wextra",
             "-I", os.path.join(HERE, "..", "port", "src"),
             "-o", BIN, GOLDEN_SRC, PORT_SRC, STUBS_SRC, "-lm"],
            check=True)
    p = subprocess.run([BIN], input=input_text, capture_output=True,
                       text=True)
    if p.returncode != 0:
        raise RuntimeError("golden rc=%d: %s" % (p.returncode, p.stderr))
    return p.stdout.splitlines()


def main():
    lines = ["a"]
    lines += ["p 0 -3 77", "A"]
    lines += ["p 171 62 77", "A"]
    lines += ["p 62 62 0", "A"]
    lines += ["p 5 30000 -32768", "A"]
    input_text = "\n".join(lines) + "\n"

    got = build_and_run(input_text)
    want = espejo(lines)
    fails = 0
    for i, (g, w) in enumerate(zip(got, want)):
        if g != w:
            print("FAIL linea %d: golden=%r espejo=%r" % (i + 1, g, w))
            fails += 1
    if len(got) != len(want):
        print("FAIL longitud: golden=%d espejo=%d" % (len(got), len(want)))
        fails += 1
    print("herochs_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
