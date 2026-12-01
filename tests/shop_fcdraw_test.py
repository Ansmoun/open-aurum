#!/usr/bin/env python3
"""Golden de drawForgeCrystalCraft @ELF 0x382ec..0x3871e (Ghidra 0x482ec).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_forge_crystal_craft). Cada caso compara el ops= completo
(log forge_ops: tokens r:/d:/D:) y los 10 contadores contra el
binario (CLI 'shop fcdraw').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura (todas las citas en port/src/shop.c):
- Tabs "Crystal"/"Alchemy" en pila (memset 0x20 + memcpy 8 @0x382f6-10).
- drawGameUIBox(0,0,w,h,0,2) bl 0x61670 @0x38358; 3x widthbox; SetColor
  0x94a6c4/0x1d8ff/0x99b2da/0x313958; FontType 2->1; drawThickString
  ("KEY_STR_19",0x31,0xe,4); GL_DrawString tabs @0x91/0xd2,0x1f,4;
  FillBox(split+0xa,0x28,(w>>1)-0x14,h-0x41,0,2).
- 6 filas y=0x37+i*0x25: id=(s16)cr[base+i] (ldrsh stride 0xe) o 0 si
  base+i > 0x2f; FillBox 0x233145 + overlay 0x4263a6 si i==rem;
  DrawSubImage sprtab[(s8)db[id*9+8]],(s8)db[id*9+3]*0x12;
  color 0xffc000/0x298ad9 (rem) -> 0xaaaaaa si
  getCheckCraftCrystal((s16)(base+i)) == 0 (bl 0x283a0);
  strcpy(namebuf, namebase+id*0x2d); GL_DrawString(0x8c,y+3,1).
- Detalle si (s16)(base+rem) <= 0x2f: id2=(s16)cr[base+rem];
  DrawImage(assets+0x8c, split+0x16,0x34); DrawSubImage;
  GL_DrawString(namebase+id2*0x2d, split+0x37,0x37,0); SetColor
  0xbbf9ff; GL_DrawString(tstr+(s8)db[id2*9]*0x1d, split+0xd2,0x5a,2);
  drawSimpleText(desc+(id2>0x283?id2-0x284:0)*0x99, split+0x1e,0x6e,
  0xb4,5,0,0xbdb6ce) bl 0x622ac; DrawImage(assets+0xc0, split+0x78,
  h-0x3c,1,0); SetColor 0x443419; GL_DrawString("KEY_STR_2040",
  split+0x78,h-0x30,4).
- 8 puntos: DrawSubImage(0x62+i*0xa,0x11b,6,6,grp+0x10,(i==page)?0:6,
  0,0,1) con page=(s8)cursor/6 (blx __divsi3); 2 flechas DrawImage
  (grp+0x98,0x1e,0x11e,4,1) y (grp+0x9c,0xeb,0x11e,4,1).

Division C: trunc hacia 0 (blx __divsi3/__aeabi_idivmod @0x38320/
0x38336). base=(u16)((s8)(cursor/6)*6) [sp,0x30/0x38]; rem=(u16)(s8)
(cursor%6) [sp,0x3c].

UB evitado en los casos (igual que en fekey/fetouch): cursor negativo
(a3d >= 0x80) hace que (int16_t)(base+rem) quede <= 0x2f con indice
cr[base+rem] fuera de la tabla (lea a lectura OOB no determinista del
CLI, igual que en el original); ids s16 negativos indexarian db antes
del inicio. Solo cursors 0..0x7f e ids 0..0x2ff.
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


def mirror_fcdraw(a3d, w, h, split, rec, chk, db, spt, tstr, desc, names):
    """rec: lista u16 flat (7 por entrada); chk: u8[0x30];
    db: u8[9*0x300]; spt: int list; tstr/desc/names: listas de strings
    empaquetadas a stride 0x1d/0x99/0x2d."""
    ops = []
    fds = dst = 0
    gsc = gfb = dgx = dgw = gsft = dts = gdi5 = gsi9 = 0
    rec = (rec + [0] * (0x30 * 7))[: 0x30 * 7]
    chk = (chk + [0] * 0x30)[:0x30]
    db = (db + [0] * (9 * 0x300))[: 9 * 0x300]
    spt = (spt + [0] * 128)[:128]
    tstr_b = pad_stride(tstr, 0x1D, 16)
    desc_b = pad_stride(desc, 0x99, 4)
    names_b = pad_stride(names, 0x2D, 0x300)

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
        y = 0x37 + i * 0x25
        idv = s16(rec[(base + i) * 7]) if base + i <= 0x2F else 0
        ops.append(f"r:{idv};")
        gsc += 1
        gfb += 1
        if i == s16(rem):
            gsc += 1
            gfb += 1
        if base + i > 0x2F:
            continue
        gsi9 += 1
        gsc += 1
        if chk[base + i] == 0:
            gsc += 1
        fds += 1
        ops.append(f"d:{nstr(names_b, 0x2D, idv)},8c,{hx(y + 3)},1;")

    if s16(base + rem) <= 0x2F:
        id2 = s16(rec[(base + rem) * 7])
        gsft += 1
        gdi5 += 1
        gsi9 += 1
        fds += 1
        ops.append(f"d:{nstr(names_b, 0x2D, id2)},{hx(split + 0x37)},37,0;")
        gsc += 1
        gsft += 1
        fds += 1
        ti = s8(db[id2 * 9])
        tent = nstr(tstr_b, 0x1D, ti) if 0 <= ti < 16 else ""
        ops.append(f"d:{tent},{hx(split + 0xD2)},5a,2;")
        dst += 1
        didx = id2 - 0x284 if id2 > 0x283 else 0
        dent = nstr(desc_b, 0x99, didx) if 0 <= didx < 4 else ""
        ops.append(
            f"D:{dent},{hx(split + 0x1E)},6e,b4,5,0,bdb6ce;"
        )
        gdi5 += 1
        gsc += 1
        fds += 1
        ops.append(f"d:KEY_STR_2040,{hx(split + 0x78)},{hx(h - 0x30)},4;")

    page = cdiv(cursor, 6)
    for i in range(8):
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
    out = subprocess.run([BIN, "x", "shop", "fcdraw"] + args,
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
    rec = kw.get("rec", [])
    chk = kw.get("chk", [])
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

    exp = mirror_fcdraw(a3d, w, h, split, list(rec), list(chk), dbf,
                        list(spt), list(tstr), list(desc), list(names))
    args = [f"a3d={a3d}", f"w={w}", f"h={h}", f"split={split}"]
    if rec:
        args.append("rec=" + ",".join(str(v) for v in rec))
    if chk:
        args.append("chk=" + ",".join(str(v) for v in chk))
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


Z6 = [0] * 6
C_ALT = [1, 0, 1, 0, 1, 0]


def r7(*ids):
    """Flat de recetas: entrada k empieza en k*7 (stride 0xe)."""
    out = []
    for v in ids:
        out += [v] + [0] * 6
    return out


case("G0_min", a3d=0)
case("G1_rem5", a3d=5)
case("G2_base6", a3d=7)
case("G3_2f", a3d=0x2F, rec=r7(3, 7, 0x10, 0x2A, 9, 5),
     chk=[1, 0, 1, 1, 0, 0], names=["N0", "N1", "N2", "N3", "N4"],
     db=[0, 0, 0, 1, 0, 0, 0, 0, 3], spt=[7])
case("G4_30_skip", a3d=0x30)
case("G5_7f_dots", a3d=0x7F)
case("G6_chk_alt", a3d=0, chk=C_ALT)
case("G6b_chk_alt_c7", a3d=7, chk=C_ALT)
case("G7_split0", a3d=3, split=0)
case("G8_w_odd", a3d=2, w=0x141)
case("G9_h_small", a3d=1, h=0x40)
case("G10_tstr2", a3d=4, tstr=["Alpha", "Beta"], db=[1],
     rec=r7(0, 0, 0, 0, 0, 1))
case("G11_desc2", a3d=0, rec=[0x285], desc=["D0", "D1"],
     dbat=[(0x285 * 9, 0)])
case("G12_283_edge", a3d=0, rec=[0x283], desc=["D0", "D1"],
     dbat=[(0x283 * 9, 2)], tstr=["T0", "T1", "T2"])
case("G13_names3", a3d=2, rec=r7(0, 1, 2), names=["AA", "BB", "CC"])
case("G14_id_big", a3d=0, rec=[0x2FF], dbat=[(0x2FF * 9 + 8, 4)],
     spt=[1, 2, 3, 4, 5])
case("G15_rec_skip", a3d=0x31, rec=[9, 8, 7])
case("G16_dot_page0", a3d=0)
case("G17_dot_page5", a3d=0x1E)
case("G18_dot_page6", a3d=0x24)
case("G19_row_ids", a3d=0x0C, rec=r7(0x11, 0x22, 0x33, 0x0F, 1, 2),
     chk=[1, 1, 1, 1, 1, 1], names=["E0", "E1", "E2", "E3", "E4", "E5",
                                    "E6", "E7", "E8", "E9", "EA", "EB",
                                    "EC", "ED", "EE", "EF", "F0", "F1",
                                    "F2", "F3"],
     db=[0, 0, 0, 2, 0, 0, 0, 0, 5, 0, 0, 0, 3, 0, 0, 0, 0, 6, 0, 0, 0,
         1, 0, 0, 0, 0, 7, 0, 0, 0, 4, 0, 0, 0, 0, 8], spt=[1, 2, 3, 4,
                                                            5, 6, 7, 8])
case("G20_cur7", a3d=0x07)

if FAILS:
    for f in FAILS:
        print("FALLA: " + f)
    sys.exit(1)
print("OK drawForgeCrystalCraft")
