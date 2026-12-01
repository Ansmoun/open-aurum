#!/usr/bin/env python3
"""Golden de checkCraftAlchemy @ELF 0x283b0..0x2848e + getCheckCraftAlchemy
@ELF 0x284bc (Ghidra 0x383b0/0x384bc).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_check_craft_alchemy). Cada caso compara chk= (los 0x22 bytes de
crystalCraftCheck *(GOT 0x79614)), el log completo de ops (tokens c/t/k
en el buffer compartido con invdraw/draw), los contadores giit=/gitc=/
gsc= y la lectura del getter (get=) contra el binario (CLI 'shop
alchemy').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura: 0x22 recetas (stride 0xe) de *(GOT 0x79618); por receta, 3
slots de ingrediente (r7 = 0..2, gate u8 signbit+carry(2>=u r7) != 0
@0x38444..58) con pares u16 (id, need): slot0 rec+2/+4, slot1 rec+6/+8,
otro rec+0xa/+0xc; id=(s16)u16. id >= 0 -> getItemInvenType (bl
0x62930; 1 = stuff 0x122e08/cnt *(GOT 0x794a8), 2 = card 0x120646/cnt
*(GOT 0x79310), 0 = main 0x123b4a/cnt *(GOT 0x792e4), otro -> have 0
sin getItemTotalCount), luego getItemTotalCount(inven, (s8)*cntp, id)
(bl 0x65018) y GRP_SetColor(0xff0000) SIEMPRE (bl 0x69228 @0x38424),
ok_slot = (signo(need) + carry(have >=u (s16)need) + (have>>31
aritmetico)) != 0 (@0x38432..38 + cmp r3,#0 @0x38440: un ok=0 CORTA el
bucle interno y los slots restantes no se evaluan). Peso: r4 =
(money>>31 aritmetico) + signo((s8)need_gold[i]) (ldrsb) + carry(money
>=u need_gold[i]) (@0x3846a..70) y chk[i] = (u8)(ok & (-r4))
(@0x38472..7c). Getter: chk[idx] sin limites (ldrb [r3,r0]).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

NREC = 0x22


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def u32(v):
    return v & 0xFFFFFFFF


def mirror_alchemy(rec, gold, money, cnt_stuff=0, cnt_card=0,
                   cnt_main=0, types=None, have=None):
    """rec: lista de recetas, cada una 7 u16 [w0,id0,n0,id1,n1,id2,n2]
    (las que faltan = 0); gold: lista s8 (need_gold); types/have: dict
    id->retorno scriptado de getItemInvenType/getItemTotalCount."""
    rec = list(rec) + [[0] * 7] * (NREC - len(rec))
    gold = list(gold) + [0] * (NREC - len(gold))
    types = types or {}
    have = have or {}
    ops = []
    chk = [0] * NREC
    giit = gitc = gsc = 0

    for i in range(NREC):
        r = rec[i]
        ok = 1
        k = 0
        while ok != 0:
            kk = s8(k & 0xFF)
            sign_k = 1 if kk < 0 else 0
            carry_k = 1 if 2 >= u32(kk) else 0
            if ((sign_k + carry_k) & 0xFF) == 0:
                break                       # gate del slot @0x38444..58
            if k == 0:
                rid, need = r[1], r[2]      # ldrh rec+2/+4
            elif k == 1:
                rid, need = r[3], r[4]      # ldrh rec+6/+8
            else:
                rid, need = r[5], r[6]      # ldrh rec+0xa/+0xc
            rid, need = s16(rid), s16(need)
            ok = 1                          # movs r3,#1 @0x383e0
            if rid >= 0:
                giit += 1
                t = types.get(rid, 0)
                ops.append(f"t{rid},{t}")
                have_v = 0
                if t == 1:
                    cntp, inven = cnt_stuff, 1
                elif t == 2:
                    cntp, inven = cnt_card, 1
                elif t == 0:
                    cntp, inven = cnt_main, 1
                else:
                    cntp, inven = None, 0   # otro: have 0 @0x3841e
                if cntp is not None and inven:
                    gitc += 1
                    hv = have.get(rid, 0)
                    ops.append(f"k{s8(cntp)},{rid},{hv}")
                    have_v = hv
                gsc += 1
                ops.append("c16711680")     # GRP_SetColor(0xff0000)
                have_v = s16(have_v)
                s_need = 1 if need < 0 else 0
                carry = 1 if u32(have_v) >= u32(need) else 0
                h_shift = -1 if have_v < 0 else 0
                ok = 1 if (s_need + carry + h_shift) != 0 else 0
            k += 1
        money_i = money
        needg = s8(gold[i] & 0xFF)
        r4 = ((-1 if money_i < 0 else 0) + (1 if needg < 0 else 0) +
              (1 if u32(money_i) >= u32(needg) else 0))
        chk[i] = (ok & (-r4)) & 0xFF
    return {
        "chk": ",".join(str(v) for v in chk),
        "ops": ";".join(ops),
        "giit": giit,
        "gitc": gitc,
        "gsc": gsc,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "alchemy"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, rec, gold, money, get=-1, **kw):
    exp = mirror_alchemy(rec, gold, money, **kw)
    cli = ["rec=" + ",".join(str(x) for r in rec for x in r),
           "gold=" + ",".join(str(g & 0xFF) for g in gold),
           f"money={money}"]
    for k, c in (("cnt_stuff", "cntstuff"), ("cnt_card", "cntcard"),
                 ("cnt_main", "cntmain")):
        if k in kw:
            cli.append(f"{c}={kw[k]}")
    if "types" in kw and kw["types"]:
        cli.append("types=" +
                   ",".join(f"{a}:{b}" for a, b in kw["types"].items()))
    if "have" in kw and kw["have"]:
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
    eq("giit", exp["giit"], int(got.get("giit", "0")))
    eq("gitc", exp["gitc"], int(got.get("gitc", "0")))
    eq("gsc", exp["gsc"], int(got.get("gsc", "0")))
    if get >= 0:
        eq("get", exp["chk"].split(",")[get],
           got.get("get", ""))
    n = len(exp["ops"].split(";")) if exp["ops"] else 0
    print(f"S {name}: ops={n} chk0={exp['chk'].split(',')[0]} "
          f"giit={exp['giit']} gitc={exp['gitc']}")


REC_OK = [[0, 10, 5, 11, 3, 12, 2]]
T_OK = {10: 1, 11: 1, 12: 2}
H_OK = {10: 7, 11: 9, 12: 4}

check("S1_receta_ok", REC_OK, [50], 100, cnt_stuff=3, cnt_card=2,
      types=T_OK, have=H_OK, get=0)
check("S2_fallo_have", REC_OK, [50], 100, cnt_stuff=3, cnt_card=2,
      types=T_OK, have={10: 2, 11: 9, 12: 4})
check("S3_fallo_money", REC_OK, [50], 3, cnt_stuff=3, cnt_card=2,
      types=T_OK, have=H_OK)
check("S4_id_negativo", [[0, 0x8005, 5, 0, 0, 0, 0]], [50], 100,
      types={0: 0}, have={0: 1})
check("S5_tipo_desconocido", REC_OK, [50], 100,
      types={10: 5, 11: 5, 12: 5}, have=T_OK and {})
check("S6_need_gold_neg", REC_OK, [0xFF], 5, cnt_stuff=3, cnt_card=2,
      types=T_OK, have=H_OK)
check("S7_34_recetas", [[0, 10 + (j % 5), 1, 0, 0, 0, 0]
      for j in range(NREC)], [(j * 3) & 0xFF for j in range(NREC)],
      200, cnt_stuff=9, types={j: 1 for j in range(10, 15)},
      have={j: 2 for j in range(10, 15)}, get=0x21)
check("S8_money_neg_gold0", REC_OK, [0], -5, cnt_stuff=3, cnt_card=2,
      types=T_OK, have=H_OK)
check("S9_money_neg_gold_pos", REC_OK, [10], -5, cnt_stuff=3,
      cnt_card=2, types=T_OK, have=H_OK)
check("S10_money_neg_gold_neg", REC_OK, [0xFF], -5, cnt_stuff=3,
      cnt_card=2, types=T_OK, have=H_OK)
check("S11_corto_circuito", [[0, 10, 5, 11, 3, 12, 2]], [0], 1,
      cnt_stuff=3, types=T_OK, have={10: 0, 11: 9, 12: 4})
check("S12_cnt_s8_neg", REC_OK, [50], 100, cnt_stuff=0x80, cnt_card=2,
      types=T_OK, have=H_OK)
check("S13_card_y_main", [[0, 20, 1, 21, 2, 22, 3]], [0], 10,
      cnt_stuff=4, cnt_card=6, cnt_main=8,
      types={20: 2, 21: 0, 22: 9}, have={20: 3, 21: 5})
check("S14_3slots_neg", [[0, 0xFFFF, 1, 0xFFFE, 2, 0, 0]], [0], 10)
check("S15_need_grande", [[0, 10, 0x7FFF, 0, 0, 0, 0]], [1], 0x7FFF,
      cnt_stuff=1, types={10: 1}, have={10: 0x7FFF})
check("S16_receta_vacia", [], [0], 10)

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print("OK checkCraftAlchemy: 16 casos, 0 fallos")
