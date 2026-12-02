#!/usr/bin/env python3
"""Golden de forgeEnchantKey @ELF 0x37d68..0x37ef6 (Ghidra 0x47d68).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_enchant_key). Cada caso compara el estado completo contra
el binario (CLI 'shop enckey').

Fuente: desensamblado capstone + literales GOT (pool 0x37efc..0x37f3c;
slots 0x79254->0x1066f8 bkey, 0x79258->0x1066f4 keycode,
0x796fc->0x10ea3d, 0x79760->0x10e9d0, 0x79834->0x11cc42,
0x79734->0x10ea54, 0x79838->0x106754, 0x796f8->0x10ea40,
0x796e4->0x10ea92, 0x795c0->0x11e872, 0x796f0->0x10ea3e,
0x792e8->0x123b4a, 0x792f8->0x123b48, 0x792e4->0x123b49).

Gate: *(u8*)0x1066f8 == 0 -> EXIT @0x37d74-7a. kc = *(int*)0x1066f4
@0x37d80. Dispatch:
- -1/0x32 @0x37db4/0x37d9a-c: *(u8*)0x10ea3d = 0 (b 0x37e1c -> movs
  r2,#0; strb @0x37dca).
- -2/0x38 @0x37db8: guard *(u8*)0x10e9d0 > 0x7f -> EXIT @0x37dbc-c2;
  si no *(u8*)0x10ea3d = 1 (movs r2,#1; strb @0x37dc6-ca).
- -5/0x35 @0x37dce: r4 = (s8)*(u8*)0x10ea3d (ldrsb @0x37dd4).
  r4 != 1 -> getItemList(0xe) bl 0x643b4 @0x37e38 + setPopupType(0x13)
  bl 0x29e14 @0x37e3e. r4 == 1: canISave() bl 0x34614 @0x37dda; 0 ->
  setPopupInfo(0,-1,0x7637a,0xf03300,-1,r4) bl 0x2b334 @0x37e30
  ([sp]=-1, [sp,4]=r4). Guard 0x10e9d0 > 0x7f -> EXIT @0x37de6-ec.
  Guard (s8)item[0xc] > 0xe (ldrb +0xc @0x37df2, sxtb @0x37df4-6) ->
  setPopupInfo(0,-1,0x76355,0xf03300,-1,r4) @0x37dfc-e2a (msg = 0x37e06
  + W@0x37f10 0x3e54f). Si no: setPopupType(0x14) bl 0x29e14 @0x37e0e +
  *(u16*)0x10ea54 = 0x84 (strh @0x37e14-18) + *(u8*)0x106754 = 0 (via
  0x37e1a slot 0x79838; strb @0x37dca).
- 0x30/-0x10 @0x37e44: state = (s8)*(u8*)0x10ea40 (ldrb+sxtb
  @0x37e48-4c). state==1 @0x37e52: slot = (s8)*(u8*)0x10ea92 (ldrsb
  @0x37e5c); dest = 0x11e872 + slot*0x6a (muls @0x37e60; adds
  @0x37e66); setItem(dest, (s16)item[0], (s8)item[0x12]) bl 0x64230
  @0x37e74; memcpy(dest, 0x11cc42, 0x6a) blx 0x1ad04 @0x37e88;
  changeInGameMenu(state, state) bl 0x2cbb0 @0x37e90 (adds r1,r6; adds
  r0,r6); *(u8*)0x10ea3e = *(u8*)0x10ea92 (ldrb/strb @0x37e9a-c).
  state==2 @0x37ea4: idx = searchEmptyIdx(0x123b4a, (s8)*0x123b48) bl
  0x627ae @0x37eb2; dest = 0x123b4a + idx*0x6a; setItem @0x37ecc;
  memcpy @0x37ed6; (*(u8*)0x123b49)++ @0x37ee2-6; changeInGameMenu(2,1)
  bl 0x2cbb0 @0x37ee8. state otro: sin Item/memcpy. En TODOS: play
  comun play(0x1c, 0) bl 0x58a20 @0x37ef0.

searchEmptyIdx (harness del CLI, 1:1 del asm @0x627ae-0x627d6):
primer idx en 0..(s8)flag-1 con (s16)id < 0; si no hay, -1.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

SUF = {"cigm": ["", "_s", "_i"],
       "play": ["", "_id", "_f"],
       "spif": ["", "_a", "_msg", "_c", "_d", "_e"],
       "gil": ["", "_n"],
       "sit": ["", "_id", "_col"],
       "sei": ["", "_flag", "_ret"],
       "cis": ["", "_v"],
       "spt": ["", "_t"]}


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xff


def s16(v):
    return v - 65536 if v > 32767 else v


def rid(rec):
    """id u16 del record (ldrsh [base]): rec[0] | rec[1]<<8."""
    return s16((rec[0] & 0xFF) | ((rec[1] & 0xFF) << 8))


def search_empty_idx(ids, flag):
    for idx in range(s8(u8(flag))):
        if ids[idx] < 0:
            return idx
    return -1


def mirror_enckey(bkey, kc, a3d, a3e, e9d0, a40, a92, b48, cis,
                  item, equip, inv):
    """item/equip/inv: listas de records 0x6a (id, color)."""
    st = {"a3d": a3d, "a3e": a3e, "e9d0": e9d0, "a40": a40, "a92": a92,
          "e954": 0, "g754": 0, "b49": 0, "sps": 0, "status41": 0,
          "cigm": 0, "cigm_s": 0, "cigm_i": 0, "play": 0, "play_id": 0,
          "play_f": 0, "spt": 0, "spt_t": 0, "spif": 0, "spif_msg": 0,
          "gil": 0, "gil_n": 0, "sit": 0, "sit_id": 0, "sit_col": 0,
          "sit_at": "", "sei": 0, "sei_flag": 0, "sei_ret": 0,
          "cis": 0, "cis_v": cis}
    st["eq"] = [rid(e) for e in equip]
    st["iv"] = [rid(i) for i in inv]
    if bkey == 0:
        return st
    if kc in (-1, 0x32):
        st["a3d"] = 0
        return st
    if kc in (-2, 0x38):
        if e9d0 > 0x7f:
            return st
        st["a3d"] = 1
        return st
    if kc in (-5, 0x35):
        r4 = s8(a3d)
        if r4 != 1:
            st["gil"] += 1
            st["gil_n"] = 0xE
            st["spt"] += 1
            st["spt_t"] = 0x13
            return st
        st["cis"] += 1
        st["cis_v"] = cis
        if cis == 0:
            st["spif"] += 1
            st["spif_msg"] = 0x7637A
            return st
        if e9d0 > 0x7f:
            return st
        if item and s8(item[0xC]) > 0xE:
            st["spif"] += 1
            st["spif_msg"] = 0x76355
            return st
        st["spt"] += 1
        st["spt_t"] = 0x14
        st["e954"] = 0x84
        st["g754"] = 0
        return st
    if kc in (0x30, -0x10):
        state = s8(a40)
        if state == 1:
            slot = s8(a92)
            st["sit"] += 1
            st["sit_id"] = rid(item) if item else 0
            st["sit_col"] = s8(item[0x12]) if item else 0
            st["sit_at"] = "e%d" % (slot * 0x6A)
            if item:
                equip[slot] = list(item)
                st["eq"] = [rid(e) for e in equip]
            st["cigm"] += 1
            st["cigm_s"] = state
            st["cigm_i"] = state
            st["a3e"] = u8(a92)
        elif state == 2:
            ids = [rid(i) for i in inv]
            idx = search_empty_idx(ids, b48)
            st["sei"] += 1
            st["sei_flag"] = s8(b48)
            st["sei_ret"] = idx
            st["sit"] += 1
            st["sit_id"] = rid(item) if item else 0
            st["sit_col"] = s8(item[0x12]) if item else 0
            st["sit_at"] = "i%d" % (idx * 0x6A)
            if item and idx >= 0:
                inv[idx] = list(item)
                st["iv"] = [rid(i) for i in inv]
            st["b49"] = 1
            st["cigm"] += 1
            st["cigm_s"] = 2
            st["cigm_i"] = 1
        st["play"] += 1
        st["play_id"] = 0x1C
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
            if k == "sit":
                parts = v.split(",")
                tail = parts[-1].split("@")
                got["sit"] = parts[0]
                got["sit_id"] = parts[1]
                got["sit_col"] = tail[0]
                got["sit_at"] = tail[1] if len(tail) > 1 else ""
                continue
            if "," in v:
                parts = v.split(",")
                suf = SUF.get(k, ["", "_2", "_3"])
                for sf, pv in zip(suf, parts):
                    got[k + sf] = pv
            else:
                got[k] = v
        if toks and toks[0].startswith("eq="):
            got["eq"] = toks[0][3:].split(",")
        if toks and toks[0].startswith("iv="):
            got["iv"] = toks[0][3:].split(",")
    return got


FAILS = []


def check(name, args, exp):
    got = run_c("enckey", list(args))
    for k, e in exp.items():
        if k in ("eq", "iv"):
            n = 0x10 if k == "eq" else 0x20
            e = list(e) + [0] * (n - len(e))
            a = [int(x) for x in got.get(k, [])]
            if e != a:
                FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
            continue
        if k == "sit_at":
            a = got.get(k, "")
            if e != a:
                FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
            continue
        a = int(got.get(k, "-999999"))
        if e != a:
            FAILS.append(f"{name}: {k} esperado {e} obtenido {a}")
    print(f"S {name}: " + " ".join(f"{k}={v}" for k, v in exp.items()))


def mkrec(iid, color=0):
    """Record 0x6a desde (id u16, color s8): id en [0],[1] y color
    en [0x12]; el resto 0."""
    b = [0] * 0x6A
    b[0] = iid & 0xFF
    b[1] = (iid >> 8) & 0xFF
    b[0x12] = color & 0xFF
    return b


def case(name, bkey, kc, a3d=0, a3e=0, e9d0=0, a40=0, a92=0, b48=0,
         cis=1, item=None, equip=None, inv=None):
    item = item or []
    equip_s = equip or [[0, 0]] * 0x10
    inv_s = inv or [[0, 0]] * 0x20
    equip = [mkrec(e[0], e[1]) for e in equip_s]
    inv = [mkrec(i[0], i[1]) for i in inv_s]
    m = mirror_enckey(bkey, kc, a3d, a3e, e9d0, a40, a92, b48, cis,
                      item, [list(e) for e in equip],
                      [list(i) for i in inv])
    exp = {"a3d": m["a3d"], "a3e": m["a3e"], "e9d0": m["e9d0"],
           "a40": m["a40"], "a92": m["a92"], "e954": m["e954"],
           "g754": m["g754"], "b49": m["b49"], "sps": m["sps"],
           "status41": m["status41"], "cigm": m["cigm"],
           "play": m["play"], "play_id": m["play_id"],
           "play_f": m["play_f"], "spt": m["spt"], "spt_t": m["spt_t"],
           "spif": m["spif"], "spif_msg": m["spif_msg"],
           "gil": m["gil"], "gil_n": m["gil_n"], "sit": m["sit"],
           "sit_id": m["sit_id"], "sit_col": m["sit_col"],
           "sit_at": m["sit_at"], "sei": m["sei"],
           "sei_flag": m["sei_flag"], "sei_ret": m["sei_ret"],
           "cis": m["cis"], "cis_v": m["cis_v"],
           "eq": m["eq"], "iv": m["iv"]}
    args = [f"bkey={bkey}", f"kc={kc}", f"a3d={a3d}", f"a3e={a3e}",
            f"e9d0={e9d0}", f"a40={a40}", f"a92={a92}", f"b48={b48}",
            f"cis={cis}"]
    if item:
        args.append("item=" + ",".join(str(b) for b in item))
    if any(e[0] or e[1] for e in equip_s):
        args.append("equip=" +
                    ",".join(f"{e[0]}:{e[1]}" for e in equip_s))
    if any(i[0] != -1 or i[1] for i in inv_s):
        args.append("inv=" + ",".join(f"{i[0]}:{i[1]}" for i in inv_s))
    check(name, args, exp)


def mkitem(iid, color, plus12):
    b = [0] * 0x6A
    b[0] = iid & 0xFF
    b[1] = (iid >> 8) & 0xFF
    b[0xC] = color & 0xFF
    b[0x12] = plus12 & 0xFF
    return b


case("S1_gate0", 0, 0x35, a3d=1)
case("S2_m1", 1, -1, a3d=5)
case("S3_0x32", 1, 0x32, a3d=0x15)
case("S4_m2", 1, -2, a3d=9, e9d0=3)
case("S5_0x38", 1, 0x38, a3d=9, e9d0=0x7f)
case("S6_m2_guard", 1, -2, a3d=9, e9d0=0x80)
case("S7_35_notready", 1, 0x35, a3d=0)
case("S8_m5_notready", 1, -5, a3d=0xFE)
case("S9_35_nosave", 1, 0x35, a3d=1, cis=0)
case("S10_m5_nosave", 1, -5, a3d=1, cis=0)
case("S11_35_coreano", 1, 0x35, a3d=1, cis=1,
     item=mkitem(0x100, 0x0F, 3))
case("S12_35_ok", 1, -5, a3d=1, cis=1, e9d0=4,
     item=mkitem(0x100, 0x05, 3))
case("S13_35_ok_noe9d0", 1, 0x35, a3d=1, cis=1,
     item=mkitem(0x100, 0x0E, 3))
case("S14_35_cis_guard", 1, 0x35, a3d=1, cis=1, e9d0=0x81,
     item=mkitem(0x100, 0x05, 3))
case("S15_kc30_s1", 1, 0x30, a40=1, a92=3, a3e=7,
     item=mkitem(0x307, 0, 9), equip=[[1, 0], [2, 1], [3, 2], [4, 3]])
case("S16_kc30_m10_s1", 1, -0x10, a40=1, a92=0, a3e=2,
     item=mkitem(0x307, 0, 9), equip=[[1, 0], [2, 1]])
case("S17_kc30_s2", 1, 0x30, a40=2, b48=3, e9d0=1,
     item=mkitem(0x307, 0, 9), inv=[[100, 0], [-1, 0], [200, 1]])
case("S18_kc30_s2_2nd", 1, -0x10, a40=2, b48=3,
     item=mkitem(0x307, 0, 9),
     inv=[[100, 0], [200, 1], [-1, 0], [-1, 0]])
case("S19_kc30_s0", 1, 0x30, a40=0, a92=5, item=mkitem(1, 2, 3))
case("S20_kc30_s3", 1, 0x30, a40=3, a92=1, item=mkitem(1, 2, 3))
case("S21_unknown", 1, 0x07, a3d=3)
case("S22_kc31", 1, 0x31, a3d=3)
case("S23_kc33", 1, 0x33, a3d=3)
case("S24_kc34", 1, 0x34, a3d=3)
case("S25_kc36", 1, 0x36, a3d=3)
case("S26_kc37", 1, 0x37, a3d=3)
case("S27_m3", 1, -3, a3d=3)
case("S28_m4", 1, -4, a3d=3)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeEnchantKey")
