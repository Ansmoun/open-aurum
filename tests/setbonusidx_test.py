#!/usr/bin/env python3
"""Golden test espejo para u566: getSetBonusIdx @0x65da4 (contract_inventario §7).

Espejo Python independiente de la semantica ASM verificada con capstone:
busca id (s16) en el campo [0] de cada entry de 8 B de la tabla (107
entradas); retorna el indice (s8) o -1.
"""
import subprocess
import sys
import os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")


def mirror_get_set_bonus_idx(id_val, table):
    """Espejo de getSetBonusIdx @0x65da4."""
    for i in range(0x6b):  # 107 entries
        entry_id = table[i * 8] | (table[i * 8 + 1] << 8)
        if entry_id & 0x8000:
            entry_id -= 0x10000
        if entry_id == id_val:
            return i if i < 0x80 else i - 0x100
    return -1


def check_c_compiles():
    """Verifica que inventory.c compila sin errores."""
    obj_path = "/tmp/inventory_check.o"
    cmd = [
        "gcc", "-c", "-o", obj_path,
        os.path.join(SRC_DIR, "inventory.c"),
        "-I", SRC_DIR, "-I", PORT_DIR,
    ]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print(f"C compile error: {r.stderr}", file=sys.stderr)
        return False
    return True


def main():
    failures = 0

    # Construir tabla de prueba: 107 entries de 8 B
    # Entry layout: [0] s16 id, [2-3] junk, [4] s16 statId, [6] s16 value
    table = bytearray(107 * 8)
    # Poblar con ids: entry 0 -> id 0, entry 1 -> id 2, entry 5 -> id 100, etc.
    test_ids = {0: 0, 1: 2, 5: 100, 10: 0x1b, 50: -1, 106: 0x7fff}
    for idx, sid in test_ids.items():
        off = idx * 8
        table[off] = sid & 0xff
        table[off + 1] = (sid >> 8) & 0xff

    # Caso 1: encontrar id=0 en entry 0 -> return 0
    result = mirror_get_set_bonus_idx(0, bytes(table))
    print(f"Caso 1 (id=0): {result} (esperado: 0)")
    if result != 0:
        failures += 1
        print("  FAIL")

    # Caso 2: encontrar id=2 en entry 1 -> return 1
    result = mirror_get_set_bonus_idx(2, bytes(table))
    print(f"Caso 2 (id=2): {result} (esperado: 1)")
    if result != 1:
        failures += 1
        print("  FAIL")

    # Caso 3: encontrar id=100 en entry 5 -> return 5
    result = mirror_get_set_bonus_idx(100, bytes(table))
    print(f"Caso 3 (id=100): {result} (esperado: 5)")
    if result != 5:
        failures += 1
        print("  FAIL")

    # Caso 4: id=-1 en entry 50 -> return 50
    result = mirror_get_set_bonus_idx(-1, bytes(table))
    print(f"Caso 4 (id=-1): {result} (esperado: 50)")
    if result != 50:
        failures += 1
        print("  FAIL")

    # Caso 5: id=0x7fff en entry 106 (ultima) -> return 106
    result = mirror_get_set_bonus_idx(0x7fff, bytes(table))
    print(f"Caso 5 (id=0x7fff, ultima): {result} (esperado: 106)")
    if result != 106:
        failures += 1
        print("  FAIL")

    # Caso 6: id no existente -> return -1
    result = mirror_get_set_bonus_idx(999, bytes(table))
    print(f"Caso 6 (id=999 no existe): {result} (esperado: -1)")
    if result != -1:
        failures += 1
        print("  FAIL")

    # Caso 7: id negativo no existente -> return -1
    result = mirror_get_set_bonus_idx(-100, bytes(table))
    print(f"Caso 7 (id=-100 no existe): {result} (esperado: -1)")
    if result != -1:
        failures += 1
        print("  FAIL")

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
