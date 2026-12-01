#!/usr/bin/env python3
"""Golden de forgeEquipCraftKey @ELF 0x38e5c..0x38f8e (Ghidra 0x48e5c).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_equip_craft_key). Cada caso compara el estado completo
contra el binario (CLI 'shop fekey'). items= cablea la lista u8
0x10e9a5 (guard de kc -5/0x35); ids=/cnt=/have= cablean
checkCraftCrystal (solo kc 0x33).

Fuente: desensamblado capstone (docs/contract_shop.md §15 +
port/src/shop.h). Gate: *(u8*)0x1066f8 == 0 -> EXIT @0x38e66-6c.
kc = *(int*)0x1066f4 @0x38e72. Dispatch:
- 0x30/-0x10 @0x38f56: changeInGameMenu(0x1c,0) bl 0x2cbb0 @0x38f5a
  SIN setGamePlayStatus (asimetria con crystal) + *(u8*)0x10ea3e = 4
  (strb @0x38f66) + play(0x1c,0) bl 0x58a20 @0x38f6a.
- -4/0x36 @0x38f18: cur += 5 (u8); si (s8)nv > 0x22 (cmp #0x22, ble
  EXIT @0x38f2a-c) -> cur = cur - 0x1e (subs r1,#0x1e con r1 = cur
  VIEJO, strb @0x38f30).
- -3/0x34 @0x38f02: cur -= 5; si (s8)nv >= 0 (lsls #0x18, bpl/b
  @0x39012.. no: bmi 0x39010 -> strb) -> EXIT si no negativo; si
  negativo cur = cur + 0x1e @0x39008/3c.
- -2/0x38 @0x38ee6: cur += 1 (u8); si (s8)nv > 0x22 (cmp #0x22, ble
  @0x38efa) -> cur = 0x22 (movs r3,#0x22 @0x38efc, NO cur viejo).
- -1/0x32 @0x38ed4: si (s8)cur <= 0 (lsls #0x18, cmp #0, ble
  @0x38ede) -> EXIT; si no cur -= 1 @0x38ee0-e2.
- 0x33 @0x38eb8: *(u8*)0x10e98a = 0x16 @0x38ebe, *(u8*)0x10e9d1 = 2
  @0x38ec6, checkCraftCrystal bl 0x2834c @0x38ec8, cur = 0 @0x38ed2.
- -5/0x35 @0x38f34: si (s8)cur > 0x21 (cmp #0x21, bgt @0x38f40) ->
  EXIT; si itemlist[(s8)cur] == 0 (ldrb [r2,r3] con r3 = sxtb cur,
  cmp #0, beq @0x38f48-4a) -> EXIT; si no setPopupType(0x15) bl
  0x29e14 @0x38f4e + play(0x1b,0) bl 0x58a20 @0x38f6a (r0 = 0x1b
  @0x38f52, b 0x38f68).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xff


def mirror_fekey(bkey, kc, a3d, a3e, e98a, e9d1, items):
    st = {"e98a": e98a, "e9d1": e9d1, "a3d": a3d, "a3e": a3e,
          "sps": 0, "status41": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0,
          "play": 0, "play_id": 0, "play_f": 0, "spt": 0, "spt_t": 0}
    if bkey == 0:
        return st
    if kc in (0x30, -0x10):
        st["cigm"] += 1
        st["cigm_s"] = 0x1c
        st["cigm_i"] = 0
        st["a3e"] = 4
        st["play"] += 1
        st["play_id"] = 0x1c
        st["play_f"] = 0
    elif kc in (-4, 0x36):
        cur = a3d
        nv = u8(cur + 5)
        st["a3d"] = nv
        if s8(nv) > 0x22:
            st["a3d"] = u8(cur - 0x1e)
    elif kc in (-3, 0x34):
        cur = a3d
        nv = u8(cur - 5)
        st["a3d"] = nv
        if s8(nv) < 0:
            st["a3d"] = u8(cur + 0x1e)
    elif kc in (-2, 0x38):
        cur = a3d
        nv = u8(cur + 1)
        st["a3d"] = 0x22 if s8(nv) > 0x22 else nv
    elif kc in (-1, 0x32):
        cur = a3d
        if s8(cur) <= 0:
            return st
        st["a3d"] = u8(cur - 1)
    elif kc == 0x33:
        st["e98a"] = 0x16
        st["e9d1"] = 2
        st["a3d"] = 0
    elif kc in (-5, 0x35):
        cur = s8(a3d)
        if cur > 0x21:
            return st
        if items is not None and items[cur] == 0:
            return st
        st["spt"] += 1
        st["spt_t"] = 0x15
        st["play"] += 1
        st["play_id"] = 0x1b
        st["play_f"] = 0
    return st


def run_c(fn, args):
    out = subprocess.run([BIN, "x", "shop", fn] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        toks = line.split()
        for tok in toks:
            k, _, v = tok.partition("=")
            if not k:
                continue
            if "," in v:
                parts = v.split(",")
                suf = {"cigm": ["", "_s", "_i"],
                       "play": ["", "_id", "_f"],
                       "spt": ["", "_t"]}.get(k, ["", "_2", "_3"])
                for sf, pv in zip(suf, parts):
                    got[k + sf] = pv
            else:
                got[k] = v
        if toks and toks[0].startswith("rects="):
            rv = toks[0][6:]
            got["rects"] = rv.split(";", 1)[1] if ";" in rv else ""
    return got


FAILS = []


def check(name, args, exp):
    got = run_c("fekey", list(args))
    for k, e in exp.items():
        a = int(got.get(k, "-999999"))
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()))


FULL = ",".join(["1"] * 0x23)
ZEROS = ",".join(["0"] * 0x23)


def case(name, bkey, kc, a3d=0, a3e=0, e98a=0, e9d1=0, items=FULL):
    il = [int(x) for x in items.split(",")] if items is not None else None
    m = mirror_fekey(bkey, kc, a3d, a3e, e98a, e9d1, il)
    exp = {"e98a": m["e98a"], "e9d1": m["e9d1"], "a3d": m["a3d"],
           "a3e": m["a3e"], "sps": m["sps"], "status41": m["status41"],
           "cigm": m["cigm"], "play": m["play"], "play_id": m["play_id"],
           "play_f": m["play_f"], "spt": m["spt"], "spt_t": m["spt_t"]}
    args = [f"bkey={bkey}", f"kc={kc}", f"a3d={a3d}", f"a3e={a3e}",
            f"e98a={e98a}", f"e9d1={e9d1}", f"items={items}"]
    check(name, args, exp)


case("S1_gate0", 0, 0x36, a3d=0x20)
case("S2_dn", 1, 0x36, a3d=0x20)
case("S3_dn_neg", 1, -4, a3d=0x20)
case("S4_dn_noroll", 1, 0x36, a3d=0x10)
case("S5_dn_edge23", 1, 0x36, a3d=0x1e)
case("S6_up", 1, 0x34, a3d=7)
case("S7_up_neg", 1, -3, a3d=7)
case("S8_up_noroll", 1, 0x34, a3d=9)
case("S9_right", 1, 0x38, a3d=0x21)
case("S10_right_neg", 1, -2, a3d=0x21)
case("S11_right_noroll", 1, 0x38, a3d=0x0f)
case("S12_right_23", 1, 0x38, a3d=0x22)
case("S13_left", 1, 0x32, a3d=0)
case("S14_left_neg", 1, -1, a3d=0)
case("S15_left_noroll", 1, 0x32, a3d=9)
case("S16_left_1", 1, 0x32, a3d=1)
case("S17_kc33", 1, 0x33, a3d=0x15, e98a=1, e9d1=3)
case("S18_back", 1, 0x35, a3d=5)
case("S19_back_neg", 1, -5, a3d=5)
case("S20_back_zero", 1, 0x35, a3d=5, items=ZEROS)
case("S21_back_22", 1, 0x35, a3d=0x22)
case("S22_kc30", 1, 0x30, a3d=7, a3e=1)
case("S23_kc_m10", 1, -0x10, a3d=7)
case("S24_unknown_kc", 1, 0x07, a3d=9)
case("S25_kc31", 1, 0x31, a3d=9)
case("S26_kc37", 1, 0x37, a3d=9)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeEquipCraftKey")
