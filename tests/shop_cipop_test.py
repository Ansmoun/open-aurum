#!/usr/bin/env python3
"""Golden de drawCraftItemPopup @ELF 0x2f864..0x2fa48 (Ghidra 0x3f864).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_craft_item_popup). Cada caso compara el log completo de ops
(tokens U/W/A/4/t/k/c/d), el namebuf final (buf=) y los contadores
giit=/gitc=/gsc=/gds= contra el binario (CLI 'shop cipop').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura: como drawCraftCrystalPopup (unidad 8) pero con recetas de
alquimia *(GOT 0x79618), info en (split-0x5f, yb-0x46) y gate de
craftabilidad con *(GOT 0x794c0)[idx] (slot NUEVO, distinto del
0x79614 de la unidad 6): check[idx] == 0 -> SetColor(0xff0000) +
sprintf(namebuf, "%s 필요!" @ELF 0x75ea7, msgtbl (GOT 0x797a0, stride
0x31) + 0x31*(s8)idx) + GL_DrawString(namebuf, split, yb+0x1c, 4) y
FIN. Craftable: loop k=0..2 (y = yb-0x20, paso 0x10): strcpy(namebuf,
namebase + 0x2d*id) SIEMPRE; id >= 0 -> getItemInvenType (bl 0x62930;
t==1 -> items_122e08/cnt *(GOT 0x794ac = ds_cnt_p1), t==2 ->
items_120646/cnt *(GOT 0x794b0 = ds_cnt_p2), t==0 -> items_123b4a/cnt
*(GOT 0x792e4 = ds_cnt_p0) — counts de PAGINA u5, NO los de alquimia
0x794a8/0x79310 — otro -> have 0) + getItemTotalCount (bl 0x65018,
gitc_* compartidos) + SetColor(0xff0000) SIEMPRE + SetColor(0xffffff)
si have >= need (sxth de ambos, cmp/blt) + GL_DrawString(name,
split-0x4f, y, 0) + sprintf(namebuf, "%d/%d" @ELF 0x75ea1, have, need)
+ GL_DrawString(buf, split+0x51, y, 2); id < 0: solo strcpy (sin
tokens, y avanza). buf final = ultimo sprintf (o el msg si no
craftable).
"""
import os
import re
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

# \xed\x95\x84\xec\x9a\x94 @ELF 0x75ea7
NEED_SUFFIX = " \ud544\uc694!"


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def mirror_cipop(ax, ay, split, yb, idx, rec, chk, msg, types, have,
                 c1=0, c2=0, c0=0):
    ops = [f"U{ax},{ay},240,180,0,1",
           f"W{split - 0x4b},{ay + 0x96},62,0,16",
           f"W{split + 0xe},{ay + 0x96},62,0,16",
           f"A{split - 0x2c},{ay + 0x9b}",
           f"A{split + 0x2d},{ay + 0x9b}"]
    id_info = s16(rec[idx][0])
    # drawItemSimpleInfoUsingItemIdForCraft REAL (u11): db del CLI a
    # cero -> e[1]=0 (color default 0x84ff), e[3]=e[8]=0; slen=0 ->
    # x = split - 15; y = yb-0x46. param_2 (split-0x5f) sin uso.
    xd = split - 15
    ops.append("g0")
    ops.append("l0")
    ops.append(f"J{xd},{yb - 0x43},18,18,0,0,0,0,0")
    ops.append(f"c{0x84ff}")
    ops.append(f"d{xd + 0x1e},{yb - 0x41}")
    buf = None
    giit = gitc = gsc = gds = 0
    if chk == 0:
        gsc += 1
        ops.append("c16711680")
        buf = (msg if 0 <= idx < 4 else "") + NEED_SUFFIX
        gds += 1
        ops.append(f"d{split},{yb + 0x1c}")
    else:
        y = yb - 0x20
        for k in range(3):
            rid = s16(rec[idx][1 + k * 2])
            need = s16(rec[idx][2 + k * 2])
            if rid >= 0:
                giit += 1
                t = types.get(rid, 0)
                ops.append(f"t{rid},{t}")
                have_v = 0
                if t in (0, 1, 2):
                    gitc += 1
                    cntp = {1: c1, 2: c2, 0: c0}[t]
                    have_v = have.get(rid, 0)
                    ops.append(f"k{s8(cntp)},{rid},{have_v}")
                gsc += 1
                ops.append("c16711680")
                if have_v >= need:
                    gsc += 1
                    ops.append("c16777215")
                gds += 1
                ops.append(f"d{split - 0x4f},{y}")
                buf = f"{have_v}/{need}"
                gds += 1
                ops.append(f"d{split + 0x51},{y}")
            y += 0x10
    return {
        "ops": ";".join(ops),
        "buf": buf if buf is not None else "",
        "giit": giit,
        "gitc": gitc,
        "gsc": gsc + 1,
        "gds": gds + 1,
        "gisl": 1,
        "gisc": 1,
    }


BUF_RE = re.compile(r"buf=(.*?) giit=(-?\d+) gitc=(-?\d+) "
                    r"gsc=(-?\d+) gds=(-?\d+) gisl=(-?\d+) "
                    r"gisc=(-?\d+)\s*$")


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "cipop"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        if line.startswith("buf="):
            m = BUF_RE.match(line)
            if m:
                got["buf"] = m.group(1)
                got["giit"], got["gitc"] = m.group(2), m.group(3)
                got["gsc"], got["gds"] = m.group(4), m.group(5)
                got["gisl"], got["gisc"] = m.group(6), m.group(7)
                continue
        for tok in line.split():
            k, _, v = tok.partition("=")
            if k:
                got[k] = v
    return got


FAILS = []


def check(name, ax, ay, split, yb, idx, rec, chk, msg, types, have,
          **kw):
    exp = mirror_cipop(ax, ay, split, yb, idx, rec, chk, msg, types,
                       have, **kw)
    flat = ",".join(str(x) for r in rec for x in r)
    cli = [f"ax={ax}", f"ay={ay}", f"split={split}", f"yb={yb}",
           f"idx={idx}", f"rec={flat}", f"chk={chk}",
           (f"msg={msg}" if idx >= 0 else ""),
           "types=" + ",".join(f"{a}:{b}"
                               for a, b in types.items()),
           "have=" + ",".join(f"{a}:{b}"
                              for a, b in have.items())]
    for k in ("c1", "c2", "c0"):
        if k in kw:
            cli.append(f"cntp{k[1:]}={kw[k]}")
    cli = [c for c in cli if c]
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
    for k in ("giit", "gitc", "gsc", "gds", "gisl", "gisc"):
        eq(k, exp[k], int(got.get(k, "0")))
    print(f"S {name}: ops={len(exp['ops'].split(';'))} "
          f"buf={exp['buf']} gsc={exp['gsc']}")


REC_OK = [[7, 20, 3, 21, 2, 22, 4]]
T_OK = {20: 1, 21: 2, 22: 0}
H_OK = {20: 5, 21: 3, 22: 9}

check("S1_craftable_ok", 100, 50, 240, 200, 0, REC_OK, 1, "MSGA",
      T_OK, H_OK, c1=2, c2=3, c0=4)
check("S2_no_craftable", 100, 50, 240, 200, 0, REC_OK, 0, "MSGB",
      T_OK, H_OK, c1=2, c2=3, c0=4)
check("S3_falta_uno", 100, 50, 240, 200, 0, REC_OK, 1, "MSGC",
      T_OK, {20: 5, 21: 3, 22: 1}, c1=2, c2=3, c0=4)
check("S4_tipo_desconocido", 100, 50, 240, 200, 0, REC_OK, 1, "MSGD",
      {20: 5, 21: 5, 22: 5}, H_OK, c1=2, c2=3, c0=4)
check("S5_id_negativo", 100, 50, 240, 200, 0,
      [[7, 0x8014, 3, 21, 2, 22, 4]], 1, "MSGE", T_OK, H_OK,
      c1=2, c2=3, c0=4)
check("S6_idx2", 100, 50, 240, 200, 2,
      REC_OK + [[10, 11, 0, 0, 0, 0, 0], [40, 41, 1, 0, 0, 0, 0]], 1,
      "MSGF", {41: 1}, {41: 2}, c1=6)
check("S7_exact_need", 100, 50, 240, 200, 0, REC_OK, 1, "MSGG",
      T_OK, {20: 3, 21: 2, 22: 4}, c1=2, c2=3, c0=4)
check("S8_have_grande", 100, 50, 240, 200, 0, REC_OK, 1, "MSGH",
      T_OK, {20: 300, 21: 3, 22: 9}, c1=2, c2=3, c0=4)
check("S9_coords_cero", 0, 0, 100, 60, 0, REC_OK, 1, "MSGI", T_OK,
      H_OK, c1=1, c2=1, c0=1)
check("S10_sin_types", 100, 50, 240, 200, 0, REC_OK, 1, "MSGJ", {},
      {}, c1=2, c2=3, c0=4)

if FAILS:
    print("FALLOS:")
    for f in FAILS:
        print(" ", f)
    sys.exit(1)
print("OK drawCraftItemPopup: 10 casos, 0 fallos")
