#!/usr/bin/env python3
"""Espejo independiente del golden tests/freemy_golden.c (u558).

Reimplementa la plantilla freeMy<Slot> @0x58f28..0x59804 directamente
en Python (refcount por pool 0x1e0/0x4b00, quirk del byte +0x00, reset
-1) y compara su traza con la del binario C.

Uso: freemy_test.py
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "freemy_golden.c")
STUBS_SRC = os.path.join(HERE, "loadmy_stubs.c")
PORT_SRC = os.path.join(HERE, "..", "port", "src", "paperdoll.c")
BIN = "/tmp/freemy_golden"

SLOTS = ["helmet", "head", "body", "sword", "shield", "armor",
         "righthand", "lefthand", "boots", "etclayer", "setanim"]
OFFS = {"helmet": 6, "head": 7, "body": 8, "sword": 0xA, "shield": 0xB,
        "armor": 0xC, "righthand": 0xD, "lefthand": 0xE, "boots": 0xF,
        "etclayer": 0x10, "setanim": 4}
S16 = {"body", "setanim"}
# slot golden -> slot FreeEnv del checkAndFree (CF token)
CF_SLOT = {n: (10 if n == "setanim" else i) for i, n in enumerate(SLOTS)}


def s8(v):
    return v - 0x100 if v & 0x80 else v


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def espejo(lines):
    caches = {n: {} for n in SLOTS}
    pool = [[0] * 0x1e0 for _ in range(40)]
    unit = [0] * 0x1e0
    out = []

    def rd(u, slot):
        off = OFFS[slot]
        v = u[off] | (u[off + 1] << 8)
        return s16(v) if slot in S16 else s8(u[off])

    def raw(u, slot):
        off = OFFS[slot]
        v = u[off] | (u[off + 1] << 8)
        return v if slot in S16 else u[off]

    def wr(u, slot, val):
        off = OFFS[slot]
        u[off] = val & 0xFF
        u[off + 1] = (val >> 8) & 0xFF

    for rawline in lines:
        line = rawline.strip()
        if not line:
            continue
        tok = line.split()
        cmd = tok[0]
        if cmd == "a":
            slot, idv, ntex = tok[1], int(tok[2], 0), int(tok[3], 0)
            caches[slot][idv] = [0x1000 + i if i < ntex else 0
                                 for i in range(0x60)]
        elif cmd == "p":
            i, tid, slot, idv = (int(tok[1], 0), int(tok[2], 0),
                                 tok[3], int(tok[4], 0))
            pool[i][0] = tid & 0xFF
            wr(pool[i], slot, idv)
        elif cmd == "u":
            tid, slot, idv = int(tok[1], 0), tok[2], int(tok[3], 0)
            unit = [0] * 0x1e0
            unit[0] = tid & 0xFF
            wr(unit, slot, idv)
        elif cmd == "r":
            for sl in ["head", "body", "helmet", "sword", "shield",
                       "armor", "righthand", "lefthand", "boots",
                       "etclayer", "setanim"]:
                idv = rd(unit, sl)
                if idv >= 0:
                    used = any(p[0] != unit[0] and rd(p, sl) == idv
                               for p in pool)
                    if not used:
                        rec = caches[sl].get(idv)
                        if rec is not None:
                            for i, t in enumerate(rec):
                                if t:
                                    out.append("DT %d %d" % (CF_SLOT[sl], i))
                            rec[:] = [0] * len(rec)
                            out.append("KF")
                            del caches[sl][idv]
                    wr(unit, sl, -1)
            h = unit[0x1dc] | (unit[0x1dd] << 8) | (unit[0x1de] << 16) | (unit[0x1df] << 24)
            hs = h - 0x100000000 if h & 0x80000000 else h
            if hs >= 0:
                out.append("FP %d" % hs)
            unit[0x1dc:0x1e0] = [0xFF] * 4
            out.append("Z 0")
        elif cmd == "h":
            v = int(tok[1], 0) & 0xFFFFFFFF
            unit[0x1dc:0x1e0] = [v & 0xFF, (v >> 8) & 0xFF,
                                 (v >> 16) & 0xFF, (v >> 24) & 0xFF]
        elif cmd == "c":
            u = unit
            u[0x96] = 4
            u[0x98] = 0xFF
            u[0xa0] = u[0xa1] = 0
            u[0xa2] = u[0xa3] = 0xFF
            for i in range(0xc0, 0xc8):
                u[i] = 0
            u[0xc8] = 0xFF
            u[2] = u[3] = 0xFF
            u[0xd8] = 0
            h = u[0x1dc] | (u[0x1dd] << 8) | (u[0x1de] << 16) | (u[0x1df] << 24)
            hs = h - 0x100000000 if h & 0x80000000 else h
            if hs >= 0:
                out.append("FP %d" % hs)
            u[0x1dc:0x1e0] = [0xFF] * 4
            out.append("Q " + " ".join(str(b) for b in u[:0x1e0]))
        elif cmd == "f":
            slot = tok[1]
            idv = rd(unit, slot)
            if idv >= 0:
                used = any(p[0] != unit[0] and rd(p, slot) == idv
                           for p in pool)
                if not used:
                    rec = caches[slot].get(idv)
                    if rec is not None:
                        for i, t in enumerate(rec):
                            if t:
                                out.append("DT %d %d" % (CF_SLOT[slot], i))
                        rec[:] = [0] * len(rec)
                        out.append("KF")
                        del caches[slot][idv]
                    out.append("CF %d %d" % (CF_SLOT[slot], idv))
                wr(unit, slot, -1)
            out.append("S %d" % raw(unit, slot))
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
    input_text = open(os.path.join(HERE, "freemy_in.txt")).read()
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
    print("freemy_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
