#!/usr/bin/env python3
"""Golden de shopTouch @ELF 0x37510..0x37b0a (Ghidra 0x47510).

Espejo Python INDEPENDIENTE del port port/src/shop.c (shop_touch). Cada
caso compara el estado completo + el log de geometria (rects de
closePointToRect) + buttonInfoWindowTouch2 contra el run del binario
(modo CLI 'shop touch').

Fuente: desensamblado capstone (docs/contract_shop.md +
port/src/shop.h). Convenciones clave:
  - readyTouchPress = touch[0x10] != 0 -> return inmediato.
  - base por page: 1->items1, 2->items2, 0->items0, otro->NULL (lee 0).
  - rect1 (screen_a-0x55,0,0x50,0x1e): modo=1, tab=2, ceroes a3d/a4f/
    a4b/a4a; switch (s8)c918: 3->guard (s8)d9ef>0 + a58r=0x11d9f0;
    4->guard ccad + a58r=0x11ccae; otro->c944=c938 + guard c941; luego
    eb04=0, eaf0=0x3e. Sin play.
  - rect2 (screen_a+5,0,0x50,0x1e): modo=0, tab=1, ceroes a51/a4d/a3e/
    a3d; guard items0[0]>=0; a58d=0; eb04=0, eaf0=0x3e. Sin play.
  - Franja paginas (solo modo==0): 3 rects (0x72+i*0x2d,0x1b,0x28,0x28)
    -> page=i, a51=0, a3e=0, guard items nuevos[0]>=0, eddc=1, eb04=0,
    eaf0=0x3e, a58=base_nueva (delta 0 solo si page 0); luego rect
    (0xa,0x1b,0x28,0x28) -> sortAllItemInven(0).
  - Grid 4x4 (16 rects ((i&3)*0x32+0x21,(i>>2)*0x28+0x65,0x23,0x23)):
    tab1 -> a3e=i, idx=(u8)(i+floor16((s8)a51)*16), a51=a4e=a50=idx,
    guard item(base,idx)>=0, eddc=1, a58d=idx*0x6a, eb04=0, eaf0=0x3e;
    tab2 -> a3d=a4f=a4b=a4a=i, switch c918 (guard contra ii=(s8)i;
    al fallar SOLO play(0x1b,0)); al pasar eddc=1, a58r=ii*0x6a+
    0x11d9f0/0x11ccae (sel 3/4) o nada (otro), eb04=0, eaf0=0x3e;
    SIEMPRE play(0x1b,0).
  - Rect salir (screen_b-0x28,0,0x28,0x28): play_status(2) + play 0x1b.
  - Colas tab1: yv = pad ? screen_b+0x78 : 0x11a; scroll- (0xb,yv-0x14):
    guard (s8)a51>0xf, a51-=0x10, guard item, cola (eddc=1, eb04=0,
    eaf0=0x3e, a58d=(s8)a51*0x6a); scroll+ (0xd1,yv-0x14): cnt por page
    (1->cnt1, 2->cnt2, 0->cnt0, otro->0), guard (s8)a51 < (s8)cnt-0x10,
    a51+=0x10, guard item, misma cola.
  - Tail 0x37a66: eddc!=1 -> return; tab2 -> guards (s8)d9ef/a4b,
    ccad/a4a, c941/a4f; otro -> guard item(base,(s8)a51); luego
    buttonInfoWindowTouch2(screen_a+0xa, 0x1e).
  - a58: el espejo verifica a58r (valor absoluto) cuando la ruta escribe
    una constante de slot GOT, a58d (delta vs items0) cuando escribe
    base+idx*0x6a con base=items0, y NADA cuando la base es otra pagina
    (delta no determinable en Python) o la ruta no toca a58.
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xff


def items_at(items, idx):
    """ldrsh [base + (s8)idx*0x6a]: i16[0] del record. items = bytes del
    espejo (sin padding); fuera de rango o base NULL lee 0."""
    if items is None:
        return 0
    off = s8(u8(idx)) * 0x6a
    if off < 0 or off + 1 >= len(items):
        return 0
    v = items[off] | (items[off + 1] << 8)
    return v - 0x10000 if v >= 0x8000 else v


def mirror_touch(tx, ty, tst, screen_a, screen_b, pad, page, tab, e9d2,
                 a3d, a3e, a4a, a4b, a4d, a4e, a4f, a50, a51, eddc, eaf8,
                 eaf0, eb04, c918, c938, c941, c944, ccad, ccae, d9ef,
                 d9f0, cnt0, cnt1, cnt2, items0, items1, items2):
    """Espejo 1:1 de shopTouch. Devuelve (g, x)."""
    g = dict(page=page, tab=tab, e9d2=e9d2, a3d=a3d, a3e=a3e, a4a=a4a,
             a4b=a4b, a4d=a4d, a4e=a4e, a4f=a4f, a50=a50, a51=a51,
             eddc=eddc, eaf8=eaf8, eaf0=eaf0, eb04=eb04, c918=c918,
             c938=c938, c941=c941, c944=c944, ccad=ccad, ccae=ccae,
             d9ef=d9ef, d9f0=d9f0)
    x = {"a58": None, "biwt2": (0, 0, 0), "rects": [], "play": (0, 0, 0),
         "sort": (0, 0), "ps758": 0, "st41": 0}

    if tst != 0:
        return g, x

    def in_box(bx, by, bw, bh):
        x["rects"].append((bx, by, bw, bh))
        if bx > tx:
            return 0
        hi = bx + bw
        if tx > hi:
            return 0
        if by > ty:
            return 0
        lo = (ty & 0xFFFFFFFF) >> 31
        t = 0xFFFFFFFF if (by + bh) < 0 else 0
        t = (t + lo) & 0xFFFFFFFF
        if ((by + bh) & 0xFFFFFFFF) >= (ty & 0xFFFFFFFF):
            t = (t + 1) & 0xFFFFFFFF
        return t & 0xFF

    if page == 1:
        base = ("i1", items1)
    elif s8(page) == 2:
        base = ("i2", items2)
    elif s8(page) == 0:
        base = ("i0", items0)
    else:
        base = (None, None)

    # rect1 @0x37570: modo venta
    if in_box(screen_a - 0x55, 0, 0x50, 0x1e):
        g["e9d2"] = 1
        g["tab"] = 2
        g["a3d"] = 0
        g["a4f"] = 0
        g["a4b"] = 0
        g["a4a"] = 0
        sel = s8(g["c918"])
        if sel == 3:
            if s8(g["d9ef"]) <= 0:
                return g, x
            g["eddc"] = 1
            x["a58"] = ("abs", 0x11d9f0)
        elif sel == 4:
            if s8(g["ccad"]) <= 0:
                return g, x
            g["eddc"] = 1
            x["a58"] = ("abs", 0x11ccae)
        else:
            g["c944"] = g["c938"]
            if s8(g["c941"]) <= 0:
                return g, x
            g["eddc"] = 1
        g["eb04"] = 0
        g["eaf0"] = 0x3E
        return g, x

    # rect2 @0x3763c: compra
    if in_box(screen_a + 5, 0, 0x50, 0x1E):
        g["e9d2"] = 0
        g["tab"] = 1
        g["a51"] = 0
        g["a4d"] = 0
        g["a3e"] = 0
        g["a3d"] = 0
        if items_at(items0, 0) < 0:
            return g, x
        x["a58"] = ("delta", 0)
        g["eddc"] = 1
        g["eb04"] = 0
        g["eaf0"] = 0x3E
        return g, x

    # franja paginas @0x3768e (solo modo==0) + sort @0x37724
    if g["e9d2"] == 0:
        for i in range(3):
            if in_box(0x72 + i * 0x2D, 0x1B, 0x28, 0x28):
                if i == 1:
                    g["page"] = 1
                    nb = ("i1", items1)
                elif s8(i) == 2:
                    g["page"] = 2
                    nb = ("i2", items2)
                else:
                    g["page"] = 0
                    nb = ("i0", items0)
                g["a51"] = 0
                g["a3e"] = 0
                if items_at(nb[1], 0) < 0:
                    return g, x
                g["eddc"] = 1
                g["eb04"] = 0
                g["eaf0"] = 0x3E
                x["a58"] = (("delta", 0) if nb[0] == "i0"
                            else ("skip", 0))
                return g, x
        if in_box(0xA, 0x1B, 0x28, 0x28):
            x["sort"] = (1, 0)
            return g, x

    # grids 4x4 @0x37746 (tab1) / @0x37848 (tab2)
    tab = s8(g["tab"])
    if tab == 1:
        for i in range(0x10):
            rx = (i & 3) * 0x32 + 0x21
            ry = (i >> 2) * 0x28 + 0x65
            if in_box(rx, ry, 0x23, 0x23):
                g["a3e"] = i
                cur = s8(g["a51"])
                idx = u8(i + (((cur + ((cur >> 31) >> 28)) >> 4) << 4))
                g["a51"] = idx
                g["a4e"] = idx
                g["a50"] = idx
                if items_at(base[1], idx) < 0:
                    return g, x
                g["eddc"] = 1
                g["eb04"] = 0
                g["eaf0"] = 0x3E
                x["a58"] = (("delta", idx * 0x6A) if base[0] == "i0"
                            else ("skip", 0))
                return g, x
    elif tab == 2:
        for i in range(0x10):
            rx = (i & 3) * 0x32 + 0x21
            ry = (i >> 2) * 0x28 + 0x65
            ii = s8(i)
            if in_box(rx, ry, 0x23, 0x23):
                g["a3d"] = i
                g["a4f"] = i
                g["a4b"] = i
                g["a4a"] = i
                sel2 = s8(g["c918"])
                if sel2 == 3:
                    if s8(g["d9ef"]) <= ii:
                        x["play"] = (1, 0x1B, 0)
                        return g, x
                    g["eddc"] = 1
                    x["a58"] = ("abs", ii * 0x6A + 0x11d9f0)
                elif sel2 == 4:
                    if s8(g["ccad"]) <= ii:
                        x["play"] = (1, 0x1B, 0)
                        return g, x
                    g["eddc"] = 1
                    x["a58"] = ("abs", ii * 0x6A + 0x11ccae)
                else:
                    g["c944"] = g["c938"]
                    if s8(g["c941"]) <= ii:
                        x["play"] = (1, 0x1B, 0)
                        return g, x
                    g["eddc"] = 1
                g["eb04"] = 0
                g["eaf0"] = 0x3E
                x["play"] = (1, 0x1B, 0)
                return g, x

    # rect salir @0x3793a
    if in_box(screen_b - 0x28, 0, 0x28, 0x28):
        x["ps758"] = 2
        x["st41"] = 0x19
        x["play"] = (1, 0x1B, 0)
        return g, x

    # colas tab1 @0x37956
    tab = s8(g["tab"])
    if tab == 1:
        yv = screen_b + 0x78 if pad else 0x11A
        if in_box(0xB, yv - 0x14, 0x28, 0x28):
            if s8(g["tab"]) != 1:
                return g, x
            cur = g["a51"]
            if s8(cur) <= 0x0F:
                return g, x
            cur = u8(cur - 0x10)
            g["a51"] = cur
            if items_at(base[1], cur) < 0:
                return g, x
            g["eddc"] = 1
            g["eb04"] = 0
            g["eaf0"] = 0x3E
            x["a58"] = (("delta", s8(cur) * 0x6A) if base[0] == "i0"
                        else ("skip", 0))
            return g, x
        if in_box(0xD1, yv - 0x14, 0x28, 0x28):
            if page == 1:
                cnt = cnt1
            elif s8(page) == 2:
                cnt = cnt2
            elif page == 0:
                cnt = cnt0
            else:
                cnt = 0
            lim = s8(cnt) - 0x10
            cur = g["a51"]
            if s8(cur) >= lim:
                return g, x
            cur = u8(cur + 0x10)
            g["a51"] = cur
            if items_at(base[1], cur) < 0:
                return g, x
            g["eddc"] = 1
            g["eb04"] = 0
            g["eaf0"] = 0x3E
            x["a58"] = (("delta", s8(cur) * 0x6A) if base[0] == "i0"
                        else ("skip", 0))
            return g, x

    # tail 0x37a66
    if g["eddc"] != 1:
        return g, x
    if s8(g["tab"]) == 2:
        sel = s8(g["c918"])
        if sel == 3:
            if s8(g["d9ef"]) <= s8(g["a4b"]):
                return g, x
        elif sel == 4:
            if s8(g["ccad"]) <= s8(g["a4a"]):
                return g, x
        else:
            if s8(g["c941"]) <= s8(g["a4f"]):
                return g, x
    else:
        if items_at(base[1], g["a51"]) < 0:
            return g, x
    x["biwt2"] = (1, screen_a + 0xA, 0x1E)
    return g, x


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "touch"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, tx=None, ty=None, **st):
    st["tx"] = 9999 if tx is None else tx
    st["ty"] = 9999 if ty is None else ty
    exp_g, exp_x = mirror_touch(**st)
    cli = []
    for k, v in st.items():
        if isinstance(v, bytes):
            if v:
                cli.append(f"{k}={v.hex()}")
        else:
            cli.append(f"{k}={v}")
    got = run_c(cli)

    def eq(what, exp, act):
        if exp != act:
            FAILS.append(f"{name}: {what} esperado {exp} obtenido {act}")

    eq("a3a", exp_g["page"], int(got["a3a"]))
    eq("a3b", exp_g["tab"], int(got["a3b"]))
    eq("e9d2", exp_g["e9d2"], int(got["e9d2"]))
    eq("a3d", exp_g["a3d"], int(got["a3d"]))
    eq("a3e", exp_g["a3e"], int(got["a3e"]))
    eq("a4a", exp_g["a4a"], int(got["a4a"]))
    eq("a4b", exp_g["a4b"], int(got["a4b"]))
    eq("a4d", exp_g["a4d"], int(got["a4d"]))
    eq("a4e", exp_g["a4e"], int(got["a4e"]))
    eq("a4f", exp_g["a4f"], int(got["a4f"]))
    eq("a50", exp_g["a50"], int(got["a50"]))
    eq("a51", exp_g["a51"], int(got["a51"]))
    eq("eddc", exp_g["eddc"], int(got["eddc"]))
    eq("eaf8", exp_g["eaf8"], int(got["eaf8"]))
    eq("eaf0", exp_g["eaf0"], int(got["eaf0"]))
    eq("eb04", exp_g["eb04"], int(got["eb04"]))
    eq("c944", exp_g["c944"], int(got["c944"]))
    eq("c941", exp_g["c941"], int(got["c941"]))
    eq("ps758", exp_x["ps758"], int(got["play106758"]))
    eq("st41", exp_x["st41"], int(got["status41"]))
    eq("play", exp_x["play"],
       tuple(int(p) for p in got["play"].split(",")))
    eq("sort", exp_x["sort"],
       tuple(int(p) for p in got["sort"].split(",")))
    bw = got["biwt2"].split(",")
    eq("biwt2", exp_x["biwt2"],
       (int(bw[0]), int(bw[1]) if len(bw) > 1 else 0,
        int(bw[2]) if len(bw) > 2 else 0))
    rects = got["rects"].split(";")
    eq("nrects", len(exp_x["rects"]), int(rects[0]))
    gots = [(int(r.split(",")[0]), int(r.split(",")[1]),
             int(r.split(",")[2]), int(r.split(",")[3]))
            for r in rects[1:]]
    eq("rects", exp_x["rects"], gots)
    if exp_x["a58"] is not None and exp_x["a58"][0] == "abs":
        eq("a58r", exp_x["a58"][1], int(got["a58r"]))
    if exp_x["a58"] is not None and exp_x["a58"][0] == "delta":
        eq("a58d", exp_x["a58"][1], int(got["a58d"]))


def hex_items(*pairs):
    b = bytearray()
    for idx, iid in pairs:
        b += bytes([iid & 0xff, (iid >> 8) & 0xff]) + bytes(0x6a - 2)
    return b.hex() if b else "-"


def bh(h):
    return bytes.fromhex(h) if h != "-" else b""


ZERO = dict(tst=0, screen_a=480, screen_b=320, pad=0,
            page=0, tab=1, e9d2=0, a3d=0, a3e=0, a4a=0, a4b=0, a4d=0,
            a4e=0, a4f=0, a50=0, a51=0, eddc=0, eaf8=0, eaf0=0, eb04=0,
            c918=0, c938=0, c941=0, c944=0, ccad=0, ccae=0, d9ef=0,
            d9f0=0, cnt0=0x20, cnt1=0, cnt2=0, items0=b"", items1=b"",
            items2=b"")

# ---- gates ---------------------------------------------------------
check("gate_tst", **{**ZERO, "tst": 1, "eddc": 5, "eb04": 9})
check("gate_tst_norect", **{**ZERO, "tx": 0, "ty": 0, "tst": 1,
                             "eddc": 5})

# ---- rect1 (modo venta) --------------------------------------------
check("r1_sel3", tx=440, ty=10,
      **{**ZERO, "c918": 3, "d9ef": 5, "eddc": 7, "eb04": 9,
         "eaf0": 0x11})
check("r1_sel3_guard0", tx=440, ty=10,
      **{**ZERO, "c918": 3, "d9ef": 0, "eddc": 7, "eb04": 9,
         "c938": 0xABC, "c944": 0x123})
check("r1_sel3_guard_neg", tx=440, ty=10,
      **{**ZERO, "c918": 3, "d9ef": 0x80, "eddc": 7})
check("r1_sel4", tx=440, ty=10,
      **{**ZERO, "c918": 4, "ccad": 3, "eddc": 7})
check("r1_sel4_guard", tx=440, ty=10,
      **{**ZERO, "c918": 4, "ccad": 0, "eddc": 7})
check("r1_else", tx=440, ty=10,
      **{**ZERO, "c918": 0, "c941": 2, "c938": 0xABC, "c944": 0x123,
         "eddc": 7})
check("r1_else_guard", tx=440, ty=10,
      **{**ZERO, "c918": 5, "c941": 0, "c938": 0xABC, "c944": 0x123,
         "eddc": 7})

# ---- rect2 (compra) ------------------------------------------------
IT2 = hex_items((0, 0x101), (1, 0x102))
check("r2_ok", tx=490, ty=10, **{**ZERO, "items0": bh(IT2), "a51": 4,
                                 "a4d": 9, "a3e": 3, "a3d": 2,
                                 "eddc": 7, "e9d2": 1, "eb04": 9})
check("r2_neg", tx=490, ty=10,
      **{**ZERO, "items0": bh(hex_items((0, 0x8102))), "eddc": 7,
         "eb04": 9})

# ---- franja paginas + sort ------------------------------------------
check("strip_p0", tx=0x72 + 5, ty=0x1B + 5, **{**ZERO, "items0": bh(IT2),
                                               "eddc": 7})
check("strip_p1", tx=0x9F + 5, ty=0x1B + 5,
      **{**ZERO, "items1": bh(IT2), "eddc": 7})
check("strip_p1_neg", tx=0x9F + 5, ty=0x1B + 5,
      **{**ZERO, "items1": bh(hex_items((0, 0x8102))), "eddc": 7,
         "eb04": 9})
check("strip_p2", tx=0xCC + 5, ty=0x1B + 5, **{**ZERO, "items2": bh(IT2),
                                               "eddc": 7})
check("sort_hit", tx=0xA + 5, ty=0x1B + 5, **{**ZERO, "eddc": 1})
check("strip_modo1", tx=0x72 + 5, ty=0x1B + 5, **{**ZERO, "e9d2": 1,
                                                  "eddc": 1})

# ---- grid tab1 -------------------------------------------------------
IT21 = hex_items((21, 0x301))
check("g1_hit", tx=(1 * 0x32 + 0x21) + 5, ty=(1 * 0x28 + 0x65) + 5,
      **{**ZERO, "a51": 0x11, "items0": bh(IT21), "eddc": 7, "eb04": 9,
         "eaf0": 0x11})
check("g1_neg", tx=(1 * 0x32 + 0x21) + 5, ty=(1 * 0x28 + 0x65) + 5,
      **{**ZERO, "a51": 0x11, "items0": bh(hex_items((21, 0x8301))),
         "eddc": 3, "eb04": 9})
check("g1_floor_neg", tx=(0 * 0x32 + 0x21) + 5,
      ty=(0 * 0x28 + 0x65) + 5, **{**ZERO, "a51": 0xFF, "eddc": 7})
check("g1_nohit", tx=9999, ty=9999, **{**ZERO, "tab": 1, "eddc": 7})

# ---- grid tab2 -------------------------------------------------------
check("g2_sel3", tx=(2 & 3) * 0x32 + 0x21 + 5,
      ty=(2 >> 2) * 0x28 + 0x65 + 5,
      **{**ZERO, "tab": 2, "c918": 3, "d9ef": 10, "eddc": 7, "eb04": 9,
         "eaf0": 0x11, "a3d": 9, "a4f": 9, "a4b": 9, "a4a": 9})
check("g2_sel3_guard", tx=(2 & 3) * 0x32 + 0x21 + 5,
      ty=(2 >> 2) * 0x28 + 0x65 + 5,
      **{**ZERO, "tab": 2, "c918": 3, "d9ef": 2, "eddc": 7, "eb04": 9,
         "a3d": 9, "a4f": 9, "a4b": 9, "a4a": 9})
check("g2_sel4", tx=(1 & 3) * 0x32 + 0x21 + 5,
      ty=(0 >> 2) * 0x28 + 0x65 + 5,
      **{**ZERO, "tab": 2, "c918": 4, "ccad": 8, "eddc": 7})
check("g2_sel4_guard", tx=(1 & 3) * 0x32 + 0x21 + 5,
      ty=(0 >> 2) * 0x28 + 0x65 + 5,
      **{**ZERO, "tab": 2, "c918": 4, "ccad": 1, "eddc": 7, "eb04": 9})
check("g2_else", tx=(4 & 3) * 0x32 + 0x21 + 5,
      ty=(1 >> 2) * 0x28 + 0x65 + 5,
      **{**ZERO, "tab": 2, "c918": 0, "c941": 5, "c938": 0xABC,
         "c944": 0x123, "eddc": 7})
check("g2_else_guard", tx=(4 & 3) * 0x32 + 0x21 + 5,
      ty=(1 >> 2) * 0x28 + 0x65 + 5,
      **{**ZERO, "tab": 2, "c918": 0, "c941": 4, "c938": 0xABC,
         "c944": 0x123, "eddc": 7, "eb04": 9})
check("g2_nohit", tx=9999, ty=9999, **{**ZERO, "tab": 2, "eddc": 1,
                                       "c918": 3, "d9ef": 5, "a4b": 2})

# ---- rect salir -------------------------------------------------------
check("salir_hit", tx=300, ty=5, **{**ZERO, "e9d2": 1})
check("salir_hit_modo0", tx=300, ty=5, **{**ZERO, "e9d2": 0})
check("salir_pad640", tx=620, ty=5, **{**ZERO, "e9d2": 1, "screen_b": 640})
check("salir_miss", tx=280, ty=5, **{**ZERO, "e9d2": 1, "eddc": 1})

# ---- colas scroll tab1 -------------------------------------------------
check("sc_minus_ok", tx=0xB + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "a51": 0x20, "items0": bh(IT21), "eddc": 7, "eb04": 9})
check("sc_minus_a51_0x10", tx=0xB + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "a51": 0x10, "items0": bh(IT21), "eddc": 7})
check("sc_minus_guard", tx=0xB + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "a51": 0x0F, "eddc": 7, "eb04": 9})
check("sc_minus_neg", tx=0xB + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "a51": 0x20,
         "items0": bh(hex_items((0x10, 0x8102))), "eddc": 7})
check("sc_minus_pad", tx=0xB + 5, ty=320 + 0x78 - 0x14 + 5,
      **{**ZERO, "pad": 1, "a51": 0x20, "items0": bh(IT21), "eddc": 7})
check("sc_minus_pad_miss", tx=0xB + 5, ty=320 + 0x78 - 0x14 + 5,
      **{**ZERO, "pad": 0, "eddc": 1, "screen_b": 320})
check("sc_plus_ok", tx=0xD1 + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "cnt0": 0x25, "a51": 0x10, "items0": bh(IT21),
         "eddc": 7, "eb04": 9})
check("sc_plus_guard", tx=0xD1 + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "cnt0": 0x10, "a51": 0x00, "eddc": 7, "eb04": 9})
check("sc_plus_cnt_neg", tx=0xD1 + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "cnt0": 0x80, "a51": 0x00, "items0": bh(IT21),
         "eddc": 7})
check("sc_plus_neg", tx=0xD1 + 5, ty=0x11A - 0x14 + 5,
      **{**ZERO, "cnt0": 0x25, "a51": 0x10,
         "items0": bh(hex_items((0x20, 0x8102))), "eddc": 7})

# ---- tail 0x37a66 -------------------------------------------------------
check("tail_eddc1", tx=9999, ty=9999, **{**ZERO, "e9d2": 1, "eddc": 1,
                                         "items0": bh(IT2)})
check("tail_eddc0", tx=9999, ty=9999, **{**ZERO, "e9d2": 1, "eddc": 0})
check("tail_eddc2", tx=9999, ty=9999, **{**ZERO, "e9d2": 1, "eddc": 2})
check("tail_t2_ok", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "tab": 2, "eddc": 1, "c918": 3, "d9ef": 5,
         "a4b": 2})
check("tail_t2_guard", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "tab": 2, "eddc": 1, "c918": 3, "d9ef": 5,
         "a4b": 5})
check("tail_t2_sel4", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "tab": 2, "eddc": 1, "c918": 4, "ccad": 3,
         "a4a": 1})
check("tail_t2_sel4_guard", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "tab": 2, "eddc": 1, "c918": 4, "ccad": 3,
         "a4a": 3})
check("tail_t2_else", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "tab": 2, "eddc": 1, "c918": 0, "c941": 4,
         "a4f": 1})
check("tail_t2_else_guard", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "tab": 2, "eddc": 1, "c918": 0, "c941": 4,
         "a4f": 4})
check("tail_item_neg", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "eddc": 1,
         "items0": bh(hex_items((0, 0x8102)))})
check("tail_base_null", tx=9999, ty=9999, **{**ZERO, "page": 7, "tab": 0,
                                             "eddc": 1})
check("tail_screen_a", tx=9999, ty=9999,
      **{**ZERO, "e9d2": 1, "eddc": 1, "screen_a": 800})

print(f"shop_touch: {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
