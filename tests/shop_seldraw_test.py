#!/usr/bin/env python3
"""Golden de drawSellMultiItemPopup @ELF 0x285dc..0x28800 (Ghidra
0x385dc, u103).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_sell_multi). Cada caso compara la linea inv= (log de
hooks, tokens en orden de llamada: U=drawGameUIBox bl 0x61670,
W=drawGameUIWidthBox bl 0x61964, A=drawImageAlphabet bl 0x60998 (via
drawOkPopupBox bl 0x28580 @0x285fe, u102), c=GRP_SetColor bl 0x69228,
d=GL_DrawString bl 0x6c414, I=GRP_DrawImage bl 0x6964a, J=
GRP_DrawSubImage bl 0x69618, f=GRP_FillBox bl 0x69370, s=GRP_SetScale
bl 0x69240, X=GL_DrawSubImageEX bl 0x69668), el ops= (fop de ds_str
con los strings reales) y los contadores + noff (offset del strcpy,
id*0x2d) + namebuf contra el binario (CLI 'shop seldraw').

Fuente: desensamblado capstone (port/src/shop.c u103). Estructura
(secuencia recta, SIN ramas), companera de drawDeleteMultiItemPopup
(u101):
- r6 = GOT 0x79eb4 (W 0x518cc @0x28804 + pc 0x285e8); split =
  *(int*)0x1ec188 (**GOT 0x79210) @0x285e6-c; ybase = *(int*)
  0x1ec184 (**GOT 0x79214) @0x285f0-6.
- drawOkPopupBox(split-0x78, ybase-0x5a) bl 0x28580 @0x285fe (u102):
  U(ox, oy, 0xf0, 0xb4, 0, 1) + W(split-0x28, oy+0x93, 0x50, 0,
  0x10) + s0 + A(split, oy+0x97) con "OK" @0x74d76.
- GRP_DrawImage(*(grp 0x792bc + 0x44), split+0x5f, ybase-0x52, 0, 1)
  bl 0x6964a @0x28614.
- GRP_SetColor(0xffffff) (literal @0x28814) @0x28618.
- strcpy(namebuf = *(GOT 0x7922c), namebase = *(GOT 0x792fc) +
  0x2d*(s16)rec[0]) blx 0x1ad28 @0x2863c (rec = *(0x10ea58), GOT
  0x79624; ldrsh @0x28632; muls #0x2d @0x28634).
- GL_DrawString(namebuf, split, ybase-0x53, 1) bl 0x6c414 @0x2864a.
- GRP_DrawImage(*(assets 0x792d4 + 0x8c), split, ybase-0x3e, 0, 1)
  bl 0x6964a @0x28664 (subs #0x3e @0x28656: DIFERENCIA vs u101, que
  usa ybase-0x41).
- GRP_DrawSubImage(split, ybase-0x3c, 0x12, 0x12, sprtab[(s8)
  db[id*9+8]], 0x12*(s8)db[id*9+3], 0, 1, 0) bl 0x69618 @0x286a6
  (db = *(GOT 0x792e0) @0x2867a-c, sprtab = *(GOT 0x792dc)
  @0x28676-8).
- GRP_SetColor(0xffffff) @0x286aa.
- GL_DrawString("KEY_STR_199" @0xb83dc (GOT 0x79628, addend REL),
  split, ybase-0x19, 1) @0x286bc (via ds_str: fds + ops= "d:...").
- GRP_SetColor(0) @0x286c0; GRP_FillBox(split, ybase, 0x32, 0xe, 1,
  2) bl 0x69370 @0x286d4; GRP_SetColor(0xffffff) @0x286d8.
- sprintf(namebuf, "%d" @0x74e30 (W 0x4c748 + pc 0x286e8), (s16)qty
  0x10ea52 GOT 0x7962c) blx 0x1ad34 @0x286f4; GL_DrawString(namebuf,
  split, ybase+6, 4) @0x28704.
- 4x GRP_SetScale(-7) (rsbs r6,r6 @0x286fa) bl 0x69240 +
  GRP_DrawSubImageEX bl 0x69668 con pila (img, 0, 0, 1, 7, 1):
  (split-0x32, ybase, 0x23, 0x2e, *(assets+0x70)) @0x2872a;
  (split+0x32, ybase, 0x23, 0x2e, *(assets+0x74)) @0x28750; (split,
  ybase-0xc, 0x2e, 0x23, *(assets+0x68)) @0x2876a; (split, ybase+0xe,
  0x2e, 0x23, *(assets+0x6c)) @0x2879c.
- COLA DE PRECIO (propia de la venta, no esta en u101):
  GRP_SetColor(0x1a1c2f) (literal @0x2883c) @0x287a0;
  GRP_FillBox(split, ybase+0x1a, 0x8c, 0xe, 1, 2) bl 0x69370
  @0x287b8; GRP_SetColor(0xa8bbf8) (literal @0x28840) @0x287bc;
  GL_DrawString("%s: %d" @0x75b1f (W 0x4d44f + pc 0x287d0),
  split-0x3c, ybase+0x1a, 0) @0x287ce (via ds_str); GRP_SetColor(
  0xf8d60b) (literal @0x28848) @0x287d2; getItemSellPrice(rec)
  bl 0x63b4c @0x287dc; sprintf(namebuf, "%d", price*qty) muls
  @0x287e8 blx 0x1ad34 @0x287ec; GL_DrawString(namebuf, split+0x3c,
  ybase+0x1a, 2) @0x287fa.

Contadores: gds cuenta los 3 GL_DrawString directos de namebuf
(nombre, qty y precio; los de KEY_STR_199 y "%s: %d" van por ds_str
-> fds + ops=).

UB evitado (mismo criterio que el norec de u100/u101): rec NULL ->
id 0 y precio 0 (sustitucion documentada en port/src/shop.c). ids
negativos indexarian namebase-0x2d (lectura OOB del original): solo
id >= 0. Tipos de itemdb > 0x3f indexarian sprtab fuera del buffer
del CLI: solo db[+8] 0..0x3f.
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


def mirror_seldraw(split, ybase, idv, qty, price, a44, a8c, a70, a74,
                   a68, a6c, db, spt, names, norec):
    idv = 0 if norec else s16(idv)
    qty = s16(qty)
    price = 0 if norec else price
    spr = spt[s8(dbget(db, idv * 9 + 8))]
    row = 0x12 * s8(dbget(db, idv * 9 + 3))
    inv = []
    ops = []

    ox = split - 0x78
    oy = ybase - 0x5A
    inv.append("U%d,%d,240,180,0,1" % (ox, oy))
                                            # drawOkPopupBox bl 0x28580
                                            # @0x285fe (u102): UIBox(ox,
                                            # oy, 0xf0, 0xb4, 0, 1)
    inv.append("W%d,%d,80,0,16" % (split - 0x28, oy + 0x93))
                                            # WidthBox(split-0x28,
                                            # oy+0x93, 0x50, 0, 0x10)
    inv.append("s0")                        # SetScale(0)
    inv.append("A%d,%d" % (split, oy + 0x97))
                                            # ImageAlphabet("OK",
                                            # split, oy+0x97, 1,0,1,0,0)
    inv.append("I%d,%d,%d,0,1" % (a44, split + 0x5F, ybase - 0x52))
    inv.append("c16777215")
    inv.append("d%d,%d" % (split, ybase - 0x53))
    inv.append("I%d,%d,%d,0,1" % (a8c, split, ybase - 0x3E))
                                            # subs #0x3e @0x28656 (u101:
                                            # -0x41)
    inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split, ybase - 0x3C,
                                             spr, row))
    inv.append("c16777215")
    inv.append("d%d,%d" % (split, ybase - 0x19))
    ops.append("d:KEY_STR_199,%s,%s,1;" % (hx(split),
                                           hx(ybase - 0x19)))
                                            # GOT 0x79628 @0x286b2-b8
    inv.append("c0")
    inv.append("f%d,%d,50,14,1,2" % (split, ybase))
    inv.append("c16777215")
    inv.append("d%d,%d" % (split, ybase + 6))
    for dx, dy, w, h, img in ((split - 0x32, ybase, 0x23, 0x2E, a70),
                              (split + 0x32, ybase, 0x23, 0x2E, a74),
                              (split, ybase - 0xC, 0x2E, 0x23, a68),
                              (split, ybase + 0xE, 0x2E, 0x23, a6c)):
        inv.append("s-7")
        inv.append("X%d,%d,%d,%d,%d,0,0,1,7,1" % (dx, dy, w, h, img))
                                            # bl 0x69668 @0x2872a/50/76/9c

    y2 = ybase + 0x1A                       # adds r5,#0x1a @0x287ac
    inv.append("c%d" % 0x1A1C2F)            # literal @0x2883c @0x287a0
    inv.append("f%d,%d,140,14,1,2" % (split, y2))
                                            # bl 0x69370 @0x287b8
    inv.append("c%d" % 0xA8BBF8)            # literal @0x28840 @0x287bc
    inv.append("d%d,%d" % (split - 0x3C, y2))
                                            # "%s: %d" @0x75b1f
                                            # @0x287c2-ce, f=0
    ops.append("d:%%s: %%d,%s,%s,0;" % (hx(split - 0x3C), hx(y2)))
    inv.append("c%d" % 0xF8D60B)            # literal @0x28848 @0x287d2
    inv.append("d%d,%d" % (split + 0x3C, y2))
                                            # sprintf price*qty
                                            # @0x287e8-ec; bl 0x6c414
                                            # @0x287fa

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
    out = subprocess.run([BIN, "x", "shop", "seldraw"] + args,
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
    return got


CASES = []


def case(name, **kw):
    kw.setdefault("split", 200)
    kw.setdefault("ybase", 300)
    kw.setdefault("idv", 5)
    kw.setdefault("qty", 3)
    kw.setdefault("price", 55)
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
    kw.setdefault("norec", 0)
    CASES.append((name, kw))


def main():
    case("basic")
    case("id0_qty0", idv=0, qty=0)
    case("geo", split=0x30, ybase=0x40, idv=1)
    case("qty_neg", qty=0xFFFB)
    case("qty_min", qty=0x8000)
    case("qty_max", qty=0x7FFF)
    case("price_zero", price=0)
    case("price_neg", price=-7)
    case("spr_row",
         db={5 * 9 + 8: 5, 5 * 9 + 3: 13})
    case("spr_row_edge",
         db={5 * 9 + 8: 0x3F, 5 * 9 + 3: 0x7F},
         spt=[7] * 0x40)
    case("db_empty", db={})
    case("norec", norec=1, idv=6)
    case("nameat", idv=7,
         names=["Ab1", "Ab2", "Ab3", "Ab4", "Ab5", "Ab6", "Ab7",
                "LARGENAME_0123456789"])
    case("origin", split=0, ybase=0)
    case("imgs_zero", a44=0, a8c=0, a70=0, a74=0, a68=0, a6c=0)
    case("id_last", idv=7)
    case("qty_big", qty=12345)

    fails = 0
    for name, kw in CASES:
        exp = mirror_seldraw(**kw)
        args = [
            "split=%d" % kw["split"], "ybase=%d" % kw["ybase"],
            "id=%d" % kw["idv"], "qty=%d" % kw["qty"],
            "price=%d" % kw["price"],
            "a44=0x%x" % kw["a44"], "a8c=0x%x" % kw["a8c"],
            "a70=0x%x" % kw["a70"], "a74=0x%x" % kw["a74"],
            "a68=0x%x" % kw["a68"], "a6c=0x%x" % kw["a6c"],
            "norec=%d" % kw["norec"],
        ]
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
        if bad:
            fails += 1
            print("FALLA %s: %s" % (name, ",".join(bad)))
            for k in ("inv", "ops") + tuple(bad):
                if k in ("inv", "ops", "namebuf"):
                    print("  exp %s: %r" % (k, exp.get(k)))
                    print("  got %s: %r" % (k, got.get(k)))
                else:
                    print("  exp %s=%r got %s=%r" % (k, exp[k], k,
                                                     got.get(k)))
        else:
            print("ok %s" % name)
    if fails:
        print("FALLAN %d/%d" % (fails, len(CASES)))
        return 1
    print("SELDRAW: %d/%d casos verdes" % (len(CASES) - fails,
                                           len(CASES)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
