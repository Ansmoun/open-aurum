#!/usr/bin/env python3
"""Golden de buyMultiItemPopupTouch @ELF 0x2c2e8..0x2c5e1 (u99).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_buy_multi_touch). Cada caso compara el estado completo (qty,
dst sync c944, cadena de compra y rects intentados) contra el binario
(CLI 'shop bmtouch').

Fuente: desensamblado capstone (227 instrucciones). GOT base 0x79eb4
(add r5,pc @0x2c2f6 con 0x4dbba del pool 0x2c598): slots 0x79210 ->
0x1ec188 (split -> [sp,#0x14], ldr @0x2c2f8-fa), 0x79214 -> 0x1ec184
(ybase -> [sp,#0x18]), 0x79634 -> 0x11c938 (ids s16), 0x79630 ->
0x11c944 (dst sync @0x2c31a-c y @0x2c4ca), 0x79638 -> 0x10ea4f
(shop_id), 0x79380 -> 0x110aec (money), 0x79640 -> 0xed414 (price
table), 0x792e8 -> 0x123b4a (items), 0x792e4 -> 0x123b49 (cur),
0x792f8 -> 0x123b48 (max), 0x7962c -> 0x10ea52 (qty).

SIN gate de bkey: getTouchEvent bl 0x22e24 @0x2c2ec -> r4;
readyTouchPress bl 0x22d60 @0x2c306; != 0 -> EXIT (b 0x2c594
@0x2c30e). Despues el helper de cap @0x2c310..0x2c3bc (identico al de
la Key, incluida la searchItemFromInven bl 0x6295c @0x2c32c
descartada; cap en r6). 6 rects con closePointToRect @0x22fac (w/h
por stack, inclusivos con signo):
- R1 @0x2c3d4 (split-0x1e, ybase-0x32, 0x3c, 0x3c): qty = (u16)(ldrh
  + 0xa); strh @0x2c3e8; si (s16)qty > cap -> 0x2c49c: strh cap.
- R2 @0x2c406 (split-0x1e, ybase+0xa, 0x3c, 0x28): qty-10 / 1; EXTRA
  vs key @0x2c426-2c: si cap == 0 -> strh cap (qty = 0).
- R3 @0x2c442 (split-0x5a, ybase-0x14, 0x3c, 0x3c): qty-1; == 1 ->
  0x2c49c: strh cap.
- R4 @0x2c474 (split+0x1e, ybase-0x14, 0x3c, 0x3c): res4 = ret;
  qty = (u16)(+1); si > cap -> strh 1; si cap == 0 -> strh cap.
- R5 @0x2c4b8 (split-0x28, ybase+0x36, 0x50, 0x23): ret -> [sp,#0xc]
  @0x2c4bc; COMPRA 0x2c4c2..0x2c590 identica a la Key con a/flag =
  r7 = ret R4 = 0 (R4/R5 disjuntos): money < total ->
  setPopupInfo(res4,-1,MSG 1917 @0x75db7,0xf03300,-1,1) [0x4985b + pc
  0x2c55c]; cap==0 -> qty=cap + MSG 195 @0x75d9e [0x49892 + pc
  0x2c50c]; ret==2 -> resetMyMoney(total,1) + putItemToInven(id,qty,
  res4) + MSG 1916 @0x75daa [0x4986c + pc 0x2c53e]; ret==3 -> MSG 195
  [0x4984c + pc 0x2c552]; otro -> solo play(0x1b,0).
- R6 @0x2c57e (split+0x5f, ybase-0x5f, 0x28, 0x28; tx/ty via ldm r4!
  @0x2c572): setPopupType([sp,#0xc]) bl 0x29e14 @0x2c588 +
  play(0x1c,[sp,#0xc]) @0x2c58c-90 (0 en la practica: R5/R6
  disjuntos).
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


def hit(tx, ty, bx, by, bw, bh):
    return bx <= tx <= bx + bw and by <= ty <= by + bh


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
            spt_t=0, play=0, play_id=0, play_f=0, rects=[])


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


def mirror_bmtouch(c938, tx, ty, tst, split, ybase, qty, a4f, ids, money,
                   ptbl, mx, cur, arr, full):
    st = dict(ZERO)
    st["qty"] = qty & 0xffff
    st["rects"] = []
    cfi_ret = full
    if tst != 0:
        return st
    st["c944"] = c938
    cap, _id = buy_cap(ids, a4f, money, ptbl, mx, cur, arr)
    zones = [
        (split - 0x1E, ybase - 0x32, 0x3C, 0x3C),
        (split - 0x1E, ybase + 0x0A, 0x3C, 0x28),
        (split - 0x5A, ybase - 0x14, 0x3C, 0x3C),
        (split + 0x1E, ybase - 0x14, 0x3C, 0x3C),
        (split - 0x28, ybase + 0x36, 0x50, 0x23),
        (split + 0x5F, ybase - 0x5F, 0x28, 0x28),
    ]
    res4 = 0
    res5 = 0
    for zi, (bx, by, bw, bh) in enumerate(zones):
        st["rects"].append([bx, by, bw, bh])
        if not hit(tx, ty, bx, by, bw, bh):
            continue
        if zi == 0:
            nq = u16(qty + 0xa)
            st["qty"] = nq
            if s16(nq) > cap:
                st["qty"] = cap & 0xffff
            return st
        if zi == 1:
            q = s16(qty)
            st["qty"] = u16(qty - 0xa) if q > 0xA else 1
            if cap == 0:
                st["qty"] = cap & 0xffff
            return st
        if zi == 2:
            q = s16(qty)
            if q > 1:
                st["qty"] = u16(qty - 1)
            elif q == 1:
                st["qty"] = cap & 0xffff
            return st
        if zi == 3:
            res4 = 1
            nq = u16(qty + 1)
            st["qty"] = nq
            if s16(nq) > cap:
                st["qty"] = 1
            if cap == 0:
                st["qty"] = cap & 0xffff
            return st
        if zi == 4:
            res5 = 1
            purchase(st, ids, a4f, money, ptbl, cap, res4, cfi_ret)
            return st
        st["spt"] = 1
        st["spt_t"] = res5
        st["play"] = 1
        st["play_id"] = 0x1C
        st["play_f"] = res5
        return st
    return st


def run_cli(tx, ty, tst, split, ybase, qty, a4f, ids, money, ptbl, mx,
            cur, arr, full):
    args = [BIN, ".", "shop", "bmtouch",
            "tx=%d" % tx, "ty=%d" % ty, "tst=%d" % tst,
            "split=%d" % split, "ybase=%d" % ybase, "qty=%d" % qty,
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
        if k == "rects":
            recs = v.split(";")
            st["rects"] = [[int(x) for x in r.split(",")]
                           for r in recs[1:]] if int(recs[0]) else []
            continue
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
    SPLIT = 100
    YBASE = 100
    casos = [
        ("ready", 1, 2, 1, 5, "full0"),
        ("nogate", 100, 80, 0, 5, "full0"),
        ("r1", 100, 80, 0, 5, "full0"),
        ("r1_clamp", 100, 80, 0, 95, "full0"),
        ("r2", 100, 130, 0, 25, "full0"),
        ("r2_min", 100, 130, 0, 5, "full0"),
        ("r2_cap0", 100, 130, 0, 5, "money0"),
        ("r3", 70, 116, 0, 7, "full0"),
        ("r3_wrap", 70, 116, 0, 1, "full0"),
        ("r4", 148, 116, 0, 7, "full0"),
        ("r4_over", 148, 116, 0, 100, "full0"),
        ("r4_cap0", 148, 116, 0, 7, "money0"),
        ("r5_buy", 112, 153, 0, 5, "full2"),
        ("r5_poor", 112, 153, 0, 5, "poor"),
        ("r6", 179, 61, 0, 5, "full0"),
    ]
    ok = 0
    for c in casos:
        name, tx, ty, tst, qty, modo = c
        if modo == "full2":
            money, full = 1000, 2
        elif modo == "poor":
            money, full = 30, 2
        elif modo == "money0":
            money, full = 0, 2
        else:
            money, full = 1000, 0
        exp = mirror_bmtouch(0, tx, ty, tst, SPLIT, YBASE, qty, 0, IDS,
                             money, PTBL, 10, 4, ARR, full)
        got = run_cli(tx, ty, tst, SPLIT, YBASE, qty, 0, IDS, money,
                      PTBL, 10, 4, ARR, full)
        exp["c938"] = got.get("c938", 0)
        if tst == 0:
            exp["c944"] = exp["c938"]
        if got == exp:
            ok += 1
        else:
            print("FALLA %s:\n  exp=%r\n  got=%r" % (name, exp, got))
    print("shop_bmtouch_test: %d/%d OK" % (ok, len(casos)))
    return 0 if ok == len(casos) else 1


if __name__ == "__main__":
    sys.exit(main())
