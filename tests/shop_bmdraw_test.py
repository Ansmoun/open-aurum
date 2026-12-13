#!/usr/bin/env python3
"""Golden de drawBuyMultiItemPopup @ELF 0x2884c..0x28a82 (Ghidra
0x3884c, u104).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_buy_multi). Cada caso compara la linea inv= (log de
hooks, tokens en orden de llamada: U=drawGameUIBox bl 0x61670,
W=drawGameUIWidthBox bl 0x61964, A=drawImageAlphabet bl 0x60998 (via
drawOkPopupBox bl 0x28580 @0x28886, u102), c=GRP_SetColor bl 0x69228,
d=GL_DrawString bl 0x6c414, I=GRP_DrawImage bl 0x6964a, J=
GRP_DrawSubImage bl 0x69618, f=GRP_FillBox bl 0x69370, s=GRP_SetScale
bl 0x69240, X=GL_DrawSubImageEX bl 0x69668), el ops= (fop de ds_str
con los strings reales), los contadores + noff (offset del strcpy,
id*0x2d) + namebuf y el sync c944 = c938 @0x28874-76 contra el binario
(CLI 'shop bmdraw').

Fuente: desensamblado capstone (port/src/shop.c u104). Companion de
drawSellMultiItemPopup (u103) con 4 DIFERENCIAS:
- SYNC + fuente del id: c944 = c938 @0x28874-76; id = (s16)
  ids[(s8)a4f] @0x2887a-aa (ids = *(int*)0x11c938, cursor *(u8*)
  0x10ea4f; la venta usaba rec = *(0x10ea58) @0x28632).
- GRP_DrawImage(*(assets+0x8c), split, ybase-0x41, 0, 1) @0x288e6
  (subs #0x41 @0x288d8: como u101 delete; la venta usa -0x3e
  @0x28656).
- Mensaje "KEY_STR_197" @0xb841c (GOT 0x7963c, addend REL;
  obj.STR_BUY_ITEM_HOW_MANY) en vez de "KEY_STR_199" @0xb83dc.
- Cola de precio: etiqueta "Price" @0x75c1f (W 0x4d1cf + pc 0x28a50)
  @0x28a4e en vez de "%s: %d" @0x75b1f; price = price_table[id]
  (r2 = *(GOT 0x79640) -> 0xed414 @0x28a5c; lsls id<<2 @0x28a60; ldr
  [r1,r2] @0x28a62: patron buy_multi_cap u99) en vez de
  getItemSellPrice(rec) bl 0x63b4c; total = price * (s16)qty (muls
  @0x28a6c).

Contadores: gds cuenta los 3 GL_DrawString directos de namebuf
(nombre, qty y precio; los de KEY_STR_197 y "Price" van por ds_str ->
fds + ops=).

Sustituciones documentadas (mismo criterio u99/u100/u101/u103): ids
NULL -> id 0 (el original desreferenciaria 0x11c938 @0x28884);
price_table NULL o id < 0 -> precio 0 (u99 @0x2c0b8). ids negativos
indexarian namebase-0x2d (OOB del original): solo id >= 0. Tipos de
itemdb > 0x3f indexarian sprtab fuera del buffer del CLI: solo db[+8]
0..0x3f.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

M32 = 0xFFFFFFFF


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 65536 if v > 32767 else v


def hx(v):
    return format(v & M32, "x")


def dbget(db, i):
    return db.get(i, 0) if isinstance(db, dict) else (db[i] if i < len(db) else 0)


def mirror_bmdraw(split, ybase, ids, a4f, qty, ptbl, a44, a8c, a70,
                  a74, a68, a6c, db, spt, names):
    idv = s16(ids[s8(a4f)]) if ids else 0
                                            # ldrh @0x28884 + (s16)
                                            # @0x288a6-aa; ids NULL -> 0
    qty = s16(qty)
    price = ptbl[idv] if (ptbl is not None and 0 <= idv < len(ptbl)) \
        else 0                              # ldr [r1,r2] @0x28a62 (u99)
    spr = spt[s8(dbget(db, idv * 9 + 8))]
    row = 0x12 * s8(dbget(db, idv * 9 + 3))
    inv = []
    ops = []

    ox = split - 0x78
    oy = ybase - 0x5A
    inv.append("U%d,%d,240,180,0,1" % (ox, oy))
                                            # drawOkPopupBox bl 0x28580
                                            # @0x28886 (u102): UIBox(ox,
                                            # oy, 0xf0, 0xb4, 0, 1)
    inv.append("W%d,%d,80,0,16" % (split - 0x28, oy + 0x93))
                                            # WidthBox(split-0x28,
                                            # oy+0x93, 0x50, 0, 0x10)
    inv.append("s0")                        # SetScale(0)
    inv.append("A%d,%d" % (split, oy + 0x97))
                                            # ImageAlphabet("OK",
                                            # split, oy+0x97, 1,0,1,0,0)
    inv.append("I%d,%d,%d,0,1" % (a44, split + 0x5F, ybase - 0x52))
                                            # bl 0x6964a @0x2889c
    inv.append("c16777215")                 # literal @0x28aa0 @0x288a2
    inv.append("d%d,%d" % (split, ybase - 0x53))
                                            # strcpy @0x288be + bl
                                            # 0x6c414 @0x288cc
    inv.append("I%d,%d,%d,0,1" % (a8c, split, ybase - 0x41))
                                            # subs #0x41 @0x288d8 (u103:
                                            # -0x3e)
    inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split, ybase - 0x3C,
                                             spr, row))
                                            # bl 0x69618 @0x28922
    inv.append("c16777215")                 # literal @0x28aa0 @0x28928
    inv.append("d%d,%d" % (split, ybase - 0x19))
    ops.append("d:KEY_STR_197,%s,%s,1;" % (hx(split),
                                           hx(ybase - 0x19)))
                                            # GOT 0x7963c @0x2892e-4
    inv.append("c0")                        # movs r0,#0 @0x2893c
    inv.append("f%d,%d,50,14,1,2" % (split, ybase))
                                            # bl 0x69370 @0x28950
    inv.append("c16777215")                 # literal @0x28aa0 @0x28956
    inv.append("d%d,%d" % (split, ybase + 6))
                                            # sprintf "%d" @0x74e30 con
                                            # qty @0x2896e; bl 0x6c414
                                            # @0x2897c
    for dx, dy, w, h, img in ((split - 0x32, ybase, 0x23, 0x2E, a70),
                              (split + 0x32, ybase, 0x23, 0x2E, a74),
                              (split, ybase - 0xC, 0x2E, 0x23, a68),
                              (split, ybase + 0xE, 0x2E, 0x23, a6c)):
        inv.append("s-7")
        inv.append("X%d,%d,%d,%d,%d,0,0,1,7,1" % (dx, dy, w, h, img))
                                            # bl 0x69668
                                            # @0x289a4/cc/f4/0x28a1c

    y2 = ybase + 0x1A                       # adds r6,#0x1a @0x28a2c
    inv.append("c%d" % 0x1A1C2F)            # literal @0x28ac4 @0x28a22
    inv.append("f%d,%d,140,14,1,2" % (split, y2))
                                            # bl 0x69370 @0x28a38
    inv.append("c%d" % 0xA8BBF8)            # literal @0x28ac8 @0x28a3e
    inv.append("d%d,%d" % (split - 0x3C, y2))
                                            # "Price" @0x75c1f
                                            # @0x28a4a-4e, f=0
    ops.append("d:Price,%s,%s,0;" % (hx(split - 0x3C), hx(y2)))
    inv.append("c%d" % 0xF8D60B)            # literal @0x28ad0 @0x28a54
    inv.append("d%d,%d" % (split + 0x3C, y2))
                                            # sprintf price*qty (muls
                                            # @0x28a6c); bl 0x6c414
                                            # @0x28a7c

    name = names[idv] if 0 <= idv < len(names) else ""
    noff = idv * 0x2D
    namebuf = str(price * qty)

    return {
        "inv": ";".join(inv),
        "ops": "".join(ops),
        "gdi5": 2,
        "gsi9": 1,
        "gsx": 4,
        "gsc": 7,
        "gfb": 2,
        "gss": 5,
        "fds": 2,
        "gds": 3,
        "gia": 1,
        "dgx": 1,
        "dgw": 1,
        "noff": noff,
        "name": name,
        "namebuf": namebuf,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "bmdraw"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        if line.startswith("inv="):
            got["inv"] = line[4:]
        elif line.startswith("ops="):
            got["ops"] = line[4:]
        elif line.startswith("gdi5="):
            counters, _, namebuf = line.partition("namebuf=")
            got["namebuf"] = namebuf
            for tok in counters.split():
                k, _, v = tok.partition("=")
                got[k] = int(v)
        elif line.startswith("c938="):
            got["c938"] = int(line[5:])
        elif line.startswith("c944="):
            got["c944"] = int(line[5:])
    return got


CASES = []


def case(name, **kw):
    kw.setdefault("split", 200)
    kw.setdefault("ybase", 300)
    kw.setdefault("ids", [5, 7, 9])
    kw.setdefault("a4f", 2)
    kw.setdefault("qty", 3)
    kw.setdefault("ptbl", [100, 250, 300, 70])
    kw.setdefault("a44", 0x111)
    kw.setdefault("a8c", 0x222)
    kw.setdefault("a70", 0x61)
    kw.setdefault("a74", 0x6B)
    kw.setdefault("a68", 0x59)
    kw.setdefault("a6c", 0x5E)
    kw.setdefault("db", {})
    kw.setdefault("spt", [10, 20, 30, 40, 50, 60, 70])
    kw.setdefault("names", ["Ab1", "Ab2", "Ab3", "Ab4", "Ab5", "Ab6",
                            "Ab7", "Ab8"])
    CASES.append((name, kw))


def main():
    case("basic")
    case("a4f0_id0", a4f=0)
    case("noids", ids=None, a4f=3)
                                            # ids NULL -> id 0
                                            # (sustitucion u104)
    case("ptbl_out", ptbl=[100], a4f=2)
                                            # id >= len(ptbl) -> precio 0
    case("noptbl", ptbl=None)
                                            # price_table con ceros ->
                                            # precio 0
    case("geo", split=0x30, ybase=0x40, a4f=1)
    case("qty_neg", qty=0xFFFB)
    case("qty_min", qty=0x8000)
    case("qty_max", qty=0x7FFF)
    case("qty_big", qty=12345)
    case("price_neg", ptbl=[100, 250, -300, 70])
    case("spr_row", a4f=1,
         db={7 * 9 + 8: 5, 7 * 9 + 3: 13})
    case("spr_row_edge", a4f=1,
         db={7 * 9 + 8: 0x3F, 7 * 9 + 3: 0x7F},
         spt=[7] * 0x40)
    case("db_empty")
    case("nameat", a4f=2,
         names=["Ab1", "Ab2", "Ab3", "Ab4", "Ab5", "Ab6", "Ab7",
                "LARGENAME_0123456789"])
    case("origin", split=0, ybase=0)
    case("imgs_zero", a44=0, a8c=0, a70=0, a74=0, a68=0, a6c=0)
    case("id_last", a4f=0, ids=[9, 5, 7])

    fails = 0
    for name, kw in CASES:
        exp = mirror_bmdraw(**kw)
        args = [
            "split=%d" % kw["split"], "ybase=%d" % kw["ybase"],
            "qty=%d" % kw["qty"], "a4f=%d" % kw["a4f"],
            "a44=0x%x" % kw["a44"], "a8c=0x%x" % kw["a8c"],
            "a70=0x%x" % kw["a70"], "a74=0x%x" % kw["a74"],
            "a68=0x%x" % kw["a68"], "a6c=0x%x" % kw["a6c"],
        ]
        if kw["ids"] is not None:
            args.append("ids=" + ",".join(str(v) for v in kw["ids"]))
        if kw["ptbl"] is not None:
            args.append("ptbl=" + ",".join(str(v) for v in kw["ptbl"]))
        if isinstance(kw["db"], dict):
            for idx, val in kw["db"].items():
                args.append("dbat=%d:%d" % (idx, val))
        else:
            args.append("db=" + ",".join(str(b) for b in kw["db"]))
        args.append("spt=" + ",".join(str(v) for v in kw["spt"]))
        args.append("names=" + ",".join(kw["names"]))
        got = run_c(args)

        bad = []
        if got.get("inv") != exp["inv"]:
            bad.append("inv")
        if got.get("ops") != exp["ops"]:
            bad.append("ops")
        for k in ("gdi5", "gsi9", "gsx", "gsc", "gfb", "gss", "fds",
                  "gds", "gia", "dgx", "dgw", "noff", "namebuf"):
            if got.get(k) != exp[k]:
                bad.append(k)
        exp["c938"] = got.get("c938", 0)
        if got.get("c944") != exp["c938"]:
                                            # sync @0x28874-76
            bad.append("c944")
        if kw["ids"] is None and got.get("c938") != 0:
            bad.append("c938")
        if kw["ids"] is not None and not got.get("c938"):
            bad.append("c938")
        if bad:
            fails += 1
            print("FALLA %s: %s" % (name, ",".join(bad)))
            for k in ("inv", "ops") + tuple(bad):
                if k in ("inv", "ops", "namebuf"):
                    print("  exp %s: %r" % (k, exp.get(k)))
                    print("  got %s: %r" % (k, got.get(k)))
                else:
                    print("  exp %s=%r got %s=%r" % (k, exp.get(k), k,
                                                     got.get(k)))
        else:
            print("ok %s" % name)
    if fails:
        print("FALLAN %d/%d" % (fails, len(CASES)))
        return 1
    print("BMDRAW: %d/%d casos verdes" % (len(CASES) - fails,
                                          len(CASES)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
