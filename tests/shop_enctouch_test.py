#!/usr/bin/env python3
"""Golden de forgeEnchantTouch @ELF 0x37f40..0x380ea (Ghidra 0x47f40).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_forge_enchant_touch). Cada caso compara el estado completo
contra el binario (CLI 'shop enctouch').

Fuente: desensamblado capstone + literales GOT (pool 0x380ec..0x3813c;
slots 0x79210->0x1ec188 ds_split, 0x79214->0x1ec184 ccp_ybase,
0x791f8->0x1ec190 ds_w, 0x79200->0x1ec18c ds_h, 0x79760->0x10e9d0,
0x79834->0x11cc42, 0x79734->0x10ea54, 0x79838->0x106754,
0x796f8->0x10ea40, 0x796e4->0x10ea92, 0x795c0->0x11e872,
0x796f0->0x10ea3e, 0x792e8->0x123b4a, 0x792f8->0x123b48,
0x792e4->0x123b49).

touch = getTouchEvent() bl 0x22e24 @0x37f44 (tx=[r4], ty=[r4,#4]);
readyTouchPress bl 0x22d60 @0x37f4e != 0 -> EXIT sin rects. Rects
closePointToRect bl 0x22fac (INCLUSIVA, mismo truco de signo que
touch_in_box):
- Rect1 @0x37f7c: (tx, ty, *ds_split - 0x62, *ccp_ybase - 0xe,
  0xc4, 0x25). Hit -> getItemList(0xe) @0x37f86 + setPopupType(0x13)
  @0x37f8c.
- Rect2 @0x37faa: (tx, ty, *ds_split + 0x51, *ccp_ybase - 0x46,
  0x8c, 0x1e). Hit -> canISave() @0x37fb2; 0 -> setPopupInfo(0,-1,
  0x7637a,0xf03300,-1,1) @0x3800c. Guard 0x10e9d0 > 0x7f -> EXIT.
  Guard (s8)item[0xc] > 0xe -> setPopupInfo(0,-1,0x76387,0xf03300,
  -1,1) (msg = 0x37fe0 + W@0x38100). Si no: setPopupType(0x14)
  @0x37fe8 + *(u16*)0x10ea54 = 0x84 @0x37ff2 + *(u8*)0x106754 = 0
  (strb r7=0) @0x37ff8.
- Rect3 @0x38030: (tx, ty, *ds_w - 0x24, *ccp_ybase - (*ds_h >> 1) + 4,
  0x1f, 0x1f). Miss -> EXIT sin play. Hit -> manejo state 1/2 igual
  que la Key (confirm comun @0x38038..0x380e0) -> play(0x1c, 0)
  bl 0x58a20 @0x380e4.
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


def u32(v):
    return v & 0xFFFFFFFF


def search_empty_idx(ids, flag):
    for idx in range(s8(u8(flag))):
        if ids[idx] < 0:
            return idx
    return -1


def mirror_enctouch(tx, ty, tst, split, ybase, w, h, a3d, a3e, e9d0,
                    a40, a92, b48, cis, item, equip, inv):
    st = {"a3d": a3d, "a3e": a3e, "e9d0": e9d0, "a40": a40, "a92": a92,
          "e954": 0, "g754": 0, "b49": 0, "cigm": 0, "cigm_s": 0,
          "cigm_i": 0, "play": 0, "play_id": 0, "play_f": 0, "spt": 0,
          "spt_t": 0, "spif": 0, "spif_msg": 0, "gil": 0, "gil_n": 0,
          "sit": 0, "sit_id": 0, "sit_col": 0, "sit_at": "", "sei": 0,
          "sei_flag": 0, "sei_ret": 0, "cis": 0, "cis_v": cis,
          "rects": []}
    st["eq"] = [rid(e) for e in equip]
    st["iv"] = [rid(i) for i in inv]
    if tst != 0:
        return st
    r1 = (split - 0x62, ybase - 0xE, 0xC4, 0x25)
    r2 = (split + 0x51, ybase - 0x46, 0x8C, 0x1E)
    r3 = (w - 0x24, ybase - (h >> 1) + 4, 0x1F, 0x1F)
                                            # asrs #1 @0x38024 (shift
                                            # aritmetico, floor)
    st["rects"].append(r1)
    if in_box(tx, ty, *r1):
        st["gil"] += 1
        st["gil_n"] = 0xE
        st["spt"] += 1
        st["spt_t"] = 0x13
        return st
    st["rects"].append(r2)
    if in_box(tx, ty, *r2):
        st["cis"] += 1
        st["cis_v"] = cis
        if cis == 0:
            st["spif"] += 1
            st["spif_msg"] = 0x7637A
            return st
        if e9d0 > 0x7F:
            return st
        if item and s8(item[0xC]) > 0xE:
            st["spif"] += 1
            st["spif_msg"] = 0x76387
            return st
        st["spt"] += 1
        st["spt_t"] = 0x14
        st["e954"] = 0x84
        st["g754"] = 0
        return st
    st["rects"].append(r3)
    if not in_box(tx, ty, *r3):
        return st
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
        if toks and toks[0].startswith("rects="):
            rv = toks[0][6:]
            got["rects"] = rv.split(";")[1:] if ";" in rv else []
    return got


FAILS = []


def check(name, args, exp):
    got = run_c("enctouch", list(args))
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


def case(name, tx, ty, tst=0, split=0, ybase=0, w=0, h=0, a3d=0,
         a3e=0, e9d0=0, a40=0, a92=0, b48=0, cis=1, item=None,
         equip=None, inv=None):
    item = item or []
    equip_s = equip or [[0, 0]] * 0x10
    inv_s = inv or [[0, 0]] * 0x20
    equip = [mkrec(e[0], e[1]) for e in equip_s]
    inv = [mkrec(i[0], i[1]) for i in inv_s]
    m = mirror_enctouch(tx, ty, tst, split, ybase, w, h, a3d, a3e,
                        e9d0, a40, a92, b48, cis, item, equip, inv)
    exp = {"a3d": m["a3d"], "a3e": m["a3e"], "e9d0": m["e9d0"],
           "a40": m["a40"], "a92": m["a92"], "e954": m["e954"],
           "g754": m["g754"], "b49": m["b49"], "cigm": m["cigm"],
           "play": m["play"], "play_id": m["play_id"],
           "play_f": m["play_f"], "spt": m["spt"], "spt_t": m["spt_t"],
           "spif": m["spif"], "spif_msg": m["spif_msg"],
           "gil": m["gil"], "gil_n": m["gil_n"], "sit": m["sit"],
           "sit_id": m["sit_id"], "sit_col": m["sit_col"],
           "sit_at": m["sit_at"], "sei": m["sei"],
           "sei_flag": m["sei_flag"], "sei_ret": m["sei_ret"],
           "cis": m["cis"], "cis_v": m["cis_v"],
           "eq": m["eq"], "iv": m["iv"], "rects": m["rects"]}
    args = [f"tx={tx}", f"ty={ty}", f"tst={tst}", f"split={split}",
            f"ybase={ybase}", f"a190={w}", f"a18c={h}", f"a3d={a3d}",
            f"a3e={a3e}", f"e9d0={e9d0}", f"a40={a40}", f"a92={a92}",
            f"b48={b48}", f"cis={cis}"]
    if item:
        args.append("item=" + ",".join(str(b) for b in item))
    if equip_s != [[0, 0]] * 0x10:
        args.append("equip=" +
                    ",".join(f"{e[0]}:{e[1]}" for e in equip_s))
    if inv_s != [[0, 0]] * 0x20:
        args.append("inv=" + ",".join(f"{i[0]}:{i[1]}" for i in inv_s))
    check(name, args, exp)


def mkitem(iid, color, plus12):
    b = [0] * 0x6A
    b[0] = iid & 0xFF
    b[1] = (iid >> 8) & 0xFF
    b[0xC] = color & 0xFF
    b[0x12] = plus12 & 0xFF
    return b


def mkrec(iid, color=0):
    b = [0] * 0x6A
    b[0] = iid & 0xFF
    b[1] = (iid >> 8) & 0xFF
    b[0x12] = color & 0xFF
    return b


SPLIT = 120
YBASE = 30
W = 480
H = 240
R1 = (SPLIT - 0x62, YBASE - 0xE, 0xC4, 0x25)
R2 = (SPLIT + 0x51, YBASE - 0x46, 0x8C, 0x1E)
R3 = (W - 0x24, YBASE - (H >> 1) + 4, 0x1F, 0x1F)

case("S1_tst", 100, 20, tst=1, split=SPLIT, ybase=YBASE, w=W, h=H)
case("S2_rect1", SPLIT - 0x62 + 5, YBASE - 0xE + 5, split=SPLIT,
     ybase=YBASE, w=W, h=H)
case("S3_rect1_edge", R1[0] + R1[2], R1[1] + R1[3], split=SPLIT,
     ybase=YBASE, w=W, h=H)
case("S4_miss_all", 5, 5, split=SPLIT, ybase=YBASE, w=W, h=H)
case("S5_miss_all2", R1[0] - 1, R1[1], split=SPLIT, ybase=YBASE,
     w=W, h=H)
case("S6_rect2_nosave", R2[0] + 5, R2[1] + 5, split=SPLIT,
     ybase=YBASE, w=W, h=H, cis=0)
case("S7_rect2_guard", R2[0] + 5, R2[1] + 5, split=SPLIT,
     ybase=YBASE, w=W, h=H, cis=1, e9d0=0x80)
case("S8_rect2_coreano", R2[0] + 5, R2[1] + 5, split=SPLIT,
     ybase=YBASE, w=W, h=H, cis=1, e9d0=1,
     item=mkitem(0x100, 0x20, 3))
case("S9_rect2_ok", R2[0] + 5, R2[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, cis=1, e9d0=1, item=mkitem(0x100, 0x05, 3))
case("S10_rect2_edge", R2[0] + R2[2], R2[1] + R2[3], split=SPLIT,
     ybase=YBASE, w=W, h=H, cis=1)
case("S11_rect3_miss", R3[0] - 1, R3[1], split=SPLIT, ybase=YBASE,
     w=W, h=H, a40=1, a92=2)
case("S12_rect3_s1", R3[0] + 5, R3[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, a40=1, a92=2, a3e=6, item=mkitem(0x307, 0, 9),
     equip=[[1, 0], [2, 1], [3, 2]])
case("S13_rect3_s2", R3[0] + 5, R3[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, a40=2, b48=2, item=mkitem(0x307, 0, 9),
     inv=[[100, 0], [-1, 0]])
case("S14_rect3_s0", R3[0] + 5, R3[1] + 5, split=SPLIT, ybase=YBASE,
     w=W, h=H, a40=0, item=mkitem(0x307, 0, 9))
case("S15_rect3_s2_nospace", R3[0] + 5, R3[1] + 5, split=SPLIT,
     ybase=YBASE, w=W, h=H, a40=2, b48=1, inv=[[100, 0]])
case("S16_r1_ybound", R1[0] + 5, R1[1] + R1[3] + 1, split=SPLIT,
     ybase=YBASE, w=W, h=H)
case("S17_rect1_neg", 0, 0, split=0x62, ybase=0xE, w=W, h=H)
case("S18_rect3_h0", R3[0] + 5, 4, split=SPLIT, ybase=0, w=W, h=0,
     a40=2, b48=1, item=mkitem(0x307, 0, 9), inv=[[-1, 0]])

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK forgeEnchantTouch")
