#!/usr/bin/env python3
"""Golden de forgeCrystalCraftKey @ELF 0x38720..0x3883a (Ghidra 0x48720).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_crystal_craft_key). Cada caso compara el estado completo
(e98a/e9d1/a3d/a3e, sps=*(0x106758), status41=*(0x10ea41), cigm=,
play=, spt=) contra el binario (CLI 'shop fckey').

Fuente: desensamblado capstone (docs/contract_shop.md §15 +
port/src/shop.h). Gate: *(u8*)0x1066f8 == 0 -> EXIT @0x3872a-30.
kc = *(int*)0x1066f4 @0x38736. Dispatch:
- 0x30/-0x10 @0x387fe: setGamePlayStatus(4) bl 0x22850 @0x38800 +
  changeInGameMenu(0x1c,0) bl 0x2cbb0 @0x38808 + *(u8*)0x10ea3e = 4
  (strb @0x38816) + play(0x1c,0) bl 0x58a20 @0x38818.
- -4/0x36 @0x387da: cur += 6 (u8, strb @0x387e6); si (s8)nv > 0x2f
  (asrs + cmp #0x2f, bgt... asm: ble EXIT @0x387ee) -> cur = cur -
  0x2a (subs r1,#0x2a con r1 = cur VIEJO, strb @0x387f2).
- -3/0x34 @0x387c4: cur -= 6; si (s8)nv >= 0 (lsls #0x18, bpl
  @0x387d6) -> EXIT; si no cur = cur + 0x2a @0x387d2/f2.
- -2/0x38 @0x387ac: cur == 0x2f ? 0 : cur + 1 @0x387b4-c0.
- -1/0x32 @0x3879a: cur == 0 ? 0x2f : cur - 1 @0x387a2-c0.
- 0x33 @0x3877c: *(u8*)0x10e98a = 0x16 @0x387e2, *(u8*)0x10e9d1 = 3
  @0x3878a, checkCraftAlchemy bl 0x283b0 @0x3878c, cur = 0 @0x38796.
- -5/0x35 @0x387f6 (adds r3,#5; bne EXIT @0x3874c-50 y blt 0x387f6
  @0x38774): setPopupType(0x15) bl 0x29e14 @0x387f8 (SIN play).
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


def mirror_fckey(bkey, kc, a3d, a3e, e98a, e9d1):
    st = {"e98a": e98a, "e9d1": e9d1, "a3d": a3d, "a3e": a3e,
          "sps": 0, "status41": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0,
          "play": 0, "play_id": 0, "play_f": 0, "spt": 0, "spt_t": 0}
    if bkey == 0:
        return st
    if kc in (0x30, -0x10):
        st["sps"] = 4
        st["status41"] = 0x19
        st["cigm"] += 1
        st["cigm_s"] = 0x1c
        st["cigm_i"] = 0
        st["a3e"] = 4
        st["play"] += 1
        st["play_id"] = 0x1c
        st["play_f"] = 0
    elif kc in (-4, 0x36):
        cur = a3d
        nv = u8(cur + 6)
        st["a3d"] = nv
        if s8(nv) > 0x2f:
            st["a3d"] = u8(cur - 0x2a)
    elif kc in (-3, 0x34):
        cur = a3d
        nv = u8(cur - 6)
        st["a3d"] = nv
        if s8(nv) < 0:
            st["a3d"] = u8(cur + 0x2a)
    elif kc in (-2, 0x38):
        cur = a3d
        st["a3d"] = 0 if cur == 0x2f else u8(cur + 1)
    elif kc in (-1, 0x32):
        cur = a3d
        st["a3d"] = 0x2f if cur == 0 else u8(cur - 1)
    elif kc == 0x33:
        st["e98a"] = 0x16
        st["e9d1"] = 3
        st["a3d"] = 0
    elif kc in (-5, 0x35):
        st["spt"] += 1
        st["spt_t"] = 0x15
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
    got = run_c("fckey", list(args))
    for k, e in exp.items():
        a = int(got.get(k, "-999999"))
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()))


def case(name, bkey, kc, a3d=0, a3e=0, e98a=0, e9d1=0):
    m = mirror_fckey(bkey, kc, a3d, a3e, e98a, e9d1)
    exp = {"e98a": m["e98a"], "e9d1": m["e9d1"], "a3d": m["a3d"],
           "a3e": m["a3e"], "sps": m["sps"], "status41": m["status41"],
           "cigm": m["cigm"], "play": m["play"], "play_id": m["play_id"],
           "play_f": m["play_f"], "spt": m["spt"], "spt_t": m["spt_t"]}
    args = [f"bkey={bkey}", f"kc={kc}", f"a3d={a3d}", f"a3e={a3e}",
            f"e98a={e98a}", f"e9d1={e9d1}"]
    check(name, args, exp)


case("S1_gate0", 0, 0x36, a3d=0x2c)
case("S2_exit_dn", 1, 0x36, a3d=0x2c)
case("S3_exit_dn_neg", 1, -4, a3d=0x2c)
case("S4_dn_noroll", 1, 0x36, a3d=0x10)
case("S5_dn_0x30", 1, 0x36, a3d=0x2a)
case("S6_dn_0x7f", 1, 0x36, a3d=0x79)
case("S7_dn_0x80", 1, 0x36, a3d=0x7a)
case("S8_up", 1, 0x34, a3d=2)
case("S9_up_neg", 1, -3, a3d=2)
case("S10_up_noroll", 1, 0x34, a3d=8)
case("S11_up_2", 1, 0x34, a3d=0)
case("S12_right", 1, 0x38, a3d=0x2e)
case("S13_right_neg", 1, -2, a3d=0x2e)
case("S14_right_noroll", 1, 0x38, a3d=0x0f)
case("S15_left", 1, 0x32, a3d=0)
case("S16_left_neg", 1, -1, a3d=0)
case("S17_left_noroll", 1, 0x32, a3d=0x11)
case("S18_kc33", 1, 0x33, a3d=0x15, e98a=1, e9d1=2)
case("S19_back", 1, 0x35, a3d=5)
case("S20_back_neg", 1, -5, a3d=5)
case("S21_kc30", 1, 0x30, a3d=7, a3e=1)
case("S22_kc_m10", 1, -0x10, a3d=7)
case("S23_unknown_kc", 1, 0x07, a3d=9)
case("S24_kc31", 1, 0x31, a3d=9)
case("S25_kc37", 1, 0x37, a3d=9)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeCrystalCraftKey")
