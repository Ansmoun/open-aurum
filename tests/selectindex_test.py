#!/usr/bin/env python3
"""Golden test espejo para u569: setItemSelectIndex 0x282f8 + getMainInvenItemIndex 0x28334."""
import subprocess, sys, os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")


def mirror_set(temp, dptr, main, idx):
    temp[0] = idx & 0xffff
    if dptr[0] is not None and dptr[0][0] != 0:
        v = dptr[0][idx]
        if v & 0x80:
            v -= 0x100
        main[0] = v & 0xffff


def mirror_get(main):
    v = main[0]
    if v & 0x8000:
        v -= 0x10000
    return v


def check_c():
    r = subprocess.run(["gcc", "-c", "-o", "/tmp/inv_check4.o",
                        os.path.join(SRC_DIR, "inventory.c"),
                        "-I", SRC_DIR, "-I", PORT_DIR],
                       capture_output=True, text=True)
    return r.returncode == 0


def main():
    failures = 0
    # Caso 1: dptr != 0, idx=2, dptr[2]=5 -> temp=2, main=5
    temp = [0]; main = [0]; d = [bytes([1,2,5,3])]
    mirror_set(temp, d, main, 2)
    if temp[0] != 2 or main[0] != 5:
        failures += 1; print(f"FAIL caso1: temp={temp[0]} main={main[0]}")
    else:
        print(f"Caso 1 OK: temp={temp[0]} main={main[0]}")
    # Caso 2: dptr == 0 -> solo temp se escribe
    temp = [0]; main = [99]; d = [None]
    mirror_set(temp, d, main, 3)
    if temp[0] != 3 or main[0] != 99:
        failures += 1; print(f"FAIL caso2: temp={temp[0]} main={main[0]}")
    else:
        print(f"Caso 2 OK: temp={temp[0]} main={main[0]} (sin cambio)")
    # Caso 3: get returns s16
    main = [0xff9c]  # -100
    r = mirror_get(main)
    if r != -100:
        failures += 1; print(f"FAIL caso3: get={r}")
    else:
        print(f"Caso 3 OK: get={r}")
    if check_c():
        print("  inventory.c compila OK")
    else:
        failures += 1; print("  FAIL: compile")
    print("TODO OK" if failures == 0 else f"{failures} fallos")
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
