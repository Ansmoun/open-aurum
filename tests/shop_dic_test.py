#!/usr/bin/env python3
"""Golden de drawItemSimpleInfoUsingItemIdForCraft @ELF 0x2f5bc..0x2f664
(Ghidra 0x3f5bc).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_item_simple_info_using_item_id_for_craft).

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).

Semantica: e = itemdb (*(GOT 0x792e0), entradas 9B) + 9*id;
c = (s8)e[1] (ldrsb @0x2f5d4); color = getItemStrColor(c) (bl 0x29b40,
hook con RETORNO, token g) SIEMPRE; si c == 0 -> color = 0x84ff
(literal @0x2f670); split = *ds_split (GOT 0x79210, @0x2f5f0-f2);
src = namebase (GOT 0x792fc) + 0x2d*id (muls con signo @0x2f5ec-f8);
len = getImageStringLength(src) (bl 0x61e64, token l); x = split -
(len + 0x1e) / 2 (@0x2f600-8); GRP_DrawSubImage(x, y+3, 0x12, 0x12,
sprtab[(s8)e[8]], (s8)e[3]*0x12, 0, 0, 0) (bl 0x69618 @0x2f63c, token
J); SetColor(color) (bl 0x69228 @0x2f642, token c); strcpy(namebuf
(GOT 0x7922c), src) (blx @0x2f64e); GL_DrawString(namebuf, x+0x1e,
y+5, 0) (bl 0x6c414 @0x2f65e, token d). param_2 (r1) NO se usa.
Orden de ops: g, l, J, c, d.
"""
import os
import re
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

DIC_COLOR_DEF = 0x84ff


def s8(v):
    return v - 256 if v > 127 else v


def mirror_dic(id_, y, split, slen, scol, db, spt, names):
    e = (db + [0] * (9 * (id_ + 1)))[id_ * 9: id_ * 9 + 9] if db \
        else None
    if e is None:
        return {"ops": "", "buf": "", "gisl": 0, "gisc": 0, "J": 0,
                "gsc": 0, "gds": 0}
    c = s8(e[1])
    color = DIC_COLOR_DEF if c == 0 else scol
    x = split - (slen + 0x1e) // 2
    spr = spt[s8(e[8])] if 0 <= s8(e[8]) < len(spt) else 0
    ops = [f"g{c}",
           f"l{slen}",
           f"J{x},{y + 3},18,18,{spr},{s8(e[3]) * 18},0,0,0",
           f"c{color}",
           f"d{x + 0x1e},{y + 5}"]
    return {"ops": ";".join(ops),
            "buf": names[id_] if id_ < len(names) else "",
            "gisl": 1, "gisc": 1, "J": 1, "gsc": 1, "gds": 1}


BUF_RE = re.compile(r"buf=(.*?) gisl=(-?\d+) gisc=(-?\d+) J=(-?\d+) "
                    r"gsc=(-?\d+) gds=(-?\d+)\s*$")


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "dicinfo"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        if line.startswith("buf="):
            m = BUF_RE.match(line)
            if m:
                got["buf"] = m.group(1)
                got["gisl"], got["gisc"] = m.group(2), m.group(3)
                got["J"], got["gsc"], got["gds"] = \
                    m.group(4), m.group(5), m.group(6)
                continue
        for tok in line.split():
            k, _, v = tok.partition("=")
            if k:
                got[k] = v
    return got


FAILS = []


def check(name, id_, y, split, slen, scol, db, spt, names, **kw):
    exp = mirror_dic(id_, y, split, slen, scol, db, spt, names)
    cli = [f"id={id_}", f"y={y}", f"split={split}", f"slen={slen}",
           f"scol={scol}",
           "db=" + ",".join(str(b) for b in db) if db is not None
           else ("" if kw.get("nodb") else "db="),
           "spt=" + ",".join(str(v) for v in spt),
           "names=" + "|".join(names)]
    if kw.get("nodb"):
        cli.append("nodb=1")
        cli = [c for c in cli if not c.startswith("db=")]
    cli = [c for c in cli if c != "" or True]
    got = run_c(cli)

    def eq(what, e, a):
        if e != a:
            FAILS.append(f"{name}: {what} esperado {e} obtenido {a}")

    eq("ops", exp["ops"], got.get("ops", ""))
    eq("buf", exp["buf"], got.get("buf", ""))
    for k in ("gisl", "gisc", "J", "gsc", "gds"):
        eq(k, exp[k], int(got.get(k, "-1")))
    print(f"S {name}: ops={len(exp['ops'].split(';')) if exp['ops'] else 0} "
          f"buf={exp['buf']!r} c_ok")


check("S1_basico", 0, 100, 200, 10, 0xffffff,
      [0, 1, 0, 2, 0, 0, 0, 0, 0], [7], ["Espada"])
check("S2_color_def", 0, 100, 200, 10, 0xffffff,
      [0, 0, 0, 2, 0, 0, 0, 0, 0], [7], ["Escudo"])
check("S3_scol", 0, 100, 200, 10, 255,
      [0, 3, 0, 0, 0, 0, 0, 0, 0], [7], ["Pocion"])
check("S4_slen0", 0, 100, 200, 0, 0xffffff,
      [0, 1, 0, 0, 0, 0, 0, 0, 0], [7], ["X"])
check("S5_slen_impar", 0, 100, 200, 31, 0xffffff,
      [0, 1, 0, 0, 0, 0, 0, 0, 0], [7], ["Y"])
check("S6_id3", 3, 50, 240, 8, 0xffffff,
      [0] * 27 + [0, 2, 0, 1, 0, 0, 0, 0, 1], [9, 11],
      ["A", "B", "C", "DDDD"])
check("S7_fila_neg", 0, 100, 200, 10, 0xffffff,
      [0, 1, 0, 0x80, 0, 0, 0, 0, 0], [7], ["Z"])
check("S8_tipo_neg", 0, 100, 200, 10, 0xffffff,
      [0, 1, 0, 0, 0, 0, 0, 0, 0xff], [7], ["W"])
check("S9_coords_cero", 0, 0, 0, 4, 0xffffff,
      [0, 1, 0, 3, 0, 0, 0, 0, 2], [5, 6, 7], ["V"])
check("S10_nodb", 0, 100, 200, 10, 0xffffff, None, [], ["N"],
      nodb=1)

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print("OK drawItemSimpleInfoUsingItemIdForCraft: 10 casos, 0 fallos")
