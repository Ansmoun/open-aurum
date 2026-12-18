#!/usr/bin/env python3
"""Espejo independiente del golden tests/checkfree_golden.c (u557).

Reimplementa la plantilla checkAndFree<Slot> @0x43730..0x44d58
directamente en Python (cache T[id], texturas rec+4+i*4, GL_Destroy y
knlFree como hooks) y compara su traza con la del binario C.

Uso: checkfree_test.py [ruta_golden]
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "checkfree_golden.c")
STUBS_SRC = os.path.join(HERE, "loadmy_stubs.c")
PORT_SRC = os.path.join(HERE, "..", "port", "src", "paperdoll.c")
BIN = "/tmp/checkfree_golden"

# slot -> N de texturas (contract §6, verificado contra los cmp del bucle)
SLOT_N = {
    "helmet": 0xC, "head": 0x24, "body": 0x52, "sword": 0x48,
    "shield": 0x30, "armor": 0x15, "righthand": 0x32, "lefthand": 0x32,
    "boots": 0x46, "etclayer": 0x46, "setanim": 0,
}
SLOT_ID = {n: i for i, n in enumerate(SLOT_N)}


def espejo(lines):
    caches = {n: {} for n in SLOT_N}
    last_slot = -1
    out = []

    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        tok = line.split()
        cmd = tok[0]
        slot = tok[1] if len(tok) > 1 else ""
        idv = int(tok[2], 0) if len(tok) > 2 else -1
        if cmd == "a":
            ntex = int(tok[3], 0)
            caches[slot][idv] = [0x1000 + i if i < ntex else 0
                                 for i in range(SLOT_N[slot])]
        elif cmd == "f":
            last_slot = SLOT_ID[slot]
            rec = caches[slot].get(idv)
            if rec is not None:
                for i, t in enumerate(rec):
                    if t:
                        out.append("D %d %d" % (SLOT_ID[slot], i))
                rec[:] = [0] * len(rec)
                out.append("F %d" % SLOT_ID[slot])
                del caches[slot][idv]
                if slot == "setanim":
                    out.append("R REC")
                else:
                    out.append("R %d" % idv)
            else:
                if slot == "setanim":
                    out.append("R 0")
                else:
                    out.append("R %d" % idv)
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
    input_text = open(os.path.join(HERE, "checkfree_in.txt")).read()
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
    print("checkfree_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
