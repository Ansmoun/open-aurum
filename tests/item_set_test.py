#!/usr/bin/env python3
"""Golden de item.c (setItem @0x64230 no-weapon + getWeaponItemType @0x63894).

El espejo python se calcula desde el ELF original (ITEM_DATA @0xeeaf0,
ITEM_NAME @0xf69ad, WEAPON_TYPE_TAB @0x779f3), no desde el C del port.
Compila tests/item_set_golden.c + port/src/item.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = "/tmp/item_set_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from itemlevel_test import mirror_set as itemlevel_mirror_set

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
ITEM_NAME_RAW = elf.read(0xF69AD, 868 * 0x2D)
WEAPON_TYPE_TAB = list(struct.unpack("17b", elf.read(0x779F3, 17)))

N_IDS = 868
checks = 0


def mirror_get_weapon_type(item_id):
    if item_id < 0 or item_id * 9 >= len(ITEM_DATA):
        return -1
    t = ITEM_DATA[item_id * 9]
    if t > 0x10:
        return -1
    return WEAPON_TYPE_TAB[t]


def mirror_set_item(item_id, param_3):
    b = bytearray(b"\xAA" * 87)
    b[2:4] = struct.pack("<h", 1)
    b[0:2] = struct.pack("<h", item_id & 0xFFFF)
    name = ITEM_NAME_RAW[item_id * 0x2D:(item_id + 1) * 0x2D].split(b"\x00")[0]
    b[0x2A:0x2A + len(name) + 1] = name + b"\x00"
    b[0x10:0x12] = struct.pack("<h", 0)
    b[0x12] = param_3 & 0xFF
    b[4] = 0
    for off in (6, 8, 0x0A):
        b[off:off + 2] = b"\xff\xff"
    b[0x0C] = 0
    b[0x0E:0x10] = b"\x00\x00"
    b1 = ITEM_DATA[item_id * 9 + 1]
    b[0x14:0x16] = b"\xff\xff"
    b[0x16:0x18] = b"\xff\xff"
    b[0x12] = b1
    for off in range(0x18, 0x1E):
        b[off] = 0xFF
    for off in range(0x1E, 0x2A, 2):
        b[off:off + 2] = b"\x00\x00"
    return bytes(b)


def run(mode, item_id):
    r = subprocess.run([BIN, mode, str(item_id)], capture_output=True, text=True)
    assert r.returncode == 0, (mode, item_id, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "item_set_golden.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    tipos = {}
    for i in range(N_IDS):
        tipos.setdefault(ITEM_DATA[i * 9], i)

    for i in range(-3, N_IDS):  # ids >= 868 no se ejercitan: el asm no valida
        # el limite superior (precondicion de llamadores) y en C seria UB
        want = mirror_get_weapon_type(i)
        got = int(run("wt", i))
        assert got == want, ("wt", i, got, want)
        checks += 1

    for t in sorted(tipos):
        want = 0 if t <= 8 else (1 if t <= 0x10 else -1)
        assert mirror_get_weapon_type(tipos[t]) == want, t

    ids = sorted(tipos.values()) + [0, 1, 96, 318, 700, 757, 758, 866, 867]
    for i in ids:
        wt = mirror_get_weapon_type(i)
        got = bytes.fromhex(run("set", i))
        if wt != -1:
            # rama weapon (u279): setItemLevel con level = (s16)opt[+6];
            # el espejo completo vive en itemlevel_test (mismo RNG, time
            # constante en ambos lados).
            want = itemlevel_mirror_set(i)
            assert got == want, ("set weapon", i, got.hex(), want.hex())
            checks += 1
            continue
        want = mirror_set_item(i, 0x5A)
        assert got == want, ("set", i, got.hex(), want.hex())
        assert got[5] == 0xAA and got[0x0D] == 0xAA and got[0x13] == 0xAA, i
        checks += 1

    nombre = ITEM_NAME_RAW[757 * 0x2D:(757 + 1) * 0x2D].split(b"\x00")[0]
    assert nombre == b"KEY_STR_493", nombre
    got = bytes.fromhex(run("set", 757))
    assert got[0x2A:0x2A + len(nombre)] == nombre, "clave reusada id 757"
    checks += 1

    print("item_set golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
