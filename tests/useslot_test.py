#!/usr/bin/env python3
"""Golden de useSlot @0x4f450 (u520).

El espejo se calcula desde el asm del ELF original (contract_events
§24.3, re-verificado insn-a-insn con capstone en u520):

- gate (s8)unit[0x96]==4 -> sin efecto.
- slot 9: g_bSpawnUnit 0->1 y return (sin reset).
- t = (s16)rec[2]; t<0 o (s16)rec[6] (cooltime) > 0 -> sin efecto.
- type = (s8)rec[0]; type==3 (skill, SIN check de count):
  checkCanUseSkillMap()==0 -> reset; useSkill(ctx,t)==0 -> reset;
  ok -> rec[6]=rec[8]=(u16)(SKILL_DATA[0x1a*t+6]*0xa) + reset.
  (el binario salta por beq @0x4f4a8 antes del count; el segundo test
  cmp r3,#3 @0x4f4b6 es inalcanzable).
- count = (s16)rec[4] <= 0 -> sin efecto (solo se llega con type!=3).
- type!=0 (y !=3) -> solo resetSlotSum.
- type==0 (item): kind = (s8)ITEM_DATA[9*t]:
  * kind==0x18 (scroll): cis = canISave(); (t==0x309 y mapa==0) o
    cis==0 -> popup KEY_STR_1996 + reset; si no:
    idx = itemUseFirstIdx(inven, (s8)max, id); ok = useItem(t,
    **unitIndex, -1); ok -> cooltime(slot); no -> KEY_STR_1994; reset.
  * otro kind: idx = itemUseFirstIdx(...); ok = useItem(t, ctx,
    idx)  [CORRECCION 2: ctx, no *unitIndex]; ok -> cooltime; no ->
    "- 사용 실패 -"; reset.

Compila tests/useslot_golden.c + port/src/inventory.c.
"""
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/useslot_golden_bin"

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def mirror(status, slot, type_, t, count, cool, cis, map_, ccusm,
           uskill, uitem, kind, inven_ids):
    """Devuelve (log, cool6, cool8, spawn) segun el asm."""
    c0 = (s16(cool) & 0xFFFF) if slot != 9 else 0
    if s8(status) == 4:
        return "", c0, 0, 0
    if slot == 9:
        return "", 0, 0, 1
    if s16(t) < 0:
        return "", c0, 0, 0
    if s16(cool) > 0:
        return "", c0, 0, 0
    ty = s8(type_)
    if ty == 3:
        if ccusm == 0:
            return "K" + "R%d" % slot, c0, 0, 0
        if uskill == 0:
            return "K" + "S0" + "R%d" % slot, c0, 0, 0
        c = (struct.unpack("<H", struct.pack("<H", s16(t) * 0x1a + 6))[0],)
        base = 0x07  # SKILL_DATA[+6]=7 en el harness
        v = (base * 0xa) & 0xFFFF
        return ("K" + "S1" + "R%d" % slot, v, v, 0)
    if s16(count) <= 0:
        return "", c0, 0, 0
    if ty != 0:
        return "R%d" % slot, c0, 0, 0
    if s8(kind) == 0x18:
        if s16(t) == 0x309 and s16(map_) == 0:
            return "C" + "P1996" + "R%d" % slot, c0, 0, 0
        if cis == 0:
            return "C" + "P1996" + "R%d" % slot, c0, 0, 0
        idx = -1
        for i in range(len(inven_ids) - 1, -1, -1):
            if s16(inven_ids[i]) == s16(t):
                idx = i
                break
        if uitem != 0:
            return ("C" + "F%d" % idx + "U1:1" + "Q%d" % slot
                    + "R%d" % slot, c0, 0, 0)
        return ("C" + "F%d" % idx + "U0:1" + "P1994" + "R%d" % slot,
                c0, 0, 0)
    idx = -1
    for i in range(len(inven_ids) - 1, -1, -1):
        if s16(inven_ids[i]) == s16(t):
            idx = i
            break
    if uitem != 0:
        return ("F%d" % idx + "U1:0" + "Q%d" % slot + "R%d" % slot,
                c0, 0, 0)
    return ("F%d" % idx + "U0:0" + "PFAIL" + "R%d" % slot, c0, 0, 0)


def case(status, slot, type_, t, count, cool, cis, map_, ccusm, uskill,
         uitem, kind, inven_ids):
    global checks
    spec = ",".join(str(x) for x in inven_ids)
    out = run(status, slot, type_, t, count, cool, cis, map_, ccusm,
              uskill, uitem, kind, spec)
    got = out.split("|")
    want = mirror(status, slot, type_, t, count, cool, cis, map_, ccusm,
                  uskill, uitem, kind, inven_ids)
    want = [str(x) for x in want]
    assert got == want, (status, slot, type_, t, count, cool, cis, map_,
                         ccusm, uskill, uitem, kind, inven_ids, got, want)
    checks += 1


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "useslot_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    ids = [0x309, 7, 0x64]

    for status in (3, 4, 5, 0xff, 0xfb):
        case(status, 2, 0, 0x309, 3, 0, 1, 5, 1, 1, 1, 0x18, ids)

    for spawn in (0, 1):
        case(0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, ids)

    for t in (-1, -32768, 0, 1, 0x309, 0x64):
        for cool in (0, 1, 0x7fff):
            case(0, 1, 0, t, 2, cool, 1, 5, 1, 1, 1, 0x18, ids)

    for type_ in (0, 1, 2, 3, 4, 0x7f, 0x80, 0xff):
        for count in (0, 1, 5, -1):
            case(0, 1, type_, 0x64, count, 0, 1, 5, 1, 1, 1, 0, ids)

    for ccusm in (0, 1):
        for uskill in (0, 1):
            case(0, 1, 3, 0x64, 0, 0, 1, 5, ccusm, uskill, 1, 0, ids)

    for t in (0x309, 0x64):
        for map_ in (0, 1):
            for cis in (0, 1):
                for uitem in (0, 1):
                    case(0, 1, 0, t, 2, 0, cis, map_, 1, 1, uitem,
                         0x18, ids)

    for kind in (0, 1, 2, 0x17, 0x18, 0x19, 0x80):
        for uitem in (0, 1):
            case(0, 1, 0, 0x64, 2, 0, 1, 5, 1, 1, uitem, kind, ids)

    for inven in ([], [7], [7, 0x64, 7], [0x64], [7, 7, 7]):
        for t in (7, 0x64, 0x309):
            case(0, 1, 0, t, 2, 0, 1, 5, 1, 1, 1, 0, inven)

    for slot in range(0, 9):
        case(0, slot, 0, 7, 2, 0, 1, 5, 1, 1, 1, 0, ids)

    rng = random.Random(520)
    for _ in range(400):
        status = rng.choice([0, 3, 4, 5, 0xff, 0x100])
        slot = rng.choice([0, 1, 4, 8, 9])
        type_ = rng.choice([0, 1, 2, 3, 0xff, 0x100])
        t = rng.choice([0, 1, 7, 0x64, 0x309, -1, 0xffff])
        count = rng.choice([0, 1, 2, 5, -1])
        cool = rng.choice([0, 0, 1, 0x7fff])
        cis = rng.choice([0, 1])
        map_ = rng.choice([0, 1, 5])
        ccusm = rng.choice([0, 1])
        uskill = rng.choice([0, 1])
        uitem = rng.choice([0, 1])
        kind = rng.choice([0, 1, 2, 0x17, 0x18, 0x19, 0x80])
        inven = [rng.choice([0, 1, 7, 0x64, 0x309])
                 for _ in range(rng.randint(0, 4))]
        case(status, slot, type_, t, count, cool, cis, map_, ccusm,
             uskill, uitem, kind, inven)

    print("useslot_test: %d checks OK" % checks)


if __name__ == "__main__":
    sys_exit = main
    raise SystemExit(main())
