#!/usr/bin/env python3
# u484: ampliación índice §44bis (contract_jni §44bis)
import sys, re
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
s = open("docs/contract_jni.md").read()
secs = set(re.findall(r"^###+ §?(\d+bis|\d+)", s, re.M))
for want in ["45", "45bis", "46", "47", "47bis", "48", "44bis"]:
    check(want in secs, f"falta sección {want}")
check("QUINTA confirmación" in s, "falta nota de quinta confirmación")
print(f"u484: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
