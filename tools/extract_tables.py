"""
Extrae las tablas .rodata del ELF que el paperdoll necesita (realCount por slot
y tabla de zorder) a port/src/tables.h, con sus direcciones de origen citadas.

Uso: python3 tools/extract_tables.py   (desde la raiz del repo)
"""
import os, sys, struct

HERE = os.path.dirname(os.path.abspath(__file__))
SO = os.path.join(HERE, '..', 'extracted', 'lib', 'armeabi', 'libGameNDKLIB.so')
OUT = os.path.join(HERE, '..', 'port', 'src', 'tables.h')

TABLES = {
    'etclayer':  (0x7c49c, 16),
    'boots':     (0x7c504, 18),
    'lefthand':  (0x7c572, 20),
    'righthand': (0x7c5e6, 25),
    'armor':     (0x7c67d, 55),
    'shield':    (0x7c75a, 47),
    'sword':     (0x7c7e7, 61),
    'body':      (0x7c89e, 116),
    'head':      (0x7cbc2, 55),
    'helmet':    (0x7cc67, 14),
}
ZORDER = (0x7cfac, 96)


def elf_bytes(vaddr, n):
    d = open(SO, 'rb').read()
    phoff = struct.unpack_from('<I', d, 28)[0]
    phentsize = struct.unpack_from('<H', d, 42)[0]
    phnum = struct.unpack_from('<H', d, 44)[0]
    for i in range(phnum):
        off = phoff + i * phentsize
        p_type, p_offset, p_vaddr = struct.unpack_from('<III', d, off)
        p_filesz = struct.unpack_from('<I', d, off + 16)[0]
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            o = p_offset + vaddr - p_vaddr
            return d[o:o + n]
    raise ValueError('addr 0x%x fuera de PT_LOAD' % vaddr)


def main():
    lines = ['/* Generado por tools/extract_tables.py — NO editar a mano.',
             '   Tablas .rodata de libGameNDKLIB.so (direcciones ELF). */',
             '#ifndef TABLES_H', '#define TABLES_H', '']
    for slot, (addr, n) in TABLES.items():
        data = elf_bytes(addr, n)
        lines.append('/* %sDefineRealCount @ELF 0x%x (%d B) */' % (slot, addr, n))
        lines.append('static const unsigned char %s_realcount[%d] = {' % (slot, n))
        lines.append(', '.join(str(b) for b in data))
        lines.append('};')
        lines.append('')
    addr, n = ZORDER
    data = elf_bytes(addr, n)
    lines.append('/* m_abyDrawPartDefine (zorder, 24 configs x 4 stages) @ELF 0x%x (%d B) */' % (addr, n))
    lines.append('static const unsigned char zorder_table[%d] = {' % n)
    lines.append(', '.join(str(b) for b in data))
    lines.append('};')
    lines.append('')
    for name, addr, n in (('setPartyDefine', 0x7b8f8, 2980),
                          ('charImageDefine', 0x7a00c, 6380),
                          ('tileinfo', 0xbaaca, 0x91 * 5)):
        data = elf_bytes(addr, n)
        note = 'u16 LE' if name != 'tileinfo' else '5 B/id: [fp i8][b1 i8][xoff i8][yoff i8][solid u8]'
        lines.append('/* %s @ELF 0x%x (%d B) — %s */' % (name, addr, n, note))
        lines.append('static const unsigned char %s_bytes[%d] = {' % (name, n))
        lines.append(', '.join(str(b) for b in data))
        lines.append('};')
        lines.append('')
    lines.append('#endif')
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    open(OUT, 'w').write('\n'.join(lines) + '\n')
    print('OK -> %s (%d bytes)' % (os.path.normpath(OUT), os.path.getsize(OUT)))


if __name__ == '__main__':
    main()
