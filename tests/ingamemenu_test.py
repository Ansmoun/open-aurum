#!/usr/bin/env python3
"""Golden de ingamemenu.c (changeInGameMenu @0x3cbb0 + helpers UI).

El espejo python se calcula desde el ELF original (jumptable u16 @0x2cbd0,
cuerpos de casos, plantilla de checks S1 @0xbaa1a), no desde el C del port.
Ademas re-extrae la tabla de plantilla con un mini-extractor capstone y la
compara contra la que usa el espejo (hermeticidad contra errores de copia).
Compila tests/ingamemenu_golden.c + port/src/ingamemenu.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/ingamemenu_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
checks = 0

# ---------------------------------------------------------------- jumptable
JT_BASE = 0x2CBD0
entries = [struct.unpack("<H", elf.read(JT_BASE + i * 2, 2))[0] for i in range(38)]
jt = {st: JT_BASE + e * 2 for st, e in enumerate(entries)}
DEFAULT = 0x2D658

# ------------------------------------------------- plantilla (from ELF)
def extract_template():
    """Mini-extractor capstone de la cola de plantilla 0x2cf5a..0x2d3f2
    (saltando el pool inline 0x2d28c..0x2d2b8): (offset, val) de cada
    check ldrsh+cmp."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    md.skipdata = True
    CHUNKS = [(0x2CF5A, 0x2D28C), (0x2D2B8, 0x2D3F2)]
    reg = {}
    out = []
    for lo, hi in CHUNKS:
      code = elf.read(lo, hi - lo)
      for ins in md.disasm(code, lo):
        m, op = ins.mnemonic, ins.op_str
        p = [x.strip() for x in op.split(",", 1)]
        dst, rest = p[0], (p[1] if len(p) > 1 else "")
        if m == "ldr" and rest.startswith("[pc"):
            imm = int(rest.split("#")[1].rstrip("]"), 0)
            pool = ((ins.address + 4) & ~3) + imm
            reg[dst] = ("pool", elf.word(pool))
        elif m in ("ldr", "ldrsh", "ldrh", "ldrb") and "[r4" in rest:
            inner = rest.lstrip("[").rstrip("]").split(",")
            pr = reg.get(inner[1].strip())
            if pr and pr[0] == "pool":
                slot = (0x79EB4 + struct.unpack("<i", struct.pack("<I", pr[1]))[0]) & 0xFFFFFFFF
                reg[dst] = ("base", elf.word(slot))
            else:
                reg[dst] = ("reg", dst)
        elif m in ("ldr", "ldrsh", "ldrh", "ldrb") and rest.startswith("["):
            inner = rest.lstrip("[").rstrip("]").split(",")
            b = reg.get(inner[0].strip())
            ro = inner[1].strip() if len(inner) > 1 else "#0"
            if b and b[0] in ("base", "base2"):
                base_off = b[2] if b[0] == "base2" else 0
                off = int(ro[1:], 0) if ro.startswith("#") else reg.get(ro, ("c", 0))[1]
                reg[dst] = ("field", b[1], base_off + off)
            else:
                reg[dst] = ("reg", dst)
        elif m in ("movs", "mov") and rest.startswith("#"):
            reg[dst] = ("const", int(rest[1:], 0))
        elif m in ("movs", "mov") and rest:
            v = reg.get(rest)
            if v:
                reg[dst] = v
        elif m == "lsls" and len(op.split(",")) == 3:
            a, sh = [x.strip() for x in op.split(",")[1:]]
            v = reg.get(a)
            if v and v[0] == "const":
                reg[dst] = ("const", (v[1] << int(sh[1:], 0)) & 0xFFFFFFFF)
        elif m == "adds":
            parts = [x.strip() for x in op.split(",")]
            if len(parts) == 3 and parts[2].startswith("#"):
                v = reg.get(parts[1])
                k = int(parts[2][1:], 0)
                if v and v[0] == "base":
                    reg[dst] = ("base2", v[1], k)
                elif v and v[0] == "base2":
                    reg[dst] = ("base2", v[1], v[2] + k)
                elif v and v[0] == "const":
                    reg[dst] = ("const", v[1] + k)
                else:
                    reg.pop(dst, None)
            elif len(parts) == 3:
                v = reg.get(parts[1])
                if v:
                    reg[dst] = v
            elif rest.startswith("#"):
                v = reg.get(dst)
                k = int(rest[1:], 0)
                if v and v[0] == "base":
                    reg[dst] = ("base2", v[1], k)
                elif v and v[0] == "base2":
                    reg[dst] = ("base2", v[1], v[2] + k)
                elif v and v[0] == "const":
                    reg[dst] = ("const", v[1] + k)
        elif m == "cmp":
            a = reg.get(dst)
            b = ("const", int(rest[1:], 0)) if rest.startswith("#") else reg.get(rest)
            if a and a[0] == "pool":
                a = ("const", a[1])
            if b and b[0] == "pool":
                b = ("const", b[1])
            if a and a[0] == "field" and b and b[0] in ("const", "field"):
                out.append((a[2], ("F", b[2]) if b[0] == "field" else ("K", b[1])))
        elif m.startswith("b"):
            pass
        else:
            if dst in reg and m in ("str", "strh", "strb", "subs", "muls"):
                reg.pop(dst, None)
    return out


TPL = extract_template()
# tabla de referencia (transcripcion anotada; targets ELF citados en
# docs/contract_ingamemenu.md): (offset, valor | None = S[0x00])
TPL_REF = [
    (0x00, 0x310), (0x02, 5), (0x04, 9), (0x06, 0), (0x08, None),
    (0x0a, 0x0a), (0x0e, 1), (0x0c, 0x0f), (0x10, 0x312), (0x12, 1),
    (0x14, 9), (0x16, 1), (0x18, 0x319), (0x1a, 1), (0x1c, 9), (0x1e, 1),
    (0x20, 0x31a), (0x22, 1), (0x24, 9), (0x26, 0), (0x28, 0x2ff),
    (0x2a, 1), (0x2c, 9), (0x2e, 0), (0x30, 0x31c), (0x32, 5),
    (0x34, 0x19), (0x36, 1), (0x38, 0x313), (0x3a, 1), (0x3c, 5),
    (0x3e, 0), (0x40, 0x313), (0x42, 8), (0x44, 0x26), (0x46, 1),
    (0x48, 0x316), (0x4a, 1), (0x4c, 0x0f), (0x4e, 0), (0x50, 0x317),
    (0x52, 1), (0x54, 0x0a), (0x56, 0), (0x58, 0x318), (0x5a, 1),
    (0x5e, 0), (0x5c, 8), (0x60, 0x314), (0x62, 7), (0x64, 0x19),
    (0x66, 1), (0x68, 0x315), (0x6a, 0x14), (0x6c, 0x23), (0x6e, 0),
    (0x70, 0x31d), (0x72, 1), (0x74, 9), (0x76, 0), (0x78, 0x31e),
    (0x7a, 1), (0x7c, 9), (0x7e, 0), (0x80, 0x31f), (0x82, 0x0a),
    (0x84, 0x13), (0x86, 0), (0x88, 0x320), (0x8a, 1), (0x8c, 0x28),
    (0x8e, 1), (0x90, 0x321), (0x92, 1), (0x94, 0x19), (0x96, 0),
    (0x98, 0x322), (0x9a, 1), (0x9c, 0x19), (0x9e, 0), (0xa0, 0x323),
    (0xa2, 1), (0xa4, 0x19), (0xa6, 0), (0xa8, 0x324), (0xaa, 1),
    (0xae, 1), (0xac, 0x32),
]

# ---------------------------------------------------------------- espejo
SCREEN_A, SCREEN_B, SCRW, SCRH = 480, 320, 480, 320


def st_new(d):
    return {
        "status": 0, "pre": 0, "popup": -1, "pp": 0, "pm": 0,
        "a3a": 0, "a3b": 0, "a3c": 0, "a3d": 0, "a3e": 0,
        "e989": 0, "e98a": 0, "e98b": 0, "e999": 0,
        "e9a0": 0, "e9a1": 0, "e9a2": 0, "e9a3": 0,
        "e9d0": 0, "e9d1": 0, "e9d2": 0, "e9d3": 0,
        "ea4a": 0, "ea4b": 0, "ea4d": 0, "ea4e": 0, "ea4f": 0,
        "ea50": 0, "ea51": 0, "ea54": 0,
        "c580": 0, "c582": 0, "c584": 0, "c586": 0, "c58a": 0,
        "c590": 0, "c596": 0, "c59c": 0,
        "ptr": 0, "eddc": 0,
        "box": [0] * 6, "btn": [0] * 9,
        "sel": 0, "binfo": 0, "scroll": 0,
        "fdd9": 0, "c918": d[6] & 0xFF, "c941": d[9] & 0xFF,
        "c938": 0, "c944": 0, "ccad": d[8] & 0xFF, "ccae": 0,
        "d9ef": d[7] & 0xFF, "d9f0": 0, "ebc4": d[5],
        "s2": 0, "fe24": d[4],
        "gift": 0, "pidx": 0, "phone": 0,
    }


def i16(x):
    x &= 0xFFFF
    return x - 0x10000 if x >= 0x8000 else x


def s8(x):
    x &= 0xFF
    return x - 0x100 if x >= 0x80 else x


def u8(x):
    return x & 0xFF


def u16(x):
    return x & 0xFFFF


# ------------------------------------------- unidad 3: CharInfoTouch @0x40918
def u32(x):
    return x & 0xFFFFFFFF


def touch_in_box(x, y, bx, by, bw, bh):
    """Espejo 1:1 de isTouchInBox @ELF 0x22fac (caja inclusiva, truco
    lsrs/asrs/adcs @0x22fc4..cc + u8 @0x22fce..d0)."""
    if bx > x:
        return 0
    if x > bx + bw:
        return 0
    if by > y:
        return 0
    c = 1 if u32(by + bh) >= u32(y) else 0      # cmp r3,r1 @0x22fca
    t = (0xFFFFFFFF if (by + bh) < 0 else 0)    # asrs r2,r3,#0x1f
    t += u32(y) >> 31                           # lsrs r0,r1,#0x1f
    t += c                                      # adcs r0,r2
    return u8((u32(t) << 24) >> 24)


def run_touch(tx, ty, tstate, scrw, pts, status):
    args = [BIN, "touch", str(tx), str(ty), str(tstate), str(scrw),
            str(pts), str(status)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, r.stderr)
    return r.stdout


def mirror_touch(tx, ty, tstate, scrw, pts, status):
    g = st_new([0] * 10)
    g["status"] = u8(status)
    plays = []
    changed = False
    pop = -1
    if tstate == 0:                              # bl 0x22d60 / bne @0x30926
        if touch_in_box(tx, ty, 0, 0xb4, 0x8c, 0x8c) != 0:   # @0x30936
            if pts > 0:                          # ble @0x3094c
                pop = 0x1d                       # setPopupType @0x30950
                plays.append([1, 0x1b, 0])       # play(0x1b,0) @0x30956
        elif touch_in_box(tx, ty, scrw - 0x29, 0, 0x28, 0x28) != 0:
            changed = True                       # change(0x1c,0) @0x3097a
            mirror_change(g, 0x1c, 0, [0] * 10, bytes(0xB0))
            plays.append([1, 0x1b, 0])           # play(0x1b,0) @0x30980
    return {
        "play": plays[0] if plays else [0, 0, 0],
        "pre": g["pre"], "status": g["status"],
        "popup_type": g["popup"] if changed else pop,
        "eddc": g["eddc"],
        "a3e": g["a3e"] if changed else 0,
    }


# ------------------------------------------- unidad 4: HelpKey @0x36194 /
#                                             HelpTouch @0x36218
def run_helpkey(bkey, kc, cur, status):
    args = [BIN, "helpkey", str(bkey), str(kc), str(cur), str(status)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, cur, r.stderr)
    return r.stdout


def mirror_helpkey(bkey, kc, cur, status):
    """Espejo 1:1 de inGameMenuHelpKey @ELF 0x36194."""
    g = st_new([0] * 10)
    g["status"] = u8(status)
    plays = []
    a3d = cur
    if bkey != 0:                                # @0x361a2
        if kc in (-3, 0x34):                     # abajo @0x361cc
            a3d = 0x24 if cur == 0 else u8(cur - 1)
        elif kc in (-4, 0x36):                   # arriba @0x361de
            a3d = 0 if cur == 0x24 else u8(cur + 1)
        elif kc in (-0x10, 0x30):                # cerrar @0x361f6
            mirror_change(g, 7, 0, [0] * 10, bytes(0xB0))
            plays.append([1, 0x1c, 0])           # play(0x1c,0) @0x36202
    return {"a3d": a3d,
            "play": plays[0] if plays else [0, 0, 0],
            "pre": g["pre"], "status": g["status"],
            "popup_type": g["popup"], "eddc": g["eddc"]}


def run_helptouch(tx, ty, tstate, cur, mode, scrw):
    args = [BIN, "helptouch", str(tx), str(ty), str(tstate), str(cur),
            str(mode), str(scrw)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, r.stderr)
    return r.stdout


def mirror_helptouch(tx, ty, tstate, cur, mode, scrw):
    """Espejo 1:1 de inGameMenuHelpTouch @ELF 0x36218. CX=SCREEN_A,
    CY=SCREEN_B (defaults del binario 480/320); caja3 y0 = 0."""
    g = st_new([0] * 10)
    plays = []
    a3d = cur
    if tstate == 0:                              # readyTouchPress @0x3623a
        if touch_in_box(tx, ty, SCREEN_A - 0x41, SCREEN_B + 0x56,
                        0x2d, 0x2d) != 0:        # caja1 @0x36250
            a3d = (0x24 if mode == 1 else 0x23) if cur == 0 else u8(cur - 1)
        elif touch_in_box(tx, ty, SCREEN_A + 0x14, SCREEN_B + 0x56,
                          0x2d, 0x2d) != 0:      # caja2 @0x3628a
            mx = 0x24 if mode == 1 else 0x23
            a3d = 0 if cur == mx else u8(cur + 1)
        elif touch_in_box(tx, ty, scrw - 0x1f, 0, 0x1f, 0x1f) != 0:
            mirror_change(g, 7, 0, [0] * 10, bytes(0xB0))  # @0x362d6
            plays.append([1, 0x1c, 0])           # play(0x1c,0) @0x362e2
    return {"a3d": a3d,
            "play": plays[0] if plays else [0, 0, 0],
            "pre": g["pre"], "status": g["status"],
            "popup_type": g["popup"], "eddc": g["eddc"]}


# ------------------------------------------- unidad 2: CharInfoKey @0x40738
def run_key(bkey, kc, a3e, e98b, tab, stats, pts, status):
    args = ([BIN, "key", str(bkey), str(kc), str(a3e), str(e98b), str(tab)] +
            [str(x) for x in stats] + [str(pts), str(status)])
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, r.stderr)
    return r.stdout


def mirror_key(bkey, kc, a3e, e98b, tab, stats, pts, status):
    """Espejo 1:1 de inGameMenuCharInfoKey @ELF 0x30738. stats =
    [c59c, c596, c590, c58a, c586, c584, c582, c580] (u16)."""
    stats = list(stats)
    plays = []
    resets = 0
    popups = []
    changed = False
    g = st_new([0] * 10)
    g["status"] = u8(status)
    if bkey != 0:                                    # @0x30742..48
        if kc in (-1, 0x32):                         # a3e izq @0x3079a
            a3e = 3 if a3e == 0 else u8(a3e - 1)
        elif kc in (-2, 0x38):                       # a3e der @0x307a6
            a3e = 0 if a3e == 3 else u8(a3e + 1)
        elif kc in (-3, 0x34):                       # e98b izq @0x307b6
            e98b = 2 if e98b == 0 else u8(e98b - 1)
        elif kc in (-4, 0x36):                       # e98b der @0x307c8
            e98b = 0 if e98b == 2 else u8(e98b + 1)
        elif kc in (-5, 0x35):                       # gasto @0x307e0
            plays.append([1, 0x1b, 0])               # bl play(0x1b,0)
            if pts > 0 and a3e <= 3:                 # ble / bhi
                if i16(stats[a3e]) <= 399:           # cap 0x18f @0x30824
                    stats[a3e] = u16(stats[a3e] + 1)  # strh @0x30830
                    pts -= 1                          # str @0x30834
                    resets += 1                       # bl 0x5d174 (r0=lider)
        elif kc in (-0x10, 0x30):                    # case E @0x3083c
            if tab == 0:
                if (i16(stats[4]) == i16(stats[0]) and
                        i16(stats[5]) == i16(stats[1]) and
                        i16(stats[6]) == i16(stats[2]) and
                        i16(stats[7]) == i16(stats[3])):
                    changed = True                   # bl change(0x1c) @0x308ba
                    mirror_change(g, 0x1c, 0, [0] * 10, bytes(0xB0))
                else:
                    popups.append([1, 0, -1, 0xfff9d7, -1, 4, 0x75ED2])
            elif s8(tab) == 2:                       # cmp r1,#2 @0x3084a
                tab = 0                              # strb @0x308c2
            plays.append([1, 0x1c, 0])               # bl play(0x1c,0) @0x308c8
    return {
        "a3e": g["a3e"] if changed else a3e,
        "e98b": e98b, "tab": tab,
        "c59c": stats[0], "c596": stats[1], "c590": stats[2],
        "c58a": stats[3], "c586": stats[4], "c584": stats[5],
        "c582": stats[6], "c580": stats[7],
        "pts": pts,
        "play": plays[0] if plays else [0, 0, 0],
        "reset": resets,
        "popup": popups[0] if popups else [0, 0, 0, 0, 0, 0, 0],
        "pre": g["pre"], "status": g["status"], "popup_type": g["popup"],
        "eddc": g["eddc"],
    }


def set_box(g, x, y, w, h):
    g["box"] = [w, h, x + (w >> 1), y + (h >> 1), x, y]


def set_btn_base(g, x, y, w, h, a5, a6):
    g["btn"] = [w, h, h >> 1, x, y, x + (w >> 1), a5, a6, h + a6]


def set_btn_by_box(g, x, w, h, a5):
    t = w + a5
    prod = h * t
    g["btn"] = [x, w, w >> 1,
                g["box"][5] - ((prod - a5) >> 1),
                g["box"][4] - (x >> 1),
                g["box"][4], h, a5, t]


def template_check(g, s1):
    for off, val in TPL_REF:
        f = i16(s1[off] | (s1[off + 1] << 8))
        if val is None:
            b = i16(s1[0] | (s1[1] << 8))
            if f != b:
                g["pp"], g["pm"] = 1, 0x18
                return
        elif f != i16(val):
            g["pp"], g["pm"] = 1, 0x18
            return


def mirror_change(g, state, init, d, s1):
    g["pre"] = g["status"]
    g["status"] = u8(state)
    if state > 0x25:
        return
    tgt = jt.get(state, DEFAULT)

    if tgt == 0x2CC48:                                  # caso 0 (+cae 1)
        g["c586"] = g["c59c"]
        g["c584"] = g["c596"]
        g["c582"] = g["c590"]
        g["c580"] = g["c58a"]
        g["a3e"] = 0
        g["e98b"] = 0
        tgt = 0x2CC86
    if tgt == 0x2CC86:                                  # caso 1
        g["a3e"] = 3
        g["eddc"] = 0
        if i16(d[2]) < 0:
            return
        g["eddc"] = 1
        g["binfo"] = 0
        g["scroll"] = 0x3E
        g["ptr"] = 0x11E872 + 0x6A * s8(g["a3e"])
        return
    if tgt == 0x2CCAE:                                  # caso 2
        g["a3b"] = 1
        g["a3a"] = 0
        g["a3e"] = 0
        g["a3d"] = 0
        g["ea51"] = 0
        g["ea50"] = 0
        g["ea4e"] = 0
        g["ea54"] = 0
        g["eddc"] = 1
        if i16(d[3]) < 0:
            return
        g["binfo"] = 0
        g["scroll"] = 0x3E
        g["ptr"] = 0x123B4A + 0x6A * s8(g["ea51"])
        return
    if tgt == 0x2CC1C:                                  # caso 0x1c
        if init != 0:
            g["a3e"] = 0
            g["a3d"] = 0
        else:
            g["a3e"] = g["e98a"]
        g["popup"] = 0
        g["eddc"] = 0
        return
    if tgt == 0x2CD16:                                  # caso 4
        g["a3e"] = 0
        g["e9d3"] = 0
        return
    if tgt == 0x2CD24:                                  # caso 6
        if init != 0:
            g["a3e"] = 0
            g["a3d"] = 0
            g["a3c"] = 0
            return
        g["a3d"] = u8(init)
        g["a3c"] = u8(init)
        g["a3e"] = g["e98a"]
        return
    if tgt == 0x2CD4E:                                  # caso 7
        if init != 0:
            g["sel"] = 0
        set_box(g, SCREEN_A - 0x8C, SCREEN_B - 0x7C, 0x118, 0x10E)
        set_btn_by_box(g, 0x7E, 0x16, 4, 0x14)
        return
    if tgt == 0x2CD84:                                  # caso 9 (+cae 0x25)
        if init == 0:
            return
        g["a3d"] = 0
        g["a3c"] = 0
        tgt = 0x2CD9A
    if tgt == 0x2CD9A:                                  # caso 0x25 (+cae 0xb)
        g["a3d"] = 0
        g["a3c"] = u8(d[4] + 2)
        g["fdd9"] = 0
        tgt = 0x2CDB6
    if tgt == 0x2CDB6:                                  # caso 0xb
        if init != 0:
            g["sel"] = 0
        set_box(g, SCREEN_A - 0x78, SCREEN_B - 0x78, 0xF0, 0xF0)
        set_btn_by_box(g, 0x7E, 0x16, 2, 0x11)
        return
    if tgt == 0x2CDEE:                                  # caso 0xc
        if init != 0:
            g["gift"] = -1
            g["sel"] = 0
            g["phone"] = 0
            g["pidx"] = 0
        set_box(g, SCREEN_A - 0x78, SCREEN_B - 0x78, 0xF0, 0xF0)
        set_btn_by_box(g, 0xA7, 0x34, 2, 0x0A)
        return
    if tgt == 0x2CE2A:                                  # caso 0xd
        if init != 0:
            g["sel"] = 0
        set_box(g, SCREEN_A - 0x78, SCREEN_B - 0x78, 0xF0, 0xF0)
        set_btn_by_box(g, 0xC3, 0x16, 2, 5)
        return
    if tgt == 0x2CE5A:                                  # casos 0xe/0x10
        if init != 0:
            g["sel"] = 0
        set_box(g, SCREEN_A - 0x78, SCREEN_B - 0x78, 0xF0, 0xF0)
        set_btn_base(g, SCREEN_A - 0x72, SCREEN_B - 0x3E, 0x70, 0x2B, 6, 8)
        return
    if tgt == 0x2D400:                                  # casos 0x23/0x24
        g["a3d"] = u8(d[0])
        g["a3c"] = 0
        if d[1] >= 0:
            g["a3c"] = u8(d[1])
        return
    if tgt == 0x2D424:                                  # caso 0x15
        if init == 0:
            return
        g["e9d2"] = 1
        g["a3b"] = 2
        g["a3e"] = 0
        g["a3d"] = 0
        g["ea51"] = 0
        g["ea4b"] = 0
        g["ea4a"] = 0
        g["ea4f"] = 0
        if s8(g["c918"]) == 3:
            if s8(g["d9ef"]) <= 0:
                return
            g["eddc"] = 1
            g["ptr"] = 0x11D9F0
        elif s8(g["c918"]) == 4:
            if s8(g["ccad"]) <= 0:
                return
            g["eddc"] = 1
            g["ptr"] = 0x11CCAE
        else:
            g["c944"] = g["c938"]
            if s8(g["c941"]) <= 0:
                return
            g["eddc"] = 1
        g["binfo"] = 0
        g["scroll"] = 0x3E
        return
    if tgt == 0x2D4D6:                                  # caso 0x16
        if init == 0:
            return
        if s8(g["e9d1"]) == 2:
            g["a3a"] = u8(s8(g["e9d1"]))
        g["e9d0"] = 0xFF
        g["ea51"] = 0
        g["a3b"] = 1
        g["a3e"] = 0
        g["a3d"] = 0
        g["ea54"] = 0
        return
    if tgt == 0x2D51C:                                  # caso 0x17
        if init == 0:
            return
        g["e9a3"] = 0x14
        g["e9a1"] = 0
        g["e9a2"] = 0
        g["e9a0"] = 0xFF
        g["e999"] = 0
        return
    if tgt == 0x2D544:                                  # caso 0x18 (cae 5)
        if init == 0:
            return
        g["a3e"] = 0
        g["a3d"] = 0
        return
    if tgt == 0x2D54A:                                  # caso 5
        g["a3e"] = 0
        g["a3d"] = 0
        return
    if tgt == 0x2D55A:                                  # caso 0x1b
        if init == 0:
            return
        g["a3e"] = 0
        g["a3d"] = 0
        g["a3a"] = 0
        g["a3b"] = 2
        g["ea51"] = 0
        g["ea4d"] = 0
        g["e989"] = 0
        g["ea54"] = 0
        if g["ebc4"] < 0:
            return
        g["ptr"] = 0x11EBC4
        g["eddc"] = 1
        g["binfo"] = 0
        g["scroll"] = 0x3E
        return
    if tgt == 0x2CF14:                                  # casos 0x21/0x22
        if init != 0:
            g["sel"] = 0
        set_box(g, 0, 0, SCRW, SCRH)
        set_btn_base(g, 0x10, 0x3A, (SCRW >> 1) - 0x12, 0x3F, 6, 8)
        if s8(g["status"]) == 0x21:
            g["s2"] = 0
        template_check(g, s1)
        return
    if tgt == 0x2D650:                                  # casos 0xa/0x1d
        g["a3d"] = 0
        return
    if tgt == DEFAULT:
        return
    raise AssertionError("target sin espejo: 0x%x" % tgt)


# ------------------------------------------- unidad 5: SelectKey @0x3b5c8 /
#                                              SelectTouch @0x3b7dc
# Strings pc-rel verificadas contra el ELF (add rN, pc con pc = insn+4):
#   0x764f2 "KEY_STR_65"   0x764fd "KEY_STR_64"   0x76508 "KEY_STR_2029"
#   0x76515 "KEY_STR_2052" 0x74d93 "서버 접속시\n통화료가 부과됩니다.\n접속할까요?"
STR_65, STR_64, STR_2029, STR_2052, STR_SRV = (0x764F2, 0x764FD, 0x76508,
                                               0x76515, 0x74D93)


def sel_new(d, status, a3e, e98a, e9d1, ede0):
    g = st_new(d)
    g["status"] = u8(status)
    g["a3e"] = a3e
    g["e98a"] = e98a
    g["e9d1"] = e9d1
    g["ede0"] = ede0
    g["edf1"] = 0
    g["cdb8"] = 0
    g["cdb9"] = 0
    g["a16"] = 0
    g["w6758"] = 0
    g["ptype"] = 0
    g["crystal"] = 0
    g["popupinfo"] = [0, 0, 0, 0, 0, 0, 0]
    return g


def sel_out(g):
    exp = mirror_out(g)
    exp.update({
        "ede0": g["ede0"], "edf1": g["edf1"], "cdb8": g["cdb8"],
        "cdb9": g["cdb9"], "a16": g["a16"], "w6758": g["w6758"],
        "ptype": g["ptype"], "crystal": g["crystal"],
        "popupinfo": g["popupinfo"],
    })
    return exp


def run_selkey(bkey, kc, a3e, e98a, e9d1, ede0, can, cash, status, d0, d1,
               s1):
    args = [BIN, "selkey", str(bkey), str(kc), str(a3e), str(e98a),
            str(e9d1), str(ede0), str(can), str(cash), str(status),
            str(d0), str(d1), s1.hex()]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, r.stderr)
    return r.stdout


def mirror_selkey(bkey, kc, a3e, e98a, e9d1, ede0, can, cash, status, d0,
                  d1, s1):
    """Espejo 1:1 de inGameMenuSelectKey @ELF 0x3b5c8."""
    d = [d0, d1, 0, 0, 0, 0, 0, 0, 0, 0]
    g = sel_new(d, status, a3e, e98a, e9d1, ede0)
    if bkey != 0:                                # gate @0x3b5d6
        if kc in (-1, 0x32):                     # fila arriba @0x3b62a
            v = a3e
            a3e = u8(v - 3)                      # subs/strb @0x3b630..36
            if a3e & 0x80:                       # lsls/bmi @0x3b63a..40
                a3e = u8(v + 6)                  # adds + strb @0x3b65c
            g["a3e"] = a3e
        elif kc in (-2, 0x38):                   # fila abajo @0x3b642
            v = a3e
            a3e = u8(v + 3)
            if s8(a3e) > 8:                      # bgt @0x3b654..56
                a3e = u8(v - 6)
            g["a3e"] = a3e
        elif kc in (-3, 0x34):                   # col izq @0x3b660
            g["a3e"] = 8 if a3e == 0 else u8(a3e - 1)
        elif kc in (-4, 0x36):                   # col der @0x3b672
            g["a3e"] = 0 if a3e == 8 else u8(a3e + 1)
        elif kc == -0x10:                        # setGamePlayStatus(2)
            g["pp"] = 2                          # bl 0x22850 @0x3b79c
        elif kc in (-5, 0x35):                   # confirmar @0x3b68a
            sel = s8(a3e)                        # ldrsb @0x3b690
            if (sel & 0xFF) > 8:                 # bhi @0x3b694..96
                mirror_change(g, s8(g["e98a"]), 1, d, s1)
            elif sel == 4:                       # @0x3b6c6
                g["e98a"] = 0x16                 # strb @0x3b6cc
                g["e9d1"] = 2                    # strb @0x3b6d4
                g["crystal"] = 1                 # bl 0x2834c @0x3b6d6
                mirror_change(g, 0x16, 1, d, s1)
            elif sel == 6:                       # save @0x3b6e4
                if can == 0:                     # popup rojo @0x3b6f0
                    g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 1, STR_65]
                else:                            # srv fee @0x3b6fc
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4, STR_SRV]
                    g["ptype"] = 5               # bl 0x27c10 @0x3b710
                    g["ede0"] = 0                # strb @0x3b77e
            elif sel == 7:                       # cash @0x3b716
                c = s8(cash)                     # ldrsb @0x3b71c
                if c != 0:                       # bne @0x3b724
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4, STR_64]
                    g["ede0"] = 0
                elif can != 0:                   # bne @0x3b72c
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4, STR_SRV]
                    g["ptype"] = 6               # bl 0x27c10 @0x3b758
                    g["ede0"] = 0                # strb r6 @0x3b760
                else:
                    g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 1, STR_65]
            else:                                # 0/1/2/3/5/8 (tabla
                g["e98a"] = {0: 0, 1: 1, 2: 2,   # @0x3b69c via case_uqi)
                             3: 4, 5: 5, 8: 7}[sel]
                mirror_change(g, s8(g["e98a"]), 1, d, s1)
    return sel_out(g)


def run_seltouch(tx, ty, tstate, a3e, e98a, e9d1, ede0, edf1, can, cash,
                 a16, s2, w6758, status, d0, d1, s1):
    args = ([BIN, "seltouch", str(tx), str(ty), str(tstate), str(a3e),
             str(e98a), str(e9d1), str(ede0), str(edf1), str(can),
             str(cash), str(a16), str(s2), str(w6758), str(status),
             str(d0), str(d1), s1.hex()])
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, r.stderr)
    return r.stdout


def mirror_seltouch(tx, ty, tstate, a3e, e98a, e9d1, ede0, edf1, can, cash,
                    a16, s2, w6758, status, d0, d1, s1):
    """Espejo 1:1 de inGameMenuSelectTouch @ELF 0x3b7dc. CX = SCREEN_A,
    CY = SCREEN_B; SCRHEIGHT = *0x1ec18c = SCRH."""
    d = [d0, d1, 0, 0, 0, 0, 0, 0, 0, 0]
    g = sel_new(d, status, a3e, e98a, e9d1, ede0)
    g["edf1"] = edf1
    g["s2"] = s2
    g["w6758"] = w6758
    g["a16"] = a16
    if tstate == 0:                              # readyTouchPress @0x3b7f2
        cx = SCREEN_A - 0x76                     # @0x3b7fe
        cy = SCREEN_B - 0x50                     # @0x3b808
        hit = -1                                 # r7 = 0xff @0x3b7f6
        for c in range(9):                       # loop @0x3b80c..6c
            col, row = c % 3, c // 3             # idivmod/idiv @0x3b81e/36
            if touch_in_box(tx, ty, cx + 0x6e * col - 0x23,
                            cy + 0x46 * row - 0x19, 0x5a, 0x46) != 0:
                g["a3e"] = c                     # strb @0x3b862
                hit = c
        if hit == -1:                            # (u8)r7 > 8 @0x3b874
            if touch_in_box(tx, ty, 0, SCRH - 0x23, 0x9b,
                            0x23) != 0:          # caja 1 @0x3b9a8
                g["pp"] = 4                      # bl 0x22850 @0x3b9c8
                mirror_change(g, 0x22, 1, d, s1)     # @0x3b9cc..d0
            elif touch_in_box(tx, ty, SCRW - 0x28, SCRH - 0x23, 0x28,
                              0x28) != 0:        # caja 2 @0x3b9d6 (r3
                g["pp"] = 2                      # arrastrado de la caja 1)
                g["edf1"] = 2                    # strb @0x3b9fa
        else:                                    # case_uqi @0x3b878
            if hit in (0, 1, 2, 5):              # 0x3b9fe: r7 = r3 = idx
                r7 = hit
            elif hit == 3:                       # @0x3b886
                r7 = 4
            elif hit == 4:                       # @0x3b88a
                g["e9d1"] = 2                    # strb @0x3b890
                g["crystal"] = 1                 # bl 0x2834c @0x3b892
                r7 = 0x16
            elif hit == 6:                       # @0x3b89a
                r7 = 0x21
            elif hit == 7:                       # @0x3b89e
                r7 = 0x12
            else:                                # celda 8 @0x3b8a2
                r7 = 7
            g["e98a"] = r7                       # strb @0x3b8b0
            to99c = True
            if r7 == 0x12:                       # beq @0x3b8b8
                if a16 == 2:                     # ldrsh+cmp @0x3b934
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4,
                                      STR_2052]
                    g["ede0"] = 0                # @0x3b994..9a
                else:
                    c = s8(cash)                 # ldrsb @0x3b94a
                    if c != 0:                   # bne @0x3b94e
                        g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4,
                                          STR_64]
                        g["ede0"] = 0
                    elif can != 0:               # bne @0x3b956
                        mirror_change(g, 0x23, 1, d, s1)  # @0x3b96e..72
                        g["ede0"] = 0            # strb r5 @0x3b97a
                    else:                        # popup rojo @0x3b958
                        g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 1,
                                          STR_65]
                to99c = False                    # toda la rama sale
            elif r7 == 0x21:                     # beq @0x3b8bc
                if can == 0:                     # cmp @0x3b8c8
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 1,
                                      STR_2029]  # @0x3b8cc..dc
                    g["s2"] = 1                  # strb r5 @0x3b8e8
                    g["cdb8"] = u8(w6758)        # @0x3b8f2
                    g["cdb9"] = u8(status)       # = *(0x10ea41) @0x3b8fe
                    r7 = 0x22                    # movs @0x3b8e4
            elif r7 == 0x0E:                     # beq @0x3b8c0 (no
                if can == 0:                     # alcanzable desde tabla)
                    g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 1, STR_65]
                else:                            # @0x3b91c..22
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4, STR_SRV]
                    g["ptype"] = 5               # bl 0x27c10 @0x3b928
                    g["ede0"] = 0                # @0x3b994..9a
                to99c = False                    # ambas vias salen
            if to99c:                            # 0x3b99c
                g["pp"] = 4                      # bl 0x22850 @0x3b9a0
                mirror_change(g, s8(r7), 1, d, s1)   # @0x3b9a4..d0
    return sel_out(g)


# ---------------------------------------- unidad 6: LostMemoryKey @0x3d09c /
#                                          LostMemoryTouch @0x3d1b4
# Bases .data verificadas contra el ELF: GOT 0x79890 -> 0xe7050 (titulos por
# pagina, stride 0x29: "KEY_STR_1871/1872/1873/1647/1874/1875"...) y
# GOT 0x79894 -> 0xe3d92 (descripciones, stride 0x1b1). La tabla .bss
# 0x110c50 (GOT 0x794b8) se inyecta con TODOS sus bytes = tbl (el original
# solo lee tabla[(s8)cur] @0x3d14a).
LM_TITLE, LM_DESC = 0xE7050, 0xE3D92


def lm_new(cur=0):
    g = st_new([0] * 10)
    g["a3d"] = u8(cur)
    g["ede0"] = 0
    g["edf1"] = 0
    g["cdb8"] = 0
    g["cdb9"] = 0
    g["a16"] = 0
    g["w6758"] = 0
    g["ptype"] = 0
    g["crystal"] = 0
    g["popupinfo"] = [0, 0, 0, 0, 0, 0, 0]
    return g


def lm_out(g):
    exp = mirror_out(g)
    exp.update({
        "ede0": g["ede0"], "edf1": g["edf1"], "cdb8": g["cdb8"],
        "cdb9": g["cdb9"], "a16": g["a16"], "w6758": g["w6758"],
        "ptype": g["ptype"], "crystal": g["crystal"],
        "popupinfo": g["popupinfo"],
    })
    return exp


def run_lmkey(bkey, kc, cur, tbl):
    args = [BIN, "lmkey", str(bkey), str(kc), str(cur), str(tbl)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, cur, r.stderr)
    return r.stdout


def mirror_lmkey(bkey, kc, cur, tbl):
    """Espejo 1:1 de inGameMenuLostMemoryKey @ELF 0x3d09c."""
    g = lm_new(cur)
    if bkey != 0:                                # gate @0x3d0a6-aa
        if kc in (-1, 0x32):                     # arriba @0x3d0f4
            if s8(g["a3d"]) > 0:                 # lsls/cmp/bgt @0x3d0fa
                g["a3d"] = u8(g["a3d"] - 1)      # subs @0x3d0fc
        elif kc in (-2, 0x38):                   # abajo @0x3d104
            if s8(g["a3d"]) <= 0x1c:             # cmp/ble @0x3d110-12
                g["a3d"] = u8(g["a3d"] + 1)      # adds @0x3d10e
        elif kc in (-3, 0x34):                   # @0x3d116
            if s8(g["a3d"]) > 5:                 # cmp/bgt @0x3d122-24
                g["a3d"] = u8(g["a3d"] - 6)      # subs @0x3d120
        elif kc in (-4, 0x36):                   # @0x3d128
            if s8(g["a3d"]) <= 0x17:             # cmp/bgt @0x3d132-34
                g["a3d"] = u8(g["a3d"] + 6)      # adds @0x3d136
        elif kc == -0x10:                        # cerrar @0x3d182
            g["pp"] = 2                          # bl 0x22850 @0x3d184
        elif kc in (-5, 0x35):                   # confirmar @0x3d13c
            c = s8(g["a3d"])                     # ldrb+lsls/asrs
            if tbl == 1:                         # tabla[(s8)cur] == 1
                g["popupinfo"] = [1, LM_TITLE + 0x29 * c, -1, 0xfff9d7,
                                  -1, 0x17, LM_DESC + 433 * c]
                # bl 0x2b334 @0x3d17a; r0 = muls 0x29 @0x3d152-54;
                # r2 = 433*cur (3cur<<3 + 3cur)<<4 + cur) @0x3d15a-6e
    return lm_out(g)


def run_lmtouch(tx, ty, tstate, cur, a3e, edf1, w6424):
    args = [BIN, "lmtouch", str(tx), str(ty), str(tstate), str(cur),
            str(a3e), str(edf1), str(w6424)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, r.stderr)
    return r.stdout


def mirror_lmtouch(tx, ty, tstate, cur, a3e, edf1, w6424):
    """Espejo 1:1 de inGameMenuLostMemoryTouch @ELF 0x3d1b4. Cajas:
    (0x0a, 0x10a, 0x28, 0x28) @0x3d1e2 y (0xd7, 0x10a, 0x28, 0x28)
    @0x3d206; 6 barras (0x14, 0x36+0x25*i, 0xdc, 0x21) @0x3d232; cierre
    (*0x1d6424-0x28, 0, 0x28, 0x28) @0x3d286."""
    g = lm_new(cur)
    g["a3e"] = a3e
    g["edf1"] = edf1
    if tstate == 0:                              # readyTouchPress @0x3d1ca
        if touch_in_box(tx, ty, 0x0a, 0x10a, 0x28, 0x28) != 0:
            if s8(g["a3d"]) > 5:                 # @0x3d1ee-f4
                g["a3d"] = u8(g["a3d"] - 6)      # strb @0x3d21a
        elif touch_in_box(tx, ty, 0xd7, 0x10a, 0x28, 0x28) != 0:
            if s8(g["a3d"]) <= 0x17:             # @0x3d212-16
                g["a3d"] = u8(g["a3d"] + 6)      # strb @0x3d21a
        else:
            hit = -1
            for i in range(6):                   # barras @0x3d222-6e
                if touch_in_box(tx, ty, 0x14, 0x36 + 0x25 * i,
                                0xdc, 0x21) != 0:
                    hit = i
                    break                        # b 0x3d2a6 @0x3d262
            if hit >= 0:
                g["a3e"] = hit                   # strb r5 @0x3d242
                g["a3d"] = u8(hit + 6 * (s8(g["a3d"]) // 6))
                # idiv 0x6e9b8 @0x3d24a + muls/adds @0x3d250-64 + strb
            elif touch_in_box(tx, ty, w6424 - 0x28, 0, 0x28,
                              0x28) != 0:        # cierre @0x3d286
                g["pp"] = 2                      # bl 0x22850 @0x3d290
                g["edf1"] = 2                    # strb @0x3d2a4
    return lm_out(g)


# ---------------------------------------- unidad 7: SetSystemKey @0x34648 /
#                                          SetSystemTouch @0x3459c
# Tabla case_uqi @0x346b4 = 02 28 2a 2f (target = 0x346b4 + 2*byte):
#   sel 0 -> 0x346b8 (canISave), sel 1 -> 0x34704 change(9,0),
#   sel 2 -> 0x34708 change(0xa,0), sel 3 -> 0x34712 popup "KEY_STR_1899".
# Strings verificadas contra el ELF: 0x76102 "KEY_STR_1898",
# 0x7610f "KEY_STR_1899", 0x75b76 "KEY_STR_2002". setPopupNextStepType
# @0x277d8 escribe solo r0 (strb @0x277de) en el byte 0x10eb0c (GOT
# 0x795d8); pressTouchKeyEvent @0x22f88: flag 0x1066b4 = 1 + *(int*)
# 0x10edf1 = key (str @0x22f9e, el byte bajo solapa con edf1).
SS_KEY_1898, SS_KEY_1899, SS_KEY_2002 = (0x76102, 0x7610F, 0x75B76)


def ss_new(sel=0, ede0=0, edf1=0, tflag=0, tkey=0):
    g = st_new([0] * 10)
    g["sel"] = sel
    g["ede0"] = ede0
    g["edf1"] = edf1
    g["tflag"] = tflag
    g["tkey"] = tkey
    g["eb0c"] = 0
    g["cdb8"] = 0
    g["cdb9"] = 0
    g["a16"] = 0
    g["w6758"] = 0
    g["ptype"] = 0
    g["crystal"] = 0
    g["popupinfo"] = [0, 0, 0, 0, 0, 0, 0]
    g["plays"] = [0, 0, 0]
    return g


def ss_out(g):
    exp = lm_out(g)
    exp.update({"eb0c": g["eb0c"], "tflag": g["tflag"],
                "tkey": g["tkey"], "plays": g["plays"]})
    return exp


def ss_plays(g, plays):
    if plays:
        g["plays"] = [len(plays), plays[-1][0], plays[-1][1]]
    else:
        g["plays"] = [0, 0, 0]


def press_touch_key(g, key):
    """pressTouchKeyEvent @0x22f88: if (flag 0x1066b4 == 0) { flag = 1;
    *(int*)0x10edf1 = key } (store de 32 bits: solapa el byte edf1)."""
    if g["tflag"] == 0:                          # ldrb/cmp/bne @0x22f8e-92
        g["tflag"] = 1                           # movs/strb @0x22f94-96
        g["tkey"] = key                          # str r0,[r3] @0x22f9e
        g["edf1"] = u8(key)                      # solape little-endian


def run_sskey(bkey, kc, sel, ede0, can):
    args = [BIN, "sskey", str(bkey), str(kc), str(sel), str(ede0),
            str(can)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, sel, r.stderr)
    return r.stdout


def mirror_sskey(bkey, kc, sel, ede0, can):
    """Espejo 1:1 de inGameMenuSetSystemKey @ELF 0x34648."""
    g = ss_new(sel, ede0)
    plays = []
    if bkey != 0:                                # gate @0x34656-5e
        if kc in (-1, 0x32):                     # arriba @0x34692
            g["sel"] = 3 if sel == 0 else sel - 1
        elif kc in (-2, 0x38):                   # abajo @0x3469c
            g["sel"] = 0 if sel == 3 else sel + 1
        elif kc in (-0x10, 0x30):                # cerrar @0x3473a
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
            g["a3e"] = 8                         # strb 8 @0x3474a (tras
                                                 # el change)
            plays.append((0x1C, 0))              # bl 0x58a20 @0x3474e
        elif kc in (-5, 0x35):                   # confirmar @0x346aa
            if (sel & 0xFFFFFFFF) > 3:           # cmp/bhi @0x346ac
                plays.append((0x1B, 0))          # @0x3474e via 0x34736
            elif sel == 0:                       # tabla[0]=0x02 -> 0x346b8
                if can != 0:                     # cmp/beq @0x346c2-4
                    g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4,
                                      SS_KEY_1898]
                    g["ede0"] = 0                # strb @0x346e2
                    g["eb0c"] = 1                # bl 0x277d8 @0x34732
                    plays.append((0x1B, 0))      # @0x3474e via 0x34736
                else:
                    plays.append((0x1B, 0))      # bl 0x58a20 @0x346ea
                    g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 1,
                                      SS_KEY_2002]
                    plays.append((0x1B, 0))      # SEGUNDO @0x3474e
            elif sel == 1:                       # tabla[1]=0x28 -> 0x34704
                mirror_change(g, 9, 0, [0] * 10, bytes(0xB0))
                plays.append((0x1B, 0))          # b 0x34736 @0x34710
            elif sel == 2:                       # tabla[2]=0x2a -> 0x34708
                mirror_change(g, 0xA, 0, [0] * 10, bytes(0xB0))
                plays.append((0x1B, 0))
            elif sel == 3:                       # tabla[3]=0x2f -> 0x34712
                g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 4, SS_KEY_1899]
                g["ede0"] = 0                    # strb @0x34730
                g["eb0c"] = 3                    # bl 0x277d8 @0x34732
                plays.append((0x1B, 0))
    ss_plays(g, plays)
    return ss_out(g)


def run_sstouch(tx, ty, tstate, sel, ede0, edf1, tflag, tkey,
                b0, b1, b3, b4, b8):
    args = [BIN, "sstouch", str(tx), str(ty), str(tstate), str(sel),
            str(ede0), str(edf1), str(tflag), str(tkey), str(b0), str(b1),
            str(b3), str(b4), str(b8)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, r.stderr)
    return r.stdout


def mirror_sstouch(tx, ty, tstate, sel, ede0, edf1, tflag, tkey,
                   b0, b1, b3, b4, b8):
    """Espejo 1:1 de inGameMenuSetSystemTouch @ELF 0x3459c. 4 filas
    (btn[3], btn[4]+8+btn[8]*i, btn[0], btn[1]) @0x345d2; cierre
    (scrwidth-0x1f, btn[4]+8+3*btn[8], 0x1f, 0x1f) @0x345fc (y heredada
    de la ultima iteracion i=3). El touch NO llama a play."""
    g = ss_new(sel, ede0, edf1, tflag, tkey)
    g["btn"] = [b0, b1, 0, b3, b4, 0, 0, 0, b8]
    if tstate == 0:                              # readyTouchPress @0x345b2
        hit = -1
        for i in range(4):                       # loop @0x345ba-e8
            if touch_in_box(tx, ty, b3, b4 + 8 + b8 * i,
                            b0, b1) != 0:        # bl 0x22fac @0x345d2
                hit = i
                break                            # b 0x3460c @0x345e2
        if hit >= 0:
            g["sel"] = hit                       # bl 0x28d70 @0x345dc
            press_touch_key(g, -5)               # bl 0x22f88 @0x34608
        elif touch_in_box(tx, ty, 480 - 0x1F, b4 + 8 + 3 * b8,
                          0x1F, 0x1F) != 0:      # cierre @0x345fc
            press_touch_key(g, -0x10)            # @0x34604-08
    return ss_out(g)


# ---------------------------------------- unidad 8: LoadGameKey @0x2b580 /
#                                          LoadGameTouch @0x2b39c
# GOT verificadas con pyelftools (los apuntes previos fallaban la aritmetica
# pc-rel: los slots reales son 0x7927c -> 0x110a20 y 0x79278 -> 0x110a22,
# NO 0x1ec1a8/0x1ec1a4). Strings verificadas: 0x75ca1 (coreano "no hay
# datos guardados...", r2 = 0x4a691 + pc(0x2b610)) y 0x75c87
# "KEY_STR_1894" (r2 = 0x4a87d + pc(0x2b40a)). setLoadType @0x22884.
LG_NODATA, LG_1894 = 0x75CA1, 0x75C87


def lg_new(cur=0, ede0=0):
    g = ss_new(0, ede0)
    g["edf1"] = u8(cur)
    g["a8"] = 0
    g["f"] = [0, 0, 0]
    g["lt"] = 0
    return g


def lg_out(g):
    exp = ss_out(g)
    exp.update({"a8": g["a8"], "f0": g["f"][0], "f1": g["f"][1],
                "f2": g["f"][2], "lt": g["lt"]})
    return exp


def run_lgkey(bkey, kc, cur, ede0, f0, f1, f2):
    args = [BIN, "lgkey", str(bkey), str(kc), str(cur), str(ede0),
            str(f0), str(f1), str(f2)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, cur, r.stderr)
    return r.stdout


def mirror_lgkey(bkey, kc, cur, ede0, f0, f1, f2):
    """Espejo 1:1 de inGameMenuLoadGameKey @ELF 0x2b580. cur = ldrb
    (0..255) de *0x10edf1 @0x2b5c6/da; la tabla 0x110a22 se lee con
    ldrsh en (s8)cur*2 bytes @0x2b600 (fuera de los slots 0..2 devuelve
    0: el resto del array esta a cero)."""
    g = lg_new(cur, ede0)
    g["f"] = [f0, f1, f2]
    plays = []
    if bkey != 0:                                # gate @0x2b58a-8e
        if kc in (-1, 0x32):                     # arriba @0x2b5c2
            g["edf1"] = 2 if cur == 0 else u8(cur - 1)   # strb @0x2b5e8
        elif kc in (-2, 0x38):                   # abajo @0x2b5d4
            g["edf1"] = 0 if cur == 2 else u8(cur + 1)   # strb @0x2b5e8
        elif kc in (-0x10, 0x30):                # cerrar @0x2b62c
            g["pm"] = 7                          # bl 0x29eac @0x2b62e
            g["edf1"] = 1                        # strb @0x2b63a
            plays.append((0x1C, 0))              # bl 0x58a20 @0x2b63e
        elif kc in (-5, 0x35):                   # confirmar @0x2b5ec
            g["a8"] = u8(cur)                    # strb @0x2b5f6
            idx = s8(cur)                        # lsls 0x18/asrs 0x17
            val = g["f"][idx] if 0 <= idx <= 2 else 0
            if val == -1:                        # adds/beq @0x2b602-04
                g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 4, LG_NODATA]
                g["ede0"] = 0                    # strb @0x2b61e
                plays.append((0x1B, 0))          # @0x2b628-3e
            else:
                g["lt"] = 2                      # bl 0x22884 @0x2b624
                plays.append((0x1B, 0))          # @0x2b628-3e
    ss_plays(g, plays)
    return lg_out(g)


def run_lgtouch(tx, ty, tstate, cur, ede0, f0, f1, f2):
    args = [BIN, "lgtouch", str(tx), str(ty), str(tstate), str(cur),
            str(ede0), str(f0), str(f1), str(f2)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, r.stderr)
    return r.stdout


def mirror_lgtouch(tx, ty, tstate, cur, ede0, f0, f1, f2):
    """Espejo 1:1 de inGameMenuLoadGameTouch @ELF 0x2b39c. Pantalla fija:
    0x1ec188 = 480, 0x1ec184 = 320, 0x1ec190 = 480. 3 filas (480-0xa0,
    320-0x71 + 0x54*i, 0x140, 0x50) @0x2b3da; cierre (480-0x1f,
    [sp,0x10] = 0, 0x1f, 0x1f) @0x2b446 (el play del cierre usa r1 =
    [sp,0x10] = 0 @0x2b456). La fila con slot vacio NO llama a play."""
    g = lg_new(cur, ede0)
    g["f"] = [f0, f1, f2]
    plays = []
    if tstate == 0:                              # readyTouchPress @0x2b3aa
        x0, y0 = 480 - 0xA0, 320 - 0x71          # @0x2b3ba / @0x2b3c4
        hit = -1
        for i in range(3):                       # loop @0x2b3c8-32
            if touch_in_box(tx, ty, x0, y0 + 0x54 * i,
                            0x140, 0x50) != 0:   # bl 0x22fac @0x2b3da
                hit = i
                break                            # rama hit @0x2b3e8
        if hit >= 0:
            g["edf1"] = hit                      # strb @0x2b3ee
            g["a8"] = hit                        # strb @0x2b3f4
            if g["f"][hit] == -1:                # ldrsh @0x2b3fa + bne
                g["popupinfo"] = [1, 0, -1, 0xf03300, -1, 4, LG_1894]
                g["ede0"] = 0                    # strb @0x2b418
                # b 0x2b464 @0x2b41a: SIN play
            else:
                g["lt"] = 2                      # bl 0x22884 @0x2b41e
                plays.append((0x1B, 0))          # @0x2b422-60
        elif touch_in_box(tx, ty, 480 - 0x1F, 0, 0x1F,
                          0x1F) != 0:            # cierre @0x2b446
            g["pm"] = 7                          # bl 0x29eac @0x2b450
            g["edf1"] = 1                        # strb @0x2b45e
            plays.append((0x1C, 0))              # bl 0x58a20 @0x2b460
    ss_plays(g, plays)
    return lg_out(g)


# ---------------------------------------- unidad 9: SkillTreeKey @0x351fc /
#                                          SkillTreeTouch @0x35ab0
# GOTs verificadas con pyelftools (base r4 = 0x79eb4): 0x79704 -> 0x10eddc,
# 0x79674 -> 0x10e9d3, 0x79678 -> 0x10ea39, 0x796f0 -> 0x10ea3e,
# 0x79550 -> 0x11bc09 (tabla bytes .bss), 0x7958c -> 0x7d808
# (selectBlade), 0x79200 -> 0x1ec18c (scrheight). Strings: 0x7628a /
# 0x762da (popups coreanos del confirm tab 0). Hooks: buttonInfoWindowKey
# @0x350f4 y buttonInfoWindowTouch2 @0x35924 (PORTADAS en shop.c/main.c).
ST_A, ST_B = 0x7628A, 0x762DA


def cmod4(x):
    """Resto con semantica C (truncado hacia 0), como el idioma ARM
    ((x-1)|-4)+1 @0x3536e-7e."""
    r = abs(x) % 4
    return -r if x < 0 else r


def sk_new(tab=0, cur=0, eddc=0, a39=0):
    g = ss_new(0, 0)
    g["e9d3"] = u8(tab)
    g["a3e"] = u8(cur)
    g["eddc"] = eddc
    g["a39"] = a39
    g["b808"] = 0
    g["biwk"] = 0
    g["biwt2"] = [0, 0, 0]
    return g


def sk_out(g):
    exp = ss_out(g)
    exp.update({"a39": g["a39"], "b808": g["b808"], "biwk": g["biwk"],
                "biwt2": g["biwt2"]})
    return exp


def run_stkey(bkey, kc, tab, cur, eddc, a39, v):
    args = [BIN, "stkey", str(bkey), str(kc), str(tab), str(cur),
            str(eddc), str(a39), str(v)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (bkey, kc, tab, cur, r.stderr)
    return r.stdout


def mirror_stkey(bkey, kc, tab, cur, eddc, a39, v):
    """Espejo 1:1 de inGameMenuSkillTreeKey @ELF 0x351fc. La tabla
    0x11bc09 se inyecta LLENA del valor v (cualquier indice (s8)cur lee
    v); cur se lee con ldrb (u8) @0x3527e/90 y se escribe con strb."""
    g = sk_new(tab, cur, eddc, a39)
    val = u8(v)                                  # ldrb [(s8)cur] @0x352ae
    plays = []
    if g["eddc"] == 1:                           # cmp/beq @0x35208-0a
        g["biwk"] = 1                            # bl 0x350f4 @0x35216
        return sk_out(g)                         # b 0x35404 @0x3521a
    if g["eddc"] != 0 and g["eddc"] != 2:        # cmp/beq @0x3520c-14
        return sk_out(g)
    if bkey == 0:                                # ldrb/beq @0x35220-26
        return sk_out(g)
    g["eddc"] = 0                                # str @0x3522c
    if u8(tab) == 0:                             # cmp r1,r0 bne @0x35238
        if kc in (-0x10, 0x30):                  # cerrar @0x35240 (cola
            mirror_change(g, 0x1C, 0,            # comun 0x353d0)
                          [0] * 10, bytes(0xB0))
            g["a3e"] = 3                         # strb @0x353e0
            plays.append((0x1C, 0))              # bl 0x58a20 @0x353e4
        elif kc in (-5, 0x35):                   # confirmar @0x352a2
            if s8(val) < 0:                      # lsls/bpl @0x352b0-2
                g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 1, ST_A]
            elif val == 0:                       # cmp/bne @0x352c6-8
                g["popupinfo"] = [1, 0, -1, 0xfff9d7, -1, 1, ST_B]
            else:
                g["a3e"] = 3                     # strb @0x352e8
                g["popup"] = 0x16                # bl 0x29e14 @0x352ea
            plays.append((0x1B, 0))              # @0x353cc-3e4
        elif kc in (-1, 0x32):                   # arriba @0x35280
            if s8(cur) > 0:                      # lsls/cmp/ble @0x35280-8a
                g["a3e"] = u8(cur - 1)           # subs/strb @0x35402
        elif kc in (-2, 0x38):                   # abajo @0x35294
            if s8(cur) <= 4:                     # cmp/bgt @0x35298-9e
                g["a3e"] = u8(cur + 1)           # adds @0x35296
        elif kc == 0x33:                         # cambiar tab @0x352f0
            g["e9d3"] = 1                        # strb @0x352f2 (tab==0)
            g["a3e"] = u8(tab)                   # strb r1,[r3] @0x352f8
    else:
        if kc in (-0x10, 0x30):                  # cerrar @0x352fc
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
            g["a3e"] = 3                         # @0x353e0
            plays.append((0x1C, 0))              # @0x353e4
        elif kc in (-1, 0x32):                   # arriba @0x35348
            if s8(cur) > 3:                      # cmp/bgt @0x3534e-52
                g["a3e"] = u8(cur - 4)           # subs #4 @0x3534c
        elif kc in (-2, 0x38):                   # abajo @0x3535a
            if s8(cur) <= 0xB:                   # cmp/ble @0x35360-4
                g["a3e"] = u8(cur + 4)           # adds #4 @0x3535e
        elif kc == 0x34:                         # izq @0x35366
            if cmod4(s8(cur)) > 0:               # ands/idioma @0x3536e-7e
                g["a3e"] = u8(cur - 1)           # subs #1 @0x35382
        elif kc in (-4, 0x36):                   # der @0x3538a
            if cmod4(s8(cur)) != 3:              # cmp/beq @0x353a8-aa
                g["a3e"] = u8(cur + 1)           # adds #1 @0x353ac
        elif kc in (-5, 0x35):                   # confirmar @0x353b2
            if a39 > 0x7F:                       # ldrb/bhi @0x353b6-ba
                pass                             # epilogo SIN play
            else:
                g["eddc"] = 1                    # str @0x353c0
                g["binfo"] = 0                   # bl 0x29b5c @0x353c2
                g["sy"] = 0x3E                   # bl 0x29e04 @0x353c8
                plays.append((0x1B, 0))          # @0x353cc-3e4
        elif kc == 0x33:                         # cambiar tab @0x353ea
            nt = u8(tab + 1)                     # adds/lsls/lsrs
            g["e9d3"] = u8(nt)                   # strb @0x353f0
            if s8(nt) > 2:                       # lsls/asrs/cmp/ble
                nt = 0                           # strb r0,[r2] @0x353fa
            g["e9d3"] = u8(nt)
            g["a3e"] = 0                         # strb @0x35402
    ss_plays(g, plays)
    return sk_out(g)


def run_sttouch(tx, ty, tstate, tab, cur, eddc, a39, v):
    args = [BIN, "sttouch", str(tx), str(ty), str(tstate), str(tab),
            str(cur), str(eddc), str(a39), str(v)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tstate, tab, r.stderr)
    return r.stdout


def mirror_sttouch(tx, ty, tstate, tab, cur, eddc, a39, v):
    """Espejo 1:1 de inGameMenuSkillTreeTouch @ELF 0x35ab0. Pantalla
    fija: 0x1ec188 = 480, 0x1ec184 = 320, 0x1ec190 = 480. Cierre
    (480-0x24, 320 - 320/2 + 4, 0x1f, 0x1f) @0x35af4 (y 2a vez @0x35c92
    en el arbol B); tabs (0x18+0x46*i, 0x19, 0x3c, 0x1e) @0x35b2c; filas
    tab 0 (0x14, 0x47+0x25*i, 0xdc, 0x24) @0x35b90; cierre 2 (0x136,
    320-0x41, 0x64, 0x23) @0x35bc2; grid 16 celdas (bx-5, by-5, 0x25,
    0x25) @0x35c38."""
    g = sk_new(tab, cur, eddc, a39)
    plays = []
    if tstate == 0:                              # readyTouchPress @0x35aba
        cx, cy = 480 - 0x24, 320 - 320 // 2 + 4  # @0x35ad4-af0
        if touch_in_box(tx, ty, cx, cy, 0x1F, 0x1F) != 0:   # @0x35af4
            g["pp"] = 4                          # bl 0x22850 @0x35b02
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
            g["a3e"] = 3                         # strb @0x35b14
            plays.append((0x1B, 0))              # @0x35bee-b5a
            ss_plays(g, plays)
            return sk_out(g)                     # b 0x35ce2 @0x35b16
        hit_tab = -1
        for i in range(3):                       # loop @0x35b1c-6a
            if touch_in_box(tx, ty, 0x18 + 0x46 * i, 0x19, 0x3C,
                            0x1E) != 0:          # bl 0x22fac @0x35b2c
                hit_tab = i
                break                            # rama hit @0x35b3a
        if hit_tab >= 0:
            g["e9d3"] = hit_tab                  # strb r7,[r3] @0x35b3e
            g["a3e"] = 0                         # strb r4,[r3] @0x35b44
            g["eddc"] = 1                        # str @0x35b4a
            g["binfo"] = 0                       # bl 0x29b5c @0x35b4c
            g["scroll"] = 0x3E                   # bl 0x2cba0 @0x35b52
            plays.append((0x1B, 0))              # @0x35b56-5a
        elif s8(g["e9d3"]) == 0:                 # ldrsb/cmp/bne @0x35b72
            hit_row = -1
            for i in range(6):                   # loop @0x35b7c-bac
                if touch_in_box(tx, ty, 0x14, 0x47 + 0x25 * i, 0xDC,
                                0x24) != 0:      # bl 0x22fac @0x35b90
                    hit_row = i
                    break                        # rama hit @0x35b9a
            if hit_row >= 0:
                g["a3e"] = hit_row               # strb r6,[r3] @0x35b9e
                plays.append((0x1B, 0))          # @0x35c64-8
            elif touch_in_box(tx, ty, 0x136, 320 - 0x41, 0x64,
                              0x23) != 0:        # cierre 2 @0x35bc2
                if u8(v) > 0:                    # ldrsb/cmp/bgt @0x35bda-e0
                    g["b808"] = u8(g["a3e"])     # strb @0x35be8
                    g["popup"] = 0               # bl 0x29e14 @0x35bea
                    plays.append((0x1B, 0))      # @0x35bee-b5a
        else:
            hit_cell = -1
            for i in range(16):                  # loop @0x35bf4-c72
                col = i & 3                      # ands @0x35bf6
                row = i // 4                     # asrs #0x1a @0x35c14
                bx = 0x2D * col + 0x24 if col <= 1 else 0x2D * (col - 2) + 0x97
                by = 0x25 * row + 0x67 if i <= 7 else 0x25 * (row - 2) + 0xD9
                if touch_in_box(tx, ty, bx - 5, by - 5, 0x25,
                                0x25) != 0:      # bl 0x22fac @0x35c38
                    hit_cell = i
                    break
            if hit_cell >= 0:
                g["a3e"] = hit_cell              # strb r6,[r3] @0x35c44
                if a39 > 0x7F:                   # ldrb/bhi @0x35c4a-4e
                    ss_plays(g, plays)           # epilogo SIN play
                    return sk_out(g)
                g["eddc"] = 1                    # str @0x35c58
                g["binfo"] = 0                   # bl 0x29b5c @0x35c5a
                g["scroll"] = 0x3E               # bl 0x2cba0 @0x35c60
                plays.append((0x1B, 0))          # @0x35c64-8
            elif touch_in_box(tx, ty, cx, cy, 0x1F, 0x1F) != 0:
                g["pp"] = 4                      # bl 0x22850 @0x35c9c
                mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
                g["a3e"] = 3                     # strb @0x35cb2
                plays.append((0x1B, 0))          # @0x35cac-5a
            elif (g["eddc"] == 1 and s8(g["e9d3"]) != 0
                  and a39 <= 0x7F):              # @0x35cba-d2
                g["biwt2"] = [1, 480 + 0xA, 0x1E]  # bl 0x35924 @0x35cde
    ss_plays(g, plays)
    return sk_out(g)


# ---------------------------------------------------------------- driver
def run(state, init, d, s1):
    args = [BIN, hex(state), str(init)] + [str(v) for v in d] + [s1.hex()]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (state, init, d, r.stderr)
    return r.stdout


def parse(out):
    g = {}
    for line in out.strip().splitlines():
        for tok in line.split():
            k, v = tok.split("=", 1)
            g[k] = [int(x) for x in v.split(",")] if "," in v else int(v)
    return g


def mirror_out(g):
    return {
        "status": g["status"], "pre": g["pre"], "popup": g["popup"],
        "pp": g["pp"], "pm": g["pm"],
        "a3a": g["a3a"], "a3b": g["a3b"], "a3c": g["a3c"], "a3d": g["a3d"],
        "a3e": g["a3e"],
        "e989": g["e989"], "e98a": g["e98a"], "e98b": g["e98b"],
        "e999": g["e999"],
        "e9a0": g["e9a0"], "e9a1": g["e9a1"], "e9a2": g["e9a2"],
        "e9a3": g["e9a3"],
        "e9d0": g["e9d0"], "e9d1": g["e9d1"], "e9d2": g["e9d2"],
        "e9d3": g["e9d3"],
        "ea4a": g["ea4a"], "ea4b": g["ea4b"], "ea4d": g["ea4d"],
        "ea4e": g["ea4e"], "ea4f": g["ea4f"], "ea50": g["ea50"],
        "ea51": g["ea51"], "ea54": g["ea54"],
        "c580": g["c580"], "c582": g["c582"], "c584": g["c584"],
        "c586": g["c586"], "c58a": g["c58a"], "c590": g["c590"],
        "c596": g["c596"], "c59c": g["c59c"],
        "ptr": g["ptr"], "eddc": g["eddc"],
        "box": g["box"], "btn": g["btn"],
        "sel": g["sel"], "binfo": g["binfo"], "scroll": g["scroll"],
        "fdd9": g["fdd9"], "c918": g["c918"], "c941": g["c941"],
        "c938": g["c938"], "c944": g["c944"], "ccad": g["ccad"],
        "ccae": g["ccae"], "d9ef": g["d9ef"], "d9f0": g["d9f0"],
        "ebc4": g["ebc4"], "s2": g["s2"],
        "gift": g["gift"], "pidx": g["pidx"], "phone": g["phone"],
    }


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "ingamemenu_golden.c"),
                         os.path.join(SRC, "ingamemenu.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    # 1) tabla de plantilla extraida del ELF == tabla de referencia
    assert len(TPL) == len(TPL_REF), (len(TPL), len(TPL_REF))
    for i, ((fo, fv), (ro, rv)) in enumerate(zip(TPL, TPL_REF)):
        assert fo == ro, (i, hex(fo), hex(ro))
        if fv[0] == "F":
            assert rv is None, (i, fv, rv)
        else:
            assert rv == fv[1], (i, hex(fo), rv, fv[1])
        checks += 1

    # 2) jumptable: 38 entradas -> 23 targets distintos
    #    (21 cuerpos: 0x2cc1c..0x2d55a + mini 0x2d650 de 0xa/0x1d; default 0x2d658)
    assert len(set(jt.values())) == 23, sorted(set(jt.values()))
    checks += 1

    # 3) S1 que pasa TODA la plantilla
    ok_s1 = bytearray(0xB0)
    for off, val in TPL_REF:
        if val is None:
            continue
        v = val & 0xFFFF
        ok_s1[off] = v & 0xFF
        ok_s1[off + 1] = (v >> 8) & 0xFF
    # check 5 (S[0x08] == S[0x00]): 0x00 = 0x310 -> 0x08 = 0x310
    ok_s1[8] = 0x10
    ok_s1[9] = 0x03

    zeros = bytes(0xB0)
    D0 = [0] * 10

    # 38 estados x init {0,1} con plantilla OK
    for state in range(38):
        for init in (0, 1):
            d = list(D0)
            d[0] = 0x5A
            d[1] = 0x0F0F
            d[2] = 0x1234
            d[3] = 0x5678
            want = st_new(d)
            mirror_change(want, state, init, d, bytes(ok_s1))
            got = parse(run(state, init, d, bytes(ok_s1)))
            exp = mirror_out(want)
            assert got == exp, (state, init, "got", got, "exp", exp)
            checks += 1

    # 38 estados x init con plantilla vacia y hooks "vacios"
    for state in range(38):
        for init in (0, 1):
            d = list(D0)
            d[1] = -1
            d[2] = -1
            d[3] = -1
            want = st_new(d)
            mirror_change(want, state, init, d, zeros)
            got = parse(run(state, init, d, zeros))
            exp = mirror_out(want)
            assert got == exp, (state, init, "got", got, "exp", exp)
            checks += 1

    # 4) fallo de plantilla en checks elegidos (0x21 y 0x22)
    for st in (0x21, 0x22):
        for k in (0, 1, 2, 4, 5, 20, 43, 44, 45, 60, 86, 87):
            s1 = bytearray(ok_s1)
            off, val = TPL_REF[k]
            if val is None:
                s1[8] = 0x00
            elif off == 0x00:
                s1[0] = 0x11
            else:
                s1[off] ^= 0xFF
                s1[off + 1] ^= 0xFF
            d = list(D0)
            d[2] = 0x1234
            d[3] = 0x5678
            want = st_new(d)
            mirror_change(want, st, 1, d, bytes(s1))
            got = parse(run(st, 1, d, bytes(s1)))
            exp = mirror_out(want)
            assert got == exp, (st, k, "got", got, "exp", exp)
            assert exp["pp"] == 1 and exp["pm"] == 0x18, (st, k)
            checks += 1

    # 5) caso 0x15: dispatcher y ramas con exito/fallo temprano
    for c918, d9ef, ccad, c941 in ((3, 5, 0, 0), (3, -1, 0, 0),
                                   (4, 0, 7, 0), (4, 0, -2, 0),
                                   (0, 0, 0, 3), (0, 0, 0, -3),
                                   (-128, 9, 9, 9), (0x7F, -128, 127, 1)):
        d = list(D0)
        d[6], d[7], d[8], d[9] = c918, d9ef, ccad, c941
        want = st_new(d)
        mirror_change(want, 0x15, 1, d, bytes(ok_s1))
        got = parse(run(0x15, 1, d, bytes(ok_s1)))
        exp = mirror_out(want)
        assert got == exp, (c918, d9ef, ccad, c941, got, exp)
        checks += 1

    # 6) estados default (no tocan nada mas alla del swap del prologo)
    for st in (3, 8, 0x0F, 0x11, 0x14, 0x19, 0x1A, 0x1E, 0x20):
        d = list(D0)
        want = st_new(d)
        mirror_change(want, st, 1, d, zeros)
        got = parse(run(st, 1, d, zeros))
        exp = mirror_out(want)
        assert got == exp, (st, got, exp)
        checks += 1

    # 7) estado fuera de rango (> 0x25): solo el swap del prologo
    for st in (0x26, 0x99, 0xFFFF):
        d = list(D0)
        want = st_new(d)
        want["status"] = u8(st)
        got = parse(run(st, 1, d, zeros))
        exp = mirror_out(want)
        assert got == exp, (st, got, exp)
        checks += 1

    # 8) unidad 2: inGameMenuCharInfoKey @0x40738 (ELF 0x30738)
    Z8 = [0, 0, 0, 0, 0, 0, 0, 0]
    KEY = [
        # bkey=0: retorno inmediato @0x30748
        (0, -1, 1, 2, 0, [10, 20, 30, 40, 10, 20, 30, 40], 5, 7),
        # tabs: 4 ramas x wrap y normal (asm + teclas positivas)
        (1, -1, 0, 2, 0, Z8, 5, 7),
        (1, 0x32, 2, 1, 0, Z8, 5, 7),
        (1, -1, 255, 2, 0, Z8, 5, 7),
        (1, -2, 3, 1, 0, Z8, 5, 7),
        (1, 0x38, 1, 0, 0, Z8, 5, 7),
        (1, -3, 1, 0, 0, Z8, 5, 7),
        (1, 0x34, 1, 1, 0, Z8, 5, 7),
        (1, -4, 1, 2, 0, Z8, 5, 7),
        (1, 0x36, 1, 1, 0, Z8, 5, 7),
        # gasto: normal, cap 399->400, sobre cap, u16 wrap, a3e fuera
        (1, -5, 0, 0, 0, [10, 20, 30, 40, 0, 0, 0, 0], 5, 7),
        (1, 0x35, 3, 0, 0, [10, 20, 30, 40, 0, 0, 0, 0], 1, 7),
        (1, -5, 2, 0, 0, [10, 20, 30, 399, 0, 0, 0, 0], 2, 7),
        (1, 0x35, 1, 0, 0, [10, 400, 30, 40, 0, 0, 0, 0], 2, 7),
        (1, -5, 0, 0, 0, [0xFFFF, 20, 30, 40, 0, 0, 0, 0], 2, 7),
        (1, -5, 4, 0, 0, [10, 20, 30, 40, 0, 0, 0, 0], 2, 7),
        (1, -5, 0x83, 0, 0, [10, 20, 30, 40, 0, 0, 0, 0], 2, 7),
        (1, -5, 1, 0, 0, [10, 20, 30, 40, 0, 0, 0, 0], 0, 7),
        (1, 0x35, 1, 0, 0, [10, 20, 30, 40, 0, 0, 0, 0], -3, 7),
        # case E: pares iguales (change 0x1c), distintos (popup), tab 1/2/3
        (1, -0x10, 1, 2, 0, [10, 20, 30, 40, 10, 20, 30, 40], 5, 7),
        (1, 0x30, 1, 2, 0, [10, 20, 30, 40, 11, 20, 30, 40], 5, 7),
        (1, 0x30, 1, 2, 0, [10, 20, 30, 40, 10, 20, 30, 41], 5, 7),
        (1, 0x30, 1, 2, 0, [0x8000, 0x8000, 7, 9, 0x8000, 0x8000, 8, 9],
         5, 7),
        (1, 0x30, 1, 2, 2, [10, 20, 30, 40, 0, 0, 0, 0], 5, 7),
        (1, 0x30, 1, 2, 1, [10, 20, 30, 40, 0, 0, 0, 0], 5, 7),
        (1, 0x30, 1, 2, 3, [10, 20, 30, 40, 0, 0, 0, 0], 5, 7),
        (1, 0x30, 1, 2, 0x83, [10, 20, 30, 40, 0, 0, 0, 0], 5, 7),
        # default: sin efecto (kc no mapeado)
        (1, 1, 1, 2, 0, Z8, 5, 7),
        (1, 0x33, 1, 2, 0, Z8, 5, 7),
        (1, -6, 1, 2, 0, Z8, 5, 7),
        (1, 0x31, 1, 2, 0, Z8, 5, 7),
    ]
    for case in KEY:
        bkey, kc, a3e, e98b, tab, stats, pts, status = case
        got = parse(run_key(bkey, kc, a3e, e98b, tab, stats, pts, status))
        exp = mirror_key(bkey, kc, a3e, e98b, tab, stats, pts, status)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 9) unidad 3: inGameMenuCharInfoTouch @0x40918 (ELF 0x30918)
    #    caja1 = (0, 0xb4, 0x8c, 0x8c); caja2 = (scrwidth-0x29, 0, 0x28, 0x28)
    W = 480
    TOUCH = [
        # estado != 0: sin efecto
        (70, 250, 1, W, 5, 7),
        # caja1: interior, 4 bordes exactos (inclusiva) y fuera por cada lado
        (70, 250, 0, W, 5, 7),
        (0, 0xb4, 0, W, 5, 7),
        (0x8c, 0xb4 + 0x8c, 0, W, 5, 7),
        (0x8c, 180, 0, W, 5, 7),
        (0, 0xb4 + 0x8c, 0, W, 5, 7),
        (-1, 250, 0, W, 5, 7),
        (0x8d, 250, 0, W, 5, 7),
        (70, 0xb3, 0, W, 5, 7),
        (70, 0xb4 + 0x8d, 0, W, 5, 7),
        # caja1 con pts = 0 / negativo: se abre el popup igual? NO: ble -> nada
        (70, 250, 0, W, 0, 7),
        (70, 250, 0, W, -2, 7),
        # caja2: interior, bordes exactos y fuera (scrwidth 480 -> x0 = 0x1b7)
        (W - 0x29 + 0x14, 0x14, 0, W, 5, 7),
        (W - 0x29, 0, 0, W, 5, 7),
        (W - 1, 0x28, 0, W, 5, 7),
        (W - 0x29, 0x28, 0, W, 5, 7),
        (W - 0x2a, 0x14, 0, W, 5, 7),
        (W, 0x14, 0, W, 5, 7),
        (W - 0x29 + 0x14, -1, 0, W, 5, 7),
        (W - 0x29 + 0x14, 0x29, 0, W, 5, 7),
        # fuera de ambas: sin efecto
        (200, 100, 0, W, 5, 7),
        (70, 250, 0, W - 1, 5, 7),
        # caja2 con scrwidth distinta
        (320 - 0x29 + 5, 5, 0, 320, 5, 7),
        (320, 5, 0, 320, 5, 7),
        # estado != 0 dentro de caja1: sin efecto (gate antes de cajas)
        (0, 0xb4, 0x80, W, 5, 7),
    ]
    for case in TOUCH:
        tx, ty, tstate, scrw, pts, status = case
        got = parse(run_touch(tx, ty, tstate, scrw, pts, status))
        exp = mirror_touch(tx, ty, tstate, scrw, pts, status)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 10) unidad 4a: inGameMenuHelpKey @0x36194 (ELF 0x36194)
    HKEY = [
        # bkey=0: retorno inmediato @0x361a2
        (0, -3, 5, 7),
        (0, 0x30, 5, 7),
        # pagina abajo (-3 / 0x34): wrap 0 -> 0x24, normal, 0x24 -> 0x23
        (1, -3, 0, 7),
        (1, 0x34, 5, 7),
        (1, -3, 0x24, 7),
        (1, 0x34, 1, 7),
        # pagina arriba (0x36 / -4): wrap 0x24 -> 0, normal, wrap u8 0xff -> 0
        (1, 0x36, 0x24, 7),
        (1, -4, 0, 7),
        (1, 0x36, 0x23, 7),
        (1, -4, 0xff, 7),
        # cerrar (0x30 / -0x10): change(7,0) + play(0x1c,0); a3d intacto
        (1, 0x30, 5, 9),
        (1, -0x10, 0x24, 7),
        (1, 0x30, 0, 0x25),
        # default: sin efecto
        (1, 1, 5, 7),
        (1, 0x33, 5, 7),
        (1, -5, 5, 7),
        (1, -2, 5, 7),
        (1, 0x35, 5, 7),
    ]
    for case in HKEY:
        bkey, kc, cur, status = case
        got = parse(run_helpkey(bkey, kc, cur, status))
        exp = mirror_helpkey(bkey, kc, cur, status)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 11) unidad 4b: inGameMenuHelpTouch @0x36218 (ELF 0x36218)
    #     caja1 = (480-0x41, 320+0x56, 0x2d, 0x2d);
    #     caja2 = (480+0x14, 320+0x56, 0x2d, 0x2d);
    #     caja3 = (scrwidth-0x1f, 0, 0x1f, 0x1f)
    CX, CY = 480, 320
    HTOUCH = [
        # estado != 0: sin efecto
        (CX - 0x41 + 5, CY + 0x56 + 5, 1, 5, 0, 480),
        # caja1: interior, 4 bordes exactos y fuera por cada lado
        (CX - 0x41 + 5, CY + 0x56 + 5, 0, 5, 0, 480),
        (CX - 0x41, CY + 0x56, 0, 0, 0, 480),
        (CX - 0x41 + 0x2d, CY + 0x56 + 0x2d, 0, 3, 1, 480),
        (CX - 0x41 + 0x2d, CY + 0x56, 0, 5, 0, 480),
        (CX - 0x41, CY + 0x56 + 0x2d, 0, 5, 0, 480),
        (CX - 0x42, CY + 0x56 + 5, 0, 5, 0, 480),
        (CX - 0x41 + 0x2e, CY + 0x56 + 5, 0, 5, 0, 480),
        (CX - 0x41 + 5, CY + 0x55, 0, 5, 0, 480),
        (CX - 0x41 + 5, CY + 0x56 + 0x2e, 0, 5, 0, 480),
        # caja1: cur=0 -> max depende del byte 0x106978 (0 -> 0x23, 1 -> 0x24)
        (CX - 0x41 + 5, CY + 0x56 + 5, 0, 0, 0, 480),
        (CX - 0x41 + 5, CY + 0x56 + 5, 0, 0, 1, 480),
        (CX - 0x41 + 5, CY + 0x56 + 5, 0, 0, 2, 480),
        # caja2: interior, bordes y fuera; wrap en max (mode 0 y 1) y u8
        (CX + 0x14 + 5, CY + 0x56 + 5, 0, 5, 0, 480),
        (CX + 0x14, CY + 0x56, 0, 5, 0, 480),
        (CX + 0x14 + 0x2d, CY + 0x56 + 0x2d, 0, 5, 0, 480),
        (CX + 0x14 + 0x2e, CY + 0x56 + 5, 0, 5, 0, 480),
        (CX + 0x13, CY + 0x56 + 5, 0, 5, 0, 480),
        (CX + 0x14 + 5, CY + 0x55, 0, 5, 0, 480),
        (CX + 0x14 + 5, CY + 0x56 + 0x2e, 0, 5, 0, 480),
        (CX + 0x14 + 5, CY + 0x56 + 5, 0, 0x23, 0, 480),
        (CX + 0x14 + 5, CY + 0x56 + 5, 0, 0x24, 1, 480),
        (CX + 0x14 + 5, CY + 0x56 + 5, 0, 0x24, 0, 480),
        (CX + 0x14 + 5, CY + 0x56 + 5, 0, 0x23, 1, 480),
        (CX + 0x14 + 5, CY + 0x56 + 5, 0, 0xff, 0, 480),
        # caja1 y caja2 solapan? no: cajas disjuntas en x; punto de caja2
        # con cur distinto
        (CX + 0x14, CY + 0x56 + 0x2d, 0, 1, 0, 480),
        # caja3: interior, bordes exactos y fuera (x0 = scrwidth-0x1f, y0=0)
        (480 - 0x1f + 5, 5, 0, 5, 0, 480),
        (480 - 0x1f, 0, 0, 5, 0, 480),
        (480 - 1, 0x1f, 0, 5, 0, 480),
        (480 - 0x1f, 0x1f, 0, 5, 0, 480),
        (480 - 0x20, 5, 0, 5, 0, 480),
        (480, 5, 0, 5, 0, 480),
        (480 - 0x1f + 5, -1, 0, 5, 0, 480),
        (480 - 0x1f + 5, 0x20, 0, 5, 0, 480),
        # caja3 con scrwidth distinta
        (320 - 0x1f + 3, 3, 0, 5, 0, 320),
        (320 - 0x20, 3, 0, 5, 0, 320),
        # fuera de las tres: sin efecto
        (200, 100, 0, 5, 0, 480),
        # estado != 0 dentro de caja3: sin efecto (gate antes de cajas)
        (480 - 0x1f, 0, 0x40, 5, 0, 480),
    ]
    for case in HTOUCH:
        tx, ty, tstate, cur, mode, scrw = case
        got = parse(run_helptouch(tx, ty, tstate, cur, mode, scrw))
        exp = mirror_helptouch(tx, ty, tstate, cur, mode, scrw)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 12) unidad 5a: inGameMenuSelectKey @0x3b5c8 (ELF 0x3b5c8)
    S1BAD = bytearray(ok_s1)
    S1BAD[0] ^= 0xFF
    SELKEY = [
        # bkey=0: retorno inmediato @0x3b5d6
        (0, -5, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        # fila arriba (-1/0x32): wraps u8 (0->6, 1->7, 0xff->5) y normal
        (1, -1, 0, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, 0x32, 1, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, -1, 5, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, -1, 0xFF, 0, 0, 0, 1, 0, 7, 0, 0),
        # fila abajo (-2/0x38): >8 -> -6 (6->3, 8->2), normal, wraps u8
        (1, -2, 6, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, 0x38, 8, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, -2, 5, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, -2, 0xFD, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, -2, 0xFE, 0, 0, 0, 1, 0, 7, 0, 0),
        # col izq/der con bordes (0 -> 8, 8 -> 0) y normales
        (1, -3, 0, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, 0x34, 5, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, -4, 8, 0, 0, 0, 1, 0, 7, 0, 0),
        (1, 0x36, 3, 0, 0, 0, 1, 0, 7, 0, 0),
        # -0x10: setGamePlayStatus(2) sin change
        (1, -0x10, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        # default: sin efecto
        (1, 1, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        (1, 0x33, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        (1, -6, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        (1, 0x37, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        (1, 0x39, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        (1, 0, 5, 0, 0, 1, 1, 0, 7, 0, 0),
        # confirmar: los 9 indices de la tabla case_uqi @0x3b69c
        (1, -5, 0, 4, 0, 1, 1, 0, 7, 3, 7),
        (1, 0x35, 1, 4, 0, 1, 1, 0, 7, 3, 7),
        (1, -5, 2, 4, 0, 1, 1, 0, 7, 3, 7),
        (1, -5, 3, 4, 0, 1, 1, 0, 7, 3, 7),
        (1, 0x35, 5, 4, 0, 1, 1, 0, 7, 3, 7),
        (1, -5, 8, 4, 0, 1, 1, 0, 7, 3, 7),
        # indice 4: *0x10e98a=0x16 + *0x10e9d1=2 + crystal + change(0x16,1)
        (1, -5, 4, 4, 0, 1, 1, 0, 7, 3, 7),
        (1, -5, 4, 4, 0, 1, 0, 0, 7, 3, 7),
        # save (6): can=0 popup rojo; can=1 popup srv + ptype 5 + ede0=0
        (1, -5, 6, 0, 0, 1, 0, 0, 7, 0, 0),
        (1, 0x35, 6, 0, 0, 1, 1, 0, 7, 0, 0),
        # cash (7): 4 vias (cash!=0; cash==0+can; cash==0+!can)
        (1, -5, 7, 0, 0, 1, 1, 1, 7, 0, 0),
        (1, 0x35, 7, 0, 0, 1, 0, 0xFF, 7, 0, 0),
        (1, -5, 7, 0, 0, 1, 1, 0, 7, 0, 0),
        (1, -5, 7, 0, 0, 1, 0, 0, 7, 0, 0),
        (1, -5, 7, 0, 0, 1, 1, 0x80, 7, 0, 0),
        # sel>8: change((s8)*0x10e98a, 1) directo (0x3b78a)
        (1, 0x35, 0x83, 4, 0, 1, 1, 0, 7, 0, 0),
        (1, -5, 0xFF, 7, 0, 1, 1, 0, 7, 0, 0),
    ]
    for case in SELKEY:
        got = parse(run_selkey(*case, ok_s1))
        exp = mirror_selkey(*case, ok_s1)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1
    # sel>8 con *0x10e98a = 0x21/0x22: entra en la plantilla (ok y rota)
    for e98a in (0x21, 0x22):
        for s1x in (ok_s1, bytes(S1BAD)):
            case = (1, -5, 0x83, e98a, 0, 1, 1, 0, 7, 0, 0)
            got = parse(run_selkey(*case, s1x))
            exp = mirror_selkey(*case, s1x)
            assert got == exp, (case, hex(e98a), "got", got, "exp", exp)
            checks += 1

    # 13) unidad 5b: inGameMenuSelectTouch @0x3b7dc (ELF 0x3b7dc)
    #     celdas 3x3: x0 = (480-0x76) + 0x6e*col - 0x23,
    #                 y0 = (320-0x50) + 0x46*row - 0x19, 0x5a x 0x46
    #     cajas de cierre: (0, 297, 0x9b, 0x23) y (452, 297, 0x28, 0x28)
    def cellpt(c, dx=45, dy=35):
        return (362 + 0x6E * (c % 3) - 0x23 + dx,
                240 + 0x46 * (c // 3) - 0x19 + dy)

    def seltouch_case(tx, ty, **kw):
        base = dict(tstate=0, a3e=5, e98a=0, e9d1=0, ede0=1, edf1=0,
                    can=1, cash=0, a16=0, s2=0, w6758=0x1234, status=7,
                    d0=3, d1=9)
        base.update(kw)
        return (tx, ty, base["tstate"], base["a3e"], base["e98a"],
                base["e9d1"], base["ede0"], base["edf1"], base["can"],
                base["cash"], base["a16"], base["s2"], base["w6758"],
                base["status"], base["d0"], base["d1"])

    SELTOUCH = [
        # estado != 0: sin efecto
        seltouch_case(*cellpt(0), tstate=1),
        # 9 celdas (centro) con can=1: rutas default/4/0x16
        *[seltouch_case(*cellpt(c)) for c in range(9)],
        # celda 4 (alquimia) con can=0: mismo camino (crystal + 0x16)
        seltouch_case(*cellpt(4), can=0),
        # celda 6 (rama 0x21): can=0 popup+s2+cdb8/cdb9+change(0x22);
        # can=1 change(0x21)
        seltouch_case(*cellpt(6), can=0),
        seltouch_case(*cellpt(6), can=1),
        # celda 7 (rama 0x12): 4 vias
        seltouch_case(*cellpt(7), a16=2),
        seltouch_case(*cellpt(7), a16=-1, cash=5),
        seltouch_case(*cellpt(7), a16=-1, cash=0, can=1),
        seltouch_case(*cellpt(7), a16=-1, cash=0, can=0),
        seltouch_case(*cellpt(7), a16=-1, cash=0x80, can=0),
        # bordes exactos de la celda 0 (inclusivos) y fuera por lado
        seltouch_case(327, 215),
        seltouch_case(417, 215),
        seltouch_case(327, 285),
        seltouch_case(417, 285),
        seltouch_case(326, 250),
        seltouch_case(418, 250),
        seltouch_case(372, 214),
        seltouch_case(372, 286),
        # cajas de cierre (solo si ninguna celda hace hit)
        seltouch_case(77, 308),
        seltouch_case(0, 297),
        seltouch_case(154, 297),
        seltouch_case(0, 331),
        seltouch_case(154, 331),
        seltouch_case(-1, 308),
        seltouch_case(155, 308),
        seltouch_case(77, 296),
        seltouch_case(77, 332),
        seltouch_case(465, 310),
        seltouch_case(452, 297),
        seltouch_case(479, 297),
        seltouch_case(452, 324),
        seltouch_case(479, 324),
        seltouch_case(451, 310),
        seltouch_case(480, 310),
        seltouch_case(465, 296),
        seltouch_case(465, 325),
        # fuera de todo: sin efecto
        seltouch_case(200, 100),
    ]
    for case in SELTOUCH:
        got = parse(run_seltouch(*case, ok_s1))
        exp = mirror_seltouch(*case, ok_s1)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1
    # celda 6 con plantilla rota: el fallo (pp=1, pm=0x18) pisa el
    # setGamePlayStatus(4) @0x3b9a0
    for can, s1x in ((1, bytes(S1BAD)), (0, bytes(S1BAD))):
        case = seltouch_case(*cellpt(6), can=can)
        got = parse(run_seltouch(*case, s1x))
        exp = mirror_seltouch(*case, s1x)
        assert got == exp, (case, "got", got, "exp", exp)
        assert exp["pm"] == 0x18, (case, exp["pp"], exp["pm"])
        checks += 1

    # 14) unidad 6a: inGameMenuLostMemoryKey @0x3d09c (ELF 0x3d09c)
    LMKEY = [
        # gate bkey=0: sin efecto
        (0, -5, 7, 1),
        (0, -1, 7, 1),
        # arriba (-1/0x32): (s8)cur > 0
        (1, -1, 0, 1),
        (1, 0x32, 1, 1),
        (1, -1, 7, 1),
        (1, -1, 0x7f, 1),
        # abajo (-2/0x38): (s8)cur <= 0x1c
        (1, -2, 0x1c, 1),
        (1, 0x38, 0x1d, 1),
        (1, -2, 0, 1),
        (1, -2, 0x7f, 1),
        # -3/0x34: (s8)cur > 5
        (1, -3, 6, 1),
        (1, 0x34, 5, 1),
        (1, -3, 0x1c, 1),
        (1, -3, 0, 1),
        # -4/0x36: (s8)cur <= 0x17
        (1, -4, 0x17, 1),
        (1, 0x36, 0x18, 1),
        (1, -4, 0, 1),
        (1, -4, 0x7f, 1),
        # cerrar -0x10/0x30
        (1, -0x10, 7, 1),
        (1, 0x30, 7, 1),
        # default: sin efecto
        (1, 1, 7, 1),
        (1, -6, 7, 1),
        (1, 0x37, 7, 1),
        (1, 0x39, 7, 1),
        (1, 0, 7, 1),
        # confirmar: tabla[cur] != 1 -> nada
        (1, -5, 7, 0),
        (1, 0x35, 0, 0),
        # confirmar: tabla[cur] == 1 -> popup con strides 0x29/433
        (1, -5, 0, 1),
        (1, 0x35, 1, 1),
        (1, -5, 5, 1),
        (1, -5, 0x1c, 1),
    ]
    for case in LMKEY:
        got = parse(run_lmkey(*case))
        exp = mirror_lmkey(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 15) unidad 6b: inGameMenuLostMemoryTouch @0x3d1b4 (ELF 0x3d1b4)
    #     cajas: (0x0a, 0x10a, 0x28, 0x28), (0xd7, 0x10a, 0x28, 0x28);
    #     barras (0x14, 0x36+0x25*i, 0xdc, 0x21) i=0..5; cierre
    #     (480-0x28, 0, 0x28, 0x28) con w6424=480.
    LMTOUCH = [
        # estado != 0: sin efecto
        (30, 280, 1, 7, 3, 0, 480),
        # caja 1 (izq): cur-6 con borde (s8)cur > 5
        (30, 280, 0, 6, 3, 0, 480),
        (30, 280, 0, 5, 3, 0, 480),
        (30, 280, 0, 0x1c, 3, 0, 480),
        (10, 266, 0, 9, 3, 0, 480),
        (42, 306, 0, 9, 3, 0, 480),
        (9, 280, 0, 9, 3, 0, 480),
        (43, 280, 0, 9, 3, 0, 480),
        (30, 265, 0, 9, 3, 0, 480),
        (30, 307, 0, 9, 3, 0, 480),
        # caja 2 (der): cur+6 con borde (s8)cur <= 0x17
        (220, 280, 0, 0x17, 3, 0, 480),
        (220, 280, 0, 0x18, 3, 0, 480),
        (215, 266, 0, 3, 3, 0, 480),
        (255, 306, 0, 3, 3, 0, 480),
        (214, 280, 0, 3, 3, 0, 480),
        (256, 280, 0, 3, 3, 0, 480),
        (220, 265, 0, 3, 3, 0, 480),
        (220, 307, 0, 3, 3, 0, 480),
        # solape caja1/barra5 (y 0x10a..0x110): caja 1 manda (orden ASM)
        (30, 0x10c, 0, 9, 3, 0, 480),
        # 6 barras: a3e = i, a3d = i + 6*(cur/6)
        *[(128, 0x36 + 0x25 * i + 0x10, 0, 13, 3, 0, 480)
          for i in range(6)],
        # bordes exactos de la barra 0 y fuera por lado
        (20, 54, 0, 13, 3, 0, 480),
        (240, 54, 0, 13, 3, 0, 480),
        (20, 87, 0, 13, 3, 0, 480),
        (240, 87, 0, 13, 3, 0, 480),
        (19, 70, 0, 13, 3, 0, 480),
        (241, 70, 0, 13, 3, 0, 480),
        (128, 53, 0, 13, 3, 0, 480),
        (128, 88, 0, 13, 3, 0, 480),
        # caja de cierre (x 452..480, y 0..0x28)
        (470, 10, 0, 13, 3, 0, 480),
        (452, 0, 0, 13, 3, 0, 480),
        (480, 40, 0, 13, 3, 0, 480),
        (452, 40, 0, 13, 3, 0, 480),
        (451, 10, 0, 13, 3, 0, 480),
        (481, 10, 0, 13, 3, 0, 480),
        (470, 41, 0, 13, 3, 0, 480),
        (470, 41, 0, 13, 3, 5, 480),
        # fuera de todo: sin efecto
        (300, 200, 0, 13, 3, 0, 480),
    ]
    for case in LMTOUCH:
        got = parse(run_lmtouch(*case))
        exp = mirror_lmtouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 16) unidad 7a: inGameMenuSetSystemKey @0x34648 (ELF 0x34648)
    #     tabla case_uqi @0x346b4 = 02 28 2a 2f -> targets 0x346b8 /
    #     0x34704 / 0x34708 / 0x34712
    SSKEY = [
        # bkey=0: retorno inmediato @0x3465c
        (0, -5, 1, 5, 1),
        (0, 0x30, 0, 5, 1),
        # arriba (-1 / 0x32): wrap sel 0 -> 3, normal; SIN play
        (1, -1, 0, 5, 1),
        (1, 0x32, 2, 5, 1),
        (1, -1, 3, 5, 1),
        (1, -1, -1, 5, 1),
        # abajo (-2 / 0x38): wrap sel 3 -> 0, normal
        (1, -2, 3, 5, 1),
        (1, 0x38, 1, 5, 1),
        # cerrar (-0x10 / 0x30): change(0x1c,0) + a3e=8 + play(0x1c,0)
        (1, -0x10, 2, 5, 1),
        (1, 0x30, 0, 0, 1),
        # confirmar (-5): sel>3 unsigned -> solo play
        (1, -5, 4, 5, 1),
        (1, -5, -1, 5, 1),
        (1, 0x35, 0x7fff, 5, 1),
        # sel 0 (save): canISave != 0 (popup 1898 + ede0=0 + eb0c=1 +
        # play) y == 0 (popup 2002 + DOBLE play); ede0 previo se borra
        (1, -5, 0, 5, 1),
        (1, -5, 0, 5, 0),
        (1, 0x35, 0, 0, 0),
        # sel 1/2: change(9,0) / change(0xa,0) + play
        (1, -5, 1, 5, 1),
        (1, -5, 2, 5, 1),
        # sel 3: popup 1899 + ede0=0 + eb0c=3 + play
        (1, -5, 3, 7, 1),
        (1, 0x35, 3, 0, 1),
        # default: sin efecto
        (1, 0x33, 1, 5, 1),
        (1, -6, 1, 5, 1),
        (1, 0x31, 1, 5, 1),
        (1, 1, 1, 5, 1),
    ]
    for case in SSKEY:
        bkey, kc, sel, ede0, can = case
        got = parse(run_sskey(bkey, kc, sel, ede0, can))
        exp = mirror_sskey(bkey, kc, sel, ede0, can)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 17) unidad 7b: inGameMenuSetSystemTouch @0x3459c (ELF 0x3459c)
    #     4 filas (btn[3], btn[4]+8+btn[8]*i, btn[0], btn[1]); cierre
    #     (480-0x1f, btn[4]+8+3*btn[8], 0x1f, 0x1f); sin play
    def sstouch_case(tx, ty, **kw):
        base = dict(tstate=0, sel=1, ede0=5, edf1=0, tflag=0, tkey=0,
                    b0=0x50, b1=0x28, b3=0x1e, b4=0x64, b8=0x32)
        base.update(kw)
        return (tx, ty, base["tstate"], base["sel"], base["ede0"],
                base["edf1"], base["tflag"], base["tkey"], base["b0"],
                base["b1"], base["b3"], base["b4"], base["b8"])

    # con btn base: filas y = 108/158/208/258, x 30..110;
    # cierre x 449..480, y 258..289 (misma y que la fila 3)
    SSTOUCH = [
        # estado != 0: sin efecto
        sstouch_case(70, 128, tstate=1),
        # 4 filas (centro): sel = fila, pressTouchKeyEvent(-5)
        *[sstouch_case(70, 108 + 0x32 * i + 20) for i in range(4)],
        # bordes exactos de la fila 0 (inclusivos) y fuera por lado
        sstouch_case(30, 108),
        sstouch_case(110, 108),
        sstouch_case(30, 148),
        sstouch_case(110, 148),
        sstouch_case(29, 128),
        sstouch_case(111, 128),
        sstouch_case(70, 107),
        sstouch_case(70, 149),
        # fila 3 en la misma franja y que el cierre: fila gana (orden ASM)
        sstouch_case(70, 278),
        # caja de cierre: pressTouchKeyEvent(-0x10)
        sstouch_case(460, 270),
        sstouch_case(449, 258),
        sstouch_case(479, 288),
        sstouch_case(449, 288),
        sstouch_case(479, 258),
        sstouch_case(448, 270),
        sstouch_case(480, 270),
        sstouch_case(460, 257),
        sstouch_case(460, 289),
        # btn[0] ancho (0x200): las filas cubren la x del cierre -> fila 3
        sstouch_case(460, 278, b0=0x200),
        # stride menor que la altura: filas solapadas -> gana la menor
        sstouch_case(70, 130, b8=0x10),
        # stride negativo: filas hacia arriba (108,76,44,12), cierre y=12
        sstouch_case(70, 90, b8=-0x20),
        sstouch_case(460, 20, b8=-0x20),
        # flag de pressTouchKeyEvent ya puesta: sel cambia, tkey/edf1 no
        sstouch_case(70, 128, tflag=1, tkey=7, edf1=3),
        sstouch_case(460, 270, tflag=1, tkey=-5),
        # fuera de todo: sin efecto
        sstouch_case(200, 400),
        sstouch_case(200, 50),
    ]
    for case in SSTOUCH:
        got = parse(run_sstouch(*case))
        exp = mirror_sstouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 18) unidad 8a: inGameMenuLoadGameKey @0x2b580 (ELF 0x2b580)
    #     dispatch -1/0x32 -2/0x38 -0x10/0x30 -5/0x35; tabla 0x110a22
    LGKEY = [
        # bkey=0: retorno inmediato @0x2b58e
        (0, -5, 1, 5, -1, 0, 0),
        (0, 0x30, 1, 5, 0, 0, 0),
        # arriba (-1 / 0x32): (cur==0)?2:cur-1, SIN play
        (1, -1, 0, 5, 0, 0, 0),
        (1, 0x32, 1, 5, 0, 0, 0),
        (1, -1, 2, 5, 0, 0, 0),
        (1, -1, 3, 5, 0, 0, 0),
        (1, -1, 0xff, 5, 0, 0, 0),
        # abajo (-2 / 0x38): (cur==2)?0:cur+1 (u8)
        (1, -2, 2, 5, 0, 0, 0),
        (1, 0x38, 1, 5, 0, 0, 0),
        (1, -2, 0, 5, 0, 0, 0),
        (1, -2, 0xff, 5, 0, 0, 0),
        # cerrar (-0x10 / 0x30): pm=7 + edf1=1 + play(0x1c,0)
        (1, -0x10, 1, 5, 0, 0, 0),
        (1, 0x30, 2, 0, 0, 0, 0),
        # confirmar (-5): slot 0 vacio -> popup NODATA + ede0=0 + play
        (1, -5, 0, 5, -1, 0, 0),
        (1, 0x35, 0, 5, -1, 3, 0),
        # confirmar: slot 0 con datos -> setLoadType(2) + play
        (1, -5, 0, 5, 0, 0, 0),
        (1, -5, 0, 5, 7, -1, -1),
        # slot 1 / slot 2: popup o load segun su flag
        (1, -5, 1, 5, 0, -1, 0),
        (1, -5, 2, 5, 0, 0, -1),
        (1, -5, 1, 5, 0, 4, 0),
        (1, -5, 2, 5, 0, 0, 9),
        # confirmar fuera de los slots inyectados: tabla leida = 0 -> load
        (1, -5, 3, 5, 0, 0, 0),
        (1, -5, 0x7f, 5, -1, -1, -1),
        (1, -5, 0x80, 5, 0, 0, 0),
        (1, -5, 0xff, 5, -1, 0, 0),
        # default: sin efecto
        (1, 0x33, 1, 5, 0, 0, 0),
        (1, -6, 1, 5, 0, 0, 0),
        (1, 0x31, 1, 5, 0, 0, 0),
        (1, 0x39, 1, 5, 0, 0, 0),
        (1, 1, 1, 5, 0, 0, 0),
    ]
    for case in LGKEY:
        got = parse(run_lgkey(*case))
        exp = mirror_lgkey(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 19) unidad 8b: inGameMenuLoadGameTouch @0x2b39c (ELF 0x2b39c)
    #     3 filas (480-0xa0, 320-0x71 + 0x54*i, 0x140, 0x50); cierre
    #     (480-0x1f, 0, 0x1f, 0x1f); fila con slot -1: popup y SIN play
    def lgtouch_case(tx, ty, **kw):
        base = dict(tstate=0, cur=1, ede0=5, f0=0, f1=0, f2=0)
        base.update(kw)
        return (tx, ty, base["tstate"], base["cur"], base["ede0"],
                base["f0"], base["f1"], base["f2"])

    # filas: y 207..287 / 261..341 / 315..395 (x 320..640, solapadas)
    LGTOUCH = [
        # estado != 0: sin efecto
        lgtouch_case(400, 250, tstate=1),
        # 3 filas: slot valido -> setLoadType(2) + play(0x1b,0)
        lgtouch_case(400, 250),
        lgtouch_case(400, 300),
        lgtouch_case(400, 390),
        # slot vacio: popup "KEY_STR_1894" + ede0=0, SIN play
        lgtouch_case(400, 250, f0=-1),
        lgtouch_case(400, 300, f1=-1),
        lgtouch_case(400, 390, f2=-1),
        # solape fila 0 / fila 1 (y 261..287): fila 0 manda (orden ASM)
        lgtouch_case(400, 270),
        # bordes exactos de la fila 0 (inclusivos) y fuera por lado
        lgtouch_case(320, 207),
        lgtouch_case(640, 207),
        lgtouch_case(320, 287),
        lgtouch_case(640, 287),
        lgtouch_case(319, 207),
        lgtouch_case(641, 207),
        lgtouch_case(400, 206),
        # y=288 cae en la fila 1 (261..341): loop sigue tras el miss
        lgtouch_case(400, 288),
        # fila 3 no existe: y=396 fuera de todo (no es cierre: y>0x1f)
        lgtouch_case(400, 396),
        # caja de cierre (x 461..492, y 0..31): pm=7 + edf1=1 + play
        lgtouch_case(470, 10),
        lgtouch_case(461, 0),
        lgtouch_case(492, 31),
        lgtouch_case(461, 31),
        lgtouch_case(492, 0),
        lgtouch_case(460, 10),
        lgtouch_case(493, 10),
        lgtouch_case(470, 32),
        lgtouch_case(470, -5),
        # cierre con cursor previo distinto: edf1 se fuerza a 1
        lgtouch_case(470, 10, cur=2),
        # fila con edf1 previo: edf1 = i (no el cur)
        lgtouch_case(400, 300, cur=2),
        # fuera de todo: sin efecto
        lgtouch_case(100, 100),
        lgtouch_case(700, 250),
        lgtouch_case(400, 450),
    ]
    for case in LGTOUCH:
        got = parse(run_lgtouch(*case))
        exp = mirror_lgtouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 20) unidad 9a: inGameMenuSkillTreeKey @0x351fc (ELF 0x351fc)
    #     dispatcher eddc (1 -> hook buttonInfoWindowKey; !=0 y !=2 ->
    #     return); dos arboles (tab 0: 5 filas; tab B: grid 4x4) con
    #     bordes (s8); tabla 0x11bc09 inyectada llena del valor v
    STKEY = [
        # bkey=0: retorno inmediato @0x35226
        (0, -5, 0, 1, 0, 0, 5),
        (0, -1, 1, 3, 0, 0, 1),
        # dispatcher eddc: 1 -> hook + return (sin tocar nada)
        (1, -5, 0, 1, 1, 0, 5),
        (1, -1, 1, 3, 1, 0x80, 0xff),
        # dispatcher eddc: !=0 y !=2 -> return
        (1, -5, 0, 1, 3, 0, 5),
        (1, -1, 1, 3, 0xff, 0, 5),
        # dispatcher eddc: 2 -> sigue (gate bkey)
        (0, -5, 0, 1, 2, 0, 5),
        (1, -5, 0, 1, 2, 0, 5),
        # tab 0, arriba (-1 / 0x32): (s8)cur > 0 -> cur-1, SIN play
        (1, -1, 0, 0, 0, 0, 5),
        (1, 0x32, 0, 3, 0, 0, 5),
        (1, -1, 0, 5, 0, 0, 5),
        (1, -1, 0, 0xff, 0, 0, 5),
        (1, -1, 0, 0x80, 0, 0, 5),
        # tab 0, abajo (-2 / 0x38): (s8)cur <= 4 -> cur+1
        (1, -2, 0, 4, 0, 0, 5),
        (1, 0x38, 0, 5, 0, 0, 5),
        (1, -2, 0, 0x7f, 0, 0, 5),
        # tab 0, cerrar (-0x10 / 0x30): cola comun change(0x1c,0)+a3e=3+play
        (1, -0x10, 0, 2, 0, 0, 5),
        (1, 0x30, 0, 0, 0, 0, 5),
        # tab 0, confirmar: v<0 -> popup ST_A + play
        (1, -5, 0, 1, 0, 0, 0xff),
        (1, 0x35, 0, 4, 0, 0, 0x80),
        # v==0 -> popup ST_B + play
        (1, -5, 0, 1, 0, 0, 0),
        (1, 0x35, 0, 2, 0, 0, 0),
        # v>0 -> a3e=3 + popup 0x16 + play (sin gate a39 aqui)
        (1, -5, 0, 2, 0, 0, 7),
        (1, -5, 0, 2, 0, 0x80, 1),
        # tab 0, 0x33: e9d3=1 + a3e=tab(0), SIN play
        (1, 0x33, 0, 4, 0, 0, 5),
        # tab 0, kc del arbol B: sin efecto (0x34/-4/0x36 no existen aqui)
        (1, 0x34, 0, 2, 0, 0, 5),
        (1, -4, 0, 2, 0, 0, 5),
        (1, 0x36, 0, 2, 0, 0, 5),
        # tab 0, default: sin efecto
        (1, -6, 0, 1, 0, 0, 5),
        (1, 1, 0, 1, 0, 0, 5),
        # arbol B, arriba: (s8)cur > 3 -> cur-4
        (1, -1, 1, 4, 0, 0, 5),
        (1, -1, 1, 3, 0, 0, 5),
        (1, 0x32, 2, 0xff, 0, 0, 5),
        # arbol B, abajo: (s8)cur <= 0xb -> cur+4
        (1, -2, 1, 0xb, 0, 0, 5),
        (1, -2, 1, 0xc, 0, 0, 5),
        (1, 0x38, 2, 0x7f, 0, 0, 5),
        # arbol B, izq (0x34): cmod4(s8)cur) > 0 -> cur-1
        (1, 0x34, 1, 5, 0, 0, 5),
        (1, 0x34, 1, 4, 0, 0, 5),
        (1, 0x34, 1, 7, 0, 0, 5),
        (1, 0x34, 1, 0x80, 0, 0, 5),
        (1, 0x34, 1, 0x81, 0, 0, 5),
        # arbol B, der (-4 / 0x36): cmod4(s8)cur) != 3 -> cur+1
        (1, 0x36, 1, 4, 0, 0, 5),
        (1, -4, 1, 7, 0, 0, 5),
        (1, -4, 1, 0x82, 0, 0, 5),
        (1, 0x36, 1, 0xff, 0, 0, 5),
        # arbol B, confirmar: gate a39 > 0x7f -> SIN play
        (1, -5, 1, 2, 0, 0x80, 5),
        (1, 0x35, 1, 2, 0, 0xff, 5),
        (1, -5, 1, 2, 0, 0x7f, 5),
        (1, -5, 1, 2, 0, 0, 5),
        # arbol B, 0x33: nt=(u8)(tab+1); (s8)nt > 2 -> 0; a3e=0
        (1, 0x33, 1, 4, 0, 0, 5),
        (1, 0x33, 2, 4, 0, 0, 5),
        (1, 0x33, 0xff, 4, 0, 0, 5),
        (1, 0x33, 0x80, 4, 0, 0, 5),
        # arbol B, cerrar
        (1, -0x10, 1, 2, 0, 0, 5),
        (1, 0x30, 2, 2, 0, 0, 5),
    ]
    for case in STKEY:
        got = parse(run_stkey(*case))
        exp = mirror_stkey(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # 21) unidad 9b: inGameMenuSkillTreeTouch @0x35ab0 (ELF 0x35ab0)
    #     cierre 1 (456, 164, 0x1f, 0x1f); tabs (24+70*i, 25, 60, 30);
    #     filas tab 0 (20, 71+37*i, 220, 36); cierre 2 (310, 279, 100, 35);
    #     grid 16 celdas (bx-5, by-5, 37, 37); rama biwt2 (480+0xa, 0x1e)
    def sttouch_case(tx, ty, **kw):
        base = dict(tstate=0, tab=0, cur=2, eddc=0, a39=0, v=5)
        base.update(kw)
        return (tx, ty, base["tstate"], base["tab"], base["cur"],
                base["eddc"], base["a39"], base["v"])

    STTOUCH = [
        # estado != 0: sin efecto
        sttouch_case(470, 180, tstate=1),
        # cierre 1 (tab cualquiera): pp=4 + change(0x1c,0) + a3e=3 + play
        sttouch_case(470, 180),
        sttouch_case(456, 164),
        sttouch_case(491, 195),
        sttouch_case(470, 180, tab=1),
        # bordes fuera del cierre 1
        sttouch_case(455, 164),
        sttouch_case(492, 180),
        sttouch_case(470, 163),
        sttouch_case(470, 196),
        # 3 tabs: e9d3=i + a3e=0 + eddc=1 + binfo/scroll + play
        sttouch_case(60, 45),
        sttouch_case(130, 45),
        sttouch_case(200, 45),
        # solape tab0/tab1 (x 94..95): tab0 manda (orden ASM)
        sttouch_case(94, 45),
        # bordes exactos de los tabs
        sttouch_case(24, 25),
        sttouch_case(95, 66),
        sttouch_case(23, 25),
        sttouch_case(60, 24),
        # tab 0, 6 filas: a3e=i + play
        sttouch_case(100, 100),
        sttouch_case(100, 130),
        sttouch_case(100, 160),
        sttouch_case(100, 200),
        sttouch_case(100, 250),
        sttouch_case(100, 300),
        sttouch_case(100, 350),
        # solape fila 0 / fila 1 (y 125..156): fila 0 manda
        sttouch_case(100, 140),
        # tab 0, cierre 2 (v>0): b808=a3e(previo) + popup 0 + play
        sttouch_case(350, 300, cur=2, v=5),
        sttouch_case(310, 279, cur=7, v=1),
        sttouch_case(433, 333, cur=0, v=0x7f),
        # cierre 2 con v<=0: SIN play, SIN popup
        sttouch_case(350, 300, cur=2, v=0),
        sttouch_case(350, 300, cur=2, v=0xff),
        sttouch_case(350, 300, cur=2, v=0x80),
        # tab 0, fuera de filas y cierre 2: sin efecto
        sttouch_case(300, 100),
        sttouch_case(100, 400),
        # arbol B, grid: a3e=i + (gate a39) eddc=1 + binfo/scroll + play
        sttouch_case(49, 116, tab=1),
        sttouch_case(120, 160, tab=1),
        sttouch_case(160, 220, tab=2),
        sttouch_case(210, 270, tab=1),
        # borde exacto de la celda 0 (x 31..134 / y 98..134)
        sttouch_case(31, 98, tab=1),
        sttouch_case(32, 99, tab=1),
        sttouch_case(30, 99, tab=1),
        # grid con gate a39 > 0x7f: a3e=i y SIN play
        sttouch_case(49, 116, tab=1, a39=0x80),
        sttouch_case(120, 160, tab=1, a39=0xff),
        # arbol B, cierre 1 (2a vez): pp=4 + change + a3e=3 + play
        sttouch_case(470, 180, tab=1),
        sttouch_case(470, 180, tab=2),
        # arbol B, rama buttonInfoWindowTouch2: eddc==1, tab!=0, a39<=0x7f
        sttouch_case(300, 180, tab=1, eddc=1),
        sttouch_case(300, 180, tab=2, eddc=1, a39=0x7f),
        # rama biwt2 negada: eddc=0 / tab==0 (no entra aqui) / a39>0x7f
        sttouch_case(300, 180, tab=1, eddc=0),
        sttouch_case(300, 180, tab=1, eddc=1, a39=0x80),
        sttouch_case(300, 180, tab=0, eddc=1),
        # tab 0 con eddc=1: no hay biwt2 (tab==0 corta antes)
        sttouch_case(300, 100, tab=0, eddc=1),
    ]
    for case in STTOUCH:
        got = parse(run_sttouch(*case))
        exp = mirror_sttouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # unidad 10: inGameMenuItemInvenKey @0x3543c + Touch @0x35d14 (ELF).
    # Tabla s16 inyectada LLENA del byte v (cada ldrsh lee (v<<8)|v,
    # negativo si v >= 0x80); count unico para los tres max-size; gate
    # 0x10ea3b; cursor 0x10ea51; sy = 0x10eaf8 (0x29e04, SOLO confirm del
    # key), scroll = 0x10eaf0 (0x2cba0, colas del touch).
    def cmodN(x, n):
        r = abs(x) % n
        return -r if x < 0 else r

    def cdivN(x, n):
        q = abs(x) // n
        return -q if x < 0 else q

    def ii_new(d, w, cur, gate, cnt, pad=0):
        g = ss_new(0, 0)
        g["a3a"] = u8(d)                     # 0x10ea3a inventorySelectidx
        g["eddc"] = w                        # 0x10eddc simpleInfoStatus
        g["ea51"] = u8(cur)                  # 0x10ea51 selectItemIdx
        g["a3b"] = u8(gate)                  # 0x10ea3b inventoryStatus
        g["a39"] = 0                         # 0x10ea39 (no tocada aqui)
        g["b808"] = 0
        g["biwk"] = 0
        g["biwt2"] = [0, 0, 0]
        g["sy"] = 0                          # 0x10eaf8 scroll_start_y
        g["sort"] = [0, 0]                   # hook 0x65b78 (count, param)
        g["pad"] = pad                       # hook 0x6c090
        return g

    def ii_out(g):
        exp = ss_out(g)
        exp.update({"a39": g["a39"], "b808": g["b808"],
                    "biwk": g["biwk"], "biwt2": g["biwt2"],
                    "sy": g["sy"], "sort": g["sort"], "pad": g["pad"]})
        return exp

    def run_ikey(d, w, bkey, kc, cur, gate, cnt, v):
        args = [BIN, "ikey", str(d), str(w), str(bkey), str(kc),
                str(cur), str(gate), str(cnt), str(v)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (d, w, bkey, kc, r.stderr)
        return r.stdout

    II_BASE = {0: 0x123B4A, 1: 0x122E08, 2: 0x120646}

    def mirror_ikey(d, w, bkey, kc, cur, gate, cnt, v):
        """Espejo 1:1 de inGameMenuItemInvenKey @ELF 0x3543c. rows =
        (u8)((s8)count/4) trunc @0x35476-86; dispatcher 0x10eddc @0x354ac;
        gate bKey 0x1066f8 @0x354c8; colas: confirm -> setDrawItemInfo
        StartY 0x29e04 (0x10eaf8) @0x3562c, SIN play en ninguna ruta."""
        g = ii_new(d, w, cur, gate, cnt)
        val = i16((u8(v) << 8) | u8(v))      # ldrsh de la tabla llena
        plays = []
        if d in (0, 1, 2):                   # @0x3544c-56
            rows = u8(cdivN(s8(cnt), 4))     # @0x35476-86
        else:
            rows = 0                         # movs r2,#0 @0x354a8
        if g["eddc"] == 1:                   # cmp/beq @0x354b0-b6
            g["biwk"] = 1                    # bl 0x350f4 @0x354c2
            return ii_out(g)
        if g["eddc"] != 0 and g["eddc"] != 2:    # @0x354b8-c0
            return ii_out(g)
        if bkey == 0:                        # ldrb/beq @0x354cc-d2
            return ii_out(g)
        g["eddc"] = 0                        # @0x354d6-8
        if kc == -1:                         # arriba @0x3553c
            if s8(gate) != 1:                # ldrb/lsls/asrs @0x3553e-4a
                return ii_out(g)
            if s8(g["ea51"]) > 3:            # @0x35552-5a
                g["ea51"] = u8(g["ea51"] - 4)    # @0x35556/5a4
            g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x355e2-f2
        elif kc in (-2, 0x38):               # abajo @0x3555e
            if s8(gate) != 1:                # @0x35560-6c
                return ii_out(g)
            if s8(g["ea51"]) < s8(rows) * 4 - 4:     # @0x35570-82
                g["ea51"] = u8(g["ea51"] + 4)    # @0x3557e/5d6
            g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x355e2-f2
        elif kc in (-3, 0x34):               # izq @0x35586
            if s8(gate) != 1:                # @0x35588-94
                return ii_out(g)
            if s8(g["ea51"]) > 0:            # @0x3559c-a0
                g["ea51"] = u8(g["ea51"] - 1)    # @0x355a2/5a4
            g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x355e2-f2
        elif kc in (-4, 0x36):               # der @0x355b0
            if s8(gate) != 1:                # @0x355b2-be
                return ii_out(g)
            if s8(g["ea51"]) < s8(rows) * 4 - 1:     # @0x355c2-d2
                g["ea51"] = u8(g["ea51"] + 1)    # @0x355d4/5d6
            g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x355e2-f2
        elif kc in (-5, 0x35):               # confirmar @0x355f4
            if s8(gate) != 1:                # ldrsb/cmp @0x355fa-fe
                return ii_out(g)
            g["ea4e"] = u8(g["ea51"])        # strb @0x3560c (GOT 0x796e8)
            g["ea50"] = u8(g["ea51"])        # strb @0x35612 (GOT 0x796ec)
            if d not in (0, 1, 2):           # r5 = 0 @0x354aa
                return ii_out(g)
            if val < 0:                      # cmp/blt @0x3561c-20
                return ii_out(g)
            g["eddc"] = 1                    # str @0x35622
            g["binfo"] = 0                   # bl 0x29b5c @0x35626
            g["sy"] = 0x3E                   # bl 0x29e04 @0x3562c
            g["ptr"] = II_BASE[d] + 0x6A * s8(g["ea51"])    # @0x35632-3c
        elif kc in (-0x10, 0x30):            # cerrar @0x35640
            if gate != 1:                    # ldrb/cmp @0x35642-8 (crudo)
                return ii_out(g)
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))    # @0x3564e
            plays.append((0x1C, 0))          # bl 0x58a20 @0x35656
        elif kc == 0x2A:                     # @0x3568a
            if s8(g["ea51"]) > 0xF:          # @0x35690-6
                g["ea51"] = u8(g["ea51"] - 0x10)     # @0x35698/5a
        elif kc == 0x23:                     # @0x3569e
            c = cnt if d in (0, 1, 2) else 0     # movs r3,#0 @0x356a6
            limit = s8(c) - 0x10             # @0x356bc-c2
            if s8(g["ea51"]) >= limit:       # @0x356c6-ca
                return ii_out(g)
            g["ea51"] = u8(g["ea51"] + 0x10)     # @0x356ce/5d0
        elif kc == 0x31:                     # @0x35684
            g["sort"] = [g["sort"][0] + 1, 0]    # bl 0x65b78 (r0 = 0)
        elif kc == 0x33:                     # ciclo @0x3565c
            if d == 1:
                g["a3a"] = 2               # @0x3566c-6e
            elif d == 2:
                g["a3a"] = 0               # @0x35672
            elif d == 0:
                g["a3a"] = 1               # @0x35664-6e
            g["ea51"] = 0                   # @0x35678-7a
            g["a3e"] = 0                    # @0x3567c-80
        ss_plays(g, plays)
        return ii_out(g)

    # 22) unidad 10: inGameMenuItemInvenKey @0x3543c
    def ikey_case(**kw):
        base = dict(d=0, w=0, bkey=1, kc=-1, cur=2, gate=1, cnt=0x20, v=5)
        base.update(kw)
        return (base["d"], base["w"], base["bkey"], base["kc"],
                base["cur"], base["gate"], base["cnt"], base["v"])

    IKEY = [
        # dispatcher w==1 -> biwk (antes del gate bKey)
        ikey_case(w=1),
        ikey_case(w=1, bkey=0),
        ikey_case(w=1, kc=0x33, d=2),
        # w fuera de {0,1,2}: sin efecto
        ikey_case(w=3),
        ikey_case(w=0xff),
        # gate bKey == 0
        ikey_case(w=2, bkey=0),
        ikey_case(w=0, bkey=0),
        # w==2 pasa el dispatcher; eddc pasa a 0
        ikey_case(w=2),
        # arriba (-1): gate (s8)!=1 corta; (s8)cur>3 -> cur-4; a3e=%16
        ikey_case(gate=0),
        ikey_case(gate=0x81),
        ikey_case(cur=5),
        ikey_case(cur=4),
        ikey_case(cur=0x10),
        ikey_case(cur=0xff),
        ikey_case(cur=0x84),
        ikey_case(cur=0x83),
        # abajo (-2 / 0x38): lim = (s8)rows*4-4
        ikey_case(kc=-2, cur=0x18),
        ikey_case(kc=-2, cur=0x1c),
        ikey_case(kc=0x38, cur=0xff),
        ikey_case(kc=-2, cur=7, cnt=0x0C),
        ikey_case(kc=-2, cur=8, cnt=0x0C),
        ikey_case(kc=-2, cur=0x80, cnt=0x81),
        ikey_case(kc=-2, cur=0x7f, cnt=0x81),
        # izq (-3 / 0x34): (s8)cur>0 -> cur-1
        ikey_case(kc=-3, cur=5),
        ikey_case(kc=-3, cur=0),
        ikey_case(kc=0x34, cur=0xff),
        # der (-4 / 0x36): lim = (s8)rows*4-1
        ikey_case(kc=-4, cur=0x1e),
        ikey_case(kc=-4, cur=0x1f),
        ikey_case(kc=0x36, cur=7, cnt=0x0C),
        ikey_case(kc=-4, cur=0xff),
        # confirmar (-5 / 0x35): ea4e/ea50 ANTES del check; sy=0x3e
        ikey_case(kc=-5, gate=0),
        ikey_case(kc=-5, gate=0xff),
        ikey_case(kc=-5),
        ikey_case(kc=0x35, d=1),
        ikey_case(kc=0x35, d=2),
        ikey_case(kc=-5, d=0, cur=0xff),
        ikey_case(kc=-5, d=0, cur=0x7f),
        ikey_case(kc=-5, v=0x80),
        ikey_case(kc=-5, v=0xff),
        ikey_case(kc=-5, d=3),
        # cerrar (-0x10 / 0x30): gate byte crudo == 1 -> change+play(0x1c)
        ikey_case(kc=-0x10, gate=0),
        ikey_case(kc=-0x10, gate=2),
        ikey_case(kc=-0x10),
        ikey_case(kc=0x30, d=1),
        # 0x2a page-up del key: (s8)cur > 0xf -> cur-0x10 (sin gate)
        ikey_case(kc=0x2a, cur=0x20),
        ikey_case(kc=0x2a, cur=0x10),
        ikey_case(kc=0x2a, cur=0x0f),
        ikey_case(kc=0x2a, cur=0xff),
        ikey_case(kc=0x2a, cur=0x90),
        # 0x23 page-down del key: d>2 -> count=0; lim = (s8)count-0x10
        ikey_case(kc=0x23, cur=0),
        ikey_case(kc=0x23, cur=0x10),
        ikey_case(kc=0x23, cur=0xf),
        ikey_case(kc=0x23, d=1, cnt=0x30, cur=0x20),
        ikey_case(kc=0x23, d=2, cnt=0x30, cur=0x10),
        ikey_case(kc=0x23, d=3, cur=0),
        ikey_case(kc=0x23, d=3, cur=0x80),
        ikey_case(kc=0x23, d=3, cur=0xff),
        # 0x31 sort
        ikey_case(kc=0x31),
        # 0x33 ciclo de tab
        ikey_case(kc=0x33, d=0),
        ikey_case(kc=0x33, d=1),
        ikey_case(kc=0x33, d=2),
        ikey_case(kc=0x33, d=3),
        ikey_case(kc=0x33, d=0xff),
        # kc no mapeado
        ikey_case(kc=7),
    ]
    for case in IKEY:
        got = parse(run_ikey(*case))
        exp = mirror_ikey(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    def run_itouch(tx, ty, tstate, d, w, cur, gate, cnt, v, pad):
        args = [BIN, "itouch", str(tx), str(ty), str(tstate), str(d),
                str(w), str(cur), str(gate), str(cnt), str(v), str(pad)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (tx, ty, tstate, d, r.stderr)
        return r.stdout

    def mirror_itouch(tx, ty, tstate, d, w, cur, gate, cnt, v, pad):
        """Espejo 1:1 de inGameMenuItemInvenTouch @ELF 0x35d14. Pantalla
        fija: scrwidth = 480, screen_b = scrheight = 320. Tabs (0x72+
        0x2d*i, 0x1b, 0x28, 0x28) @0x35d68; sort (0xa, 0x1b, 0x28, 0x28)
        @0x35dea; grid (0x32*(i&3)+0x21, 0x28*(i>>2)+0x65, 0x23, 0x23)
        @0x35e1e; paginas (0xb/0xd1, (pad ? 320+0x78 : 0x11a)-0x14, 0x28,
        0x28) @0x35ea8/0x35f20 SIN gate; cierre (480-0x24, 320-320/2+4,
        0x1f, 0x1f) @0x35f96; miss -> buttonInfoWindowTouch2(480+0xa,
        0x1e) @0x35fde."""
        g = ii_new(d, w, cur, gate, cnt, pad)
        val = i16((u8(v) << 8) | u8(v))
        plays = []
        if tstate != 0:                      # readyTouchPress @0x35d4a
            return ii_out(g)
        for i in range(3):                   # tabs @0x35d54-dca
            if touch_in_box(tx, ty, 0x72 + 0x2D * i, 0x1B, 0x28,
                            0x28) != 0:
                g["a3a"] = i                 # strb @0x35d7e/88/8e
                g["ea51"] = 0                # @0x35d96-9c
                g["a3e"] = 0                 # @0x35da0
                if val < 0:                  # arr[0] ldrsh @0x35da4-8
                    return ii_out(g)
                g["eddc"] = 1                # cola comun @0x35dac-dcc
                g["binfo"] = 0               # bl 0x29b5c @0x35db4
                g["scroll"] = 0x3E           # bl 0x2cba0 @0x35dba
                g["ptr"] = II_BASE[i] + 0x6A * 0     # @0x35dca-dcc
                return ii_out(g)
        if touch_in_box(tx, ty, 0xA, 0x1B, 0x28, 0x28) != 0:
            g["sort"] = [g["sort"][0] + 1, 0]    # bl 0x65b78 @0x35df6
            return ii_out(g)
        for i in range(0x10):                # grid @0x35dfe-e82
            gx = 0x32 * (i & 3) + 0x21       # @0x35e02-14
            gy = 0x28 * (i >> 2) + 0x65      # @0x35e08-1a
            if touch_in_box(tx, ty, gx, gy, 0x23, 0x23) != 0:
                g["a3e"] = i                 # @0x35e2a-30
                nw = u8(i + cdivN(s8(g["ea51"]), 16) * 16)   # @0x35e3a-4a
                g["ea51"] = nw               # strb @0x35e4c
                g["ea4e"] = nw               # strb @0x35e50
                g["ea50"] = nw               # strb @0x35e56
                if gate != 1:                # byte crudo @0x35e5a-66
                    return ii_out(g)
                if d not in (0, 1, 2):       # r7 = 0 @0x35d36
                    return ii_out(g)
                if val < 0:                  # @0x35e72-4
                    return ii_out(g)
                g["eddc"] = 1                # cola @0x35ede-f8
                g["binfo"] = 0               # bl 0x29b5c @0x35ee2
                g["scroll"] = 0x3E           # bl 0x2cba0 @0x35ee8
                g["ptr"] = II_BASE[d] + 0x6A * s8(nw)    # @0x35ef2-f8
                return ii_out(g)
        bx = ((320 + 0x78) if pad != 0 else 0x11A) - 0x14    # @0x35e84-aa
        if touch_in_box(tx, ty, 0xB, bx, 0x28, 0x28) != 0:
            if s8(g["ea51"]) <= 0xF:         # @0x35eb6-be
                return ii_out(g)
            nc = u8(g["ea51"] - 0x10)        # @0x35ec0-c6
            g["ea51"] = nc
            if d not in (0, 1, 2):           # arr NULL tras el move
                return ii_out(g)
            if val < 0:                      # @0x35ed2-4
                return ii_out(g)
            g["eddc"] = 1                    # cola @0x35ed8-f8
            g["binfo"] = 0
            g["scroll"] = 0x3E
            g["ptr"] = II_BASE[d] + 0x6A * s8(nc)
            return ii_out(g)
        if touch_in_box(tx, ty, 0xD1, bx, 0x28, 0x28) != 0:
            c = cnt if d in (0, 1, 2) else 0     # @0x35f30-42
            limit = s8(c) - 0x10             # @0x35f4e-54
            if s8(g["ea51"]) >= limit:       # @0x35f58-e
                return ii_out(g)
            nc = u8(g["ea51"] + 0x10)        # @0x35f60-6
            g["ea51"] = nc
            if d not in (0, 1, 2):           # arr NULL tras el move
                return ii_out(g)
            if val < 0:                      # @0x35ed2-4 via 0x35f70
                return ii_out(g)
            g["eddc"] = 1                    # cola @0x35ed8-f8
            g["binfo"] = 0
            g["scroll"] = 0x3E
            g["ptr"] = II_BASE[d] + 0x6A * s8(nc)
            return ii_out(g)
        if touch_in_box(tx, ty, 480 - 0x24, 320 - 320 // 2 + 4, 0x1F,
                        0x1F) != 0:          # cierre @0x35f74-b4
            g["pp"] = 4                      # bl 0x22850 @0x35fa0
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))    # @0x35fa8
            plays.append((0x1B, 0))          # bl 0x58a20 @0x35fb0
            ss_plays(g, plays)
            return ii_out(g)
        if g["eddc"] != 1:                   # @0x35fb6-be
            return ii_out(g)
        if d not in (0, 1, 2):               # arr NULL @0x35fc2
            return ii_out(g)
        if val < 0:                          # @0x35fd0-2
            return ii_out(g)
        g["biwt2"] = [1, 480 + 0xA, 0x1E]    # bl 0x35924 @0x35fde
        return ii_out(g)

    # 23) unidad 10: inGameMenuItemInvenTouch @0x35d14
    def itouch_case(tx, ty, **kw):
        base = dict(tstate=0, d=0, w=0, cur=2, gate=1, cnt=0x20, v=5,
                    pad=0)
        base.update(kw)
        return (tx, ty, base["tstate"], base["d"], base["w"],
                base["cur"], base["gate"], base["cnt"], base["v"],
                base["pad"])

    ITOUCH = [
        # estado != 0: sin efecto
        itouch_case(134, 47, tstate=1),
        # 3 tabs: a3a=i + ea51=0 + a3e=0 + (v>=0) cola
        itouch_case(134, 47),
        itouch_case(170, 47, d=1),
        itouch_case(215, 47, d=2),
        # bordes exactos de los tabs (x 114..154 / 159..199 / 204..244)
        itouch_case(114, 27),
        itouch_case(154, 67),
        itouch_case(113, 27),
        itouch_case(155, 68),
        itouch_case(245, 47),
        # tab con arr[0] < 0: escrituras SI, cola NO
        itouch_case(134, 47, v=0x80),
        itouch_case(170, 47, v=0xff),
        # sort box (x 10..50, y 27..67)
        itouch_case(30, 47),
        itouch_case(10, 27),
        itouch_case(50, 67),
        itouch_case(51, 67),
        # grid 16 celdas: a3e=i + nw + (gate crudo) cola
        itouch_case(50, 118),
        itouch_case(100, 160, cur=0x11),
        itouch_case(200, 240),
        itouch_case(33, 101),
        itouch_case(218, 256),
        # grid con gate != 1: escrituras SI, cola NO
        itouch_case(50, 118, gate=0),
        itouch_case(100, 160, gate=0xff),
        # grid con v < 0: escrituras SI, cola NO
        itouch_case(50, 118, v=0x80),
        # grid con d invalido: arr NULL tras el gate
        itouch_case(50, 118, d=3),
        # nw negativo (cur 0x80 -> (s8)/16 = -8)
        itouch_case(50, 118, cur=0x80),
        # pagina arriba sin gate: (s8)cur > 0xf -> cur-0x10
        itouch_case(30, 280, cur=0x20),
        itouch_case(30, 280, cur=0x10),
        itouch_case(30, 280, cur=0x0f),
        itouch_case(30, 280, cur=0xff),
        itouch_case(30, 280, cur=0x20, v=0x80),
        itouch_case(30, 280, cur=0x20, gate=0),
        itouch_case(30, 280, cur=0x20, d=1),
        # pagina arriba con pad (bx = 320+0x78-0x14 = 420)
        itouch_case(30, 440, pad=1, cur=0x20),
        itouch_case(30, 440, pad=0, cur=0x20, w=1),
        # pagina abajo: lim = (s8)count-0x10; d>2 -> count=0
        itouch_case(230, 280, cur=0),
        itouch_case(230, 280, cur=0x10),
        itouch_case(230, 280, d=1, cnt=0x30, cur=0x20),
        itouch_case(230, 280, d=2, cnt=0x30, cur=0x1f),
        itouch_case(230, 280, d=3, cur=0),
        itouch_case(230, 280, d=3, cur=0x80),
        itouch_case(230, 280, cur=0, v=0x80),
        itouch_case(230, 280, pad=1, cur=0),
        # cierre (x 456..487, y 164..195): pp=4 + change + play(0x1b)
        itouch_case(456, 164, w=1),
        itouch_case(487, 195, w=1),
        itouch_case(488, 195, w=1),
        itouch_case(456, 196, w=1),
        itouch_case(455, 164, w=1),
        # rama biwt2: eddc==1 y v >= 0
        itouch_case(300, 100, w=1),
        itouch_case(300, 100, w=1, v=0x80),
        itouch_case(300, 100, w=0),
        itouch_case(300, 100, w=2),
        itouch_case(300, 100, w=1, d=3),
        # tab con eddc=1 previo: el tab manda antes de biwt2
        itouch_case(134, 47, w=1),
    ]
    for case in ITOUCH:
        got = parse(run_itouch(*case))
        exp = mirror_itouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # unidad 11: inGameMenuEquipItemKey @0x3571c + Touch @0x36034 (ELF).
    # Tabla s16 0x11e872 inyectada LLENA del byte v (cada ldrsh lee
    # (v<<8)|v, negativo si v >= 0x80); cursor 0x10ea3e, store 0x10ea58,
    # dispatcher 0x10eddc, ciclo 0x10e98b; SIN gate 0x10ea3b. sy =
    # 0x10eaf8 (0x29e04, confirm del key), scroll = 0x10eaf0 (0x2cba0,
    # cola del touch); play(0x1b,0) en TODAS las rutas de hit/cierre.
    EQ_BASE = 0x11E872

    def eq_new(w, cur, e98b=0):
        g = ii_new(0, w, 0, 0, 0, 0)
        g["e98b"] = u8(e98b)                 # 0x10e98b (ciclo 0x23)
        g["a3e"] = u8(cur)                   # 0x10ea3e cursor
        g["gil"] = [0, -1]                   # hook 0x643b4 (count, arg)
        return g

    def eq_out(g):
        exp = ii_out(g)
        exp.update({"gil": g["gil"]})
        return exp

    EQKEY_UP_TBL = [4, 4, 4, 6, 8, 8, 10, 6]      # @0x357ba
    EQKEY_DOWN_TBL = [6, 10, 8, 8, 6, 4, 4, 4]    # @0x357e6
    EQTOUCH_TBL = [-32, 0, 32, -32, 0, 32, 1, 5]  # @0x777e8 (s8)

    def run_eqkey(bkey, kc, cur, w, v, e98b):
        args = [BIN, "eqkey", str(bkey), str(kc), str(cur), str(w),
                str(v), str(e98b)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (bkey, kc, cur, w, r.stderr)
        return r.stdout

    def mirror_eqkey(bkey, kc, cur, w, v, e98b):
        """Espejo 1:1 de inGameMenuEquipItemKey @ELF 0x3571c. Dispatcher
        0x10eddc @0x35726 SIN gate 0x10ea3b; gate bKey 0x1066f8
        @0x3573c-46; UP/DOWN via tablas case_uqi @0x357ba/@0x357e6 (store
        comun @0x35900); LEFT/RIGHT con mascaras 0xe0/0x18 y rotaciones
        ciclicas 0->2/1->0/2->1 y 0->1/1->2/2->0 + swap 3<->4 (binario:
        idioma subs/sbcs @0x35832-3a y @0x3587a-80); confirm v<0 ->
        getItemList + popup 0xb + play(0x1b,0), v>=0 -> eddc=1 + binfo +
        sy 0x29e04 + ptr + play; cierre change(0x1c,0)+play(0x1c,0);
        0x23 ciclo e98b 0->1->2->0."""
        g = eq_new(w, cur, e98b)
        val = i16((u8(v) << 8) | u8(v))
        plays = []
        if g["eddc"] == 1:                   # cmp/beq @0x35726-2a
            g["biwk"] = 1                    # bl 0x350f4 @0x35736
            return eq_out(g)
        if g["eddc"] not in (0, 2):          # cmp/beq/b @0x3572c-34
            return eq_out(g)
        if bkey == 0:                        # ldrb/cmp/bne @0x35740-6
            return eq_out(g)
        g["eddc"] = 0                        # movs r1,#0 + str @0x3574a-c
        if kc == 0x23:                       # @0x358f0
            if g["e98b"] == 2:               # ldrb/cmp/bne @0x358f4-fe
                g["e98b"] = 0                # strb r1 (=0) @0x358fa
            else:
                g["e98b"] = u8(g["e98b"] + 1)    # adds + strb
                # @0x358fe-900
            return eq_out(g)
        if kc in (-1, 0x32):                 # UP @0x357a6
            c = g["a3e"]
            if c > 7:                        # lsls/asrs/cmp/bls
                                             # @0x357ac-b4
                return eq_out(g)
            off = EQKEY_UP_TBL[c]            # bl 0x6e990 + tbl @0x357ba
            if off == 4:
                c += 5                       # adds r2,#5 @0x357c2
            elif off == 6:
                c -= 3                       # subs r2,#3 @0x357c6
            elif off == 8:
                c -= 2                       # subs r2,#2 @0x357ca
            else:
                c = 1                        # movs r2,#1 @0x357ce
            g["a3e"] = u8(c)                 # strb @0x35900
        elif kc in (-2, 0x38):               # DOWN @0x357d2
            c = g["a3e"]
            if c > 7:                        # @0x357d8-e0
                return eq_out(g)
            off = EQKEY_DOWN_TBL[c]          # bl 0x6e990 + tbl @0x357e6
            if off == 4:
                c -= 5                       # subs r2,#5 @0x357ee
            elif off == 6:
                c += 3                       # adds r2,#3 @0x357f2
            elif off == 8:
                c += 2                       # adds r2,#2 @0x357f6
            else:
                c = 6                        # movs r2,#6 @0x357fa
            g["a3e"] = u8(c)                 # strb @0x35900
        elif kc in (-3, 0x34):               # LEFT @0x357fe
            c = g["a3e"]
            if c > 7:                        # cmp/bls @0x35806-a
                return eq_out(g)
            if (1 << c) & 0xE0:              # tst 0xe0 @0x35816
                c = 7 if c == 5 else u8(c - 1)   # @0x35840-4a
            elif (1 << c) & 0x18:            # tst 0x18 @0x3581c
                c = 4 - (c - 3)              # idioma @0x35832-3a
            else:
                c = 2 if c == 0 else u8(c - 1)   # @0x35820-30
            g["a3e"] = u8(c)                 # strb @0x3584c/@0x3583c
        elif kc in (-4, 0x36):               # RIGHT @0x35850
            c = g["a3e"]
            if c > 7:                        # cmp/bhi @0x35858-5c
                return eq_out(g)
            if (1 << c) & 0xE0:              # tst 0xe0 @0x35866
                c = 5 if c == 7 else u8(c + 1)   # @0x35886-90
            elif (1 << c) & 0x18:            # ands 0x18 @0x3586c
                c = 4 - (c - 3)              # idioma @0x3587a-80
            else:
                c = 0 if c == 2 else u8(c + 1)   # @0x35870-90
            g["a3e"] = u8(c)                 # strb @0x35892/@0x35882
        elif kc in (-5, 0x35):               # confirmar @0x35896
            if val < 0:                      # cmp/bge @0x358ac-b0
                g["gil"] = [g["gil"][0] + 1, s8(g["a3e"])]
                                             # bl 0x643b4 @0x358b0
                g["popup"] = 0xB             # bl 0x29e14 @0x358b6
                plays.append((0x1B, 0))      # @0x358da-ea
                ss_plays(g, plays)
                return eq_out(g)
            g["eddc"] = 1                    # movs r3,#1 + str @0x358bc-be
            g["binfo"] = 0                   # bl 0x29b5c @0x358c2
            g["sy"] = 0x3E                   # bl 0x29e04 @0x358c8
            g["ptr"] = EQ_BASE + 0x6A * s8(g["a3e"])    # @0x358ce-d8
            plays.append((0x1B, 0))          # @0x358da-ea
            ss_plays(g, plays)
        elif kc in (-0x10, 0x30):            # cerrar @0x358de
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))    # @0x358e2
            plays.append((0x1C, 0))          # bl 0x58a20 @0x358ea
            ss_plays(g, plays)
        return eq_out(g)

    # 24) unidad 11: inGameMenuEquipItemKey @0x3571c
    def eqkey_case(**kw):
        base = dict(bkey=1, kc=-1, cur=2, w=0, v=5, e98b=0)
        base.update(kw)
        return (base["bkey"], base["kc"], base["cur"], base["w"],
                base["v"], base["e98b"])

    EQKEY = [
        # dispatcher w==1 -> biwk (antes del gate bKey)
        eqkey_case(w=1),
        eqkey_case(w=1, bkey=0),
        # w fuera de {0,1,2}: sin efecto
        eqkey_case(w=3),
        eqkey_case(w=0xff),
        # gate bKey == 0
        eqkey_case(w=2, bkey=0),
        # w==2 pasa el dispatcher; eddc pasa a 0
        eqkey_case(w=2),
        # UP: tabla @0x357ba; cur 0..7 -> [5,6,7,0,2,3,1,4]
        eqkey_case(cur=0),
        eqkey_case(cur=1),
        eqkey_case(cur=2),
        eqkey_case(cur=3),
        eqkey_case(cur=4),
        eqkey_case(cur=5),
        eqkey_case(cur=6),
        eqkey_case(cur=7),
        eqkey_case(cur=8),
        eqkey_case(cur=0xff),
        eqkey_case(kc=0x32, cur=7),
        # DOWN: tabla @0x357e6; cur 0..7 -> [3,6,4,5,7,0,1,2]
        eqkey_case(kc=-2, cur=0),
        eqkey_case(kc=-2, cur=1),
        eqkey_case(kc=-2, cur=2),
        eqkey_case(kc=-2, cur=3),
        eqkey_case(kc=-2, cur=4),
        eqkey_case(kc=-2, cur=5),
        eqkey_case(kc=-2, cur=6),
        eqkey_case(kc=-2, cur=7),
        eqkey_case(kc=0x38, cur=8),
        # LEFT: 0->2, 1->0, 2->1; swap 3<->4; 5->7, 6->5, 7->6
        eqkey_case(kc=-3, cur=0),
        eqkey_case(kc=-3, cur=1),
        eqkey_case(kc=-3, cur=2),
        eqkey_case(kc=-3, cur=3),
        eqkey_case(kc=-3, cur=4),
        eqkey_case(kc=-3, cur=5),
        eqkey_case(kc=-3, cur=6),
        eqkey_case(kc=-3, cur=7),
        eqkey_case(kc=0x34, cur=8),
        # RIGHT: 0->1, 1->2, 2->0; swap 3<->4; 5->6, 6->7, 7->5
        eqkey_case(kc=-4, cur=0),
        eqkey_case(kc=-4, cur=1),
        eqkey_case(kc=-4, cur=2),
        eqkey_case(kc=-4, cur=3),
        eqkey_case(kc=-4, cur=4),
        eqkey_case(kc=-4, cur=5),
        eqkey_case(kc=-4, cur=6),
        eqkey_case(kc=-4, cur=7),
        eqkey_case(kc=0x36, cur=8),
        # confirmar: v<0 -> getItemList + popup 0xb + play; v>=0 -> cola
        eqkey_case(kc=-5),
        eqkey_case(kc=-5, v=0x80),
        eqkey_case(kc=-5, v=0xff),
        eqkey_case(kc=0x35, cur=7, v=0x80),
        eqkey_case(kc=-5, cur=0x80),
        # cerrar: change(0x1c,0) + play(0x1c,0)
        eqkey_case(kc=-0x10),
        eqkey_case(kc=0x30),
        # 0x23 ciclo e98b 0->1->2->0
        eqkey_case(kc=0x23, e98b=0),
        eqkey_case(kc=0x23, e98b=1),
        eqkey_case(kc=0x23, e98b=2),
        eqkey_case(kc=0x23, e98b=3),
        eqkey_case(kc=0x23, e98b=0xff),
        # kc no mapeado (0x2a no existe en esta unidad)
        eqkey_case(kc=7),
        eqkey_case(kc=0x2a),
    ]
    for case in EQKEY:
        got = parse(run_eqkey(*case))
        exp = mirror_eqkey(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    def run_eqtouch(tx, ty, tstate, cur, w, v):
        args = [BIN, "eqtouch", str(tx), str(ty), str(tstate),
                str(cur), str(w), str(v)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (tx, ty, tstate, cur, r.stderr)
        return r.stdout

    def mirror_eqtouch(tx, ty, tstate, cur, w, v):
        """Espejo 1:1 de inGameMenuEquipItemTouch @ELF 0x36034. Loop
        i = 0..8 salta i==4 @0x36052-4; cajas (0x29*(i%3) + 0x43 +
        tbl(i) - 5, 0x2c*(i/3) + 0x3c, 0x22, 0x28) con tbl @0x777e8 (s8,
        solo i=3 -> -32 e i=5 -> +32); idx = (i <= 4) ? i : i-1
        @0x3608a-2; hit: cursor+ptr ANTES del check, v<0 -> getItemList +
        popup 0xb, v>=0 -> eddc=1 + binfo + scroll 0x2cba0 + ptr, SIEMPRE
        play(0x1b,0); cierre (480-0x28, 0, 0x28, 0x28) -> pp=4 + change +
        play; miss -> eddc==1 y v>=0 -> biwt2(480+0xa, 0x1e) SIN play."""
        g = eq_new(w, cur)
        val = i16((u8(v) << 8) | u8(v))
        plays = []
        if tstate != 0:                      # readyTouchPress @0x36042
            return eq_out(g)
        for i in range(9):                   # @0x3604e-0x3610c
            if i == 4:                       # hueco central @0x36052-4
                continue
            tbl = EQTOUCH_TBL[i] if 0 <= i - 3 <= 2 else 0
                                             # (u32)(i-3) <= 2 @0x36058-66
            bx = 0x29 * (i % 3) + 0x43 + tbl # @0x36072-7c
            by = 0x2C * (i // 3) + 0x3C      # @0x36086-98
            idx = i if i <= 4 else i - 1     # @0x3608a-92
            if touch_in_box(tx, ty, bx - 5, by, 0x22, 0x28) != 0:
                g["a3e"] = u8(idx)           # strb @0x360ba-c0
                g["ptr"] = EQ_BASE + 0x6A * s8(idx)     # @0x360ca-d2
                if val < 0:                  # cmp/bge @0x360d6-da
                    g["gil"] = [g["gil"][0] + 1, s8(idx)]
                                             # bl 0x643b4 @0x360da
                    g["popup"] = 0xB         # bl 0x29e14 @0x360e0
                    plays.append((0x1B, 0))  # @0x36136-3a
                    ss_plays(g, plays)
                    return eq_out(g)
                g["eddc"] = 1                # movs r2,#1 @0x360e8-ee
                g["binfo"] = 0               # bl 0x29b5c @0x360f0
                g["scroll"] = 0x3E           # bl 0x2cba0 @0x360f6
                g["ptr"] = EQ_BASE + 0x6A * s8(g["a3e"])
                                             # @0x360fa-04
                plays.append((0x1B, 0))      # @0x36136-3a
                ss_plays(g, plays)
                return eq_out(g)
        if touch_in_box(tx, ty, 480 - 0x28, 0, 0x28, 0x28) != 0:
                                             # cierre @0x3610e-20
            g["pp"] = 4                      # bl 0x22850 @0x3612a
            mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
                                             # bl 0x2cbb0 @0x36132
            plays.append((0x1B, 0))          # @0x36136-3a
            ss_plays(g, plays)
            return eq_out(g)
        if g["eddc"] != 1:                   # cmp/bne @0x36140-8
            return eq_out(g)
        if val < 0:                          # cmp/blt @0x3615e-60
            return eq_out(g)
        g["biwt2"] = [1, 480 + 0xA, 0x1E]    # bl 0x35924 @0x3616c
        return eq_out(g)

    # 25) unidad 11: inGameMenuEquipItemTouch @0x36034
    def eqtouch_case(tx, ty, **kw):
        base = dict(tstate=0, cur=2, w=0, v=5)
        base.update(kw)
        return (tx, ty, base["tstate"], base["cur"], base["w"],
                base["v"])

    EQTOUCH = [
        # estado != 0: sin efecto
        eqtouch_case(70, 70, tstate=1),
        # grid 3x3 con hueco central: cajas (62,60) (103,60) (144,60)
        # (30,104) [i=3] (176,104) [i=5] (62,148) (103,148) (144,148)
        eqtouch_case(70, 70),
        eqtouch_case(110, 70),
        eqtouch_case(150, 70),
        eqtouch_case(40, 110),
        eqtouch_case(180, 110),
        eqtouch_case(70, 150),
        eqtouch_case(110, 150),
        eqtouch_case(150, 150),
        # bordes exactos de la caja i=0 (x 62..96, y 60..100)
        eqtouch_case(62, 60),
        eqtouch_case(96, 100),
        eqtouch_case(61, 60),
        eqtouch_case(97, 60),
        eqtouch_case(96, 101),
        # caja i=3 (x 30..64, y 104..144): idx 3
        eqtouch_case(30, 104),
        eqtouch_case(64, 144),
        # caja i=5 (x 176..210, y 104..144): idx 4
        eqtouch_case(176, 104),
        eqtouch_case(210, 144),
        # hueco central i=4 (x ~103..137, y 104..144): sin efecto
        eqtouch_case(120, 120),
        # hit con v < 0: cursor+ptr SI, getItemList + popup + play
        eqtouch_case(70, 70, v=0x80),
        eqtouch_case(40, 110, v=0xff),
        # hit con eddc previo: la caja manda antes de biwt2
        eqtouch_case(70, 70, w=1),
        # cierre (x 452..492, y 0..40): pp=4 + change + play(0x1b)
        eqtouch_case(452, 0, w=1),
        eqtouch_case(492, 40, w=1),
        eqtouch_case(493, 40, w=1),
        eqtouch_case(452, 41, w=1),
        eqtouch_case(451, 0, w=1),
        # rama biwt2: eddc==1 y v >= 0 (SIN play)
        eqtouch_case(300, 200, w=1),
        eqtouch_case(300, 200, w=1, v=0x80),
        eqtouch_case(300, 200, w=0),
        eqtouch_case(300, 200, w=2),
    ]
    for case in EQTOUCH:
        got = parse(run_eqtouch(*case))
        exp = mirror_eqtouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # unidad 12: inGameMenuStashKey @0x3c3a4 + Touch @0x3c808 (ELF).
    # Doble tabla s16 (g_sq_tab llena del byte v); doble cursor 0x10ea51
    # (tab1 inventario, cola 0x10ea3e %16) / 0x10ea4d (tab2 stash, cola
    # 0x10ea3d %16); count unico g_ii_cnt (tres max-size + 0x11ebc2);
    # g_dd08e = modo stash (0 = tab1, 1 = tab2); sy = 0x10eaf8 (0x29e04,
    # confirm del key), scroll = 0x10eaf0 (0x2cba0, colas del touch);
    # hook setGameStatusGamePlaying @0x4a8c4 con contador (sgp); SIN
    # play en key; play(0x1b,0) SOLO en el cierre del touch (+ pp=2,
    # edf1=2).
    SQ_BASE = {0: 0x123B4A, 1: 0x122E08, 2: 0x120646}

    def sq_new(d, w, cur51, cur4d, gate, cnt, dd08e=0, pad=0):
        g = ii_new(d, w, cur51, gate, cnt, pad)
        g["ea4d"] = u8(cur4d)                # 0x10ea4d cursor tab2
        g["a3d"] = 0                         # 0x10ea3d cola tab2 (init 0)
        g["dd08e"] = u8(dd08e)               # 0xdd08e modo stash
        g["sgp"] = 0                         # hook 0x4a8c4 (count)
        return g

    def sq_out(g):
        exp = ii_out(g)
        exp.update({"dd08e": g["dd08e"], "sgp": g["sgp"]})
        return exp

    def run_sqkey(bkey, kc, d, cur51, cur4d, gate, w, cnt, v, dd08e):
        args = [BIN, "sqkey", str(bkey), str(kc), str(d), str(cur51),
                str(cur4d), str(gate), str(w), str(cnt), str(v),
                str(dd08e)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (d, w, bkey, kc, r.stderr)
        return r.stdout

    def mirror_sqkey(bkey, kc, d, cur51, cur4d, gate, w, cnt, v, dd08e):
        """Espejo 1:1 de inGameMenuStashKey @ELF 0x3c3a4. rows =
        (u8)((s8)count/4) trunc @0x3c3ae-12; dispatcher 0x10eddc
        @0x3c418-26; gate bKey 0x1066f8 @0x3c432-8; doble cursor
        gateado: a3b==1 -> 0x10ea51 + cola 0x10ea3e %16 (ldrsb), a3b==2
        -> 0x10ea4d + cola 0x10ea3d %16; DOWN tab2 limit = (s8)*0x11ebc2
        - 4 @0x3c51e, RIGHT tab2 limit = ((s8)cnt/4)*4 - 1 (trunc)
        @0x3c5ca-d2; confirm tab1 eddc=1 @0x3c634 ANTES de ptr
        @0x3c636, tab2 ptr @0x3c654-8 ANTES de eddc=1 @0x3c65a, sy =
        0x29e04 (0x10eaf8) en ambos; CLOSE resetea a3e/ea51/ea4d (NO
        a3d) + sgp 0x4a8c4 @0x3c6d2 + pp=2 @0x3c6d8 + play(0x1c,0);
        0x31 ciclo de tab GATEADO por g_dd08e @0x3c6ea-f0 (d>2 NO
        escribe a3a pero SI resetea a3e/ea51 @0x3c70e-778); 0x33 sort(1)
        @0x3c718; 0x39 toggle rsbs/adcs @0x3c726-36 (dd08e = NOT viejo,
        gate = (new==0)?2:1, 4 ceros incluida a3d); 0x2a (s8)cur>0xf ->
        -0x10 @0x3c76e-78; 0x23 limit = (s8)count-0x10 @0x3c7a8 (tab2
        usa (s8)*0x11ebc2-0x10 @0x3c7ce). SIN play en ninguna ruta."""
        g = sq_new(d, w, cur51, cur4d, gate, cnt, dd08e)
        val = i16((u8(v) << 8) | u8(v))      # ldrsh de la tabla llena
        g["ebc4"] = val                      # *0x11ebc4 = tabla llena
        plays = []
        if d in (0, 1, 2):
            rows = u8(cdivN(s8(cnt), 4))     # @0x3c3de-ee
        else:
            rows = 0                         # movs r1,#0 @0x3c410
        if g["eddc"] == 1:                   # cmp/beq @0x3c418-1c
            g["biwk"] = 1                    # bl 0x350f4 @0x3c428
            return sq_out(g)
        if g["eddc"] != 0 and g["eddc"] != 2:    # @0x3c41e-26
            return sq_out(g)
        if bkey == 0:                        # ldrb/cmp/bne @0x3c432-8
            return sq_out(g)
        g["eddc"] = 0                        # movs/str @0x3c43c-3e
        if kc in (-1, 0x32):                 # UP @0x3c468-a2
            if gate == 1:                    # ldrb/cmp/beq @0x3c4a8-b0
                if s8(g["ea51"]) > 3:        # @0x3c4c0-c8
                    g["ea51"] = u8(g["ea51"] - 4)    # @0x3c4c4/54e
                g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x3c550-80
            elif gate == 2:                  # cmp r2,#2 beq @0x3c4b2-8
                if s8(g["ea4d"]) > 3:        # @0x3c4d2-da
                    g["ea4d"] = u8(g["ea4d"] - 4)    # @0x3c562
                g["a3d"] = u8(cmodN(s8(g["ea4d"]), 16))  # @0x3c564-80
            return sq_out(g)
        if kc in (-2, 0x38):                 # DOWN @0x3c46c-f2
            if gate == 1:                    # @0x3c4e2-ea
                limit = s8(rows) * 4 - 4     # @0x3c4f6-fc
                if s8(g["ea51"]) < limit:    # @0x3c506-8
                    g["ea51"] = u8(g["ea51"] + 4)    # @0x3c504/5ae
                g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x3c5b0-fc
            elif gate == 2:                  # @0x3c4ec-f2
                cnt2 = s8(cnt)               # (s8)*0x11ebc2 @0x3c514-1a
                if s8(g["ea4d"]) < cnt2 - 4:     # @0x3c524-6
                    g["ea4d"] = u8(g["ea4d"] + 4)    # @0x3c5e0
                g["a3d"] = u8(cmodN(s8(g["ea4d"]), 16))  # @0x3c5e2-fc
            return sq_out(g)
        if kc in (-3, 0x34):                 # LEFT @0x3c44c-e
            if gate == 1:                    # @0x3c52e-36
                if s8(g["ea51"]) > 0:        # @0x3c546-4a
                    g["ea51"] = u8(g["ea51"] - 1)    # @0x3c54c/54e
                g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x3c550-80
            elif gate == 2:                  # @0x3c538-3e
                if s8(g["ea4d"]) > 0:        # @0x3c55a-e
                    g["ea4d"] = u8(g["ea4d"] - 1)    # @0x3c562
                g["a3d"] = u8(cmodN(s8(g["ea4d"]), 16))  # @0x3c564-80
            return sq_out(g)
        if kc in (-4, 0x36):                 # RIGHT @0x3c45a-e
            if gate == 1:                    # @0x3c586-8e
                limit = s8(rows) * 4 - 1     # @0x3c59a-a0
                if s8(g["ea51"]) < limit:    # @0x3c5a8-aa
                    g["ea51"] = u8(g["ea51"] + 1)    # @0x3c5ac/5ae
                g["a3e"] = u8(cmodN(s8(g["ea51"]), 16))  # @0x3c5b0-fc
            elif gate == 2:                  # @0x3c590-6
                cnt2 = s8(cnt)               # @0x3c5c2-c8
                limit = cdivN(cnt2, 4) * 4 - 1   # @0x3c5ca-d6
                if s8(g["ea4d"]) < limit:    # @0x3c5da-c
                    g["ea4d"] = u8(g["ea4d"] + 1)    # @0x3c5de/e0
                g["a3d"] = u8(cmodN(s8(g["ea4d"]), 16))  # @0x3c5e2-fc
            return sq_out(g)
        if kc in (-5, 0x35):                 # CONFIRM @0x3c454-8
            if gate == 1:                    # @0x3c604-c
                if d not in (0, 1, 2):       # arr = NULL @0x3c412
                    return sq_out(g)
                cur = s8(g["ea51"])          # @0x3c61c-20
                if val < 0:                  # cmp/bge @0x3c62a-c
                    return sq_out(g)
                g["eddc"] = 1                # str r2,[r7] @0x3c634
                g["ptr"] = SQ_BASE[d] + 0x6A * cur   # @0x3c636
                g["binfo"] = 0               # bl 0x29b5c @0x3c660
                g["sy"] = 0x3E               # bl 0x29e04 @0x3c666
                return sq_out(g)
            if gate == 2:                    # cmp r2,#2 beq @0x3c60e-14
                cur = s8(g["ea4d"])          # ldrsb @0x3c642
                if val < 0:                  # cmp/bge @0x3c64c-e
                    return sq_out(g)
                g["ptr"] = 0x11EBC4 + 0x6A * cur     # @0x3c654-8
                g["eddc"] = 1                # movs/str @0x3c65a-c
                g["binfo"] = 0               # cola 0x3c65e-6a
                g["sy"] = 0x3E               # @0x3c664-6
                return sq_out(g)
            return sq_out(g)
        if kc in (-0x10, 0x30):              # CLOSE @0x3c444-8
            g["a3e"] = 0                     # @0x3c6c4
            g["ea51"] = 0                    # @0x3c6ca
            g["ea4d"] = 0                    # @0x3c6d0 (NO resetea a3d)
            g["sgp"] = 1                     # bl 0x4a8c4 @0x3c6d2
            g["pp"] = 2                      # bl 0x22850 @0x3c6d8
            plays.append((0x1C, 0))          # bl 0x58a20 @0x3c6e0
            ss_plays(g, plays)
            return sq_out(g)
        if kc == 0x31:                       # @0x3c484-8c ciclo de tab
            if g["dd08e"] == 0:              # ldrb/cmp/bne @0x3c6ea-f0
                return sq_out(g)
            if d == 1:
                g["a3a"] = 2                 # @0x3c702-8
            elif d == 2:
                g["a3a"] = 0                 # @0x3c706
            elif d == 0:
                g["a3a"] = 1                 # @0x3c6fa-708
            g["a3e"] = 0                     # @0x3c70e-10
            g["ea51"] = 0                    # @0x3c778
            return sq_out(g)
        if kc == 0x33:                       # @0x3c482-8c
            g["sort"] = [g["sort"][0] + 1, 1]    # movs r0,#1 + bl 0x65b78
            return sq_out(g)
        if kc == 0x39:                       # @0x3c49c-a2 toggle
            new = 1 if g["dd08e"] == 0 else 0    # rsbs/adcs @0x3c726-8
            g["dd08e"] = new                 # strb @0x3c72a
            g["a3b"] = 2 if new == 0 else 1  # rsbs/adcs/Adds @0x3c72c-36
            g["ea51"] = 0                    # @0x3c73c
            g["ea4d"] = 0                    # @0x3c742
            g["a3e"] = 0                     # @0x3c748
            g["a3d"] = 0                     # @0x3c74e
            return sq_out(g)
        if kc == 0x2A:                       # @0x3c476-c
            if gate == 1:                    # cmp r1,#1 bne @0x3c75c-62
                cur = g["ea51"]
            elif gate == 2:                  # cmp r2,#2 bne @0x3c764-6
                cur = g["ea4d"]
            else:
                return sq_out(g)
            if s8(cur) > 0xF:                # @0x3c76e-4
                cur = cur - 0x10             # subs r2,#0x10 @0x3c776
            if gate == 1:
                g["ea51"] = u8(cur)          # strb @0x3c778
            else:
                g["ea4d"] = u8(cur)
            return sq_out(g)
        if kc == 0x23:                       # @0x3c470-4
            if gate == 1:                    # ldrb/cmp/bne @0x3c780-8
                cnt2 = cnt if d in (0, 1, 2) else 0   # movs r2,#0
                                                     # @0x3c792
                limit = s8(cnt2) - 0x10      # @0x3c7a8-ae
                cur = g["ea51"]              # ldrb @0x3c7b0
                if s8(cur) >= limit:         # @0x3c7b2-b8
                    return sq_out(g)
                g["ea51"] = u8(cur + 0x10)   # @0x3c7da-dc
            elif gate == 2:                  # cmp r2,#2 bne @0x3c7bc-be
                cnt2 = s8(cnt)               # @0x3c7c2-6
                limit = cnt2 - 0x10          # @0x3c7ce-d2
                cur = g["ea4d"]              # ldrb @0x3c7c8
                if s8(cur) >= limit:         # @0x3c7d6-8
                    return sq_out(g)
                g["ea4d"] = u8(cur + 0x10)
            return sq_out(g)
        ss_plays(g, plays)
        return sq_out(g)

    # 26) unidad 12: inGameMenuStashKey @0x3c3a4
    def sqkey_case(**kw):
        base = dict(bkey=1, kc=-1, d=0, cur51=5, cur4d=7, gate=1, w=0,
                    cnt=0x20, v=5, dd08e=1)
        base.update(kw)
        return (base["bkey"], base["kc"], base["d"], base["cur51"],
                base["cur4d"], base["gate"], base["w"], base["cnt"],
                base["v"], base["dd08e"])

    SQKEY = [
        # dispatcher w==1 -> biwk (antes del gate bKey)
        sqkey_case(w=1),
        sqkey_case(w=1, bkey=0),
        sqkey_case(w=1, kc=0x33, d=2),
        # w fuera de {0,1,2}: sin efecto
        sqkey_case(w=3),
        sqkey_case(w=0xff),
        # gate bKey == 0
        sqkey_case(w=2, bkey=0),
        sqkey_case(w=0, bkey=0),
        # w==2 pasa el dispatcher; eddc pasa a 0
        sqkey_case(w=2),
        # UP (-1 / 0x32): gate 1 -> ea51 y cola a3e; gate 2 -> ea4d y a3d
        sqkey_case(cur51=5),
        sqkey_case(cur51=4),
        sqkey_case(cur51=3),
        sqkey_case(cur51=0xff),
        sqkey_case(cur51=0x84),
        sqkey_case(cur51=0x83),
        sqkey_case(gate=2, cur4d=5),
        sqkey_case(gate=2, cur4d=3),
        sqkey_case(gate=2, cur4d=0xff),
        # UP con gate fuera de {1,2}: sin efecto
        sqkey_case(gate=0),
        sqkey_case(gate=0x81),
        # DOWN (-2 / 0x38): gate 1 lim = (s8)rows*4-4
        sqkey_case(kc=-2, cur51=0x18),
        sqkey_case(kc=-2, cur51=0x1c),
        sqkey_case(kc=-2, cur51=0xff),
        sqkey_case(kc=-2, cur51=0x80),
        sqkey_case(kc=-2, cur51=7, cnt=0x0C),
        sqkey_case(kc=-2, cur51=8, cnt=0x0C),
        # DOWN gate 2: lim = (s8)*0x11ebc2 - 4
        sqkey_case(kc=-2, gate=2, cnt=0x0C, cur4d=7),
        sqkey_case(kc=-2, gate=2, cnt=0x0C, cur4d=8),
        sqkey_case(kc=-2, gate=2, cnt=0x81, cur4d=0xff),
        sqkey_case(kc=-2, gate=2, cnt=0x81, cur4d=0x80),
        # DOWN con gate 0: sin efecto
        sqkey_case(kc=-2, gate=0),
        # LEFT (-3 / 0x34): (s8)cur > 0 -> -1
        sqkey_case(kc=-3, cur51=5),
        sqkey_case(kc=-3, cur51=0),
        sqkey_case(kc=0x34, cur51=0xff),
        sqkey_case(kc=-3, gate=2, cur4d=7),
        sqkey_case(kc=-3, gate=2, cur4d=0),
        # RIGHT (-4 / 0x36): gate 1 lim = (s8)rows*4-1
        sqkey_case(kc=-4, cur51=0x1e),
        sqkey_case(kc=-4, cur51=0x1f),
        sqkey_case(kc=-4, cur51=7, cnt=0x0C),
        sqkey_case(kc=-4, cur51=8, cnt=0x0C),
        sqkey_case(kc=-4, cur51=0xff),
        # RIGHT gate 2: lim = ((s8)cnt/4)*4-1 (trunc)
        sqkey_case(kc=-4, gate=2, cnt=0x20, cur4d=0x1e),
        sqkey_case(kc=-4, gate=2, cnt=0x20, cur4d=0x1f),
        sqkey_case(kc=-4, gate=2, cnt=0x0D, cur4d=0xb),
        sqkey_case(kc=-4, gate=2, cnt=0x0D, cur4d=0xc),
        sqkey_case(kc=-4, gate=2, cnt=0x81, cur4d=0xff),
        # confirmar (-5 / 0x35): tab1 eddc ANTES de ptr; tab2 al reves
        sqkey_case(kc=-5),
        sqkey_case(kc=0x35, d=1),
        sqkey_case(kc=0x35, d=2),
        sqkey_case(kc=-5, d=3),
        sqkey_case(kc=-5, v=0x80),
        sqkey_case(kc=-5, cur51=0x84),
        sqkey_case(kc=-5, gate=2),
        sqkey_case(kc=-5, gate=2, cur4d=0x84),
        sqkey_case(kc=-5, gate=2, v=0xff),
        sqkey_case(kc=-5, gate=3),
        # cerrar (-0x10 / 0x30): 3 ceros + sgp + pp=2 + play(0x1c)
        sqkey_case(kc=-0x10),
        sqkey_case(kc=0x30, d=1),
        # 0x31 ciclo de tab gateado por dd08e
        sqkey_case(kc=0x31, dd08e=0),
        sqkey_case(kc=0x31, dd08e=1, d=0),
        sqkey_case(kc=0x31, dd08e=1, d=1),
        sqkey_case(kc=0x31, dd08e=1, d=2),
        sqkey_case(kc=0x31, dd08e=1, d=3),
        sqkey_case(kc=0x31, dd08e=2, d=1),
        # 0x33 sort(1)
        sqkey_case(kc=0x33),
        # 0x39 toggle rsbs/adcs
        sqkey_case(kc=0x39, dd08e=0),
        sqkey_case(kc=0x39, dd08e=1),
        sqkey_case(kc=0x39, dd08e=2),
        sqkey_case(kc=0x39, dd08e=0xff),
        # 0x2a page-up: (s8)cur > 0xf -> -0x10, gateado
        sqkey_case(kc=0x2a, cur51=0x20),
        sqkey_case(kc=0x2a, cur51=0x10),
        sqkey_case(kc=0x2a, cur51=0x0f),
        sqkey_case(kc=0x2a, gate=2, cur4d=0x90),
        sqkey_case(kc=0x2a, gate=3, cur51=0x20),
        # 0x23 page-down: lim = (s8)count-0x10 (tab2 (s8)*0x11ebc2)
        sqkey_case(kc=0x23, cnt=0x30, cur51=0x1f),
        sqkey_case(kc=0x23, cnt=0x30, cur51=0x20),
        sqkey_case(kc=0x23, d=3, cur51=0),
        sqkey_case(kc=0x23, d=3, cur51=0x80),
        sqkey_case(kc=0x23, gate=2, cnt=0x30, cur4d=0x1f),
        sqkey_case(kc=0x23, gate=2, cnt=0x30, cur4d=0x20),
        sqkey_case(kc=0x23, gate=2, cnt=0x81, cur4d=0xff),
        # kc no mapeado
        sqkey_case(kc=7),
    ]
    for case in SQKEY:
        got = parse(run_sqkey(*case))
        exp = mirror_sqkey(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    def run_sqtouch(tx, ty, tstate, d, cur51, cur4d, gate, w, cnt, v,
                    pad, dd08e, tc):
        args = [BIN, "sqtouch", str(tx), str(ty), str(tstate), str(d),
                str(cur51), str(cur4d), str(gate), str(w), str(cnt),
                str(v), str(pad), str(dd08e), str(tc)]
        r = subprocess.run(args, capture_output=True, text=True)
        assert r.returncode == 0, (tx, ty, tstate, d, r.stderr)
        return r.stdout

    def mirror_sqtouch(tx, ty, tstate, d, cur51, cur4d, gate, w, cnt, v,
                       pad, dd08e, tc):
        """Espejo 1:1 de inGameMenuStashTouch @ELF 0x3c808. Rect 1
        (480-0x55, 0, 0x50, 0x1e) @0x3c860-b6: tab2 (dd08e=0, gate=2,
        4 ceros, v>=0 de *0x11ebc4, ptr=0x11ebc4, eddc=1, binfo, scroll
        0x2cba0); rect 2 (480+5, 0, 0x50, 0x1e) @0x3c8b8-94a: tab1
        (gate=1, dd08e=1, 4 cursors = t[0xc], v>=0 de arr[0], eddc=1,
        ptr = base + 0x6a*(s8)t[0xc]); tabs SOLO (s8)gate==1 (0x72+
        0x2d*i, 0x1b, 0x28, 0x28) @0x3c95c-d2; grid tab1 (0x32*(i&3)+
        0x21, 0x28*(i>>2)+0x65, 0x23, 0x23) nw = i + ((s8)ea51/16)*16
        @0x3c9f0-a7e; grid tab2 igual con ea4d/a3d + stash @0x3ca80-d8;
        sort (0xa, 0x1b, 0x28, 0x28) @0x3cade-fa; paginas (0xb/0xd1,
        (pad ? 320+0x78 : 0x11a)-0x14, 0x28, 0x28) @0x3cafc-cca con
        cur +-0x10 gateado a 0x10; cierre (480-0x28, 0, 0x28, 0x28)
        @0x3ccb6-e4: pp=2 + play(0x1b,0) + edf1=2; biwt2(480+0xa, 0x1e)
        @0x3cce6-d4 con eddc==1 y v>=0 del cursor activo. SIN play
        fuera del cierre."""
        g = sq_new(d, w, cur51, cur4d, gate, cnt, dd08e, pad)
        val = i16((u8(v) << 8) | u8(v))
        g["ebc4"] = val
        plays = []
        arr_base = SQ_BASE[d] if d in (0, 1, 2) else None
        if tstate != 0:                      # readyTouchPress @0x3c83e
            return sq_out(g)

        def common_hit(base_ptr):
            g["eddc"] = 1
            g["binfo"] = 0
            g["scroll"] = 0x3E               # bl 0x2cba0
            g["ptr"] = base_ptr

        # rect 1: tab stash @0x3c860-b6
        if touch_in_box(tx, ty, 480 - 0x55, 0, 0x50, 0x1E) != 0:
            g["dd08e"] = 0                   # strb r7,[r3] @0x3c87a
            g["a3b"] = 2                     # movs r3,#2 @0x3c87c
            g["ea51"] = 0                    # @0x3c884
            g["ea4d"] = 0                    # @0x3c88a
            g["a3e"] = 0                     # @0x3c890
            g["a3d"] = 0                     # @0x3c896
            if val < 0:                      # ldrsh *0x11ebc4 @0x3c89e
                return sq_out(g)
            common_hit(0x11EBC4)             # @0x3c8ac-b4 + 0x3ca68-6e
            return sq_out(g)
        # rect 2: tab inventario @0x3c8b8-94a
        if touch_in_box(tx, ty, 480 + 5, 0, 0x50, 0x1E) != 0:
            g["a3b"] = 1                     # movs r3,#1 @0x3c8da
            g["dd08e"] = 1                   # strb r3,[r2] @0x3c8de
            cur = u8(tc)                     # ldrb [sp],#0xc @0x3c8e2
            g["ea51"] = cur                  # @0x3c8ea
            g["ea4d"] = cur                  # @0x3c8ee
            g["a3e"] = cur                   # @0x3c8f4
            g["a3d"] = cur                   # @0x3c8fa
            if arr_base is None or val < 0:  # ldrsh [r6,0] @0x3c920
                return sq_out(g)
            g["eddc"] = 1                    # @0x3c930
            g["binfo"] = 0                   # bl 0x29b5c @0x3c932
            g["scroll"] = 0x3E               # bl 0x2cba0 @0x3c938
            g["ptr"] = arr_base + 0x6A * s8(u8(g["ea51"]))
                                             # @0x3c93e-48 + 0x3cbbc
            return sq_out(g)
        # tabs (solo (s8)gate == 1) @0x3c94c-d2
        if s8(g["a3b"]) == 1:
            for i in range(3):
                if touch_in_box(tx, ty, 0x72 + 0x2D * i, 0x1B, 0x28,
                                0x28) != 0:
                    g["a3a"] = u8(i)         # @0x3c982/98c/994
                    abase = SQ_BASE[i]
                    g["ea51"] = 0            # @0x3c99a-a0
                    g["a3e"] = 0             # @0x3c9a4
                    if abase is None or val < 0:    # ldrsh [r5,0]
                        return sq_out(g)     # @0x3c9a8-ae
                    common_hit(abase + 0x6A * 0)    # @0x3c9b0-d0
                    return sq_out(g)
            # grid tab1 @0x3c9f0-a7e
            for i in range(0x10):
                gx = 0x32 * (i & 3) + 0x21   # @0x3c9f8-e
                gy = 0x28 * (i >> 2) + 0x65  # @0x3ca00-14
                if touch_in_box(tx, ty, gx, gy, 0x23, 0x23) != 0:
                    g["a3e"] = u8(i)         # @0x3ca28
                    cur = g["ea51"]          # ldrsb @0x3ca30
                    nw = u8(i + cdivN(s8(cur), 16) * 16)
                                             # @0x3ca32-40
                    g["ea51"] = nw           # strb @0x3ca42
                    if arr_base is None:
                        return sq_out(g)
                    if val < 0:              # ldrsh arr+0x6a*nw
                        return sq_out(g)     # @0x3ca52-6
                    common_hit(arr_base + 0x6A * s8(nw))
                                             # @0x3ca5c + 0x3ca60-6e
                    return sq_out(g)
        elif s8(g["a3b"]) == 2:
            # grid tab2 @0x3ca80-d8 (via 0x3cbd8 + 0x3cc9a + 0x3ca5e)
            for i in range(0x10):
                gx = 0x32 * (i & 3) + 0x21
                gy = 0x28 * (i >> 2) + 0x65
                if touch_in_box(tx, ty, gx, gy, 0x23, 0x23) != 0:
                    g["a3d"] = u8(i)         # @0x3cab8
                    cur = g["ea4d"]          # ldrsb @0x3cac0
                    nw = u8(i + cdivN(s8(cur), 16) * 16)
                    g["ea4d"] = nw           # @0x3cbdc
                    if val < 0:              # ldrsh stash+0x6a*nw
                        return sq_out(g)     # @0x3cca8-aa
                    common_hit(0x11EBC4 + 0x6A * s8(nw))
                                             # @0x3ccae-b2 + 0x3ca5e-6e
                    return sq_out(g)
        # sort @0x3cade-fa
        if touch_in_box(tx, ty, 0xA, 0x1B, 0x28, 0x28) != 0:
            g["sort"] = [g["sort"][0] + 1, 1]    # movs r0,#1 + 0x65b78
            return sq_out(g)
        # page-up @0x3cafc-bbe
        bx = ((320 + 0x78) if pad else 0x11A) - 0x14    # @0x3cb04-5a
        if touch_in_box(tx, ty, 0xB, bx, 0x28, 0x28) != 0:
            if g["a3b"] == 1:                # ldrb+cmp @0x3cb6a-74
                cur = g["ea51"]              # ldrb @0x3cb7a
                if s8(cur) <= 0xF:           # @0x3cb7c-84
                    return sq_out(g)
                cur = u8(cur - 0x10)         # @0x3cb86-8c
                g["ea51"] = cur
                if arr_base is None or val < 0:    # @0x3cb96-9c
                    return sq_out(g)
                g["eddc"] = 1                # @0x3cba2
                g["binfo"] = 0               # bl 0x29b5c @0x3cba6
                g["scroll"] = 0x3E           # bl 0x2cba0 @0x3cbac
                g["ptr"] = arr_base + 0x6A * s8(u8(g["ea51"]))
                                             # @0x3cbb2-bc
                return sq_out(g)
            if g["a3b"] == 2:                # @0x3cbc0-6
                cur = g["ea4d"]              # ldrb @0x3cbca
                if s8(cur) <= 0xF:           # @0x3cbcc-d4
                    return sq_out(g)
                cur = u8(cur - 0x10)         # @0x3cbd6-dc
                g["ea4d"] = cur
                if val < 0:                  # b 0x3cc9a: ldrsh
                    return sq_out(g)
                g["ptr"] = 0x11EBC4 + 0x6A * s8(u8(cur))
                                             # @0x3ccae-b2
                g["eddc"] = 1                # b 0x3ca5e
                g["binfo"] = 0
                g["scroll"] = 0x3E
                return sq_out(g)
            return sq_out(g)                 # @0x3cbc4
        # page-down @0x3cbe0-cca
        bx = ((320 + 0x78) if pad else 0x11A) - 0x14    # @0x3cbe8-f4
        if touch_in_box(tx, ty, 0xD1, bx, 0x28, 0x28) != 0:
            if g["a3b"] == 1:                # @0x3cc0e-18
                cnt2 = cnt if d in (0, 1, 2) else 0   # @0x3cc2a-3c
                limit = s8(cnt2) - 0x10      # @0x3cc40-6
                cur = g["ea51"]              # ldrb @0x3cc48
                if s8(cur) >= limit:         # @0x3cc4e-50
                    return sq_out(g)
                cur = u8(cur + 0x10)         # @0x3cc54-5a
                g["ea51"] = cur
                if arr_base is None or val < 0:    # @0x3cc64-8
                    return sq_out(g)
                g["eddc"] = 1                # @0x3cc6c-70
                g["binfo"] = 0               # b 0x3cba4
                g["scroll"] = 0x3E
                g["ptr"] = arr_base + 0x6A * s8(u8(g["ea51"]))
                return sq_out(g)
            if g["a3b"] == 2:                # @0x3cc74-98
                cnt2 = s8(cnt)               # @0x3cc80-6
                limit = cnt2 - 0x10          # @0x3cc8a
                cur = g["ea4d"]              # ldrb @0x3cc82
                if s8(cur) >= limit:         # @0x3cc8e-90
                    return sq_out(g)
                cur = u8(cur + 0x10)         # @0x3cc92-98
                g["ea4d"] = cur
                if val < 0:
                    return sq_out(g)
                g["ptr"] = 0x11EBC4 + 0x6A * s8(u8(cur))
                g["eddc"] = 1
                g["binfo"] = 0
                g["scroll"] = 0x3E
                return sq_out(g)
            return sq_out(g)
        # cierre @0x3ccb6-e4
        if touch_in_box(tx, ty, 480 - 0x28, 0, 0x28, 0x28) != 0:
            g["pp"] = 2                      # bl 0x22850 @0x3ccd0
            plays.append((0x1B, 0))          # bl 0x58a20 @0x3ccd8
            g["edf1"] = 2                    # strb r2,[r3] @0x3cce2
            ss_plays(g, plays)
            return sq_out(g)
        # miss/biwt2 @0x3cce6-d4
        if g["eddc"] != 1:                   # cmp/bne @0x3ccea-ee
            return sq_out(g)
        if s8(g["a3b"]) == 2:                # ldrsb/cmp @0x3ccf6-fa
            if val < 0:                      # ldrsh stash+0x6a*ea4d
                return sq_out(g)             # @0x3cd0e-10
        else:
            if arr_base is None or val < 0:  # ldrsh arr+0x6a*ea51
                return sq_out(g)             # @0x3cd28-8
        g["biwt2"] = [1, 480 + 0xA, 0x1E]    # bl 0x35924 @0x3cd32
        return sq_out(g)

    # 27) unidad 12: inGameMenuStashTouch @0x3c808
    def sqtouch_case(tx, ty, **kw):
        base = dict(tstate=0, d=0, cur51=5, cur4d=7, gate=1, w=0,
                    cnt=0x20, v=5, pad=0, dd08e=1, tc=0)
        base.update(kw)
        return (tx, ty, base["tstate"], base["d"], base["cur51"],
                base["cur4d"], base["gate"], base["w"], base["cnt"],
                base["v"], base["pad"], base["dd08e"], base["tc"])

    SQTOUCH = [
        # estado != 0: sin efecto
        sqtouch_case(460, 15, tstate=1),
        # rect 1 tab stash (x 425..505, y 0..30): dd08e=0 + gate=2 +
        # 4 ceros + ptr=0x11ebc4 + eddc + binfo + scroll
        sqtouch_case(425, 0),
        sqtouch_case(505, 30),
        sqtouch_case(460, 15),
        # rect 1 con v < 0 (*0x11ebc4 < 0): solo el reset
        sqtouch_case(460, 15, v=0x80),
        # rect 2 tab inventario (x 485..565, y 0..30): 4 cursors = t[0xc]
        sqtouch_case(506, 0),
        sqtouch_case(565, 30),
        sqtouch_case(506, 0, tc=0x25),
        sqtouch_case(506, 0, d=1, tc=0x25),
        sqtouch_case(506, 0, v=0x80),
        sqtouch_case(506, 0, d=3),
        # tabs gate==1 (x 114..178 / 159..223 / 204..268, y 27..55)
        sqtouch_case(114, 27),
        sqtouch_case(159, 27),
        sqtouch_case(204, 27),
        sqtouch_case(178, 55),
        sqtouch_case(113, 27, w=1),
        # grid tab1 (gx 33/83/133/183, gy 101/141/181/221, 35x35):
        # nw = i + ((s8)ea51/16)*16
        sqtouch_case(33, 101),
        sqtouch_case(183, 221),
        sqtouch_case(83, 141),
        sqtouch_case(33, 101, cur51=0x25),
        sqtouch_case(68, 136),
        sqtouch_case(69, 136, w=1),
        # grid tab2 (gate==2): a3d + ea4d + stash
        sqtouch_case(33, 101, gate=2),
        sqtouch_case(183, 221, gate=2),
        sqtouch_case(83, 141, gate=2, cur4d=0x27),
        sqtouch_case(33, 101, gate=2, v=0x80),
        # sort (x 10..46, y 27..55): sort(1), SIN play
        sqtouch_case(10, 27),
        sqtouch_case(46, 55, gate=2),
        # page-up (x 11..51, y 262..302 / pad 420..464): cur - 0x10
        sqtouch_case(11, 262, cur51=0x20),
        sqtouch_case(11, 262, cur51=0x10),
        sqtouch_case(11, 262, cur51=0xf),
        sqtouch_case(11, 262, cur51=0x20, v=0x80),
        sqtouch_case(11, 262, gate=2, cur4d=0x20),
        sqtouch_case(11, 262, gate=3),
        sqtouch_case(11, 262, pad=1, w=1),
        sqtouch_case(11, 420, pad=1, cur51=0x20),
        # page-down (x 209..249): cur + 0x10 gateado a limit
        sqtouch_case(209, 262, cnt=0x30, cur51=0x1f),
        sqtouch_case(209, 262, cnt=0x30, cur51=0x20),
        sqtouch_case(209, 262, gate=2, cnt=0x30, cur4d=0x1f),
        sqtouch_case(209, 262, d=3, cur51=0x80),
        sqtouch_case(209, 262, pad=1, w=1),
        # cierre (x 452..492, y 0..40): pp=2 + play(0x1b) + edf1=2;
        # solapa con rect 1 en y 0..30 (rect 1 va primero)
        sqtouch_case(460, 35),
        sqtouch_case(492, 40),
        sqtouch_case(452, 40),
        sqtouch_case(460, 30),
        sqtouch_case(460, 41, w=1),
        sqtouch_case(451, 35, w=1),
        # rama biwt2 (eddc==1 y v>=0 del cursor activo, SIN play)
        sqtouch_case(493, 35, w=1),
        sqtouch_case(300, 200, w=1),
        sqtouch_case(300, 200, w=1, v=0x80),
        sqtouch_case(300, 200, w=0),
        sqtouch_case(300, 200, gate=2, w=1),
        sqtouch_case(300, 200, w=2),
    ]
    for case in SQTOUCH:
        got = parse(run_sqtouch(*case))
        exp = mirror_sqtouch(*case)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    print("ingamemenu golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
