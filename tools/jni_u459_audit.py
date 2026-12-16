#!/usr/bin/env python3
# u459: wrappers UPLOAD/DOWN y llamadores (contract_jni §35)
import sys
sys.path.insert(0, "tools")
from jni_u435_audit import census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
r = census([0x1E760, 0x1EA0C], 0x10000, 0x74000)
check(0x40ED4 in r[0x1E760], "UPLOAD sin llamador 0x40ED4")
check(0x40F26 in r[0x1EA0C], "DOWN sin llamador 0x40F26")
print(f"u459: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
