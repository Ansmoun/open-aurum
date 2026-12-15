#!/usr/bin/env python3
"""Golden de drawForgeMelting @ELF 0x411b8..0x4149e (Ghidra 0x511b8, u21).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_forge_melting + shop_forge_draw_dark_background). Cada caso
compara la linea inv= (log de hooks, tokens en orden de llamada:
E=s97636/s9240/s9230/s9228/s69370, U=drawGameUIBox, W=drawGameUIWidthBox,
n/dibujos de font, T=drawThickString, c=GRP_SetColor, f=GRP_FillBox,
a=GRP_SetAlpha, s=GRP_SetScale, g=getItemStrColor, I=GRP_DrawImageFull,
J=GRP_DrawSubImageFull), el ops= completo (log forge_ops: d:/D:/r: con
el string real) y los contadores + namebuf contra el binario (CLI
'shop dmelting').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura (todas las citas en port/src/shop.c):
- drawDarkBackground @0x401b4 (compartido): isPad() -> SetScale(3) +
  DrawImageEX(forge_grp+0xc4, split, ybase, 4, 0, 1) bl 0x79736;
  getDeviceType()==2 -> SetAlpha(0x7d) + SetColor(0) + FillBox(0,0,w,h,0,0);
  si no DrawImageFull(forge_grp+0xc4, split, ybase, 4, 1) bl 0x6964a.
- Cabecera: ui_box(split-0x8c, ybase-0x7c, 0x118, 0x10e, 0, 2);
  width_box(split-0x88, ybase-0x78, 0x5e, [sp]=0x11); SetColor 0xded7de;
  thick("KEY_STR_48" @0x76764, split-0x5d, ybase-0x6e, 4); ui_box
  (split-0x73, ybase-0x4f, 0xe6, 0x32, 0, 3); SetColor 0x314673;
  fill(split-0x71, ybase-0x4d, 0x82, 0x10, 0, 1); SetColor 0x7698cf;
  str("KEY_STR_49" @0x7676f, split-0x32, ybase-0x4d, 1); DrawImage
  (assets+0x8c, split-0x5f, ybase-0x3b, 1, 0).
- sel = *(int*)0x7985c: sel >= 0 -> DrawSubImage(split-0x5f, ybase-0x39,
  0x12, 0x12, sprtab[(s8)db[sel*9+8]], 0x12*(s8)db[sel*9+3], 0, 1, 0);
  SetColor 0xd7ecff; str(namebase+0x2d*sel, split-0x41, ybase-0x39, 0).
- Comun: SetColor 0x363e63; fill(split-0x73, ybase-0x16, 0xe6, 0x87, 0, 1);
  ui_box(split-0x6e, ybase-0xc, 0xdc, 0x25, 0, 5); DrawImage(assets+0x8c,
  split-0x5a, ybase-6, 1, 0).
- e9d0 = (s8)*(u8*)0x10e9d0: >= 0 -> id = (s16)items[(s8)e9d0*0x6a];
  id >= 0 -> DrawSubImage(split-0x5a, ybase-3, 0x12, 0x12, spr, row, 0, 1, 0);
  SetColor(getItemStrColor((s8)items[...+0x12])) bl 0x39b40+0x79228;
  str(namebase+0x2d*id, split+0xa, ybase-1, 1). Comun: SetColor 0xeab369;
  rate = getMeltingResultRate((s16)sel) bl 0x65bf8; t1 = (s16)(rate/20)
  blx __divsi3; cnt = (s16)items[...+0x10]; total = t1+1+(s16)(cnt/30);
  fmt = getLocalizedString("KEY_STR_1946" @0x7677a); itemid =
  getMeltingResutItemId((s16)sel) bl 0x65d04 (0x30a..0x30f ->
  0x2c2..0x2c7, si no -1); name = getLocalizedString(namebase+
  0x2d*itemid); sprintf(namebuf, fmt, name, total) blx 0x1ad34;
  str(namebuf, split, ybase+0x29, 1).
- e9d0 < 0 -> SetColor 0xa2f6ff; str("KEY_STR_50" @0x76787, split,
  ybase-1, 1). Comun final: width_box(split, ybase+0x47, 0x88, [sp]=0x10)
  (drawGameUIWidthBox 0x61964 solo lee [sp], verificado 0x61964..0x61a82);
  SetColor((u8)e9d0 > 0x7f ? 0xaaaaaa : 0xd8ff); str("KEY_STR_51"
  @0x76792, split, ybase+0x49, 1). drawCancelButton (bl 0x60bdc @0x41498):
  touch-only, omitido (precedent selecthero.c:277).

Division C: trunc hacia 0 (blx __divsi3 @0x413ea/0x41406).
getMeltingResultRate reimplementada del asm citado en port/src/shop.c
(tbl0/tbl3/tbl5 + caps 100, add = (s16)(db[1]*10 + db[2]*2 + base)).

UB evitado en los casos (igual que en fcdraw/u15): sel fuera de
0x30a..0x30f deja itemid = -1 y el original indexaria namebase-0x2d
(lectura OOB); e9d0 > 0x0f indexaria items fuera del buffer del CLI;
tipos de itemdb > 0x3f indexarian sprtab fuera del buffer del CLI.
Solo sel 0x30a..0x30f, e9d0 0..0x0f, tipos 0..0x3f.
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
    v &= 0xffff
    return v - 65536 if v > 32767 else v


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def hx(v):
    return format(v & M32, "x")


TBL0 = [0, 0, 20, 20, 20, 20, 30, 30, 30, 3, 3, 30, 10, 10]
TBL3 = [10, 10, 10, 10, 5, 5, 5, 5, 5, 5, 5, 25, 25, 5, 5, 5, 5]
TBL5 = [5, 15, 15, 15, 5, 5, 5, 5, 5, 5, 5, 15, 15, 5, 5, 5, 5]
RESULT_IDS = [0x2C2, 0x2C3, 0x2C4, 0x2C5, 0x2C6, 0x2C7]


def get_item_at(items, e9d0u):
    off = s8(e9d0u & 0xFF) * 0x6A
    if off < 0 or off + 1 >= len(items):
        raise IndexError("items OOB (caso prohibido)")
    return s16(items[off] | (items[off + 1] << 8))


def get_rate(items, db, e9d0u, sel):
    id2 = get_item_at(items, e9d0u)
    if id2 < 0:
        return 0

    def d(i):
        off = id2 * 9 + i
        return db[off] if 0 <= off < len(db) else 0

    k = (sel - 0x30A) & 0xFFFFFFFF
    if k == 0:
        base = 3
        if d(0) <= 0xD:
            base = TBL0[d(0)]
    elif k == 1:
        v = d(0)
        if v > 0xD:
            base = 3
        elif (1 << v) & 0x67C:
            base = 0x19
        elif (1 << v) & 0x3803:
            base = 0xA
        else:
            base = 3
    elif k == 2:
        base = 0xF
    elif k == 3:
        base = 3
        if d(0) <= 0x10:
            base = TBL3[d(0)]
    elif k == 4:
        v = d(0)
        if v < 0x11:
            if (1 << v) & 0x1C180:
                base = 0xF
            elif (1 << v) & 0x3E7F:
                base = 5
            else:
                base = 3
        else:
            base = 3
    elif k == 5:
        base = 3
        if d(0) <= 0x10:
            base = TBL5[d(0)]
    else:
        base = 3
    add = s8(d(1)) * 10 + s8(d(2)) * 2 + base
    add = s16(add & 0xFFFF)
    if add > 100:
        add = 100
    return add


def get_item_id(sel):
    idx = (sel - 0x30A) & 0xFFFF
    if idx < 6:
        return RESULT_IDS[idx]
    return -1


def pad_records(entries, stride, count):
    buf = bytearray(count * stride)
    for k, e in enumerate(entries[:count]):
        idx, txt = e
        b = txt.encode()[: stride - 1]
        off = idx * stride
        buf[off : off + len(b)] = b
    return buf


def mirror_dmelting(split, ybase, w, h, is_pad, dev, e9d0u, sel, a8c,
                    gc4, db, spt, records, items, scol, loc):
    """records: [(idx, texto)] empaquetados a stride 0x2d."""
    inv = []
    ops = []
    fds = dgx = dgw = gsc = gfb = gsa = gss = 0
    gdi5 = gsi9 = gdx = dts = gisc = 0
    db = (bytes(db) + bytes(9 * 0x400))[: 9 * 0x400]
    spt = (list(spt) + [0] * 0x40)[:0x40]
    names = pad_records(records, 0x2D, 0x400)
    items = bytes(items)

    def nstr(idx):
        off = idx * 0x2D
        if off < 0 or off >= len(names):
            return ""
        end = names.find(0, off)
        if end < 0:
            end = len(names)
        return names[off:end].decode("latin1")

    def loc_of(key):
        return loc.get(key, key)

    if is_pad:
        gss += 1
        inv.append("s3")
        gdx += 1
        inv.append("E%d,%d,%d,4,0,1" % (gc4, split, ybase))
    elif dev == 2:
        gsa += 1
        inv.append("a125")
        gsc += 1
        inv.append("c0")
        gfb += 1
        inv.append("f0,0,%d,%d,0,0" % (w, h))
    else:
        gdi5 += 1
        inv.append("I%d,%d,%d,4,1" % (gc4, split, ybase))

    dgx += 1
    inv.append("U%d,%d,280,270,0,2" % (split - 0x8C, ybase - 0x7C))
    dgw += 1
    inv.append("W%d,%d,94,0,17" % (split - 0x88, ybase - 0x78))
    gsc += 1
    inv.append("c14604254")
    dts += 1
    inv.append("T%d,%d,4" % (split - 0x5D, ybase - 0x6E))
    dgx += 1
    inv.append("U%d,%d,230,50,0,3" % (split - 0x73, ybase - 0x4F))
    gsc += 1
    inv.append("c3229299")
    gfb += 1
    inv.append("f%d,%d,130,16,0,1" % (split - 0x71, ybase - 0x4D))
    gsc += 1
    inv.append("c7772367")
    fds += 1
    ops.append("d:KEY_STR_49,%s,%s,1;" % (hx(split - 0x32),
                                          hx(ybase - 0x4D)))
    gdi5 += 1
    inv.append("I%d,%d,%d,1,0" % (a8c, split - 0x5F, ybase - 0x3B))

    if sel >= 0:
        spr = spt[s8(db[sel * 9 + 8])]
        row = 0x12 * s8(db[sel * 9 + 3])
        gsi9 += 1
        inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split - 0x5F,
                                                 ybase - 0x39, spr, row))
        gsc += 1
        inv.append("c14150911")
        fds += 1
        ops.append("d:%s,%s,%s,0;" % (nstr(sel), hx(split - 0x41),
                                      hx(ybase - 0x39)))

    gsc += 1
    inv.append("c3554915")
    gfb += 1
    inv.append("f%d,%d,230,135,0,1" % (split - 0x73, ybase - 0x16))
    dgx += 1
    inv.append("U%d,%d,220,37,0,5" % (split - 0x6E, ybase - 0xC))
    gdi5 += 1
    inv.append("I%d,%d,%d,1,0" % (a8c, split - 0x5A, ybase - 6))

    e9d0 = s8(e9d0u & 0xFF)
    namebuf = ""
    if e9d0 >= 0:
        off = e9d0 * 0x6A
        idv = get_item_at(items, e9d0u)
        if idv >= 0:
            spr = spt[s8(db[idv * 9 + 8])]
            row = 0x12 * s8(db[idv * 9 + 3])
            gsi9 += 1
            inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split - 0x5A,
                                                     ybase - 3, spr,
                                                     row))
            c = s8(items[off + 0x12])
            gisc += 1
            inv.append("g%d" % c)
            gsc += 1
            inv.append("c%d" % scol)
            fds += 1
            ops.append("d:%s,%s,%s,1;" % (nstr(idv), hx(split + 0xA),
                                          hx(ybase - 1)))
        gsc += 1
        inv.append("c15381353")
        rate = get_rate(items, db, e9d0u, sel)
        t1 = s16(cdiv(rate, 20) & 0xFFFF)
        cnt = s16(items[off + 0x10] | (items[off + 0x11] << 8))
        total = t1 + 1 + s16(cdiv(cnt, 30) & 0xFFFF)
        fmt = loc_of("KEY_STR_1946")
        itemid = get_item_id(sel)
        nm = loc_of(nstr(itemid))
        if "%" in fmt:
            namebuf = fmt % (nm, total)
        else:
            namebuf = fmt
        fds += 1
        ops.append("d:%s,%s,%s,1;" % (namebuf, hx(split),
                                      hx(ybase + 0x29)))
    else:
        gsc += 1
        inv.append("c10680063")
        fds += 1
        ops.append("d:KEY_STR_50,%s,%s,1;" % (hx(split),
                                              hx(ybase - 1)))

    dgw += 1
    inv.append("W%d,%d,136,1,16" % (split, ybase + 0x47))
    gsc += 1
    inv.append("c55551" if (e9d0u & 0xFF) <= 0x7F else "c11184810")
    fds += 1
    ops.append("d:KEY_STR_51,%s,%s,1;" % (hx(split),
                                          hx(ybase + 0x49)))

    return {
        "inv": ";".join(inv),
        "ops": "".join(ops),
        "fds": fds,
        "dgx": dgx,
        "dgw": dgw,
        "gsc": gsc,
        "gfb": gfb,
        "gsa": gsa,
        "gss": gss,
        "gdi5": gdi5,
        "gsi9": gsi9,
        "gdx": gdx,
        "dts": dts,
        "gisc": gisc,
        "namebuf": namebuf,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "dmelting"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        if line.startswith("inv="):
            got["inv"] = line[4:]
        elif line.startswith("ops="):
            got["ops"] = line[4:]
        elif line.startswith("fds="):
            counters, _, namebuf = line.partition("namebuf=")
            got["namebuf"] = namebuf
            for tok in counters.split():
                k, _, v = tok.partition("=")
                if k != "namebuf":
                    got[k] = int(v)
    return got


CASES = []


def case(name, **kw):
    kw.setdefault("split", 240)
    kw.setdefault("ybase", 160)
    kw.setdefault("w", 480)
    kw.setdefault("h", 320)
    kw.setdefault("is_pad", 0)
    kw.setdefault("dev", 0)
    kw.setdefault("e9d0u", 0)
    kw.setdefault("sel", 0x30B)
    kw.setdefault("a8c", 0x55)
    kw.setdefault("gc4", 0x77)
    kw.setdefault("db", [])
    kw.setdefault("spt", [11, 22, 33])
    kw.setdefault("records", [])
    kw.setdefault("items", [])
    kw.setdefault("scol", 0x123)
    kw.setdefault("loc", {})
    CASES.append((name, kw))


def items_bytes(e9d0u, itid=0x3A, icnt=60, icol=3):
    b = bytearray(0x6A * 0x10)
    off = s8(e9d0u) * 0x6A
    b[off] = itid & 0xFF
    b[off + 1] = (itid >> 8) & 0xFF
    b[off + 0x10] = icnt & 0xFF
    b[off + 0x11] = (icnt >> 8) & 0xFF
    b[off + 0x12] = icol & 0xFF
    return b


def main():
    case("full",
         e9d0u=1, sel=0x30B,
         db=[0] * 9 * 8,
         records=[(0x30B, "KEY_STR_400"), (0x2C3, "KEY_STR_401")],
         items=items_bytes(1),
         loc={"KEY_STR_1946": "%s+%d"})
    case("rate_cap",
         e9d0u=2, sel=0x30A,
         db=[0] * 9 * 8 + [0x0A, 0x09, 0x19] + [0] * (9 * 8 - 3),
         records=[(0x30A, "KEY_STR_402"), (0x2C2, "KEY_STR_403")],
         items=items_bytes(2),
         loc={"KEY_STR_1946": "%s x%d"})
    case("e9d0_neg",
         e9d0u=0xFF, sel=0x30B,
         records=[(0x30B, "KEY_STR_400"), (0x2C3, "KEY_STR_401")],
         loc={"KEY_STR_1946": "%s+%d"})
    case("pad",
         e9d0u=1, sel=0x30B, is_pad=1,
         records=[(0x30B, "KEY_STR_400"), (0x2C3, "KEY_STR_401")],
         items=items_bytes(1),
         loc={"KEY_STR_1946": "%s+%d"})
    case("dev2",
         e9d0u=1, sel=0x30B, dev=2, w=640, h=360,
         records=[(0x30B, "KEY_STR_400"), (0x2C3, "KEY_STR_401")],
         items=items_bytes(1),
         loc={"KEY_STR_1946": "%s+%d"})
    case("e9d0_0x80",
         e9d0u=0x80, sel=0x30B,
         records=[(0x30B, "KEY_STR_400"), (0x2C3, "KEY_STR_401")],
         loc={"KEY_STR_1946": "%s+%d"})
    case("id_neg",
         e9d0u=3, sel=0x30C,
         records=[(0x30C, "KEY_STR_404"), (0x2C4, "KEY_STR_405")],
         items=items_bytes(3, itid=0xFFFF, icnt=45),
         loc={"KEY_STR_1946": "%s+%d"})
    case("loc_fallback",
         e9d0u=1, sel=0x30B,
         records=[(0x30B, "KEY_STR_400"), (0x2C3, "KEY_STR_401")],
         items=items_bytes(1))
    case("spr_row",
         e9d0u=4, sel=0x30D,
         db=[0] * 9 * 0x2C3 +
             [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2] +
             [0] * (9 * 0x10),
         records=[(0x30D, "KEY_STR_406"), (0x2C5, "KEY_STR_407")],
         items=items_bytes(4, itid=0x2C3, icnt=90, icol=7),
         scol=0x456,
         loc={"KEY_STR_1946": "%s+%d"})

    fails = 0
    for name, kw in CASES:
        kw2 = dict(kw)
        kw2.pop("db2", None)
        exp = mirror_dmelting(**kw2)
        args = [
            "split=%d" % kw2["split"], "ybase=%d" % kw2["ybase"],
            "w=%d" % kw2["w"], "h=%d" % kw2["h"],
            "is_pad=%d" % kw2["is_pad"], "dev=%d" % kw2["dev"],
            "e9d0=0x%x" % kw2["e9d0u"], "sel=%d" % kw2["sel"],
            "a8c=0x%x" % kw2["a8c"], "gc4=0x%x" % kw2["gc4"],
            "scol=0x%x" % kw2["scol"],
        ]
        if kw2["db"]:
            args.append("db=" + ",".join(str(b) for b in kw2["db"]))
        args.append("spt=" + ",".join(str(v) for v in kw2["spt"]))
        for idx, txt in kw2["records"]:
            args.append("nameat=%d:%s" % (idx, txt))
        if kw2["items"]:
            ioff = s8(kw2["e9d0u"]) * 0x6A
            ib = kw2["items"]
            args.append("itid=%d" % ib[ioff])
            args.append("itid2=%d" % ib[ioff + 1])
            args.append("icnt=%d" % ib[ioff + 0x10])
            args.append("icnt2=%d" % ib[ioff + 0x11])
            args.append("icol=%d" % ib[ioff + 0x12])
        for k, v in kw2["loc"].items():
            args.append("loc=%s=%s" % (k, v))
        got = run_c(args)

        bad = []
        if got.get("inv") != exp["inv"]:
            bad.append("inv")
        if got.get("ops") != exp["ops"]:
            bad.append("ops")
        for k in ("fds", "dgx", "dgw", "gsc", "gfb", "gsa", "gss",
                  "gdi5", "gsi9", "gdx", "dts", "gisc", "namebuf"):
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
    print("%d casos OK" % len(CASES))
    return 0


if __name__ == "__main__":
    sys.exit(main())
