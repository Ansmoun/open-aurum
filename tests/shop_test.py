#!/usr/bin/env python3
"""Golden de shopKey @ELF 0x36f00..0x374bc (Ghidra 0x46f00).

Espejo Python INDEPENDIENTE del port port/src/shop.c. Cada caso compara
el estado completo tras la llamada contra el run del binario (modo CLI
'shop key', que imprime key=valor).

Fuente: desensamblado capstone + tools/elfread.py (docs/contract_shop.md
+ port/src/shop.h). Convenciones clave:
  - cnt = (u8)(((s8)count + ((s8)count>>31 & 3)) >> 2) por pagina.
  - limites tab1: (int)(cnt<<0x18)>>0x16 (asrs aritmetico) - k.
  - escritura modular @0x371b6: v & 0x8000000f, si <0: ((v-1)|0xfffffff0)+1.
  - tab2: seleccion 3->0x10ea4b, 4->0x10ea4a, otro->0x10ea4f.
  - ACCION tab1: item<0 -> EXIT sin efectos; si no eddc=1, eaf8=0x3e,
    eb04=0, a58 = base + idx*0x6a (el espejo verifica el DELTA a58d).
  - ACCION tab2: eddc=1, eaf0=0x3e, eb04=0, a58 = idx*0x6a + base2
    (el espejo verifica el VALOR ABSOLUTO a58r); SIEMPRE play(0x1b,0).
  - EXIT 0x30/-0x10/0x10: ceroes x5 + ssgp(1) + play_status(2 CONST) +
    play 0x1c (CORRECCION BRAVO #45: tab1 movs r0,#2 @0x473bc; tab2 adds
    r0,r6,#0 con r6=(s8)tab=2 @0x473e6).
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


def div4_count(c):
    x = s8(c)
    return u8((x + ((x >> 31) & 3)) >> 2)


def scaled(cnt):
    c = cnt & 0xff
    if c < 0x80:
        return c * 4
    return ((c << 24) - (1 << 32)) >> 22


def mod16(v):
    r = v & 0x8000000f
    if r >= 0x80000000:
        r -= 1 << 32
    if r < 0:
        r = ((r - 1) | -16) + 1
    return r & 0xff


def item16(items, idx):
    """items = bytes del espejo del array (stride 0x6a); el CLI tiene
    0x6a*2 de padding a cero DELANTE de la base, y fuera de rango lee 0."""
    off = idx * 0x6a
    if off < 0 or off + 1 >= len(items):
        return 0
    v = items[off] | (items[off + 1] << 8)
    return v - 0x10000 if v >= 0x8000 else v


def mirror(page, tab, e9d2, a3d, a3e, a4a, a4b, a4f, a51, eddc, eaf8,
           eaf0, eb04, c918, c938, c941, c944, ccad, ccae, d9ef, d9f0,
           cnt0, cnt1, cnt2, items0, items1, items2, bkey, kc):
    """Espejo 1:1 de shopKey. Devuelve dict con el estado final."""
    g = {"page": page, "tab": tab, "e9d2": e9d2, "a3d": a3d, "a3e": a3e,
         "a4a": a4a, "a4b": a4b, "a4f": a4f, "a51": a51, "eddc": eddc,
         "eaf8": eaf8, "eaf0": eaf0, "eb04": eb04, "c918": c918,
         "c938": c938, "c941": c941, "c944": c944, "ccad": ccad,
         "ccae": ccae, "d9ef": d9ef, "d9f0": d9f0, "cnt0": cnt0,
         "cnt1": cnt1, "cnt2": cnt2}
    out_extra = {"a58d": None, "a58r": None, "play": (0, 0, 0),
                 "ssgp": (0, 0), "st41": 0, "ps758": 0, "sort": (0, 0),
                 "biwk": 0}

    if page == 1:
        cnt = div4_count(cnt1)
        items = items1
    elif page == 2:
        cnt = div4_count(cnt2)
        items = items2
    elif page == 0:
        cnt = div4_count(cnt0)
        items = items0
    else:
        cnt = 0
        items = None

    st = g["eddc"]
    if st == 1:
        out_extra["biwk"] = 1
        return g, out_extra
    if st != 2 and st != 0:
        return g, out_extra
    if bkey == 0:
        return g, out_extra
    g["eddc"] = 0

    def cursor_ptr():
        if s8(g["c918"]) == 3:
            return "a4b"
        if s8(g["c918"]) == 4:
            return "a4a"
        return "a4f"

    def mod_write():
        g["a3e"] = mod16(s8(g["a51"]))

    if kc in (0x30, -0x10, 0x10):
        tabv = s8(g["tab"])
        if tabv != 1 and tabv != 2:
            return g, out_extra
        g["a3e"] = 0
        g["a51"] = 0
        g["a4f"] = 0
        g["a4b"] = 0
        g["a4a"] = 0
        out_extra["ssgp"] = (1, 1)
        out_extra["ps758"] = 2
        out_extra["st41"] = 0x19
        out_extra["play"] = (1, 0x1c, 0)
        return g, out_extra
    if kc in (-3, 0x34):
        tabv = s8(g["tab"])
        if tabv == 1:
            if s8(g["a51"]) > 0:
                g["a51"] = u8(g["a51"] - 1)
            mod_write()
        elif tabv == 2:
            p = cursor_ptr()
            if s8(g["a3d"]) > 0:
                g["a3d"] = u8(g["a3d"] - 1)
            g[p] = u8(g[p] - 1)
        return g, out_extra
    if kc in (-5, 0x35, 0x37):
        tabv = s8(g["tab"])
        if tabv == 1:
            idx = s8(g["a51"])
            it = item16(items, idx) if items is not None else 0
            if it < 0:
                return g, out_extra
            g["eddc"] = 1
            g["eb04"] = 0
            g["eaf8"] = 0x3e
            out_extra["a58d"] = idx * 0x6a
            return g, out_extra
        if tabv != 2:
            return g, out_extra
        s = s8(g["c918"])
        if s == 3:
            idx = s8(g["a4b"])
            if idx < s8(g["d9ef"]):
                g["eddc"] = 1
                g["eb04"] = 0
                g["eaf0"] = 0x3e
                out_extra["a58r"] = idx * 0x6a + g["d9f0"]
        elif s == 4:
            idx = s8(g["a4a"])
            if idx < s8(g["ccad"]):
                g["eddc"] = 1
                g["eb04"] = 0
                g["eaf0"] = 0x3e
                out_extra["a58r"] = idx * 0x6a + g["ccae"]
        else:
            g["c944"] = g["c938"]
            if s8(g["a4f"]) < s8(g["c941"]):
                g["eddc"] = 1
                g["eb04"] = 0
                g["eaf0"] = 0x3e
        out_extra["play"] = (1, 0x1b, 0)
        return g, out_extra
    if kc in (-4, 0x36):
        tabv = s8(g["tab"])
        if tabv == 1:
            if s8(g["a51"]) < scaled(cnt) - 1:
                g["a51"] = u8(g["a51"] + 1)
            mod_write()
        elif tabv == 2:
            p = cursor_ptr()
            if s8(g["a3d"]) <= 0x0e:
                g["a3d"] = u8(g["a3d"] + 1)
            g[p] = u8(g[p] + 1)
        return g, out_extra
    if kc in (-1, 0x32):
        tabv = s8(g["tab"])
        if tabv == 1:
            if s8(g["a51"]) > 3:
                g["a51"] = u8(g["a51"] - 4)
            mod_write()
        elif tabv == 2:
            p = cursor_ptr()
            if s8(g["a3d"]) > 3:
                g["a3d"] = u8(g["a3d"] - 4)
            if s8(g[p]) > 3:
                g[p] = u8(g[p] - 4)
        return g, out_extra
    if kc in (-2, 0x38):
        tabv = s8(g["tab"])
        if tabv == 1:
            if s8(g["a51"]) < scaled(cnt) - 4:
                g["a51"] = u8(g["a51"] + 4)
            mod_write()
        elif tabv == 2:
            p = cursor_ptr()
            if s8(g["a3d"]) <= 0x0b:
                g["a3d"] = u8(g["a3d"] + 4)
            g[p] = u8(g[p] + 4)
        return g, out_extra
    if kc == 0x23:
        if g["e9d2"] != 0:
            return g, out_extra
        if page == 1:
            c = s8(cnt1)
        elif page == 2:
            c = s8(cnt2)
        elif page == 0:
            c = s8(cnt0)
        else:
            c = 0
        if s8(g["a51"]) < c - 0x10:
            g["a51"] = u8(g["a51"] + 0x10)
        return g, out_extra
    if kc == 0x2a:
        if g["e9d2"] != 0:
            return g, out_extra
        if s8(g["a51"]) > 0x0f:
            g["a51"] = u8(g["a51"] - 0x10)
        return g, out_extra
    if kc == 0x33:
        if g["e9d2"] != 0:
            return g, out_extra
        if page == 1:
            g["page"] = 2
        elif page == 2:
            g["page"] = 0
        elif page == 0:
            g["page"] = 1
        g["a51"] = 0
        g["a3e"] = 0
        return g, out_extra
    if kc == 0x31:
        if g["e9d2"] != 0:
            return g, out_extra
        out_extra["sort"] = (1, 0)
        return g, out_extra
    if kc == 0x39:
        g["e9d2"] = 1 if g["e9d2"] == 0 else 0
        g["tab"] = 2 if g["e9d2"] != 0 else 1
        g["a51"] = 0
        g["a3e"] = 0
        g["a3d"] = 0
        return g, out_extra
    return g, out_extra


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "key"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        parts = line.split()
        for tok in parts:
            k, _, v = tok.partition("=")
            got[k] = v
    return got


FAILS = []


def check(name, args, **st):
    exp_g, exp_x = mirror(**st)
    args = []
    for k, v in st.items():
        if isinstance(v, bytes):
            if v:
                args.append(f"{k}={v.hex()}")
        else:
            args.append(f"{k}={v}")
    got = run_c(args)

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
    eq("a4f", exp_g["a4f"], int(got["a4f"]))
    eq("a51", exp_g["a51"], int(got["a51"]))
    eq("eddc", exp_g["eddc"], int(got["eddc"]))
    eq("eaf8", exp_g["eaf8"], int(got["eaf8"]))
    eq("eaf0", exp_g["eaf0"], int(got["eaf0"]))
    eq("eb04", exp_g["eb04"], int(got["eb04"]))
    eq("c944", exp_g["c944"], int(got["c944"]))
    eq("c941", exp_g["c941"], int(got["c941"]))
    eq("ps758", exp_x["ps758"], int(got["play106758"]))
    eq("st41", exp_x["st41"], int(got["status41"]))
    eq("play", exp_x["play"], tuple(int(x) for x in got["play"].split(",")))
    eq("biwk", exp_x["biwk"], int(got["biwk"]))
    eq("sort", exp_x["sort"],
       tuple(int(x) for x in got["sort"].split(",")))
    eq("ssgp", exp_x["ssgp"],
       tuple(int(x) for x in got["ssgp"].split(",")))
    if exp_x["a58d"] is not None:
        eq("a58d", exp_x["a58d"], int(got["a58d"]))
    if exp_x["a58r"] is not None:
        eq("a58r", exp_x["a58r"], int(got["a58r"]))


def hex_items(*pairs):
    b = bytearray()
    for idx, iid in pairs:
        b += bytes([iid & 0xff, (iid >> 8) & 0xff]) + bytes(0x6a - 2)
    return b.hex() if b else "-"


def bh(h):
    return bytes.fromhex(h) if h != "-" else b""


ZERO = dict(page=0, tab=1, e9d2=0, a3d=0, a3e=0, a4a=0, a4b=0, a4f=0,
            a51=0, eddc=0, eaf8=0, eaf0=0, eb04=0, c918=0, c938=0,
            c941=0, c944=0, ccad=0, ccae=0, d9ef=0, d9f0=0, cnt0=20,
            cnt1=0, cnt2=0, items0=b"", items1=b"", items2=b"", bkey=1,
            kc=0x35)

# ---- gates ---------------------------------------------------------
check("gate_bkey0", ["bkey=0", "kc=0x35"], **{**ZERO, "eddc": 2,
                                              "eb04": 5, "bkey": 0})
check("gate_st1", ["bkey=1", "kc=0x35"], **{**ZERO, "eddc": 1,
                                            "eb04": 5})
check("gate_st3", ["bkey=1", "kc=0x35"], **{**ZERO, "eddc": 3,
                                            "eb04": 5})
check("clear_eddc", ["bkey=1", "kc=0x39"], **{**ZERO, "eddc": 2,
                                              "eb04": 5, "kc": 0x39})

# ---- ACCION tab1 ---------------------------------------------------
IT3 = hex_items((0, 0x101), (1, 0x102), (2, 0x103))
check("act_tab1_ok", ["page=0", "tab=1", "bkey=1", "kc=0x35", "a51=2",
                      "cnt0=20", "items0=" + IT3],
      **{**ZERO, "eddc": 2, "eb04": 7, "a51": 2, "items0": bh(IT3)})
check("act_tab1_neg", ["page=0", "tab=1", "bkey=1", "kc=0x35", "a51=1",
                       "cnt0=20",
                       "items0=" + hex_items((0, 0x101), (1, 0x8102))],
      **{**ZERO, "eddc": 2, "eb04": 7, "a51": 1,
         "items0": bh(hex_items((0, 0x101), (1, 0x8102)))})
check("act_tab1_kc37", ["page=0", "tab=1", "bkey=1", "kc=0x37", "a51=0",
                        "cnt0=20", "items0=" + hex_items((0, 0x201))],
      **{**ZERO, "eddc": 2, "eb04": 7,
         "items0": bh(hex_items((0, 0x201))), "kc": 0x37})
check("act_tab1_kc_m5", ["page=0", "tab=1", "bkey=1", "kc=-5", "a51=0",
                         "cnt0=20", "items0=" + hex_items((0, 0x201))],
      **{**ZERO, "eddc": 2, "eb04": 7,
         "items0": bh(hex_items((0, 0x201))), "kc": -5})
check("act_tab1_sin_items", ["page=0", "tab=1", "bkey=1", "kc=0x35",
                             "a51=3", "cnt0=20"],
      **{**ZERO, "eddc": 2, "eb04": 7, "a51": 3})

# ---- ACCION tab2 ---------------------------------------------------
check("act_tab2_sel3", ["page=0", "tab=2", "bkey=1", "kc=0x35", "a4b=1",
                        "d9ef=3", "d9f0=18718704"],
      **{**ZERO, "tab": 2, "eddc": 2, "eb04": 7, "a4b": 1, "c918": 3,
         "c938": 0x111, "c944": 0x222, "d9ef": 3, "d9f0": 0x11d9f0})
check("act_tab2_sel3_block", ["page=0", "tab=2", "bkey=1", "kc=0x35",
                              "a4b=3", "d9ef=3", "d9f0=18718704"],
      **{**ZERO, "tab": 2, "eddc": 2, "eb04": 7, "a4b": 3, "c918": 3,
         "c938": 0x111, "c944": 0x222, "d9ef": 3, "d9f0": 0x11d9f0})
check("act_tab2_sel4", ["page=0", "tab=2", "bkey=1", "kc=0x35", "a4a=2",
                        "ccad=5", "ccae=1167598"],
      **{**ZERO, "tab": 2, "eddc": 2, "eb04": 7, "a4a": 2, "c918": 4,
         "c938": 0x111, "c944": 0x222, "ccad": 5, "ccae": 0x11ccae})
check("act_tab2_copy", ["page=0", "tab=2", "bkey=1", "kc=0x35", "a4f=1",
                        "c938=11259375", "c941=3", "c944=2457"],
      **{**ZERO, "tab": 2, "eddc": 2, "eb04": 7, "a4f": 1,
         "c938": 0xabcdef, "c941": 3, "c944": 0x999})
check("act_tab2_copy_bloq", ["page=0", "tab=2", "bkey=1", "kc=0x35",
                             "a4f=5", "c938=11259375", "c941=3",
                             "c944=2457"],
      **{**ZERO, "tab": 2, "eddc": 2, "eb04": 7, "a4f": 5,
         "c938": 0xabcdef, "c941": 3, "c944": 0x999})

# ---- cursores tab1 -------------------------------------------------
check("cur_minus_tab1", ["page=0", "tab=1", "bkey=1", "kc=0x34", "a51=5",
                         "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 5, "a3e": 7, "kc": 0x34})
check("cur_minus_tab1_cero", ["page=0", "tab=1", "bkey=1", "kc=0x34",
                              "a51=0", "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 0, "a3e": 7, "kc": 0x34})
check("cur_minus_kc_m3", ["page=0", "tab=1", "bkey=1", "kc=-3", "a51=5",
                          "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 5, "a3e": 7, "kc": -3})
check("cur_plus_tab1", ["page=0", "tab=1", "bkey=1", "kc=0x36", "a51=3",
                        "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 3, "a3e": 7, "kc": 0x36})
check("cur_plus_tab1_techo", ["page=0", "tab=1", "bkey=1", "kc=0x36",
                              "a51=4", "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 4, "a3e": 7, "kc": 0x36})
check("cur_plus_kc_m4", ["page=0", "tab=1", "bkey=1", "kc=-4", "a51=3",
                         "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 3, "a3e": 7, "kc": -4})
check("lat_minus_tab1", ["page=0", "tab=1", "bkey=1", "kc=0x32", "a51=9",
                         "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 9, "a3e": 7, "kc": 0x32})
check("lat_minus_tab1_bajo", ["page=0", "tab=1", "bkey=1", "kc=0x32",
                              "a51=3", "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 3, "a3e": 7, "kc": 0x32})
check("lat_plus_tab1", ["page=0", "tab=1", "bkey=1", "kc=0x38", "a51=2",
                        "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 2, "a3e": 7, "kc": 0x38})
check("lat_plus_tab1_techo", ["page=0", "tab=1", "bkey=1", "kc=0x38",
                              "a51=78", "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 78, "a3e": 7, "kc": 0x38})
check("lat_minus_kc_m1", ["page=0", "tab=1", "bkey=1", "kc=-1", "a51=9",
                          "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 9, "a3e": 7, "kc": -1})
check("lat_plus_kc_m2", ["page=0", "tab=1", "bkey=1", "kc=-2", "a51=2",
                         "a3e=7", "cnt0=20"],
      **{**ZERO, "a51": 2, "a3e": 7, "kc": -2})
check("tab_invalido", ["page=0", "tab=0", "bkey=1", "kc=0x34", "a51=5"],
      **{**ZERO, "tab": 0, "a51": 5, "kc": 0x34})

# ---- cursores tab2 (seleccion c918) --------------------------------
check("cur_tab2_sel3", ["page=0", "tab=2", "bkey=1", "kc=0x34", "a3d=2",
                        "a4b=5", "c918=3"],
      **{**ZERO, "tab": 2, "a3d": 2, "a4b": 5, "c918": 3, "kc": 0x34})
check("cur_tab2_sel3_bloq", ["page=0", "tab=2", "bkey=1", "kc=0x34",
                             "a3d=0", "a4b=5", "c918=3"],
      **{**ZERO, "tab": 2, "a3d": 0, "a4b": 5, "c918": 3, "kc": 0x34})
check("cur_tab2_sel4", ["page=0", "tab=2", "bkey=1", "kc=0x36", "a3d=1",
                        "a4a=2", "c918=4"],
      **{**ZERO, "tab": 2, "a3d": 1, "a4a": 2, "c918": 4, "kc": 0x36})
check("cur_tab2_otro", ["page=0", "tab=2", "bkey=1", "kc=0x38", "a3d=8",
                        "a4f=1", "c918=0"],
      **{**ZERO, "tab": 2, "a3d": 8, "a4f": 1, "c918": 0, "kc": 0x38})
check("lat_tab2_sel3", ["page=0", "tab=2", "bkey=1", "kc=0x32", "a3d=9",
                        "a4b=9", "c918=3"],
      **{**ZERO, "tab": 2, "a3d": 9, "a4b": 9, "c918": 3, "kc": 0x32})
check("lat_tab2_sel3_bloq", ["page=0", "tab=2", "bkey=1", "kc=0x32",
                             "a3d=9", "a4b=2", "c918=3"],
      **{**ZERO, "tab": 2, "a3d": 9, "a4b": 2, "c918": 3, "kc": 0x32})
check("lat_tab2_sel4", ["page=0", "tab=2", "bkey=1", "kc=-2", "a3d=5",
                        "a4a=4", "c918=4"],
      **{**ZERO, "tab": 2, "a3d": 5, "a4a": 4, "c918": 4, "kc": -2})
check("lat_tab2_otro", ["page=0", "tab=2", "bkey=1", "kc=-2", "a3d=12",
                        "a4f=10", "c918=0"],
      **{**ZERO, "tab": 2, "a3d": 12, "a4f": 10, "c918": 0, "kc": -2})

# ---- pagina / modo / sort / toggle ---------------------------------
check("page_plus", ["page=0", "tab=1", "bkey=1", "kc=0x23", "a51=0",
                    "cnt0=40"],
      **{**ZERO, "a51": 0, "cnt0": 40, "kc": 0x23})
check("page_plus_techo", ["page=0", "tab=1", "bkey=1", "kc=0x23",
                          "a51=0x20", "cnt0=40"],
      **{**ZERO, "a51": 0x20, "cnt0": 40, "kc": 0x23})
check("page_plus_e9d2", ["page=0", "tab=1", "bkey=1", "kc=0x23", "a51=0",
                         "e9d2=1", "cnt0=40"],
      **{**ZERO, "a51": 0, "e9d2": 1, "cnt0": 40, "kc": 0x23})
check("page_plus_p1", ["page=1", "tab=1", "bkey=1", "kc=0x23", "a51=0",
                       "cnt1=48"],
      **{**ZERO, "page": 1, "cnt0": 0, "cnt1": 48, "kc": 0x23})
check("page_minus", ["page=0", "tab=1", "bkey=1", "kc=0x2a", "a51=0x20",
                     "cnt0=40"],
      **{**ZERO, "a51": 0x20, "cnt0": 40, "kc": 0x2a})
check("page_minus_piso", ["page=0", "tab=1", "bkey=1", "kc=0x2a",
                          "a51=0xf", "cnt0=40"],
      **{**ZERO, "a51": 0xf, "cnt0": 40, "kc": 0x2a})
check("modo_0", ["page=0", "bkey=1", "kc=0x33", "e9d2=0"],
      **{**ZERO, "kc": 0x33})
check("modo_1", ["page=1", "bkey=1", "kc=0x33", "e9d2=0"],
      **{**ZERO, "page": 1, "cnt0": 0, "cnt1": 20, "kc": 0x33})
check("modo_2", ["page=2", "bkey=1", "kc=0x33", "e9d2=0"],
      **{**ZERO, "page": 2, "cnt0": 0, "cnt2": 20, "kc": 0x33})
check("modo_bloq", ["page=0", "bkey=1", "kc=0x33", "e9d2=1"],
      **{**ZERO, "e9d2": 1, "kc": 0x33})
check("modo_page3", ["page=3", "bkey=1", "kc=0x33", "e9d2=0"],
      **{**ZERO, "page": 3, "cnt0": 0, "kc": 0x33})
check("sort", ["page=0", "bkey=1", "kc=0x31", "e9d2=0"], **{**ZERO,
                                                            "kc": 0x31})
check("sort_bloq", ["page=0", "bkey=1", "kc=0x31", "e9d2=1"],
      **{**ZERO, "e9d2": 1, "kc": 0x31})
check("toggle_tab", ["page=0", "tab=1", "bkey=1", "kc=0x39", "e9d2=0",
                     "a3d=5", "a51=7", "a3e=9"],
      **{**ZERO, "a3d": 5, "a51": 7, "a3e": 9, "kc": 0x39})
check("toggle_tab_2", ["page=0", "tab=2", "bkey=1", "kc=0x39", "e9d2=1",
                       "a3d=5", "a51=7", "a3e=9"],
      **{**ZERO, "tab": 2, "e9d2": 1, "a3d": 5, "a51": 7, "a3e": 9,
         "kc": 0x39})

# ---- EXIT-salir ----------------------------------------------------
check("exit_tab1", ["page=0", "tab=1", "bkey=1", "kc=0x30", "a3e=3",
                    "a51=4", "a4f=1", "a4b=2", "a4a=3"],
      **{**ZERO, "a3e": 3, "a51": 4, "a4f": 1, "a4b": 2, "a4a": 3,
         "kc": 0x30})
check("exit_tab2", ["page=0", "tab=2", "bkey=1", "kc=-0x10", "a3e=3",
                    "a51=4", "a4f=1", "a4b=2", "a4a=3"],
      **{**ZERO, "tab": 2, "a3e": 3, "a51": 4, "a4f": 1, "a4b": 2,
         "a4a": 3, "kc": -0x10})
check("exit_kc10", ["page=0", "tab=1", "bkey=1", "kc=0x10", "a3e=3",
                    "a51=4"],
      **{**ZERO, "a3e": 3, "a51": 4, "kc": 0x10})
check("exit_tab0", ["page=0", "tab=0", "bkey=1", "kc=0x30", "a3e=3",
                    "a51=4"],
      **{**ZERO, "tab": 0, "a3e": 3, "a51": 4, "kc": 0x30})

# ---- keycode sin efecto --------------------------------------------
check("kc0", ["bkey=1", "kc=0"], **{**ZERO, "eddc": 2, "eb04": 5,
                                    "kc": 0})
check("kc_default", ["bkey=1", "kc=0x44"], **{**ZERO, "eddc": 2,
                                              "eb04": 5, "kc": 0x44})

if FAILS:
    for f in FAILS:
        print("FALLA:", f)
    sys.exit(1)
print("shop_test: 45 casos OK")
