#!/usr/bin/env python3
"""Golden de sellMultiItemPopupKey @ELF 0x2bd24..0x2be5e (u98).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_sell_multi_key). Cada caso compara el estado completo contra el
binario (CLI 'shop smkey').

Fuente: desensamblado capstone (221 instrucciones). GOT base 0x79eb4
(add r4,pc @0x2bd2a con 0x4e186 del pool 0x2be60): slots 0x79254 ->
0x1066f8 (bkey, IDENTICO a forja/melting/soketting), 0x79258 ->
0x1066f4 (keycode), 0x79624 -> 0x10ea58 (item: [0] = rec, rec[2] u16
= max, ldrh @0x2bd40), 0x7962c -> 0x10ea52 (u16 qty), 0x796cc ->
0x10ea51 (tipo tienda, ldrsb @0x2be2c).

Gate *(u8*)bkey == 0 -> EXIT (ldrb @0x2bd2e; beq @0x2bd30-2). kc =
*(int*)keycode (ldr [r3] @0x2bd46-8). Arbol de ramas @0x2bd48..0x2bd90:
- kc==1 / 0x32 (adds r1,#1 beq @0x2bd48-a; cmp #0x32 beq @0x2bd7e-82)
  -> 0x2bd90: q=(s16)ldrh qty; q>999 (cmp 0x3e7 bgt @0x2bd9e-a0) -> strh
  max; q+9 >= (s16)max (adds #9 @0x2bda4; bge @0x2bda8-aa) -> strh max;
  si no qty += 0xa (adds r4,#0xa; strh @0x2bdac-b0).
- kc==-2 / 0x38 (adds r3,#2 beq @0x2bd6c-e; cmp #0x38 beq @0x2bd8a-e)
  -> 0x2bdb6: (s16)qty > 0xa -> qty -= 0xa (subs; strh @0x2bdc4-6); si
  no strh 1 (movs r2,#1 @0x2bdca-ce).
- kc==-3 / 0x34 (adds r1,#3 beq @0x2bd6a; cmp #0x34 beq @0x2bd74-6)
  -> 0x2bdd0: (s16)qty > 1 -> qty-1 (subs r0,#1 @0x2bdda; strh
  @0x2bdfa); == 1 -> strh max (wrap, @0x2bde2-4); otro EXIT.
- kc==-4 / 0x36 (adds r1,#4 beq @0x2bd52; cmp #0x36 beq @0x2bd84-6)
  -> 0x2bde6: (s16)qty >= (s16)max y == -> strh 1 (wrap a 1,
  @0x2bfe02-4); < max -> qty+1 (adds; strh @0x2bdf8-fa); >= y != ->
  EXIT.
- kc==-5 / 0x35 (adds r3,#5 beq @0x2bd60-4 -> 0x2be08; blt @0x2bd88):
  getItemSellPrice(item) bl 0x63b4c @0x2be08 (r0 = [r5]) + n=(s16)qty
  (ldrsh [r6] @0x2be14) -> resetMyMoney(price*n, 0) bl 0x60e54
  @0x2be18 (muls @0x2be16; r1=0 @0x2be0e) -> removeItemFromInvenUseIdx
  (id=(s16)[rec] @0x2be20, n, sort=(s8)0x10ea51) bl 0x62f88 @0x2be2e;
  ret!=0 -> setPopupInfo(0,-1,MSG 1915 @0x75d91,0xfff9d7,-1,1)
  bl 0x2b334 @0x2be48 (r1=-1 rsbs @0x2be3a-c; sp[0]=-1; sp[4]=1;
  r3=0xfff9d7 pool 0x2be80). SIEMPRE play(0x1b,0) bl 0x58a20 @0x2be5a
  (movs r0,#0x1b @0x2be4c).
- kc==0x30 / -0x10 (cmp #0x30 beq @0x2bd7a-c; adds r2,#0x10 bne EXIT
  @0x2bd58-c): setPopupType(0) bl 0x29e14 @0x2be52 + play(0x1c,0)
  @0x2be5a.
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


ZERO = dict(qty=0, gisp=0, rmm=0, rmm_price=0, rmm_flag=0, rem=0,
            rem_id=0, rem_sort=0, spif=0, spif_a=0, spif_msg=0,
            spif_c=0, spif_d=0, spif_e=0, spt=0, spt_t=0, play=0,
            play_id=0, play_f=0)


def mirror_smkey(bkey, kc, qty, imax, rec_id, price, a51, rem_ret):
    st = dict(ZERO)
    st["qty"] = qty & 0xffff
    if bkey == 0:
        return st
    q = s16(qty)
    m = s16(imax)
    if kc == 1 or kc == 0x32:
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
            st["spif_a"] = 0
            st["spif_msg"] = 1915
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


def run_cli(bkey, kc, qty, imax, rec_id, price, a51, rem_ret):
    args = [BIN, ".", "shop", "smkey",
            "bkey=%d" % bkey, "kc=%d" % kc, "qty=%d" % qty,
            "imax=%d" % imax, "id=%d" % (rec_id & 0xff),
            "idh=%d" % ((rec_id >> 8) & 0xff), "a51=%d" % a51,
            "price=%d" % price, "rem=%d" % rem_ret]
    out = subprocess.run(args, capture_output=True, text=True).stdout
    st = {}
    for line in out.splitlines():
        k, v = line.split("=", 1)
        parts = [int(x) for x in v.split(",")]
        if k == "qty":
            st["qty"] = parts[0]
        elif k == "gisp":
            st["gisp"] = parts[0]
        elif k == "rmm":
            st["rmm"], st["rmm_price"], st["rmm_flag"] = parts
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
        ("gate0", 0, -5, 3, 50, 7, 25, 2, 1),
        ("up1", 1, 1, 5, 100, 0, 0, 0, 0),
        ("up1_clamp", 1, 1, 95, 100, 0, 0, 0, 0),
        ("up1_over999", 1, 1, 1000, 2000, 0, 0, 0, 0),
        ("up32", 1, 0x32, 5, 100, 0, 0, 0, 0),
        ("down2", 1, -2, 25, 100, 0, 0, 0, 0),
        ("down2_min", 1, -2, 5, 100, 0, 0, 0, 0),
        ("down38", 1, 0x38, 25, 100, 0, 0, 0, 0),
        ("left3", 1, -3, 7, 40, 0, 0, 0, 0),
        ("left3_wrap", 1, -3, 1, 40, 0, 0, 0, 0),
        ("left3_noop0", 1, -3, 0, 40, 0, 0, 0, 0),
        ("left34", 1, 0x34, 7, 40, 0, 0, 0, 0),
        ("right4", 1, -4, 7, 40, 0, 0, 0, 0),
        ("right4_wrap", 1, -4, 40, 40, 0, 0, 0, 0),
        ("right4_noop", 1, -4, 45, 40, 0, 0, 0, 0),
        ("right36", 1, 0x36, 7, 40, 0, 0, 0, 0),
        ("sell", 1, -5, 3, 50, 7, 25, 2, 1),
        ("sell_norem", 1, -5, 3, 50, 7, 25, 2, 0),
        ("sell35", 1, 0x35, 3, 50, 7, 25, 2, 1),
        ("close30", 1, 0x30, 3, 50, 7, 25, 2, 1),
        ("close16", 1, -0x10, 3, 50, 7, 25, 2, 1),
        ("noop_kc", 1, 99, 3, 50, 7, 25, 2, 1),
    ]
    ok = 0
    for c in casos:
        name, bkey, kc, qty, imax, rec_id, price, a51, rem = c
        exp = mirror_smkey(bkey, kc, qty, imax, rec_id, price, a51, rem)
        got = run_cli(bkey, kc, qty, imax, rec_id, price, a51, rem)
        if got == exp:
            ok += 1
        else:
            print("FALLA %s:\n  exp=%r\n  got=%r" % (name, exp, got))
    print("shop_smkey_test: %d/%d OK" % (ok, len(casos)))
    return 0 if ok == len(casos) else 1


if __name__ == "__main__":
    sys.exit(main())
