#!/usr/bin/env python3
"""Golden de forgeSokettingTouch @ELF 0x381fc..0x382ca (Ghidra 0x481fc).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_melting_touch). Cada caso compara el estado completo
contra el binario (CLI 'shop stouch').

Fuente: desensamblado capstone + literales GOT (pool 0x382cc..0x382e8;
slots IDENTICOS a melting touch: 0x79210 -> 0x1ec188 ds_split,
0x79214 -> 0x1ec184 ccp_ybase, 0x79760 -> 0x10e9d0, 0x79734 ->
0x10ea54, 0x79838 -> 0x106754, 0x791f8 -> 0x1ec190 ds_w, 0x79200 ->
0x1ec18c ds_h). Diferencias vs melting: Rect1 y = *ccp_ybase - 0xc
(subs @0x38224), Rect2 x = *ds_split - 0x48 (subs @0x38254) w = 0x91
(movs r7,#0x91 @0x3824e), getItemList(0xa) (movs r0,#0xa @0x3823c),
strh 0x83 (movs r2,#0x83 @0x38278).

touch = getTouchEvent() bl 0x22e24 @0x38200 (tx=[r4], ty=[r4,#4]);
readyTouchPress bl 0x22d60 @0x3820a != 0 -> EXIT sin rects. Rects
closePointToRect bl 0x22fac (INCLUSIVA, mismo truco de signo que
touch_in_box):
- Rect1 @0x38232: (tx, ty, *ds_split - 0x6e, *ccp_ybase - 0xc,
  0xdc, 0x25). Resultado str [sp,#0xc] @0x38236. Hit -> getItemList(0xa)
  @0x3823e + setPopupType(0x13) @0x38244.
- Rect2 @0x3825e: (tx, ty, *ds_split - 0x48, *ccp_ybase + 0x46,
  0x91, 0x15). Hit -> guard 0x10e9d0 > 0x7f @0x3826e -> EXIT; si no
  setPopupType(0x14) @0x38272 + *(u16*)0x10ea54 = 0x83 @0x3827e +
  *(u8*)0x106754 = (u8)ret_Rect1 (= 0 en este camino) @0x38288.
- Rect3 @0x382aa: (tx, ty, *ds_w - 0x24, *ccp_ybase - (*ds_h >> 1) + 4,
  0x1f, 0x1f). Miss -> EXIT @0x382b0 SIN play. Hit -> setGamePlayStatus(4)
  @0x382b4 + changeInGameMenu(2, 1) @0x382bc + play(0x1c, r7=0)
  @0x382c4 (r7 = ret-0 de Rect2 = 0 en este camino).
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


def u32(v):
    return v & 0xFFFFFFFF


def in_box(x, y, bx, by, bw, bh):
    """closePointToRect @0x22fac 1:1 (caja inclusiva)."""
    if bx > x:
        return 0
    if x > bx + bw:
        return 0
    if by > y:
        return 0
    lo = (y >> 31) & 1
    t = 0xFFFFFFFF if (by + bh) < 0 else 0
    t = (t + lo) & 0xFFFFFFFF
    t += 1 if (u32(by + bh) >= u32(y)) else 0
    return (t << 24) >> 24


def mirror_mtouch(tx, ty, tst, split, ybase, w, h, a3d, e9d0):
    st = {"a3d": a3d, "e9d0": e9d0, "e954": 0, "g754": 0, "sps": 0,
          "status41": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0, "play": 0,
          "play_id": 0, "play_f": 0, "spt": 0, "spt_t": 0, "gil": 0,
          "gil_n": 0, "rects": []}
    if tst != 0:
        return st
    r1 = (split - 0x6E, ybase - 0xC, 0xDC, 0x25)
    r2 = (split - 0x48, ybase + 0x46, 0x91, 0x15)
    r3 = (w - 0x24, ybase - (h >> 1) + 4, 0x1F, 0x1F)
                                            # asrs #1 @0x3829e (shift
                                            # aritmetico, floor)
    st["rects"].append(r1)
    if in_box(tx, ty, *r1):
        st["gil"] += 1
        st["gil_n"] = 0xA
        st["spt"] += 1
        st["spt_t"] = 0x13
        return st
    st["rects"].append(r2)
    if in_box(tx, ty, *r2):
        if e9d0 > 0x7F:
            return st
        st["spt"] += 1
        st["spt_t"] = 0x14
        st["e954"] = 0x83
        st["g754"] = 0
        return st
    st["rects"].append(r3)
    if not in_box(tx, ty, *r3):
        return st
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
        if toks and toks[0].startswith("rects="):
            rv = toks[0][6:]
            got["rects"] = rv.split(";")[1:] if ";" in rv else []
    return got


FAILS = []


def check(name, args, exp):
    got = run_c("stouch", list(args))
    for k, e in exp.items():
        if k == "rects":
            a = [tuple(int(p) for p in r.split(","))
                 for r in got.get(k, [])]
            if [tuple(x) for x in e] != a:
                FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
            continue
        a = int(got.get(k, "-999999"))
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()))


def case(name, tx, ty, tst=0, split=0, ybase=0, w=0, h=0, a3d=0, e9d0=0):
    m = mirror_mtouch(tx, ty, tst, split, ybase, w, h, a3d, e9d0)
    exp = {"a3d": m["a3d"], "e9d0": m["e9d0"], "e954": m["e954"],
           "g754": m["g754"], "sps": m["sps"], "status41": m["status41"],
           "cigm": m["cigm"], "cigm_s": m["cigm_s"], "cigm_i": m["cigm_i"],
           "play": m["play"], "play_id": m["play_id"], "play_f": m["play_f"],
           "spt": m["spt"], "spt_t": m["spt_t"], "gil": m["gil"],
           "gil_n": m["gil_n"], "rects": m["rects"]}
    args = [f"tx={tx}", f"ty={ty}", f"tst={tst}", f"split={split}",
            f"ybase={ybase}", f"a190={w}", f"a18c={h}", f"a3d={a3d}",
            f"e9d0={e9d0}"]
    check(name, args, exp)


SPLIT = 120
YBASE = 30
W = 480
H = 240
R1 = (SPLIT - 0x6E, YBASE - 0xA, 0xDC, 0x25)
R2 = (SPLIT - 0x44, YBASE + 0x46, 0x88, 0x15)
R3 = (W - 0x24, YBASE - (H >> 1) + 4, 0x1F, 0x1F)

case("S1_tst", 100, 20, tst=1, split=SPLIT, ybase=YBASE, w=W, h=H)
case("S2_rect1", R1[0] + 5, R1[1] + 5, split=SPLIT, ybase=YBASE, w=W, h=H)
case("S3_rect1_edge", R1[0] + R1[2], R1[1] + R1[3], split=SPLIT,
     ybase=YBASE, w=W, h=H)
case("S4_miss_all", 5, 5, split=SPLIT, ybase=YBASE, w=W, h=H)
case("S5_miss_all2", R1[0] - 1, R1[1], split=SPLIT, ybase=YBASE, w=W, h=H)
case("S6_rect2", R2[0] + 5, R2[1] + 5, split=SPLIT, ybase=YBASE, w=W, h=H,
     e9d0=1)
case("S7_rect2_guard", R2[0] + 5, R2[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, e9d0=0x80)
case("S8_rect2_guard_lim", R2[0] + 5, R2[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, e9d0=0x7f)
case("S9_rect2_edge", R2[0] + R2[2], R2[1] + R2[3], split=SPLIT,
     ybase=YBASE, w=W, h=H, e9d0=1)
case("S10_rect3", R3[0] + 5, R3[1] + 5, split=SPLIT, ybase=YBASE, w=W, h=H)
case("S11_rect3_miss", R3[0] - 1, R3[1], split=SPLIT, ybase=YBASE, w=W, h=H)
case("S12_rect3_edge", R3[0] + R3[2], R3[1] + R3[3], split=SPLIT,
     ybase=YBASE, w=W, h=H)
case("S13_r1_ybound", R1[0] + 5, R1[1] + R1[3] + 1, split=SPLIT,
     ybase=YBASE, w=W, h=H)
case("S14_rect1_neg", 0, 0, split=0x6E, ybase=0xA, w=W, h=H)
case("S15_rect3_h0", R3[0] + 5, 4, split=SPLIT, ybase=0, w=W, h=0)
case("S16_rect3_hneg", R3[0] + 5, YBASE - (-5 >> 1) + 4, split=SPLIT,
     ybase=YBASE, w=W, h=-5)
case("S17_r2_xbound", R2[0] - 1, R2[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, e9d0=1)
case("S18_r1_xbound", R1[0] + R1[2] + 1, R1[1] + 5, split=SPLIT,
     ybase=YBASE, w=W, h=H)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeSokettingTouch")
