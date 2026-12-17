#!/usr/bin/env python3
"""Espejo del golden de callBossReadyAttackEffect (u549).

Modelo (0x5caa0..0x5cb2e, §10.1):
  v0 = getBossDataValue(tipo, fase, bossSkillNum*3 + 7)
  tipo (s16) != 0x72 -> nada
  v0 == 0x23 y arg2 == 1 -> FX (x, y+0x3c, 0, dir, 0x14, tft[0x14])
  v0 == 0x24 y arg2 in {5,2} -> FX (x-0x3c, y-0x73, 1, dir, 0x5b,
                                    tft[0x5b])
  x = (s16)boss[+0x92], y = (s16)boss[+0x94], dir = (s8)boss[+0x97]
"""
import struct
import subprocess
import sys

BIN = "/tmp/bossready_golden_bin"


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def s8(v):
    return struct.unpack("<b", bytes([v & 0xFF]))[0]


def espejo(cases):
    out = []
    for c in cases:
        tipo = s16(c["tipo"])
        fase = s8(c["fase"])
        bsn = c["bsn"]
        v0 = c["bdv"].get((tipo, fase, bsn * 3 + 7), 0)
        if tipo == 0x72:
            x = s16(c["x"])
            y = s16(c["y"])
            d = s8(c["dir"])
            if v0 == 0x23 and c["arg2"] == 1:
                out.append("FX %d %d 0 %d 20 %d" %
                           (x, y + 0x3c, d, c["tft"].get(0x14, 0)))
            elif v0 == 0x24 and c["arg2"] in (5, 2):
                out.append("FX %d %d 1 %d 91 %d" %
                           (x - 0x3c, y - 0x73, d, c["tft"].get(0x5b, 0)))
        out.append("END")
    return out


def main():
    cases = [
        dict(tipo=0x72, fase=1, x=500, y=300, dir=2, arg2=1, bsn=0,
             bdv={(0x72, 1, 7): 0x23}, tft={0x14: 33}),
        dict(tipo=0x72, fase=1, x=500, y=300, dir=0xfe, arg2=5, bsn=1,
             bdv={(0x72, 1, 10): 0x24}, tft={0x5b: 12}),
        dict(tipo=0x72, fase=2, x=500, y=300, dir=1, arg2=2, bsn=1,
             bdv={(0x72, 2, 10): 0x24}, tft={0x5b: 12}),
        dict(tipo=0x71, fase=0, x=500, y=300, dir=0, arg2=1, bsn=0,
             bdv={(0x71, 0, 7): 0x23}, tft={0x14: 33}),
        dict(tipo=0x72, fase=0, x=0, y=0, dir=0xff, arg2=3, bsn=2,
             bdv={(0x72, 0, 13): 0x24}, tft={}),
        dict(tipo=0x72, fase=1, x=500, y=300, dir=3, arg2=1, bsn=0,
             bdv={(0x72, 1, 7): 0x24}, tft={0x14: 33, 0x5b: 9}),
        dict(tipo=0x74, fase=3, x=-5, y=-7, dir=0x80, arg2=5, bsn=4,
             bdv={(0x74, 3, 19): 0x24}, tft={0x5b: 1}),
    ]

    feed = []
    for c in cases:
        feed.append("boss %d %d %d %d %d" %
                    (c["tipo"], c["fase"] & 0xFF, c["x"], c["y"],
                     c["dir"] & 0xFF))
        feed.append("arg2 %d" % c["arg2"])
        feed.append("bsn %d" % c["bsn"])
        for (t, f, i), v in sorted(c["bdv"].items()):
            feed.append("bdv %d %d %d %d" % (t, f, i, v))
        for i, v in sorted(c["tft"].items()):
            feed.append("tft %d %d" % (i, v))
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
        print("FALLO golden callBossReadyAttackEffect")
        print("esperado:", " | ".join(want))
        print("obtenido:", " ".join(got))
        return 1
    print("OK %d casos (%d tokens)" % (len(cases), len(wanttok)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
