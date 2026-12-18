#!/usr/bin/env python3
"""Golden test espejo para u567: getSetBonusValue @0x62654 (contract_inventario §8.1).

Espejo Python independiente de la semantica ASM verificada con capstone.
"""
import subprocess
import sys
import os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")


def mirror_get_set_bonus_value(set_idx, level, table):
    """Espejo de getSetBonusValue @0x62654."""
    if set_idx < 0:
        return 0

    rec_off = set_idx * 8
    stat_id = table[rec_off + 4] | (table[rec_off + 5] << 8)
    if stat_id & 0x8000:
        stat_id -= 0x10000

    base = table[rec_off + 6] | (table[rec_off + 7] << 8)
    if base & 0x8000:
        base -= 0x10000

    if stat_id == 0x1d:  # 29
        return base
    if level <= 0x63:  # 99
        return base
    if (stat_id & 0xffff) > 0x21:
        return base

    increments = {
        0: 1000, 1: 500, 4: 43,
        5: 150, 6: 150, 7: 150, 8: 150, 9: 150, 10: 150, 11: 150, 12: 150,
        13: 8, 14: 30, 17: 30, 15: 100, 16: 55, 20: 80,
        22: 19, 23: 50, 27: 50, 25: 15, 26: 20, 28: 12,
    }
    inc = increments.get(stat_id, 0)
    return base + inc


def check_c_compiles():
    obj_path = "/tmp/inventory_check2.o"
    cmd = ["gcc", "-c", "-o", obj_path,
           os.path.join(SRC_DIR, "inventory.c"),
           "-I", SRC_DIR, "-I", PORT_DIR]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print(f"C compile error: {r.stderr}", file=sys.stderr)
        return False
    return True


def main():
    failures = 0

    # Construir tabla: entry 0 -> statId=0, base=100; entry 1 -> statId=5, base=200
    # entry 2 -> statId=29 (0x1d), base=300; entry 3 -> statId=50 (>0x21), base=400
    table = bytearray(107 * 8)
    # entry 0: statId=0, base=100
    table[4] = 0; table[5] = 0
    table[6] = 100; table[7] = 0
    # entry 1: statId=5, base=200
    table[8+4] = 5; table[8+5] = 0
    table[8+6] = 200; table[8+7] = 0
    # entry 2: statId=29, base=300
    table[16+4] = 29; table[16+5] = 0
    table[16+6] = 44; table[16+7] = 1  # 300 = 0x12c
    # entry 3: statId=50, base=400
    table[24+4] = 50; table[24+5] = 0
    table[24+6] = 144; table[24+7] = 1  # 400 = 0x190

    # Caso 1: setIdx=0, level=100, statId=0 -> base 100 + 1000 = 1100
    r = mirror_get_set_bonus_value(0, 100, bytes(table))
    print(f"Caso 1 (set=0,nivel=100,stat=0): {r} (esperado: 1100)")
    if r != 1100: failures += 1; print("  FAIL")

    # Caso 2: setIdx=1, level=100, statId=5 -> base 200 + 150 = 350
    r = mirror_get_set_bonus_value(1, 100, bytes(table))
    print(f"Caso 2 (set=1,nivel=100,stat=5): {r} (esperado: 350)")
    if r != 350: failures += 1; print("  FAIL")

    # Caso 3: setIdx=2, level=100, statId=29 -> return base 300 (sin bonus)
    r = mirror_get_set_bonus_value(2, 100, bytes(table))
    print(f"Caso 3 (set=2,nivel=100,stat=29): {r} (esperado: 300)")
    if r != 300: failures += 1; print("  FAIL")

    # Caso 4: setIdx=0, level=50 (<=99) -> return base 100 (sin bonus)
    r = mirror_get_set_bonus_value(0, 50, bytes(table))
    print(f"Caso 4 (set=0,nivel=50): {r} (esperado: 100)")
    if r != 100: failures += 1; print("  FAIL")

    # Caso 5: setIdx=3, level=100, statId=50 (>0x21) -> return base 400
    r = mirror_get_set_bonus_value(3, 100, bytes(table))
    print(f"Caso 5 (set=3,nivel=100,stat=50): {r} (esperado: 400)")
    if r != 400: failures += 1; print("  FAIL")

    # Caso 6: setIdx=-1 -> return 0
    r = mirror_get_set_bonus_value(-1, 100, bytes(table))
    print(f"Caso 6 (set=-1): {r} (esperado: 0)")
    if r != 0: failures += 1; print("  FAIL")

    # Verificar compilacion C
    print("\n--- Compilacion C ---")
    if check_c_compiles():
        print("  inventory.c compila OK (0 errors)")
    else:
        failures += 1
        print("  FAIL: inventory.c no compila")

    if failures == 0:
        print("\nTODO OK")
        return 0
    else:
        print(f"\n{failures} fallos")
        return 1


if __name__ == "__main__":
    sys.exit(main())
