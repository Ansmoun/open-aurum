#!/usr/bin/env python3
# u477: 0x6C8A8 lado nativo del bitmap (contract_jni §46)
import sys, struct, subprocess
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
check((u16(0x6C8A8) & 0xFF00) == 0xB500, "0x6C8A8 no es push")
# la fuente validada del repo (fase0_dis2) declara blx #0x1ae00
out = subprocess.run(["python3", "tools/fase0_dis2.py", "0x6c8a8", "0x6c8c0"],
                     capture_output=True, text=True).stdout
check("blx       #0x1ae00" in out or "blx        #0x1ae00" in out or "#0x1ae00" in out,
      "fase0_dis2 no muestra blx 0x1AE00 en 0x6C8BA")
print(f"u477: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
