#!/usr/bin/env python3
"""Golden de itemUseFirstIdx @ELF 0x65344..0x6537a (u139). Espejo
Python INDEPENDIENTE del port port/src/inventory.c
(inven_item_use_first_idx). Compila tests/inventory_golden.c + port/src
(inventory/item/question) con el modo ufi.

Fuente: desensamblado capstone 0x65344..0x6537a (sin llamadas ni
globals, funcion pura):
  - r6 = 0x6a*r1 (muls @0x6534c); r3 = k; b 0x6536a (while: condicion
    (s8)k < r1 ANTES de iterar @0x6536a-70).
  - Cuerpo @0x65350-8: r4 -= 0x6a; rec = arr + 0x6a*r1 + r4 = record
    de indice count-1-k; rid = (s16)ldrsh [rec] @0x65354; rid == r2 ->
    ret = (u8)((r1-1) - k) @0x6535a-60, return (s8)ret @0x65374-6.
  - k = (u8)(k+1) @0x65364-8; agotado -> r3 = 0xff @0x65372, return -1.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/inven_ufi_golden_bin"

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(TESTS, "inventory_golden.c"),
                     os.path.join(SRC, "inventory.c"),
                     os.path.join(SRC, "item.c"),
                     os.path.join(SRC, "question.c"),
                     os.path.join(SRC, "rng.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
if cc.stderr.strip():
    print("WARNINGS:", cc.stderr)
    sys.exit(1)


def run_c(*args):
    out = subprocess.run([BIN] + [str(a) for a in args],
                         capture_output=True, text=True).stdout.strip()
    return int(out)


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def mirror_ufi(recs, target):
    """itemUseFirstIdx 1:1: barrido descendente, primer match desde el
    final -> su indice; si no, -1."""
    count = len(recs)
    k = 0
    while k < count:
        rid = recs[count - 1 - k][0]
        if rid >= 0x8000:
            rid -= 0x10000
        if rid == target:
            return ((count - 1 - k) & 0xFF) - 256 \
                if ((count - 1 - k) & 0xFF) > 127 else (count - 1 - k) & 0xFF
        k += 1
    return -1


def case(name, recs, target):
    args = ["ufi", len(recs), target]
    args += [f"{r}:{c}" for (r, c) in recs]
    eq(name, mirror_ufi(recs, target), run_c(*args))


# 1. Un solo record que matchea (indice count-1, k=0).
case("single_match", [(706, 2)], 706)

# 2. Match en el ultimo record (k=0).
case("match_last", [(700, 1), (713, 2), (706, 5)], 706)

# 3. Match en el medio: devuelve el indice del ULTIMO match.
case("match_middle_last_wins", [(706, 1), (700, 1), (706, 3)], 706)

# 4. Match en el primer record (k=count-1, indice 0).
case("match_first", [(700, 1), (713, 1), (706, 1)], 700)

# 5. Sin match -> -1.
case("no_match", [(700, 1), (713, 2)], 706)

# 6. count = 0 -> while no itera -> -1.
case("empty", [], 706)

# 7. Todos iguales: devuelve count-1 (el mas cercano al final).
case("all_same", [(706, 1)] * 5, 706)

# 8. Duplicados alternos: devuelve el ultimo indice con ese id.
case("dup_alternate", [(706, 1), (700, 1), (706, 1), (700, 1), (706, 1)],
     700)

# 9. id negativo (-1, hueco 0xffff via s16): matchea huecos.
case("neg_id_gap", [(0xFFFF, 0), (706, 2), (0xFFFF, 0)], -1)

# 10. id negativo sin huecos -> -1.
case("neg_id_none", [(706, 1), (700, 1)], -1)

# 11. Barrido de 10 records mezclados, target en la posicion 7.
case("ten_mixed",
     [(700, 1), (713, 1), (700, 1), (706, 1), (700, 1), (713, 1),
      (700, 1), (706, 1), (713, 1), (700, 1)], 706)

# 12. id 0 (weapon-type 0): NO debe tocar rama weapon, comparacion
# plana de id; registro con id 0 y count 0 matchea.
case("zero_id", [(700, 1), (0, 0), (706, 1)], 0)

print(f"inven_ufi: {checks} checks, {len(FAILS)} fallos")
if FAILS:
    for f in FAILS:
        print("  FALLO:", f)
    sys.exit(1)
