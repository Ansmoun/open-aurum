#!/usr/bin/env python3
"""Golden de stripItemInven @0x5f874 y stripItem @0x5f9b8 (u284).

Espejo desde el asm del ELF original (contract_inventario §4.2,
contract_items §6.1; ambos re-verificados insn-a-insn con capstone en
u284). La tabla heroCharSet 0x110024 vive en .bss: tabla sintética
(idéntica a la del driver). Compila tests/strip_golden.c +
port/src/inventory.c + item.c + question.c + rng.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/strip_golden_bin"

NSLOT = 8

checks = 0


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


HC = []
for i in range(4):
    HC.append([i * 3, 0, i + 7, 0, i + 50, 0, i + 1, 0])


def strip_log(env, code):
    if len(env["log"]) < 64:
        env["log"].append(code)


def strip_common(unit, env):
    cs = env["cs"]
    strip_log(env, 13)
    if cs < 0:
        return cs
    hc = HC[cs]
    strip_log(env, 9)
    strip_log(env, 10)
    strip_log(env, 11)
    strip_log(env, 14)
    env["wtype"] = env["cwt"] & 0xFF
    strip_log(env, 12)
    return cs


def find_empty(main_inv, max_):
    for j in range(max_):
        rec = main_inv[j]
        if s16(rec[0] | (rec[1] << 8)) < 0:
            return j
    return -1


def mirror_sin(slot, eid, cur, max_, cs, cwt, occ):
    equip = []
    main_inv = []
    for i in range(NSLOT):
        base = s16(5 + i) if i < occ else -1
        equip.append([base & 0xFF, (base >> 8) & 0xFF] + [0] * (0x6A - 2))
        main_inv.append([base & 0xFF, (base >> 8) & 0xFF]
                        + [0] * (0x6A - 2))
    if 0 <= slot < NSLOT:
        equip[slot][0] = s16(eid) & 0xFF
        equip[slot][1] = (s16(eid) >> 8) & 0xFF
        equip[slot][0x12] = s16(eid) & 0x7F
    env = {"log": [], "cs": cs, "cwt": cwt, "wtype": 0xEE}
    ret = 1
    empty = find_empty(main_inv, s8(max_))
    if slot < 0:
        return (ret, env, cur, 0xEE, equip, main_inv)
    off = 0x6A * slot
    rec = equip[slot]
    if s16(rec[0] | (rec[1] << 8)) < 0:
        return (ret, env, cur, 0xEE, equip, main_inv)
    if s8(cur) >= s8(max_):
        return (ret, env, cur, 0xEE, equip, main_inv)
    dst = main_inv[empty]
    item_set_mir(dst, off, s8(rec[0x12]))
    for k in range(0x6A):
        dst[k] = rec[k]
    cur = (cur + 1) & 0xFF
    if slot == 1:
        strip_log(env, 1)
    elif slot == 3:
        strip_log(env, 2)
    elif slot == 4:
        strip_log(env, 3)
    elif slot == 6:
        for c in (4, 5, 6, 7, 8):
            strip_log(env, c)
    rec[0] = 0xFF
    rec[1] = 0xFF
    if strip_common(0x1000, env) < 0:
        ret = 0
    return (ret, env, cur, env["wtype"], equip, main_inv)


def item_set_mir(dst, iid, p3):
    """item_set @0x64230 con id fuera de rango: 868 items; id >= 868 o
    < 0 sale sin tocar nada (verificado en item_set_test). id = 0x6a*slot
    del QUIRK puede caer fuera: el binario hace los writes igual? No:
    setItem empieza con id check u214. Replica: fuera de rango -> no-op
    (el memcpy posterior sobreescribe)."""
    if 0 <= iid < 868:
        dst[0] = iid & 0xFF
        dst[1] = (iid >> 8) & 0xFF
        dst[2] = 1
    return


def mirror_sit(slot, eid, cs, cwt):
    equip = [[0xFF, 0xFF] + [0] * (0x6A - 2) for _ in range(NSLOT)]
    if 0 <= slot < NSLOT:
        equip[slot][0] = s16(eid) & 0xFF
        equip[slot][1] = (s16(eid) >> 8) & 0xFF
    env = {"log": [], "cs": cs, "cwt": cwt, "wtype": 0xEE}
    if slot < 0:
        return (env, env["wtype"])
    rec = equip[slot]
    if s16(rec[0] | (rec[1] << 8)) < 0:
        return (env, env["wtype"])
    if slot == 1:
        strip_log(env, 1)
    elif slot == 3:
        strip_log(env, 2)
    elif slot == 4:
        strip_log(env, 3)
    elif slot == 6:
        for c in (4, 5, 6, 7, 8):
            strip_log(env, c)
    strip_common(0x1000, env)
    return (env, env["wtype"])


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "strip_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for slot in (-1, 0, 1, 2, 3, 4, 5, 6, 7):
        for eid in (-1, 0, 5, 0x1234):
            for (cur, max_, occ) in ((0, 8, 0), (3, 8, 3), (2, 4, 1)):
                for cs in (-1, 0, 2):
                    for cwt in (0, 5, 0xff):
                        out = run("sin", slot, eid, cur, max_, cs, cwt,
                                  occ)
                        parts = out.split("|")
                        got = (int(parts[0]),
                               [int(x) for x in parts[1].split(",")]
                               if parts[1] else [],
                               int(parts[2]), int(parts[3]),
                               int(parts[4]), parts[5])
                        ret, env, cur2, wt2, equip, main_inv = \
                            mirror_sin(slot, eid, cur, max_, cs, cwt, occ)
                        idx = slot if 0 <= slot < NSLOT else 0
                        eqid = s16(equip[idx][0] | (equip[idx][1] << 8))
                        dst = "".join("%02x" % (main_inv[occ if occ < NSLOT
                                                else 0][k] & 0xFF)
                                      for k in range(0x12))
                        want = (ret, env["log"], cur2, wt2, eqid, dst)
                        assert got == want, ((slot, eid, cur, max_, cs,
                                              cwt, occ), got, want)
                        checks += 1

    for slot in (-1, 0, 1, 2, 3, 4, 5, 6, 7):
        for eid in (-1, 0, 5, 0x1234):
            for cs in (-1, 0, 2):
                for cwt in (0, 7):
                    out = run("sit", slot, eid, cs, cwt)
                    parts = out.split("|")
                    got = ([int(x) for x in parts[1].split(",")]
                           if parts[1] else [], int(parts[2]))
                    env, wt = mirror_sit(slot, eid, cs, cwt)
                    want = (env["log"], wt)
                    assert got == want, ((slot, eid, cs, cwt), got, want)
                    checks += 1

    print("strip_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
