#!/usr/bin/env python3
"""Golden test de setCutScene @0x3516c (port/src/cutscene.{h,c}).

Referencia independiente del asm (ELF 0x2516c): la cabecera u16 pasa por
idiv 6 (0x351a6 movs r1,#6 + blx 0x7e9b8) -> total = hdr/6; cada step es
malloc(0xc) + 6 readDataShort (0x351d6..0x351f2). Formato real de los 16
cutsceneData_N.dat: [u8 0x01][u16 LE = 6*n][n x 6 shorts LE], es decir
size == 12*n + 3. El CLI `cutscene <id>` debe volcar exactamente n steps
de 6 shorts y el estado inicial del motor (count 0, init 1, effect -1,
pass 0; checkFinishScene[i] = 0 en la carga, 0x351c0..0x351c8).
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
    assert len(raw) >= 3 and len(raw) % 12 == 3, cid
    n = (len(raw) - 3) // 12
    assert struct.unpack_from("<H", raw, 1)[0] == 6 * n, cid
    steps = [struct.unpack_from("<6h", raw, 3 + j * 12) for j in range(n)]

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
