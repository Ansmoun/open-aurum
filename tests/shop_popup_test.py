#!/usr/bin/env python3
"""Golden de handleShopPopup @ELF 0x37b5c..0x37d1a (Ghidra 0x47b5c).

Espejo Python INDEPENDIENTE del port port/src/shop.c (shop_popup). Cada
caso compara los hooks registrados y setPopupInfo contra el run del
binario (modo CLI 'shop popup').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Convenciones clave:
  - param 0 -> shopTouch()+shopKey() (estado cero del CLI: sin efecto
    observable); 4 -> questionPopup: key==0 o *(u8*)0x10ede0 != 0 ->
    return; 0xe/0xf -> popups multi; otro -> drawBasePopup.
  - VENTA (flag 0x7967c == 0): gisp(price) -> rmm(price,0) ->
    rem((s16)[rec],1,(s8)*0x10ea51); ret==0 -> gisp+rmm(price,1)
    (rollback) SIN spif; ret!=0 -> spif(0,-1,MSG 1915,0xfff9d7,-1,1).
  - COMPRA (flag != 0): rec==NULL -> return; kind 3/4: mult = TAB[t]
    (t = rec[0x12], tabla 1,5,0xa,1,1, t>4 -> 0), id = (s16)[rec],
    price = pt[id]*mult; otro: id = (s16)src[(s8)*0x10ea51] (u16) y
    *(int*)dst = src; full = checkFullInven(id,1) en ambos.
    money < price -> spif(0,-1,1917,0xf03300,-1,1); full==2 -> rmm(price,1)
    + (kind3: mist((s8)*shop3), move real u106 -> rsi si tiene exito;
+  mvfail=1 lo fuerza a fallar) / (kind4: idem shop4) /
    (otro: pit(id,1,0)) + spif(0,-1,1916,0xfff9d7,-1,1); full==3 ->
    spif(0,-1,0,0xf03300,-1,1).
  - u107 PASO B: checkFullInven es la funcion REAL @0x65074 (hook
    eliminado del op popup). Con el estado del CLI (inven_main vacio,
    max 112) el check devuelve 2 para los items usados (700 y 0:
    b5=1, cat 0, used+count <= cap); cffail=1 llena inven_main
    (cur=max) y fuerza 3. El valor 1 NO SE PRODUCE: la rama b5==0
    devuelve 2/3 y la rama b5!=0 devuelve 3/2 (binario gana: caso
    buy_full1 eliminado).
  - El espejo NO compara dste (direccion del array src en el CLI C, no
    determinable en Python) ni rec==NULL en venta (el CLI siempre pasa
    un record; cubierto con norec=1 en compra).
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v >= 0x8000 else v


TAB = [1, 5, 0x0A, 1, 1]
SPIF_OK = 0xFFF9D7
SPIF_NO = 0xF03300


def mirror_popup(fn, qpk, price, remret, mvfail, cffail, ede0, flg, kind,
                 sort, money, rec_id, rec_t, id3, id4, pt, srcv, norec):
    o = dict(dqp=0, qpt=0, qpk=0, dbp=0, dbmp=0, bmt=0, bmk=0, dsmp=0,
             smt=0, smk=0, gisp=0, rmm=(0, 0, 0), rem=(0, 0, 0),
             cfi=(0, 0), pit=(0, 0), mist=(0, 0), rsi=(0, 0),
             spif=(0, 0, 0, 0, 0, 0))
    o["_br"] = ("shop" if fn == 0 else "question" if fn == 4 else
                "buymulti" if fn == 0xE else "sellmulti" if fn == 0xF
                else "base")
    if fn == 0:
        return o
    if fn == 0xE:
        o["dbmp"] = o["bmt"] = o["bmk"] = 1
        return o
    if fn == 0xF:
        o["dsmp"] = o["smt"] = o["smk"] = 1
        # u103: drawSellMultiItemPopup real (bl 0x285dc @0x37b94) llama
        # getItemSellPrice bl 0x63b4c @0x287dc -> gisp=1.
        o["gisp"] = 1
        return o
    if fn != 4:
        o["dbp"] = 1
        return o
    o["dqp"] = o["qpt"] = o["qpk"] = 1
    if qpk == 0:
        return o
    if ede0 != 0:
        return o
    if flg != 0:
        if norec:
            return o
        issel = ((kind - 3) & 0xFFFFFFFF) <= 1
        if issel:
            t = rec_t
            mult = TAB[t] if t <= 4 else 0
            idx = s16(rec_id)
            base = pt[idx] if 0 <= idx < len(pt) else 0
            price_v = base * mult
        else:
            arr = srcv[sort] if 0 <= sort < len(srcv) else 0
            idx = s16(arr)
            price_v = pt[idx] if 0 <= idx < len(pt) else 0
        o["cfi"] = (1, idx & 0xFFFF)
        # u107 PASO B: checkFullInven REAL @0x65074. Estado CLI:
        # inven_main vacio (used=0, cap=112) o lleno por cffail
        # (used=112); items 700/0 con b5=1, cat 0 -> rama b5!=0.
        full = 3 if cffail else 2
        if money < price_v:
            o["spif"] = (1, 0, 1917, SPIF_NO, -1, 1)
            return o
        if full == 2:
            o["rmm"] = (1, price_v, 1)
            if kind == 3:
                id2 = s8(id3)
            elif kind == 4:
                id2 = s8(id4)
            else:
                o["pit"] = (1, idx & 0xFFFF)
                o["spif"] = (1, 0, 1916, SPIF_OK, -1, 1)
                return o
            o["mist"] = (1, id2)
            # u106: moveItemShopToInven REAL (bl 0x654dc @0x37c7c; hook
            # eliminado). Con el estado del CLI (tab records = item 700,
            # inven vacio) el move tiene exito; mvfail=1 ocupa todos los
            # slots de inven_main con id 1 >= 0 SIN tocar cur (u107) y
            # searchEmptyIdx @0x627ae devuelve -1 -> move falla y el rsi
            # no se dispara.
            if mvfail == 0:
                o["rsi"] = (1, id2)
            o["spif"] = (1, 0, 1916, SPIF_OK, -1, 1)
            return o
        if full == 3:
            o["spif"] = (1, 0, 0, SPIF_NO, -1, 1)
            return o
        return o
    o["gisp"] = 1
    o["rmm"] = (1, price, 0)
    idx = s16(rec_id)
    o["rem"] = (1, idx, s8(sort))
    if remret == 0:
        o["gisp"] = 2
        o["rmm"] = (2, price, 1)
        return o
    o["spif"] = (1, 0, 1915, SPIF_OK, -1, 1)
    return o


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "popup"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, **st):
    exp = mirror_popup(**st)
    cli = []
    for k, v in st.items():
        if isinstance(v, list):
            if v:
                cli.append(f"{k}=" + ",".join(str(x) for x in v))
        elif v:
            cli.append(f"{k}={v}")
    got = run_c(cli)

    def eq(what, e, a):
        if e != a:
            FAILS.append(f"{name}: {what} esperado {e} obtenido {a}")

    eq("br", exp["_br"], got.get("br"))
    for k in ("dqp", "qpt", "qpk", "dbp", "dbmp", "bmt", "bmk", "dsmp",
              "smt", "smk", "gisp"):
        eq(k, exp[k], int(got[k]))
    for k in ("rmm", "rem", "cfi", "pit", "mist", "rsi", "spif"):
        eq(k, exp[k], tuple(int(x) for x in got[k].split(",")))


ZERO = dict(fn=4, qpk=0, price=0, remret=0, mvfail=0, cffail=0, ede0=0,
            flg=0, kind=0, sort=0, money=0, rec_id=0, rec_t=0, id3=0,
            id4=0, pt=[], srcv=[], norec=0)

# ---- dispatcher ------------------------------------------------------
check("fn0_shop", **{**ZERO, "fn": 0})
check("fn4_qpk0", **{**ZERO, "fn": 4, "qpk": 0})
check("fn4_ede0", **{**ZERO, "fn": 4, "qpk": 1, "ede0": 1})
check("fn7_base", **{**ZERO, "fn": 7})
check("fn_e_buymulti", **{**ZERO, "fn": 0xE})
check("fn_f_sellmulti", **{**ZERO, "fn": 0xF})

# ---- venta -----------------------------------------------------------
check("sell_ok", **{**ZERO, "qpk": 1, "flg": 0, "price": 55, "remret": 1,
                    "rec_id": 7})
check("sell_rollback", **{**ZERO, "qpk": 1, "flg": 0, "price": 55,
                          "remret": 0, "rec_id": 7})
check("sell_sort", **{**ZERO, "qpk": 1, "flg": 0, "price": 9, "remret": 1,
                      "rec_id": 3, "sort": 200})
check("sell_norec", **{**ZERO, "qpk": 1, "flg": 0, "price": 4, "remret": 1,
                       "norec": 1})

# ---- compra kind 3/4 ---------------------------------------------------
PT3 = [100, 250, 300, 0, 0, 0, 0, 70]
check("buy_k3_ok", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3, "rec_id": 1,
                      "rec_t": 1, "pt": PT3, "money": 10000,
                      "id3": 15})
check("buy_k3_mvfail", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3,
                          "rec_id": 1, "rec_t": 1, "pt": PT3,
                          "money": 10000, "id3": 15,
                          "mvfail": 1})
check("buy_k4", **{**ZERO, "qpk": 1, "flg": 1, "kind": 4, "rec_id": 2,
                   "rec_t": 2, "pt": PT3, "money": 10000,
                   "id4": 22})
check("buy_k3_t0", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3, "rec_id": 0,
                      "rec_t": 0, "pt": PT3, "money": 10000,
                      "id3": 8, "mvfail": 1})
check("buy_k3_t3", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3, "rec_id": 0,
                      "rec_t": 3, "pt": PT3, "money": 10000,
                      "id3": 8, "mvfail": 1})
check("buy_k3_t5_mult0", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3,
                            "rec_id": 2, "rec_t": 5, "pt": PT3,
                            "money": 10000, "id3": 8,
                            "mvfail": 1})
check("buy_nomoney", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3,
                        "rec_id": 1, "rec_t": 1, "pt": PT3, "money": 499,
                        "id3": 8})
check("buy_full3", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3, "rec_id": 1,
                      "rec_t": 1, "pt": PT3, "money": 10000, "cffail": 1,
                      "id3": 8})
# u107: caso buy_full1 (full=1) ELIMINADO: checkFullInven @0x65074 solo
# produce 2 o 3 (rama b5==0: used!=cap -> 2, si no libre<count -> 3/2;
# rama b5!=0: used+count>cap -> 3, si no 2). El 1 era un artefacto del
# hook inyectable, no un camino del binario.
check("buy_norec", **{**ZERO, "qpk": 1, "flg": 1, "kind": 3, "norec": 1})

# ---- compra kind otro (inventario) ---------------------------------------
check("buy_inv_ok", **{**ZERO, "qpk": 1, "flg": 1, "kind": 0, "sort": 2,
                       "srcv": [11, 12, 2], "pt": PT3,
                       "money": 10000})
check("buy_inv_nomoney", **{**ZERO, "qpk": 1, "flg": 1, "kind": 9,
                            "sort": 1, "srcv": [11, 1], "pt": PT3,
                            "money": 0})
check("buy_inv_full3", **{**ZERO, "qpk": 1, "flg": 1, "kind": 0,
                          "sort": 0, "srcv": [0], "pt": PT3,
                          "money": 10000, "cffail": 1})

print(f"shop_popup: {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
