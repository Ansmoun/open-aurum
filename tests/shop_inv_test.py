#!/usr/bin/env python3
"""Golden de drawShopInventory @ELF 0x36304..0x368fa (Ghidra 0x46304).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_inventory_draw). Cada caso compara el log completo de ops GRP
(ops=), el offset del ultimo strcpy (nm=), el desplazamiento del holder
de la lista de ids (idlw=) y los contadores de hooks contra el run del
binario (modo CLI 'shop invdraw').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura: fondo (SetColor 0x2e466c + FillBox(px-0x19,py-0xb,0xeb,0xb4,
0,3)) y 3 variantes segun *(u8*)tab (slot 0x7972c):
  tab==3 -> loop A (records 0x6a: id s16 @+0, color @+0x12, nombre
            @+0x2a; cnt_a/cur_a=shop3);
  tab==4 -> loop B identico (recs_b/cnt_b/cur_b=shop4);
  otro   -> loop C (lista de ids s16; nombre por idlist[cur], subimagen
            por idlist[i]; write-back *idlist_var = *idlist_init por
            celda con i<count).
Celda seleccionada (cur == i): SetScale + DrawImageEX(assets+0x90) +
drawGameUIActiveBox(0x24,0x24); en A/B SetScale recibe r0=i (contador
del bucle), en C recibe 3. Nombre (solo si i < count y flag != 1):
strcpy + len + SetColor(0) + SetAlpha(100) + FillBox(tx-2,y2-0x11,
len+4,0x10,0,1) + getItemStrColor + SetColor(0) + GL_DrawString, con
tx = x2+0xc-(len>>1), ty = y2-0x11. Celda con i < count: en A/B
checkWearItemInven(rec_i,-1)==0 -> SetAlpha(0x50)+SetColor(0xff0000)+
FillBox(x14,y14,0x19,0x18,4,0); luego SetScale(3) + subimagen
(sprtab[(s8)itemdb[id*9+8]], (s8)itemdb[id*9+3]*0x12). Cola comun:
drawGold(0xf0, *gold_y-0x19, *gold_val).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


BG = 3032684  # 0x2e466c


def mirror_inv(px, py, itab, img_sel, img_emp, cnta, cura, cntb, curb,
               cntc, curc, flag, slen, wear, gy, gv, resa, resb, idb,
               spr, idl, idlv0):
    ops = []
    nm = [None]
    idb_map = {i: (row, t) for (i, row, t) in idb}

    def sub_for(idv):
        row, t = idb_map.get(idv, (0, 0))
        s = spr[t] if 0 <= t < len(spr) else 0
        ops.append(f"p{s},{s8(row) * 0x12}")

    def name_block(off, color, x2, y2):
        nm[0] = off
        ops.append(f"l{slen}")
        ops.append("c0")
        ops.append("a100")
        tx = x2 + 0xc - (slen >> 1)
        ty = y2 - 0x11
        ops.append(f"f{tx - 2},{ty},{slen + 4},16,0,1")
        ops.append(f"g{color}")
        ops.append("c0")
        ops.append(f"d{tx},{ty}")

    def recs_loop(recs, cnt, cur):
        count = s8(cnt)
        cursor = s8(cur)
        for i in range(16):
            x2 = px + (i & 3) * 0x32
            y2 = py + (s8(i) >> 2) * 0x28
            x14, y14 = x2 + 0x14, y2 + 0x14
            if cursor == i:
                ops.append(f"s{i}")
                ops.append(f"i{img_sel},{x14},{y14}")
                ops.append(f"b{x14},{y14},36,36")
                if i < count and flag != 1:
                    idv, col = recs[cursor] if cursor < len(recs) \
                        else (0, 0)
                    name_block(cursor * 0x6a + 0x2a, s8(col & 0xFF),
                               x2, y2)
            else:
                ops.append("s3")
                ops.append(f"i{img_emp},{x14},{y14}")
            if i < count:
                idv, _ = recs[i] if i < len(recs) else (0, 0)
                idv = s16(idv)
                ops.append(f"w{wear}")
                if wear == 0:
                    ops.append("a80")
                    ops.append("c16711680")
                    ops.append(f"f{x14},{y14},25,24,4,0")
                ops.append("s3")
                sub_for(idv)

    def list_loop():
        count = s8(cntc)
        cursor = s8(curc)
        arr = idl
        for i in range(16):
            x2 = px + (i & 3) * 0x32
            y2 = py + (s8(i) >> 2) * 0x28
            x14, y14 = x2 + 0x14, y2 + 0x14
            if cursor == i:
                ops.append("s3")
                ops.append(f"i{img_sel},{x14},{y14}")
                ops.append(f"b{x14},{y14},36,36")
                if i < count and flag != 1:
                    idv = arr[cursor] if cursor < len(arr) else 0
                    # el CLI solo escribe +3/+9 de cada record 9B;
                    # itemdb[id*9+1] (color) queda siempre 0.
                    name_block(idv * 0x2d, 0, x2, y2)
            else:
                ops.append("s3")
                ops.append(f"i{img_emp},{x14},{y14}")
            if i < count:
                idv = arr[i] if i < len(arr) else 0
                ops.append("s3")
                sub_for(idv)

    ops.append(f"c{BG}")
    ops.append(f"f{px - 0x19},{py - 0xb},235,180,0,3")
    if itab == 3:
        recs_loop(resa, cnta, cura)
    elif itab == 4:
        recs_loop(resb, cntb, curb)
    else:
        list_loop()
    ops.append(f"y240,{gy - 0x19},{gv}")

    cnt = {"c": 0, "a": 0, "s": 0, "f": 0, "i": 0, "b": 0, "l": 0,
           "g": 0, "d": 0, "w": 0, "p": 0, "y": 0}
    for op in ops:
        cnt[op[0]] += 1
    return {"ops": ";".join(ops), "nm": 0 if nm[0] is None else nm[0],
            "idlw": idlv0 * 2 if (itab in (3, 4) or s8(cntc) == 0)
            else 0,
            "gsc": cnt["c"], "gsa": cnt["a"], "gss": cnt["s"],
            "gfb": cnt["f"], "gdi": cnt["i"], "gab": cnt["b"],
            "gisl": cnt["l"], "gisc": cnt["g"], "gds": cnt["d"],
            "cwi": cnt["w"], "gsi": cnt["p"],
            "dg": (1, gy - 0x19, gv)}


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "invdraw"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, **st):
    exp = mirror_inv(**st)
    cli = []
    for k, v in st.items():
        if isinstance(v, list):
            if v:
                if k in ("resa", "resb"):
                    cli.append(f"{k}=" +
                               ",".join(f"{a}:{b}" for a, b in v))
                elif k == "idb":
                    cli.append(f"{k}=" +
                               ",".join(f"{a}:{b}:{c}" for a, b, c in v))
                else:
                    cli.append(f"{k}=" + ",".join(str(x) for x in v))
        else:
            ck = {"px": "x", "py": "y"}.get(k, k)
            cli.append(f"{ck}={v}")
    got = run_c(cli)

    def eq(what, e, a):
        if e != a:
            FAILS.append(f"{name}: {what} esperado {e} obtenido {a}")

    if exp["ops"] != got.get("ops"):
        eops = exp["ops"].split(";")
        gops = (got.get("ops") or "").split(";")
        for j, (a, b) in enumerate(zip(eops, gops)):
            if a != b:
                eq(f"ops[{j}]", a, b)
                break
        else:
            eq("ops(len)", len(eops), len(gops))
    eq("nm", exp["nm"], int(got.get("nm", "0")))
    eq("idlw", exp["idlw"], int(got.get("idlw", "0")))
    for k in ("gsc", "gsa", "gss", "gfb", "gdi", "gab", "gisl", "gisc",
              "gds", "cwi", "gsi"):
        eq(k, exp[k], int(got[k]))
    eq("dg", exp["dg"],
       tuple(int(x) for x in got["dg"].split(",")))


ZERO = dict(px=0, py=0, itab=3, img_sel=77, img_emp=66, cnta=0, cura=0,
            cntb=0, curb=0, cntc=0, curc=0, flag=0, slen=0, wear=1,
            gy=0, gv=0, resa=[], resb=[], idb=[], spr=[], idl=[], idlv0=0)

RESA = [(10, 3), (11, 5), (12, 200), (13, 1)]
IDB = [(10, 2, 1), (11, 1, 0), (12, 0, 2), (13, 3, 1)]
SPR = [90, 91, 92, 93]

# ---- fondo + loops A/B (tab 3/4) ---------------------------------------
check("a_empty", **{**ZERO, "gy": 300, "gv": 2500})
check("a_sel2", **{**ZERO, "cnta": 4, "cura": 2, "resa": RESA,
                   "slen": 8, "idb": IDB, "spr": SPR,
                   "img_sel": 77, "img_emp": 66, "gy": 300, "gv": 2500})
check("a_sel0_scale0", **{**ZERO, "cnta": 2, "cura": 0, "resa": RESA,
                          "slen": 5, "idb": IDB, "spr": SPR})
check("a_flag1", **{**ZERO, "cnta": 4, "cura": 1, "resa": RESA,
                    "flag": 1, "slen": 8, "idb": IDB, "spr": SPR})
check("a_cur_gt_cnt", **{**ZERO, "cnta": 2, "cura": 5, "resa": RESA,
                         "slen": 8, "idb": IDB, "spr": SPR})
check("a_wear0", **{**ZERO, "cnta": 3, "cura": 1, "resa": RESA,
                    "wear": 0, "slen": 4, "idb": IDB, "spr": SPR})
check("a_full16", **{**ZERO, "cnta": 16, "cura": 15, "resa": RESA,
                     "slen": 3, "idb": IDB, "spr": SPR, "px": 100,
                     "py": 80})
check("b_sel1", **{**ZERO, "itab": 4, "cntb": 3, "curb": 1,
                   "resb": RESA, "slen": 9, "idb": IDB, "spr": SPR})
check("b_vs_a_slots", **{**ZERO, "itab": 4, "cntb": 0, "resa": RESA,
                         "cnta": 4, "curb": 0, "slen": 8, "idb": IDB,
                         "spr": SPR})
check("a_neg_id", **{**ZERO, "cnta": 1, "cura": 0,
                     "resa": [(0xFFFB, 7)], "idb": [(-5, 2, 3)],
                     "spr": SPR, "slen": 2})

# ---- loop C (tab otro) ---------------------------------------------------
check("c_basic", **{**ZERO, "itab": 2, "cntc": 3, "curc": 1,
                    "idl": [5, 6, 7], "idb": IDB, "spr": SPR,
                    "slen": 6, "gv": 999, "gy": 200})
check("c_names_by_cur", **{**ZERO, "itab": 0, "cntc": 2, "curc": 1,
                           "idl": [9, 11], "idb": [(9, 1, 0),
                                                   (11, 2, 1)],
                           "spr": SPR, "slen": 4})
check("c_flag1", **{**ZERO, "itab": 2, "cntc": 2, "curc": 0,
                    "idl": [5, 6], "idb": IDB, "spr": SPR, "flag": 1,
                    "slen": 4})
check("c_empty", **{**ZERO, "itab": 2, "idl": [5], "idlv0": 3})
check("c_cur15", **{**ZERO, "itab": 2, "cntc": 16, "curc": 15,
                    "idl": list(range(16)), "idb": IDB, "spr": SPR,
                    "slen": 7})
check("c_wear_ignored", **{**ZERO, "itab": 2, "cntc": 2, "curc": 0,
                           "idl": [5, 6], "idb": IDB, "spr": SPR,
                           "wear": 0, "slen": 4})
check("c_short_idl", **{**ZERO, "itab": 2, "cntc": 4, "curc": 0,
                        "idl": [5], "idb": IDB, "spr": SPR, "slen": 3})

print(f"shop_inv: {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
