#!/usr/bin/env python3
# u458: refs a claves y etiquetas de red (contract_jni §34)
import sys
sys.path.insert(0, "tools")
from jni_u435_audit import census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
r = census([0x1D7AC, 0x296F6, 0x1E78A, 0x1EA90], 0x10000, 0x74000)
check(0x1D7AC in r[0x1D7AC], "add 0x1D7AC no alcanzable")
check(0x296F6 in r[0x296F6], "add 0x296F6 no alcanzable")
print(f"u458: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
