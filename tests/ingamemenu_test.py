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


# ------------------------------------------- unidad 4: EquipItemKey @0x4571c
# Jumptables case_uqi leidas del ELF (bl 0x7e990, lr = tabla; target =
# lr + e*2). Cuerpos: jt1 0x357c2 adds#5 / 0x357c6 subs#3 / 0x357ca subs#2 /
# 0x357ce =1; jt2 0x357ee subs#5 / 0x357f2 adds#3 / 0x357f6 adds#2 /
# 0x357fa =6.
def _jt_map(tab_addr):
    raw = list(elf.read(tab_addr, 8))
    return raw


JT1 = _jt_map(0x357BA)
JT2 = _jt_map(0x357E6)
assert JT1 == [4, 4, 4, 6, 8, 8, 0x0A, 6], JT1
assert JT2 == [6, 0x0A, 8, 8, 6, 4, 4, 4], JT2


def mirror_eqkey(status, bkey, kc, a3e, e98b, item_id):
    """Espejo 1:1 de inGameMenuEquipItemKey @ELF 0x3571c."""
    biw = gil = 0
    plays = []
    popup = -1
    ptr = 0
    diysy = 0
    binfo = 0
    g = st_new([0] * 10)
    changed = False

    if status == 1:                                  # @0x35728..36
        biw = 1                                      # bl 0x450f4
        return {"eddc": status, "a3e": a3e, "e98b": e98b, "ptr": 0,
                "diysy": 0, "binfo": 0, "biw": biw, "gil": 0,
                "popup": -1, "play": [0, 0, 0]}
    if status not in (0, 2):                         # @0x3572c..34
        return {"eddc": status, "a3e": a3e, "e98b": e98b, "ptr": 0,
                "diysy": 0, "binfo": 0, "biw": 0, "gil": 0,
                "popup": -1, "play": [0, 0, 0]}
    if bkey == 0:                                    # @0x35740..46
        return {"eddc": status, "a3e": a3e, "e98b": e98b, "ptr": 0,
                "diysy": 0, "binfo": 0, "biw": 0, "gil": 0,
                "popup": -1, "play": [0, 0, 0]}
    eddc = 0                                         # str 0 @0x3574c

    if kc == 0x23:                                   # @0x358f0
        e98b = 0 if e98b == 2 else u8(e98b + 1)
    elif kc in (-4, 0x36):                           # down @0x35850
        if a3e <= 7:
            if (1 << a3e) & 0xE0:
                a3e = 5 if a3e == 7 else u8(a3e + 1)
            elif (1 << a3e) & 0x18:
                a3e = 4 if a3e == 3 else 3           # sbcs @0x3587a..80
            else:
                a3e = 0 if a3e == 2 else u8(a3e + 1)
    elif kc in (-3, 0x34):                           # up @0x357fe
        if a3e <= 7:
            if (1 << a3e) & 0xE0:
                a3e = 7 if a3e == 5 else u8(a3e - 1)
            elif (1 << a3e) & 0x18:
                a3e = 4 if a3e == 3 else 3           # sbcs @0x35832..3a
            else:
                a3e = 2 if a3e == 0 else u8(a3e - 1)
    elif kc in (-2, 0x38):                           # jt2 @0x357d2
        if a3e <= 7:
            e = JT2[a3e]
            a3e = u8(a3e + 3) if e == 6 else (
                u8(a3e + 2) if e == 8 else (
                    6 if e == 0x0A else u8(a3e - 5)))
    elif kc in (-1, 0x32):                           # jt1 @0x357a6
        if a3e <= 7:
            e = JT1[a3e]
            a3e = u8(a3e + 5) if e == 4 else (
                u8(a3e - 3) if e == 6 else (
                    u8(a3e - 2) if e == 8 else 1))
    elif kc in (-5, 0x35):                           # select @0x35896
        off = s8(a3e) * 0x6A
        if item_id < 0:                              # ldrsh/bge @0x358aa..ae
            gil = 1                                  # bl 0x643b4
            popup = 0x0B                             # setPopupType(0xb)
        else:
            eddc = 1                                 # str 1 @0x358be
            binfo = 0                                # setButtonInfoIndex(0)
            diysy = 0x3E                             # setDrawItemInfoStartY
            ptr = 0x11E872 + off                     # str @0x358d8
        plays.append([1, 0x1B, 0])                   # play(0x1b,0)
    elif kc in (-0x10, 0x30):                        # @0x358de
        # changeInGameMenu(0x1c, 0) antes del play: caso 0x1c con init=0
        # hace a3e = 0x10e98a, setPopupType(0) y eddc = 0 (ver mirror_change).
        mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
        changed = True
        plays.append([1, 0x1C, 0])                   # play(0x1c,0) @0x458e6
    if changed:
        return {"eddc": g["eddc"], "a3e": g["a3e"], "e98b": e98b,
                "ptr": ptr, "diysy": diysy, "binfo": binfo,
                "biw": biw, "gil": gil, "popup": g["popup"],
                "play": plays[0] if plays else [0, 0, 0]}
    return {"eddc": eddc, "a3e": a3e, "e98b": e98b, "ptr": ptr,
            "diysy": diysy, "binfo": binfo, "biw": biw, "gil": gil,
            "popup": popup, "play": plays[0] if plays else [0, 0, 0]}


# ------------------------------------------- unidad 5: ItemInvenKey @0x3543c
SYM_BASE = {0: 0x123B4A, 1: 0x122E08, 2: 0x120646}


def trunc4(a):
    return a // 4 if a >= 0 else -((-a) // 4)


def run_iikey(status, bkey, kc, tab, a3b, a51, counts, ids):
    args = ([BIN, "iikey", str(status), str(bkey), str(kc), str(tab),
             str(a3b), str(a51)] + [str(c) for c in counts] +
            [str(x) for x in ids])
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (status, bkey, kc, r.stderr)
    return r.stdout


def mirror_iikey(status, bkey, kc, tab, a3b, a51, counts, ids):
    """Espejo 1:1 de inGameMenuItemInvenKey @ELF 0x3543c."""
    tab_s = s8(tab)
    if tab_s == 0:
        cnt, sym = counts[0], SYM_BASE[0]
    elif tab_s == 1:
        cnt, sym = counts[1], SYM_BASE[1]
    elif tab_s == 2:
        cnt, sym = counts[2], SYM_BASE[2]
    else:
        cnt, sym = None, 0
    uvar5 = (trunc4(s8(cnt)) & 0xFF) if cnt is not None else 0

    g = st_new([0] * 10)
    g["eddc"] = status
    g["a3a"] = u8(tab)
    g["a3b"] = u8(a3b)
    g["ea51"] = u8(a51)
    sortn = sortp = biw = 0
    plays = []
    changed = False

    def out():
        return {"eddc": g["eddc"], "a3a": g["a3a"], "a3b": g["a3b"],
                "a51": g["ea51"], "a3e": g["a3e"], "a4e": g["ea4e"],
                "a50": g["ea50"], "ptr": g["ptr"], "diysy": g["scroll"],
                "binfo": g["binfo"], "sortn": sortn, "sortp": sortp,
                "biw": biw, "popup": g["popup"],
                "play": plays[0] if plays else [0, 0, 0]}

    def epi():
        r1 = s8(g["ea51"])                       # ldrsb @0x455aa/0x455da
        f = r1 & 0xF                             # ands 0x8000000f @0x455e4
        g["a3e"] = u8(f if r1 >= 0 else (f - 16 if f else 0))

    if status == 1:                              # beq 0x454c2
        biw = 1                                  # bl 0x450f4
        return out()
    if status not in (0, 2):                     # @0x454b8..c0
        return out()
    if bkey == 0:                                # @0x454cc..d2
        return out()
    g["eddc"] = 0                                # str 0 @0x454d8

    if kc == 0x2A:                               # @0x4568a..9c
        cur = s8(a51)
        if cur > 0xF:
            g["ea51"] = u8(cur - 0x10)
        return out()
    if kc == 0x33:                               # @0x4565c..82
        if s8(g["a3a"]) == 1:
            g["a3a"] = 2                         # movs r3,#2 @0x4566c
        elif s8(g["a3a"]) == 2:
            g["a3a"] = 0                         # strb r0(0) @0x45672
        elif s8(g["a3a"]) == 0:
            g["a3a"] = 1                         # movs r3,#1 @0x45664
        g["ea51"] = 0                            # strb @0x4567a
        g["a3e"] = 0                             # strb @0x45680
        return out()
    if kc == 0x31:                               # b 0x45684 @0x4551e
        sortn, sortp = 1, 0                      # bl 0x75b78 (r0 = 0)
        return out()
    if kc == 0x23:                               # @0x4569e..d0
        if tab_s == 1:
            count = s8(counts[1])
        elif tab_s == 2:
            count = s8(counts[2])
        elif tab_s == 0:
            count = s8(counts[0])
        else:
            count = 0                            # movs r3,#0 @0x456a6
        cur = s8(g["ea51"])
        if cur < count - 0x10:
            g["ea51"] = u8(cur + 0x10)
        return out()
    if kc in (-5, 0x35):                         # LAB_000455f4
        if s8(a3b) != 1 or sym == 0:             # ldrsb/bne; AVISO tab inv
            return out()
        cur = u8(g["ea51"])
        g["ea4e"] = cur                          # strb @0x4560c
        g["ea50"] = cur                          # strb @0x45612
        if ids[tab_s] < 0:                       # ldrsh/cmp/bge @0x4561a..1e
            return out()                         # SIN play (a dif. de u22)
        g["eddc"] = 1                            # str r2(1) @0x45622
        g["binfo"] = 0                           # bl 0x39b5c
        g["scroll"] = 0x3E                       # bl 0x39e04
        g["ptr"] = sym + 0x6A * s8(cur)          # adds/str @0x4563a..3c
        return out()
    if kc in (-3, 0x34):                         # LAB_00045586
        if s8(a3b) != 1:
            return out()
        cur = u8(g["ea51"])
        if s8(cur) > 0:
            g["ea51"] = u8(cur - 1)
        epi()
        return out()
    if kc in (-4, 0x36):                         # LAB_000455b0
        if s8(a3b) != 1:
            return out()
        limit = (s8(uvar5) >> 2) - 1
        cur = u8(g["ea51"])
        if s8(cur) < limit:
            g["ea51"] = u8(cur + 1)
        epi()
        return out()
    if kc in (-2, 0x38):                         # LAB_0004555e
        if s8(a3b) != 1:
            return out()
        limit = (s8(uvar5) >> 2) - 4
        cur = u8(g["ea51"])
        if s8(cur) < limit:
            g["ea51"] = u8(cur + 4)
        epi()
        return out()
    if kc in (-1, 0x32):                         # LAB_0004553c
        if s8(a3b) != 1:
            return out()
        cur = u8(g["ea51"])
        if s8(cur) > 3:
            g["ea51"] = u8(cur - 4)
        epi()
        return out()
    if kc in (-0x10, 0x30):                      # LAB_00045640
        if a3b != 1:                             # ldrb+cmp u8 (sin sxtb)
            return out()
        mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
        changed = True
        plays.append([1, 0x1C, 0])               # play(0x1c,0) @0x45656
        return out()
    return out()


# ----------------------------------------- unidad 6: ItemInvenTouch @0x35d14
def run_iitouch(tx, ty, tstate, pad, tab, a3b, a51, eddc, sA, sB, sW, sH,
                counts, ids):
    args = ([BIN, "iitouch", str(tx), str(ty), str(tstate), str(pad),
             str(tab), str(a3b), str(a51), str(eddc), str(sA), str(sB),
             str(sW), str(sH)] + [str(c) for c in counts] +
            [str(x) for x in ids])
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tab, r.stderr)
    return r.stdout


def mirror_iitouch(tx, ty, tstate, pad, tab, a3b, a51, eddc, sA, sB,
                   sW, sH, counts, ids):
    """Espejo 1:1 de inGameMenuItemInvenTouch @ELF 0x35d14. Los ids[p]
    se inyectan en TODAS las posiciones base + k*0x6a (k = -128..127),
    asi que cualquier ldrsh [base + (s8)cur*0x6a] devuelve ids[p]."""
    tab_s = s8(tab)
    sym = SYM_BASE.get(tab_s, 0)

    g = st_new([0] * 10)
    g["a3a"] = u8(tab)
    g["a3b"] = u8(a3b)
    g["ea51"] = u8(a51)
    g["eddc"] = eddc
    sortn = sortp = 0
    biwt = biwta = biwtb = 0
    plays = []
    pstat = 0

    def out():
        return {"eddc": g["eddc"], "a3a": g["a3a"], "a3b": g["a3b"],
                "a3e": g["a3e"], "a51": g["ea51"], "a4e": g["ea4e"],
                "a50": g["ea50"], "ptr": g["ptr"], "diy2": g["scroll"],
                "binfo": g["binfo"], "pstat": pstat, "igs": g["status"],
                "sortn": sortn, "sortp": sortp, "biwt": biwt,
                "biwta": biwta, "biwtb": biwtb,
                "play": plays[0] if plays else [0, 0, 0]}

    def tail():
        g["eddc"] = 1                            # str r2(1) @0x45ede
        g["binfo"] = 0                           # bl 0x39b5c @0x45ee2
        g["scroll"] = 0x3E                       # bl 0x3cba0 @0x45ee8
        g["ptr"] = sym + 0x6A * s8(g["ea51"])    # @0x45eec..f8

    if tstate != 0:                              # bl 0x32d60 @0x45d4a
        return out()

    # loop 1: 3 tabs @0x45d54..dd8
    hit = -1
    for i in range(3):
        if touch_in_box(tx, ty, 0x72 + i * 0x2D, 0x1B, 0x28, 0x28) != 0:
            hit = i
            break
    if hit >= 0:
        g["a3a"] = u8(hit)                       # strb @0x45d7e/88/8e
        sym = SYM_BASE[hit]
        g["ea51"] = 0                            # strb @0x45d9c
        g["a3e"] = 0                             # strb @0x45da0
        if ids[hit] < 0:                         # ldrsh [r5]/blt @0x45da4..aa
            return out()                         # SIN play
        g["eddc"] = 1                            # str @0x45db2
        g["binfo"] = 0                           # bl 0x39b5c @0x45db4
        g["scroll"] = 0x3E                       # bl 0x3cba0 @0x45dba
        g["ptr"] = sym                           # + 0x6A * s8(0) @0x45dbe..cc
        return out()

    # boton ordenar @0x45ddc..fa (r0 = sp[0x14] = 0)
    if touch_in_box(tx, ty, 0xA, 0x1B, 0x28, 0x28) != 0:
        sortn, sortp = 1, 0                      # bl 0x75b78 @0x45df6
        return out()

    # rejilla 4x4 @0x45dfe..e82
    ghit = -1
    for i in range(0x10):
        if touch_in_box(tx, ty, (i & 3) * 0x32 + 0x21,
                        (i >> 2) * 0x28 + 0x65, 0x23, 0x23) != 0:
            ghit = i
            break
    if ghit >= 0:
        g["a3e"] = u8(ghit)                      # strb @0x45e30
        cur = s8(g["ea51"])                      # ldrsb @0x45e38
        page = cur // 16 if cur >= 0 else -((-cur) // 16)  # trunc @0x45e3a..40
        g["ea51"] = u8(ghit + page * 16)         # adds/u8 @0x45e44..4c
        g["ea4e"] = g["ea51"]                    # strb @0x45e50
        g["ea50"] = g["ea51"]                    # strb @0x45e56
        if g["a3b"] != 1 or sym == 0:            # cmp #1 @0x45e5c..64; AVISO
            return out()
        if ids[tab_s] < 0:                       # ldrsh/blt @0x45e70..76
            return out()
        tail()                                   # @0x45e78 -> 0x45ede
        return out()

    # pagina -0x10 @0x45e84..fa
    ry = (sB + 0x78) if pad != 0 else 0x11A      # bl 0x7c090 @0x45e84
    if touch_in_box(tx, ty, 0xB, ry - 0x14, 0x28, 0x28) != 0:
        cur = s8(g["ea51"])
        if cur <= 0xF:                           # cmp/bgt @0x45eba..be
            return out()
        g["ea51"] = u8(cur - 0x10)               # subs/strb @0x45ec0..c6
        if sym == 0:                             # AVISO tab invalido
            return out()
        if ids[tab_s] >= 0:                      # cmp/bge @0x45ed2..d4
            tail()
        return out()

    # pagina +0x10 @0x45efc..f72
    ry = (sB + 0x78) if pad != 0 else 0x11A      # bl 0x7c090 @0x45efc
    if touch_in_box(tx, ty, 0xD1, ry - 0x14, 0x28, 0x28) != 0:
        if tab_s == 1:                           # @0x45f2c..4a
            count = s8(counts[1])
        elif tab_s == 2:
            count = s8(counts[2])
        elif tab_s == 0:
            count = s8(counts[0])
        else:
            count = 0                            # movs r2,#0 @0x45f38
        cur = s8(g["ea51"])
        if cur >= count - 0x10:                  # subs/cmp/bge @0x45f54..5e
            return out()
        g["ea51"] = u8(cur + 0x10)               # adds/strb @0x45f60..66
        if sym == 0:                             # AVISO tab invalido
            return out()
        if ids[tab_s] >= 0:                      # via 0x45ed2
            tail()
        return out()

    # boton salir @0x45f74..b4
    if touch_in_box(tx, ty, sW - 0x24, sB - (sH >> 1) + 4,
                    0x1F, 0x1F) != 0:
        pstat = 4                                # bl 0x32850 @0x45fa0
        mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))  # bl 0x3cbb0
        plays.append([1, 0x1B, 0])               # bl 0x68a20 @0x45fb0
        return out()

    # cola sin hit @0x45fb6..e0
    if g["eddc"] != 1 or sym == 0:               # cmp #1/bne @0x45fbc..e
        return out()
    if ids[tab_s] < 0:                           # ldrsh/blt @0x45fce..d2
        return out()
    biwt, biwta, biwtb = 1, sA + 0xA, 0x1E       # bl 0x45924 @0x45fde
    return out()


# ------------------------------------------- unidad 7: StashKey @0x2c3a4
STASH_BASE = 0x11EBC4                  # stashItemInven (GOT 0x7977c)


def run_stashkey(status, bkey, kc, tab, a3b, a51, a4d, e989, counts, smax,
                 ids, sid):
    args = ([BIN, "stashkey", str(status), str(bkey), str(kc), str(tab),
             str(a3b), str(a51), str(a4d), str(e989)] +
            [str(c) for c in counts] + [str(smax)] +
            [str(x) for x in ids] + [str(sid)])
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (status, bkey, kc, r.stderr)
    return r.stdout


def row16(cur):
    """Epilogo de cursores @0x4c566..7e/0x4c5e2..fe: r3 = (s8)cur &
    0x8000000f (and de 32 bits con signo); si r3 < 0: r3 = ((r3-1) |
    -0x10) + 1; idem (s8)cur % 16 (trunc C)."""
    r3 = s8(cur) & 0x8000000F
    if r3 >= 0x80000000:                    # bit31: signo negativo en 32b
        r3 -= 0x100000000
    if r3 < 0:
        r3 = ((r3 - 1) | -0x10) + 1
    return r3 & 0xFF


def mirror_stashkey(status, bkey, kc, tab, a3b, a51, a4d, e989, counts,
                    smax, ids, sid):
    """Espejo 1:1 de inGameMenuStashKey @ELF 0x2c3a4. Los ids[p] se
    inyectan en base + (s8)a51*0x6a de cada pagina y sid en TODAS las
    posiciones 0x11ebc4 + k*0x6a (k = -128..127)."""
    tab_s = s8(tab)
    sym = SYM_BASE.get(tab_s, 0)

    g = st_new([0] * 10)
    g["eddc"] = status
    g["a3a"] = u8(tab)
    g["a3b"] = u8(a3b)
    g["ea51"] = u8(a51)
    g["ea4d"] = u8(a4d)
    g["e989"] = u8(e989)
    sortn = sortp = biw = 0
    pstat = gpstat = 0
    plays = []

    def out():
        return {"eddc": g["eddc"], "a3a": g["a3a"], "a3b": g["a3b"],
                "a3d": g["a3d"], "a3e": g["a3e"], "a51": g["ea51"],
                "a4d": g["ea4d"], "e989": g["e989"], "ptr": g["ptr"],
                "diy": g["scroll"], "binfo": g["binfo"],
                "sortn": sortn, "sortp": sortp, "biw": biw,
                "pstat": pstat, "gpstat": gpstat,
                "play": plays[0] if plays else [0, 0, 0]}

    # pre-bloque @0x4c3a6..12
    if tab_s == 0:
        cnt = counts[0]
    elif tab_s == 1:
        cnt = counts[1]
    elif tab_s == 2:
        cnt = counts[2]
    else:
        cnt = None
    uvar2 = (trunc4(s8(cnt)) & 0xFF) if cnt is not None else 0

    # gates @0x4c414..42
    if status == 1:
        biw = 1                             # bl 0x450f4 @0x4c428
        return out()
    if status != 2 and status != 0:
        return out()                        # b 0x4c7de @0x4c426
    if bkey == 0:
        return out()                        # ldrb+cmp @0x4c432..38
    g["eddc"] = 0                           # movs r4,#0; str @0x4c43c..3e

    if kc == 0x30 or kc == -0x10:           # LAB_0004c6bc
        g["a3e"] = 0                        # strb r4 @0x4c6c4
        g["ea51"] = 0                       # strb @0x4c6ca
        g["ea4d"] = 0                       # strb @0x4c6d0
        gpstat = 1                          # movs r0,#1; bl 0x5a8c4 @0x4c6d2
        pstat = 2                           # movs r0,#2; bl 0x32850 @0x4c6d8
        plays.append([1, 0x1C, 0])          # bl 0x68a20 @0x4c6e0
        return out()
    if kc == -3 or kc == 0x34:              # LAB_0004c52a cursor-1
        if g["a3b"] == 1:
            if s8(g["ea51"]) > 0:           # lsls24/cmp/ble @0x4c546..4a
                g["ea51"] = u8(g["ea51"] - 1)   # subs/strb @0x4c54c..4e
            g["a3e"] = row16(g["ea51"])     # dest 0x10ea3e @0x4c550..7e
        elif g["a3b"] == 2:
            if s8(g["ea4d"]) > 0:           # @0x4c55a..5e
                g["ea4d"] = u8(g["ea4d"] - 1)   # @0x4c560..62
            g["a3d"] = row16(g["ea4d"])     # dest 0x10ea3d @0x4c564..7e
        return out()
    if kc == -5 or kc == 0x35:              # LAB_0004c600 select
        if g["a3b"] == 1:
            if sym == 0:
                return out()                # AVISO tab invalido -> r5 = 0
            if ids[tab_s] < 0:              # ldrsh [r5+off]/blt @0x4c628..2e
                return out()
            g["eddc"] = 1                   # str r2(1) @0x4c634
            g["ptr"] = sym + 0x6A * s8(g["ea51"])   # adds/str @0x4c624..36
        elif g["a3b"] == 2:
            if sid < 0:                     # ldrsh [off+0x11ebc4]/blt
                return out()                # @0x4c64a..50
            g["ptr"] = STASH_BASE + 0x6A * s8(g["ea4d"])  # @0x4c654..58
            g["eddc"] = 1                   # movs r3,#1 @0x4c65a..5c
        else:
            return out()                    # b 0x4c7de @0x4c612
        g["binfo"] = 0                      # movs r0,#0; bl 0x39b5c @0x4c65e..60
        g["scroll"] = 0x3E                  # movs r0,#0x3e; bl 0x39e04 @0x4c664..66
        return out()
    if kc == -4 or kc == 0x36:              # LAB_0004c582 cursor+1
        if g["a3b"] == 1:
            limit = s8(uvar2) * 4 - 1       # lsls24/asrs22/subs @0x4c59a..a0
            if s8(g["ea51"]) < limit:       # cmp/bge @0x4c5a8..aa
                g["ea51"] = u8(g["ea51"] + 1)   # adds/strb @0x4c5ac..ae
            g["a3e"] = row16(g["ea51"])     # @0x4c5b0..b8/5ec..fc
        elif g["a3b"] == 2:
            limit = trunc4(s8(smax)) * 4 - 1    # @0x4c5ca..d6
            if s8(g["ea4d"]) < limit:       # cmp/bge @0x4c5da..dc
                g["ea4d"] = u8(g["ea4d"] + 1)   # @0x4c5de..e0
            g["a3d"] = row16(g["ea4d"])     # @0x4c5e2..fe
        return out()
    if kc == -2 or kc == 0x38:              # LAB_0004c4de cursor+4
        if g["a3b"] == 1:
            limit = s8(uvar2) * 4 - 4       # lsls24/asrs22/subs#4 @0x4c4f6..fc
            if s8(g["ea51"]) < limit:       # cmp/blt @0x4c506..08
                g["ea51"] = u8(g["ea51"] + 4)   # adds/strb @0x4c504..ae
            g["a3e"] = row16(g["ea51"])
        elif g["a3b"] == 2:
            limit = s8(smax) - 4            # subs#4 @0x4c51e (sin div)
            if s8(g["ea4d"]) < limit:       # cmp/blt @0x4c524..26
                g["ea4d"] = u8(g["ea4d"] + 4)   # adds/strb @0x4c522..e0
            g["a3d"] = row16(g["ea4d"])
        return out()
    if kc == -1 or kc == 0x32:              # LAB_0004c4a4 cursor-4
        if g["a3b"] == 1:
            if s8(g["ea51"]) > 3:           # cmp r0,#3 bgt @0x4c4c6..c8
                g["ea51"] = u8(g["ea51"] - 4)   # subs/strb @0x4c4c4..4e
            g["a3e"] = row16(g["ea51"])
        elif g["a3b"] == 2:
            if s8(g["ea4d"]) > 3:           # cmp/bgt @0x4c4d6..da
                g["ea4d"] = u8(g["ea4d"] - 4)   # subs/strb @0x4c4d6..62
            g["a3d"] = row16(g["ea4d"])
        return out()
    if kc == 0x23:                          # LAB_0004c77c pagina +0x10
        if g["a3b"] == 1:
            if tab_s == 1:                  # cmp r0,#1 @0x4c78a
                count = s8(counts[1])
            elif tab_s == 2:                # cmp r0,#2 @0x4c78e
                count = s8(counts[2])
            elif tab_s == 0:                # movs r2,#0; cmp @0x4c792..96
                count = s8(counts[0])
            else:
                count = 0                   # sin deref @0x4c792
            if s8(g["ea51"]) >= count - 0x10:   # subs/cmp/bge @0x4c7ae..b8
                return out()
            g["ea51"] = u8(g["ea51"] + 0x10)    # adds/strb @0x4c7da..dc
        elif g["a3b"] == 2:
            if s8(g["ea4d"]) >= s8(smax) - 0x10:    # @0x4c7d2..d8
                return out()
            g["ea4d"] = u8(g["ea4d"] + 0x10)
        return out()                        # SIN epilogo @0x4c7de
    if kc == 0x2A:                          # LAB_0004c752 pagina -0x10
        if g["a3b"] == 1:
            if s8(g["ea51"]) <= 0xF:        # lsls/asrs/cmp/ble @0x4c76e..74
                return out()
            g["ea51"] = u8(g["ea51"] - 0x10)    # subs/strb @0x4c776..78
        elif g["a3b"] == 2:
            if s8(g["ea4d"]) <= 0xF:
                return out()
            g["ea4d"] = u8(g["ea4d"] - 0x10)
        return out()                        # SIN epilogo @0x4c77a
    if kc == 0x31:                          # @0x4c718
        sortn, sortp = 1, 1                 # movs r0,#1; bl 0x75b78
        return out()
    if kc == 0x33:                          # LAB_0004c6e6
        if g["e989"] == 0:                  # ldrb+cmp/bne @0x4c6ea..f0
            return out()
        if tab_s == 1:                      # cmp r0,#1 @0x4c6f2
            g["a3a"] = 2                    # movs r2,#2 @0x4c702
        elif tab_s == 2:                    # cmp r0,#2 @0x4c6f6
            g["a3a"] = 0                    # movs r2,#0 @0x4c706
        elif tab_s == 0:                    # cmp r0,#0 @0x4c6fc
            g["a3a"] = 1                    # movs r2,#1 @0x4c6fa
        g["a3e"] = 0                        # strb @0x4c70e..10
        g["ea51"] = 0                       # strb @0x4c778
        return out()
    if kc == 0x39:                          # LAB_0004c720
        nt = 1 if g["e989"] == 0 else 0     # rsbs/adcs @0x4c726..28
        g["e989"] = u8(nt)                  # strb @0x4c72a
        g["a3b"] = u8((1 if nt == 0 else 0) + 1)    # rsbs/adcs/adds @0x4c72c..36
        g["ea51"] = 0                       # strb r4 @0x4c73c
        g["ea4d"] = 0                       # strb @0x4c742
        g["a3e"] = 0                        # strb @0x4c748
        g["a3d"] = 0                        # strb @0x4c74e
        return out()
    return out()                            # default: pop @0x4c7de


# ------------------------------------------ unidad 8: StashTouch @0x3c808
def run_stashtouch(tx, ty, tstate, pad, tab, a3b, a51, a4d, e3e, e3d, e989,
                   eddc, sA, sB, sW, counts, smax, ids, sid):
    args = ([BIN, "stashtouch", str(tx), str(ty), str(tstate), str(pad),
             str(tab), str(a3b), str(a51), str(a4d), str(e3e), str(e3d),
             str(e989), str(eddc), str(sA), str(sB), str(sW)] +
            [str(c) for c in counts] + [str(smax)] +
            [str(x) for x in ids] + [str(sid)])
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, tab, r.stderr)
    return r.stdout


def mirror_stashtouch(tx, ty, tstate, pad, tab, a3b, a51, a4d, e3e, e3d,
                      e989, eddc, sA, sB, sW, counts, smax, ids, sid):
    """Espejo 1:1 de inGameMenuStashTouch @ELF 0x3c808. Los ids[p] se
    inyectan en TODAS las posiciones base + k*0x6a (k = -128..127) y sid
    en TODAS las posiciones 0x11ebc4 + k*0x6a: cualquier ldrsh
    [base + (s8)cur*0x6a] devuelve el id del tab / sid."""
    tab_s = s8(tab)
    sym = SYM_BASE.get(tab_s, 0)

    g = st_new([0] * 10)
    g["eddc"] = eddc
    g["a3a"] = u8(tab)
    g["a3b"] = u8(a3b)
    g["ea51"] = u8(a51)
    g["ea4d"] = u8(a4d)
    g["a3e"] = u8(e3e)
    g["a3d"] = u8(e3d)
    g["e989"] = u8(e989)
    g["edf1"] = 0
    sortn = sortp = 0
    biwt = biwta = biwtb = 0
    pstat = 0
    plays = []

    def out():
        return {"eddc": g["eddc"], "a3a": g["a3a"], "a3b": g["a3b"],
                "a3d": g["a3d"], "a3e": g["a3e"], "a51": g["ea51"],
                "a4d": g["ea4d"], "e989": g["e989"], "ptr": g["ptr"],
                "diy2": g["scroll"], "binfo": g["binfo"], "pstat": pstat,
                "edf1": g["edf1"], "sortn": sortn, "sortp": sortp,
                "biwt": biwt, "biwta": biwta, "biwtb": biwtb,
                "play": plays[0] if plays else [0, 0, 0]}

    def tail():
        g["binfo"] = 0                           # movs r0,#0; bl 0x39b5c
        g["scroll"] = 0x3E                       # movs #0x3e; bl 0x3cba0

    if tstate != 0:                              # bl 0x32d60 @0x4c83e
        return out()

    # boton stash @0x4c856..b6
    if touch_in_box(tx, ty, sA - 0x55, 0, 0x50, 0x1E) != 0:
        g["e989"] = 0                            # strb r7(0) @0x4c87a
        g["a3b"] = 2                             # movs r3,#2 @0x4c87c..7e
        g["ea51"] = 0                            # strb @0x4c884
        g["ea4d"] = 0                            # strb @0x4c88a
        g["a3e"] = 0                             # strb @0x4c890
        g["a3d"] = 0                             # strb @0x4c896
        if sid < 0:                              # ldrsh [0x11ebc4]/blt
            return out()                         # @0x4c89e..a4
        g["ptr"] = STASH_BASE                    # str r3 @0x4c8ac
        g["eddc"] = 1                            # movs r2,#1 @0x4c8b0..b4
        tail()                                   # via 0x4ca68..6e
        return out()

    # boton lista A @0x4c8b8..94a
    if touch_in_box(tx, ty, sA + 5, 0, 0x50, 0x1E) != 0:
        g["a3b"] = 1                             # strb r3(1) @0x4c8dc
        g["e989"] = 1                            # strb r3(1) @0x4c8de
        g["ea51"] = 0                            # strb r1(0) @0x4c8ea
        g["ea4d"] = 0                            # strb @0x4c8ee
        g["a3e"] = 0                             # strb @0x4c8f4
        g["a3d"] = 0                             # strb @0x4c8fa
        if sym == 0:                             # AVISO tab invalido
            return out()
        if ids[tab_s] < 0:                       # ldrsh [r6]/bge @0x4c920..26
            return out()
        g["eddc"] = 1                            # @0x4c92e..30
        tail()                                   # bl 0x39b5c/0x3cba0 @0x4c932..38
        g["ptr"] = sym + 0x6A * s8(g["ea51"])    # @0x4c93c..4c
        return out()

    # loop 1: 3 tabs @0x4c94c..9e2 (gate == 1)
    if g["a3b"] == 1:                            # ldrsb/cmp/bne @0x4c950..54
        hit = -1
        for i in range(3):
            if touch_in_box(tx, ty, 0x72 + i * 0x2D, 0x1B, 0x28, 0x28) != 0:
                hit = i
                break
        if hit >= 0:
            g["a3a"] = u8(hit)                   # strb @0x4c982/8c/94
            sym = SYM_BASE[hit]
            g["ea51"] = 0                        # strb @0x4c99e
            g["a3e"] = 0                         # strb @0x4c9a4
            if ids[hit] < 0:                     # ldrsh [r5]/bge @0x4c9a8..ae
                return out()                     # SIN play
            g["eddc"] = 1                        # @0x4c9b2..b6
            tail()                               # @0x4c9b8..be
            g["ptr"] = sym + 0x6A * s8(g["ea51"])    # @0x4c9c2..d0
            return out()

    # rejilla 4x4 @0x4c9e4..ade (A gate 1 / B gate 2)
    ghit = -1
    for i in range(0x10):
        if touch_in_box(tx, ty, (i & 3) * 0x32 + 0x21,
                        (i >> 2) * 0x28 + 0x65, 0x23, 0x23) != 0:
            ghit = i
            break
    if ghit >= 0 and g["a3b"] == 1:              # cmp r2,#1/bne @0x4c9ec..ee
        g["a3e"] = u8(ghit)                      # strb @0x4ca28
        cur = s8(g["ea51"])                      # ldrsb @0x4ca30
        page = cur // 16 if cur >= 0 else -((-cur) // 16)  # trunc @0x4ca32..3a
        g["ea51"] = u8(ghit + page * 16)         # adds/u8 @0x4ca3e..42
        if sym == 0:                             # AVISO tab invalido
            return out()
        if ids[tab_s] < 0:                       # ldrsh/blt @0x4ca50..56
            return out()
        g["ptr"] = sym + 0x6A * s8(g["ea51"])    # @0x4ca58..5c
        g["eddc"] = 1                            # @0x4ca5e..66
        tail()                                   # @0x4ca68..6e
        return out()
    if ghit >= 0 and g["a3b"] == 2:              # cmp r3,#2 @0x4ca80..82
        g["a3d"] = u8(ghit)                      # strb @0x4cab8
        cur = s8(g["ea4d"])                      # ldrsb @0x4cac0
        page = cur // 16 if cur >= 0 else -((-cur) // 16)
        g["ea4d"] = u8(ghit + page * 16)         # @0x4cac2..d2 + 0x4cbd8..dc
        if sid < 0:                              # ldrsh/blt @0x4cca6..aa
            return out()
        g["ptr"] = STASH_BASE + 0x6A * s8(g["ea4d"])    # @0x4ccae..b2
        g["eddc"] = 1                            # via 0x4ca5e..66
        tail()                                   # @0x4ca68..6e
        return out()

    # boton ordenar @0x4cade..fa
    if touch_in_box(tx, ty, 0xA, 0x1B, 0x28, 0x28) != 0:
        sortn, sortp = 1, 1                      # movs r0,#1; bl 0x75b78
        return out()

    # pagina -0x10 @0x4cafc..4cbe
    ry = (sB + 0x78) if pad != 0 else 0x11A      # bl 0x7c090 @0x4cafc
    if touch_in_box(tx, ty, 0xB, ry - 0x14, 0x28, 0x28) != 0:
        if g["a3b"] == 1:                        # cmp/beq @0x4cb72..74
            cur = s8(g["ea51"])                  # ldrb+sxtb @0x4cb7a..7e
            if cur <= 0xF:                       # cmp/bgt @0x4cb80..84
                return out()
            g["ea51"] = u8(cur - 0x10)           # subs/strb @0x4cb86..8c
            if sym == 0:                         # AVISO tab invalido
                return out()
            if ids[tab_s] < 0:                   # ldrsh/blt @0x4cb96..9c
                return out()
            g["eddc"] = 1                        # str r3(1) @0x4cba2
            tail()                               # @0x4cba4..ac
            g["ptr"] = sym + 0x6A * s8(g["ea51"])    # @0x4cbb0..bc
            return out()
        if g["a3b"] != 2:                        # cmp #2/bne @0x4cbc0..c4
            return out()
        cur = s8(g["ea4d"])                      # @0x4cbca..ce
        if cur <= 0xF:
            return out()
        g["ea4d"] = u8(cur - 0x10)               # @0x4cbd6..dc
        if sid < 0:                              # via 0x4cc9a..a6
            return out()
        g["ptr"] = STASH_BASE + 0x6A * s8(g["ea4d"])    # @0x4ccae..b2
        g["eddc"] = 1                            # via 0x4ca5e..66
        tail()
        return out()

    # pagina +0x10 @0x4cbe0..cc74
    ry = (sB + 0x78) if pad != 0 else 0x11A      # bl 0x7c090 @0x4cbe0
    if touch_in_box(tx, ty, 0xD1, ry - 0x14, 0x28, 0x28) != 0:
        if g["a3b"] == 1:                        # cmp r2,#1/bne @0x4cc16..18
            if tab_s == 1:                       # @0x4cc1a..3c
                count = s8(counts[1])
            elif tab_s == 2:
                count = s8(counts[2])
            elif tab_s == 0:
                count = s8(counts[0])
            else:
                count = 0                        # movs r2,#0 @0x4cc2a
            cur = s8(g["ea51"])                  # ldrb+sxtb @0x4cc48..4c
            if cur >= count - 0x10:              # subs/cmp/bge @0x4cc46..52
                return out()
            g["ea51"] = u8(cur + 0x10)           # adds/strb @0x4cc54..5a
            if sym == 0:                         # AVISO tab invalido
                return out()
            if ids[tab_s] < 0:                   # ldrsh/blt @0x4cc64..68
                return out()
            g["eddc"] = 1                        # @0x4cc6a..70
            tail()                               # via b 0x4cba4 @0x4cc72
            g["ptr"] = sym + 0x6A * s8(g["ea51"])    # @0x4cbb0..bc
            return out()
        if g["a3b"] != 2:                        # cmp #2/bne @0x4cc74..76
            return out()
        count = s8(smax)                         # ldrb+sxtb @0x4cc80..86
        cur = s8(g["ea4d"])                      # @0x4cc82..8c
        if cur >= count - 0x10:                  # @0x4cc8a..90
            return out()
        g["ea4d"] = u8(cur + 0x10)               # adds/strb @0x4cc92..98
        if sid < 0:                              # via 0x4cc9a..a6
            return out()
        g["ptr"] = STASH_BASE + 0x6A * s8(g["ea4d"])    # @0x4ccae..b2
        g["eddc"] = 1
        tail()
        return out()

    # boton salir @0x4ccb6..ce4
    if touch_in_box(tx, ty, sW - 0x28, 0, 0x28, 0x28) != 0:
        pstat = 2                                # movs r0,#2; bl 0x32850
        plays.append([1, 0x1B, 0])               # bl 0x68a20 @0x4ccd4..d8
        g["edf1"] = 2                            # movs r2,#2; strb @0x4ccdc..e2
        return out()

    # cola sin hit @0x4cce6..d34
    if g["eddc"] != 1:                           # ldr/cmp/bne @0x4cce6..ee
        return out()
    if g["a3b"] == 2:                            # cmp #2/bne @0x4ccf6..fa
        if sid < 0:                              # ldrsh/blt @0x4cd0c..10
            return out()
    else:
        if sym == 0:                             # AVISO tab invalido
            return out()
        if ids[tab_s] < 0:                       # ldrsh [r6]/blt @0x4cd24..28
            return out()
    biwt, biwta, biwtb = 1, sA + 0xA, 0x1E       # bl 0x45924 @0x4cd32
    return out()


def run_eqkey(status, bkey, kc, a3e, e98b, item_id):
    args = [BIN, "eqkey", str(status), str(bkey), str(kc), str(a3e),
            str(e98b), str(item_id)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (status, bkey, kc, r.stderr)
    return r.stdout


# --------------------------------------- unidad 9: EquipItemTouch @0x36034
# Rejilla 3x3 @0x46052..4610c: i = 0..8, i == 4 SKIPPED (cmp/beq
# @0x46052..54, celda central sin rect). x = (i%3)*0x29 + xoff + 0x3e
# (xoff = (s8)rodata[0x877dc+i+0xc] para i=3..5: bytes ELF 0x777eb..ed =
# 0xe0/0x00/0x20 = -32/0/+32; r7 = word(ELF 0x36178) + 0x46054 = 0x877dc),
# y = (i/3)*0x2c + 0x3c, 0x22 x 0x28 (closePointToRect @0x32fac bl
# 0x460aa). Slot = i (i<=4) o i-1 (i>4) @0x4608a..92.


def run_equiptouch(tx, ty, tstate, a3e, eddc, iid, scrA, scrW):
    args = [BIN, "equiptouch", str(tx), str(ty), str(tstate), str(a3e),
            str(eddc), str(iid), str(scrA), str(scrW)]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (tx, ty, a3e, r.stderr)
    return r.stdout


def mirror_equiptouch(tx, ty, tstate, a3e, eddc, iid, scrA, scrW):
    """Espejo 1:1 de inGameMenuEquipItemTouch @ELF 0x36034. iid se
    inyecta en TODAS las posiciones 0x11e872 + k*0x6a (k = -128..127):
    cualquier ldrsh [base + off] del binario lee iid."""
    gil = 0
    popup = -1
    plays = [0, 0, 0]
    pstat = 0
    biwt = biwta = biwtb = 0
    ptr = 0
    diy2 = 0
    binfo = 0
    out_a3e = a3e
    out_eddc = eddc

    if tstate != 0:                              # readyTouchPress @0x46042..4a
        return {"eddc": eddc, "a3e": a3e, "ptr": 0, "diy2": 0, "binfo": 0,
                "gil": 0, "popup": -1, "pstat": 0, "biwt": 0, "biwta": 0,
                "biwtb": 0, "play": [0, 0, 0]}

    for i in range(9):                           # @0x46052..4610c
        if i == 4:                               # cmp #4; beq 0x46108
            continue
        xoff = 0                                 # str #0 [sp,#8] @0x46056..5a
        if 0 <= i - 3 <= 2:                      # subs/cmp #2/bhi
            xoff = s8((0xE0, 0x00, 0x20)[i - 3])  # ldrb+sxtb @0x46060..68
        rx = (i % 3) * 0x29 + 0x43 + xoff - 5    # muls/adds#0x43/subs#5
        ry = (i // 3) * 0x2c + 0x3c              # div/muls#0x2c/adds#0x3c
        if touch_in_box(tx, ty, rx, ry, 0x22, 0x28) == 0:
            continue                             # beq 0x46108 @0x460ae..b0
        idx = i - 1 if i > 4 else i              # str i / str i-1 @0x4608a..92
        out_a3e = u8(idx)                        # strb @0x460c0
        off = s8(out_a3e) * 0x6A                 # lsls/asrs/muls @0x460c2..ca
        ptr = 0x11E872 + off                     # adds/str @0x460ce..d2
        if iid < 0:                              # ldrsh/bge @0x460d4..d8
            gil = 1                              # bl 0x743b4 @0x460da
            popup = 0x0B                         # movs r0,#0xb; bl 0x39e14
        else:
            out_eddc = 1                         # movs r2,#1; str @0x460e8..ee
            binfo = 0                            # bl 0x39b5c @0x460f0
            diy2 = 0x3E                          # bl 0x3cba0 @0x460f4..f6
            ptr = 0x11E872 + 0x6A * s8(out_a3e)  # ldrsb/muls/adds/str
        plays = [1, 0x1B, 0]                     # b 0x46136: play(0x1b,0)
        return {"eddc": out_eddc, "a3e": out_a3e, "ptr": ptr, "diy2": diy2,
                "binfo": binfo, "gil": gil, "popup": popup, "pstat": pstat,
                "biwt": 0, "biwta": 0, "biwtb": 0, "play": plays}

    # boton salir @0x4610e..32: rect (*(0x1ec190)-0x28, 0, 0x28, 0x28)
    if touch_in_box(tx, ty, scrW - 0x28, 0, 0x28, 0x28) != 0:
        pstat = 4                                # movs r0,#4; bl 0x32850
        # changeInGameMenu(0x1c, 0) @0x3cbb0: caso 0x1c con init=0 hace
        # a3e = *(u8*)0x10e98a, setPopupType(0) y eddc = 0 (ver mirror_change).
        g = st_new([0] * 10)
        g["eddc"] = eddc
        g["a3e"] = a3e
        mirror_change(g, 0x1C, 0, [0] * 10, bytes(0xB0))
        plays = [1, 0x1B, 0]                     # play(0x1b,0) @0x46136..3a
        return {"eddc": g["eddc"], "a3e": g["a3e"], "ptr": ptr,
                "diy2": diy2, "binfo": binfo, "gil": gil,
                "popup": g["popup"], "pstat": pstat, "biwt": 0,
                "biwta": 0, "biwtb": 0, "play": plays}

    # cola sin hit @0x46140..6c: gate eddc==1; id = ldrsh [0x11e872 +
    # 0x6a*(s8)(u8)*0x10ea3e]; id<0 -> return; si no biwTouch2(scrA+0xa,0x1e)
    if eddc != 1:                                # ldr/cmp/bne @0x46144..48
        return {"eddc": eddc, "a3e": a3e, "ptr": 0, "diy2": 0, "binfo": 0,
                "gil": 0, "popup": -1, "pstat": 0, "biwt": 0, "biwta": 0,
                "biwtb": 0, "play": [0, 0, 0]}
    if iid < 0:                                  # ldrsh/blt @0x4615c..60
        return {"eddc": eddc, "a3e": a3e, "ptr": 0, "diy2": 0, "binfo": 0,
                "gil": 0, "popup": -1, "pstat": 0, "biwt": 0, "biwta": 0,
                "biwtb": 0, "play": [0, 0, 0]}
    biwt = 1                                     # bl 0x45924 @0x4616c
    biwta = scrA + 0xA                           # adds #0xa @0x4616a
    biwtb = 0x1E                                 # movs r1,#0x1e @0x46164
    return {"eddc": eddc, "a3e": a3e, "ptr": 0, "diy2": 0, "binfo": 0,
            "gil": 0, "popup": -1, "pstat": 0, "biwt": biwt,
            "biwta": biwta, "biwtb": biwtb, "play": [0, 0, 0]}


# ------------------------------- unidad 11: HandleItemInvenPopup @0x4e4ac
# Dispatcher de popups del inventario. case_uhi @0x7e9a4 con tabla u16
# @ELF 0x3e4be (target = 0x4e4bf + e*2); case_uqi @0x7e990 con tabla u8
# @ELF 0x3e700 (target = 0x4e700 + e*2) para el nextStep del selbtn 3.
# Retorno CONCAT44(local_1c, local_20) = (hi << 32) | lo; la struct
# guarda ademas hp_ret_lo/hp_ret_hi.
HP_KEY_1905, HP_KEY_1907, HP_KEY_1911 = 0x76587, 0x76594, 0x75dc4
HP_KEY_1994, HP_KEY_2003, HP_KEY_2019 = 0x76183, 0x76150, 0x765a1


def s32(v):
    v &= 0xFFFFFFFF
    return v - 0x100000000 if v & 0x80000000 else v


def run_handlepopup(a, s1hex):
    args = [BIN, "handlepopup"] + [str(v) for v in a] + [s1hex]
    r = subprocess.run(args, capture_output=True, text=True)
    assert r.returncode == 0, (a, r.stderr)
    return r.stdout


def _hp_tpl_ok(s1):
    for off, val in TPL_REF:
        f = i16(s1[off] | (s1[off + 1] << 8))
        if val is None:
            b = i16(s1[0] | (s1[1] << 8))
            if f != b:
                return False
        elif f != i16(val):
            return False
    return True


def mirror_handlepopup(a, s1):
    (typ, p2, qkey, selbtn, nextstep, workptr, workw, unitptr, tdb,
     crt92, tmpsize, selidx, mainidx, sockets, full, itemtype, rmvret,
     useret, gems, cnt48, gs, igs, cfm) = a
    g = {
        "ret": [typ, p2], "spty": -1,
        "spi": [0, 0, 0, 0, 0, 0, 0],   # count,a,b,str,c,d,e
        "pty": [0, 0], "pcf": [0, 0],
        "iit": 0, "iik": 0,
        "dpq": 0, "dbp": 0, "qpt": 0, "qpk": 0, "sbt": 0, "gns": 0,
        "git": 0, "gsi": 0,
        "riu": [0, 0, 0, 0, 0], "use": [0, 0, 0, 0, 0], "ppi": [0, 0],
        "dmi": 0, "dlr": 0, "lrt": 0, "lrk": 0, "ddm": 0, "dmt": 0,
        "dmk": 0, "dqs": 0, "qst": 0, "qsk": 0, "dce": 0, "cet": 0,
        "cek": 0, "cps": 0, "cxs": 0, "dis": [0, 0],
        "dcb": 0, "ist": 0, "isk": 0, "gis": 0, "fti": 0, "gmi": 0,
        "gcs": 0, "cfi": 0,
        "ssd": 0, "sgd": [0, 0],
        "st": u8(cfm), "gems": gems, "cnt": u8(cnt48),
        "b8": 0, "b9": 0, "s2": 0,
        "igs": u8(igs), "pstat": 0, "ptr": workptr,
    }
    item = bytes([tdb & 0xFF]) * 0x4000
    wword = u32(workw)                      # word de 32 bits en *(0x10ea58)
    wid = i16(workw & 0xFFFF)               # ldrsh: id = (s16)w

    def spi_set(str_, color, e_):
        g["spi"] = [g["spi"][0] + 1, 0, -1, str_, color, -1, e_]

    if u32(typ) > 0x1c:                     # cmp #0x1c; bhi @0x4e4b4
        g["dbp"] = 1                        # bl 0x3b2d8 @0x4e81c
        return g

    if typ == 0:                            # -> 0x4e4f8
        g["iit"] = 1                        # bl 0x45d14 @0x4e4f8
        g["iik"] = 1                        # bl 0x4543c @0x4e4fc
        # u5/u6 no-ops: bkey=0 (gate @0x45458) y touch[0x10]=1
        # (gate @0x45d4e) -> ninguna mutacion observable.
    elif typ == 4:                          # -> 0x4e66e
        g["dpq"] = 1                        # bl 0x37ab0 @0x4e66e
        g["qpt"] = 1                        # bl 0x37b84 @0x4e672
        g["qpk"] = 1                        # bl 0x3b1f8 @0x4e676
        if qkey != 0 and s8(g["st"]) == 0:  # cmp/bne @0x4e67a + ldrsb
            g["sbt"] = 1                    # bl 0x39b8c @0x4e68e
            if selbtn == 3:                 # cmp #3 beq @0x4e692
                g["gns"] = 1                # bl 0x377e8 @0x4e6f2
                if u32(nextstep) <= 8:      # cmp #8; bhi @0x4e6f6
                    if nextstep == 0:       # e=0x26 -> 0x4e74c
                        if wword != 0:      # cmp/beq @0x4e752
                            g["use"] = [1, wid, u32(unitptr), -1, useret]
                                                        # bl 0x73150;
                                                        # r2=-1 rsbs
                            if useret == 0:             # cmp/bne @0x4e76a
                                g["ret"] = [-1, 1]
                                spi_set(HP_KEY_1994, 0xF03300, 1)
                    elif nextstep <= 3:     # e=0x90 -> epilogo
                        pass
                    elif nextstep <= 7:     # 4..7 -> 0x4e70a..32
                        g["spty"] = 5       # movs #5; bl 0x39e14
                        g["pty"] = [1, nextstep - 3]  # movs r0,1..4
                        g["pcf"] = [1, 0]   # movs #0; bl 0x37c00
                    elif nextstep == 8:     # e=0x1e -> 0x4e73c
                        if wword != 0:      # cmp/beq @0x4e742
                            g["ppi"] = [1, s32(wword)]  # bl 0x769dc
            elif selbtn == 0x11:            # cmp/bne @0x4e696
                if wword != 0:              # cmp/beq @0x4e7ea
                    tb = item[wid * 9]      # lsls#3/adds/ldrb @0x4e7f4
                    if s8(tb) == 0x12:      # lsls/asrs/cmp @0x4e7fc
                        g["cps"] = 1        # bl 0x3b7d0 @0x4e80a
                    elif s8(tb) == 0x1e and wid == 0x315:  # pool 0x3e82c
                        g["cxs"] = 1        # bl 0x3b754 @0x4e816
            elif selbtn == 1:               # camino case 1 @0x4e6a2
                g["git"] = 1                # bl 0x72930 @0x4e6ae
                if itemtype == 0:           # cmp/bne @0x4e6b2
                    g["gsi"] = 1            # bl 0x730d4; arg (s8)0x10ea51
                    sort = s8(0x42)         # stub gsi devuelve 0x42
                else:
                    sort = 0                # (s8)0x10ea50 (driver: 0)
                g["riu"] = [1, wid, 1, sort, rmvret]  # bl 0x72f88; r1=1
                if rmvret != 0:             # cmp/bne @0x4e6da
                    g["ret"] = [-1, 1]
                    spi_set(HP_KEY_1911, 0xFFF9D7, 1)
    elif typ == 5:                          # -> 0x4e5d2
        g["dmi"] = 1                        # bl 0x3ba70
    elif typ == 0xa:                        # -> 0x4e5d8
        g["dlr"] = 1                        # bl 0x37f50
        g["lrt"] = 1                        # bl 0x3af78
        g["lrk"] = 1                        # bl 0x3b050
    elif typ == 0xc:                        # -> 0x4e510
        g["ddm"] = 1                        # bl 0x38ad8
        g["dmt"] = 1                        # bl 0x3c770
        g["dmk"] = 1                        # bl 0x3c5e0
    elif typ == 0xd:                        # -> 0x4e502
        g["dqs"] = 1                        # bl 0x4e324
        g["qst"] = 1                        # bl 0x3aa58
        g["qsk"] = 1                        # bl 0x3a874
    elif typ == 0x10:                       # -> 0x4e51e
        g["dce"] = 1                        # bl 0x38078
        g["cet"] = 1                        # bl 0x3ad0c
        g["cek"] = 1                        # bl 0x3ae4c
    elif typ in (0x11, 0x12):               # -> 0x4e52c
        base = 0x11e872 if (typ == 0x11 and s8(crt92) == 1) else 0x123b4a
                                                # pool 0x3e788/0x3e78c
        g["dis"] = [1, base]                # bl 0x4221c @0x4e546
        g["dcb"] = 1                        # bl 0x70bdc @0x4e54a
        g["ist"] = 1                        # bl 0x3dc50 @0x4e54e
        g["isk"] = 1                        # bl 0x3db30 @0x4e552
        if s8(tmpsize) > 0:                 # ldrsb cmp/bgt @0x4e556
            g["gis"] = 1                    # bl 0x38324 @0x4e566
            if selidx >= 0:                 # cmp/bge @0x4e56a
                g["fti"] = 1                # bl 0x738dc @0x4e572
                if typ == 0x11:             # cmp/bne @0x4e578
                    str_, spc4, color = HP_KEY_1905, 4, 0xFFF9D7
                else:                       # @0x4e582..c2
                    g["gmi"] = 1            # bl 0x38334
                    rec = mainidx * 0x6a + 0x123b4a  # muls/adds @0x4e586
                    g["gcs"] = 1            # bl 0x7436c (r0 = rec)
                    g["cfi"] = 1            # bl 0x75074 (a1 = 0xa1<<2)
                    if full != 2:           # cmp/bne @0x4e5a0
                        str_, spc4, color = HP_KEY_2003, 1, 0xF03300
                    else:
                        str_, spc4, color = HP_KEY_1907, 4, 0xFFF9D7
                g["ret"] = [-1, spc4]       # str [sp]/[sp,#4]
                spi_set(str_, color, spc4)  # bl 0x3b334 @0x4e5b4/63a
                g["st"] = 0                 # strb #0 @0x4e5be
    elif typ in (0x1b, 0x1c):               # -> 0x4e5e6
        g["dpq"] = 1                        # bl 0x37ab0 @0x4e5e6
        g["qpt"] = 1                        # bl 0x37b84 @0x4e5ea
        g["qpk"] = 1                        # bl 0x3b1f8 @0x4e5ee
        if qkey != 0 and s8(g["st"]) == 0:  # cmp/bne + ldrsb @0x4e5f2..602
            if typ == 0x1b:                 # cmp r6,#0x1b @0x4e606
                g["gems"] = s32(gems - 9)   # ldr/subs/str @0x4e60a
                g["cnt"] = u8(cnt48 + 0x10)  # ldrb/adds/strb @0x4e614
                g["ssd"] = 1                # bl 0x5cf18 @0x4e61e
                g["sgd"] = [1, s32(gems - 9)]  # bl 0x5cf0c @0x4e624
                g["ret"] = [-1, 1]
                spi_set(HP_KEY_2019, 0xFFF9D7, 1)
            else:                           # 0x1c @0x4e640..66c
                g["b8"] = u8(gs)            # strb *(int*)0x106758 @0x4e64c
                g["b9"] = u8(igs)           # strb 0x10ea41 @0x4e658
                g["pstat"] = 4              # setGamePlayStatus @0x32850
                # change(0x22,1) @0x4e65e: set_select_index(0) + box/btn
                # + template_check(s1); fallo -> pendings (pstat = 1).
                if not _hp_tpl_ok(s1):
                    g["pstat"] = 1
                g["igs"] = 0x22
                g["s2"] = 1                 # strb #1 @0x10e988 @0x4e66c
    return g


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

    # 10) unidad 4: inGameMenuEquipItemKey @0x4571c (ELF 0x3571c)
    #     status 1 -> biw; status != 0/2 -> nada; bkey 0 -> nada.
    EQKEY = [
        # status 1: buttonInfoWindowKey y fuera
        (1, 1, -1, 3, 0, 10),
        (1, 0, 0x30, 5, 2, -1),
        # status != 0/2: sin efecto (eddc intacto)
        (3, 1, -3, 3, 0, 10),
        (-1, 1, 0x23, 0, 1, 0),
        # bkey 0: sin efecto
        (0, 0, -5, 2, 0, -1),
        (2, 0, 0x34, 7, 1, 5),
        # 0x23: toggle e98b (2 -> 0; 0/1 -> +1)
        (0, 1, 0x23, 4, 2, 5),
        (0, 1, 0x23, 4, 0, 5),
        (0, 1, 0x23, 4, 1, 5),
        # -3/0x34 up: mascaras 0xE0/0x18/0x07 + fuera de rango
        (0, 1, -3, 0, 0, 5),      # 0 -> 2
        (0, 1, 0x34, 1, 0, 5),    # 1 -> 0
        (0, 1, -3, 2, 0, 5),      # 2 -> 1
        (0, 1, -3, 3, 0, 5),      # 3 -> 4 (quirk sbcs)
        (0, 1, -3, 4, 0, 5),      # 4 -> 3 (quirk sbcs)
        (0, 1, -3, 5, 0, 5),      # 5 -> 7
        (0, 1, -3, 6, 0, 5),      # 6 -> 5
        (0, 1, -3, 7, 0, 5),      # 7 -> 6
        (0, 1, 0x34, 8, 0, 5),    # >7: sin efecto
        (0, 1, 0x34, 0x83, 0, 5), # (s8)-125 -> (1<<sel) & 0xE0 == 0...
        # -4/0x36 down: mascaras + fuera de rango
        (0, 1, -4, 0, 0, 5),      # 0 -> 1
        (0, 1, 0x36, 1, 0, 5),    # 1 -> 2
        (0, 1, -4, 2, 0, 5),      # 2 -> 0
        (0, 1, -4, 3, 0, 5),      # 3 -> 4 (quirk sbcs)
        (0, 1, 0x36, 4, 0, 5),    # 4 -> 3 (quirk sbcs)
        (0, 1, -4, 5, 0, 5),      # 5 -> 6
        (0, 1, -4, 6, 0, 5),      # 6 -> 7
        (0, 1, -4, 7, 0, 5),      # 7 -> 5
        (0, 1, 0x36, 9, 0, 5),    # >7: sin efecto
        # -1/0x32 jt1
        (0, 1, -1, 0, 0, 5),      # 0 -> 5
        (0, 1, 0x32, 1, 0, 5),    # 1 -> 6
        (0, 1, -1, 2, 0, 5),      # 2 -> 7
        (0, 1, 0x32, 3, 0, 5),    # 3 -> 0
        (0, 1, -1, 4, 0, 5),      # 4 -> 2
        (0, 1, 0x32, 5, 0, 5),    # 5 -> 3
        (0, 1, -1, 6, 0, 5),      # 6 -> 1
        (0, 1, 0x32, 7, 0, 5),    # 7 -> 4
        (0, 1, -1, 200, 0, 5),    # >7: sin efecto
        # -2/0x38 jt2
        (0, 1, -2, 0, 0, 5),      # 0 -> 3
        (0, 1, 0x38, 1, 0, 5),    # 1 -> 6
        (0, 1, -2, 2, 0, 5),      # 2 -> 4
        (0, 1, 0x38, 3, 0, 5),    # 3 -> 5
        (0, 1, -2, 4, 0, 5),      # 4 -> 7
        (0, 1, 0x38, 5, 0, 5),    # 5 -> 0
        (0, 1, -2, 6, 0, 5),      # 6 -> 1
        (0, 1, 0x38, 7, 0, 5),    # 7 -> 2
        (0, 1, 0x38, 0xFF, 0, 5), # >7: sin efecto
        # -5/0x35 select: id < 0 -> getItemList + popup 0xb; id >= 0 ->
        # eddc=1, binfo=0, diysy=0x3e, ptr = 0x11e872 + (s8)a3e*0x6a
        (0, 1, -5, 2, 0, -1),
        (0, 1, 0x35, 2, 0, -32768),   # (s16)0x8000 < 0
        (0, 1, -5, 4, 0, 123),
        (0, 1, 0x35, 0, 0, 778),
        (0, 1, -5, 0x84, 0, 50),      # (s8)-124 -> offset negativo
        (0, 1, -5, 7, 0, -2),
        # -0x10/0x30: change(0x1c) + play(0x1c,0)
        (0, 1, -0x10, 3, 0, 5),
        (0, 1, 0x30, 3, 0, 5),
        # default: sin efecto
        (0, 1, 1, 3, 0, 5),
        (0, 1, 0x33, 3, 0, 5),
        (0, 1, -6, 3, 0, 5),
        (0, 1, 0x31, 3, 0, 5),
    ]
    for case in EQKEY:
        status, bkey, kc, a3e, e98b, item_id = case
        got = parse(run_eqkey(status, bkey, kc, a3e, e98b, item_id))
        exp = mirror_eqkey(status, bkey, kc, a3e, e98b, item_id)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # ---------------- unidad 5: inGameMenuItemInvenKey @0x3543c
    C50 = (0x50, 0x20, 0x60)          # uvar5: tab0 0x14, tab1 8, tab2 0x18
    CNEG = (0xFF, 0x83, 0x00)         # counts s8 -1/-125/0 (div trunc)
    IDP = (5, -7, 9)                  # ids por pagina (uno < 0)
    IIKEY = [
        # gates
        (1, 1, -3, 0, 1, 3, C50, (5, -7, 9)),
        (3, 1, -3, 0, 1, 3, C50, (5, -7, 9)),
        (0, 0, -3, 0, 1, 3, C50, (5, -7, 9)),
        (2, 1, 0x2A, 0, 1, 0x20, C50, (5, -7, 9)),
        # cursor -1 (up1): tab0 limit1 = 4
        (0, 1, -3, 0, 1, 0, C50, (5, -7, 9)),
        (0, 1, -3, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, -3, 0, 1, 0x80, C50, (5, -7, 9)),
        (0, 1, 0x34, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, -3, 0, 0, 3, C50, (5, -7, 9)),
        # cursor +1 (down1)
        (0, 1, -4, 0, 1, 4, C50, (5, -7, 9)),
        (0, 1, -4, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, -4, 0, 1, 0xFF, C50, (5, -7, 9)),
        (0, 1, 0x36, 0, 1, 3, C50, (5, -7, 9)),
        # cursor -4 (up4): tab0
        (0, 1, -1, 0, 1, 5, C50, (5, -7, 9)),
        (0, 1, -1, 0, 1, 4, C50, (5, -7, 9)),
        (0, 1, -1, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, 0x32, 0, 1, 5, C50, (5, -7, 9)),
        # cursor +4 (down4): tab0 limit4 = 1
        (0, 1, -2, 0, 1, 0, C50, (5, -7, 9)),
        (0, 1, -2, 0, 1, 1, C50, (5, -7, 9)),
        (0, 1, -2, 0, 1, 2, C50, (5, -7, 9)),
        (0, 1, 0x38, 0, 1, 0, C50, (5, -7, 9)),
        # limites por tab: tab1 count 0x20 (limit1 = 1, limit4 = -2)
        (0, 1, -4, 1, 1, 0, C50, (5, -7, 9)),
        (0, 1, -2, 1, 1, 0, C50, (5, -7, 9)),
        (0, 1, -1, 1, 1, 5, C50, (5, -7, 9)),
        # tab2 count 0x60 (limit1 = 5, limit4 = 2)
        (0, 1, -4, 2, 1, 5, C50, (5, -7, 9)),
        (0, 1, -4, 2, 1, 4, C50, (5, -7, 9)),
        (0, 1, -2, 2, 1, 1, C50, (5, -7, 9)),
        (0, 1, -2, 2, 1, 2, C50, (5, -7, 9)),
        # counts negativos: div trunc + shift aritmetico
        (0, 1, -4, 1, 1, 0, CNEG, (5, -7, 9)),
        (0, 1, -2, 1, 1, 0, CNEG, (5, -7, 9)),
        (0, 1, -3, 0, 1, 0x84, CNEG, (5, -7, 9)),
        (0, 1, -3, 0, 1, 0x85, CNEG, (5, -7, 9)),
        # select (-5/0x35): id >= 0 / id < 0 / por tab
        (0, 1, -5, 0, 1, 0, C50, (5, -7, 9)),
        (0, 1, 0x35, 0, 1, 0, C50, (-7, 5, 9)),
        (0, 1, -5, 1, 1, 2, C50, (5, 0x123, 9)),
        (0, 1, -5, 2, 1, 7, C50, (5, -7, 0x2AA)),
        (0, 1, -5, 0, 1, 3, C50, (0x2AA, -7, 9)),
        (0, 1, -5, 0, 0, 0, C50, (5, -7, 9)),
        (0, 1, -5, 0x55, 1, 0, C50, (5, -7, 9)),
        # pagina -0x10 (kc 0x2a, sin gate)
        (0, 1, 0x2A, 0, 0, 0x20, C50, (5, -7, 9)),
        (0, 1, 0x2A, 0, 1, 0x10, C50, (5, -7, 9)),
        (0, 1, 0x2A, 0, 1, 0x0F, C50, (5, -7, 9)),
        (0, 1, 0x2A, 0, 1, 0x90, C50, (5, -7, 9)),
        # pagina +0x10 (kc 0x23, sin gate)
        (0, 1, 0x23, 0, 1, 0, C50, (5, -7, 9)),
        (0, 1, 0x23, 0, 1, 0x3F, C50, (5, -7, 9)),
        (0, 1, 0x23, 0, 1, 0x40, C50, (5, -7, 9)),
        (0, 1, 0x23, 0, 1, 0xFF, C50, (5, -7, 9)),
        (0, 1, 0x23, 0x55, 1, 0, C50, (5, -7, 9)),
        (0, 1, 0x23, 0x55, 1, 0x80, C50, (5, -7, 9)),
        (0, 1, 0x23, 0x55, 1, 0xFF, C50, (5, -7, 9)),
        # ciclo de tab (kc 0x33, sin gate)
        (0, 1, 0x33, 0, 1, 7, C50, (5, -7, 9)),
        (0, 1, 0x33, 1, 1, 7, C50, (5, -7, 9)),
        (0, 1, 0x33, 2, 1, 7, C50, (5, -7, 9)),
        (0, 1, 0x33, 0x55, 1, 7, C50, (5, -7, 9)),
        (0, 1, 0x33, 0x80, 1, 0, C50, (5, -7, 9)),
        # sort (kc 0x31, sin gate)
        (0, 1, 0x31, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, 0x31, 2, 0, 0, C50, (5, -7, 9)),
        # change de pantalla (-0x10/0x30) con gate
        (0, 1, -0x10, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, 0x30, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, 0x30, 0, 0, 3, C50, (5, -7, 9)),
        (0, 1, 0x30, 0x55, 1, 3, C50, (5, -7, 9)),
        # default: sin efecto
        (0, 1, 1, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, 0x37, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, -6, 0, 1, 3, C50, (5, -7, 9)),
        (0, 1, 0x39, 0, 1, 3, C50, (5, -7, 9)),
    ]
    for case in IIKEY:
        status, bkey, kc, tab, a3b, a51, counts, ids = case
        got = parse(run_iikey(status, bkey, kc, tab, a3b, a51, counts, ids))
        exp = mirror_iikey(status, bkey, kc, tab, a3b, a51, counts, ids)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # ---------------- unidad 6: inGameMenuItemInvenTouch @0x35d14
    #    rects: tabs (0x72+i*0x2d, 0x1b, 0x28, 0x28); sort (0xa, 0x1b);
    #    celdas ((i&3)*0x32+0x21, (i>>2)*0x28+0x65, 0x23, 0x23);
    #    paginas (0xb/0xd1, ry-0x14, 0x28, 0x28) con ry = 0x11a o
    #    sB+0x78 (pad); salir (sW-0x24, sB-(sH>>1)+4, 0x1f, 0x1f).
    IITOUCH = [
        # estado del touch != 0: sin efecto (gate @0x45d4a..52)
        (0x86, 0x2F, 1, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x1E, 0x2F, 0x80, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        # loop 1 tabs: hit tab0/1/2, bordes inclusive, id<0 por tab, fuera
        (0x86, 0x2F, 0, 0, 1, 3, 0x55, 0, 480, 320, 480, 320, C50, IDP),
        (0x72, 0x1B, 0, 0, 5, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x9A, 0x43, 0, 0, 2, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0xB3, 0x2F, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0xE0, 0x2F, 0, 0, 1, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x86, 0x2F, 0, 0, 1, 3, 5, 2, 480, 320, 480, 320, C50,
         (-7, 5, 9)),
        (0xB3, 0x2F, 0, 0, 1, 3, 5, 2, 480, 320, 480, 320, C50,
         (5, -7, 9)),
        (0xE0, 0x2F, 0, 0, 1, 3, 5, 2, 480, 320, 480, 320, C50,
         (5, -7, -32768)),
        (0x71, 0x2F, 0, 0, 1, 3, 5, 0, 480, 320, 480, 320, C50, IDP),
        (0x86, 0x1A, 0, 0, 1, 3, 5, 0, 480, 320, 480, 320, C50, IDP),
        (0x9B, 0x2F, 0, 0, 1, 3, 5, 0, 480, 320, 480, 320, C50, IDP),
        # sort: hit, bordes, fuera
        (0x1E, 0x2F, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0xA, 0x1B, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x32, 0x43, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x33, 0x2F, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        # grid: celdas 0/5/15, page wrap de a51 (0xFF/0x80), gate a3b,
        # id<0, tab invalido, fuera
        (0x32, 0x76, 0, 0, 0, 1, 0x24, 0, 480, 320, 480, 320, C50, IDP),
        (0x64, 0x9E, 0, 0, 1, 1, 0x24, 0, 480, 320, 480, 320, C50, IDP),
        (0x128, 0xF2, 0, 0, 2, 1, 0x24, 0, 480, 320, 480, 320, C50, IDP),
        (0x21, 0x65, 0, 0, 0, 1, 0xFF, 0, 480, 320, 480, 320, C50, IDP),
        (0x44, 0x88, 0, 0, 0, 1, 0x80, 0, 480, 320, 480, 320, C50, IDP),
        (0x32, 0x76, 0, 0, 0, 0, 0x24, 0, 480, 320, 480, 320, C50, IDP),
        (0x32, 0x76, 0, 0, 0, 2, 0x24, 0, 480, 320, 480, 320, C50, IDP),
        (0x32, 0x76, 0, 0, 0, 1, 0x24, 0, 480, 320, 480, 320, C50,
         (-7, 5, 9)),
        (0x32, 0x76, 0, 0, 0x55, 1, 0x24, 0, 480, 320, 480, 320, C50,
         IDP),
        (0x21, 0x64, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x20, 0x76, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        # pagina -0x10: no-pad y pad, cur <= 0xF, bordes, id<0, inválido
        (0x1F, 0x11A, 0, 0, 0, 1, 0x20, 0, 480, 320, 480, 320, C50, IDP),
        (0xB, 0x106, 0, 0, 0, 1, 0x20, 0, 480, 320, 480, 320, C50, IDP),
        (0x33, 0x12E, 0, 0, 0, 1, 0x20, 0, 480, 320, 480, 320, C50, IDP),
        (0x1F, 0x11A, 0, 0, 0, 1, 0x0F, 0, 480, 320, 480, 320, C50, IDP),
        (0x1F, 0x11A, 0, 0, 0, 1, 0x90, 0, 480, 320, 480, 320, C50, IDP),
        (0x1F, 0x1A8, 0, 1, 0, 1, 0x20, 0, 480, 320, 480, 320, C50, IDP),
        (0x1F, 0x11A, 0, 0, 0, 1, 0x20, 0, 480, 320, 480, 320, C50,
         (-7, 5, 9)),
        (0x1F, 0x11A, 0, 0, 0x55, 1, 0x20, 0, 480, 320, 480, 320, C50,
         IDP),
        (0x1F, 0x12F, 0, 0, 0, 1, 0x20, 0, 480, 320, 480, 320, C50, IDP),
        # pagina +0x10: counts por tab, limites exactos, CNEG, invalido, pad
        (0xE5, 0x11A, 0, 0, 0, 1, 0, 0, 480, 320, 480, 320, C50, IDP),
        (0xE5, 0x11A, 0, 0, 0, 1, 0x3F, 0, 480, 320, 480, 320, C50, IDP),
        (0xE5, 0x11A, 0, 0, 0, 1, 0x40, 0, 480, 320, 480, 320, C50, IDP),
        (0xE5, 0x11A, 0, 0, 1, 1, 0x0F, 0, 480, 320, 480, 320, C50, IDP),
        (0xE5, 0x11A, 0, 0, 1, 1, 0x10, 0, 480, 320, 480, 320, C50, IDP),
        (0xE5, 0x11A, 0, 0, 2, 1, 0x4F, 0, 480, 320, 480, 320, C50, IDP),
        (0xE5, 0x11A, 0, 0, 0, 1, 0x80, 0, 480, 320, 480, 320, CNEG,
         IDP),
        (0xE5, 0x11A, 0, 0, 0x55, 1, 0x80, 0, 480, 320, 480, 320, C50,
         IDP),
        (0xE5, 0x11A, 0, 0, 0, 1, 0x80, 0, 480, 320, 480, 320, C50,
         (-7, 5, 9)),
        (0xE5, 0x1A8, 0, 1, 0, 1, 0, 0, 480, 320, 480, 320, C50, IDP),
        (0xD1, 0x106, 0, 0, 0, 1, 0, 0, 480, 320, 480, 320, C50, IDP),
        (0xF9, 0x12E, 0, 0, 0, 1, 0, 0, 480, 320, 480, 320, C50, IDP),
        # boton salir: hit, bordes, fuera, con pantalla distinta
        (0x1D7, 0xB3, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50, IDP),
        (0x1C8, 0xA4, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50, IDP),
        (0x1E7, 0xC3, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50, IDP),
        (0x1C7, 0xB3, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50, IDP),
        (0x1D7, 0xC4, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50, IDP),
        (0x137, 0x8B, 0, 0, 0, 1, 3, 1, 480, 320, 320, 240, C50, IDP),
        (0x128, 0x7C, 0, 0, 0, 1, 3, 1, 480, 320, 320, 240, C50, IDP),
        (0x1D7, 0xB3, 0, 0, 0, 0, 3, 1, 480, 320, 480, 320, C50, IDP),
        # cola sin hit: eddc==1 + id>=0 -> biwt; eddc 0/2, id<0, inválido
        (0x200, 0x140, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50, IDP),
        (0x200, 0x140, 0, 0, 0, 1, 3, 0, 480, 320, 480, 320, C50, IDP),
        (0x200, 0x140, 0, 0, 0, 1, 3, 2, 480, 320, 480, 320, C50, IDP),
        (0x200, 0x140, 0, 0, 0, 1, 3, 1, 480, 320, 480, 320, C50,
         (-7, 5, 9)),
        (0x200, 0x140, 0, 0, 0x55, 1, 3, 1, 480, 320, 480, 320, C50,
         IDP),
        (0x200, 0x140, 0, 0, 0, 1, 0x80, 1, 480, 320, 480, 320, C50,
         IDP),
    ]
    for case in IITOUCH:
        (tx, ty, tstate, pad, tab, a3b, a51, eddc, sA, sB, sW, sH,
         counts, ids) = case
        got = parse(run_iitouch(tx, ty, tstate, pad, tab, a3b, a51, eddc,
                                sA, sB, sW, sH, counts, ids))
        exp = mirror_iitouch(tx, ty, tstate, pad, tab, a3b, a51, eddc,
                             sA, sB, sW, sH, counts, ids)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # ------------------- unidad 7: inGameMenuStashKey @0x2c3a4
    # (status, bkey, kc, tab, a3b, a51, a4d, e989, counts, smax, ids, sid)
    SIDOK = 12
    SNEG = -3
    SC87 = (0x50, 0x20, 0x87)         # tab2 (s8)-121: uvar2 = -30
    STASHKEY = [
        # gates: status 1 -> biw; status 3 -> nada; bkey 0 -> nada
        (1, 1, -3, 0, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (3, 1, -3, 0, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (0, 0, -3, 0, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (2, 1, 0x39, 1, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        # salida 0x30/-0x10: ceros + gpstat 1 + pstat 2 + play(0x1c,0)
        (0, 1, 0x30, 1, 2, 5, 7, 1, C50, 40, IDP, SIDOK),
        (0, 1, -0x10, 2, 1, 0xF4, 0x80, 0, C50, 40, IDP, SIDOK),
        (2, 1, 0x30, 0x55, 2, 3, 4, 0x80, C50, 40, IDP, SIDOK),
        # cursor -1 (-3/0x34): sel1 bordes 0/0x80, sel2, sel 0/3
        (0, 1, -3, 0, 1, 0, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -3, 0, 1, 3, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -3, 0, 1, 0x80, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -3, 0, 1, 0xFB, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x34, 1, 2, 5, 0, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x34, 1, 2, 5, 0x81, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x34, 1, 2, 5, 0x88, 0, C50, 40, IDP, SIDOK),
        (0, 1, -3, 0, 0, 3, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -3, 0, 3, 3, 5, 0, C50, 40, IDP, SIDOK),
        # cursor -4 (-1/0x32): (s8)cur > 3, cur 3/4/0x84, epilogo neg
        (0, 1, -1, 0, 1, 3, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -1, 0, 1, 4, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -1, 0, 1, 0x84, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x32, 1, 2, 5, 7, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x32, 1, 2, 5, 3, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x32, 1, 2, 5, 0x90, 0, C50, 40, IDP, SIDOK),
        (0, 1, -1, 0, 2, 3, 5, 0, C50, 40, IDP, SIDOK),
        # cursor +1 (-4/0x36): limites A = uvar2*4-1 por tab, CNEG, B
        (0, 1, -4, 0, 1, 0x4E, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -4, 0, 1, 0x4F, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x36, 1, 1, 0x1E, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x36, 2, 1, 0x4F, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -4, 0, 1, 0xFE, 5, 0, CNEG, 40, IDP, SIDOK),
        (0, 1, -4, 1, 1, 0x80, 5, 0, CNEG, 40, IDP, SIDOK),
        (0, 1, -4, 2, 2, 0x62, 5, 0, C50, 100, IDP, SIDOK),
        (0, 1, -4, 2, 2, 0x63, 5, 0, C50, 100, IDP, SIDOK),
        (0, 1, -4, 2, 2, 0xFE, 5, 0, C50, 0xFF, IDP, SIDOK),
        (0, 1, 0x36, 0, 2, 5, 5, 0, C50, 8, IDP, SIDOK),
        (0, 1, 0x36, 0x55, 2, 5, 5, 0, C50, 40, IDP, SIDOK),
        # cursor +4 (-2/0x38): limites A = uvar2*4-4, B = (s8)smax-4
        (0, 1, -2, 0, 1, 0x48, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -2, 0, 1, 0x4C, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x38, 1, 1, 0x18, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x38, 2, 1, 0x1C, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -2, 0, 1, 0x80, 5, 0, SC87, 40, IDP, SIDOK),
        (0, 1, -2, 2, 1, 0x18, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -2, 2, 2, 0x5C, 5, 0, C50, 100, IDP, SIDOK),
        (0, 1, -2, 2, 2, 0x60, 5, 0, C50, 100, IDP, SIDOK),
        (0, 1, -2, 2, 2, 0xF8, 5, 0, C50, 0, IDP, SIDOK),
        (0, 1, -2, 2, 2, 0xFE, 5, 0, C50, 3, IDP, SIDOK),
        (0, 1, 0x38, 0, 2, 5, 5, 0, C50, 40, IDP, SIDOK),
        # select (-5/0x35): A ok/id<0/tab invalido/cur neg; B ok/sid<0/
        # sel 0/3
        (0, 1, -5, 0, 1, 2, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -5, 1, 1, 3, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x35, 2, 1, 5, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x35, 0x55, 1, 2, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -5, 0, 1, 0x80, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, -5, 0, 2, 5, 7, 0, C50, 40, IDP, SIDOK),
        (0, 1, -5, 0, 2, 5, 0x80, 0, C50, 40, IDP, SNEG),
        (0, 1, -5, 0, 0, 5, 7, 0, C50, 40, IDP, SIDOK),
        (0, 1, -5, 0, 3, 5, 7, 0, C50, 40, IDP, SIDOK),
        # sort 0x31: r0 = 1
        (0, 1, 0x31, 0, 1, 3, 5, 0, C50, 40, IDP, SIDOK),
        (2, 1, 0x31, 0x55, 2, 3, 5, 1, C50, 40, IDP, SIDOK),
        # ciclo tab 0x33: gate e989, tab 0/1/2/invalido
        (0, 1, 0x33, 0, 1, 3, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x33, 0, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (0, 1, 0x33, 1, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (0, 1, 0x33, 2, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (0, 1, 0x33, 0x55, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
        (0, 1, 0x33, 2, 2, 3, 5, 0x55, C50, 40, IDP, SIDOK),
        # toggle 0x39: e989 0->1 (a3b=1), 1->0 (a3b=2), 0x80->0
        (0, 1, 0x39, 0, 1, 3, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x39, 0, 2, 3, 5, 1, C50, 40, IDP, SIDOK),
        (0, 1, 0x39, 0, 1, 3, 5, 0x80, C50, 40, IDP, SIDOK),
        # pagina +0x10 (0x23): counts por tab, limites exactos, CNEG,
        # invalido, B, sel 0
        (0, 1, 0x23, 0, 1, 0x3F, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x23, 0, 1, 0x40, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x23, 1, 1, 0x0F, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x23, 1, 1, 0x10, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x23, 2, 1, 0x4F, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x23, 0, 1, 0x80, 5, 0, CNEG, 40, IDP, SIDOK),
        (0, 1, 0x23, 0x55, 1, 0x80, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x23, 0, 2, 0x4F, 5, 0, C50, 0x60, IDP, SIDOK),
        (0, 1, 0x23, 0, 2, 0x50, 5, 0, C50, 0x60, IDP, SIDOK),
        (0, 1, 0x23, 0, 2, 0x80, 5, 0, C50, 0, IDP, SIDOK),
        (0, 1, 0x23, 0, 0, 5, 5, 0, C50, 40, IDP, SIDOK),
        # pagina -0x10 (0x2a): cur 0x10/0xF/0x80, B, sel 0
        (0, 1, 0x2A, 0, 1, 0x10, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x2A, 0, 1, 0x0F, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x2A, 0, 1, 0x80, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x2A, 1, 2, 0x20, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x2A, 1, 2, 0x11, 5, 0, C50, 40, IDP, SIDOK),
        (0, 1, 0x2A, 0, 0, 5, 5, 0, C50, 40, IDP, SIDOK),
        # kc fuera del dispatcher (0x40): sin efecto
        (0, 1, 0x40, 0, 1, 3, 5, 1, C50, 40, IDP, SIDOK),
    ]
    for case in STASHKEY:
        (status, bkey, kc, tab, a3b, a51, a4d, e989, counts, smax,
         ids, sid) = case
        got = parse(run_stashkey(status, bkey, kc, tab, a3b, a51, a4d,
                                 e989, counts, smax, ids, sid))
        exp = mirror_stashkey(status, bkey, kc, tab, a3b, a51, a4d,
                              e989, counts, smax, ids, sid)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1


    # ---------------- unidad 8: inGameMenuStashTouch @0x3c808
    SA, SB, SW = 480, 320, 480        # *(0x1ec188)/(*(0x1ec184))/(*(0x1ec190))
    STASHTOUCH = [
        # tstate != 0: sin efecto
        (450, 10, 1, 0, 0, 1, 3, 5, 0, 0, 0, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (40, 110, 0x55, 0, 0, 1, 3, 5, 0, 0, 0, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # boton stash (450,10): sid ok/sid<0/e989 1->0/cursors con valores/
        # bordes del rect
        (450, 10, 0, 0, 1, 1, 3, 5, 7, 9, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (450, 10, 0, 0, 1, 1, 0x80, 0xF4, 0, 0, 0, 2, SA, SB, SW, C50, 40,
         IDP, SNEG),
        (450, 10, 0, 1, 0x55, 2, 5, 5, 5, 5, 0x80, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (426, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (475, 10, 0, 0, 0, 1, 3, 5, 0, 0, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # boton lista A (500,10): tab ok/id<0 (tab1)/tab invalido/borde
        (500, 10, 0, 0, 0, 2, 7, 5, 1, 1, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (500, 10, 0, 0, 1, 2, 7, 5, 1, 1, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (500, 10, 0, 0, 0x55, 2, 7, 5, 1, 1, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (486, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # loop tabs (gate 1): tab 0/1/2; tab1 id<0; tab invalido; gate 2
        # skip; borde y0
        (130, 40, 0, 0, 1, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (170, 40, 0, 0, 2, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 40, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (170, 40, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (130, 40, 0, 0, 0x55, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (130, 40, 0, 0, 0, 2, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (130, 27, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # rejilla A (gate 1): celdas 0/5/15, page +16, id<0, tab invalido,
        # cur 0x80, gate 2 -> rejilla B
        (40, 110, 0, 0, 0, 1, 0, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (100, 160, 0, 0, 0, 1, 0x13, 5, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (200, 240, 0, 0, 2, 1, 0x24, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (40, 110, 0, 0, 1, 1, 0, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (40, 110, 0, 0, 0x55, 1, 0, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (40, 110, 0, 0, 0, 1, 0x80, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (40, 110, 0, 0, 0, 2, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # rejilla B (gate 2): sid ok/sid<0, curB page +16, cell 15,
        # curB 0x80
        (40, 110, 0, 0, 0, 2, 5, 0, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (100, 160, 0, 0, 0, 2, 5, 0x13, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (200, 240, 0, 0, 1, 2, 5, 0x24, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (40, 110, 0, 0, 0, 2, 5, 0x80, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # boton ordenar (30,40): r0 = 1 inmediato; gate 2/0 tambien llegan
        (30, 40, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 40, 0, 0, 0, 2, 3, 5, 0, 0, 0, 2, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 40, 0, 0, 0, 0, 3, 5, 0, 0, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # pagina -0x10 (30,270): A ok/cur 0x10->0/bloqueado 0x0F/0x80;
        # ids[1]<0; B; gate 0; pad
        (30, 270, 0, 0, 0, 1, 0x20, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0, 1, 0x10, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0, 1, 0x0F, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0, 1, 0x80, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 1, 1, 0x20, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0, 2, 5, 0x20, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0, 2, 5, 0x0F, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0, 0, 5, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 430, 0, 1, 0, 1, 0x20, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (30, 270, 0, 0, 0x55, 1, 0x20, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # pagina +0x10 (220,270): limites count/smax exactos (0x3F/0x40,
        # 0x1F/0x0F, 0x4F), CNEG, tab invalido (count 0), B ok/bloqueado/
        # smax 0, sid<0, gate 0, pad
        (220, 270, 0, 0, 0, 1, 0x3F, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 1, 0x40, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 1, 1, 0x1F, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 1, 1, 0x0F, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 2, 1, 0x4F, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 1, 0x80, 5, 0, 0, 1, 0, SA, SB, SW, CNEG, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 0x55, 1, 0x80, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 1, 0, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 2, 5, 0x4F, 0, 0, 1, 0, SA, SB, SW, C50, 0x60,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 2, 5, 0x50, 0, 0, 1, 0, SA, SB, SW, C50, 0x60,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 2, 5, 0x80, 0, 0, 1, 0, SA, SB, SW, C50, 0,
         IDP, SIDOK),
        (220, 270, 0, 0, 0, 2, 5, 0, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SNEG),
        (220, 270, 0, 0, 0, 0, 5, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (220, 430, 0, 1, 0, 1, 0x3F, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # boton salir (465,10): pstat 2 + play(0x1b,0) + edf1 2; bordes
        (465, 10, 0, 0, 0, 1, 3, 5, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (465, 10, 0, 1, 2, 2, 5, 7, 1, 1, 0, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (457, 0, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (480, 10, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        # cola (300,300): A ok, B ok, sid<0, ids[1]<0, eddc 0, tab
        # invalido, gate 3 -> A
        (300, 300, 0, 0, 0, 1, 3, 5, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (300, 300, 0, 0, 1, 2, 5, 7, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (300, 300, 0, 0, 0, 2, 5, 7, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SNEG),
        (300, 300, 0, 0, 1, 1, 3, 5, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (300, 300, 0, 0, 0, 1, 3, 5, 0, 0, 1, 0, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (300, 300, 0, 0, 0x55, 1, 3, 5, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
        (300, 300, 0, 0, 0, 3, 3, 5, 0, 0, 1, 1, SA, SB, SW, C50, 40,
         IDP, SIDOK),
    ]
    for case in STASHTOUCH:
        (tx, ty, tstate, pad, tab, a3b, a51, a4d, e3e, e3d, e989, eddc,
         sA, sB, sW, counts, smax, ids, sid) = case
        got = parse(run_stashtouch(tx, ty, tstate, pad, tab, a3b, a51,
                                   a4d, e3e, e3d, e989, eddc, sA, sB, sW,
                                   counts, smax, ids, sid))
        exp = mirror_stashtouch(tx, ty, tstate, pad, tab, a3b, a51, a4d,
                                e3e, e3d, e989, eddc, sA, sB, sW, counts,
                                smax, ids, sid)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # ------------------- unidad 9: inGameMenuEquipItemTouch @0x36034
    # Rects de la rejilla (x = (i%3)*0x29 + xoff + 0x3e, y = (i/3)*0x2c +
    # 0x3c, 0x22x0x28; xoff: i=3 -> -32, i=5 -> +32; i=4 sin rect). Punto
    # de toque = centro del rect de cada i. EQA/EQW = 0x1ec188/0x1ec190.
    EQA, EQW = 480, 480
    EQ_IDOK, EQ_IDNEG = 21, -9
    EQTOUCH = [
        # readyTouchPress: tstate != 0 -> return inmediato
        (0x4f, 0x50, 1, 0, 0, EQ_IDOK, EQA, EQW),
        # rejilla: hits de las 8 celdas activas (i=4 sin rect), id>=0
        (0x4f, 0x50, 0, 0, 0, EQ_IDOK, EQA, EQW),    # i=0 -> slot 0
        (0x78, 0x50, 0, 7, 0, EQ_IDOK, EQA, EQW),    # i=1 -> slot 1
        (0xa1, 0x50, 0, 0, 1, EQ_IDOK, EQA, EQW),    # i=2 -> slot 2
        (0x2f, 0x7c, 0, 0, 0, EQ_IDOK, EQA, EQW),    # i=3 (xoff -32) -> 3
        (0xc1, 0x7c, 0, 0, 0, EQ_IDOK, EQA, EQW),    # i=5 (xoff +32) -> 4
        (0x4f, 0xa8, 0, 0, 0, EQ_IDOK, EQA, EQW),    # i=6 -> slot 5
        (0x78, 0xa8, 0, 7, 1, EQ_IDOK, EQA, EQW),    # i=7 -> slot 6
        (0xa1, 0xa8, 0, 0, 0, EQ_IDOK, EQA, EQW),    # i=8 -> slot 7
        # rejilla: id < 0 -> getItemList + setPopupType(0xb) + play
        (0x4f, 0x50, 0, 0, 1, EQ_IDNEG, EQA, EQW),
        (0xc1, 0x7c, 0, 0, 0, EQ_IDNEG, EQA, EQW),
        # esquinas exactas de rects (borde inclusivo del closePointToRect)
        (0x3e, 0x3c, 0, 0, 0, EQ_IDOK, EQA, EQW),    # i=0 esquina
        (0xb0 + 0x21, 0x68 + 0x27, 0, 0, 0, EQ_IDOK, EQA, EQW),  # i=5 borde
        # fuera de la rejilla, sin salir: celda central i=4 y huecos
        (0x78, 0x7c, 0, 2, 1, EQ_IDOK, EQA, EQW),    # centro (i=4) sin rect
        (0x01, 0x01, 0, 0, 0, EQ_IDOK, EQA, EQW),
        # boton salir: rect (scrW-0x28, 0, 0x28, 0x28) -> pstat 4 + change
        (EQW - 0x28 + 0x10, 0x10, 0, 3, 1, EQ_IDOK, EQA, EQW),
        (EQW - 0x28, 0x00, 0, 0, 0, EQ_IDOK, EQA, EQW),   # esquina salir
        (EQW - 0x29, 0x10, 0, 5, 1, EQ_IDOK, EQA, EQW),   # fuera (x-1)
        # cola sin hit: eddc==1 + id>=0 -> buttonInfoWindowTouch2(scrA+0xa)
        (250, 250, 0, 4, 1, EQ_IDOK, EQA, EQW),
        (250, 250, 0, 0xFF, 1, EQ_IDOK, EQA, EQW),   # a3e hostil (s8 -1)
        (250, 250, 0, 7, 1, EQ_IDOK, EQA, EQW),
        # cola sin hit: eddc != 1 -> nada
        (250, 250, 0, 4, 0, EQ_IDOK, EQA, EQW),
        (250, 250, 0, 4, 2, EQ_IDNEG, EQA, EQW),
        # cola sin hit: id < 0 -> return sin biwTouch2
        (250, 250, 0, 4, 1, EQ_IDNEG, EQA, EQW),
    ]
    for case in EQTOUCH:
        (tx, ty, tstate, a3e, eddc, iid, eqa, eqw) = case
        got = parse(run_equiptouch(tx, ty, tstate, a3e, eddc, iid, eqa, eqw))
        exp = mirror_equiptouch(tx, ty, tstate, a3e, eddc, iid, eqa, eqw)
        assert got == exp, (case, "got", got, "exp", exp)
        checks += 1

    # ------------------- unidad 10: getEquipPosX/Y @0x30e90/0x30eb4
    # Helpers puros con case_uqi (tabla X @0x30ea0 = 02 02 05 07, Y
    # @0x30ec4 = 02 04 07 07; cmp #3 bhi -> 0). d es el param 2 (r1,
    # comun a X/Y): casos con d negativo ejercitan el asrs #1 con signo.
    def s32(v):
        v &= 0xFFFFFFFF
        return v - 0x100000000 if v & 0x80000000 else v

    def eqpos_pair(px, py, d, sel):
        if (sel & 0xFFFFFFFF) > 3:
            return (0, 0)
        if sel in (0, 1):
            x = s32(px + (d >> 1))
        elif sel == 2:
            x = s32(px - 7)
        else:
            x = s32(px + d + 7)
        if sel == 0:
            y = s32(py - 7)
        elif sel == 1:
            y = s32(py + d + 7)
        else:
            y = s32(py + (d >> 1))
        return (x, y)

    EQPOS = [
        (0x3e, 0x3c, 0x35, 0), (0x3e, 0x3c, 0x35, 1),
        (0x3e, 0x3c, 0x35, 2), (0x3e, 0x3c, 0x35, 3),
        (0x3e, 0x3c, -9, 0), (0x3e, 0x3c, -9, 1),
        (0x3e, 0x3c, -9, 2), (0x3e, 0x3c, -9, 3),
        (0x3e, 0x3c, -1, 1), (0x3e, 0x3c, 0x7fffffff, 3),
        (-100, -7, 0x35, 0), (0x7fff, -0x8000, -0x8000, 1),
        (0, 0, 0, 2), (0x3e, 0x3c, 0x35, 4), (0x3e, 0x3c, 0x35, 0xff),
        (0x3e, 0x3c, 0x35, -1), (0x3e, 0x3c, 0x35, -0x8000),
    ]
    for case in EQPOS:
        (px, py, d, sel) = case
        r = subprocess.run([BIN, "eqpos", str(px), str(py), str(d),
                            str(sel)], capture_output=True, text=True)
        assert r.returncode == 0, (case, r.stderr)
        got = parse(r.stdout)
        x, y = eqpos_pair(px, py, d, sel)
        assert got == {"x": x, "y": y}, (case, got, (x, y))
        checks += 1

    # ------------------- unidad 11: HandleItemInvenPopup @0x4e4ac
    # Defaults: workptr 0x10ea58 (solo se imprime), unitptr 0x77,
    # tdb 0x12 (cristal), gems 0x64, cnt48 0x20, gs 5, igs 3.
    HI = {"type": 0, "p2": 1, "qkey": 2, "selbtn": 3, "nextstep": 4,
          "workptr": 5, "workw": 6, "unitptr": 7, "tdb": 8, "crt92": 9,
          "tmpsize": 10, "selidx": 11, "mainidx": 12, "sockets": 13,
          "full": 14, "itemtype": 15, "rmvret": 16, "useret": 17,
          "gems": 18, "cnt48": 19, "gs": 20, "igs": 21, "cfm": 22}

    def hpa(**kw):
        a = [0, 0, 0, 0, 0, 0x10ea58, 0, 0x77, 0x12, 0, 0, 0, 0, 0, 0,
             0, 0, 0, 0x64, 0x20, 5, 3, 0]
        for k, v in kw.items():
            a[HI[k]] = v
        return a

    HPOP = [
        ("c0 benigno", hpa(type=0)),
        ("dbp 0x1d", hpa(type=0x1d, p2=-7)),
        ("dbp 0xff", hpa(type=0xff)),
        ("dbp 1", hpa(type=1, p2=3)),
        ("dbp 2", hpa(type=2)),
        ("dbp 3", hpa(type=3)),
        ("dbp 6", hpa(type=6)),
        ("dbp 9", hpa(type=9)),
        ("dbp 0xb", hpa(type=0xb)),
        ("dbp 0xe", hpa(type=0xe)),
        ("dbp 0xf", hpa(type=0xf)),
        ("dbp 0x13", hpa(type=0x13)),
        ("dbp 0x1a", hpa(type=0x1a)),
        ("c4 qkey0", hpa(type=4)),
        ("c4 cfm", hpa(type=4, qkey=1, cfm=5)),
        ("c4 selbtn otro", hpa(type=4, qkey=1, selbtn=7)),
        ("c4 ns0 ok", hpa(type=4, qkey=1, selbtn=3, nextstep=0,
                          workw=0x1234, useret=0)),
        ("c4 ns0 ret", hpa(type=4, qkey=1, selbtn=3, nextstep=0,
                           workw=0x1234, useret=1)),
        ("c4 ns0 w0", hpa(type=4, qkey=1, selbtn=3, nextstep=0)),
        ("c4 ns4", hpa(type=4, qkey=1, selbtn=3, nextstep=4)),
        ("c4 ns5", hpa(type=4, qkey=1, selbtn=3, nextstep=5)),
        ("c4 ns6", hpa(type=4, qkey=1, selbtn=3, nextstep=6)),
        ("c4 ns7", hpa(type=4, qkey=1, selbtn=3, nextstep=7)),
        ("c4 ns8", hpa(type=4, qkey=1, selbtn=3, nextstep=8,
                       workw=0x2a)),
        ("c4 ns8 w0", hpa(type=4, qkey=1, selbtn=3, nextstep=8)),
        ("c4 ns1", hpa(type=4, qkey=1, selbtn=3, nextstep=1)),
        ("c4 ns9", hpa(type=4, qkey=1, selbtn=3, nextstep=9)),
        ("c4 cristal 12", hpa(type=4, qkey=1, selbtn=0x11, workw=0x100,
                              tdb=0x12)),
        ("c4 cristal 1e", hpa(type=4, qkey=1, selbtn=0x11, workw=0x315,
                              tdb=0x1e)),
        ("c4 cristal otro", hpa(type=4, qkey=1, selbtn=0x11, workw=0x100,
                                tdb=0x20)),
        ("c4 cristal w0", hpa(type=4, qkey=1, selbtn=0x11)),
        ("c4 case1 cat0 rmv0", hpa(type=4, qkey=1, selbtn=1, itemtype=0,
                                   workw=0x64, rmvret=0)),
        ("c4 case1 cat0 rmv1", hpa(type=4, qkey=1, selbtn=1, itemtype=0,
                                   workw=0x64, rmvret=1)),
        ("c4 case1 cat1", hpa(type=4, qkey=1, selbtn=1, itemtype=5,
                              workw=0x8086, rmvret=1)),
        ("c5", hpa(type=5)),
        ("c0xa", hpa(type=0xa)),
        ("c0xc", hpa(type=0xc)),
        ("c0xd", hpa(type=0xd)),
        ("c0x10", hpa(type=0x10)),
        ("c11 equip", hpa(type=0x11, crt92=1, tmpsize=5, selidx=3)),
        ("c11 records", hpa(type=0x11, crt92=0, tmpsize=5, selidx=3)),
        ("c11 tmpsize0", hpa(type=0x11, crt92=1, tmpsize=0, selidx=3)),
        ("c11 tmpsize neg", hpa(type=0x11, crt92=1, tmpsize=0x80,
                                selidx=3)),
        ("c11 selidx-1", hpa(type=0x11, crt92=1, tmpsize=5, selidx=-1)),
        ("c12 full2", hpa(type=0x12, tmpsize=5, selidx=0, mainidx=7,
                          sockets=3, full=2)),
        ("c12 full1", hpa(type=0x12, tmpsize=5, selidx=0, mainidx=7,
                          sockets=3, full=1)),
        ("c12 sockets neg", hpa(type=0x12, tmpsize=5, selidx=0,
                                mainidx=7, sockets=0xfffb, full=2)),
        ("c1b qkey0", hpa(type=0x1b)),
        ("c1b cfm", hpa(type=0x1b, qkey=1, cfm=3)),
        ("c1b ok", hpa(type=0x1b, qkey=1, gems=0x64, cnt48=0x20)),
        ("c1b gems neg", hpa(type=0x1b, qkey=1, gems=5, cnt48=0xf8)),
        ("c1c", hpa(type=0x1c, qkey=1, gs=5, igs=3)),
        ("c0 conwork", hpa(type=0, workw=0x1234, crt92=1, tmpsize=2,
                           gems=7, cnt48=9, gs=1, igs=2, cfm=4)),
    ]
    for name, a in HPOP:
        got = parse(run_handlepopup(a, bytes(ok_s1).hex()))
        exp = mirror_handlepopup(a, bytes(ok_s1))
        assert got == exp, (name, "got", got, "exp", exp)
        checks += 1

    # c1c con plantilla vacia: template_check falla -> pstat = 1
    a = hpa(type=0x1c, qkey=1, gs=5, igs=3)
    got = parse(run_handlepopup(a, zeros.hex()))
    exp = mirror_handlepopup(a, bytes(zeros))
    assert got == exp, ("c1c tplfail", got, exp)
    assert exp["pstat"] == 1, exp
    checks += 1

    print("ingamemenu golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
