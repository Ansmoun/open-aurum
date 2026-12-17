#!/usr/bin/env python3
"""Espejo del golden de updateGrenade (u548).

Modelo (0x525ec..0x527f0, §14.1) sobre 2 records de 0x24:
  act == 0 -> sin procesar (el dump SIEMPRE imprime ambos records)
  historial: h12 = sub6; h14 = h10; sub6 = x; h10 = suby
  hit: lista de unidades (indices); unidad viva (s8 st != 4) con
       within(x, y, ux, uy-0x14) -> hit si d < 0 o (u32)d <= 0x270
  si no hit: tgt vivo -> within <= 0x270; tgt muerto -> tgt = None;
             tgt None -> close(x, y, 0x26, 0x26, sub2, sub4) != 0
  timer++; explota si (s8)timer > 0x1e o hit:
     SHAKE 2 4; TX = (x, y); FX x y 1 0 0x12 tft; HTL x y 0x1081 fly;
     act = 0; CNT = 1
  si no avanza: x += velx*dirX; suby += vely*dirY (u16); pasos--;
     si (s8)pasos < 0: dir = getDir(x+0xf, suby+0xf, tx2, ty2);
     pasos = rnd(2)+1
"""
import struct
import subprocess
import sys

BIN = "/tmp/grenadeupd_golden_bin"


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def s8(v):
    return struct.unpack("<b", bytes([v & 0xFF]))[0]


def s32(v):
    return struct.unpack("<i", struct.pack("<I", v & 0xFFFFFFFF))[0]


def within(x1, y1, x2, y2):
    return s32((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2))


def close(px, py, w, h, ux, uy):
    if px <= ux <= px + w and py <= uy:
        ph = s32((py + h) & 0xFFFFFFFF)
        return ((((py + h) >> 31) - (uy >> 31)) +
                (1 if uy <= ph else 0)) & 0xFF
    return 0


def get_dir(x1, y1, x2, y2):
    dy = y2 - y1
    if x2 == x1:
        return 4 if dy < 0 else 0
    if x2 - x1 < 1:
        if dy < 1:
            return 3 - (1 if dy == 0 else 0)
        return 1
    if dy < 1:
        return 6 - (1 if dy != 0 else 0)
    return 7


class Rec(object):
    def __init__(self):
        self.act = self.timer = self.pasos = self.dir = 0
        self.velx = self.vely = 0
        self.x = self.suby = self.sub2 = self.sub4 = 0
        self.h10 = self.h12 = self.h14 = self.sub6 = 0
        self.tgt = None
        self.fly = 0


def espejo(cases):
    out = []
    for c in cases:
        recs = [Rec() for _ in range(2)]
        for i, r in enumerate(c["grec"]):
            (recs[i].act, recs[i].timer, recs[i].pasos, recs[i].dir,
             recs[i].velx, recs[i].vely) = r
        for i, r in enumerate(c["gpos"]):
            (recs[i].x, recs[i].suby, recs[i].sub2, recs[i].sub4) = r
        for i, r in enumerate(c["gtgt"]):
            recs[i].tgt = None if r[0] < 0 else r[0]
            recs[i].fly = r[1] & 0xFFFFFFFF
        units = c["units"]
        ulist = c["ulist"]
        dirtab = c["dirtab"]
        tft = c["tft"]
        rnd_q = list(c["rnd"])
        cnt_out = 0
        tx = ty = 0
        dump = []
        for ri, rec in enumerate(recs):
            if rec.act != 0:
                rec.h12 = rec.sub6 & 0xFFFF
                rec.h14 = rec.h10 & 0xFFFF
                rec.sub6 = rec.x & 0xFFFF
                rec.h10 = rec.suby & 0xFFFF
                x = s16(rec.x)
                y = s16(rec.suby)
                hit = False
                n = s8(c["cnt1"])
                for i in range(n):
                    u = units[ulist[i]]
                    if s8(u[0]) == 4:
                        continue
                    d = within(x, y, s16(u[1]), s16(u[2]) - 0x14)
                    sign = (d & 0xFFFFFFFF) >> 31
                    carry = 1 if 0x270 >= (d & 0xFFFFFFFF) else 0
                    if sign + carry:
                        hit = True
                        break
                if not hit:
                    tgt = rec.tgt
                    if tgt is not None:
                        if s8(units[tgt][0]) == 4:
                            rec.tgt = None
                        elif within(x, y, s16(units[tgt][1]),
                                    s16(units[tgt][2]) - 0x14) <= 0x270:
                            hit = True
                    elif close(x, y, 0x26, 0x26, s16(rec.sub2),
                               s16(rec.sub4)) != 0:
                        hit = True
                timer = (rec.timer + 1) & 0xFF
                rec.timer = timer
                if s8(timer) > 0x1e or hit:
                    out.append("SHAKE 2 4")
                    tx = x
                    ty = y
                    out.append("FX %d %d 1 0 24 %d" % (x, y, tft))
                    out.append("HTL %d %d 4225 %d" % (x, y, rec.fly))
                    rec.act = 0
                    cnt_out = 1
                else:
                    d = s8(rec.dir)
                    rec.x = (rec.x + s8(rec.velx) *
                             s8(dirtab[d][0])) & 0xFFFF
                    rec.suby = (rec.suby + s8(rec.vely) *
                                s8(dirtab[d][1])) & 0xFFFF
                    pasos = (rec.pasos - 1) & 0xFF
                    rec.pasos = pasos
                    if s8(pasos) < 0:
                        tgt = rec.tgt
                        if tgt is not None:
                            x2 = s16(units[tgt][1])
                            y2 = s16(units[tgt][2])
                        else:
                            x2 = s16(rec.sub2)
                            y2 = s16(rec.sub4)
                        rec.dir = get_dir(s16(rec.x) + 0xf,
                                          s16(rec.suby) + 0xf,
                                          x2, y2) & 0xFF
                        v = rnd_q.pop(0) if rnd_q else 0
                        rec.pasos = (v + 1) & 0xFF
            dump.append(
                "R %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d" % (
                    ri, rec.act, rec.timer, rec.pasos, rec.dir,
                    rec.velx, rec.vely, rec.x, rec.suby, rec.sub2,
                    rec.sub4, rec.h10, rec.h12, rec.h14,
                    -1 if rec.tgt is None else rec.tgt))
        out.extend(dump)
        out.append("CNT %d" % cnt_out)
        out.append("TX %d %d" % (tx, ty))
        out.append("END")
    return out


def feed_of(cases):
    feed = []
    for c in cases:
        for u, r in sorted(c["units"].items()):
            feed.append("urec %d %d %d %d" % (u, r[0], r[1], r[2]))
        for i, u in sorted(c["ulist"].items()):
            feed.append("ulist %d %d" % (i, u))
        feed.append("cnt1 %d" % c["cnt1"])
        for d, (dx, dy) in sorted(c["dirtab"].items()):
            feed.append("dir %d %d %d" % (d, dx, dy))
        for i, r in enumerate(c["grec"]):
            feed.append("grec %d %d %d %d %d %d %d" % ((i,) + r))
        for i, r in enumerate(c["gpos"]):
            feed.append("gpos %d %d %d %d %d" % ((i,) + r))
        for i, r in enumerate(c["gtgt"]):
            feed.append("gtgt %d %d %d" % ((i,) + r))
        feed.append("tft %d" % c["tft"])
        for v in c["rnd"]:
            feed.append("rnd %d" % v)
        feed.append("end")
    return "".join(l + "\n" for l in feed)


def main():
    cases = [
        dict(  # explota por timer > 0x1e
            units={0: (1, 500, 500)},
            ulist={}, cnt1=0, dirtab={0: (1, 1), 1: (-1, -1)},
            grec=[(1, 0x1e, 5, 0, 3, 4)],
            gpos=[(300, 400, 310, 410)],
            gtgt=[(-1, 0x55aa)], tft=9, rnd=[]),
        dict(  # hit por lista de unidades (within <= 0x270)
            units={0: (1, 310, 430), 1: (4, 0, 0)},
            ulist={0: 0, 1: 1}, cnt1=2, dirtab={0: (2, 3)},
            grec=[(1, 0, 5, 0, 2, 2)],
            gpos=[(300, 400, 310, 410)],
            gtgt=[(-1, 0)], tft=7, rnd=[]),
        dict(  # tgt muerto -> NULL, luego avanza y retarget sin tgt
            units={0: (4, 0, 0)},
            ulist={}, cnt1=0, dirtab={0: (1, 0), 1: (0, 1), 2: (-1, 0),
                                      3: (0, -1), 4: (1, 1)},
            grec=[(1, 0, 1, 0, 1, 1)],
            gpos=[(300, 400, 290, 390)],
            gtgt=[(0, 7)], tft=7, rnd=[1]),
        dict(  # hit por tgt vivo + close sin tgt en el otro record
            units={0: (1, 302, 404)},
            ulist={}, cnt1=0, dirtab={0: (1, 1)},
            grec=[(1, 0, 3, 0, 1, 1), (1, 0, 3, 1, 1, 1)],
            gpos=[(300, 400, 301, 401), (1000, 1000, 1013, 1013)],
            gtgt=[(0, 3), (-1, 0)], tft=5, rnd=[]),
        dict(  # record inactivo + historial del activo
            units={0: (1, 0, 0)},
            ulist={0: 0}, cnt1=1, dirtab={0: (1, 1)},
            grec=[(0, 9, 9, 9, 9, 9), (1, 0, 2, 2, 1, 1)],
            gpos=[(0, 0, 0, 0), (500, 600, 505, 605)],
            gtgt=[(-1, 0), (-1, 0)], tft=7, rnd=[0]),
        dict(  # timer 0x1f exacto + dir negativa + pasos 0 -> retarget
            units={0: (1, 900, 900)},
            ulist={}, cnt1=0, dirtab={0: (-128, -128), 1: (127, 127),
                                      2: (3, -3), 3: (-3, 3)},
            grec=[(1, 0x1e, 0, 3, 0x80, 0x7f)],
            gpos=[(1000, 1000, 995, 995)],
            gtgt=[(-1, 0xffff)], tft=7, rnd=[2]),
        dict(  # ambos records activos, wraps u16
            units={},
            ulist={}, cnt1=0, dirtab={0: (1, 1), 1: (-1, 1), 2: (1, -1),
                                      3: (-1, -1), 4: (2, 2)},
            grec=[(1, 0, 1, 0, 127, 127), (1, 0, 1, 1, 0x80, 0x80)],
            gpos=[(65530, 5, -3, -4), (3, 65530, 4, 5)],
            gtgt=[(-1, 1), (-1, 2)], tft=7, rnd=[0, 1]),
    ]

    r = subprocess.run([BIN], input=feed_of(cases).encode(),
                       capture_output=True)
    if r.returncode != 0:
        print("FALLO driver rc=%d" % r.returncode)
        print(r.stderr.decode())
        return 1
    got = r.stdout.decode().split()
    want = espejo(cases)
    wanttok = []
    for line in want:
        wanttok.extend(line.split())
    if got != wanttok:
        open("/tmp/want.txt", "w").write("\n".join(want))
        open("/tmp/got.txt", "w").write(
            "\n".join(r.stdout.decode().splitlines()))
        print("FALLO golden updateGrenade (dump en /tmp/want.txt,"
              " /tmp/got.txt)")
        for i, (a, b) in enumerate(zip(wanttok, got)):
            if a != b:
                print("primer diff token %d: esperado %s obtenido %s" %
                      (i, a, b))
                print("contexto esp:", wanttok[max(0, i - 6):i + 6])
                print("contexto obt:", got[max(0, i - 6):i + 6])
                break
        else:
            print("longitud distinta: %d vs %d" % (len(wanttok), len(got)))
        return 1
    print("OK %d casos (%d tokens)" % (len(cases), len(wanttok)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
