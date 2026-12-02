#!/usr/bin/env python3
"""Golden de forgeMeltingKey @ELF 0x39130..0x391de (Ghidra 0x49130).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_melting_key). Cada caso compara el estado completo contra
el binario (CLI 'shop mkey').

Fuente: desensamblado capstone + literales GOT (pool 0x391e0..0x391fc;
slots 0x79254 -> 0x1066f8 bkey, 0x79258 -> 0x1066f4 keycode,
0x796fc -> 0x10ea3d, 0x79760 -> 0x10e9d0, 0x79734 -> 0x10ea54,
0x79838 -> 0x106754).

Gate *(u8*)bkey == 0 -> EXIT (ldrb @0x3913a; beq @0x3913e). kc =
*(int*)keycode (ldr [r3] @0x39144):
- -1/0x32 (adds r2,#1 beq @0x39146-8; cmp #0x32 beq @0x3915c-e):
  b 0x391b0: movs r2,#0; strb @0x391b4 -> *(u8*)0x10ea3d = 0.
- -2/0x38 (adds #2 beq @0x39152-4; cmp #0x38 beq @0x3916c-e): guard
  *(u8*)0x10e9d0 > 0x7f (ldrb @0x3917a; bhi @0x3917e) -> EXIT; si no
  movs r2,#1 + strb @0x391b4 -> *(u8*)0x10ea3d = 1.
- -5/0x35 (adds #5 beq @0x3914e-50; cmp #0x35 beq @0x39168-a): r3 =
  (s8)*(u8*)0x10ea3d (ldrb + lsls #0x18/asrs #0x18 @0x3918c-90); cmp
  #1; bne 0x391b8:
  * != 1: getItemList(0xd) (movs r0,#0xd @0x391b8; bl 0x643b4
    @0x391ba) + setPopupType(0x13) @0x391c0. SIN canISave ni
    setPopupInfo.
  * == 1: guard 0x10e9d0 > 0x7f (ldrb @0x3919a; bhi @0x3919e) -> EXIT;
    si no setPopupType(0x14) @0x391a2 + *(u16*)0x10ea54 = 0x8a (strh
    @0x391a8-ac) + *(u8*)0x106754 = 0 (via 0x391b0: strb @0x391b4).
- 0x30/-0x10 (cmp #0x30 beq @0x39162-6; adds r3,#0x10 bne EXIT
  @0x39156-8): setGamePlayStatus(4) (movs r0,#4 @0x391c6; bl 0x22850
  @0x391c8) + changeInGameMenu(2, 1) (movs r0,#2; movs r1,#1
  @0x391cc-e; bl 0x2cbb0 @0x391d0) + play(0x1c, 0) (movs r0,#0x1c;
  movs r1,#0 @0x391d4-6; bl 0x58a20 @0x391d8). SIN confirm de estado
  0x10ea40.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

SUF = {"cigm": ["", "_s", "_i"],
       "play": ["", "_id", "_f"],
       "spt": ["", "_t"],
       "gil": ["", "_n"]}


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xff


def mirror_mkey(bkey, kc, a3d, e9d0):
    st = {"a3d": a3d, "e9d0": e9d0, "e954": 0, "g754": 0, "sps": 0,
          "status41": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0, "play": 0,
          "play_id": 0, "play_f": 0, "spt": 0, "spt_t": 0, "gil": 0,
          "gil_n": 0}
    if bkey == 0:
        return st
    if kc == -1 or kc == 0x32:
        st["a3d"] = 0
        return st
    if kc == -2 or kc == 0x38:
        if e9d0 > 0x7F:
            return st
        st["a3d"] = 1
        return st
    if kc == -5 or kc == 0x35:
        if s8(a3d) == 1:
            if e9d0 > 0x7F:
                return st
            st["spt"] += 1
            st["spt_t"] = 0x14
            st["e954"] = 0x8A
            st["g754"] = 0
            return st
        st["gil"] += 1
        st["gil_n"] = 0xD
        st["spt"] += 1
        st["spt_t"] = 0x13
        return st
    if kc == 0x30 or kc == -0x10:
        st["sps"] = 4
        st["status41"] = 0x19
        st["cigm"] += 1
        st["cigm_s"] = 2
        st["cigm_i"] = 1
        st["play"] += 1
        st["play_id"] = 0x1C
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
                suf = SUF.get(k, ["", "_2", "_3"])
                for sf, pv in zip(suf, parts):
                    got[k + sf] = pv
            else:
                got[k] = v
    return got


FAILS = []


def check(name, args, exp):
    got = run_c("mkey", list(args))
    for k, e in exp.items():
        a = int(got.get(k, "-999999"))
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()))


def case(name, bkey, kc, a3d=0, e9d0=0):
    m = mirror_mkey(bkey, kc, a3d, e9d0)
    exp = {"a3d": m["a3d"], "e9d0": m["e9d0"], "e954": m["e954"],
           "g754": m["g754"], "sps": m["sps"], "status41": m["status41"],
           "cigm": m["cigm"], "cigm_s": m["cigm_s"], "cigm_i": m["cigm_i"],
           "play": m["play"], "play_id": m["play_id"], "play_f": m["play_f"],
           "spt": m["spt"], "spt_t": m["spt_t"], "gil": m["gil"],
           "gil_n": m["gil_n"]}
    args = [f"bkey={bkey}", f"kc={kc}", f"a3d={a3d}", f"e9d0={e9d0}"]
    check(name, args, exp)


case("S1_gate", 0, -5, a3d=1, e9d0=5)
case("S2_menos1", 1, -1, a3d=5)
case("S3_0x32", 1, 0x32, a3d=0x2f)
case("S4_menos2", 1, -2, e9d0=3)
case("S5_0x38", 1, 0x38, e9d0=0x7f)
case("S6_menos2_guard", 1, -2, e9d0=0x80, a3d=1)
case("S7_0x38_guard", 1, 0x38, e9d0=0xff, a3d=9)
case("S8_menos5_ok", 1, -5, a3d=1, e9d0=5)
case("S9_0x35_ok", 1, 0x35, a3d=1, e9d0=0x7f)
case("S10_menos5_guard", 1, -5, a3d=1, e9d0=0x80)
case("S11_menos5_lista", 1, -5, a3d=0, e9d0=5)
case("S12_menos5_lista_neg", 1, -5, a3d=0xff, e9d0=3)
case("S13_0x35_lista", 1, 0x35, a3d=2, e9d0=0)
case("S14_0x30", 1, 0x30, a3d=1)
case("S15_menos0x10", 1, -0x10)
case("S16_otra", 1, 7, a3d=3, e9d0=1)
case("S17_cero", 1, 0, a3d=1, e9d0=1)
case("S18_0x30_prev", 1, 0x30, a3d=1, e9d0=0x80)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeMeltingKey")
