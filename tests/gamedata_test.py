#!/usr/bin/env python3
"""Golden de gamedata.h: re-parsea el ELF con un parser independiente
(no reutiliza tools/dump_gamedata.py) y verifica que los bytes de cada
tabla en port/src/gamedata.h coinciden con la memoria del .so original.

Uso: python3 tests/gamedata_test.py   (desde la raiz del repo)
Sale 0 si todo coincide; imprime el resumen tabla por tabla.
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
HDR = os.path.join(ROOT, "port", "src", "gamedata.h")


def elf_symbol_tables(data):
    """Parser minimo e independiente: (nombre -> (vaddr, size)) para
    simbolos con tamano no nulo, desde .symtab y .dynsym."""
    e_shoff, = struct.unpack_from("<I", data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    raw_secs = [struct.unpack_from("<10I", data, e_shoff + i * e_shentsize)
                for i in range(e_shnum)]
    shstr = raw_secs[e_shstrndx]

    def sname(n):
        s = data[shstr[4] + n:]
        return s[:s.index(b"\0")].decode("latin-1")

    by_name = {sname(sh[0]): sh for sh in raw_secs}
    out = {}
    for secname in (".symtab", ".dynsym"):
        s = by_name.get(secname)
        if not s:
            continue
        sh_offset, sh_size, entsz = s[4], s[5], s[9] or 16
        strtab = raw_secs[s[6]]
        for i in range(sh_size // entsz):
            off = sh_offset + i * entsz
            st_name, st_value, st_size, _ = struct.unpack_from("<IIIB", data, off)
            if not st_size:
                continue
            raw = data[strtab[4] + st_name:]
            nm = raw[:raw.index(b"\0")].decode("latin-1")
            if nm not in out:
                out[nm] = (st_value, st_size)
    return out


def vaddr_to_off(data, vaddr):
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, _, p_filesz, _ = struct.unpack_from("<6I", data, o)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)


def main():
    data = open(SO, "rb").read()
    syms = elf_symbol_tables(data)
    hdr = open(HDR).read()

    decl = re.compile(
        r"/\* (\w+) @ELF 0x([0-9a-f]+) \((\d+) bytes\) \*/\s*\n"
        r"static const unsigned char (\w+)\[\d+\] = \{(.*?)\};", re.S)

    # Tablas sinteticas sin simbolo ELF (direcciones derivadas de GOT o
    # pre-pad para lecturas con offset negativo; ver dump_gamedata.py).
    SIN_SIMBOLO = {"ITEM_DATA_PRE", "ITEM_OPTION_DATA_PRE",
                   "QUEST_TABLE", "DROP_TABLE", "CASH_DUNGEON_TABLE",
                   "REWARD_B4_ITEMS", "REWARD_B2_ITEMS", "REWARD_WEIGHTS",
                   "REWARD_KIND_TAB", "REWARD_OPT_KIND", "REWARD_OPT_BASE",
                   "GRP_TABLE"}

    total = 0
    fails = 0
    for m in decl.finditer(hdr):
        name, va_s, sz_s, ident, body = m.groups()
        va, sz = int(va_s, 16), int(sz_s)
        sym = syms.get(name)
        if sym is None:
            if name in SIN_SIMBOLO:
                pass
            else:
                print("FALLO %s: simbolo inexistente en ELF" % name)
                fails += 1
                continue
        elif sym != (va, sz):
            print("FALLO %s: header=(0x%x,%d) ELF=%s" % (name, va, sz, sym))
            fails += 1
        off = vaddr_to_off(data, va)
        want = data[off:off + sz]
        got = bytes(int(x, 16) for x in body.replace("\n", "").split(",") if x.strip())
        if got != want:
            n = next((i for i, (a, b) in enumerate(zip(got, want)) if a != b), None)
            print("FALLO %s: bytes difieren (primer byte distinto: %s)" % (name, n))
            fails += 1
        total += 1

    print("gamedata golden: %d tablas verificadas, %d fallos" % (total, fails))
    return 1 if (fails or total == 0) else 0


if __name__ == "__main__":
    sys.exit(main())
