#!/usr/bin/env python3
"""Golden de forgeEquipCraftTouch @ELF 0x38f90..0x3910e (Ghidra
0x48f90).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_equip_craft_touch). Cada caso compara el estado completo
y el LOG de rects (closePointToRect bl 0x22fac) contra el binario
(CLI 'shop fetouch'). items= cablea la lista u8 0x10e9a5 (guard del
rect YES).

Fuente: desensamblado capstone (docs/contract_shop.md §15 +
port/src/shop.h). Flujo @0x38f90: getTouchEvent bl 0x22e24 @0x38f94;
old_cur = *(u8*)0x10ea3d @0x38fa2; readyTouchPress bl 0x22d60
@0x38fa6 (touch[0x10] != 0 -> EXIT sin rects @0x38fae-b2). Rects:
- tab (0x73,0xf,0x3c,0x20) @0x38fc4: -> 0x10e98a=0x16, 0x10e9d1=2,
  checkCraftCrystal bl 0x2834c @0x38ff6, cursor = 0 (strb r7 = 0
  @0x38ffa).
- scroll- (10,0x10a,0x28,0x28) @0x38fdc: cur -= 6; si (s8)nv < 0
  (lsls #0x18, bmi @0x3900a-c) -> cur = cur + 0x1e @0x39008/3c.
- scroll+ (0xd7,0x10a,0x28,0x28) @0x39020: cur += 6; si (s8)nv > 0x23
  (cmp #0x23, ble EXIT @0x39036-8) -> cur = cur - 0x1e @0x3903a-c.
- 6 filas (0x14, 0x36+i*0x25, 0xdc, 0x21) i=0..5 @0x39054: hit ->
  *(u8*)0x10ea3e = i; cursor = i + (s8)old_cur / 6 * 6 (blx __divsi3
  0x6e9b8 @0x3906c); play(0x1b,0) @0x39106.
- YES (0x136, *(int*)0x1ec18c - 0x41, 100, 0x23) @0x390a8: si (s8)cur
  > 0x21 (cmp #0x21, bgt @0x390ba) -> EXIT; si itemlist[(s8)cur] == 0
  (ldrb [r2,r3] con r3 = sxtb cur, cmp #0, beq @0x390c2-4) -> EXIT;
  si no setPopupType(0x15) bl 0x29e14 @0x390c8 + play(0x1b, r1 =
  [sp,#0xc] = 0) @0x39106.
- salir (*(int*)0x1ec190 - 0x28, 0, 0x28, 0x28) @0x390e4:
  setGamePlayStatus(4) bl 0x22850 @0x390ee + changeInGameMenu(0x1c,0)
  bl 0x2cbb0 @0x390f6 + *(u8*)0x10ea3e = 4 @0x39104 + play(0x1b,0).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

M32 = 0xffffffff


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xff


def u32(v):
    return v & M32


def in_box(rect_log, x, y, bx, by, bw, bh):
    rect_log.append((bx, by, bw, bh))
    if bx > x:
        return 0
    if x > u32(bx + bw):
        return 0
    if by > y:
        return 0
    t = M32 if (by + bh) < 0 else 0
    t += (y & M32) >> 31
    t += 1 if ((by + bh) & M32) >= (y & M32) else 0
    return ((t << 24) & M32) >> 24


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def mirror_fetouch(tx, ty, tst, a3d, a3e, e98a, e9d1, a18c, a190,
                   items):
    st = {"e98a": e98a, "e9d1": e9d1, "a3d": a3d, "a3e": a3e,
          "sps": 0, "status41": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0,
          "play": 0, "play_id": 0, "play_f": 0, "spt": 0, "spt_t": 0,
          "rects": []}
    R = st["rects"]
    old = a3d
    if tst != 0:
        return st
    if in_box(R, tx, ty, 0x73, 0xf, 0x3c, 0x20):
        st["e98a"] = 0x16
        st["e9d1"] = 2
        st["a3d"] = 0
        return st
    if in_box(R, tx, ty, 10, 0x10a, 0x28, 0x28):
        cur = st["a3d"]
        nv = u8(cur - 6)
        st["a3d"] = nv
        if s8(nv) < 0:
            st["a3d"] = u8(cur + 0x1e)
        return st
    if in_box(R, tx, ty, 0xd7, 0x10a, 0x28, 0x28):
        cur = st["a3d"]
        nv = u8(cur + 6)
        st["a3d"] = nv
        if s8(nv) > 0x23:
            st["a3d"] = u8(cur - 0x1e)
        return st
    for i in range(6):
        y = 0x36 + i * 0x25
        if in_box(R, tx, ty, 0x14, y, 0xdc, 0x21):
            st["a3e"] = i
            st["a3d"] = u8(i + trunc_div(s8(old), 6) * 6)
            st["play"] += 1
            st["play_id"] = 0x1b
            st["play_f"] = 0
            return st
    if in_box(R, tx, ty, 0x136, a18c - 0x41, 100, 0x23):
        if s8(st["a3d"]) > 0x21:
            return st
        if items is not None and items[s8(st["a3d"])] == 0:
            return st
        st["spt"] += 1
        st["spt_t"] = 0x15
        st["play"] += 1
        st["play_id"] = 0x1b
        st["play_f"] = 0
        return st
    if in_box(R, tx, ty, a190 - 0x28, 0, 0x28, 0x28):
        st["sps"] = 4
        st["status41"] = 0x19
        st["cigm"] += 1
        st["cigm_s"] = 0x1c
        st["cigm_i"] = 0
        st["a3e"] = 4
        st["play"] += 1
        st["play_id"] = 0x1b
        st["play_f"] = 0
        return st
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
    got = run_c("fetouch", list(args))
    for k, e in exp.items():
        if k == "rects":
            a = got.get("rects", "")
            if e != a:
                FAILS.append(f"{name}: rects esperado [{e}] obtenido [{a}]")
        else:
            a = int(got.get(k, "-999999"))
            if e != a:
                FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()
                                   if k != "rects"))


def fmt_rects(st):
    return ";".join(f"{a},{b},{c},{d}" for a, b, c, d in st["rects"])


FULL = ",".join(["1"] * 0x23)
ZEROS = ",".join(["0"] * 0x23)


def case(name, tx, ty, tst=0, a3d=0, a3e=0, e98a=0, e9d1=0,
         a18c=320, a190=480, items=FULL):
    il = [int(x) for x in items.split(",")] if items is not None else None
    m = mirror_fetouch(tx, ty, tst, a3d, a3e, e98a, e9d1, a18c, a190,
                       il)
    exp = {"e98a": m["e98a"], "e9d1": m["e9d1"], "a3d": m["a3d"],
           "a3e": m["a3e"], "sps": m["sps"], "status41": m["status41"],
           "cigm": m["cigm"], "play": m["play"], "play_id": m["play_id"],
           "play_f": m["play_f"], "spt": m["spt"], "spt_t": m["spt_t"],
           "rects": fmt_rects(m)}
    args = [f"tx={tx}", f"ty={ty}", f"tst={tst}", f"a3d={a3d}",
            f"a3e={a3e}", f"e98a={e98a}", f"e9d1={e9d1}",
            f"a18c={a18c}", f"a190={a190}", f"items={items}"]
    check(name, args, exp)


case("S1_press", 0x80, 0x14, tst=1, a3d=9)
case("S2_tab", 0x80, 0x14, a3d=9)
case("S3_tab_edge", 0x73, 0xf, a3d=9)
case("S4_tab_edge2", 0xae, 0x2e, a3d=9)
case("S5_scrollm", 10, 0x10a, a3d=2)
case("S6_scrollm_roll", 0x11, 0x12a, a3d=2)
case("S7_scrollm_noroll", 0x30, 0x11f, a3d=8)
case("S8_scrollp", 0xdf, 0x11a, a3d=0x1e)
case("S9_scrollp_roll", 0xe0, 0x129, a3d=0x1e)
case("S10_scrollp_edge23", 0xe6, 0x130, a3d=0x1d)
case("S11_scrollp_noroll", 0xe6, 0x130, a3d=0x1c)
case("S12_row0", 0x30, 0x40, a3d=9)
case("S13_row3", 0x30, 0x8f, a3d=0x2c)
case("S14_row5", 0xe9, 0xff, a3d=0x12)
case("S15_row_negold", 0x30, 0x40, a3d=0xf9)
case("S16_yes_hit", 0x140, 0x108, a3d=0x10, a18c=0x149)
case("S17_yes_zero_item", 0x140, 0x108, a3d=0x10, a18c=0x149,
     items=ZEROS)
case("S18_yes_out", 0x140, 0x108, a3d=0x22, a18c=0x149)
case("S19_yes_edge21", 0x140, 0x108, a3d=0x21, a18c=0x149)
case("S20_salir", 0x164, 0x10, a3d=5, a190=0x18c)
case("S21_salir2", 0x1a0, 0x14, a3d=5, a190=0x1c8)
case("S22_miss", 0x60, 0x160, a3d=0x20)
case("S23_miss2", 1, 1, a3d=1)
case("S24_row4", 0xf0, 0x114, a3d=0x1a)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeEquipCraftTouch")
