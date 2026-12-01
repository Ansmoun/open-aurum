#!/usr/bin/env python3
"""Golden de drawCraftCrystalPopup @ELF 0x2f684..0x2f81e (Ghidra 0x3f684).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_craft_crystal_popup). Cada caso compara el log completo de
ops (tokens U/W/A/4/c/d/I/J en el buffer compartido con invdraw/
alchemy/crystal), el namebuf final (buf= = sprintf "%d/%d" @ELF
0x75ea1), have= y los contadores de hooks contra el binario (CLI 'shop
ccpop').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura: getPopupArea (bl 0x277bc) -> box(*(area+8), *(area+0xc),
0xf0, 0xb4, 0, 1); widthboxes (split-0x4b, y+0x96, 0x3e, 0, 0x10) y
(split+0xe, ...) con split = **(GOT 0x79210); drawImageAlphabet("YES"
@ELF 0x7521d, split-0x2c, y+0x9b, 1,0,1,0,0) y ("NO" @0x75221,
split+0x2d, ...) (bl 0x70998); id_info = (s16)rec[idx].w0 (+0) e
id_cnt = (s16)rec[idx].w1 (+2) con idx = (s8)**(GOT 0x796fc) y rec =
*(GOT 0x79610); drawItemSimpleInfoUsingItemIdForCraft(id_info,
split-0x5a, yb-0x3c) (bl 0x2f5bc); have = getItemTotalCount (bl
0x65018; inventario FIJO *(GOT 0x79314 = items_120646), (s8)**(GOT
0x794b0), id_cnt); SetColor(have > 2 ? 0xffffff : 0xf03300); strcpy
(namebuf 0x7922c, namebase 0x792fc + 0x2d*id_cnt); GL_DrawString
(namebuf, split-0x46, yb+0x23, 0); sprintf(namebuf, "%d/%d", have, 3);
GL_DrawString(namebuf, split, yb+0xa, 1); loop i=0..2 con x = split-
0x28 + i*0x28, y = yb-0xf: GRP_DrawImage(*(int*)(assets 0x792d4+0xc4),
x, y, 4, 0) (bl 0x7964a, 5 args) SIEMPRE y si (s16)i < have:
GRP_DrawSubImage(x, y, 0x12, 0x12, sprtab[(s8)itemdb[id_cnt*9+8]],
(s8)itemdb[id_cnt*9+3]*0x12, 0, 4, 0) (bl 0x79618, 9 args, ldrsb con
signo en ambos campos de la entry 9B).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def mirror_ccpop(ax, ay, split, yb, idx, rec, cnt, have, img=0,
                 typ=0, spt=0, dbr=0):
    """rec: lista de recetas de 7 u16 (solo se leen w0/w1 de
    rec[idx]); have: dict id->retorno scriptado."""
    ops = []
    id_cnt = s16(rec[idx][1])
    id_info = s16(rec[idx][0])
    have_v = have.get(id_cnt, 0)
    ops.append(f"U{ax},{ay},240,180,0,1")
    ops.append(f"W{split - 0x4b},{ay + 0x96},62,0,16")
    ops.append(f"W{split + 0xe},{ay + 0x96},62,0,16")
    ops.append(f"A{split - 0x2c},{ay + 0x9b}")
    ops.append(f"A{split + 0x2d},{ay + 0x9b}")
    # drawItemSimpleInfoUsingItemIdForCraft REAL (u11): e = db + 9*
    # id_info; el CLI solo escribe db en id_cnt (+3 dbr, +8 typ), y
    # en estos casos id_info != id_cnt -> e[1]=0 (color default
    # 0x84ff), e[3]=e[8]=0; slen=0 -> x = split - 15; y = yb-0x3c.
    same = id_info == id_cnt
    e8 = typ if same else 0
    e3 = dbr if same else 0
    spr = spt if e8 == typ and 0 <= typ < 128 else 0
    xd = split - 15
    ops.append("g0")
    ops.append("l0")
    ops.append(f"J{xd},{yb - 0x39},18,18,{spr},{e3 * 18},0,0,0")
    ops.append(f"c{0x84ff}")
    ops.append(f"d{xd + 0x1e},{yb - 0x37}")
    ops.append(f"k{s8(cnt)},{id_cnt},{have_v}")
    ops.append(f"c{0xffffff if have_v > 2 else 0xf03300}")
    ops.append(f"d{split - 0x46},{yb + 0x23}")
    ops.append(f"d{split},{yb + 0xa}")
    for i in range(3):
        x = split - 0x28 + i * 0x28
        ops.append(f"I{img},{x},{yb - 0xf},4,0")
        if i < have_v:
            spr = spt if typ else 0
            row = dbr * 0x12
            ops.append(f"J{x},{yb - 0xf},18,18,{spr},{row},0,4,0")
    return {
        "ops": ";".join(ops),
        "buf": f"{have_v}/3",
        "have": have_v,
        "gpa": 1,
        "gia": 2,
        "dic": 0,
        "I": 3,
        "J": 1 + sum(1 for i in range(3) if i < have_v),
        "gsc": 2,
        "gds": 3,
        "gitc": 1,
        "gisl": 1,
        "gisc": 1,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "ccpop"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, ax, ay, split, yb, idx, rec, cnt, get_have, **kw):
    exp = mirror_ccpop(ax, ay, split, yb, idx, rec, cnt, get_have,
                       **kw)
    flat = ",".join(str(x) for r in rec for x in r)
    cli = [f"ax={ax}", f"ay={ay}", f"split={split}", f"yb={yb}",
           f"idx={idx}", f"rec={flat}", f"cnt={cnt}",
           "have=" + ",".join(f"{a}:{b}"
                              for a, b in get_have.items())]
    for k in ("img", "typ", "spt", "dbr"):
        if k in kw:
            cli.append(f"{k}={kw[k]}")
    got = run_c(cli)

    def eq(what, e, a):
        if e != a:
            FAILS.append(f"{name}: {what} esperado {e} obtenido {a}")

    if exp["ops"] != got.get("ops"):
        eops = exp["ops"].split(";")
        gops = (got.get("ops") or "").split(";")
        for j, (a, b) in enumerate(zip(eops, gops)):
            if a != b:
                eq(f"ops[{j}]", a, b)
                break
        else:
            eq("ops(len)", len(eops), len(gops))
    eq("buf", exp["buf"], got.get("buf", ""))
    for k in ("have", "gpa", "gia", "dic", "I", "J", "gsc", "gds",
              "gitc", "gisl", "gisc"):
        eq(k, exp[k], int(got.get(k, "0")))
    print(f"S {name}: ops={len(exp['ops'].split(';'))} "
          f"buf={exp['buf']} have={exp['have']} J={exp['J']}")


REC = [[7, 9, 0, 0, 0, 0, 0]]
check("S1_have_suficiente", 100, 50, 240, 200, 0, REC, 1,
      {9: 5}, img=3, typ=2, spt=6, dbr=1)
check("S2_have_insuf", 100, 50, 240, 200, 0, REC, 1, {9: 2},
      img=3, typ=2, spt=6, dbr=1)
check("S3_have_exacto3", 100, 50, 240, 200, 0, REC, 1, {9: 3},
      img=3, typ=2, spt=6, dbr=1)
check("S4_have_cero", 100, 50, 240, 200, 0, REC, 1, {9: 0},
      img=3, typ=2, spt=6, dbr=1)
check("S5_idx2", 100, 50, 240, 200, 2,
      REC + [[30, 31, 0, 0, 0, 0, 0], [40, 41, 0, 0, 0, 0, 0]], 2,
      {41: 4}, img=9, typ=1, spt=7, dbr=2)
check("S6_coords_neg", 0, 0, 100, 60, 0, REC, 1, {9: 5}, img=1,
      typ=0, dbr=0)
check("S7_have_grande", 100, 50, 240, 200, 0, REC, 1, {9: 300},
      img=3, typ=2, spt=6, dbr=1)
check("S8_have_neg", 100, 50, 240, 200, 0, REC, 1, {9: -2}, img=3,
      typ=2, spt=6, dbr=1)
check("S9_id_neg", 100, 50, 240, 200, 0,
      [[0x8007, 9, 0, 0, 0, 0, 0]], 1, {9: 5}, img=3, typ=2, spt=6,
      dbr=1)
check("S10_cnt_s8neg", 100, 50, 240, 200, 0, REC, 0x80, {9: 5},
      img=3, typ=2, spt=6, dbr=1)

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print("OK drawCraftCrystalPopup: 10 casos, 0 fallos")
