#!/usr/bin/env python3
"""Espejo del golden de drawGrenade (u546).

Modelo (0x4b5a8..0x4b606, §5.3):
  para cada record i de 2 en grenadeSlot:
    rec[0] (u8) == 0 -> skip
    (s8)rec[1] <= 2  -> skip
    frame = (int)g_nGameCounter % 3 (signed)
    img = effect_image[frame + 0x37] = 0x3000 + ((cnt % 3) + 0x37)*0x10
    x = (s16)rec[+6] - (s16)fieldMap[0x519e]
    y = (s16)rec[+8] - (s16)fieldMap[0x51a0]
    IMG <img> <x> <y> 4 1
"""
import struct
import subprocess
import sys

BIN = "/tmp/grenadedraw_golden_bin"


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def espejo(cases):
    out = []
    for camx, camy, cnt, recs in cases:
        for act, tipo, rx, ry in recs:
            if act == 0:
                continue
            stipo = struct.unpack("<b", bytes([tipo & 0xFF]))[0]
            if stipo <= 2:
                continue
            frame = struct.unpack("<i", struct.pack("<I", cnt & 0xFFFFFFFF))[0]
            r = abs(frame) % 3
            if frame < 0:
                r = -r
            img = 0x3000 + (r + 0x37) * 0x10
            x = s16(rx) - s16(camx)
            y = s16(ry) - s16(camy)
            out.append("IMG %d %d %d 4 1" % (img, x, y))
        out.append("END")
    return out


def main():
    cases = [
        (100, 50, 0, [(1, 3, 200, 150)]),
        (0, 0, 1, [(1, 3, 10, 20), (0, 3, 30, 40), (1, 2, 50, 60),
                   (1, 0xff, -5, -10)]),
        (0xFFFF, 0x8000, 0xFFFFFFFF, [(1, 4, 0x7FFF, 0x8000),
                                      (2, 0x80, -0x8000, 0x7FFF)]),
        (5, 7, 3, []),            # records vacios -> defaults (.bss)
        (5, 7, 4, [(3, 0x81, 1000, 2000), (1, 0x83, 3, 3)]),
        (0, 0, 7, [(1, 3, 65535, 65534)]),
        (0x7FFF, 0x7FFF, 100, [(1, 0x7F, 0, 0)]),
    ]

    feed = []
    for camx, camy, cnt, recs in cases:
        feed.append("cam %d %d" % (camx, camy))
        feed.append("cnt %u" % (cnt & 0xFFFFFFFF))
        for i, r in enumerate(recs):
            if len(r) == 4:
                feed.append("grec %d %d %d %d %d" % (i, r[0], r[1], r[2], r[3]))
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
        print("FALLO golden drawGrenade")
        print("esperado:", " | ".join(want))
        print("obtenido:", " ".join(got))
        return 1
    print("OK %d casos (%d tokens)" % (len(cases), len(wanttok)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
