#!/usr/bin/env python3
"""u504 / contract_jni §58: sanidad ELF base del binario auditado.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Magic \\x7fELF, clase ELF32 (1), little-endian (1), versión 1.
- e_type = ET_DYN (3), e_machine = ARM (40), e_version = 1.
- 7 program headers; e_phentsize = 32; 2 PT_LOAD ejecutables/legibles.
- e_flags = 0x05000000 (EABI v5)."""
import struct
import sys

fails = []
N = 0


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


data = open("extracted/lib/armeabi/libGameNDKLIB.so", "rb").read()

check("magic ELF", data[:4], b"\x7fELF")
check("clase ELF32", data[4], 1)
check("little-endian", data[5], 1)
check("versión ELF", data[6], 1)
e_type, e_machine, e_version = struct.unpack_from("<HHI", data, 0x10)
check("e_type = ET_DYN", e_type, 3)
check("e_machine = ARM", e_machine, 40)
check("e_version", e_version, 1)
e_entry, = struct.unpack_from("<I", data, 0x18)
e_phoff, = struct.unpack_from("<I", data, 0x1C)
e_flags, = struct.unpack_from("<I", data, 0x24)
eps, epn = struct.unpack_from("<HH", data, 0x2A)
check("e_flags = EABI v5", e_flags, 0x05000000)
check("e_phentsize = 32", eps, 32)
check("e_phnum = 7", epn, 7)
pt_load = 0
for i in range(epn):
    t = struct.unpack_from("<I", data, e_phoff + i * eps)[0]
    if t == 1:
        pt_load += 1
check("PT_LOAD = 2", pt_load, 2)

if fails:
    for f in fails:
        print(f)
    sys.exit(1)
print(f"u504: {N} checks")
print("TODO CONFORME")
