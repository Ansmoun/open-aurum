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

    print("ingamemenu golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
