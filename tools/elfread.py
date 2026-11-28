#!/usr/bin/env python3
"""Lecturas crudas del ELF original (libGameNDKLIB.so) sin Ghidra.

Uso:
  python3 tools/elfread.py word 0x68d90            # word (u32 LE) en vaddr
  python3 tools/elfread.py bytes 0x778f4 16        # n bytes desde vaddr
  python3 tools/elfread.py table 0x778f4 5         # n words (u32 LE, signed print)
  python3 tools/elfread.py str  0x778f4            # string C terminada en 0

Vaddr->file offset via program headers (ELF32 ARM).
"""
import struct
import sys

SO = "extracted/lib/armeabi/libGameNDKLIB.so"


class Elf:
    def __init__(self, path=SO):
        self.data = open(path, "rb").read()
        assert self.data[:4] == b"\x7fELF", "no es ELF"
        e_phoff, = struct.unpack_from("<I", self.data, 0x1C)
        e_phentsize, e_phnum = struct.unpack_from("<HH", self.data, 0x2A)
        self.segs = []
        for i in range(e_phnum):
            off = e_phoff + i * e_phentsize
            p_type, p_offset, p_vaddr, _, p_filesz, p_memsz = struct.unpack_from(
                "<6I", self.data, off)
            if p_type == 1:  # PT_LOAD
                self.segs.append((p_vaddr, p_offset, p_filesz, p_memsz))

    def off(self, vaddr):
        for va, fo, fsz, msz in self.segs:
            if va <= vaddr < va + fsz:
                return fo + (vaddr - va)
        raise ValueError("vaddr 0x%x fuera de PT_LOAD" % vaddr)

    def read(self, vaddr, n):
        o = self.off(vaddr)
        return self.data[o:o + n]

    def word(self, vaddr):
        return struct.unpack("<I", self.read(vaddr, 4))[0]

    def sbyte(self, vaddr):
        return struct.unpack("<b", self.read(vaddr, 1))[0]

    def cstr(self, vaddr, maxlen=256):
        o = self.off(vaddr)
        end = self.data.index(b"\x00", o, o + maxlen)
        return self.data[o:end].decode("latin-1")


def main():
    argv = sys.argv[1:]
    if not argv:
        print(__doc__)
        return
    cmd = argv[0]
    e = Elf()
    if cmd == "word":
        print("0x%08x" % e.word(int(argv[1], 16)))
    elif cmd == "bytes":
        b = e.read(int(argv[1], 16), int(argv[2], 0))
        for i in range(0, len(b), 16):
            print("%08x  %s" % (int(argv[1], 16) + i,
                  " ".join("%02x" % x for x in b[i:i + 16])))
    elif cmd == "table":
        va = int(argv[1], 16)
        n = int(argv[2], 0)
        for i in range(n):
            print("%08x: %d (0x%x)" % (va + 4 * i, e.word(va + 4 * i), e.word(va + 4 * i)))
    elif cmd == "str":
        print(repr(e.cstr(int(argv[1], 16))))
    else:
        print("comando desconocido:", cmd)
        sys.exit(2)


if __name__ == "__main__":
    main()
