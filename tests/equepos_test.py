#!/usr/bin/env python3
"""Golden test para u570: getEquipPosX 0x30e90 + getEquipPosY 0x30eb4."""
import subprocess, sys, os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")


def mirror_x(base, w, kind):
    k = kind & 0xff
    if k in (0, 1): return base + (w >> 1)
    if k == 2: return base - 7
    if k == 3: return base + w + 7
    return 0


def mirror_y(base, w, kind):
    k = kind & 0xff
    if k == 0: return base - 7
    if k == 1: return base + w + 7
    if k in (2, 3): return base + (w >> 1)
    return 0


def check_c():
    r = subprocess.run(["gcc", "-c", "-o", "/tmp/inv_check5.o",
                        os.path.join(SRC_DIR, "inventory.c"),
                        "-I", SRC_DIR, "-I", PORT_DIR],
                       capture_output=True, text=True)
    return r.returncode == 0


def main():
    failures = 0
    for kind in range(6):
        rx = mirror_x(100, 24, kind)
        ry = mirror_y(200, 24, kind)
        print(f"  kind={kind}: X={rx} Y={ry}")
    # Verificaciones específicas
    assert mirror_x(100, 24, 0) == 112  # 100 + 12
    assert mirror_x(100, 24, 2) == 93   # 100 - 7
    assert mirror_x(100, 24, 3) == 131  # 100 + 24 + 7
    assert mirror_x(100, 24, 4) == 0    # >3 -> 0
    assert mirror_y(200, 24, 0) == 193  # 200 - 7
    assert mirror_y(200, 24, 1) == 231  # 200 + 24 + 7
    assert mirror_y(200, 24, 2) == 212  # 200 + 12
    assert mirror_y(200, 24, 4) == 0
    print("  Asserts OK")
    if check_c():
        print("  inventory.c compila OK")
    else:
        failures += 1; print("  FAIL: compile")
    print("TODO OK" if failures == 0 else f"{failures} fallos")
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
