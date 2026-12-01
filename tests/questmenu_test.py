#!/usr/bin/env python3
"""Golden de questmenu.c (unidad 3 BRAVO). Espejo independiente del
conductor tests/questmenu_golden.c: modela questmenu_scroll_update
@0x34098, questmenu_delta_calc @0x33e78 y questmenu_set_page @0x33fe4
(gemelo de camera_set @0x2b1f4) a nivel instruccion desde el asm
(capstone via ia-read/src/dis2.py). cOtP @0x70d04 = s16(t*18 + 9).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/questmenu_golden_bin"

REC = 0x1E0
HDR = 0x90


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def u16(v):
    return v & 0xFFFF


def u8(v):
    return v & 0xFF


def cotp(t):
    return s16(t * 18 + 9)


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


class Mirror:
    def __init__(self):
        self.f = dict(mode=0, pxt=0, page=0, px=0, py=0, dx=0, dy=0,
                      tx=0, ty=0, limx=0, limy=0, limpx=0, limpy=0,
                      active=0)
        self.w = dict(xp=0, yp=0, txp=0, typ=0, dxa=0, dya=0, pgx=0,
                      pgy=0, bx=0, by=0, sx=0, sy=0)
        self.tbl = [bytearray(8 * REC + HDR + 8) for _ in range(3)]
        self.g = dict(t1=0, t2=0, a1=0, a2=0, gate=0, uif=0, sign=0)
        self.out = []

    def entry(self, t, page):
        return self.tbl[t], page * REC + HDR

    def rd16(self, t, page, off):
        base, e = self.entry(t, page)
        return base[e + off] | (base[e + off + 1] << 8)

    def set_page(self, mode, a, b):
        f = self.f
        if mode == 1:
            if f["mode"] == 2:
                f["px"] = s16(self.rd16(1, f["page"], 2))
                f["py"] = s16(self.rd16(1, f["page"], 4))
            f["pxt"] = cotp(a)
            f["page"] = cotp(b)
        elif mode == 2:
            f["pxt"] = s16(a)
            f["page"] = s16(b)
            f["px"] = s16(self.rd16(2, b, 2))
            f["py"] = s16(self.rd16(2, b, 4))
        elif mode == 0:
            f["pxt"] = cotp(a)
            f["page"] = cotp(b)
            f["px"] = f["pxt"]
            f["py"] = f["page"]
        f["mode"] = s8(mode)

    def approach(self, cur, target):
        cur_s = s16(cur)
        target_s = s16(target)
        if cur_s < target_s:
            if target_s - cur_s > 0x11:
                return s16(cur_s + 0x12)
            return target_s
        if cur_s - target_s > 0x11:
            return s16(cur_s - 0x12)
        return target_s

    def delta_calc(self):
        f, w = self.f, self.w
        d = f["dx"]
        if d < 0:
            w["dxa"] = -d
            w["xp"] = 0
        else:
            w["dxa"] = -(d % 18)
            w["xp"] = d // 18
        q = s16(trunc_div(f["tx"], 18))
        if q >= f["limpx"]:
            q = f["limpx"] - 1
        w["txp"] = q
        d = f["dy"]
        if d < 0:
            w["dya"] = -d
            w["yp"] = 0
        else:
            w["dya"] = -(d % 18)
            w["yp"] = d // 18
        q = s16(trunc_div(f["ty"], 18))
        if q >= f["limpy"]:
            q = f["limpy"] - 1
        w["typ"] = q
        if w["xp"] > 4:
            w["pgx"] = w["xp"] - 5
            w["sx"] = w["dxa"] - 0x5A
        else:
            w["pgx"] = 0
            w["sx"] = w["dxa"] - 18 * w["xp"]
        if w["yp"] > 0:
            w["pgy"] = w["yp"] - 1
            w["sy"] = w["dya"] - 0x12
        else:
            w["pgy"] = 0
            w["sy"] = w["dya"] - 18 * w["yp"]
        q = w["txp"] + 0x12
        if q >= f["limpx"]:
            q = f["limpx"] - 1
        w["bx"] = q
        q = w["typ"] + 0x12
        if q >= f["limpy"]:
            q = f["limpy"] - 1
        w["by"] = q

    def scroll_update(self):
        f, w, g = self.f, self.w, self.g
        f["active"] = 0
        if f["mode"] == 0:
            f["px"] = f["pxt"]
            f["py"] = f["page"]
        elif f["mode"] == 1:
            if f["pxt"] != -1:
                f["px"] = self.approach(f["px"], f["pxt"])
                f["py"] = self.approach(f["py"], f["page"])
            else:
                tx_e = s16(self.rd16(0, f["page"], 2))
                ty_e = s16(self.rd16(0, f["page"], 4))
                f["px"] = self.approach(f["px"], tx_e)
                f["py"] = self.approach(f["py"], ty_e)
                if s16(f["px"]) == tx_e and s16(f["py"]) == ty_e:
                    f["mode"] = 2
        elif f["mode"] == 2:
            f["px"] = s16(self.rd16(0, f["page"], 2))
            f["py"] = s16(self.rd16(0, f["page"], 4))

        t1, t2 = g["t1"], g["t2"]
        v1, v2 = g["a1"], g["a2"]
        f["dx"] = s16(u16(u16(f["px"]) - t1))
        f["dy"] = s16(u16(u16(f["py"]) - t2))
        f["tx"] = s16(u16(u16(f["px"]) + u16(v1)))
        f["ty"] = s16(u16(u16(f["dy"]) + u16(v2)))
        if f["px"] < 0:
            f["dx"] = 0
        if f["dy"] < 0:
            f["dy"] = 0
        if s16(v1) >= f["limx"]:
            f["dx"] = s16(u16(f["limx"] - u16(v1)))
        if s16(v2) >= f["limy"]:
            f["dy"] = s16(u16(f["limy"] - u16(v2)))
        if f["limx"] < v1:
            f["dx"] = s16((f["limx"] - v1) >> 1)
        if f["limy"] < v2:
            f["dy"] = s16((f["limy"] - v2) >> 1)
        if g["gate"] != 0:
            dxg, dyg = f["dx"], f["dy"]
            if not (t1 <= dxg and dxg <= s16(v1) - s16(t1) and
                    t2 <= dyg and dyg <= s16(v2) - s16(t2)):
                if g["uif"] > 2:
                    g["uif"] = 2
            flag = u16(s8(g["uif"]) & 0xFF)
            if g["sign"] & 1:
                f["dx"] = s16(u16(u16(dxg) - flag))
                f["dy"] = s16(u16(u16(dyg) - flag))
            else:
                f["dx"] = s16(u16(u16(dxg) + flag))
                f["dy"] = s16(u16(u16(dyg) + flag))
        f["tx"] = s16(u16(v1 + u16(f["dx"])))
        f["ty"] = s16(u16(v2 + u16(f["dy"])))
        if (f["limx"] <= f["tx"] or f["limy"] <= f["ty"] or
                f["dx"] < 0 or f["dy"] < 0):
            f["active"] = 1
        self.delta_calc()

        if f["mode"] != 1:
            ret = 1
        elif f["pxt"] != -1:
            if s16(f["px"]) != s16(f["pxt"]):
                ret = 0
            elif s16(f["py"]) != s16(f["page"]):
                ret = 0
            else:
                f["mode"] = 0
                ret = 1
        else:
            tx_e = s16(self.rd16(0, f["page"], 2))
            if s16(f["px"]) != tx_e:
                ret = 0
            else:
                ty_e = s16(self.rd16(0, f["page"], 4))
                ret = 1 if s16(f["py"]) - ty_e == 0 else 0
        return ret

    def fields_line(self, tag):
        f = self.f
        return ("%s mode=%d pxt=%d page=%d px=%d py=%d dx=%d dy=%d tx=%d"
                " ty=%d act=%d" % (tag, s8(f["mode"]), f["pxt"], f["page"],
                                   f["px"], f["py"], f["dx"], f["dy"],
                                   f["tx"], f["ty"], f["active"]))

    def words_line(self):
        w = self.w
        return ("delta xp=%d yp=%d txp=%d typ=%d dxa=%d dya=%d pgx=%d"
                " pgy=%d bx=%d by=%d sx=%d sy=%d" % (
                    w["xp"], w["yp"], w["txp"], w["typ"], w["dxa"],
                    w["dya"], w["pgx"], w["pgy"], w["bx"], w["by"],
                    w["sx"], w["sy"]))

    def cmd(self, parts):
        o = self.out
        c = parts[0]
        if c == "set":
            mode, a, b = int(parts[1]), int(parts[2]), int(parts[3])
            self.set_page(mode, a, b)
            o.append(self.fields_line("set"))
        elif c == "tbl":
            t, p, x, y = (int(v) for v in parts[1:5])
            base, e = self.entry(t, p)
            base[e + 2] = x & 0xFF
            base[e + 3] = (x >> 8) & 0xFF
            base[e + 4] = y & 0xFF
            base[e + 5] = (y >> 8) & 0xFF
            o.append("tbl %d %d %d %d" % (t, p, x, y))
        elif c == "g":
            name, v = parts[1], int(parts[2])
            self.g[name] = v
            o.append("g %s=%d" % (name, v))
        elif c == "f":
            name, v = parts[1], int(parts[2])
            self.f[name] = v
            o.append("f %s=%d" % (name, v))
        elif c == "upd":
            ret = self.scroll_update()
            o.append("upd ret=%d" % ret)
            o.append(self.fields_line("state"))
            o.append(self.words_line())
        elif c == "delta":
            self.delta_calc()
            o.append(self.words_line())
        elif c == "d":
            o.append(self.fields_line("f"))


def run_case(m, lines):
    for ln in lines:
        m.cmd(ln.split())
    return lines


def main():
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "questmenu_golden.c"),
                         os.path.join(SRC, "questmenu.c"),
                         os.path.join(SRC, "camera.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    m = Mirror()
    lines = []

    def add(*ls):
        lines.extend(ls)

    # S1: tablas de paginas (entrada = tbl + page*0x1e0 + 0x90, x/y +2/+4).
    add("tbl 0 0 100 50", "tbl 0 1 200 80", "tbl 1 1 140 88",
        "tbl 2 1 130 77")

    # S2: set_page mode 0 (targets cOtP, px/py = targets).
    add("set 0 3 2")

    # S3: set_page mode 2 (targets (a,b), px/py de tbl2[b]).
    add("set 2 12 1")

    # S4: set_page mode 1 con mode previo 2 (px/py de tbl1[page]).
    add("set 1 5 3")

    # S5: set_page mode 1 con mode previo 0 (px/py intactos).
    add("set 1 7 4")

    # S6: set_page mode 0 y upd en mode 0 con lims a 0 (ajustes dx/dy).
    add("set 0 1 1", "g t1 10", "g t2 10", "g a1 3", "g a2 3", "upd")

    # S7: mode 1 target != -1: aproximacion paso 0x12 y snap.
    add("f mode 1", "f pxt 200", "f page 100", "f px 0", "f py 0",
        "upd", "upd", "upd", "upd", "upd", "upd", "upd", "upd", "upd",
        "upd", "upd")

    # S8: mode 1 target -1: llegada a la tabla -> mode 2, ret 1.
    add("f mode 1", "f pxt -1", "f page 0", "f px 0", "f py 0", "upd",
        "f px 100", "f py 50", "upd", "upd")

    # S9: px negativo -> clamp dx=0; modo 0; ret 1.
    add("f mode 0", "f pxt -5", "f page 10", "upd")

    # S10: gate on, uif 5 -> clamp a 2, sign 0 (suma), rango falla.
    add("f mode 0", "f pxt 100", "f page 100", "f px 100", "f py 100",
        "g t1 90", "g t2 90", "g a1 5", "g a2 5", "g gate 1",
        "g uif 5", "g sign 0", "upd")

    # S11: rango OK (sin clamp), sign 1 (resta), lims 200/20 y active=0.
    add("f mode 0", "f pxt 50", "f page 50", "f px 50", "f py 50",
        "g t1 0", "g t2 0", "g a1 100", "g a2 100", "g uif 2",
        "g sign 1", "f limx 200", "f limy 200", "f limpx 20",
        "f limpy 20", "upd", "d")

    # S12: delta_calc directo: dx>4 paginas, dy>0, clamps de limites.
    add("f dx 95", "f dy 40", "f tx 100", "f ty 95", "f limpx 10",
        "f limpy 10", "delta", "f dx -40", "delta")

    run_case(m, lines)

    inp = "\n".join(lines) + "\n"
    r = subprocess.run([BIN], input=inp, capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO driver rc=%d\n%s" % (r.returncode, r.stderr))
        return 1
    got = [l for l in r.stdout.splitlines() if l.strip()]
    exp = m.out
    ok = True
    for i, (e, g) in enumerate(zip(exp, got)):
        if e != g:
            print("FALLO linea %d:\n  esperado: %s\n  obtenido: %s" % (
                i + 1, e, g))
            ok = False
    if len(exp) != len(got):
        print("FALLO largo: esperado %d lineas, obtenido %d" % (
            len(exp), len(got)))
        for l in exp[len(got):]:
            print("  falta: %s" % l)
        for l in got[len(exp):]:
            print("  sobra: %s" % l)
        ok = False
    if not ok:
        return 1
    print("questmenu_test: %d lineas OK (S1-S12, scroller @0x34098)" %
          len(got))
    return 0


if __name__ == "__main__":
    sys.exit(main())
