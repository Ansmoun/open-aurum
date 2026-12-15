#!/usr/bin/env python3
import sys
from elftools.elf.elffile import ELFFile
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

SO = 'extracted/lib/armeabi/libGameNDKLIB.so'
start = int(sys.argv[1], 0)
end = int(sys.argv[2], 0)

f = open(SO, 'rb')
elf = ELFFile(f)
text = elf.get_section_by_name('.text')
base = text['sh_addr']
data = text.data()
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.skipdata = True
for i in md.disasm(data[start-base:end-base], start):
    print('%08x  %-10s %s' % (i.address, i.mnemonic, i.op_str))
