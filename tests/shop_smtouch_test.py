#!/usr/bin/env python3
"""Golden de sellMultiItemPopupTouch @ELF 0x2be84..0x2c042 (u98).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_sell_multi_touch). Cada caso compara el estado completo (qty,
contadores de la cadena de venta y rects intentados) contra el
binario (CLI 'shop smtouch').

Fuente: desensamblado capstone. GOT base 0x79eb4 (add r5,pc @0x2be92
con 0x4e01e del pool 0x2c044): slots 0x79210 -> 0x1ec188 (split ->
[sp,#0x10], ldr @0x2be94-8), 0x79214 -> 0x1ec184 (ybase ->
[sp,#0x14]), 0x79624 -> 0x10ea58 (item: [0] = rec, rec[2] u16 = max,
ldr @0x2beb0 + ldrh @0x2beb8 -> [sp,#0xc]), 0x7962c -> 0x10ea52 (u16
qty), 0x796cc -> 0x10ea51 (tipo tienda, ldrsb @0x2bff4).

Sin gate de bkey (a diferencia de la Key @0x2bd24): getTouchEvent
bl 0x22e24 @0x2be88 -> readyTouchPress bl 0x22d60 @0x2bea2; != 0 ->
EXIT (b 0x2c040 @0x2beaa). 6 rects con closePointToRect @0x22fac
(w/h por stack, inclusivos con signo):
- R1 @0x2bed2 (split-0x1e, ybase-0x32, 0x3c, 0x3c): mismo ajuste que
  kc==1 de la Key (999/limite max con +9 @0x2beee-6).
- R2 @0x2bf18 (split-0x1e, ybase+0xa, 0x3c, 0x28): qty-10 min 1
  (igual que kc==-2/0x38).
- R3 @0x2bf4c (split-0x5a, ybase-0x14, 0x3c, 0x3c): qty-1 con wrap al
  max (igual que kc==-3/0x34, strh [sp+0xc] @0x2bf6c-72).
- R4 @0x2bf84 (split+0x1e, ybase-0x14, 0x3c, 0x3c): qty+1 con wrap a
  1; ret -> [sp,#8] @0x2bf88.
- R5 @0x2bfc6 (split-0x28, ybase+0x36, 0x50, 0x23): VENDER: cadena
  identica a kc==-5 (getItemSellPrice @0x2bfd0 con rec=[r6] @0x2bfcf;
  n = ldrsh [r4, [sp,#8]] @0x2bfda-dc con r1 = ret de R4 (0 en la
  practica: R4/R5 disjuntos); resetMyMoney(price*n,0) @0x2bfe0;
  removeItemFromInvenUseIdx(id,n,sort) @0x2bff6; ret!=0 ->
  setPopupInfo(retR4,-1,MSG 1915,0xfff9d7,-1,1) bl 0x2b334 @0x2c010
  con r0 = [sp,#8] @0x2c00a; play(0x1b,0) @0x2c018).
- R6 @0x2c02a (split+0x5f, ybase-0x5f, 0x28, 0x28; tx/ty via ldm r4!
  @0x2c01e): setPopupType(0) (r0 = r7 = ret-0 de R5 @0x2c032-4) +
  play(0x1c,0) @0x2c03c.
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


def hit(tx, ty, bx, by, bw, bh):
    return bx <= tx <= bx + bw and by <= ty <= by + bh


ZERO = dict(qty=0, gisp=0, rmm=0, rmm_price=0, rmm_flag=0, rem=0,
            rem_id=0, rem_sort=0, spif=0, spif_a=0, spif_msg=0,
            spif_c=0, spif_d=0, spif_e=0, spt=0, spt_t=0, play=0,
            play_id=0, play_f=0, rects=[])


def mirror_smtouch(tx, ty, tst, split, ybase, qty, imax, rec_id, price,
                   a51, rem_ret):
    st = dict(ZERO)
    st["qty"] = qty & 0xffff
    st["rects"] = []
    if tst != 0:
        return st
    q = s16(qty)
    m = s16(imax)
    zones = [
        (split - 0x1E, ybase - 0x32, 0x3C, 0x3C),
        (split - 0x1E, ybase + 0x0A, 0x3C, 0x28),
        (split - 0x5A, ybase - 0x14, 0x3C, 0x3C),
        (split + 0x1E, ybase - 0x14, 0x3C, 0x3C),
        (split - 0x28, ybase + 0x36, 0x50, 0x23),
        (split + 0x5F, ybase - 0x5F, 0x28, 0x28),
    ]
    res4 = 0
    for zi, (bx, by, bw, bh) in enumerate(zones):
        st["rects"].append([bx, by, bw, bh])
        if not hit(tx, ty, bx, by, bw, bh):
            continue
        if zi == 0:
            if q > 999 or q + 9 >= m:
                st["qty"] = imax & 0xFFFF
            else:
                st["qty"] = u16(qty + 10)
            return st
        if zi == 1:
            st["qty"] = u16(qty - 10) if q > 0xA else 1
            return st
        if zi == 2:
            if q > 1:
                st["qty"] = u16(qty - 1)
            elif q == 1:
                st["qty"] = imax & 0xFFFF
            return st
        if zi == 3:
            res4 = 1
            if q < m:
                st["qty"] = u16(qty + 1)
            elif q == m:
                st["qty"] = 1
            return st
        if zi == 4:
            st["gisp"] = 1
            n = q
            st["rmm"] = 1
            st["rmm_price"] = price * n
            st["rmm_flag"] = 0
            st["rem"] = 1
            st["rem_id"] = s16(rec_id)
            st["rem_sort"] = s8(a51)
            if rem_ret != 0:
                st["spif"] = 1
                st["spif_a"] = res4
                st["spif_msg"] = 1915
                st["spif_c"] = 0x00FFF9D7
                st["spif_d"] = -1
                st["spif_e"] = 1
            st["play"] = 1
            st["play_id"] = 0x1B
            st["play_f"] = 0
            return st
        st["spt"] = 1
        st["spt_t"] = 0
        st["play"] = 1
        st["play_id"] = 0x1C
        st["play_f"] = 0
        return st
    return st


def run_cli(tx, ty, tst, split, ybase, qty, imax, rec_id, price, a51,
            rem_ret):
    args = [BIN, ".", "shop", "smtouch",
            "tx=%d" % tx, "ty=%d" % ty, "tst=%d" % tst,
            "split=%d" % split, "ybase=%d" % ybase, "qty=%d" % qty,
            "imax=%d" % imax, "id=%d" % (rec_id & 0xff),
            "idh=%d" % ((rec_id >> 8) & 0xff), "a51=%d" % a51,
            "price=%d" % price, "rem=%d" % rem_ret]
    out = subprocess.run(args, capture_output=True, text=True).stdout
    st = {}
    for line in out.splitlines():
        k, v = line.split("=", 1)
        if k == "rects":
            parts = v.split(";")
            st["rects"] = [[int(x) for x in p.split(",")]
                           for p in parts[1:]]
            continue
        vals = [int(x) for x in v.split(",")]
        if k == "qty":
            st["qty"] = vals[0]
        elif k == "gisp":
            st["gisp"] = vals[0]
        elif k == "rmm":
            st["rmm"], st["rmm_price"], st["rmm_flag"] = vals
        elif k == "rem":
            st["rem"], st["rem_id"], st["rem_sort"] = vals
        elif k == "spif":
            (st["spif"], st["spif_a"], st["spif_msg"], st["spif_c"],
             st["spif_d"], st["spif_e"]) = vals
        elif k == "spt":
            st["spt"], st["spt_t"] = vals
        elif k == "play":
            st["play"], st["play_id"], st["play_f"] = vals
    return st


def main():
    S, Y = 100, 100
    casos = [
        ("ready", 112, 98, 1, S, Y, 5, 100, 0, 0, 0, 0),
        ("r1_up", 112, 98, 0, S, Y, 5, 100, 0, 0, 0, 0),
        ("r1_clamp", 112, 98, 0, S, Y, 95, 100, 0, 0, 0, 0),
        ("r1_over999", 112, 98, 0, S, Y, 1000, 2000, 0, 0, 0, 0),
        ("r2_down", 112, 130, 0, S, Y, 25, 100, 0, 0, 0, 0),
        ("r2_min", 112, 130, 0, S, Y, 5, 100, 0, 0, 0, 0),
        ("r3_left", 70, 116, 0, S, Y, 7, 40, 0, 0, 0, 0),
        ("r3_wrap", 70, 116, 0, S, Y, 1, 40, 0, 0, 0, 0),
        ("r4_right", 148, 116, 0, S, Y, 7, 40, 0, 0, 0, 0),
        ("r4_wrap", 148, 116, 0, S, Y, 40, 40, 0, 0, 0, 0),
        ("r5_sell", 112, 153, 0, S, Y, 3, 50, 7, 25, 2, 1),
        ("r5_norem", 112, 153, 0, S, Y, 3, 50, 7, 25, 2, 0),
        ("r6_close", 179, 61, 0, S, Y, 5, 100, 0, 0, 0, 0),
        ("miss", 200, 200, 0, S, Y, 5, 100, 0, 0, 0, 0),
    ]
    ok = 0
    for c in casos:
        name = c[0]
        exp = mirror_smtouch(*c[1:])
        got = run_cli(*c[1:])
        if got == exp:
            ok += 1
        else:
            print("FALLA %s:\n  exp=%r\n  got=%r" % (name, exp, got))
    print("shop_smtouch_test: %d/%d OK" % (ok, len(casos)))
    return 0 if ok == len(casos) else 1


if __name__ == "__main__":
    sys.exit(main())
