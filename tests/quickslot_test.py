#!/usr/bin/env python3
"""Golden de checkQuickSlotItem @0x299a4 (u282) y
checkRegistQuickSlotSkill @0x29974 (u543, contract_combate §2.1).

El espejo se calcula desde el asm del ELF original (contract_hud §17.0,
re-verificado insn-a-insn con capstone en u282): item (t==0) y
(s16)rec[2]==id -> 1; skill ((s8)t==1) y (s16)rec[2]==id -> TAMBIEN 1
(quirk anterior del contrato, "skill devuelve el id", era incorrecto);
tipos 2/3 ignorados; sin match -> 0.
u543 añade checkRegistQuickSlotSkill (misma tabla 0x106f0c, registros de
0xa): (s8)rec[0]==3 (ldrsb) y (s16)rec[2]==skill_id -> 1, resto 0.
Compila tests/quickslot_golden.c + port/src/inventory.c.
"""
import os
import random
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/quickslot_golden_bin"

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def mirror_check(item_id, recs):
    for (t, v) in recs:
        if t == 0 and s16(v) == item_id:
            return 1
        if s8(t) == 1 and s16(v) == item_id:
            return 1
    return 0


def mirror_check_skill(skill_id, recs):
    for (t, v) in recs:
        if s8(t) == 3 and s16(v) == skill_id:
            return 1
    return 0


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def parse_out(out):
    ret, tab, sret = out.split("|")
    recs = []
    for part in tab.split(","):
        t, v = (int(x) for x in part.split(":"))
        recs.append((t, v))
    return int(ret), recs, int(sret)


def case(item_id, recs):
    global checks
    spec = ",".join("%d:%d:%d" % (i, t, v)
                    for i, (t, v) in enumerate(recs))
    got, tab, sgot = parse_out(run(item_id, spec if spec else "0:9:0"))
    want = mirror_check(item_id, recs)
    assert got == want, (item_id, recs, got, want)
    swant = mirror_check_skill(item_id, recs)
    assert sgot == swant, (item_id, recs, sgot, swant)
    assert tab == [(t, s16(v)) for (t, v) in recs], (item_id, recs, tab)
    checks += 1


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "quickslot_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    empty = [(0, 0)] * 8

    for item_id in (-32768, -2, -1, 0, 1, 2, 7, 0x64, 0x1234, 32767):
        case(item_id, empty)

    for t in (0, 1, 2, 3, 4, 0x7f, 0x80, 0xff):
        for v in (-32768, -1, 0, 1, 7, 0x64, 0x1234, 32767):
            for item_id in (-1, 0, 1, 7, 0x64, 0x1234, 32767):
                recs = empty[:]
                recs[3] = (t, v)
                case(item_id, recs)

    for item_id in (0, 1, 5, 0x64):
        for slot in range(8):
            for t in (0, 1):
                recs = empty[:]
                recs[slot] = (t, item_id)
                case(item_id, recs)

    recs = empty[:]
    recs[2] = (0, 9)
    recs[5] = (1, 9)
    case(9, recs)
    recs = empty[:]
    recs[0] = (2, 9)
    recs[1] = (3, 9)
    recs[4] = (0xff, 9)
    case(9, recs)
    recs = empty[:]
    recs[1] = (0, 0xffff)
    case(-1, recs)
    case(0xffff, recs)

    # --- u543: checkRegistQuickSlotSkill @0x29974 (tipo 3 exclusivo) ---
    recs = empty[:]
    recs[0] = (3, 0x64)
    recs[6] = (1, 0x64)
    case(0x64, recs)          # skill en slot 0 -> 1; item en 6 no molesta
    recs = empty[:]
    recs[7] = (3, -2)
    case(-2, recs)            # skill en el ultimo slot
    recs = empty[:]
    recs[4] = (0x83, 5)       # (s8)0x83 = -125 != 3: ignorado
    recs[5] = (0xff, 5)
    case(5, recs)             # tipos negativos != 3 no registran
    recs = empty[:]
    recs[2] = (3, 0x8000)     # (s16) rec = -32768
    case(-32768, recs)
    case(32768, recs)         # id fuera de s16: (s16)rec nunca == 32768

    rng = random.Random(282)
    for _ in range(300):
        recs = []
        for _ in range(8):
            t = rng.choice([0, 1, 2, 3, 0x80, 0xff])
            v = rng.randrange(-32768, 32768)
            recs.append((t, v))
        item_id = rng.choice([rng.randrange(-32768, 32768),
                              rng.choice([0, 1])])
        case(item_id, recs)

    print("quickslot_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
