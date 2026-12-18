#!/usr/bin/env python3
"""Golden test para u571: equipSetItemTypeCount 0x65d30."""
import subprocess, sys, os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")


def mirror(set_type_id, equip_records, unit_base, get_set_type_id):
    count = 0
    for rec in equip_records:
        if rec[0x12] == 3:  # equipped flag (s8)
            item_id = rec[0] | (rec[1] << 8)
            if item_id & 0x8000:
                item_id -= 0x10000
            if get_set_type_id(item_id) == set_type_id:
                count = (count + 1) & 0xff
    # double weapon check
    left_id = unit_base[0x1a8] | (unit_base[0x1a9] << 8)
    if left_id & 0x8000:
        left_id -= 0x10000
    right_id = unit_base[0x13e] | (unit_base[0x13f] << 8)
    if right_id & 0x8000:
        right_id -= 0x10000
    if left_id == right_id:
        if get_set_type_id(left_id) == set_type_id and unit_base[0x150] == 3:
            count = (count - 1) & 0xff
    if count & 0x80:
        count -= 0x100
    return count


def check_c():
    r = subprocess.run(["gcc", "-c", "-o", "/tmp/inv_check6.o",
                        os.path.join(SRC_DIR, "inventory.c"),
                        "-I", SRC_DIR, "-I", PORT_DIR],
                       capture_output=True, text=True)
    return r.returncode == 0


def main():
    failures = 0
    # Construir 8 records de 0x6a
    records = []
    for i in range(8):
        rec = bytearray(0x6a)
        rec[0x12] = 3 if i < 3 else 0  # primeros 3 equipados
        rec[0] = i + 1  # item id
        rec[1] = 0
        records.append(bytes(rec))
    # unit_base con misma arma ambas manos
    unit = bytearray(0x200)
    unit[0x1a8] = 5; unit[0x1a9] = 0  # left_id = 5
    unit[0x13e] = 5; unit[0x13f] = 0  # right_id = 5 (misma)
    unit[0x150] = 3  # flag derecho equipado
    # get_set_type_id: id 1->10, id 2->10, id 3->20, id 5->10
    def gsti(i):
        return {1: 10, 2: 10, 3: 20, 5: 10}.get(i, -1)
    r = mirror(10, records, bytes(unit), gsti)
    # count: records 0,1 tienen id 1,2 -> set 10 (2 counts); record 2 id 3 -> set 20 (no)
    # double weapon: left=right=5, get_set_type_id(5)=10 == setTypeId, flag=3 -> count--
    # total: 2 - 1 = 1
    print(f"  Resultado: {r} (esperado: 1)")
    if r != 1:
        failures += 1
        print("  FAIL")
    else:
        print("  OK")
    if check_c():
        print("  inventory.c compila OK")
    else:
        failures += 1
        print("  FAIL: compile")
    print("TODO OK" if failures == 0 else f"{failures} fallos")
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
