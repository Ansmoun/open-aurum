#!/usr/bin/env python3
"""Golden de drawForgeEquipCraft @ELF 0x389c8..0x38e46 (Ghidra 0x489c8).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_forge_equip_craft). Cada caso compara el ops= completo
(log forge_ops: tokens r:/d:/D:) y los 10 contadores contra el
binario (CLI 'shop fedraw').

Diferencias vs crystal (u15, tests/shop_fcdraw_test.py), todas
cotejadas contra capstone (docs/contract_shop.md):
- Recetas = *(GOT 0x79618) tabla de 0x22 entradas (stride 0xe);
  gate de contenido base+i > 0x21 (bgt @0x38b42).
- checks = getCheckCraftAlchemy bl 0x284bc (al_check GOT 0x79614).
- itemlist (GOT 0x794c0): fila con itemlist[base+i] == 0 bloqueada ->
  DrawImage(assets+0xcc, 0x18, y-2) @0x38bd4 + SetColor(0xaaaaaa),
  sin subimage ni color rem; nombre SIEMPRE directo de namebase
  (sin strcpy/namebuf) @0x38bec.
- Colores de tabs INTERCAMBIADOS: Crystal = 0x99b2da, Alchemy =
  0x1d8ff (W@0x38d4c/0x38d50).
- Detalle: gate (s8)cursor > 0x21 (cmp/ble @0x38c02-4). Locked:
  itemlist[cursor] == 0 -> SetColor(0xfff9d7) @0x38daa + GL_DrawString
  ("KEY_STR_191" @0x763b7, split + (split>>1), **(GOT 0x79214), 4)
  @0x38dc2. Normal: ... drawSimpleText SOLO si checkEquipItem
  ((s8)db[id2*9]) bl 0x63b3c @0x38cc2 == 0 (type <= 0x10); descidx =
  id2 > 0x283 ? id2 - 0x684 : 0 (W@0x38d94 = -0x684, NO -0x284).
- 6 dots (cmp #6 @0x38e18), x = 0x6a + i*0xa, y = 0x11b (W@0x38e58).

Division C trunca a cero (blx __divsi3/__aeabi_idivmod @0x389fc/
0x38a12). base=(u16)((s8)(cursor/6)*6); rem=(u16)(s8)(cursor%6).

UB evitado en los casos: cursor negativo (a3d >= 0x80) pasaria el
gate (s8)cursor <= 0x21 con itemlist[cursor] fuera de tabla; id2 en
(0x283, 0x684) da descidx NEGATIVO (lee antes de la tabla desc, igual
que en el original); ids s16 negativos indexarian db antes del
inicio. Solo cursors 0..0x7f e ids en [0, 0x283] U [0x684, 0x7ff].
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

M32 = 0xFFFFFFFF


def s8(v):
    return v - 256 if v > 127 else v


def u16(v):
    return v & 0xffff


def s16(v):
    v &= 0xffff
    return v - 65536 if v > 32767 else v


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def hx(v):
    return format(v & M32, "x")


def pad_stride(entries, stride, count):
    buf = bytearray(count * stride)
    for k, e in enumerate(entries[:count]):
        b = e.encode()[: stride - 1]
        buf[k * stride : k * stride + len(b)] = b
    return buf


def item_check_equip(typ):
    """checkEquipItem @0x63b3c: carry de cmp 0x10 -> type <= 0x10."""
    return typ <= 0x10


def mirror_fedraw(a3d, w, h, split, rec, chk, il, db, spt, tstr, desc,
                  names, yb):
    ops = []
    fds = dst = 0
    gsc = gfb = dgx = dgw = gsft = dts = gdi5 = gsi9 = 0
    rec = (rec + [0] * (0x22 * 7))[: 0x22 * 7]
    chk = (chk + [0] * 0x22)[:0x22]
    il = (il + [0] * 0x23)[:0x23]
    db = (db + [0] * (9 * 0x700))[: 9 * 0x700]
    spt = (spt + [0] * 128)[:128]
    tstr_b = pad_stride(tstr, 0x1D, 16)
    desc_b = pad_stride(desc, 0x99, 4)
    names_b = pad_stride(names, 0x2D, 0x700)

    def nstr(buf, stride, k):
        off = k * stride
        if off < 0 or off >= len(buf):
            return ""
        end = buf.find(0, off)
        if end < 0:
            end = len(buf)
        return buf[off:end].decode("latin1")

    cursor = s8(a3d)
    base = u16(s8(cdiv(cursor, 6)) * 6)
    rem = u16(s8(cursor - cdiv(cursor, 6) * 6))

    dgx += 1
    dgw += 3
    gsft += 1
    dts += 1
    gsc += 1
    gsft += 1
    gsc += 1
    fds += 1
    ops.append("d:Crystal,91,1f,4;")
    gsc += 1
    fds += 1
    ops.append("d:Alchemy,d2,1f,4;")
    gsc += 1
    gfb += 1

    for i in range(6):
        y = 0x3A + i * 0x25
        idv = s16(rec[(base + i) * 7]) if base + i <= 0x21 else 0
        ops.append(f"r:{idv};")
        gsc += 1
        gfb += 1
        if i == s16(rem):
            gsc += 1
            gfb += 1
        if base + i > 0x21:
            continue
        if il[base + i] == 0:
            gdi5 += 1
            gsc += 1
        else:
            gsi9 += 1
            gsc += 1
            if chk[base + i] == 0:
                gsc += 1
        fds += 1
        ops.append(f"d:{nstr(names_b, 0x2D, idv)},8c,{hx(y)},1;")

    if s8(a3d) <= 0x21:
        if il[cursor] == 0:
            gsc += 1
            fds += 1
            ops.append(
                f"d:KEY_STR_191,{hx(split + (split >> 1))},{hx(yb)},4;"
            )
        else:
            id2 = s16(rec[cursor * 7])
            gsft += 1
            gdi5 += 1
            gsi9 += 1
            fds += 1
            ops.append(
                f"d:{nstr(names_b, 0x2D, id2)},{hx(split + 0x37)},37,0;"
            )
            gsc += 1
            gsft += 1
            fds += 1
            ti = s8(db[id2 * 9])
            tent = nstr(tstr_b, 0x1D, ti) if 0 <= ti < 16 else ""
            ops.append(f"d:{tent},{hx(split + 0xD2)},5a,2;")
            if not item_check_equip(db[id2 * 9] & 0xFF):
                dst += 1
                didx = id2 - 0x684 if id2 > 0x283 else 0
                dent = nstr(desc_b, 0x99, didx) if 0 <= didx < 4 else ""
                ops.append(
                    f"D:{dent},{hx(split + 0x1E)},6e,b4,5,0,bdb6ce;"
                )
            gdi5 += 1
            gsc += 1
            fds += 1
            ops.append(
                f"d:KEY_STR_2040,{hx(split + 0x78)},{hx(h - 0x30)},4;"
            )

    page = cdiv(cursor, 6)
    for i in range(6):
        gsi9 += 1
    gdi5 += 2

    return {
        "ops": "".join(ops),
        "fds": fds,
        "dst": dst,
        "gsc": gsc,
        "gfb": gfb,
        "dgx": dgx,
        "dgw": dgw,
        "gsft": gsft,
        "dts": dts,
        "gdi5": gdi5,
        "gsi9": gsi9,
        "page": page,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "fedraw"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        if line.startswith("ops="):
            got["ops"] = line[4:]
        elif line.startswith("fds="):
            for tok in line.split():
                k, _, v = tok.partition("=")
                got[k] = int(v)
    return got


FAILS = []


def case(name, **kw):
    a3d = kw.get("a3d", 0)
    w = kw.get("w", 320)
    h = kw.get("h", 240)
    split = kw.get("split", 0x50)
    yb = kw.get("yb", 0)
    rec = kw.get("rec", [])
    chk = kw.get("chk", [])
    il = kw.get("il", [])
    db = kw.get("db", [])
    dbat = kw.get("dbat", [])
    spt = kw.get("spt", [])
    tstr = kw.get("tstr", [])
    desc = kw.get("desc", [])
    names = kw.get("names", [])

    dbf = list(db)
    for idx, val in dbat:
        while len(dbf) <= idx:
            dbf.append(0)
        dbf[idx] = val

    exp = mirror_fedraw(a3d, w, h, split, list(rec), list(chk), list(il),
                        dbf, list(spt), list(tstr), list(desc),
                        list(names), yb)
    args = [f"a3d={a3d}", f"w={w}", f"h={h}", f"split={split}",
            f"yb={yb}"]
    if rec:
        args.append("rec=" + ",".join(str(v) for v in rec))
    if chk:
        args.append("chk=" + ",".join(str(v) for v in chk))
    if il:
        args.append("il=" + ",".join(str(v) for v in il))
    if dbf:
        args.append("db=" + ",".join(str(v) for v in dbf))
    for idx, val in dbat:
        args.append(f"dbat={idx}:{val}")
    if spt:
        args.append("spt=" + ",".join(str(v) for v in spt))
    if tstr:
        args.append("tstr=" + ",".join(tstr))
    if desc:
        args.append("desc=" + ",".join(desc))
    if names:
        args.append("names=" + ",".join(names))
    got = run_c(args)
    bad = []
    if got.get("ops", "") != exp["ops"]:
        bad.append("ops")
        print(f"  ops esperado: {exp['ops']}")
        print(f"  ops obtenido: {got.get('ops', '')}")
    for k in ("fds", "dst", "gsc", "gfb", "dgx", "dgw", "gsft", "dts",
              "gdi5", "gsi9"):
        if got.get(k, -999999) != exp[k]:
            bad.append(f"{k}(exp {exp[k]} got {got.get(k)})")
    if bad:
        FAILS.append(f"{name}: " + ",".join(bad))
        print(f"F {name}: " + ",".join(bad))
    else:
        print(f"OK {name} (ops {len(exp['ops'])}b, page={exp['page']})")


def r7(*ids):
    """Flat de recetas: entrada k empieza en k*7 (stride 0xe)."""
    out = []
    for v in ids:
        out += [v] + [0] * 6
    return out


ONES = [1] * 0x23
ONES22 = [1] * 0x22

case("E0_all_locked", a3d=0)
case("E1_all_open", a3d=0, il=ONES, chk=ONES22)
case("E2_mixed_il", a3d=0, il=[1, 0, 1, 1, 0, 1],
     chk=[1, 0, 1, 1, 0, 0], names=["A", "B", "C", "D", "E", "F"])
case("E3_rem3", a3d=3, il=ONES, chk=ONES22)
case("E4_base6", a3d=7, il=ONES, chk=[0, 1, 0, 1, 0, 1])
case("E5_cur21", a3d=0x21, il=ONES, chk=ONES22,
     rec=r7(*([0] * 0x1E + [5, 6, 7, 8])))
case("E6_cur22_nodetail", a3d=0x22, il=ONES, chk=ONES22)
case("E7_cur7f", a3d=0x7F, il=ONES)
case("E8_tstr", a3d=0, il=ONES, db=[2], tstr=["T0", "T1", "T2"],
     desc=["D0"], names=["N0"])
case("E9_chkitem_11", a3d=0, il=ONES, db=[0x11], desc=["D0"])
case("E9b_chkitem_10", a3d=0, il=ONES, db=[0x10], desc=["D0"])
case("E10_didx0_684", a3d=0, il=ONES, rec=[0x684],
     dbat=[(0x684 * 9 + 8, 1)], desc=["D0"])
case("E10b_didx1_685", a3d=0, il=ONES, rec=[0x685],
     desc=["D0", "D1"])
case("E10c_didx3_687", a3d=0, il=ONES, rec=[0x687],
     desc=["D0", "D1", "D2", "D3"])
case("E11_283_edge", a3d=0, il=ONES, rec=[0x283], desc=["D0", "D1"],
     dbat=[(0x283 * 9, 2)], tstr=["T0", "T1", "T2"])
case("E12_split0_yb", a3d=0, split=0, yb=0x2D)
case("E13_w_odd_h_small", a3d=1, il=ONES, w=0x141, h=0x40)
case("E14_names", a3d=2, il=ONES, rec=r7(0, 1, 2),
     names=["AA", "BB", "CC"])
case("E15_dot_pages", a3d=0x1C, il=ONES, chk=ONES22)
case("E16_row_ids", a3d=0x0C, il=ONES, rec=r7(0x11, 0x22, 0x33, 0x0F),
     chk=ONES22, names=["E0", "E1", "E2", "E3", "E4", "E5", "E6", "E7",
                        "E8", "E9", "EA", "EB", "EC", "ED", "EE", "EF",
                        "F0", "F1", "F2", "F3"],
     db=[0, 0, 0, 2, 0, 0, 0, 0, 5], spt=[1, 2, 3, 4, 5])
case("E17_locked_detail_open", a3d=0x21, il=[1] + [0] * 0x22,
     rec=r7(*([0] * 0x1F + [9])), names=["Z0"])
case("E18_locked_row_open_cur", a3d=0, il=[0, 1, 0, 0, 0, 0],
     chk=[0, 1], names=["M0", "M1"])

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK drawForgeEquipCraft")
