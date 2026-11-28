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
# Tablas de pares (traje -> fileId, variante de paleta), contiguas a counts.
# Longitud verificada por geometria: cada tabla termina donde empieza la
# siguiente; coinciden con los limites de busqueda de setUnitImageNumber.
# u8 slots: (fileId u8, variante u8) stride 2. Body: (u16, u16) stride 4.
PAIRS = {
    'etclayer':  (0x7c4ac, 44, 2),
    'boots':     (0x7c516, 46, 2),
    'lefthand':  (0x7c586, 48, 2),
    'righthand': (0x7c5ff, 63, 2),
    'armor':     (0x7c6b4, 83, 2),
    'shield':    (0x7c789, 47, 2),
    'sword':     (0x7c824, 61, 2),
    'body':      (0x7c912, 172, 4),
    'head':      (0x7cbf9, 55, 2),
    'helmet':    (0x7cc75, 40, 2),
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
    for slot, (addr, n, stride) in PAIRS.items():
        data = elf_bytes(addr, n * stride)
        lines.append('/* %s costume pairs @ELF 0x%x (%d entradas x %d B): '
                     '(fileId, variante de paleta) */' % (slot, addr, n, stride))
        if stride == 2:
            lines.append('static const unsigned char %s_pairs[%d][2] = {' % (slot, n))
            rows = ['{0x%02x, 0x%02x}' % (data[i], data[i+1]) for i in range(0, len(data), 2)]
        else:
            lines.append('static const unsigned short %s_pairs[%d][2] = {' % (slot, n))
            rows = []
            for i in range(0, len(data), 4):
                fid, var = struct.unpack_from('<HH', data, i)
                rows.append('{0x%04x, 0x%04x}' % (fid, var))
        for r in range(0, len(rows), 8):
            lines.append(', '.join(rows[r:r+8]) + ',')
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
    # Tabla de animacion de skill de heroe (getHeroSkillMotionAnimNumber @0x68d68):
    # GOT slot ELF 0x79bb8 (R_ARM_RELATIVE) -> ELF 0xd91c8; 0x3f skills x 0x23
    # counters, s8 = indice de frame dentro del bloque 16+dir; -1 = fin del motion.
    SKILL_ADDR, SKILL_N, SKILL_COUNTERS = 0xd91c8, 0x3f, 0x23
    data = elf_bytes(SKILL_ADDR, SKILL_N * SKILL_COUNTERS)
    rows = []
    for i in range(0, len(data), SKILL_COUNTERS):
        chunk = data[i:i + SKILL_COUNTERS]
        rows.append('{' + ', '.join(str(b - 256 if b > 127 else b) for b in chunk) + '}')
    lines.append('/* heroSkillMotionAnim @ELF 0x%x (%d skills x %d counters, s8): '
                 'frame dentro del bloque 16+dir; -1 = fin del motion */'
                 % (SKILL_ADDR, SKILL_N, SKILL_COUNTERS))
    lines.append('static const signed char hero_skill_motion[%d][%d] = {' % (SKILL_N, SKILL_COUNTERS))
    for r in rows:
        lines.append(r + ',')
    lines.append('};')
    lines.append('')
    lines.append('#endif')
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    open(OUT, 'w').write('\n'.join(lines) + '\n')
    print('OK -> %s (%d bytes)' % (os.path.normpath(OUT), os.path.getsize(OUT)))


if __name__ == '__main__':
    main()
