#!/usr/bin/env python3
"""Golden de getMeltingResultRate @ELF 0x65bf8..0x65cd5 y
getMeltingResutItemId @ELF 0x65d04..0x65d23 (Ghidra 0x75bf8/0x75d04,
u17). Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_get_melting_result_rate / shop_get_melting_result_item_id).
Cada caso compara rate= e iid= contra el binario (CLI 'shop melrate').

Fuente: desensamblado capstone (comentarios de port/src/shop.c y
shop.h). switch u32 de (id - 0x30a) @0x65c16/c24-6 (tabla uqi inline
@0x65c2c); u4 = (u8)itemdb[id2*9] con id2 = (s16)items[(s8)slot*0x6a]
@0x65c08-12; cola comun @0x65cae: (s16)((s8)db[+2]*2 + (s8)db[+1]*10 +
base), clamp > 100 -> 100. Tablas del ELF: tbl0 @0x77a2e (14),
tbl3 @0x77a3a (17), tbl5 @0x77a4b (17); masks W@0x65cec = 0x67c,
W@0x65cf0 = 0x3803, W@0x65cf8 = 0x1c180, W@0x65cfc = 0x3e7f;
itemid tbl @0x77a60 = 0x2c2..0x2c7, default -1.

Modelo del CLI (el espejo lo replica): slot= indexa items (u8; los
entradas ausentes = 0, y el slot llega como (s8) al igual que en el
asm @0x65c0c-e); db= son bytes planos 9/item (bytes ausentes = 0).
UB evitado: slot >= 0x80 y db rows para id2 >= 6 (OOB no
determinista, igual que en el original).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

TBL0 = [0, 0, 20, 20, 20, 20, 30, 30, 30, 3, 3, 30, 10, 10]
TBL3 = [10, 10, 10, 10, 5, 5, 5, 5, 5, 5, 5, 25, 25, 5, 5, 5, 5]
TBL5 = [5, 15, 15, 15, 5, 5, 5, 5, 5, 5, 5, 15, 15, 5, 5, 5, 5]
IID = [0x2C2, 0x2C3, 0x2C4, 0x2C5, 0x2C6, 0x2C7]


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v > 0x7FFF else v


def mirror_rate(ing, slot, items, db):
    """items: lista de ids u16 (ausentes = 0); db: bytes planos
    9/item (ausentes = 0)."""
    idx = s8(slot)
    id2 = s16(items[idx]) if 0 <= idx < len(items) else 0
    row = [db[id2 * 9 + k] if id2 * 9 + k < len(db) else 0
           for k in range(9)]
    u4 = row[0]
    sel = (ing - 0x30A) & 0xFFFFFFFF
    if sel > 5:
        base = 3
    elif sel == 0:
        base = 3
        if u4 <= 0xD:
            base = TBL0[u4] & 0xFFFF
    elif sel == 1:
        if u4 > 0xD:
            base = 3
        else:
            base = 0x19
            if (1 << u4) & 0x67C:
                pass
            else:
                base = 0xA
                if (1 << u4) & 0x3803:
                    pass
                else:
                    base = 3
    elif sel == 2:
        base = 0xF
    elif sel == 3:
        base = 3
        if u4 <= 0x10:
            base = TBL3[u4] & 0xFFFF
    elif sel == 4:
        if u4 < 0x11:
            base = 0xF
            if (1 << u4) & 0x1C180:
                pass
            else:
                base = 5
                if (1 << u4) & 0x3E7F:
                    pass
                else:
                    base = 3
        else:
            base = 3
    else:
        base = 3
        if u4 <= 0x10:
            base = TBL5[u4] & 0xFFFF
    add = s8(row[1]) * 10 + s8(row[2]) * 2 + base
    add = s16(add)
    if add > 100:
        add = 100
    return add


def mirror_iid(ing):
    idx = (ing - 0x30A) & 0xFFFF
    if idx < 6:
        return s16(IID[idx])
    return -1


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "melrate"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for tok in out.split():
        k, _, v = tok.partition("=")
        if k:
            got[k] = int(v)
    return got


FAILS = []


def check(name, ing, slot=0, items=None, db=None):
    exp = {"rate": mirror_rate(ing, slot, items or [], db or []),
           "iid": mirror_iid(ing)}
    args = [f"id={ing}", f"slot={slot}"]
    if items:
        args.append("items=" + ",".join(str(i & 0xFFFF) for i in items))
    if db:
        args.append("db=" + ",".join(str(b) for b in db))
    got = run_c(args)
    for k, e in exp.items():
        a = got.get(k, -999999)
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: rate={exp['rate']} iid={exp['iid']}")


def rows(*rs):
    """db plano: fila i = rs[i] (9 bytes, pad 0)."""
    out = []
    for r in rs:
        out += list(r) + [0] * (9 - len(r))
    return out


# S1-S2: case 0 (ing 0x30a), tipos 0/13 borde
check("S1_case0_t0", 0x30A, db=rows((0, 1, 3)))
check("S2_case0_t13", 0x30A, db=rows((13, 3, 2)))
# S3-S5: case 0 tipo fuera de tabla (14/15/255) -> base 3
check("S3_case0_t14", 0x30A, db=rows((14, 0, 0)))
check("S4_case0_t255", 0x30A, db=rows((255, 0, 0)))
check("S5_case0_t15", 0x30A, db=rows((15, 0, 0)))
# S6-S9: case 1 (0x30b), masks 0x67c/0x3803
check("S6_case1_m1", 0x30B, db=rows((5, 0, 0)))    # bit5 0x67c -> 0x19
check("S7_case1_m2", 0x30B, db=rows((0, 1, 3)))    # bit0 0x3803 -> 0xa
check("S8_case1_tbl", 0x30B, db=rows((1, 0, 0)))   # base 3
check("S9_case1_hi", 0x30B, db=rows((14, 0, 0)))   # u4 > 0xd -> 3
# S10: case 2 (0x30c) -> 0xf
check("S10_case2", 0x30C, db=rows((0, 0, 0)))
# S11-S12: case 3 (0x30d), tabla y bordes 0x10/0x11
check("S11_case3_t12", 0x30D, db=rows((12, 1, 1)))
check("S12_case3_t16", 0x30D, db=rows((16, 1, 1)))
check("S12b_case3_t17", 0x30D, db=rows((17, 1, 1)))
# S13-S15: case 4 (0x30e), masks 0x1c180/0x3e7f
check("S13_case4_m1", 0x30E, db=rows((8, 0, 0)))   # bit8 0x1c180 -> 0xf
check("S14_case4_m2", 0x30E, db=rows((1, 0, 0)))   # bit1 0x3e7f -> 5
check("S15_case4_tbl", 0x30E, db=rows((0, 0, 0)))  # base 3
check("S15b_case4_hi", 0x30E, db=rows((17, 0, 0)))
# S16-S17: case 5 (0x30f), tabla y borde
check("S16_case5_t16", 0x30F, db=rows((16, 1, 1)))
check("S17_case5_t17", 0x30F, db=rows((17, 1, 1)))
# S18-S19: default (id fuera de 0x30a..0x30f, incl. wrap u16)
check("S18_default_hi", 0x310, db=rows((0, 0, 0)))
check("S19_default_lo", 0x309, db=rows((0, 0, 0)))
check("S19b_default_big", 0x400, db=rows((0, 0, 0)))
# S20: clamp 100
check("S20_clamp", 0x30B, db=rows((5, 9, 9)))
# S21-S22: slot indexa items
check("S21_slot1", 0x30B, slot=1, items=[0, 2],
      db=rows((0, 0, 0), (0, 0, 0), (5, 7, 2)))
check("S22_slot3", 0x30D, slot=3, items=[0, 0, 0, 4],
      db=rows((0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0), (12, 1, 1)))
# S23: sin items= ni db= (buffers en cero -> id2 0, row 0)
check("S23_nodb", 0x30B)
# S24-S26: iid bordes 0x30a/0x30f/fuera/negativo-wrap
check("S24_iid_lo", 0x30A, db=rows((0, 0, 0)))
check("S25_iid_hi", 0x30F, db=rows((0, 0, 0)))
check("S26_iid_out", 0x311, db=rows((0, 0, 0)))
check("S26b_iid_neg", 2 - 0x30A, db=rows((0, 0, 0)))
# S27: db1/db2 negativos (s8) -> (s16) puede ser negativo
check("S27_neg_db", 0x30B, db=rows((1, 0xFF, 0xFF)))

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK getMeltingResultRate/getMeltingResutItemId")
