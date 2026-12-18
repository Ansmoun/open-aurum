#!/usr/bin/env python3
"""Espejo independiente del golden tests/loadmy_golden.c (u556).

Reimplementa la plantilla loadMy<Slot> @0x59120..0x592a2 directamente
en Python (lectura con signo de unit[off] y hook si id >= 0) y compara
su traza con la del binario C. No incluye el port.

Uso: loadmy_test.py [ruta_golden]
"""
import subprocess
import sys
import os

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "loadmy_golden.c")
STUBS_SRC = os.path.join(HERE, "loadmy_stubs.c")
PORT_SRC = os.path.join(HERE, "..", "port", "src", "paperdoll.c")
BIN = "/tmp/loadmy_golden"

# slot -> (offset unit, con-signo-16)
SLOT_OFF = {
    "helmet": (6, False),
    "head": (7, False),
    "body": (8, True),
    "sword": (0xA, False),
    "shield": (0xB, False),
    "anim": (4, True),
    "armor": (0xC, False),
    "righthand": (0xD, False),
    "lefthand": (0xE, False),
    "boots": (0xF, False),
    "etclayer": (0x10, False),
}
SLOT_ID = {n: i for i, n in enumerate([
    "helmet", "head", "body", "sword", "shield", "armor",
    "righthand", "lefthand", "boots", "etclayer", "anim"])}


def s8(v):
    return v - 0x100 if v & 0x80 else v


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def espejo(lines):
    """Trazadera independiente: misma semantica que el ASM."""
    unit = [0] * 0x12
    env = {"count": 0, "slot": 0, "id": 0}
    out = []

    def hook(slot_id, ident):
        env["count"] += 1
        env["slot"] = slot_id
        env["id"] = ident
        out.append("CC %d %d" % (slot_id, ident))

    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        tok = line.split()
        if tok[0] == "b":
            unit[int(tok[1], 0)] = int(tok[2], 0) & 0xFF
        elif tok[0] == "w":
            off = int(tok[1], 0)
            v = int(tok[2], 0) & 0xFFFF
            unit[off] = v & 0xFF
            unit[off + 1] = (v >> 8) & 0xFF
        else:
            slot, _off = tok[0], int(tok[1], 0)
            off, is16 = SLOT_OFF[slot]
            b = unit[off]
            ident = s16(b | (unit[off + 1] << 8)) if is16 else s8(b)
            if ident >= 0:
                hook(SLOT_ID[slot], ident)
            out.append("E %d %d %d" % (env["count"], env["slot"], env["id"]))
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
    input_text = open(os.path.join(HERE, "loadmy_in.txt")).read()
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
    print("loadmy_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
