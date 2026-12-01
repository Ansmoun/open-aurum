#!/usr/bin/env python3
"""Golden de drawShop @ELF 0x36928..0x36e96 (Ghidra 0x46928).

Espejo Python INDEPENDIENTE del port port/src/shop.c (shop_draw). Cada
caso compara el log completo de ops GRP (ops=), el namebuf final (buf=,
precio formateado con "%d" @G0x84e30), el offset del write-back
*item_ptr de la venta (ipw=), el retorno de getItemSellPrice (gsp=) y
los contadores de hooks contra el run del binario (modo CLI 'shop
draw').

Fuente: desensamblado capstone (docs/contract_shop.md §8 +
port/src/shop.h). Estructura: dispatch de pagina por tab byte
(**(0x79730); cnt **(0x794ac/0x794b0/0x792e4), recs *(0x7961c/0x79314/
0x792e8), otro -> cnt 0/recs NULL) DUPLICADO antes y despues del
titulo; UI box(0,0,w,h,0,2) + widthbox(4,4,0x41,0,0x11) + titulo
"KEY_STR_37" (drawThickString 0x24,0xe,4, color 0xded7de, font 2->0);
widthbox(split-0x55,6,0x50,0,0x10) y (split+5,6,0x50,0,0x10); etiquetas
"BUY"/"SELL" con colores cruzados segun mode (*(u8*)0x7967c): compra
BUY=0x1d8ff/SELL=0x99b2da + drawShopInventory(0x1e,0x5f), venta
invertido + drawMyInventoryOnMenu; divisor FillBox(split+0xa,0x28,
(w>>1)-0x14,h-0x41,0,2) color 0x313958 y font 1. Precio (font 1):
venta (mode 0): gate page_cnt > (s8)*0x10ea51 -> FillBox(10,h-0x19,
0x66,0xe,0,2) 0x292c4a + "Price" (0xe,h-0x1a,0) 0xa8bbf8 + write-back
**(0x79624) = recs + cur*0x6a + getItemSellPrice() + sprintf("%d") +
SetColor(0xf8d60b) + GL_DrawString(buf,0x6b,h-0x1a,2); compra: marca
0xf8d60b y segun kind (*(u8*)0x79554): 3/4 -> gate cur<cnt, caja
(split-0x7d,0x3a,0x66,0xe,0,2) + "Price" (split-0x79,0x39,0) +
mult=(s8)TAB{1,5,10,1,1}[recs[cur*0x6a+0x12]] si t<=4 (0 si no) +
price = ptbl[(s16)recs[cur*0x6a]] * mult + sprintf + SetColor(0xe09e00)
+ GL_DrawString(buf,split-0x1f,0x39,2); otro -> write-back *idlist_var
= *idlist_init y price = ptbl[(s16)idlist[cur]] sin mult. Item info
(gate *(int*)0x79704 == 1, x = split+0xa): venta -> gate
page_cnt > cur y *(u8*)0x7972c == 1 -> drawItemSimpleInfo2(recs +
cur*0x6a, x, 0x1e); compra kind 3/4 -> gate cnt > cur ->
drawItemSimpleInfo2(recs_a/b + cur*0x6a, x, 0x1e); otro -> gate
cnt_c > cur_c y *(u8*)0x7972c == 2 -> drawItemSimpleInfoUsingItemId(
(s16)idlist[cur], x, 0x1e, 0). Cola: *(int*)(*(0x795d4)) == 0 ->
drawCancelButton().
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


TAB_MULT = [1, 5, 10, 1, 1]


def mirror_ds(tab, mode, kind, sort, itab, w, h, split, cancel, flag,
              cnt1, cnt2, cnt0, cnta, cura, cntb, curb, cntc, curc,
              gisp, idlv0, spr, idl, resa, resb):
    ops = []
    buf = [""]
    ipw = [0]
    gsp = [0]

    def page_pick():
        if tab == 1:
            return s8(cnt1)
        if s8(tab) == 2:
            return s8(cnt2)
        if s8(tab) == 0:
            return s8(cnt0)
        return 0

    page_cnt = page_pick()
    ops.append(f"U0,0,{w},{h},0,2")
    ops.append("W4,4,65,0,17")
    ops.append("c14604254")
    ops.append("n2")
    ops.append("T36,14,4")
    ops.append("n0")
    ops.append(f"W{split - 0x55},6,80,0,16")
    ops.append(f"W{split + 5},6,80,0,16")
    if mode != 0:
        ops.append("c121087")
        ops.append(f"d{split - 0x2d},10")
        ops.append("c10072794")
        ops.append(f"d{split + 0x2d},10")
        ops.append("X30,95")
    else:
        ops.append("c10072794")
        ops.append(f"d{split - 0x2d},10")
        ops.append("c121087")
        ops.append(f"d{split + 0x2d},10")
        ops.append("M")
    ops.append("c3225944")
    ops.append(f"f{split + 0xa},40,{(w >> 1) - 0x14},{h - 0x41},0,2")
    ops.append("n1")

    def price_recs(recs, cnt, cur):
        c = s8(cur)
        n = s8(cnt)
        if c >= n:
            return
        ops.append("c2698314")
        ops.append(f"f{split - 0x7d},58,102,14,0,2")
        ops.append("c11058168")
        ops.append(f"d{split - 0x79},57")
        t = s8(recs[c][1]) if c < len(recs) else 0
        mult = s8(TAB_MULT[t]) if 0 <= t <= 4 else 0
        idv = s16(recs[c][0]) if c < len(recs) else 0
        pv = spr[idv] if 0 <= idv < len(spr) else 0
        buf[0] = str(pv * mult)
        ops.append("c14720512")
        ops.append(f"d{split - 0x1f},57")

    if mode == 0:
        cursor = s8(sort)
        if page_cnt > cursor:
            ops.append("c2698314")
            ops.append(f"f10,{h - 0x19},102,14,0,2")
            ops.append("c11058168")
            ops.append(f"d14,{h - 0x1a}")
            ipw[0] = cursor * 0x6a
            gsp[0] = gisp
            buf[0] = str(gisp)
            ops.append(f"P{gisp}")
            ops.append("c16307723")
            ops.append(f"d107,{h - 0x1a}")
    else:
        ops.append("c16307723")
        k = s8(kind)
        if k == 3:
            price_recs(resa, cnta, cura)
        elif k == 4:
            price_recs(resb, cntb, curb)
        else:
            c = s8(curc)
            n = s8(cntc)
            if c < n:
                ops.append("c2698314")
                ops.append(f"f{split - 0x7d},58,102,14,0,2")
                ops.append("c11058168")
                ops.append(f"d{split - 0x79},57")
                arr = idl
                idv = s16(arr[c]) if c < len(arr) else 0
                pv = spr[idv] if 0 <= idv < len(spr) else 0
                buf[0] = str(pv)
                ops.append("c14720512")
                ops.append(f"d{split - 0x1f},57")

    if flag == 1:
        x = split + 0xa
        if mode == 0:
            cursor = s8(sort)
            if page_cnt > cursor and s8(itab) == 1:
                ops.append(f"2{cursor * 0x6a},{x},30")
        else:
            k = s8(kind)
            if k == 3:
                if s8(cnta) > s8(cura):
                    ops.append(f"2{s8(cura) * 0x6a},{x},30")
            elif k == 4:
                if s8(cntb) > s8(curb):
                    ops.append(f"2{s8(curb) * 0x6a},{x},30")
            else:
                if s8(cntc) > s8(curc) and s8(itab) == 2:
                    idv = s16(idl[s8(curc)]) if s8(curc) < len(idl) \
                        else 0
                    ops.append(f"3{idv},{x},30,0")

    if cancel == 0:
        ops.append("C")

    cnt_ = {}
    for op in ops:
        cnt_[op[0]] = cnt_.get(op[0], 0) + 1
    return {"ops": ";".join(ops), "buf": buf[0], "ipw": ipw[0],
            "gsp": gsp[0],
            "U": cnt_.get("U", 0), "W": cnt_.get("W", 0),
            "n": cnt_.get("n", 0), "T": cnt_.get("T", 0),
            "M": cnt_.get("M", 0), "X": cnt_.get("X", 0),
            "I2": cnt_.get("2", 0), "I3": cnt_.get("3", 0),
            "C": cnt_.get("C", 0), "gsc": cnt_.get("c", 0),
            "gfb": cnt_.get("f", 0), "gds": cnt_.get("d", 0)}


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "draw"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, **st):
    exp = mirror_ds(**st)
    cli = []
    for k, v in st.items():
        if isinstance(v, list):
            if v:
                if k in ("resa", "resb"):
                    cli.append(f"{k}=" +
                               ",".join(f"{a}:{b}" for a, b in v))
                else:
                    cli.append(f"{k}=" + ",".join(str(x) for x in v))
        else:
            cli.append(f"{k}={v}")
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
    eq("buf", exp["buf"], got.get("buf", ""))
    eq("ipw", exp["ipw"], int(got.get("ipw", "0")))
    eq("gsp", exp["gsp"], int(got.get("gsp", "0")))
    for k, kk in (("U", "U"), ("W", "W"), ("n", "n"), ("T", "T"),
                  ("M", "M"), ("X", "X"), ("I2", "I2"), ("I3", "I3"),
                  ("C", "C"), ("gsc", "gsc"), ("gfb", "gfb"),
                  ("gds", "gds")):
        eq(k, exp[k], int(got.get(kk, "0")))
    print(f"S {name}: ops={len(exp['ops'].split(';'))} "
          f"buf={exp['buf']} ipw={exp['ipw']} gsp={exp['gsp']}")


SPR = [100, 200, 300, 700, 1100, 1600, 2200, 3000, 4000, 5200]
IDL = [5, 7, 9, 11, 13]
RESA = [(7, 0), (9, 2), (11, 4), (13, 1)]
RESB = [(8, 1), (10, 5)]

check("S1_compra_tab1_kind3", tab=1, mode=1, kind=3, sort=0, itab=1,
      w=480, h=320, split=240, cancel=0, flag=1, cnt1=3, cnt2=0,
      cnt0=0, cnta=4, cura=1, cntb=0, curb=0, cntc=2, curc=0, gisp=55,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S2_compra_tab2_kind4", tab=2, mode=1, kind=4, sort=0, itab=1,
      w=480, h=320, split=240, cancel=0, flag=1, cnt1=3, cnt2=5,
      cnt0=0, cnta=4, cura=0, cntb=2, curb=1, cntc=2, curc=0, gisp=55,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S3_compra_tab0_otro", tab=0, mode=1, kind=0, sort=0, itab=2,
      w=480, h=320, split=240, cancel=0, flag=1, cnt1=0, cnt2=0,
      cnt0=4, cnta=4, cura=0, cntb=0, curb=0, cntc=3, curc=2, gisp=55,
      idlv0=3, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S4_venta_tab1", tab=1, mode=0, kind=3, sort=2, itab=1, w=480,
      h=320, split=240, cancel=0, flag=1, cnt1=5, cnt2=0, cnt0=0,
      cnta=4, cura=0, cntb=0, curb=0, cntc=2, curc=0, gisp=12345,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S5_compra_sin_precio", tab=1, mode=1, kind=3, sort=0, itab=1,
      w=480, h=320, split=240, cancel=1, flag=1, cnt1=3, cnt2=0,
      cnt0=0, cnta=2, cura=2, cntb=0, curb=0, cntc=2, curc=0, gisp=55,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S6_venta_gate", tab=2, mode=0, kind=3, sort=5, itab=1, w=480,
      h=320, split=240, cancel=0, flag=1, cnt1=0, cnt2=5, cnt0=0,
      cnta=4, cura=0, cntb=0, curb=0, cntc=2, curc=0, gisp=77,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S7_flag0", tab=1, mode=1, kind=3, sort=0, itab=1, w=480, h=320,
      split=240, cancel=0, flag=0, cnt1=3, cnt2=0, cnt0=0, cnta=4,
      cura=1, cntb=0, curb=0, cntc=2, curc=0, gisp=55, idlv0=0,
      spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S8_tab_invalido", tab=7, mode=1, kind=0xff, sort=0, itab=2,
      w=480, h=320, split=240, cancel=0, flag=1, cnt1=9, cnt2=9,
      cnt0=9, cnta=4, cura=0, cntb=0, curb=0, cntc=3, curc=1, gisp=55,
      idlv0=2, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S9_mult_tabla", tab=1, mode=1, kind=3, sort=0, itab=1, w=480,
      h=320, split=240, cancel=0, flag=1, cnt1=3, cnt2=0, cnt0=0,
      cnta=4, cura=2, cntb=0, curb=0, cntc=2, curc=0, gisp=55,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S10_mult_fuera", tab=1, mode=1, kind=3, sort=0, itab=1, w=480,
      h=320, split=240, cancel=0, flag=1, cnt1=3, cnt2=0, cnt0=0,
      cnta=4, cura=3, cntb=0, curb=0, cntc=2, curc=0, gisp=55,
      idlv0=0, spr=SPR, idl=IDL,
      resa=[(7, 0), (9, 2), (11, 5), (13, 1)], resb=RESB)
check("S11_otro_idlv0_reset", tab=1, mode=1, kind=0, sort=0, itab=2,
      w=480, h=320, split=240, cancel=0, flag=1, cnt1=3, cnt2=0,
      cnt0=0, cnta=4, cura=0, cntb=0, curb=0, cntc=3, curc=1, gisp=55,
      idlv0=3, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S12_venta_tab2", tab=2, mode=0, kind=4, sort=1, itab=1, w=480,
      h=320, split=240, cancel=0, flag=1, cnt1=0, cnt2=4, cnt0=0,
      cnta=0, cura=0, cntb=2, curb=1, cntc=2, curc=0, gisp=4321,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S13_venta_cancel", tab=1, mode=0, kind=3, sort=0, itab=1,
      w=480, h=320, split=240, cancel=1, flag=1, cnt1=5, cnt2=0,
      cnt0=0, cnta=0, cura=0, cntb=0, curb=0, cntc=0, curc=0, gisp=99,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S14_dim_impares", tab=0, mode=1, kind=3, sort=0, itab=1, w=481,
      h=321, split=241, cancel=0, flag=1, cnt1=0, cnt2=0, cnt0=2,
      cnta=1, cura=0, cntb=0, curb=0, cntc=0, curc=0, gisp=55,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S15_venta_sort_neg", tab=1, mode=0, kind=3, sort=0xff, itab=1,
      w=480, h=320, split=240, cancel=0, flag=1, cnt1=2, cnt2=0,
      cnt0=0, cnta=0, cura=0, cntb=0, curb=0, cntc=0, curc=0,
      gisp=60500, idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)
check("S16_venta_sin_flag", tab=0, mode=0, kind=3, sort=0, itab=0,
      w=480, h=320, split=240, cancel=0, flag=2, cnt1=0, cnt2=0,
      cnt0=2, cnta=0, cura=0, cntb=0, curb=0, cntc=0, curc=0, gisp=5,
      idlv0=0, spr=SPR, idl=IDL, resa=RESA, resb=RESB)

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print(f"OK drawShop: 16 casos, 0 fallos")
