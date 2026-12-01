#!/usr/bin/env python3
"""Golden de forgeCrystalCraftTouch @ELF 0x3883c..0x389a6 (Ghidra
0x4883c).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_crystal_craft_touch). Cada caso compara el estado completo
y el LOG de rects (closePointToRect bl 0x22fac, caja inclusiva) contra
el binario (CLI 'shop fctouch').

Fuente: desensamblado capstone (docs/contract_shop.md §15 +
port/src/shop.h). Flujo @0x3883c: getTouchEvent bl 0x22e24 @0x38840
(tx = touch[0], ty = touch[4]); old_cur = *(u8*)0x10ea3d @0x3884e;
readyTouchPress bl 0x22d60 @0x38852 (touch[0x10] != 0 -> EXIT sin
rects @0x3885a-e). Rects en orden:
- tab (0xb4,0xf,0x3c,0x20) @0x38870: -> 0x10e98a=0x16, 0x10e9d1=3,
  checkCraftAlchemy bl 0x283b0 @0x388a2, cursor = 0 (strb r7 con r7 =
  resultado de readyTouchPress = 0 @0x388a6).
- scroll- (10,0x10a,0x28,0x28) @0x38888: cur -= 6; si (s8)nv < 0 ->
  cur = cur + 0x2a @0x388b4/e6.
- scroll+ (0xd7,0x10a,0x28,0x28) @0x388ca: cur += 6; si (s8)nv > 0x2f
  (cmp #0x2f, ble @0x388e2) -> cur = cur - 0x2a.
- 6 filas (0x14, 0x36+i*0x25, 0xdc, 0x21) i=0..5 @0x388fe: hit ->
  *(u8*)0x10ea3e = i (strb r6 @0x3890e); cursor = i + (s8)old_cur / 6
  * 6 (blx __divsi3 0x6e9b8 @0x38916, muls #6 @0x38920; division C
  trunca a cero); play(0x1b,0) bl 0x58a20 @0x389a4.
- YES (0x136, *(int*)0x1ec18c - 0x41, 100, 0x23) @0x38952: si (s8)cur
  > 0x2f (ldrsb @0x3895e, cmp #0x2f, bgt @0x38962) -> EXIT; si no
  setPopupType(0x15) bl 0x29e14 @0x38966 + play(0x1b, r1=[sp,#0xc] =
  0, ultimo resultado de fila) @0x389a4.
- salir (*(int*)0x1ec190 - 0x28, 0, 0x28, 0x28) @0x38982:
  setGamePlayStatus(4) bl 0x22850 @0x3898c + changeInGameMenu(0x1c,0)
  bl 0x2cbb0 @0x38994 + *(u8*)0x10ea3e = 4 @0x389a2 + play(0x1b,0).
closePointToRect @0x22fac 1:1: bx > x -> 0; x > bx+bw -> 0; by > y ->
0; truco de signo con (u32)(by+bh) vs (u32)y (adcs @0x22fcc) ->
inclusive por arriba; lsls/lsrs #0x18 @0x38fce..d0 -> u8 no-cero.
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


M32 = 0xffffffff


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


def u32(v):
    return v & M32


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def mirror_fctouch(tx, ty, tst, a3d, a3e, e98a, e9d1, a18c, a190):
    st = {"e98a": e98a, "e9d1": e9d1, "a3d": a3d, "a3e": a3e,
          "sps": 0, "status41": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0,
          "play": 0, "play_id": 0, "play_f": 0, "spt": 0, "spt_t": 0,
          "rects": []}
    R = st["rects"]
    old = a3d
    if tst != 0:
        return st
    if in_box(R, tx, ty, 0xb4, 0xf, 0x3c, 0x20):
        st["e98a"] = 0x16
        st["e9d1"] = 3
        st["a3d"] = 0
        return st
    if in_box(R, tx, ty, 10, 0x10a, 0x28, 0x28):
        cur = st["a3d"]
        nv = u8(cur - 6)
        st["a3d"] = nv
        if s8(nv) < 0:
            st["a3d"] = u8(cur + 0x2a)
        return st
    if in_box(R, tx, ty, 0xd7, 0x10a, 0x28, 0x28):
        cur = st["a3d"]
        nv = u8(cur + 6)
        st["a3d"] = nv
        if s8(nv) > 0x2f:
            st["a3d"] = u8(cur - 0x2a)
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
        if s8(st["a3d"]) > 0x2f:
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
    got = run_c("fctouch", list(args))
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


def case(name, tx, ty, tst=0, a3d=0, a3e=0, e98a=0, e9d1=0,
         a18c=320, a190=480):
    m = mirror_fctouch(tx, ty, tst, a3d, a3e, e98a, e9d1, a18c, a190)
    exp = {"e98a": m["e98a"], "e9d1": m["e9d1"], "a3d": m["a3d"],
           "a3e": m["a3e"], "sps": m["sps"], "status41": m["status41"],
           "cigm": m["cigm"], "play": m["play"], "play_id": m["play_id"],
           "play_f": m["play_f"], "spt": m["spt"], "spt_t": m["spt_t"],
           "rects": fmt_rects(m)}
    args = [f"tx={tx}", f"ty={ty}", f"tst={tst}", f"a3d={a3d}",
            f"a3e={a3e}", f"e98a={e98a}", f"e9d1={e9d1}",
            f"a18c={a18c}", f"a190={a190}"]
    check(name, args, exp)


case("S1_press", 0xc0, 0x14, tst=1, a3d=9)
case("S2_tab", 0xc0, 0x14, a3d=9)
case("S3_tab_edge", 0xb4, 0xf, a3d=9)
case("S4_tab_edge2", 0xef, 0x2e, a3d=9)
case("S5_scrollm", 10, 0x10a, a3d=2)
case("S6_scrollm_roll", 0x11, 0x12a, a3d=2)
case("S7_scrollm_noroll", 0x30, 0x11f, a3d=8)
case("S8_scrollp", 0xdf, 0x11a, a3d=0x2a)
case("S9_scrollp_roll", 0xe0, 0x129, a3d=0x2a)
case("S10_scrollp_noroll", 0xe6, 0x130, a3d=0x20)
case("S11_row0", 0x30, 0x40, a3d=9)
case("S12_row3", 0x30, 0x8f, a3d=0x2c)
case("S13_row5", 0xe9, 0xff, a3d=0x12)
case("S14_row_negold", 0x30, 0x40, a3d=0xf9)
case("S15_yes_hit", 0x140, 0x108, a3d=0x10, a18c=0x149)
case("S16_yes_out", 0x140, 0x108, a3d=0x30, a18c=0x149)
case("S17_yes_out2", 0x140, 0x108, a3d=0x7f, a18c=0x149)
case("S18_salir", 0x164, 0x10, a3d=5, a190=0x18c)
case("S19_salir2", 0x1a0, 0x14, a3d=5, a190=0x1c8)
case("S20_miss", 0x60, 0x160, a3d=0x33)
case("S21_miss2", 1, 1, a3d=1)
case("S22_yes_negcur", 0x140, 0x108, a3d=0x80, a18c=0x149)
case("S23_row4", 0xf0, 0x114, a3d=0x1a)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeCrystalCraftTouch")
