#!/usr/bin/env python3
"""Golden de drawForgeSoketting @ELF 0x41a2c..0x41cc6 (Ghidra 0x51a2c, u22).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_forge_soketting + shop_forge_draw_dark_background). Cada caso
compara la linea inv= (log de hooks, tokens en orden de llamada:
E=s97636/s9240/s9230/s9228/s69370, U=drawGameUIBox, W=drawGameUIWidthBox,
n=GL_SetFontType, T=drawThickString, c=GRP_SetColor, f=GRP_FillBox,
a=GRP_SetAlpha, s=GRP_SetScale, g=getItemStrColor, I=GRP_DrawImageFull,
J=GRP_DrawSubImageFull), el ops= completo (log forge_ops: d:/D: con el
string real) y los contadores + namebuf contra el binario (CLI
'shop dsketting').

Fuente: desensamblado capstone (docs/contract_shop.md + port/src/shop.h).
Estructura (todas las citas en port/src/shop.c):
- drawDarkBackground @0x401b4 (compartido, u21): isPad() -> SetScale(3) +
  DrawImageEX(forge_grp+0xc4, split, ybase, 4, 0, 1) bl 0x79736;
  getDeviceType()==2 -> SetAlpha(0x7d) + SetColor(0) + FillBox(0,0,w,h,0,0);
  si no DrawImageFull(forge_grp+0xc4, split, ybase, 4, 1) bl 0x6964a.
- Cabecera: ui_box(split-0x8c, ybase-0x7c, 0x118, 0x10e, 0, 2);
  width_box(split-0x88, ybase-0x78, 0x5e, [sp]=0x11); SetColor 0x94a6c4;
  font(2); thick("KEY_STR_48" @0x76853, split-0x5d, ybase-0x6e, 4);
  font(1); ui_box(split-0x73, ybase-0x4f, 0xe6, 0x32, 0, 3);
  SetColor 0x314673; fill(split-0x71, ybase-0x4d, 0x82, 0x10, 0, 1);
  SetColor 0x7698cf; str("KEY_STR_1552" @0x7685e, split-0x32,
  ybase-0x4d, 1); DrawImage(assets+0x8c, split-0x5a, ybase-0x3b, 1, 0).
- Bloque crystal INCONDICIONAL (sin gate, vs melting @0x4129a):
  sel = (s16)*(item_ptr[0]) (GOT 0x79624 @0x41b0c-1e);
  DrawSubImage(split-0x5a, ybase-0x38, 0x12, 0x12, sprtab[(s8)db[sel*9+8]],
  0x12*(s8)db[sel*9+3], 0, 1, 0) @0x41b54; SetColor 0xd7ecff;
  str(rec+0x2a, split, ybase-0x39, 1) @0x41b6e (asimetria -0x38/-0x39 del
  original, 1:1).
- Comun: SetColor 0x363e63; fill(split-0x73, ybase-0x16, 0xe6, 0x87, 0, 1);
  ui_box(split-0x6e, ybase-0xc, 0xdc, 0x25, 0, 5); DrawImage(assets+0x8c,
  split-0x5a, ybase-6, 1, 0).
- e9d0 = (s8)*(u8*)0x10e9d0: >= 0 -> id = (s16)items[(s8)e9d0*0x6a];
  id >= 0 -> DrawSubImage(split-0x5a, ybase-3, 0x12, 0x12, spr, row, 0, 1,
  0) @0x41c06; SetColor(getItemStrColor((s8)items[...+0x12])) bl 0x29b40
  (@0x39b40 Ghidra) + 0x79228; str(namebase+0x2d*id, split, ybase-1, 1)
  @0x41c36. Comun: SetColor 0xeab369 @0x41c3c; fmtstr =
  getLocalizedString("KEY_STR_56" @0x7686b) bl 0x1cc74; cnt =
  (s8)items[e9d0*0x6a+4] (ldrb [r3,#4] @0x41c60, NO +0x10 como melting);
  sprintf(namebuf, "%s : %d" @0x75feb, fmtstr, cnt) blx 0x1ad34 @0x41c68
  (SIN rate/total); str(namebuf, split, ybase+0x29, 1) @0x41c86.
- e9d0 < 0 -> SetColor 0xa2f6ff; str("KEY_STR_54" @0x76876, split,
  ybase-1, 1). Comun final: width_box(split, ybase+0x47, 0x92, [sp]=0x10)
  (w 0x92, vs melting 0x88); SetColor((u8)e9d0 > 0x7f ? 0xaaaaaa :
  0xd8ff); str("KEY_STR_55" @0x76881, split, ybase+0x49, 1).
  drawCancelButton (bl 0x60bdc @0x41cc0): touch-only, omitido (precedent
  selecthero.c:277).

UB evitado en los casos: e9d0 > 0x0f indexaria items fuera del buffer del
CLI; tipos de itemdb > 0x3f indexarian sprtab fuera del buffer del CLI;
sel del crystal rec se mantiene en 0..0x3ff. Solo e9d0 0..0x0f, tipos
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


def pad_records(entries, stride, count):
    buf = bytearray(count * stride)
    for k, e in enumerate(entries[:count]):
        idx, txt = e
        b = txt.encode()[: stride - 1]
        off = idx * stride
        buf[off: off + len(b)] = b
    return buf


def mirror_dsketting(split, ybase, w, h, is_pad, dev, e9d0u, a8c,
                     gc4, db, spt, records, rectype, recname, items,
                     scol, loc):
    """records: [(idx, texto)] a stride 0x2d; rectype/recname: crystal
    rec via item_ptr[0] (type s16 +0, nombre +0x2a)."""
    inv = []
    ops = []
    fds = dgx = dgw = gsc = gfb = gsa = gss = 0
    gdi5 = gsi9 = gdx = dts = gisc = 0
    db = (bytes(db) + bytes(9 * 0x400))[: 9 * 0x400]
    spt = (list(spt) + [0] * 0x40)[:0x40]
    names = pad_records(records, 0x2D, 0x400)
    items = bytes(items)
    rec = bytearray(0x40)
    rec[0] = rectype & 0xFF
    rec[1] = (rectype >> 8) & 0xFF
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
    inv.append("W%d,%d,94,0,17" % (split - 0x88, ybase - 0x78))
    gsc += 1
    inv.append("c9742020")
    inv.append("n2")
    dts += 1
    inv.append("T%d,%d,4" % (split - 0x5D, ybase - 0x6E))
    inv.append("n1")
    dgx += 1
    inv.append("U%d,%d,230,50,0,3" % (split - 0x73, ybase - 0x4F))
    gsc += 1
    inv.append("c3229299")
    gfb += 1
    inv.append("f%d,%d,130,16,0,1" % (split - 0x71, ybase - 0x4D))
    gsc += 1
    inv.append("c7772367")
    fds += 1
    ops.append("d:KEY_STR_1552,%s,%s,1;" % (hx(split - 0x32),
                                            hx(ybase - 0x4D)))
    gdi5 += 1
    inv.append("I%d,%d,%d,1,0" % (a8c, split - 0x5A, ybase - 0x3B))

    sel = s16(rec[0] | (rec[1] << 8))
    spr = spt[s8(db[sel * 9 + 8])]
    row = 0x12 * s8(db[sel * 9 + 3])
    gsi9 += 1
    inv.append("J%d,%d,18,18,%d,%d,0,1,0" % (split - 0x5A,
                                             ybase - 0x38, spr, row))
    gsc += 1
    inv.append("c14150911")
    fds += 1
    ops.append("d:%s,%s,%s,1;" % (rec[0x2A:].split(b"\0")[0].decode("latin1"),
                                  hx(split), hx(ybase - 0x39)))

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
        idv = s16(items[off] | (items[off + 1] << 8))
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
            ops.append("d:%s,%s,%s,1;" % (nstr(idv), hx(split),
                                          hx(ybase - 1)))
        gsc += 1
        inv.append("c15381353")
        fmtstr = loc_of("KEY_STR_56")
        cnt = s8(items[off + 4])
        namebuf = "%s : %d" % (fmtstr, cnt)
        fds += 1
        ops.append("d:%s,%s,%s,1;" % (namebuf, hx(split),
                                      hx(ybase + 0x29)))
    else:
        gsc += 1
        inv.append("c10680063")
        fds += 1
        ops.append("d:KEY_STR_54,%s,%s,1;" % (hx(split),
                                              hx(ybase - 1)))

    dgw += 1
    inv.append("W%d,%d,146,1,16" % (split, ybase + 0x47))
    gsc += 1
    inv.append("c55551" if (e9d0u & 0xFF) <= 0x7F else "c11184810")
    fds += 1
    ops.append("d:KEY_STR_55,%s,%s,1;" % (hx(split),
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
    out = subprocess.run([BIN, "x", "shop", "dsketting"] + args,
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
    kw.setdefault("items", [])
    kw.setdefault("scol", 0x123)
    kw.setdefault("loc", {})
    CASES.append((name, kw))


def items_bytes(e9d0u, itid=0x3A, cnt4=7, icol=3):
    b = bytearray(0x6A * 0x10)
    off = s8(e9d0u) * 0x6A
    b[off] = itid & 0xFF
    b[off + 1] = (itid >> 8) & 0xFF
    b[off + 4] = cnt4 & 0xFF
    b[off + 0x12] = icol & 0xFF
    return b


def main():
    case("full",
         e9d0u=1, rectype=0x30A, recname="KEY_STR_500",
         records=[(0x30B, "KEY_STR_600")],
         items=items_bytes(1),
         loc={"KEY_STR_56": "CRYSTAL"})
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
         loc={"KEY_STR_56": "CRYSTAL"})
    case("dev2",
         e9d0u=1, dev=2, w=640, h=360, rectype=0x30A,
         recname="KEY_STR_500",
         records=[(0x30B, "KEY_STR_600")],
         items=items_bytes(1),
         loc={"KEY_STR_56": "CRYSTAL"})
    case("e9d0_0x80",
         e9d0u=0x80, rectype=0x30A, recname="KEY_STR_500")
    case("id_neg",
         e9d0u=2, rectype=0x30B, recname="KEY_STR_501",
         items=items_bytes(2, itid=0xFFFF, cnt4=9),
         loc={"KEY_STR_56": "CRYSTAL"})
    case("spr_row",
         e9d0u=3, rectype=0x30C, recname="KEY_STR_502",
         db=[0] * 9 * 0x30C +
            [0] * 3 + [3] + [0] * 4 + [2] +
            [0] * (9 * 0x2B) +
            [0] * 3 + [1] + [0] * 4 + [5] +
            [0] * (9 * 0x10),
         records=[(0x30D, "KEY_STR_601")],
         items=items_bytes(3, itid=0x30D, cnt4=12, icol=7),
         scol=0x456,
         loc={"KEY_STR_56": "CRYSTAL"})
    case("cnt4_neg",
         e9d0u=4, rectype=0x30A, recname="KEY_STR_500",
         records=[(0x30F, "KEY_STR_602")],
         items=items_bytes(4, itid=0x30F, cnt4=0xFB),
         loc={"KEY_STR_56": "CRYSTAL"})

    fails = 0
    for name, kw in CASES:
        exp = mirror_dsketting(**kw)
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
        if kw["recname"]:
            args.append("recname=%s" % kw["recname"])
        if kw["items"]:
            ioff = s8(kw["e9d0u"]) * 0x6A
            ib = kw["items"]
            args.append("itid=%d" % ib[ioff])
            args.append("itid2=%d" % ib[ioff + 1])
            args.append("cnt4=%d" % ib[ioff + 4])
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
