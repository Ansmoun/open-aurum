#!/usr/bin/env python3
"""Espejo independiente del golden tests/change_golden.c (u562).

Reimplementa en Python la plantilla change<Slot> @0x597c4..0x5991a
(capstone, trazado insn a insn) sobre las plantillas freeMy (u558) y
loadMy (u556), y compara su traza con la del binario C:

  change<Slot>(unit, newId):
    1. id actual del slot: s8 (ldrsb) / s16 (ldrsh) / u8 (ldrb);
       s8/s16: id != -1 (adds #1 / beq) -> freeMy<Slot>;
       u8 (armor/righthand/lefthand/boots/etclayer): id <= 0x7f
       unsigned (cmp #0x7f / bhi) -> freeMy<Slot>.
    2. unit[off] = newId (strb / strh, byte bajo + byte alto).
    3. load: s8/s16 newId != -1 exacto; u8 newId >= 0 SIGNED
       (cmp #0 / blt) — newId -2 no carga en u8.

Uso: change_test.py
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "change_golden.c")
STUBS_SRC = os.path.join(HERE, "loadmy_stubs.c")
PORT_SRC = os.path.join(HERE, "..", "port", "src", "paperdoll.c")
BIN = "/tmp/change_golden"

SLOTS = ["helmet", "head", "body", "sword", "shield", "armor",
         "righthand", "lefthand", "boots", "etclayer", "setanim"]
OFFS = {"helmet": 6, "head": 7, "body": 8, "sword": 0xA, "shield": 0xB,
        "armor": 0xC, "righthand": 0xD, "lefthand": 0xE, "boots": 0xF,
        "etclayer": 0x10, "setanim": 4}
S16 = {"body", "setanim"}
U8GATE = {"armor", "righthand", "lefthand", "boots", "etclayer"}
# slot -> indice FreeEnv (DT/CF) e indice LoadEnv (CC)
FE_IDX = {n: (10 if n == "setanim" else i) for i, n in enumerate(SLOTS)}


def s8(v):
    return v - 0x100 if v & 0x80 else v


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


class Estado:
    def __init__(self):
        self.caches = {n: {} for n in SLOTS}
        self.pool = [[0] * 0x1E0 for _ in range(40)]
        self.unit = [0] * 0x1E0
        self.fe_last = None
        self.le_last = None

    def rd(self, u, slot):
        off = OFFS[slot]
        v = u[off] | (u[off + 1] << 8)
        return s16(v) if slot in S16 else s8(u[off])

    def check_and_free(self, slot, idv, out):
        rec = self.caches[slot].get(idv)
        if rec is not None:
            if slot != "setanim":
                for i, t in enumerate(rec):
                    if t:
                        out.append("DT %d %d" % (FE_IDX[slot], i))
                rec[:] = [0] * len(rec)
            out.append("KF")
            del self.caches[slot][idv]
        self.fe_last = (FE_IDX[slot], idv)

    def free_my(self, slot, out):
        u = self.unit
        idv = self.rd(u, slot)
        if idv < 0:
            return
        used = any(p[0] != u[0] and self.rd(p, slot) == idv
                   for p in self.pool)
        if not used:
            self.check_and_free(slot, idv, out)
        u[OFFS[slot]] = 0xFF
        if slot in S16:
            u[OFFS[slot] + 1] = 0xFF

    def change(self, slot, new_id, out):
        u = self.unit
        idv = self.rd(u, slot)
        if slot in U8GATE:
            if u[OFFS[slot]] <= 0x7F:
                self.free_my(slot, out)
        else:
            if idv != -1:
                self.free_my(slot, out)
        u[OFFS[slot]] = new_id & 0xFF
        if slot in S16:
            u[OFFS[slot] + 1] = (new_id >> 8) & 0xFF
        # loadMy relee el slot ALMACENADO con signo (bmi) y solo llama
        # checkAndCreate si esa lectura >= 0 (0x59130 armor: ldrb +
        # lsls24/asrs24; s16: ldrsh). El gate del newId en change no
        # basta: 0x80 se almacena y la releida da -128 -> sin CC.
        rid = self.rd(u, slot)
        if rid >= 0:
            self.le_last = (FE_IDX[slot], rid)
            out.append("CC %d %d" % self.le_last)
        if self.fe_last is not None:
            out.append("CF %d %d" % self.fe_last)
            self.fe_last = None
        out.append("S %d %d" % (u[OFFS[slot]], u[OFFS[slot] + 1]))


def espejo(lines):
    e = Estado()
    out = []
    for ln in lines:
        t = ln.split()
        if not t:
            continue
        if t[0] == "a" and len(t) == 4:
            e.caches[t[1]][int(t[2])] = [0x1000 + i for i in range(int(t[3]))]
        elif t[0] == "p" and len(t) == 5:
            p = e.pool[int(t[1])]
            p[0] = int(t[2], 0) & 0xFF
            p[OFFS[t[3]]] = int(t[4], 0) & 0xFF
            p[OFFS[t[3]] + 1] = (int(t[4], 0) >> 8) & 0xFF
        elif t[0] == "u" and len(t) == 4:
            e.unit = [0] * 0x1E0
            e.unit[0] = int(t[1], 0) & 0xFF
            e.unit[OFFS[t[2]]] = int(t[3], 0) & 0xFF
            e.unit[OFFS[t[2]] + 1] = (int(t[3], 0) >> 8) & 0xFF
        elif t[0] == "c" and len(t) == 3:
            e.change(t[1], int(t[2], 0), out)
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
    for slot in SLOTS:
        new_ids = (-1, 0, 1, 5, 0x2A, 0x7F, 0x80, 0xFF, 0x100, -2, -128)
        for nid in new_ids:
            lines.append("u 7 %s 3" % slot)
            lines.append("c %s %d" % (slot, nid))
        lines.append("u 7 %s -1" % slot)
        lines.append("c %s 9" % slot)
        lines.append("u 7 %s 0x80" % slot)
        lines.append("c %s 4" % slot)
        lines.append("u 7 %s 0xffff" % slot)
        lines.append("c %s 4" % slot)
        lines.append("c %s -2" % slot)
        lines.append("c %s -1" % slot)
        lines.append("c %s 0x1ff" % slot)
        lines.append("c %s 12" % slot)
        lines.append("u 7 %s 12" % slot)
        lines.append("a %s 12 2" % slot)
        lines.append("c %s 12" % slot)
        lines.append("c %s 13" % slot)
        lines.append("c %s -1" % slot)
        lines.append("a %s 13 0" % slot)
        lines.append("c %s 13" % slot)
        lines.append("c %s 5" % slot)
        lines.append("c %s 5" % slot)
        lines.append("u 7 %s 5" % slot)
        lines.append("p 3 9 %s 5" % slot)
        lines.append("c %s 6" % slot)
        lines.append("p 4 8 %s 6" % slot)
        lines.append("c %s 7" % slot)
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
    print("change_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
