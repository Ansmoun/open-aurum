#!/usr/bin/env python3
"""Fase 0 (metodologia del admin 2026-12-12): verificacion ASM por funcion.

Uso:
  python3 tools/fase0_verify.py <nombre_funcion> [<nombre2> ...]
  python3 tools/fase0_verify.py --stdin          # nombres por stdin (uno por linea)

Para cada funcion del INDEX: desensambla Thumb desde su direccion ELF
(INDEX - 0x10000) hasta la siguiente entrada del INDEX, verifica prologo y
epilogo, resuelve bl -> nombre (INDEX) y marca micro-helpers internos no
listados en INDEX. Las globals se leen del pool de literales (ldr rX,[pc,#..])
cuando apuntan a 0x100000..0x1fffff.

Salida: bloque de texto por funcion, listo para pegar en la matriz Fase 0
del subsistema (docs/fase0_<subsistema>.md).

El binario manda sobre los docs (ORDENES.md regla 2): esta herramienta es la
fuente de los numeros de la matriz (bytes, instrucciones, bl, helpers).
"""
import bisect
import struct
import sys

sys.path.insert(0, 'tools')
from elfread import Elf
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

SO = 'extracted/lib/armeabi/libGameNDKLIB.so'
INDEX = 'extracted/pdc/INDEX.txt'

elf = Elf(SO)
data = open(SO, 'rb').read()

index = {}
for line in open(INDEX):
    parts = line.split()
    if len(parts) >= 2:
        index[int(parts[0], 16)] = parts[1]

by_elf = {a - 0x10000: n for a, n in index.items()}
elf_addrs = sorted(by_elf)

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def verify(name):
    ia = [a for a, n in index.items() if n == name]
    if len(ia) != 1:
        print('!! %s: %d entradas en INDEX' % (name, len(ia)))
        return
    eaddr = ia[0] - 0x10000
    end = elf_addrs[bisect.bisect_right(elf_addrs, eaddr)]
    size = end - eaddr
    insns = list(md.disasm(elf.read(eaddr, size), eaddr))
    pro = insns[0]
    tail = [i for i in insns if i.mnemonic in ('pop', 'bx', 'b')][-1]
    bls, helpers, lits = [], [], []
    for i in insns:
        if i.mnemonic == 'bl':
            t = int(i.op_str.replace('#', ''), 0)
            if t >= 0x100000:
                continue
            if eaddr <= t < end:
                helpers.append('0x%x' % t)
            elif t in by_elf:
                if by_elf[t] not in bls:
                    bls.append(by_elf[t])
            else:
                helpers.append('0x%x(no-INDEX)' % t)
        elif i.mnemonic == 'ldr' and '[pc,' in i.op_str:
            try:
                imm = int(i.op_str.split('#')[1].rstrip(']'), 0)
            except Exception:
                continue
            lit = ((i.address + 4) & ~3) + imm
            try:
                off = elf.off(lit)
            except ValueError:
                continue
            w = struct.unpack('<I', data[off:off + 4])[0]
            if 0x100000 <= w < 0x200000:
                s = '0x%x' % w
                if s not in lits:
                    lits.append(s)
    print('### %s @ELF 0x%x (0x%x B, %d insns)' % (name, eaddr, size, len(insns)))
    print('  prologo: %s %s' % (pro.mnemonic, pro.op_str))
    print('  epilogo: %s %s' % (tail.mnemonic, tail.op_str))
    print('  bl: %s' % (', '.join(bls) if bls else '(ninguno)'))
    print('  helpers internos: %s' % (', '.join(helpers) if helpers else '(ninguno)'))
    print('  globals (pool): %s' % (', '.join(lits) if lits else '(ninguno)'))
    print()


def main():
    args = sys.argv[1:]
    if args == ['--stdin']:
        names = [l.strip() for l in sys.stdin if l.strip()]
    else:
        names = args
    for n in names:
        verify(n)


if __name__ == '__main__':
    main()
