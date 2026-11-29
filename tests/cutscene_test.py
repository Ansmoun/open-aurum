#!/usr/bin/env python3
"""Golden test de setCutScene @0x3516c (port/src/cutscene.{h,c}).

Referencia independiente: los 16 cutsceneData_N.dat cumplen
size == 6*n + 3, cabecera [0x01][u16 LE = 3*n]; el CLI `cutscene <id>` debe
volcar exactamente n steps de 3 shorts y el estado inicial del motor
(count 0, init 1, effect -1, pass 0, checkFinishScene a 1).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

fails = 0
for cid in range(16):
    raw = open(os.path.join(ASSETS, "cutsceneData",
                            "cutsceneData_%d.dat" % cid), "rb").read()
    assert len(raw) >= 3 and len(raw) % 6 == 3, cid
    n = (len(raw) - 3) // 6
    assert struct.unpack_from("<H", raw, 1)[0] == 3 * n, cid
    steps = [struct.unpack_from("<3h", raw, 3 + j * 6) for j in range(n)]

    out = subprocess.run([BIN, ASSETS, "cutscene", str(cid)],
                         capture_output=True, text=True).stdout
    out = out.strip().splitlines()
    hdr = out[0].split()
    ok = (hdr[0] == "CS" and int(hdr[1]) == cid and hdr[2] == "total"
          and int(hdr[3]) == n and hdr[4:] == ["count", "0", "init", "1",
                                               "effect", "-1", "pass", "0"])
    body = [tuple(map(int, l.split()[2:])) for l in out[1:]]
    ok = ok and body == steps
    if not ok:
        fails += 1
        print("FALLA cutscene", cid)
    else:
        print("cutscene %2d OK (%d steps)" % (cid, n))

print("cutscene_test:", "OK" if fails == 0 else "%d fallos" % fails)
sys.exit(1 if fails else 0)
