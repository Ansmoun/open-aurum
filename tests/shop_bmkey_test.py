#!/usr/bin/env python3
"""Golden de buyMultiItemPopupKey @ELF 0x2c068..0x2c2e8 (u99).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_buy_multi_key). Cada caso compara el estado completo (qty, dst
sync c944, cadena de compra) contra el binario (CLI 'shop bmkey').

Fuente: desensamblado capstone (241 instrucciones). GOT base 0x79eb4
(add r4,pc @0x2c070 con 0x4de40 del pool 0x2c2a0): slots 0x79254 ->
0x1066f8 (bkey), 0x79258 -> 0x1066f4 (keycode), 0x79634 -> 0x11c938
(ids: puntero a array s16), 0x79630 -> 0x11c944 (dst sync: *(int*)
0x11c944 = *(int*)0x11c938 @0x2c086-8a, y de nuevo @0x2c1ee-f2 en la
compra), 0x79638 -> 0x10ea4f (shop_id, ldrsb @0x2c08e), 0x79380 ->
0x110aec (money), 0x79640 -> 0xed414 (price table), 0x792e8 ->
0x123b4a (items, slots 0x6a), 0x792e4 -> 0x123b49 (cur size), 0x792f8
-> 0x123b48 (max size), 0x7962c -> 0x10ea52 (qty u16).

Gate *(u8*)bkey == 0 -> EXIT (ldrb @0x2c074; beq @0x2c076-8). Despues
SIEMPRE el helper de cap @0x2c07c..0x2c124: id = ids[(s8)0x10ea4f]
(ldrsh @0x2c092); searchItemFromInven bl 0x6295c @0x2c094 (resultado
descartado); cap = money/price (__divsi3 blx 0x6e9b8 @0x2c0ba) con
tope 1000 (0xfa<<2 @0x2c0be-c4); lim = n*50 - c + 50*((s8)max -
(s8)cur) con getItemTotalNum bl 0x65046 @0x2c0e0 / getItemTotalCount
bl 0x65018 @0x2c0fe; if (cap > lim) cap = lim @0x2c11e-22.

kc = *(int*)keycode (ldr @0x2c126-8). Arbol @0x2c12a..0x2c176:
- kc==-1 / 0x32 (adds r3,#1; beq @0x2c12a-c; cmp #0x32; beq
  @0x2c162-8) -> 0x2c178: qty = (u16)(ldrh + 0xa); strh @0x2c184; si
  (s16)qty > cap -> 0x2c1e4: strh cap. NOTA: entra con -1, NO con 1.
- kc==-2 / 0x38 (adds r3,#2; beq @0x2c14e-50; cmp #0x38; beq
  @0x2c170-6) -> 0x2c192: (s16)qty > 0xa -> qty-0xa; si no strh 1.
- kc==-3 / 0x34 (adds r1,#3; beq @0x2c14a-c; cmp #0x34; beq
  @0x2c156-8) -> 0x2c1ac: (s16)qty > 1 -> qty-1; == 1 -> 0x2c1e4 strh
  cap (wrap al CAP, no al max); otro EXIT.
- kc==-4 / 0x36 (adds r1,#4; beq @0x2c132-4; cmp #0x36; beq
  @0x2c16a-c) -> 0x2c1c6: qty = (u16)(ldrh+1); strh @0x2c1d2; si
  (s16)qty > cap -> strh 1 @0x2c1dc-de; si cap == 0 -> strh cap
  @0x2c1e0-e4.
- kc==-5 / 0x35 (adds r3,#5; beq @0x2c142-4; blt @0x2c16e) ->
  COMPRA 0x2c1e8..0x2c296: re-sync dst @0x2c1ee-f2; id =
  ids[(s8)0x10ea4f] @0x2c1f4-fc; price = ptbl[id] @0x2c206; n =
  (s16)qty @0x2c200; total = price*n @0x2c20a; money < total ->
  setPopupInfo(0,-1,MSG 1917 @0x75db7,0xf03300,-1,1) @0x2c272-84
  (literal 0x49b3b + pc 0x2c27c); ret = checkFullInven bl 0x65074
  @0x2c212; cap == 0 -> qty = cap (strh r5 @0x2c220) +
  setPopupInfo(cap,-1,MSG 195 @0x75d9e,0xf03300,-1,1) @0x2c21a-2e
  (literal 0x49b72 + pc 0x2c22c) + play(0x1b,cap=0) @0x2c232-6; ret
  == 2 -> resetMyMoney(total,1) bl 0x60e54 @0x2c240 +
  putItemToInven(id,(s16)qty,0) bl 0x65178 @0x2c24c +
  setPopupInfo(0,-1,MSG 1916 @0x75daa,0xfff9d7,-1,1) @0x2c250-84
  (0x49b4c + pc 0x2c25e); ret == 3 -> setPopupInfo(0,-1,MSG 195,
  0xf03300,-1,1) @0x2c268-84 (0x49b2c + pc 0x2c272); otro -> solo
  play(0x1b,0) @0x2c288-94.
- kc==0x30 / -0x10 (cmp #0x30; beq @0x2c15c-e; adds r0,#0x10; bne
  @0x2c13a-e) -> setPopupType(0) bl 0x29e14 @0x2c28e + play(0x1c,0)
  @0x2c292-6.
- otro -> EXIT.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v > 0x7fff else v


def u16(v):
    return v & 0xffff


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def total_num(arr, size, id_):
    num = 0
    i = 0
    pad = list(arr) + [(0, 0)] * max(0, size - len(arr))
    while s8(i) < size:
        rid, cnt = pad[i]
        if s16(rid) == s16(id_):
            num = (num + 1) & 0xffff
        i = (i + 1) & 0xff
    return s16(num)


def total_count(arr, size, id_):
    tot = 0
    i = 0
    pad = list(arr) + [(0, 0)] * max(0, size - len(arr))
    while s8(i) < size:
        rid, cnt = pad[i]
        if s16(rid) == s16(id_):
            tot = (tot + (cnt & 0xffff)) & 0xffff
        i = (i + 1) & 0xff
    return s16(tot)


ZERO = dict(qty=0, c944=0, cfi=0, cfi_id=0, cfi_n=0, rmm=0, rmm_price=0,
            rmm_flag=0, pit=0, pit_id=0, pit_n=0, pit_f=0, spif=0,
            spif_a=0, spif_msg=0, spif_c=0, spif_d=0, spif_e=0, spt=0,
            spt_t=0, play=0, play_id=0, play_f=0)


def buy_cap(ids, a4f, money, ptbl, mx, cur, arr):
    if ids is None:
        return 0, 0
    idx = s8(a4f)
    if not 0 <= idx < 0x20:
        return 0, 0
    pad = list(ids) + [0] * (0x20 - len(ids))
    id_ = s16(pad[idx])
    price = ptbl[id_] if ptbl is not None and 0 <= id_ < len(ptbl) else 0
    cap = cdiv(money, price) if price != 0 else 0
    if cap > 1000:
        cap = 1000
    n = total_num(arr, s8(cur), id_)
    c = total_count(arr, s8(cur), id_)
    lim = n * 50 - c + 50 * (s8(mx) - s8(cur))
    if cap > lim:
        cap = lim
    return cap, id_


def purchase(st, ids, a4f, money, ptbl, cap, a, cfi_ret):
    if ids is None:
        id_ = 0
    else:
        idx = s8(a4f)
        pad = list(ids) + [0] * (0x20 - len(ids))
        id_ = s16(pad[idx]) if 0 <= idx < 0x20 else 0
    price = ptbl[id_] if ptbl is not None and 0 <= id_ < len(ptbl) else 0
    n = s16(st["qty"])
    total = price * n
    if money < total:
        st["spif"] = 1
        st["spif_a"] = a
        st["spif_msg"] = 1917
        st["spif_c"] = 0xF03300
        st["spif_d"] = -1
        st["spif_e"] = 1
        st["play"] = 1
        st["play_id"] = 0x1B
        st["play_f"] = 0
        return
    st["cfi"] = 1
    st["cfi_id"] = id_
    st["cfi_n"] = n
    if cap == 0:
        st["qty"] = cap & 0xffff
        st["spif"] = 1
        st["spif_a"] = cap
        st["spif_msg"] = 195
        st["spif_c"] = 0xF03300
        st["spif_d"] = -1
        st["spif_e"] = 1
        st["play"] = 1
        st["play_id"] = 0x1B
        st["play_f"] = cap
        return
    if cfi_ret == 2:
        st["rmm"] = 1
        st["rmm_price"] = total
        st["rmm_flag"] = 1
        st["pit"] = 1
        st["pit_id"] = id_
        st["pit_n"] = n
        st["pit_f"] = a
        st["spif"] = 1
        st["spif_a"] = a
        st["spif_msg"] = 1916
        st["spif_c"] = 0x00FFF9D7
        st["spif_d"] = -1
        st["spif_e"] = 1
        st["play"] = 1
        st["play_id"] = 0x1B
        st["play_f"] = 0
        return
    if cfi_ret == 3:
        st["spif"] = 1
        st["spif_a"] = a
        st["spif_msg"] = 195
        st["spif_c"] = 0xF03300
        st["spif_d"] = -1
        st["spif_e"] = 1
        st["play"] = 1
        st["play_id"] = 0x1B
        st["play_f"] = 0
        return
    st["play"] = 1
    st["play_id"] = 0x1B
    st["play_f"] = 0


def mirror_bmkey(c938, bkey, kc, qty, a4f, ids, money, ptbl, mx, cur,
                 arr, full):
    st = dict(ZERO)
    st["qty"] = qty & 0xffff
    cfi_ret = full
    if bkey == 0:
        return st
    st["c944"] = c938
    cap, _id = buy_cap(ids, a4f, money, ptbl, mx, cur, arr)
    if kc == -1 or kc == 0x32:
        nq = u16(qty + 0xa)
        st["qty"] = nq
        if s16(nq) > cap:
            st["qty"] = cap & 0xffff
        return st
    if kc == -2 or kc == 0x38:
        st["qty"] = u16(qty - 0xa) if s16(qty) > 0xA else 1
        return st
    if kc == -3 or kc == 0x34:
        q = s16(qty)
        if q > 1:
            st["qty"] = u16(qty - 1)
        elif q == 1:
            st["qty"] = cap & 0xffff
        return st
    if kc == -4 or kc == 0x36:
        nq = u16(qty + 1)
        st["qty"] = nq
        if s16(nq) > cap:
            st["qty"] = 1
        if cap == 0:
            st["qty"] = cap & 0xffff
        return st
    if kc == -5 or kc == 0x35:
        purchase(st, ids, a4f, money, ptbl, cap, 0, cfi_ret)
        return st
    if kc == 0x30 or kc == -0x10:
        st["spt"] = 1
        st["spt_t"] = 0
        st["play"] = 1
        st["play_id"] = 0x1C
        st["play_f"] = 0
        return st
    return st


def run_cli(bkey, kc, qty, a4f, ids, money, ptbl, mx, cur, arr, full):
    args = [BIN, ".", "shop", "bmkey",
            "bkey=%d" % bkey, "kc=%d" % kc, "qty=%d" % qty,
            "a4f=%d" % a4f, "money=%d" % money,
            "max=%d" % mx, "cur=%d" % cur, "full=%d" % full]
    if ids is not None:
        args.append("ids=%s" % ",".join(str(x) for x in ids))
    if ptbl is not None:
        args.append("ptbl=%s" % ",".join(str(x) for x in ptbl))
    if arr is not None:
        flat = []
        for rid, cnt in arr:
            flat += [rid, cnt]
        args.append("arr=%s" % ",".join(str(x) for x in flat))
    out = subprocess.run(args, capture_output=True, text=True).stdout
    st = {}
    for line in out.splitlines():
        k, v = line.split("=", 1)
        parts = [int(x) for x in v.split(",")]
        if k == "qty":
            st["qty"] = parts[0]
        elif k == "c938":
            st["c938"] = parts[0]
        elif k == "c944":
            st["c944"] = parts[0]
        elif k == "cfi":
            st["cfi"], st["cfi_id"], st["cfi_n"] = parts
        elif k == "rmm":
            st["rmm"], st["rmm_price"], st["rmm_flag"] = parts
        elif k == "pit":
            st["pit"], st["pit_id"], st["pit_n"], st["pit_f"] = parts
        elif k == "spif":
            (st["spif"], st["spif_a"], st["spif_msg"], st["spif_c"],
             st["spif_d"], st["spif_e"]) = parts
        elif k == "spt":
            st["spt"], st["spt_t"] = parts
        elif k == "play":
            st["play"], st["play_id"], st["play_f"] = parts
    return st


def main():
    IDS = [7, 9]
    PTBL = [0, 0, 0, 0, 0, 0, 0, 10]
    ARR = [(7, 3)]
    casos = [
        ("gate0", 0, -5, 5, 0, "full2"),
        ("up_m1", 1, -1, 5, 0, "full0"),
        ("up_m1_clamp", 1, -1, 95, 0, "full0"),
        ("up32", 1, 0x32, 5, 0, "full0"),
        ("down2", 1, -2, 25, 0, "full0"),
        ("down2_min", 1, -2, 5, 0, "full0"),
        ("down38", 1, 0x38, 25, 0, "full0"),
        ("left3", 1, -3, 7, 0, "full0"),
        ("left3_wrap", 1, -3, 1, 0, "full0"),
        ("left3_noop0", 1, -3, 0, 0, "full0"),
        ("left34", 1, 0x34, 7, 0, "full0"),
        ("right4", 1, -4, 7, 0, "full0"),
        ("right4_wrap", 1, -4, 100, 0, "full0"),
        ("right4_cap0", 1, -4, 7, 0, "money0"),
        ("right36", 1, 0x36, 7, 0, "full0"),
        ("buy", 1, -5, 5, 0, "full2"),
        ("buy_poor", 1, -5, 5, 0, "poor"),
        ("buy_cap0", 1, -5, 0, 0, "money0"),
        ("buy_full3", 1, -5, 5, 0, "full3"),
        ("buy_full0", 1, -5, 5, 0, "full0"),
        ("buy35", 1, 0x35, 5, 0, "full2"),
        ("close30", 1, 0x30, 5, 0, "full0"),
        ("close16", 1, -0x10, 5, 0, "full0"),
        ("noop_kc", 1, 99, 5, 0, "full0"),
        ("noop_kc1", 1, 1, 5, 0, "full0"),
        ("ids_null_up", 1, -1, 5, 0, "noids"),
    ]
    ok = 0
    for c in casos:
        name, bkey, kc, qty, a4f, modo = c
        if modo == "full2":
            money, full = 1000, 2
        elif modo == "full3":
            money, full = 1000, 3
        elif modo == "poor":
            money, full = 30, 2
        elif modo == "money0":
            money, full = 0, 2
        else:
            money, full = 1000, 0
        ids = None if modo == "noids" else IDS
        ptbl = None if modo == "noids" else PTBL
        exp = mirror_bmkey(0, bkey, kc, qty, a4f, ids, money, ptbl,
                           10, 4, ARR, full)
        got = run_cli(bkey, kc, qty, a4f, ids, money, ptbl, 10, 4,
                      ARR, full)
        exp["c938"] = got.get("c938", 0)
        if bkey != 0:
            exp["c944"] = exp["c938"]
        if got == exp:
            ok += 1
        else:
            print("FALLA %s:\n  exp=%r\n  got=%r" % (name, exp, got))
    print("shop_bmkey_test: %d/%d OK" % (ok, len(casos)))
    return 0 if ok == len(casos) else 1


if __name__ == "__main__":
    sys.exit(main())
