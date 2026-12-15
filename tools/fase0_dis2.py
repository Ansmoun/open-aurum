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

relplt = elf.get_section_by_name('.rel.plt')
dynsym = elf.get_section_by_name('.dynsym')
plt = elf.get_section_by_name('.plt')
pbase = plt['sh_addr']
def pltsym(addr):
    if addr < pbase + 20: return None
    idx = (addr - pbase - 20)//12
    if idx < 0: return None
    try:
        r = relplt.get_relocation(idx)
        return dynsym.get_symbol(r['r_info_sym']).name
    except Exception:
        return None

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.skipdata = True
insns = list(md.disasm(data[start-base:end-base], start))

regs = {}
LINE = {}
for i, ins in enumerate(insns):
    m, ops = ins.mnemonic, ins.op_str
    ann = ''
    if m == 'ldr' and '[pc' in ops:
        # literal load: ldr rX, [pc, #imm]
        import re
        mo = re.match(r'(r\d+), \[pc, #(-?\w+)\]', ops)
        if mo:
            rd, imm = mo.group(1), int(mo.group(2), 0)
            pc = (ins.address + 4) & ~3
            val = int.from_bytes(data[pc + imm - base: pc + imm - base + 4], 'little')
            regs[rd] = val
            ann = '; lit[%08x]=%s (0x%08x)' % (pc+imm, hex(val), val)
    elif m == 'movs' or m == 'mov':
        import re
        mo = re.match(r'(r\d+), #(\w+)$', ops)
        if mo:
            regs[mo.group(1)] = int(mo.group(2), 0)
        mo = re.match(r'(r\d+), (r\d+)$', ops)
        if mo and mo.group(2) in regs:
            regs[mo.group(1)] = regs[mo.group(2)]
    elif m == 'lsls':
        import re
        mo = re.match(r'(r\d+), (r\d+), #(\w+)$', ops)
        if mo and mo.group(2) in regs:
            regs[mo.group(1)] = (regs[mo.group(2)] << int(mo.group(3), 0)) & 0xffffffff
    elif m == 'add' and 'pc' in ops:
        import re
        mo = re.match(r'(r\d+), pc$', ops)
        if mo:
            regs[mo.group(1)] = (ins.address + 4) & 0xffffffff
    elif m.startswith('bl'):
        import re
        mo = re.match(r'#(\w+)', ops)
        if mo:
            tgt = int(mo.group(1), 0)
            s = pltsym(tgt) or ('sub_%x' % tgt)
            args = []
            for rn in ('r0','r1','r2','r3'):
                if rn in regs:
                    v = regs[rn]
                    args.append('%s=%s' % (rn, hex(v) if v < 0x100000 else str(v)))
            ann = '; >>> %s(%s)' % (s, ', '.join(args))
    print('%08x  %-10s %-30s%s' % (ins.address, m, ops, ann))
