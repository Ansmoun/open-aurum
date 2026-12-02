#!/usr/bin/env python3
"""Golden de drawForgeInchant @ELF 0x41504..0x419d0 (Ghidra 0x51504, u23).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_forge_inchant + shop_forge_draw_dark_background). Cada caso
compara la linea inv= (log de hooks, tokens en orden de llamada:
E=0x79736, U=drawGameUIBox, W=drawGameUIWidthBox, n=GL_SetFontType,
T=drawThickString, c=GRP_SetColor, f=GRP_FillBox, a=GRP_SetAlpha,
s=GRP_SetScale, g=getItemStrColor, I=GRP_DrawImageFull,
J=GRP_DrawSubImageFull), el ops= completo (log forge_ops: d: con el
string real y flag %x) y los contadores + namebuf contra el binario
(CLI 'shop dinchant').

Fuente: desensamblado capstone + pseudocodigo Ghidra
(extracted/pdc/drawForgeInchant.c; docs/contract_shop.md +
port/src/shop.h). Estructura (todas las citas en port/src/shop.c):
- drawDarkBackground @0x401b4 (compartido, u21).
- Cabecera: ui_box(split-0x8c, ybase-0x7c, 0x118, 0x10e, 0, 2);
  width_box(split-0x88, ybase-0x78, 0x6e, [sp]=0x11); SetColor 0x94a6c4;
  font(2); thick("KEY_STR_38" @0x7679d, split-0x55, ybase-0x6e, 4);
  font(1); ui_box(split-0x73, ybase-0x5e, 0xe6, 0x3a, 0, 3);
  SetColor 0x314673; fill(split-0x71, ybase-0x5c, 0x50, 0x10, 0, 1);
  SetColor 0x7698cf; str("KEY_STR_39" @0x767a8, split-0x4b,
  ybase-0x5c, 1); DrawImage(assets+0x8c, split-0x6b, ybase-0x4a, 0, 0)
  (r3=0, vs soketting 1).
- Bloque crystal INCONDICIONAL: P = *(GOT 0x79834 -> 0x11cc42);
  sel = (s16)*P; DrawSubImage(split-0x5f, ybase-0x46, 0x12, 0x12,
  sprtab[(s8)db[sel*9+8]], 0x12*(s8)db[sel*9+3], 0, 1, 0) @0x5162a;
  setColor(getItemStrColor((s8)P[0x12])); sprintf(namebuf, "%s(%d/%d)"
  @0x767be, loc("KEY_STR_40"), (s8)P[0xc], 0xf); str(namebuf,
  split+0x23, ybase-0x5c, 1); strcpy(namebuf, P+0x2a); str(namebuf,
  split-0x45, ybase-0x46, 0) (flag 0, unico de la escena).
- setColor(0xffffff); DOS ramas por db[sel*9] (cmp #8 bhi 0x51722) y
  (s8)P[0xc] (cmp #0xf):
  tipo<=8, !=0xf: bonus = 2 o tabla @0x77830 = {3,4,5,8,0xb,0x11,0x17,
  0x1d,0x23,0x32,0x37,0x3c,0x4b,0x64} si (u32)((s8)c-1) <= 0xd;
  sprintf(namebuf, "%s: %d-%d >> %d-%d" @0x767c8, loc("KEY_STR_163"),
  v14, v16, v14+bonus, v16+bonus).
  tipo<=8, ==0xf: sprintf(namebuf, "%s: %d-%d" @0x767db, ..., v14, v16).
  tipo>8, ==0xf: sprintf(namebuf, "%s: %d" @0x75e46, loc("KEY_STR_133"),
  v14). tipo>8, resto: sprintf(namebuf, "%s: %d >> %d" @0x767f1, ...,
  v14, v14+2). str(namebuf, split, ybase-0x34, 1).
- setColor(0x363e63); fill(split-0x73, ybase-0x20, 0xe6, 0x9c, 0, 1);
  setColor(0x576c92); fill(split-0x71, ybase-0x1e, 0x78, 0x10, 0, 1);
  setColor(0xd7ecff); str("KEY_STR_41" @0x767fe, split-0x37,
  ybase-0x1e, 1); ui_box(split-0x62, ybase-0xc, 0xc4, 0x25, 0, 5);
  DrawImage(assets+0x8c, split-0x4d, ybase-6, 1, 0).
- e9d0 = (s8)*(u8*)0x10e9d0: >= 0 -> id = (s16)items[(s8)e9d0*0x6a];
  id >= 0 -> DrawSubImage(split-0x4d, ybase-3, 0x12, 0x12, spr, row, 0,
  1, 0) @0x518a6; setColor(getItemStrColor((s8)items[...+0x12]));
  str(namebase+0x2d*id, split+0xc, ybase-1, 1). Comun: SetColor
  0xeab369 @0x518dc; rate = 100 si (s8)P[0xc] <= 3; (u8)(c*247+0x7f)
  si 4..0xb; 0x19 si 0xc..0xd; 0xa si >0xd; sprintf(namebuf, "%s %d%s"
  @0x76814, loc("KEY_STR_47"), (s8)rate, "%"); str(namebuf, split,
  ybase+0x1c, 1). Probabilidad: KEY_STR_44 si id == 0x31c o (s8)c < 0
  o <= 5; KEY_STR_45 si <= 0xa; KEY_STR_46 resto; strcpy(namebuf, key);
  str(namebuf, split, ybase+0x30, 1).
- e9d0 < 0 -> SetColor 0xa2f6ff; str("KEY_STR_42" @0x7683d, split+0xc,
  ybase-1, 1). Comun final: width_box(split, ybase+0x56, 0x88, [sp]=0x10);
  SetColor((u8)e9d0 > 0x7f ? 0xaaaaaa : 0xd8ff); str("KEY_STR_43"
  @0x76848, split, ybase+0x58, 1). drawCancelButton (bl 0x60bdc
  @0x519ca): touch-only, omitido (precedent selecthero.c:277).

UB evitado en los casos: e9d0 > 0x0f indexaria items fuera del buffer
del CLI; sel del crystal rec se mantiene en 0..0x3ff. Solo e9d0
0..0x0f (o 0xff/0x80 para la rama negativa), tipos 0..0x3f.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

M32 = 0xFFFFFFFF

BONUS_TAB = [0x03, 0x04, 0x05, 0x08, 0x0b, 0x11, 0x17,
             0x1d, 0x23, 0x32, 0x37, 0x3c, 0x4b, 0x64]


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 65536 if v > 32767 else v


def hx(v):
    return format(v & M32, "x")


def pad_records(entries, stride, count):
    buf = bytearray(count * stride)
    for k, e in enumerate(entries[:count]):
        idx, txt = e
        b = txt.encode()[: stride - 1]
        off = idx * stride
        buf[off: off + len(b)] = b
    return buf


def mirror_dinchant(split, ybase, w, h, is_pad, dev, e9d0u, a8c,
                    gc4, db, spt, records, rectype, recname, reclvl,
                    reccol, rev14, rev16, items, scol, loc):
    """records: [(idx, texto)] a stride 0x2d; rectype/recname/reclvl/
    reccol/rev14/rev16: crystal rec P (0x11cc42, struct 0x6a)."""
    inv = []
    ops = []
    fds = dgx = dgw = gsc = gfb = gsa = gss = 0
    gdi5 = gsi9 = gdx = dts = gisc = 0
    db = (bytes(db) + bytes(9 * 0x400))[: 9 * 0x400]
    spt = (list(spt) + [0] * 0x40)[:0x40]
    names = pad_records(records, 0x2D, 0x400)
    items = (bytes(items) + bytes(0x6A * 0x10))[: 0x6A * 0x10]
    rec = bytearray(0x40)
    rec[0] = rectype & 0xFF
    rec[1] = (rectype >> 8) & 0xFF
    rec[0xC] = reclvl & 0xFF
    rec[0x12] = reccol & 0xFF
    rec[0x14] = rev14 & 0xFF
    rec[0x15] = (rev14 >> 8) & 0xFF
    rec[0x16] = rev16 & 0xFF
    rec[0x17] = (rev16 >> 8) & 0xFF
    rb = recname.encode()[:0x14]
    rec[0x2A: 0x2A + len(rb)] = rb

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
    inv.append("W%d,%d,110,0,17" % (split - 0x88, ybase - 0x78))
    gsc += 1
    inv.append("c9742020")
    inv.append("n2")
    dts += 1
    inv.append("T%d,%d,4" % (split - 0x55, ybase - 0x6E))
    inv.append("n1")
    dgx += 1
    inv.append("U%d,%d,230,58,0,3" % (split - 0x73, ybase - 0x5E))
    gsc += 1
    inv.append("c3229299")
    gfb += 1
    inv.append("f%d,%d,80,16,0,1" % (split - 0x71, ybase - 0x5C))
    gsc += 1
    inv.append("c7772367")
    fds += 1
    ops.append("d:KEY_STR_39,%s,%s,1;" % (hx(split - 0x4B),
                                          hx(ybase - 0x5C)))
    gdi5 += 1
    inv.append("I%d,%d,%d,0,0" % (a8c, split - 0x6B, ybase - 0x4A))

    sel = s16(rec[0] | (rec[1] << 8))
    c = s8(rec[0xC])
    spr = spt[s8(db[sel * 9 + 8])]
    row = 0x12 * s8(db[sel * 9 + 3])
    gsi9 += 1
    inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split - 0x5F,
                                             ybase - 0x46, spr, row))
    gisc += 1
    inv.append("g%d" % s8(rec[0x12]))
    gsc += 1
    inv.append("c%d" % scol)
    namebuf = "%s(%d/%d)" % (loc_of("KEY_STR_40"), c, 15)
    fds += 1
    ops.append("d:%s,%s,%s,1;" % (namebuf, hx(split + 0x23),
                                  hx(ybase - 0x5C)))
    namebuf = rec[0x2A:].split(b"\0")[0].decode("latin1")
    fds += 1
    ops.append("d:%s,%s,%s,0;" % (namebuf, hx(split - 0x45),
                                  hx(ybase - 0x46)))

    gsc += 1
    inv.append("c16777215")
    v14 = s16(rec[0x14] | (rec[0x15] << 8))
    v16 = s16(rec[0x16] | (rec[0x17] << 8))
    if db[sel * 9] <= 8:
        if c == 0xF:
            namebuf = "%s: %d-%d" % (loc_of("KEY_STR_163"), v14, v16)
        else:
            bonus = 2
            if (c - 1) & M32 <= 0xD:
                bonus = BONUS_TAB[c - 1]
            namebuf = "%s: %d-%d >> %d-%d" % (loc_of("KEY_STR_163"),
                                              v14, v16,
                                              v14 + bonus, v16 + bonus)
    else:
        if c == 0xF:
            namebuf = "%s: %d" % (loc_of("KEY_STR_133"), v14)
        else:
            namebuf = "%s: %d >> %d" % (loc_of("KEY_STR_133"), v14,
                                        v14 + 2)
    fds += 1
    ops.append("d:%s,%s,%s,1;" % (namebuf, hx(split), hx(ybase - 0x34)))

    gsc += 1
    inv.append("c3554915")
    gfb += 1
    inv.append("f%d,%d,230,156,0,1" % (split - 0x73, ybase - 0x20))
    gsc += 1
    inv.append("c5729426")
    gfb += 1
    inv.append("f%d,%d,120,16,0,1" % (split - 0x71, ybase - 0x1E))
    gsc += 1
    inv.append("c14150911")
    fds += 1
    ops.append("d:KEY_STR_41,%s,%s,1;" % (hx(split - 0x37),
                                          hx(ybase - 0x1E)))
    dgx += 1
    inv.append("U%d,%d,196,37,0,5" % (split - 0x62, ybase - 0xC))
    gdi5 += 1
    inv.append("I%d,%d,%d,1,0" % (a8c, split - 0x4D, ybase - 6))

    e9d0 = s8(e9d0u & 0xFF)
    if e9d0 >= 0:
        off = e9d0 * 0x6A
        idv = s16(items[off] | (items[off + 1] << 8))
        if idv >= 0:
            spr = spt[s8(db[idv * 9 + 8])]
            row = 0x12 * s8(db[idv * 9 + 3])
            gsi9 += 1
            inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split - 0x4D,
                                                     ybase - 3, spr,
                                                     row))
            gisc += 1
            inv.append("g%d" % s8(items[off + 0x12]))
            gsc += 1
            inv.append("c%d" % scol)
            fds += 1
            ops.append("d:%s,%s,%s,1;" % (nstr(idv), hx(split + 0xC),
                                          hx(ybase - 1)))
        gsc += 1
        inv.append("c15381353")
        if c > 3:
            if c > 0xB:
                rate = 0x0A if c > 0xD else 0x19
            else:
                rate = (c * 247 + 0x7F) & 0xFF
        else:
            rate = 0x64
        namebuf = "%s %d%s" % (loc_of("KEY_STR_47"), s8(rate), "%")
        fds += 1
        ops.append("d:%s,%s,%s,1;" % (namebuf, hx(split),
                                      hx(ybase + 0x1C)))
        if idv == 0x31C or c < 0 or c <= 5:
            pkey = "KEY_STR_44"
        elif c <= 0xA:
            pkey = "KEY_STR_45"
        else:
            pkey = "KEY_STR_46"
        namebuf = loc_of(pkey)
        fds += 1
        ops.append("d:%s,%s,%s,1;" % (namebuf, hx(split),
                                      hx(ybase + 0x30)))
    else:
        gsc += 1
        inv.append("c10680063")
        fds += 1
        ops.append("d:KEY_STR_42,%s,%s,1;" % (hx(split + 0xC),
                                              hx(ybase - 1)))

    dgw += 1
    inv.append("W%d,%d,136,1,16" % (split, ybase + 0x56))
    gsc += 1
    inv.append("c55551" if (e9d0u & 0xFF) <= 0x7F else "c11184810")
    fds += 1
    ops.append("d:KEY_STR_43,%s,%s,1;" % (hx(split), hx(ybase + 0x58)))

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
    out = subprocess.run([BIN, "x", "shop", "dinchant"] + args,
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
    kw.setdefault("a8c", 0x55)
    kw.setdefault("gc4", 0x77)
    kw.setdefault("db", [])
    kw.setdefault("spt", [11, 22, 33])
    kw.setdefault("records", [])
    kw.setdefault("rectype", 0)
    kw.setdefault("recname", "")
    kw.setdefault("reclvl", 7)
    kw.setdefault("reccol", 3)
    kw.setdefault("rev14", 100)
    kw.setdefault("rev16", 200)
    kw.setdefault("items", [])
    kw.setdefault("scol", 0x123)
    kw.setdefault("loc", {})
    CASES.append((name, kw))


def items_bytes(e9d0u, itid=0x3A, icol=3):
    b = bytearray(0x6A * 0x10)
    off = s8(e9d0u) * 0x6A
    b[off] = itid & 0xFF
    b[off + 1] = (itid >> 8) & 0xFF
    b[off + 0x12] = icol & 0xFF
    return b


def main():
    case("full",
         e9d0u=1, rectype=0x30A, recname="KEY_STR_500", reclvl=7,
         records=[(0x30B, "KEY_STR_600")],
         items=items_bytes(1),
         loc={"KEY_STR_40": "LVL", "KEY_STR_47": "RATE",
              "KEY_STR_163": "STAT", "KEY_STR_133": "RARE",
              "KEY_STR_44": "A", "KEY_STR_45": "B",
              "KEY_STR_46": "C"})
    case("loc_fallback",
         e9d0u=1, rectype=0x30A, recname="KEY_STR_500",
         records=[(0x30B, "KEY_STR_600")],
         items=items_bytes(1))
    case("e9d0_neg",
         e9d0u=0xFF, rectype=0x30A, recname="KEY_STR_500")
    case("pad",
         e9d0u=1, is_pad=1, rectype=0x30A, recname="KEY_STR_500",
         records=[(0x30B, "KEY_STR_600")],
         items=items_bytes(1),
         loc={"KEY_STR_47": "RATE"})
    case("dev2",
         e9d0u=1, dev=2, w=640, h=360, rectype=0x30A,
         recname="KEY_STR_500", records=[(0x30B, "KEY_STR_600")],
         items=items_bytes(1))
    case("e9d0_0x80",
         e9d0u=0x80, rectype=0x30A, recname="KEY_STR_500")
    case("id_neg",
         e9d0u=2, rectype=0x30B, recname="KEY_STR_501",
         items=items_bytes(2, itid=0xFFFF),
         loc={"KEY_STR_47": "RATE"})
    case("spr_row",
         e9d0u=3, rectype=0x30C, recname="KEY_STR_502",
         db=[0] * 9 * 0x30C +
            [0] * 3 + [3] + [0] * 4 + [2] +
            [0] * (9 * 0x2B) +
            [0] * 3 + [1] + [0] * 4 + [5] +
            [0] * (9 * 0x10),
         records=[(0x30D, "KEY_STR_601")],
         items=items_bytes(3, itid=0x30D, icol=7),
         scol=0x456,
         loc={"KEY_STR_47": "RATE"})
    case("bonus_tab",
         e9d0u=0, rectype=5, reclvl=5, recname="KEY_STR_503",
         loc={"KEY_STR_40": "LVL", "KEY_STR_163": "STAT",
              "KEY_STR_47": "RATE", "KEY_STR_45": "B"})
    case("rate_c4",
         e9d0u=0, rectype=1, reclvl=4, recname="KEY_STR_504",
         loc={"KEY_STR_47": "RATE", "KEY_STR_44": "A"})
    case("rate_c12",
         e9d0u=0, rectype=1, reclvl=12, recname="KEY_STR_505",
         loc={"KEY_STR_47": "RATE", "KEY_STR_46": "C"})
    case("rate_c14",
         e9d0u=0, rectype=1, reclvl=14, recname="KEY_STR_506",
         loc={"KEY_STR_47": "RATE", "KEY_STR_46": "C"})
    case("c15_lo",
         e9d0u=0, rectype=2, reclvl=0xF, recname="KEY_STR_507",
         loc={"KEY_STR_40": "LVL", "KEY_STR_163": "STAT",
              "KEY_STR_47": "RATE", "KEY_STR_44": "A"})
    case("c15_hi",
         e9d0u=0, rectype=2, reclvl=0xF,
         db=[0] * 9 * 2 + [9] + [0] * 8,
         recname="KEY_STR_508",
         loc={"KEY_STR_40": "LVL", "KEY_STR_133": "RARE",
              "KEY_STR_47": "RATE", "KEY_STR_44": "A"})
    case("id_31c",
         e9d0u=1, rectype=3, reclvl=9, recname="KEY_STR_509",
         items=items_bytes(1, itid=0x31C),
         loc={"KEY_STR_47": "RATE", "KEY_STR_44": "A"})
    case("prob_neg",
         e9d0u=1, rectype=3, reclvl=0xF3, recname="KEY_STR_510",
         items=items_bytes(1),
         loc={"KEY_STR_40": "LVL", "KEY_STR_163": "STAT",
              "KEY_STR_47": "RATE", "KEY_STR_44": "A"})

    fails = 0
    for name, kw in CASES:
        exp = mirror_dinchant(**kw)
        args = [
            "split=%d" % kw["split"], "ybase=%d" % kw["ybase"],
            "w=%d" % kw["w"], "h=%d" % kw["h"],
            "is_pad=%d" % kw["is_pad"], "dev=%d" % kw["dev"],
            "e9d0=0x%x" % kw["e9d0u"],
            "a8c=0x%x" % kw["a8c"], "gc4=0x%x" % kw["gc4"],
            "scol=0x%x" % kw["scol"],
        ]
        if kw["db"]:
            args.append("db=" + ",".join(str(b) for b in kw["db"]))
        args.append("spt=" + ",".join(str(v) for v in kw["spt"]))
        for idx, txt in kw["records"]:
            args.append("nameat=%d:%s" % (idx, txt))
        args.append("rectype=%d" % kw["rectype"])
        args.append("reclvl=%d" % kw["reclvl"])
        args.append("reccol=%d" % kw["reccol"])
        args.append("rev14=%d" % kw["rev14"])
        args.append("rev16=%d" % kw["rev16"])
        if kw["recname"]:
            args.append("recname=%s" % kw["recname"])
        if kw["items"]:
            ioff = s8(kw["e9d0u"]) * 0x6A
            ib = kw["items"]
            args.append("itid=%d" % ib[ioff])
            args.append("itid2=%d" % ib[ioff + 1])
            args.append("icol=%d" % ib[ioff + 0x12])
        for k, v in kw["loc"].items():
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
