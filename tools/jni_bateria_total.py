#!/usr/bin/env python3
"""u486: bateria total - ejecuta los 47 oraculos jni_uXXX_audit.py y exige
TODO CONFORME + exit 0 en cada uno. Falla si alguno falla."""
import glob, re, subprocess, sys

scripts = sorted(glob.glob("tools/jni_u*_audit.py"),
                 key=lambda p: int(re.search(r"u(\d+)", p).group(1)))
fallos = []
for s in scripts:
    r = subprocess.run([sys.executable, s], capture_output=True, text=True)
    ok = r.returncode == 0 and "TODO CONFORME" in r.stdout
    print(f"{s}: {'OK' if ok else 'FALLA (exit=' + str(r.returncode) + ')'}")
    if not ok:
        fallos.append((s, r.stdout[-500:], r.stderr[-500:]))

print(f"total: {len(scripts)} oraculos, {len(scripts)-len(fallos)} conformes, {len(fallos)} fallando")
if fallos:
    for s, out, err in fallos:
        print(f"--- FALLA {s}\n{out}\n{err}")
    sys.exit(1)
print("TODO CONFORME")
