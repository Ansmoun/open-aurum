#!/usr/bin/env python3
"""Golden de deleteMultiItemPopupTouch @ELF 0x2c770..0x2c906 (u100).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_delete_multi_touch). Cada caso compara el estado completo (qty +
contadores + rects) contra el binario (CLI 'shop deltouch').

Fuente: desensamblado capstone (214 instrucciones). SIN gate de bkey
(unica diferencia estructural con la key). getTouchEvent bl 0x22e24
@0x2c778 -> r4; readyTouchPress bl 0x22d60 @0x2c792 (record[0x10] != 0
-> EXIT @0x2c796-a). split = *(int*)0x1ec188 (GOT 0x79210 @0x2c780-4 ->
[sp,#0xc]); ybase = *(int*)0x1ec184 (GOT 0x79214 @0x2c786-a ->
[sp,#0x10]). rec = *(0x10ea58) @0x2c79e-a2 (guardado en [sp,#0x14] para
el R5); max = rec ? rec[2] u16 @0x2c7a8 : 0.

6 rects con closePointToRect bl 0x22fac (w/h por stack, INCLUSIVO):
- R1 (split-0x1e, ybase-0x32, 0x3c, 0x3c) @0x2c7ba: q=(s16)qty; q > 999
  (cmp 0x3e7 pool 0x2c91c @0x2c7d0-2) o q+9 >= (s16)max -> strh max;
  si no qty += 0xa (@0x2c7de-e4).
- R2 (split-0x1e, ybase+0xa, 0x3c, 0x28) @0x2c7f8: (s16)qty > 0xa ->
  qty-0xa (@0x2c80e-14); si no strh 1 (@0x2c814-8).
- R3 (split-0x5a, ybase-0x14, 0x3c, 0x3c) @0x2c82c: (s16)qty > 1 ->
  qty-1 (@0x2c876-8); == 1 -> strh max (wrap @0x2c846-8); otro EXIT.
- R4 (split+0x1e, ybase-0x14, 0x3c, 0x3c) @0x2c858 (ret en [sp,#8]
  @0x2c85c): (s16)qty >= (s16)max y == -> strh 1 (@0x2c87e-82); < max
  -> qty+1 (@0x2c874-6); >= y != -> EXIT.
- R5 (split-0x28, ybase+0x36, 0x50, 0x23) @0x2c898 (r6 = subs r6,r0,#0
  @0x2c89c): id = (s16)rec[0] (ldrsh [r3] @0x2c8a6); qty = (s16)*qty
  (ldrsh [r3] @0x2c8b0); sort = (s8)0x10ea51 DIRECTO (ldrsb @0x2c8b6-b8,
  SIN getItemInvenType/getSortIndex); ret = removeItemFromInvenUseIdx
  bl 0x62f88 @0x2c8b8; ret != 0 -> setPopupInfo(res R4, -1, KEY_STR_1911
  @0x75dc4 (0x494f6 + pc 0x2c8ce @0x2c8c2-ca), 0xfff9d7 pool 0x2c928,
  -1, 1) bl 0x2b334 @0x2c8d2 (r0 = [sp,#8] = ret R4 = 0: R4/R5
  disjuntos; SIN sortInventory aqui); SIEMPRE play(0x1b,0) bl 0x58a20
  @0x2c900 (movs r0,#0x1b @0x2c8d6).
- R6 (split+0x5f, ybase-0x5f, 0x28, 0x28) @0x2c8ec: setPopupType(r6 = 0)
  bl 0x29e14 @0x2c8f6 + play(0x1c, r6) @0x2c8fa-0.
- ninguno -> EXIT.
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


ZERO = dict(qty=0, rem=0, rem_id=0, rem_sort=0, spif=0, spif_a=0,
            spif_msg=0, spif_c=0, spif_d=0, spif_e=0, spt=0, spt_t=0,
            play=0, play_id=0, play_f=0)


def in_box(tx, ty, rx, ry, w, h):
    return 1 if (rx <= tx <= rx + w and ry <= ty <= ry + h) else 0


def mirror_deltouch(tx, ty, tst, split, ybase, qty, imax, rec_id, a51,
                    rem_ret):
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
        if not in_box(tx, ty, bx, by, bw, bh):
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
            st["rem"] = 1
            st["rem_id"] = s16(rec_id)
            st["rem_sort"] = s8(a51)
            if rem_ret != 0:
                st["spif"] = 1
                st["spif_a"] = res4
                st["spif_msg"] = 1911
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


def run_cli(tx, ty, tst, split, ybase, qty, imax, rec_id, a51, rem_ret,
            norec=0):
    args = [BIN, ".", "shop", "deltouch",
            "tx=%d" % tx, "ty=%d" % ty, "tst=%d" % tst,
            "split=%d" % split, "ybase=%d" % ybase, "qty=%d" % qty,
            "imax=%d" % imax, "id=%d" % (rec_id & 0xff),
            "idh=%d" % ((rec_id >> 8) & 0xff), "a51=%d" % a51,
            "rem=%d" % rem_ret, "norec=%d" % norec]
    out = subprocess.run(args, capture_output=True, text=True).stdout
    st = {}
    for line in out.splitlines():
        k, v = line.split("=", 1)
        if k == "rects":
            pr = v.split(";")
            st["rects"] = [[int(x) for x in q.split(",")]
                           for q in pr[1:]]
            continue
        parts = [int(x) for x in v.split(",")]
        if k == "qty":
            st["qty"] = parts[0]
        elif k == "rem":
            st["rem"], st["rem_id"], st["rem_sort"] = parts
        elif k == "spif":
            (st["spif"], st["spif_a"], st["spif_msg"], st["spif_c"],
             st["spif_d"], st["spif_e"]) = parts
        elif k == "spt":
            st["spt"], st["spt_t"] = parts
        elif k == "play":
            st["play"], st["play_id"], st["play_f"] = parts
    return st


def main():
    casos = [
        ("ready", 100, 80, 1, 100, 100, 5, 30, 10, 2, 1),
        ("r1", 100, 80, 0, 100, 100, 5, 30, 10, 2, 1),
        ("r1_clamp", 100, 80, 0, 100, 100, 25, 30, 10, 2, 1),
        ("r1_over999", 100, 80, 0, 100, 100, 1000, 2000, 10, 2, 1),
        ("r2", 100, 130, 0, 100, 100, 25, 30, 10, 2, 1),
        ("r2_min", 100, 130, 0, 100, 100, 5, 30, 10, 2, 1),
        ("r3", 40, 100, 0, 100, 100, 7, 40, 10, 2, 1),
        ("r3_wrap", 40, 100, 0, 100, 100, 1, 40, 10, 2, 1),
        ("r3_noop0", 40, 100, 0, 100, 100, 0, 40, 10, 2, 1),
        ("r4", 160, 100, 0, 100, 100, 7, 40, 10, 2, 1),
        ("r4_wrap", 160, 100, 0, 100, 100, 40, 40, 10, 2, 1),
        ("r4_noop", 160, 100, 0, 100, 100, 45, 40, 10, 2, 1),
        ("r5_del", 100, 160, 0, 100, 100, 3, 50, 10, 2, 1),
        ("r5_ret0", 100, 160, 0, 100, 100, 3, 50, 10, 2, 0),
        ("r5_noop0", 100, 160, 0, 100, 100, 0, 50, 10, 2, 1),
        ("r5_norec", 100, 160, 0, 100, 100, 3, 0, 0, 2, 1),
        ("r6", 215, 25, 0, 100, 100, 3, 50, 10, 2, 1),
        ("none", 0, 0, 0, 100, 100, 3, 50, 10, 2, 1),
    ]
    ok = 0
    for c in casos:
        name, tx, ty, tst, split, ybase, qty, imax, rec_id, a51, rem = c
        exp = mirror_deltouch(tx, ty, tst, split, ybase, qty, imax,
                              rec_id, a51, rem)
        norec = 1 if name == "r5_norec" else 0
        got = run_cli(tx, ty, tst, split, ybase, qty, imax, rec_id, a51,
                      rem, norec)
        if got == exp:
            ok += 1
        else:
            print("FALLA %s:\n  exp=%r\n  got=%r" % (name, exp, got))
    print("shop_deltouch_test: %d/%d OK" % (ok, len(casos)))
    return 0 if ok == len(casos) else 1


if __name__ == "__main__":
    sys.exit(main())
