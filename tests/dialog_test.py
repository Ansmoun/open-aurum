#!/usr/bin/env python3
"""Golden test del subsistema de dialogos (loadDialogBuffer @0x5a77c).

Referencia independiente en Python del formato REAL extraido del binario:
    [count u8] + count x [speaker u16 LE][len u16 LE][payload len B]
Se compara contra el volcado hex del port C (modo `dialog`) para TODAS las
escenas de los 3 idiomas (419 x 3 archivos).
"""
import glob
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")


def parse_ref(d):
    """Parse de referencia. Devuelve lista (speaker, len, payload) o None."""
    cnt = d[0]
    i = 1
    ents = []
    for _ in range(cnt):
        if i + 4 > len(d):
            return None
        sp = d[i] | (d[i + 1] << 8)
        ln = d[i + 2] | (d[i + 3] << 8)
        i += 4
        if i + ln > len(d):
            return None
        ents.append((sp, ln, bytes(d[i:i + ln])))
        i += ln
    if i != len(d):
        return None
    return ents


def c_dump(lang, scene):
    r = subprocess.run([BIN, ASSETS, "dialog", str(lang), str(scene)],
                       capture_output=True, timeout=30)
    if r.returncode != 0:
        return None
    return r.stdout.decode("latin-1")  # payload es binario; latin-1 = 1:1


def main():
    sets = {0: "EDIADATA*.dat", 1: "SDIADATA*.dat",
            2: "JDIADATA*.dat", 3: "diaData/diaData_*.dat"}
    total = ok = fail = skipped = 0
    for lang, pattern in sets.items():
        for path in sorted(glob.glob(os.path.join(ASSETS, pattern))):
            scene = int("".join(c for c in os.path.basename(path) if c.isdigit()))
            ref = parse_ref(open(path, "rb").read())
            got = c_dump(lang, scene)
            total += 1
            if ref is None and got is None:
                skipped += 1  # ambos fallan (p.ej. EDIADATA93)
                continue
            if (ref is None) != (got is None):
                fail += 1
                print(f"FALLO (uno parsea y el otro no): {path}")
                continue
            if ref is None:
                continue
            expect = "\n".join(f"{e} {sp} {ln} {pay.hex()}"
                               for e, (sp, ln, pay) in enumerate(ref))
            body = got.strip()
            if body != expect:
                fail += 1
                print(f"FALLO (contenido): {path}")
                continue
            ok += 1
    print(f"DIALOG GOLDEN: ok={ok} fail={fail} ambos-fallan={skipped} de {total}")
    return 1 if fail else 0


if __name__ == "__main__":
    sys.exit(main())
