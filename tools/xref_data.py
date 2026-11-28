#!/usr/bin/env python3
"""Encuentra quien escribe direcciones de datos: 1) slots GOT cuyo valor
(R_ARM_RELATIVE) = addr; 2) escanea .text buscando ldr rX,[pc,#imm] cuyo
word de pool resuelva a ese slot GOT; 3) imprime funciones candidatas
(usando la tabla de simbolos .symtab si existe) ordenadas por direccion.

Uso: python3 tools/xref_data.py 0x106408
"""
import struct
import sys
from elfread import Elf

SO = "extracted/lib/armeabi/libGameNDKLIB.so"


def _sections(e):
    e_shoff, = struct.unpack_from("<I", e.data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", e.data, 0x2E)
    secs = []
    for i in range(e_shnum):
        o = e_shoff + i * e_shentsize
        sh = struct.unpack_from("<10I", e.data, o)
        secs.append((sh[0], sh[1], sh[3], sh[4], sh[5], sh[9]))
    shstr = secs[e_shstrndx]
    def sname(n):
        s = e.data[shstr[3] + n:]
        return s[:s.index(b"\0")].decode("latin-1")
    return {sname(s[0]): s for s in secs}


def parse_relocations(e):
    """Devuelve dict slot_vaddr -> valor (R_ARM_RELATIVE en .rel.dyn)."""
    rel = {}
    named = _sections(e)
    # dynsym para simbolos
    symtab = None
    for nm, s in named.items():
        if nm == ".dynsym":
            symtab = s
    for secname in (".rel.dyn", ".rela.dyn"):
        s = named.get(secname)
        if not s:
            continue
        entsz = s[5]
        n = s[4] // entsz
        for i in range(n):
            off = s[3] + i * entsz
            r_offset, r_info = struct.unpack_from("<II", e.data, off)
            rtype = r_info & 0xFF
            symidx = r_info >> 8
            if rtype == 23:  # R_ARM_RELATIVE
                try:
                    val = e.word(off=None) if False else struct.unpack("<I", e.read(r_offset, 4))[0]
                except ValueError:
                    continue
                rel[r_offset] = val
            elif rtype in (2, 1, 6, 21, 22) and symtab:  # ABS32/GLOB etc con simbolo
                sto, _ = struct.unpack_from("<II", e.data, symtab[3] + symidx * 16 + 4)
                if sto:
                    rel[r_offset] = sto
    return rel


def parse_symbols(e):
    named = _sections(e)
    funcs = {}
    for secname in (".symtab", ".dynsym"):
        s = named.get(secname)
        if not s:
            continue
        entsz = s[5] or 16
        n = s[4] // entsz
        strtab = named.get(".strtab") or named.get(".dynstr")
        for i in range(n):
            off = s[3] + i * entsz
            st_name, st_value, st_size, st_info = struct.unpack_from("<IIIB", e.data, off)
            if st_info & 0xF != 2 or not st_value:  # STT_FUNC
                continue
            raw = e.data[strtab[3] + st_name:]
            nm = raw[:raw.index(b"\0")].decode("latin-1")
            if nm not in funcs or st_size > funcs[nm][1]:
                funcs[nm] = (st_value, st_size)
    return funcs


def main():
    addr = int(sys.argv[1], 0)
    e = Elf()
    rel = parse_relocations(e)
    slots = [s for s, v in rel.items() if v == addr]
    print("slots GOT/data con valor 0x%x: %s" % (addr, [hex(s) for s in slots]))
    funcs = parse_symbols(e)
    flist = sorted(funcs.items(), key=lambda kv: kv[1][0])
    # escanear .text: para cada slot, buscar pools que lo referencien
    named = _sections(e)
    t = named.get(".text", (None, None, 0x10000, None, 0, 0))
    taddr, toff, tsz = t[2], t[3], t[4]
    targets = set(slots) | {addr}
    hits = {}
    # emular patron ldr rX,[pc,#imm] + add rX,pc : slot = (pc_add & ~3) + W
    data = e.data
    for i in range(0, tsz - 2, 2):
        hw = struct.unpack_from("<H", data, toff + i)[0]
        if (hw & 0xF800) != 0x4800:
            continue
        L = taddr + i
        P = ((L + 4) & ~3) + (hw & 0xFF) * 4
        rd = (hw >> 8) & 7
        try:
            W = struct.unpack("<I", e.read(P, 4))[0]
        except ValueError:
            continue
        # ADD Rd, Rm con Rm=15 (pc): 0100 0110 D mmm rdn
        for d in range(0, 64, 2):
            a = L + d
            try:
                h2 = struct.unpack_from("<H", data, e.off(a))[0]
            except ValueError:
                break
            if (h2 & 0xFF00) != 0x4400:
                continue
            rm = (h2 >> 3) & 0xF
            d_rdn = ((h2 >> 7) & 1) << 3 | (h2 & 7)
            if rm == 15 and d_rdn == rd:
                slot = (a + 4) + W
                if slot in targets:
                    hits[L] = (slot, rd)
                break
    print("refs ldr+add-pc a slot/addr: %d" % len(hits))
    for L, (slot, rd) in sorted(hits.items()):
        fn = None
        for nm, (fv, fs) in flist:
            if fv <= L < fv + max(fs, 0x400):
                fn = (nm, fv, fs)
                if fv + fs > L:
                    break
        if fn:
            print("  @0x%x (slot %s, r%d) en %s @0x%x size 0x%x"
                  % (L, hex(slot), rd, fn[0], fn[1], fn[2]))
        else:
            print("  @0x%x (slot %s, r%d) en funcion desconocida"
                  % (L, hex(slot), rd))


if __name__ == "__main__":
    main()
