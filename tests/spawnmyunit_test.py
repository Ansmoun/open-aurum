#!/usr/bin/env python3
"""Golden de spawnmyunit (spawnMyUnit @0x5b898, fin 0x5ba72).

Referencia independiente en Python que replica el asm insn a insn
(tools/fase0_dis2.py, contract_unidades §4):

  - Gates: (s8)*0x7d808 >= 0 (0x5b8a8-b4); (s16)*0x11bbf4 <= 0
    (0x5b8bc-c4); lider u32[0x24] >= bdv(sb,8) (0x5b8f6-900).
  - Fase 1: barrido BACKWARDS de las entradas 1..n0-1 del grupo 0 con
    n0 leido UNA vez (r4 @0x5b908; el asm NO relee counts tras cada
    deleteUnit); setDamagePrint(8, (s16)u[0x92], (s16)(u16[0x94]+0x28),
    8) @0x5b93a y deleteUnit(0, (s8)u[0]) @0x5b94a; al final
    lider[0x24] -= bdv(sb,8) @0x5b960-6a.
  - Fase 2: n = (s8)(u8)bdv(sb,1); tipo = u16 BLADE_SUMMON_DATA
    [sb*0xa+2] (slot 0x795bc -> 0x100418); por iteracion addNewUnit
    (tipo, 0) @0x5b982 (con setOurUnitType + setMyStat-hook noop),
    resetOurUnitStat(u, (s16)bdv(sb,9)) @0x5b992 (ref de
    tests/rourstat_test.py), dropUnit(fieldMap, cPtO(lider[0x92]),
    cPtO(lider[0x94]), (s8)u[0], 0) @0x5b9c0, setUnitStatus(u, 0)
    @0x5b9c8, createParticleObject((s16)u[0x92], (s16)u[0x94], 1, 0, 0)
    @0x5b9de (retorno ignorado) y stats bdv(sb,k) k=5/3/7/4/6/0 ->
    u32[0x20]=[0x1c], u32[0x40]=[0x38], u8[0x83], u16[0x70], u32[0x18] +
    u32[0x14]=v*v, u16[0x1d8]=[0x1da].
  - Cierre: *0x7d806 = *0x11bbf4 = 0x12c (0x5ba62-6e).

Sub-llamadas reutilizan las referencias validadas de sus propios
goldens: Sim (tests/unitpool_test.py, u65/u-BM5.40), BladeEnv
(tests/blade_test.py), ref_rourstat (tests/rourstat_test.py). setMyStat
y createParticleObject son hooks en ambos lados (el asm los llama; sus
unidades 1:1 viven en mystat_test/particle tests).

Compara contra el CLI C `spawnmyunit`: logs de hooks (DP/ST/PT), COOL,
BUDGET, COUNTS, INDEX, UNITS (hex completo de 0x28 records) y OCC.

Uso: python3 tests/spawnmyunit_test.py   (desde la raiz del repo)
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tests"))

import blade_test  # noqa: E402
import unitpool_test  # noqa: E402
import rourstat_test  # noqa: E402

BIN = os.path.join(ROOT, "port", "build", "paperdoll")

s8 = unitpool_test.s8
s16 = unitpool_test.s16

BT_HEX = "".join("%02x" % b for j in range(6) for b in
                 (0, 0, j, 0, 0x28, 0, 0, 0, 0, 0))


def c_pto(v):
    return s16(rourstat_trunc_div(v, 0x12))


def rourstat_trunc_div(a, b):
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def spawn_my_unit(sim, senv, log):
    sb = s8(senv["select_blade"][0])
    if sb < 0:
        return
    if s16(senv["cool"][0]) > 0:
        return
    srow = senv["summon_tbl"][sb * 10:]
    mid = srow[2] | (srow[3] << 8)
    be = senv["blade"]
    cost = be.blade_data_value(sb, 8)
    count = be.blade_data_value(sb, 1) & 0xFF
    b9 = be.blade_data_value(sb, 9)
    lider = sim.units[sim.unit_index[0]]
    budget = int.from_bytes(lider[0x24:0x28], "little", signed=True)
    if budget < cost:
        return
    n0 = sim.counts[0]
    for k in range(n0 - 1, 0, -1):
        u = sim.units[sim.unit_index[k]]
        px = s16(sim.rd16(u, 0x92))
        py = s16((sim.rd16(u, 0x94) + 0x28) & 0xFFFF)
        log.append("DP 8 %d %d 8" % (px, py))
        sim.delete_unit(0, s8(u[0]))
    budget -= cost
    lider[0x24:0x28] = (budget & 0xFFFFFFFF).to_bytes(4, "little")
    i = 0
    while s8(i) < s8(count):
        u = sim.add_new_unit(s16(mid), 0)
        if u is not None:
            sim.set_our_type(u[0], s16(mid))
            rourstat_test.ref_rourstat(u, s16(b9))
            tx = c_pto(s16(sim.rd16(lider, 0x92)))
            ty = c_pto(s16(sim.rd16(lider, 0x94)))
            sim.drop_unit(tx & 0xFFFFFFFF, ty & 0xFFFFFFFF, u[0], 0)
            sim.set_unit_status(u[0], 0)
            log.append("ST %d 0" % u[0])
            log.append("PT %d %d 1 0 0" % (s16(sim.rd16(u, 0x92)),
                                           s16(sim.rd16(u, 0x94))))
            v5 = be.blade_data_value(sb, 5)
            sim.u32(u, 0x20, v5)
            sim.u32(u, 0x1c, v5)
            v3 = be.blade_data_value(sb, 3)
            sim.u32(u, 0x40, v3)
            sim.u32(u, 0x38, v3)
            u[0x83] = be.blade_data_value(sb, 7) & 0xFF
            v4 = be.blade_data_value(sb, 4)
            sim.u16(u, 0x70, v4 & 0xFFFF)
            v6 = be.blade_data_value(sb, 6)
            sim.u32(u, 0x18, v6)
            sim.u32(u, 0x14, (v6 * v6) & 0xFFFFFFFF)
            v0 = be.blade_data_value(sb, 0)
            sim.u16(u, 0x1d8, v0 & 0xFFFF)
            sim.u16(u, 0x1da, v0 & 0xFFFF)
        i = (i + 1) & 0xFF
    senv["cool_total"][0] = 0x12c
    senv["cool"][0] = 0x12c


def build_state(seed, sb, cool, n_pre, tables):
    sim = unitpool_test.Sim(10, 10, seed, tables["char_data"])
    sim.board = [0xFF] * 0x6000
    sim.board[0x5155] = 10
    sim.board[0x5156] = 10
    for x in range(10):
        for y in range(10):
            sim.board[x * 0x33 + y + 0xd] = 0
    for i in range(0x28):
        sim.units[i][0] = i
    lcg = seed & 0xFFFFFFFF

    def rnd():
        nonlocal lcg
        lcg = (lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return lcg >> 16

    for k in range(n_pre + 1):
        u = sim.units[k]
        u[0xd8] = 1
        sim.u16(u, 0xa6, 0)
        tx = rnd() % 10
        ty = rnd() % 10
        sim.u16(u, 0x92, tx * 0x12 + 9)
        sim.u16(u, 0x94, ty * 0x12 + 9)
        sim.u32(u, 0x24, 100 + rnd() % 2000)
        sim.counts[0] = k + 1
        sim.unit_index[k] = k
    cool_arr = [cool & 0xFFFF]
    cool_total = [0]
    return sim, cool_arr, cool_total


def run_case(name, seed, sb, cool, n_pre, lvl, slot, bonus, rec=b"", c6=b""):
    char_data = unitpool_test.load_char_data()
    sim, cool_arr, cool_total = build_state(seed, sb, cool, n_pre,
                                            {"char_data": char_data})
    be = blade_test.BladeEnv()
    be.blade_tbl[0:len(bytes.fromhex(BT_HEX))] = bytes.fromhex(BT_HEX)
    be.lvl[0:len(lvl)] = lvl
    be.slot[0:len(slot)] = slot
    be.bonus[0:len(bonus)] = bonus
    be.rec[0:len(rec)] = rec
    be.c6[0:len(c6)] = c6
    log = []
    senv = {"select_blade": bytearray([sb & 0xFF]), "cool": cool_arr,
            "cool_total": cool_total,
            "summon_tbl": bytes.fromhex(BT_HEX), "blade": be}
    spawn_my_unit(sim, senv, log)

    args = [BIN, "x", "spawnmyunit", str(seed), str(sb), str(cool),
            str(n_pre),
            "lv=" + lvl.hex(), "sl=" + slot.hex(), "bn=" + bonus.hex(),
            "bt=" + BT_HEX]
    if rec:
        args.append("rt=" + rec.hex())
    if c6:
        args.append("c6=" + c6.hex())
    import subprocess
    p = subprocess.run(args, capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = []
    for line in p.stdout.splitlines():
        if line.startswith(("DP ", "ST ", "PT ", "COOL ", "BUDGET ",
                            "COUNTS ", "INDEX", "UNITS", "OCC ")):
            got.append(line)

    exp = list(log)
    exp.append("COOL %d %d" % (cool_total[0], cool_arr[0]))
    budget = int.from_bytes(sim.units[sim.unit_index[0]][0x24:0x28],
                            "little", signed=True)
    exp.append("BUDGET %d" % budget)
    exp.append("COUNTS %d %d %d" % (sim.counts[0], sim.counts[1],
                                    sim.counts[2]))
    exp.append("INDEX" + "".join(
        " %d" % sim.unit_index.get(i, 0) for i in range(0x50)))
    units_hex = "".join("%02x" % b for u in sim.units for b in u)
    exp.append("UNITS " + units_hex)
    for x in range(10):
        for y in range(10):
            exp.append("OCC %d %d %d" % (x, y,
                                         sim.board[x * 0x33 + y + 0x4728 + 4]))
    if got != exp:
        for i, (g, e) in enumerate(zip(got, exp)):
            if g != e:
                if g.startswith("UNITS"):
                    for j in range(0, len(e), 2):
                        if g[6 + j:8 + j] != e[6 + j:8 + j]:
                            raise AssertionError(
                                "%s: UNITS byte %#x C=%s ref=%s" %
                                (name, j // 2, g[6 + j:8 + j],
                                 e[6 + j:8 + j]))
                raise AssertionError("%s: linea %d\n C  : %s\n ref: %s" %
                                     (name, i, g[:120], e[:120]))
        raise AssertionError("%s: %d lineas C vs %d ref" %
                             (name, len(got), len(exp)))
    return 1


def main():
    checks = 0
    z48 = bytes(48)
    lv1 = bytes([1]) + bytes(15)
    lv11 = bytes([1, 1]) + bytes(14)
    slot_c1 = bytes(5) + bytes([1]) + bytes(42)
    bon_c1 = bytes(5) + bytes([20]) + bytes(42)
    checks += run_case("base", 7, 1, 0, 3, lv11, slot_c1, bon_c1)
    checks += run_case("sin_spawns", 7, 1, 0, 3, lv11, z48, z48)
    checks += run_case("gate_sb_neg", 7, 0xff, 0, 3, lv11, slot_c1, bon_c1)
    checks += run_case("gate_cool", 7, 1, 5, 3, lv11, slot_c1, bon_c1)
    checks += run_case("sin_pre", 9, 1, 0, 0, lv11, slot_c1, bon_c1)
    checks += run_case("ocho_pre", 11, 1, 0, 8, lv11, slot_c1, bon_c1)
    checks += run_case("otro_seed", 0xdead, 1, 0, 5, lv11, slot_c1, bon_c1)
    lv3 = bytes([3]) + bytes(15)
    checks += run_case("lvl3", 13, 0, 0, 4, lv3, slot_c1, bon_c1)
    slot_c5 = bytes(2) + bytes([1]) + bytes(45)
    bon_c5 = bytes(2) + bytes([9]) + bytes(45)
    checks += run_case("blade0", 15, 0, 0, 2, lv11, slot_c5, bon_c5)
    rec = bytearray(0x140 + 0x10)
    rec[0x14E:0x150] = (0x0102).to_bytes(2, "little")
    checks += run_case("rec_tbl", 17, 1, 0, 2, lv11, slot_c1, bon_c1,
                       rec=bytes(rec))
    c6 = bytearray(0x1A * 4)
    c6[4:6] = (0x32).to_bytes(2, "little")
    c6[6:8] = (0x0A).to_bytes(2, "little")
    checks += run_case("c6_tbl", 19, 1, 0, 2, lv11, slot_c1, bon_c1,
                       c6=bytes(c6))
    checks += run_case("count1", 21, 1, 0, 1, lv11, slot_c1,
                       bytes(5) + bytes([1]) + bytes(42))
    print("SPAWNMYUNIT PASS=%d FAIL=0" % checks)


if __name__ == "__main__":
    main()
