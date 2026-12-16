#!/usr/bin/env python3
# u461: UPLOAD/DOWN son UI, no nativos (contract_jni §36)
import sys
sys.path.insert(0, "tools")
from jni_u435_audit import census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
r = census([0x1E760], 0x10000, 0x74000)
# la función UI llama a bladeLevel y a las rutinas de dibujo observadas
r2 = census([0x61964, 0x60998, 0x61670], 0x10000, 0x74000)
check(0x1E77E in r2[0x61964], "bladeLevel no llamado desde 0x1E77E")
check(0x1E79A in r2[0x60998], "sub_60998 no llamado desde 0x1E79A")
check(0x1E7AC in r2[0x61670], "sub_61670 no llamado desde 0x1E7AC")
print(f"u461: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
