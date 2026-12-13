#!/usr/bin/env python3
"""Golden de deleteMultiItemPopupKey @ELF 0x2c5e0..0x2c770 (u100).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_delete_multi_key). Cada caso compara el estado completo contra el
binario (CLI 'shop delkey').

Fuente: desensamblado capstone (171 instrucciones, /tmp/dis_del.txt).
GOT base 0x79eb4 (ldr r4,[pc,#0x2d0] @0x2c5e6 con 0x4d8ca del pool
0x2c744; add r4,pc @0x2c5ea): slots 0x79254 -> 0x1066f8 (bkey, IDENTICO
a buy/sell), 0x79258 -> 0x1066f4 (keycode), 0x79624 -> 0x10ea58 (item:
[0] = rec, rec[2] u16 = max), 0x7962c -> 0x10ea52 (u16 qty), 0x796cc ->
0x10ea51 (tipo tienda, s8), 0x796ec -> 0x10ea50 (byte sort si cat != 0),
0x7934c -> 0x10673c (flag sortInventory). SIN cap de dinero: el tope es
rec[2] (max del item).

Gate *(u8*)bkey == 0 -> EXIT (ldrb @0x2c5ee; beq @0x2c5f0). kc =
*(int*)keycode (ldr @0x2c604-8). Arbol de ramas @0x2c604..0x2c652:
- kc==-1 / 0x32 (adds r0,r3,#1 beq @0x2c606-8; cmp #0x32 beq @0x2c63e-42)
  -> 0x2c652: q=(s16)ldrh qty @0x2c65c-64; q > 999 (cmp 0x3e7 pool
  0x2c758, bgt @0x2c666-8) -> strh max; q+9 >= (s16)max (adds #9
  @0x2c66a; (s16)max @0x2c668-c; bge @0x2c670-2) -> strh max; si no
  qty += 0xa (adds r4,#0xa; strh @0x2c672-4).
- kc==-2 / 0x38 (adds r3,#2 beq @0x2c628-2c; cmp #0x38 beq @0x2c64a-54)
  -> 0x2c67a: (s16)qty > 0xa -> qty -= 0xa (subs; strh @0x2c686-8); si
  no strh 1 (movs @0x2c68c-e).
- kc==-3 / 0x34 (adds r0,r3,#3 beq @0x2c624-6; cmp #0x34 beq @0x2c630-2)
  -> 0x2c692: (s16)qty > 1 -> qty-1 (subs r0,#1 @0x2c69c; strh
  @0x2c6bc); == 1 -> strh max (wrap @0x2c6a4); otro EXIT.
- kc==-4 / 0x36 (adds r0,r3,#4 beq @0x2c60c-e; cmp #0x36 beq @0x2c644-6)
  -> 0x2c6a8: (s16)qty >= (s16)max y == -> strh 1 (@0x2c6c8-ca); < max
  -> qty+1 (adds r0,#1 @0x2c6ba; strh @0x2c6bc); >= y != -> EXIT.
- kc==-5 / 0x35 (adds r3,#5 beq @0x2c61c-20 -> 0x2c6ca; blt @0x2c648):
  id = (s16)rec[0] (ldrsh [r1,r2] @0x2c6ce); qty = (s16)(u16)qty (ldrh
  r6 @0x2c6d4 + lsls/asrs r1 @0x2c6fa-fe); cat = getItemInvenType
  bl 0x62930 @0x2c6d6; cat == 0 -> sort = (s8)getSortIndex bl 0x630d4
  @0x2c6e6 ((s8)0x10ea51 ldrsb @0x2c6e4; (u8)ret lsls/lsrs
  @0x2c6ee-f2 + (s8) lsls/asrs @0x2c6fa-fc); cat != 0 -> sort =
  (s8)*(u8*)0x10ea50 (ldrb @0x2c6f6-8 + (s8) lsls/asrs @0x2c6fa-fc);
  ret = removeItemFromInvenUseIdx bl 0x62f88 @0x2c700; ret != 0 ->
  *(u8*)0x10673c != 0 -> sortInventory(0) bl 0x629d8 @0x2c714;
  setPopupInfo(0,-1,KEY_STR_1911 @0x75dc4 (0x4969e + pc 0x2c726
  @0x2c722-6), 0xfff9d7 pool 0x2c76c, -1, 1) bl 0x2b334 @0x2c72a;
  SIEMPRE play(0x1b,0) bl 0x58a20 @0x2c73c (movs r0,#0x1b @0x2c72e).
- kc==0x30 / -0x10 (cmp #0x30 beq @0x2c636-3a; adds r2,#0x10 bne EXIT
  @0x2c616-1a): setPopupType(0) bl 0x29e14 @0x2c734 + play(0x1c,0)
  @0x2c740.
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


# getItemInvenType @0x62930 real del port (inventory.c): espejo local
# para los ids usados en los casos (ITEM_DATA[id*9], tabla
# INVEN_CAT_TAB @0x779e8 = {2,0,0,0,0,0,0,0,0,0,1} indexada por
# (u8)(tipo - 0x12)).
ITEM_TYPE_OF = {713: 0x1c, 644: 0x12}
INVEN_CAT_TAB = [2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]


def mirror_item_inven_type(rec_id):
    t = ITEM_TYPE_OF.get(rec_id, 0)
    d = (t - 0x12) & 0xff
    return INVEN_CAT_TAB[d] if d <= 0xa else 0


ZERO = dict(qty=0, git=0, gsort=0, gsort_a=0, gsort_ret=0, sinv=0,
            sinv_a=0, rem=0, rem_id=0, rem_sort=0, spif=0, spif_a=0,
            spif_msg=0, spif_c=0, spif_d=0, spif_e=0, spt=0, spt_t=0,
            play=0, play_id=0, play_f=0)


def mirror_delkey(bkey, kc, qty, imax, rec_id, a51, a50, sinv, gsi_ret,
                  rem_ret):
    st = dict(ZERO)
    st["qty"] = qty & 0xffff
    st["git"] = mirror_item_inven_type(rec_id)
    if bkey == 0:
        return st
    q = s16(qty)
    m = s16(imax)
    if kc == -1 or kc == 0x32:
        if q > 999 or q + 9 >= m:
            st["qty"] = imax & 0xffff
        else:
            st["qty"] = u16(qty + 10)
        return st
    if kc == -2 or kc == 0x38:
        st["qty"] = u16(qty - 10) if q > 0xA else 1
        return st
    if kc == -3 or kc == 0x34:
        if q > 1:
            st["qty"] = u16(qty - 1)
        elif q == 1:
            st["qty"] = imax & 0xffff
        return st
    if kc == -4 or kc == 0x36:
        if q >= m:
            if q == m:
                st["qty"] = 1
        else:
            st["qty"] = u16(qty + 1)
        return st
    if kc == -5 or kc == 0x35:
        cat = mirror_item_inven_type(rec_id)
        if cat == 0:
            st["gsort"] = 1
            st["gsort_a"] = s8(a51)
            st["gsort_ret"] = gsi_ret
            sort = s8(gsi_ret)
        else:
            sort = s8(a50)
        st["rem"] = 1
        st["rem_id"] = s16(rec_id)
        st["rem_sort"] = sort
        if rem_ret != 0:
            if sinv != 0:
                st["sinv"] = 1
                st["sinv_a"] = 0
            st["spif"] = 1
            st["spif_a"] = 0
            st["spif_msg"] = 1911
            st["spif_c"] = 0x00FFF9D7
            st["spif_d"] = -1
            st["spif_e"] = 1
        st["play"] = 1
        st["play_id"] = 0x1B
        st["play_f"] = 0
        return st
    if kc == 0x30 or kc == -0x10:
        st["spt"] = 1
        st["spt_t"] = 0
        st["play"] = 1
        st["play_id"] = 0x1C
        st["play_f"] = 0
        return st
    return st


def run_cli(bkey, kc, qty, imax, rec_id, a51, a50, sinv, gsi_ret, rem_ret,
            norec=0):
    args = [BIN, ".", "shop", "delkey",
            "bkey=%d" % bkey, "kc=%d" % kc, "qty=%d" % qty,
            "imax=%d" % imax, "id=%d" % (rec_id & 0xff),
            "idh=%d" % ((rec_id >> 8) & 0xff), "a51=%d" % a51,
            "a50=%d" % a50, "sinv=%d" % sinv, "gsi=%d" % gsi_ret,
            "rem=%d" % rem_ret, "norec=%d" % norec]
    out = subprocess.run(args, capture_output=True, text=True).stdout
    st = {}
    for line in out.splitlines():
        k, v = line.split("=", 1)
        parts = [int(x) for x in v.split(",")]
        if k == "qty":
            st["qty"] = parts[0]
        elif k == "git":
            st["git"] = parts[0]
        elif k == "gsort":
            st["gsort"], st["gsort_a"], st["gsort_ret"] = parts
        elif k == "sinv":
            st["sinv"], st["sinv_a"] = parts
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
        ("gate0", 0, -5, 3, 50, 10, 2, 7, 1, 9, 1),
        ("up_m1", 1, -1, 5, 30, 10, 2, 7, 1, 9, 1),
        ("up_m1_clamp", 1, -1, 25, 30, 10, 2, 7, 1, 9, 1),
        ("up_m1_over999", 1, -1, 1000, 2000, 10, 2, 7, 1, 9, 1),
        ("up32", 1, 0x32, 5, 30, 10, 2, 7, 1, 9, 1),
        ("down2", 1, -2, 25, 30, 10, 2, 7, 1, 9, 1),
        ("down2_min", 1, -2, 5, 30, 10, 2, 7, 1, 9, 1),
        ("down38", 1, 0x38, 25, 30, 10, 2, 7, 1, 9, 1),
        ("left3", 1, -3, 7, 40, 10, 2, 7, 1, 9, 1),
        ("left3_wrap", 1, -3, 1, 40, 10, 2, 7, 1, 9, 1),
        ("left3_noop0", 1, -3, 0, 40, 10, 2, 7, 1, 9, 1),
        ("left3_neg", 1, -3, -1, 40, 10, 2, 7, 1, 9, 1),
        ("left34", 1, 0x34, 7, 40, 10, 2, 7, 1, 9, 1),
        ("right4", 1, -4, 7, 40, 10, 2, 7, 1, 9, 1),
        ("right4_wrap", 1, -4, 40, 40, 10, 2, 7, 1, 9, 1),
        ("right4_noop", 1, -4, 45, 40, 10, 2, 7, 1, 9, 1),
        ("right36", 1, 0x36, 7, 40, 10, 2, 7, 1, 9, 1),
        ("del_cat0", 1, -5, 3, 50, 10, 2, 7, 1, 9, 1),
        ("del_cat0_sinv0", 1, -5, 3, 50, 10, 2, 7, 0, 9, 1),
        ("del_cat0_ret0", 1, -5, 3, 50, 10, 2, 7, 1, 9, 0),
        ("del_cat1", 1, -5, 3, 50, 713, 2, 7, 1, 9, 1),
        ("del_cat2", 1, -5, 3, 50, 644, 2, 7, 1, 9, 1),
        ("del35", 1, 0x35, 3, 50, 10, 2, 7, 1, 9, 1),
        ("del_negqty", 1, -5, -1, 50, 10, 2, 7, 1, 9, 1),
        ("del_norec", 1, -5, 3, 0, 0, 2, 7, 1, 9, 1),
        ("close30", 1, 0x30, 3, 50, 10, 2, 7, 1, 9, 1),
        ("close16", 1, -0x10, 3, 50, 10, 2, 7, 1, 9, 1),
        ("noop_kc", 1, 99, 3, 50, 10, 2, 7, 1, 9, 1),
    ]
    ok = 0
    for c in casos:
        name = c[0]
        bkey, kc, qty, imax, rec_id, a51, a50, sinv, gsi_ret, rem = c[1:]
        exp = mirror_delkey(bkey, kc, qty, imax, rec_id, a51, a50, sinv,
                            gsi_ret, rem)
        norec = 1 if name == "del_norec" else 0
        got = run_cli(bkey, kc, qty, imax, rec_id, a51, a50, sinv,
                      gsi_ret, rem, norec)
        if got == exp:
            ok += 1
        else:
            print("FALLA %s:\n  exp=%r\n  got=%r" % (name, exp, got))
    print("shop_delkey_test: %d/%d OK" % (ok, len(casos)))
    return 0 if ok == len(casos) else 1


if __name__ == "__main__":
    sys.exit(main())
