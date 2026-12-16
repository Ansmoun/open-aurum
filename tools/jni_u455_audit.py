#!/usr/bin/env python3
# u455: llamadores de wrappers de nativos nuevos (contract_jni §32)
import sys
sys.path.insert(0, "tools")
from jni_u435_audit import census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
r = census([0x1C8C4, 0x1C968, 0x1C9D8, 0x1CBD8], 0x10000, 0x74000)
check(0x3FF1E in r[0x1C8C4], "rPI sin llamador 0x3FF1E")
check(0x60CEC in r[0x1C968], "startVib sin llamador 0x60CEC")
check(len(r[0x1C9D8]) == 0, "stopVib: bl inesperado " + str([hex(x) for x in r[0x1C9D8]]))
check(0x6E288 in r[0x1CBD8] and 0x6E348 in r[0x1CBD8], "cBB llamadores")
print(f"u455: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
