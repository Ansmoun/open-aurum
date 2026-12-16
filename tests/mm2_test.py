#!/usr/bin/env python3
"""Golden de drawDetailMiniMap2 0x3d4f8 (u315): overlay del grupo MAP_DATA
(field +0x1c), fallback r2=1, cajas grp_fill_box/grp_draw_box, conectores
(incluidas las 4 diagonales del switch uqi) y borde pulsante. Espejo
independiente: reimplementa la geometria del asm sobre una matriz RGBA."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/mm2_golden_bin"

VW, VH = 480, 320

LINE_COL = 0x8C744F
CUR_FILL = 0xCAA27C
CUR_INNER = 0xFFE3A1
CUR_BORDER = 0x8E7652
BOX_FILL = 0x8A6E3C
BOX_INNER = 0xA38755
BOX_BORDER = 0x715C3C


def rgb(c):
    return ((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF)


class Canvas:
    def __init__(self):
        self.px = [[0, 0, 0, 0] for _ in range(VH * VW)]

    def blend(self, x, y, c, a):
        if x < 0 or y < 0 or x >= VW or y >= VH:
            return
        p = self.px[y * VW + x]
        cr, cg, cb = rgb(c)
        p[0] = (cr * a + p[0] * (255 - a)) // 255
        p[1] = (cg * a + p[1] * (255 - a)) // 255
        p[2] = (cb * a + p[2] * (255 - a)) // 255
        p[3] = 0xFF

    def put(self, x, y, c):
        if x < 0 or y < 0 or x >= VW or y >= VH:
            return
        p = self.px[y * VW + x]
        p[0], p[1], p[2], p[3] = *rgb(c), 0xFF


def fill_rect(vp, x, y, w, h, c, a):
    if w <= 0 or h <= 0:
        return
    for j in range(h):
        for i in range(w):
            vp.blend(x + i, y + j, c, a)


def fill_box_mode1(vp, x, y, w, h, c, a=255):
    fill_rect(vp, x + 1, y, w - 2, 1, c, a)
    fill_rect(vp, x, y + 1, w, h - 2, c, a)
    fill_rect(vp, x + 1, y + h - 1, w - 2, 1, c, a)


def draw_box_mode1(vp, x, y, w, h, c, a=255):
    fill_rect(vp, x + 1, y, w - 2, 1, c, a)
    fill_rect(vp, x + 1, y + h - 1, w - 2, 1, c, a)
    fill_rect(vp, x, y + 1, 1, h - 2, c, a)
    fill_rect(vp, x + w - 1, y + 1, 1, h - 2, c, a)


def draw_box_mode2(vp, x, y, w, h, c, a=255):
    fill_rect(vp, x + 2, y, w - 4, 1, c, a)
    fill_rect(vp, x + 2, y + h - 1, w - 4, 1, c, a)
    fill_rect(vp, x, y + 2, 1, h - 4, c, a)
    fill_rect(vp, x + w - 1, y + 2, 1, h - 4, c, a)
    for cx, cy in ((x + 1, y + 1), (x + 1, y + h - 2),
                   (x + w - 2, y + 1), (x + w - 2, y + h - 2)):
        fill_rect(vp, cx, cy, 1, 1, c, a)


def ui_box(vp, x, y, w, h, border, fill, af):
    fill_rect(vp, x, y, w, h, fill, af)
    for i in range(w):
        for k in (0, 1):
            vp.put(x + i, y if k == 0 else y + h - 1, border)
    for j in range(h):
        for k in (0, 1):
            vp.put(x if k == 0 else x + w - 1, y + j, border)


def draw_line(vp, x0, y0, x1, y1):
    if y0 == y1:
        step = 1 if x1 >= x0 else -1
        for x in range(x0, x1 + step, step):
            vp.blend(x, y0, LINE_COL, 255)
    elif x0 == x1:
        step = 1 if y1 >= y0 else -1
        for y in range(y0, y1 + step, step):
            vp.blend(x0, y, LINE_COL, 255)
    else:
        dx = abs(x1 - x0)
        dy = abs(y1 - y0)
        sx = 1 if x1 >= x0 else -1
        sy = 1 if y1 >= y0 else -1
        err = dx - dy
        while True:
            vp.blend(x0, y0, LINE_COL, 255)
            if x0 == x1 and y0 == y1:
                break
            e2 = err * 2
            if e2 > -dy:
                err -= dy
                x0 += sx
            if e2 < dx:
                err += dx
                y0 += sy


def load_mapdata():
    import re
    src = open(os.path.join(SRC, "gamedata.h")).read()
    m = re.search(r"MAP_DATA\[10008\] = \{(.*?)\};", src, re.S)
    data = bytes(int(v, 16) for v in m.group(1).replace("\n", " ").split(",")
                 if v.strip())
    recs = []
    for i in range(len(data) // 0x24):
        g, p, c, f = __import__("struct").unpack_from("<4h", data, i * 0x24 + 0x1C)
        recs.append((g, p, c, f))
    return recs


def overlay(vp, mm, cx, cy, cur_map, leader_px, leader_py, tick, recs):
    fill_rect(vp, 0, 0, VW, VH, 0x000000, 0x7D)
    ui_box(vp, cx - 100, cy - 100, 200, 200, BOX_BORDER, 0x25252F, 0xCC)
    group = recs[cur_map][0] if 0 <= cur_map < len(recs) else -1
    if group <= 0:
        fx = cx - (mm["tw"] >> 1)
        fy = cy - (mm["th"] >> 1)
        for j in range(mm["th"]):
            for i in range(mm["tw"]):
                o = (j * mm["tw"] + i) * 4
                s = mm["px"][o:o + 3]
                x, y = fx + i, fy + j
                if 0 <= x < VW and 0 <= y < VH:
                    vp.px[y * VW + x] = [*s, 0xFF]
        mx, my = fx, fy
        if 180 > 0:
            mx += leader_px * mm["tw"] // 180
        if 144 > 0:
            my += leader_py * mm["th"] // 144
        fill_rect(vp, mx - 2, my - 2, 5, 5, 0xFF3600, 255)
    else:
        for i, (g, pos, conn, flag) in enumerate(recs):
            if g != group:
                continue
            bx = cx - 0x43 + (pos % 4) * 0x23
            by = cy - 0x3C + (pos // 4) * 0x23
            mid_x, mid_y = bx + 0xD, by + 0xD
            if conn == 1:
                draw_line(vp, mid_x, by, mid_x, by - 10)
            elif conn == 2:
                draw_line(vp, mid_x, by + 0x1A, mid_x, by + 0x24)
            elif conn == 3:
                draw_line(vp, bx, mid_y, bx - 10, mid_y)
            elif conn == 4:
                draw_line(vp, bx + 0x1A, mid_y, bx + 0x24, mid_y)
            elif conn == 5:
                draw_line(vp, mid_x, by, mid_x, by - 10)
                draw_line(vp, mid_x, by + 0x1A, mid_x, by + 0x24)
            elif conn == 6:
                draw_line(vp, bx - 10, mid_y, bx, mid_y)
                draw_line(vp, bx + 0x1A, mid_y, bx + 0x24, mid_y)
            elif conn == 7:
                draw_line(vp, bx - 0xC, by - 0xC, bx + 2, by + 2)
            elif conn == 8:
                draw_line(vp, bx - 0xC, by + 0x26, bx - 2, by + 0x18)
            elif conn == 9:
                draw_line(vp, bx + 0x18, by - 2, bx + 0x26, by - 0xC)
            elif conn == 10:
                draw_line(vp, bx + 0x18, by + 0x18, bx + 0x26, by + 0x26)
            if i == cur_map:
                fill_box_mode1(vp, bx + 1, by + 1, 0x18, 0x18, CUR_FILL)
                fill_box_mode1(vp, bx + 5, by + 5, 0x10, 0x10, CUR_INNER)
                draw_box_mode2(vp, bx, by, 0x1A, 0x1A, CUR_BORDER)
                ph = tick % 12
                alpha = ph * 0x14 + 10 if ph < 6 else ph * -0x14 + 0xFA
                draw_box_mode1(vp, bx - 1, by - 1, 0x1C, 0x1C, 0xFFFFFF, alpha)
                fill_rect(vp, bx + 0xD - 2, by + 0xD - 2, 5, 5, 0xFF3600, 255)
            else:
                fill_box_mode1(vp, bx + 1, by + 1, 0x18, 0x18, BOX_FILL)
                fill_box_mode1(vp, bx + 5, by + 5, 0x10, 0x10, BOX_INNER)
                draw_box_mode2(vp, bx, by, 0x1A, 0x1A, BOX_BORDER)
    ui_box(vp, cx - 0xDC // 2, cy - 0x82, 0xDC, 0x13 + 6, 0x715C3C,
           0x25252F, 0x99)
    fill_rect(vp, cx - 0x1E, cy + 0x73, 0x96, 0x14, 0x000000, 0x7D)


def stats(vp):
    painted = checksum = 0
    for j in range(VH):
        for i in range(VW):
            p = vp.px[j * VW + i]
            if p[3] != 0:
                painted += 1
                checksum += i * 31 + j * 7 + p[0] + p[1] + p[2]
    return painted, checksum


def at(vp, x, y, n=1):
    p = vp.px[y * VW + x]
    return p[:n] if n > 1 else [p[0]]


def main():
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(ROOT, "tests", "mm2_golden.c"),
         os.path.join(SRC, "minimap.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "raster.c"), os.path.join(SRC, "rng.c"),
         os.path.join(SRC, "item.c"), os.path.join(SRC, "question.c"),
         os.path.join(SRC, "unitstatus.c"), "-o", BIN],
        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    r = subprocess.run([BIN], capture_output=True, text=True)
    assert r.returncode == 0, r.stderr or r.stdout
    lines = r.stdout.strip().splitlines()

    recs = load_mapdata()
    mm = {"tw": 20, "th": 16,
          "px": [0, 0, 0, 0] * 20 * 16}

    def build_mm():
        px = []
        for j in range(16):
            for i in range(20):
                px += [0x40 + i * 5, 0x30 + j * 7, (i ^ j) & 0xFF, 0xFF]
        mm["px"] = px

    checks = 0
    build_mm()
    vp = Canvas()
    overlay(vp, mm, 240, 160, 0, 30, 50, 7, recs)
    painted, checksum = stats(vp)
    assert lines[0] == f"painted {painted} checksum {checksum}", \
        (lines[0], painted, checksum)
    checks += 1
    exp = (at(vp, 230, 152, 3) + at(vp, 233, 157, 3) + at(vp, 249, 167, 3))
    got = [int(v, 16) for v in lines[1].split()]
    assert got == exp, (got, exp)
    checks += 1

    build_mm()
    vp = Canvas()
    overlay(vp, mm, 240, 160, 138, 30, 50, 7, recs)
    painted, checksum = stats(vp)
    assert lines[2] == f"painted {painted} checksum {checksum}", \
        (lines[2], painted, checksum)
    checks += 1
    exp = (at(vp, 220, 148, 3) + at(vp, 210, 135, 3) + at(vp, 215, 134, 1) +
           at(vp, 236, 163, 1) + at(vp, 272, 183, 2) + at(vp, 280, 172, 1) +
           at(vp, 280, 170, 1))
    got = [int(v, 16) for v in lines[3].split()]
    assert got == exp, (got, exp)
    checks += 1

    print(f"OK {checks} checks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
