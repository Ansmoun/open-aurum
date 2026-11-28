#!/usr/bin/env python3
"""Golden de mystat (setMyStat @0x5fda8, pdc 0x6fda8).

Referencia independiente en Python: re-parsea CHAR_DATA y MAP_DATA del ELF
y replica el pseudocodigo (extracted/pdc/setMyStat.c) verificado contra el
asm (slots GOT 0x799b8/0x79508/0x794bc/0x79324/0x79328/0x79520; literal
pool 0x600a0-0x60198). Compara el buffer completo de 0x1e0 bytes de la
unidad (pre-llenado con 0xAB), los 10 globals de party y el contador del
hook resetMyStat contra el CLI C `mystat`.

Uso: python3 tests/mystat_test.py   (desde la raiz del repo)
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")


def vaddr_to_off(data, vaddr):
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from(
            "<6I", data, o)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)


def load_data():
    data = open(SO, "rb").read()
    off = vaddr_to_off(data, 0x10049c)
    char_data = data[off:off + 7540]
    off = vaddr_to_off(data, 0xbe2d6)
    map_data = data[off:off + 0x2718]
    return char_data, map_data


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def u16_at(buf, off):
    return struct.unpack_from("<H", buf, off)[0]


def s16_at(buf, off):
    return s16(struct.unpack_from("<H", buf, off)[0])


def i32(buf, off):
    v = struct.unpack_from("<I", buf, off)[0]
    return v - 0x100000000 if v & 0x80000000 else v


def w16(buf, off, v):
    struct.pack_into("<H", buf, off, v & 0xFFFF)


def w32(buf, off, v):
    struct.pack_into("<I", buf, off, v & 0xFFFFFFFF)


def divsi3(a, b):
    """Division con signo truncando hacia cero (semantica C/__divsi3)."""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def exp_by_level(unit, level, kind):
    if level == 1:
        if (unit[0x12] - 9) & 0xFF > 1:
            w32(unit, 0x88, 2)
        return
    if (s16(level) - 2) & 0xFFFF < 0x1C:
        lvl = level
        if kind in (3, 4, 5, 7):
            w32(unit, 0x88, 0x14 * (lvl - 1))
        elif kind == 6:
            w32(unit, 0x88, 0x32 * lvl)
        elif kind == 8:
            w32(unit, 0x88, 4 * (lvl - 1))
        elif kind in (9, 10):
            pass
        else:
            w32(unit, 0x88, 5 * (lvl - 1))
        return
    lvl = level
    t = divsi3(lvl * lvl * (lvl + 1), 3)
    den = lvl * 5 - 0x3A
    if kind in (3, 4, 5, 7):
        w32(unit, 0x88, divsi3(t + 4000, den) * 4)
    elif kind == 6:
        w32(unit, 0x88, divsi3(t + 4000, den) * 10)
    elif kind in (9, 10):
        pass
    else:
        w32(unit, 0x88, divsi3(t + 4000, den))


def init_unit_all_buff_info(u):
    for base in (0xdc, 0x160, 0x1a8):
        n = {0xdc: 11, 0x160: 6, 0x1a8: 4}[base]
        for i in range(n):
            b = base + i * 0xC
            u[b] = 0
            w32(u, b + 4, 0xFFFFFFFF)
            w32(u, b + 8, 0)


def set_my_stat(u, param2, char_data, map_data, hardcore, dpflag,
                cur_map, next_map, tmp_element, party_globals):
    char_idx = s16_at(u, 2)
    rec = char_data[char_idx * 0x1A:]
    w32(u, 0x18, s16(u16_at(rec, 4)))
    v4 = s16(u16_at(rec, 4))
    w32(u, 0x14, v4 * v4)
    u[0x11] = u16_at(rec, 2) & 0xFF
    u[0x96] = 0
    u[0x97] = 0
    u[0x98] = 0xFF
    w16(u, 0x92, 0)
    w16(u, 0x94, 0)
    w16(u, 0xA0, 0)
    w16(u, 0xA2, 0xFFFF)
    w16(u, 0xA4, 0xFFFF)
    w16(u, 0xAC, 0)
    w16(u, 0xAE, 0)
    w16(u, 0xB4, 0)
    w32(u, 0xC0, 0)
    w32(u, 0xC4, 0)
    u[0xC8] = 0xFF
    init_unit_all_buff_info(u)
    if param2 == 0:
        w32(u, 0xC0, 0)
        w32(u, 0xC4, 0)
        w32(u, 0x1C, 0x95)
        w32(u, 0x20, 0x95)
        party_globals[0] = 0
        w32(u, 0x24, 0x4F)
        w32(u, 0x28, 0x4F)
        party_globals[1] = 0
        u[0x2C] = 1
        u[0x2D] = 1
        u[0x2E] = 0
        for i in range(2, 10):
            party_globals[i] = 0
        for off in (0x34, 0x38, 0x3C, 0x40):
            w32(u, off, 1)
        for off in (0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60):
            w32(u, off, 0)
        u[0x82] = 0
        for off in (0x64, 0x66, 0x68, 0x6A):
            w16(u, off, 0)
        u[0x83] = 8
        w16(u, 0x70, 1)
        w16(u, 0x78, 1)
        w16(u, 0x7A, 1)
        w16(u, 0x7C, 0)
        w16(u, 0x7E, 0)
        w16(u, 0x80, 0)
        w32(u, 0x88, 0)
        w32(u, 0x8C, 0x1E)
        w16(u, 0x90, 1)
        return party_globals
    for off in (0x1C, 0x20, 0x24, 0x28):
        w32(u, off, 10)
    u[0x2C] = 0
    u[0x2D] = 0
    u[0x2E] = 0
    for off in (0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54,
                0x58, 0x5C, 0x60):
        w32(u, off, 1)
    w16(u, 0x70, 1)
    w16(u, 0x78, 1)
    w16(u, 0x7A, 1)
    w16(u, 0x7C, 1)
    w16(u, 0x7E, 1)
    for off in (0x64, 0x66, 0x68, 0x6A, 0x80):
        w16(u, off, 0)
    map_idx = next_map if dpflag != 0 else cur_map
    mrec = map_data[map_idx * 0x24:]
    elem = u16_at(mrec, 0x16)
    if hardcore != 0:
        elem = u16_at(mrec, 0x18)
    u[0x82] = elem & 0xFF
    if s16(u[0x82]) == 5:
        u[0x82] = tmp_element & 0xFF
    if (u[0x12] - 9) & 0xFF <= 1:
        u[0x82] = 0
    u[0x83] = u16_at(rec, 6) & 0xFF
    u[0x84] = 1
    w32(u, 0x88, 0)
    w32(u, 0x8C, 10)
    if hardcore == 0:
        b = mrec[8]
        level = (b - 0x100 if b & 0x80 else b) & 0xFFFF
    else:
        level = (s16(u16_at(mrec, 0xA)) + 0x46) & 0xFFFF
    w16(u, 0x90, level)
    if s16_at(u, 0xA6) != 1:
        u[0x82] = 0
    exp_by_level(u, s16(u16_at(u, 0x90)), u[0x12] - 256
                 if u[0x12] & 0x80 else u[0x12])
    return party_globals


def run_c(args):
    out = subprocess.run([BIN, "x", "mystat"] + [str(a) for a in args],
                         capture_output=True, text=True).stdout.strip()
    lines = out.split("\n")
    reset_calls = int(lines[0].split()[1])
    pg = [int(x) for x in lines[1].split()[1:]]
    hexbuf = lines[2][2:]
    return reset_calls, pg, bytes.fromhex(hexbuf)


def main():
    char_data, map_data = load_data()
    fails = 0
    checks = 0
    cases = []
    for kind in range(0, 12):
        for param2 in (0, 1):
            cases.append((param2, 0, 0, 0, 5, 2, 7, kind, 1))
    for (param2, hc, dp, cm, nm, te, u2, k12, a6) in [
            (1, 0, 0, 0, 0, 3, 0, 0, 1),
            (1, 1, 0, 17, 100, 5, 3, 1, 1),
            (1, 1, 1, 17, 100, 5, 3, 2, 1),
            (1, 0, 1, 17, 100, 2, 3, 3, 1),
            (1, 0, 0, 17, 100, 2, 3, 4, 1),
            (1, 0, 0, 100, 0, 9, 3, 5, 1),
            (1, 0, 0, 100, 0, 9, 3, 6, 1),
            (1, 0, 0, 17, 0, 7, 3, 7, 1),
            (1, 0, 0, 43, 0, 0, 3, 8, 1),
            (1, 0, 0, 6, 0, 0, 3, 9, 1),
            (1, 0, 0, 6, 0, 0, 3, 10, 1),
            (1, 0, 0, 43, 0, 4, 0, 0, 2),
            (1, 0, 0, 43, 0, 4, 0, 0, 0),
            (1, 1, 0, 277, 0, 5, 277, 11, 1),
            (0, 0, 0, 0, 0, 0, 0, 0, 0),
            (0, 1, 1, 100, 100, 5, 10, 4, 3)]:
        cases.append((param2, hc, dp, cm, nm, te, u2, k12, a6))

    for (param2, hc, dp, cm, nm, te, u2, k12, a6) in cases:
        u = bytearray(b"\xab" * 0x1E0)
        w16(u, 2, u2)
        u[0x12] = k12 & 0xFF
        w16(u, 0xA6, a6)
        pg = [0xBEEF] * 10
        pg = set_my_stat(u, param2, char_data, map_data, hc, dp, cm, nm,
                         te, pg)
        c_calls, c_pg, c_buf = run_c((param2, hc, dp, cm, nm, te, u2, k12,
                                      a6))
        checks += 1
        if c_calls != 1:
            fails += 1
            print("FALLO resetcalls caso %r: C=%d" % ((param2, hc, dp, cm,
                                                       nm, te, u2, k12, a6),
                                                      c_calls))
        checks += 1
        if c_pg != pg:
            fails += 1
            print("FALLO party globals caso %r: C=%s py=%s"
                  % ((param2, hc, dp, cm, nm, te, u2, k12, a6), c_pg, pg))
        checks += 1
        if c_buf != bytes(u):
            fails += 1
            diff = [i for i in range(0x1E0) if c_buf[i] != u[i]]
            print("FALLO buffer caso %r en offsets %s"
                  % ((param2, hc, dp, cm, nm, te, u2, k12, a6),
                     [hex(i) for i in diff[:12]]))
    print("mystat golden: %d checks, %d fallos" % (checks, fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
