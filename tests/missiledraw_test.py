#!/usr/bin/env python3
"""Espejo del golden de drawMissile (u547).

Modelo (0x4b620..0x4b6d4, §5.4):
  GRP_SetColor(0xff0000)
  para cada record i de 15 en missileData (0x14 bytes, fin 0x12c):
    id = (s16)rec[0]; si id + 0x64 == 0 -> skip
    t = (s16)rec[0xa]
    r6 = (s16)*(directPoint + (t*16 - t)*0x20 + 0xa6)
    x = (s16)rec[2] - (s16)fieldMap[0x519e]
    y = (s16)rec[4] - (s16)fieldMap[0x51a0] - 0x12
    img = *(gamePlayingImg + 0xe8) = 0x4000 + 0x3a*0x20 = 0x4740
    r6 == 0: SUB img x y 16 16 16 0 1 1
    resto:   SUB img x y 16 16 0 0 1 1
"""
import struct
import subprocess
import sys

BIN = "/tmp/missiledraw_golden_bin"
SLACK = 0x100000


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def espejo(cases):
    out = []
    for camx, camy, recs, celdas in cases:
        out.append("SETC 16711680")
        direct = {}
        for t, r6 in celdas:
            direct[t] = r6
        for i in range(15):
            id_, rx, ry, t = recs[i] if i < len(recs) else (0, 0, 0, 0)
            if s16(id_) + 0x64 == 0:
                continue
            tt = s16(t)
            r6 = s16(direct.get(tt, 0))
            x = s16(rx) - s16(camx)
            y = s16(ry) - s16(camy) - 0x12
            a6 = 0x10 if r6 == 0 else 0
            out.append("SUB %d %d %d 16 16 %d 0 1 1" % (0x4740, x, y, a6))
        out.append("END")
    return out


def main():
    cases = [
        (100, 50, [(1, 200, 150, 1), (2, 10, 20, 2)],
         [(1, 0), (2, 7)]),
        (0, 0, [(-0x64, 30, 40, 0), (5, 50, 60, 1), (0x7fff, 70, 80, 0)],
         [(1, 1)]),
        (0xFFFF, 0x8000, [(3, 0x7FFF, 0x8000, -2), (4, 100, 100, 2)],
         [(-2, 0x8000), (2, 0)]),
        (5, 7, [], []),
        (5, 7, [(1, 1000, 2000, 3), (1, 3, 3, -1)],
         [(3, 0x10), (-1, 0xfffe)]),
        (0, 0, [(1, 65535, 65534, 0)], [(0, 0)]),
        (0x7FFF, 0x7FFF, [(9, 0, 0, 5)], [(5, 5)]),
    ]

    feed = []
    for camx, camy, recs, celdas in cases:
        feed.append("cam %d %d" % (camx, camy))
        for t, r6 in celdas:
            feed.append("cel %d %d" % (t, r6))
        for i, r in enumerate(recs):
            feed.append("mrec %d %d %d %d %d" % (i, r[0], r[1], r[2], r[3]))
        feed.append("end")
    stdin = "\n".join(feed) + "\n"

    r = subprocess.run([BIN], input=stdin.encode(), capture_output=True)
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
        print("FALLO golden drawMissile")
        print("esperado:", " | ".join(want))
        print("obtenido:", " ".join(got))
        return 1
    print("OK %d casos (%d tokens)" % (len(cases), len(wanttok)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
