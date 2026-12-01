#!/usr/bin/env python3
"""Golden de craftItemPopupKey @ELF 0x2b274..0x2b28c y
craftItemPopupTouch @ELF 0x28344..0x2834a (Ghidra 0x3b274/0x38344).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_craft_item_popup_key / shop_craft_item_popup_touch).

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).

Key: push {r3,lr}; bl 0x2b1f8 (questionPopupKey) INCONDICIONAL
@0x2b276; cmp r0,#0 / beq 0x2b28c @0x2b27c-7c -> si 0, return 0; si
no: r3 = *(GOT 0x79238 -> 0x10ede0) (literal @0x2b290, add pc
@0x2b282-84), ldrsb r0,[r3,r0=0] @0x2b286 = (s8)confirm;
rsbs r3,r0,#0 + adcs r0,r3 @0x2b288-8a -> r0 = (confirm == 0).
Es decir: ret = questionPopupKey() != 0 && (s8)g_10ede0 == 0. El
hook key se llama SIEMPRE (qpk = 1) aunque el retorno sea 0.

Touch: push {r3,lr}; bl 0x27b84 (questionPopupTouch) @0x28346; pop
{r3,pc} — wrapper puro, void; el observable es que el hook se llama
exactamente 1 vez (citouch = 1).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def mirror_cikey(qkr, confirm):
    return {"ret": 1 if qkr != 0 and s8(confirm) == 0 else 0,
            "qpk": 1}


def mirror_citouch():
    return {"citouch": 1}


def run_c(fn, args):
    out = subprocess.run([BIN, "x", "shop", fn] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            if k:
                got[k] = v
    return got


FAILS = []


def check(name, fn, exp, *args):
    got = run_c(fn, list(args))
    for k, e in exp.items():
        a = int(got.get(k, "-1"))
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()))


check("S1_qkr0", "cikey", mirror_cikey(0, 0), "qkr=0", "confirm=0")
check("S2_ok", "cikey", mirror_cikey(1, 0), "qkr=1", "confirm=0")
check("S3_confirm1", "cikey", mirror_cikey(1, 1), "qkr=1", "confirm=1")
check("S4_confirm_neg", "cikey", mirror_cikey(1, 0x80),
      "qkr=1", "confirm=0x80")
check("S5_qkr_neg", "cikey", mirror_cikey(-1, 0), "qkr=-1", "confirm=0")
check("S6_qkr0_confirm1", "cikey", mirror_cikey(0, 1),
      "qkr=0", "confirm=1")
check("S7_defaults", "cikey", mirror_cikey(0, 0))
check("S8_qkr2", "cikey", mirror_cikey(2, 0), "qkr=2", "confirm=0")
check("S9_confirm_ff", "cikey", mirror_cikey(1, 0xff),
      "qkr=1", "confirm=0xff")
check("S10_confirm_7f", "cikey", mirror_cikey(1, 0x7f),
      "qkr=1", "confirm=0x7f")
check("T1_touch", "citouch", mirror_citouch())
check("T2_touch_again", "citouch", mirror_citouch())

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print("OK craftItemPopupKey/Touch: 12 casos, 0 fallos")
