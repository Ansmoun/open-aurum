#!/usr/bin/env python3
"""Golden de checkCraftCrystal @ELF 0x2834c..0x2838e + getCheckCraftCrystal
@ELF 0x283a0 (Ghidra 0x3834c/0x383a0).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_check_craft_crystal). Cada caso compara chk= (los 0x30 bytes de
*(GOT 0x79514)), el log completo de ops (tokens k en el buffer
compartido con invdraw/alchemy), el contador gitc= y la lectura del
getter (get=) contra el binario (CLI 'shop crystal').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura: 0x30 entradas (stride 0xe) de *(GOT 0x79610); SOLO se lee el
id u16 en +2 de cada bloque (ldrsh @0x3836e, sxth); getItemTotalCount
(bl 0x65018 @0x38372) con inventario FIJO *(GOT 0x79314 = items_120646,
cards) y count (s8)**(GOT 0x794b0) (ldrsb @0x38368, MISMO slot que
ds_cnt_p2 de la unidad 5); sin getItemInvenType ni dinero. check[i] =
have > 2 (cmp r0,#2 bgt con signo @0x38380..84, strb @0x38388) en
*(GOT 0x79514) (u8[0x30]). Getter @0x283a0: check[idx] sin limites
(ldrb [r3,r0] @0x383a6).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

NCR = 0x30


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def mirror_crystal(ids, cnt, have):
    """ids: lista de u16 (id de cada entrada, 0 si falta); cnt: byte
    (s8 del count); have: dict id->retorno scriptado."""
    ids = list(ids) + [0] * (NCR - len(ids))
    have = have or {}
    ops = []
    chk = []
    gitc = 0
    for i in range(NCR):
        rid = s16(ids[i])
        gitc += 1
        hv = have.get(rid, 0)
        ops.append(f"k{s8(cnt)},{rid},{hv}")
        chk.append(1 if hv > 2 else 0)
    return {
        "chk": ",".join(str(v) for v in chk),
        "ops": ";".join(ops),
        "gitc": gitc,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "crystal"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, ids, cnt, get=-1, **kw):
    exp = mirror_crystal(ids, cnt, kw.get("have"))
    cli = ["ids=" + ",".join(str(x) for x in ids), f"cnt={cnt}"]
    if kw.get("have"):
        cli.append("have=" +
                   ",".join(f"{a}:{b}" for a, b in kw["have"].items()))
    if get >= 0:
        cli.append(f"get={get}")
    got = run_c(cli)

    def eq(what, e, a):
        if e != a:
            FAILS.append(f"{name}: {what} esperado {e} obtenido {a}")

    if exp["chk"] != got.get("chk"):
        ec = exp["chk"].split(",")
        gc = (got.get("chk") or "").split(",")
        for j, (a, b) in enumerate(zip(ec, gc)):
            if a != b:
                eq(f"chk[{j}]", a, b)
                break
        else:
            eq("chk(len)", len(ec), len(gc))
    if exp["ops"] != got.get("ops"):
        eops = exp["ops"].split(";")
        gops = (got.get("ops") or "").split(";")
        for j, (a, b) in enumerate(zip(eops, gops)):
            if a != b:
                eq(f"ops[{j}]", a, b)
                break
        else:
            eq("ops(len)", len(eops), len(gops))
    eq("gitc", exp["gitc"], int(got.get("gitc", "0")))
    if get >= 0:
        eq("get", exp["chk"].split(",")[get], got.get("get", ""))
    print(f"S {name}: ops={len(exp['ops'].split(';'))} "
          f"chk0={exp['chk'].split(',')[0]} gitc={exp['gitc']}")


check("S1_tres_exacto", [100, 101, 102], 4,
      have={100: 3, 101: 2, 102: 5}, get=0)
check("S2_todos_cero", [200], 1, have={200: 0})
check("S3_mayoria_ok", [i for i in range(0x30)], 2,
      have={i: i % 5 for i in range(0x30)}, get=0x2F)
check("S4_have_neg", [300], 4, have={300: -1})
check("S5_cnt_s8_neg", [400], 0x80, have={400: 3})
check("S6_id_negativo", [0x8000, 0x7FFF], 4, have={0x8000: 9,
                                                   0x7FFF: 1})
check("S7_sin_have", list(range(10, 18)), 3, get=17)
check("S8_limite", [500, 501], 0xFF, have={500: 2, 501: 3}, get=1)
check("S9_48_entradas", [600 + j for j in range(NCR)], 5,
      have={600 + j: (3 if j % 2 else 0) for j in range(NCR)})
check("S10_cnt_cero", [700], 0, have={700: 3})

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print("OK checkCraftCrystal: 10 casos, 0 fallos")
