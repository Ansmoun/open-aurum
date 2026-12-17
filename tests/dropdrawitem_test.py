#!/usr/bin/env python3
"""Espejo del golden drawDropItem (u538).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/dropdrawitem_golden.c): drawDropItem @0x4eb48 — 15 records de
0x54, skip id==-1, blink (int)rec+0x18 <= 0x13 exige g_nGameCounter&1
(y el skip salta TAMBIEN la anim del tail), sx/sy con scroll ldrsh
0x519e/0x51a0, ramas oro (-2, sprintf "%d %s", icono gpi[0x39], color
fijo 0xf7f1ed, FillBox x = sx + (id - len/2)), cupon (0x311, icono
gpi[0x45]), item normal (icono itemIconImg[(s8)ITEM_DATA[id*9+8]],
suby (s8)ITEM_DATA[id*9+3]*0x12, color getItemStrColor((s8)f10)),
etiqueta withinRange <= 0x384, y tail de anim con wrap 0x19 / frames
gpi[0xa - t] con t ORIGINAL.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = "/tmp/dropdrawitem_golden_bin"
SRC = os.path.join(ROOT, "port", "src")

SLOTS = 15
STRIDE = 0x54

recs = None
item_data = None
counter = 0
out = []


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


def s8(v):
    return v - 0x100 if v >= 0x80 else v


def set_rec(i, id_, px, py, count, f10, f14, f18, name):
    recs[i] = {"id": id_, "px": px, "py": py, "count": count,
               "f10": f10, "f14": f14, "f18": f18, "name": name}


def loc_str(key):
    out.append("LOC %s" % key)
    return "MENS190"


def img_idx(h):
    return "shadow" if h == 0x2000 else h - 0x1000


def grp_draw_image(img, x, y, a3, a4):
    out.append("IMG %s %d %d %d %d" % (img_idx(img), x, y, a3, a4))


def grp_draw_subimage(x, y, w, h, img, sub_y, a7, a8, a9):
    out.append("SUB %d %d %d %d img=%d suby=%d %d %d %d"
               % (x, y, w, h, img - 0x3000, sub_y, a7, a8, a9))


def draw_case(case):
    global recs, counter
    out.clear()
    recs = [{"id": -1} for _ in range(SLOTS)]
    set_rec(1, -2, 100, 50, 250, 0, 0x19, 0xF0, "gold")
    set_rec(2, 0x311, 200, 60, 1, 7, 5, 0xF0, "cupon_x")
    set_rec(3, 7, 300, 70, 1, 3, 2, 0xF0, "sword01")
    set_rec(4, 5, 400, 80, 1, 2, 9, 0x10, "potion")
    set_rec(5, 5, 410, 85, 1, 2, 0, 0xF0, "potion2")
    set_rec(6, 9, 420, 90, 1, 1, 1, 0xF0, "ring09")

    item_data = bytearray(0x100)
    item_data[5 * 9 + 3] = 2
    item_data[5 * 9 + 8] = 0
    item_data[7 * 9 + 3] = 1
    item_data[7 * 9 + 8] = 2
    item_data[9 * 9 + 3] = 0
    item_data[9 * 9 + 8] = 1

    scroll_x, scroll_y = 30, 40
    if case == "near":
        counter, hx, hy = 1, 100, 50
    elif case == "far":
        counter, hx, hy = 1, 9999, 9999
    elif case == "blinkskip":
        counter, hx, hy = 0, 100, 50
    elif case == "animframe":
        counter, hx, hy = 1, 420, 90
    else:
        raise AssertionError(case)

    for rec in recs:
        rid = s16(rec["id"] & 0xFFFF)
        if rid == -1:
            continue
        f18s = rec["f18"] - 0x100000000 if rec["f18"] >= 0x80000000 \
            else rec["f18"]
        if f18s <= 0x13 and (counter & 1) == 0:
            continue
        sx = rec["px"] - scroll_x
        sy = rec["py"] - scroll_y
        if rid == -2:
            txt = "%d %s" % (rec["count"], loc_str("KEY_STR_190"))
            len_ = len(txt)
            grp_draw_image(0x2000, sx, sy - 2, 4, 0)
            grp_draw_subimage(sx - 8, sy - 0xF, 0x10, 0xF, 0x1000 + 0xE4 // 4,
                              0, 0, 0, 0)
            if (hx - rec["px"]) ** 2 + (hy - rec["py"]) ** 2 <= 0x384:
                out.append("SETC 0")
                out.append("SETA 100")
                out.append("FILL %d %d %d 16 0 0"
                           % (sx + (rid - (len_ >> 1)), sy, len_ + 4))
                out.append("SETC %d" % 0xF7F1ED)
                out.append("STR %s %d %d 1" % (txt, sx, sy + 2))
        else:
            len_ = len(rec["name"])
            grp_draw_image(0x2000, sx, sy - 2, 4, 0)
            if rid == 0x311:
                grp_draw_image(0x1000 + 0x114 // 4, sx, sy, 4, 0)
            else:
                icon = s8(item_data[rid * 9 + 8])
                sub_y = s8(item_data[rid * 9 + 3]) * 0x12
                grp_draw_subimage(sx - 9, sy - 0x12, 0x12, 0x12,
                                  0x3000 + icon, sub_y, 0, 0, 0)
            if (hx - rec["px"]) ** 2 + (hy - rec["py"]) ** 2 <= 0x384:
                out.append("SETC 0")
                out.append("SETA 100")
                out.append("FILL %d %d %d 16 0 0"
                           % (sx - (len_ >> 1) - 2, sy, len_ + 4))
                out.append("GISC %d" % s8(rec["f10"]))
                out.append("SETC %d" % (0x40 + s8(rec["f10"])))
                out.append("STR %s %d %d 1" % (rec["name"], sx, sy + 2))
        t = rec["f14"] - 0x100000000 if rec["f14"] >= 0x80000000 \
            else rec["f14"]
        t2 = t - 1
        rec["f14"] = t2 & 0xFFFFFFFF
        if t2 < 0:
            rec["f14"] = 0x19
        elif t2 <= 2:
            grp_draw_image(0x1000 + (0xA - t), sx, sy, 4, 1)
    return list(out)


def build():
    srcs = ["dropdrawitem_golden.c", "drop.c", "inventory.c", "item.c",
            "question.c", "rng.c"]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", srcs[0])] +
                        [os.path.join(SRC, s) for s in srcs[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def main():
    if build():
        return 1
    checks = 0
    for case in ("near", "far", "blinkskip", "animframe"):
        exp = draw_case(case)
        p = subprocess.run([BIN, case], capture_output=True, text=True)
        assert p.returncode == 0, "%s: rc=%d %s" % (case, p.returncode,
                                                    p.stderr[:300])
        got = p.stdout.splitlines()
        assert got == exp, "%s:\n C  : %s\n ref: %s" % (
            case, "\n C  : ".join(got[:14]), "\n ref: ".join(exp[:14]))
        checks += 1
    print("dropdrawitem: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
