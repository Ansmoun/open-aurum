#!/usr/bin/env python3
"""Golden test espejo para u568: getLegendBonusValue @0x626ec (§8.2)."""
import subprocess, sys, os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")


def mirror(base, level, stat_id):
    if level <= 0x63:
        return base
    if (stat_id & 0xffff) > 0x21:
        return base
    inc = {
        0: 200, 1: 300, 2: 12, 3: 15,
        4: 8, 14: 8, 18: 8, 19: 8, 28: 8,
        5: 30, 6: 30, 7: 30, 8: 30,
        9: 5, 10: 5, 11: 5, 12: 5, 16: 5,
        13: 10, 17: 72, 20: 100, 21: 40, 22: 60,
        23: 98, 25: 98, 26: 35, 27: 35, 30: 11, 33: 11,
    }.get(stat_id, 0)
    return base + inc


def check_c():
    r = subprocess.run(["gcc", "-c", "-o", "/tmp/inv_check3.o",
                        os.path.join(SRC_DIR, "inventory.c"),
                        "-I", SRC_DIR, "-I", PORT_DIR],
                       capture_output=True, text=True)
    return r.returncode == 0


def main():
    failures = 0
    cases = [
        (100, 100, 0, 300),    # base+200
        (100, 100, 1, 400),    # base+300
        (100, 100, 5, 130),    # base+30
        (100, 100, 20, 200),   # base+100
        (100, 50, 0, 100),     # level<=99 -> base
        (100, 100, 50, 100),   # statId>0x21 -> base
        (100, 100, 15, 100),   # statId=15 -> +0
    ]
    for base, level, sid, expected in cases:
        r = mirror(base, level, sid)
        status = "OK" if r == expected else "FAIL"
        print(f"  base={base} nivel={level} stat={sid}: {r} (esp:{expected}) {status}")
        if r != expected:
            failures += 1
    if check_c():
        print("  inventory.c compila OK")
    else:
        failures += 1
        print("  FAIL: compile")
    print("TODO OK" if failures == 0 else f"{failures} fallos")
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
