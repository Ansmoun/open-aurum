"""
Render offline del paperdoll de Allen (charIdx=0, arquetipo 0) contra los assets reales.

Todo el modelo sale del binario (evidencia Ghidra sobre libGameNDKLIB.so, addr ELF = Ghidra - 0x10000):

  drawUnit @0x6c83c
    -> getSetNameDefineIdx @0x6c258 : block = animDataDefine[entry][STATE][dir]
                                      record = block[counter % len(block)]
    -> record SetName de 11 B: [helmet, head, body, sword, shield, armor,
                                righthand, lefthand, boots, etclayer, zorder_config]
       (cada byte = indice de frame en el DefineData de esa parte)
    -> drawNormalSizeUnit @0x54d50 :
         body no visible (imgID<0 / imagen sin cargar / frame >= realCount) -> unidad entera sin dibujar
         resto de slots: frame >= realCount[slot][imgID] -> slot no se dibuja
         pos = ancla_del_body_en_el_record + offset_propio_del_record_de_la_parte
  createNewUnitImage @0x534e4 : atlas grid de 5 columnas;
         sprite i = subtextura (i%5*fw, i/5*fh, w_i, h_i); el par del header es TAMANO (w,h),
         contenido anclado a la esquina sup-izq de la celda.
  zorder: m_abyDrawPartDefine[config*4 + stage] @ELF 0x7cfac (96 B = 24 configs x 4 stages);
         stage 0 = head+helmet, 1 = body+boots+etclayer+armor, 2 = righthand+sword,
         3 = lefthand+shield; valor con signo > 3 -> el stage no dibuja nada.

Formatos .dat (corregidos: los parsers antiguos tenian un desfase de 1 byte por no consumir
el byte COUNT que el motor si salta con iVar5 = iVar5 + 1):
  *DefineData.dat  : [flag=1][mult:u16 LE][count:u8] + count x [n:u8][n x mult B]
                     bytes por frame (bpf = mult): body 19, head 5, resto 3; offsets i8.
  setNameDefine.dat: [flag=1][mult=11:u16 LE][count=149:u8] + 149 x [n:u8][n x 11 B]
                     entry0 (Allen) = 74 records.
  animDataDefine.dat: [flag=0][count=149:u8] + 149 x [n:u8][n x [len:u8][len B]]
                     entry0 = 20 bloques.
  Atlas <slot>Data_<ID>.dat: [header_ptr:u32 BE] -> [n:u16 BE][fw:u16 BE][fh:u16 BE][par (w,h) x n]

Record del body (19 B, esqueleto):
  [+0 dx, +1 dy]                          = posicion del body
  [+2 headAx, +3 headAy]                  = ancla de la cabeza (head y helmet)
  [+4 swordAx, +5 swordAy]                = ancla de la espada
  [+6 shieldAx, +7 shieldAy]              = ancla del escudo
  [+8 armorAx, +9 armorAy]                = ancla de la pechera
  [+10 rhAx, +11 rhAy]                    = ancla de righthand
  [+12 lhAx, +13 lhAy]                    = ancla de lefthand
  [+14 bootsAx, +15 bootsAy]              = ancla de botas
  [+16 etcAx, +17 etcAy]                  = ancla de etclayer
  [+18 spriteIdx]                         = sprite del body
Posiciones: head = body[2,3] + head_rec[0,1]
            helmet = body[2,3] + helmet_rec[0,1] + head_rec[2,3]  (u,v con signo)
            resto = body[ancla] + rec[0,1]

Uso:
  python3 tools/verify_paperdoll.py <idle|walk|attack|death> [outdir] [n_frames] [dir]
Escribe <outdir>/<modo>_allen_dir<dir>.png + .txt y describe cada frame en texto.
"""
import struct, sys, os
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', 'extracted', 'assets', 'res'))
SAVE = os.path.join(ROOT, 'specialSave')
SO   = os.path.join(HERE, '..', 'extracted', 'lib', 'armeabi', 'libGameNDKLIB.so')

SLOT_ORDER = ['helmet', 'head', 'body', 'sword', 'shield', 'armor',
              'righthand', 'lefthand', 'boots', 'etclayer']

# setPartyDefine[0] (arquetipo de Allen): [helmet, head, body, sword, shield,
# armor, righthand, lefthand, boots, etclayer]
ALLEN = {'helmet': 2, 'head': 0, 'body': 0, 'sword': 0, 'shield': 34,
         'armor': 13, 'righthand': 13, 'lefthand': 13, 'boots': 13, 'etclayer': 13}

# Anclas (pares dx,dy) dentro del record de 19 B del body
BODY_ANCHOR = {'head': (2, 3), 'sword': (4, 5), 'shield': (6, 7), 'armor': (8, 9),
               'righthand': (10, 11), 'lefthand': (12, 13),
               'boots': (14, 15), 'etclayer': (16, 17)}

# Grupos por stage del zorder (drawNormalSizeUnit @0x54d50)
ZORDER_GROUPS = {0: ['head', 'helmet'],
                 1: ['body', 'boots', 'etclayer', 'armor'],
                 2: ['righthand', 'sword'],
                 3: ['lefthand', 'shield']}

# getSetNameDefineIdx @0x6c258: estado -> bloque base (dir 0-3 suma al bloque)
STATE_BLOCK = {0: 0, 1: 4, 2: 8, 4: 12}

# Tablas realCount en .rodata del ELF ([slot]: (addr, len)); el inicio de la tabla
# siguiente acota el len de la anterior.
REALCOUNT_ADDR = {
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
ZORDER_TABLE_ADDR = (0x7cfac, 96)
# setUnitImageNumber @0x69290: charImageDefine[charIdx] (22 B: [arquetipo u16,
# 10 paletas u16]) -> arquetipo; IDs de parte desde setPartyDefine[arquetipo]
# (20 B = 10 x u16 LE, orden helmet..etclayer). setPartyDefine @0x7b8f8,
# charImageDefine @0x7a00c (ambos en .rodata del ELF).
CHAR_IMAGE_DEFINE_ADDR = (0x7a00c, 6380)
SET_PARTY_DEFINE_ADDR = (0x7b8f8, 2980)
HERO_NAMES = {0: 'allen', 1: 'simurg', 2: 'enoshu'}


def s8(v):
    return v - 256 if v > 127 else v


def party_parts(char_idx):
    """setUnitImageNumber @0x69290: IDs de las 10 partes del personaje."""
    cid = elf_bytes(*CHAR_IMAGE_DEFINE_ADDR)
    arch = cid[char_idx * 22] | (cid[char_idx * 22 + 1] << 8)
    b = elf_bytes(*SET_PARTY_DEFINE_ADDR)
    ent = b[arch * 20:(arch + 1) * 20]
    parts = [ent[i] | (ent[i + 1] << 8) for i in range(0, 20, 2)]
    return arch, dict(zip(SLOT_ORDER, parts))


def elf_bytes(vaddr, n):
    from elftools.elf.elffile import ELFFile
    f = open(SO, 'rb')
    elf = ELFFile(f)
    for seg in elf.iter_segments():
        if seg['p_type'] == 'PT_LOAD' and seg['p_vaddr'] <= vaddr < seg['p_vaddr'] + seg['p_filesz']:
            f.seek(seg['p_offset'] + vaddr - seg['p_vaddr'])
            return f.read(n)
    raise ValueError('addr 0x%x fuera de PT_LOAD' % vaddr)


def parse_define(slot):
    d = open(os.path.join(SAVE, slot + 'DefineData.dat'), 'rb').read()
    assert d[0] == 1, slot
    mult = struct.unpack_from('<H', d, 1)[0]
    count = d[3]
    i = 4
    ents = []
    for _ in range(count):
        n = d[i]; i += 1
        ents.append([list(d[i + k * mult:i + (k + 1) * mult]) for k in range(n)])
        i += n * mult
    assert i == len(d), (slot, i, len(d))
    return ents


def parse_setname():
    d = open(os.path.join(SAVE, 'setNameDefine.dat'), 'rb').read()
    assert d[0] == 1
    mult = struct.unpack_from('<H', d, 1)[0]
    count = d[3]
    i = 4
    ents = []
    for _ in range(count):
        n = d[i]; i += 1
        ents.append([list(d[i + k * mult:i + (k + 1) * mult]) for k in range(n)])
        i += n * mult
    assert i == len(d), (i, len(d))
    return ents


def parse_animdata():
    d = open(os.path.join(SAVE, 'animDataDefine.dat'), 'rb').read()
    assert d[0] == 0
    count = d[1]
    i = 2
    ents = []
    for _ in range(count):
        n = d[i]; i += 1
        blocks = []
        for _ in range(n):
            ln = d[i]; i += 1
            blocks.append(list(d[i:i + ln])); i += ln
        ents.append(blocks)
    assert i == len(d), (i, len(d))
    return ents


def parse_atlas(slot, sid):
    p = os.path.join(ROOT, slot + 'Data', '%sData_%d.dat' % (slot, sid))
    if not os.path.exists(p):
        return None
    d = open(p, 'rb').read()
    hp = struct.unpack_from('>I', d, 0)[0]
    n, fw, fh = struct.unpack_from('>HHH', d, hp)
    wh = [struct.unpack_from('>HH', d, hp + 6 + i * 4) for i in range(n)]
    return {'n': n, 'fw': fw, 'fh': fh, 'wh': wh}


def atlas_sprite(slot, sid, atlas, idx):
    """createNewUnitImage @0x534e4: grid 5 col; (x,y)=(i%5*fw, i/5*fh); tamano (w,h) del par."""
    img = Image.open(os.path.join(ROOT, slot + 'Image', '%sImage_%d.png' % (slot, sid))).convert('RGBA')
    w, h = atlas['wh'][idx]
    x, y = (idx % 5) * atlas['fw'], (idx // 5) * atlas['fh']
    return img.crop((x, y, x + w, y + h))


def asset_image_slot(slot, img_id):
    """Convencion de IMAGENES (strings @0x86b3b..0x86cd6 del ELF):
    loadMyLefthand @0x691d8: lefthand id < 14 -> righthandImage.
    checkAndCreateEtclayer @0x54874: etclayer id < 14 -> bootsImage (capa trasera
    de pierna/brazo; por eso falta una pierna y un brazo si se omite).
    El DefineData es SIEMPRE el propio del slot (etclayerDefineData.dat)."""
    if slot == 'lefthand' and img_id < 14:
        return 'righthand'
    if slot == 'etclayer' and img_id < 14:
        return 'boots'
    return slot


def slot_sprite_idx(slot, frec):
    if slot == 'body':
        return frec[18]
    if slot == 'head':
        return frec[4]
    return frec[2]


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else 'idle'
    outdir = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, '..', 'docs', 'evidencia')
    outdir = os.path.normpath(outdir)
    n_frames = int(sys.argv[3]) if len(sys.argv) > 3 else (8 if mode in ('idle', 'walk') else 4)
    dirn = int(sys.argv[4]) if len(sys.argv) > 4 else 0
    char_idx = int(sys.argv[5]) if len(sys.argv) > 5 else 0

    state = {'idle': 0, 'walk': 1, 'attack': 2, 'death': 4}[mode]
    base_block = STATE_BLOCK[state]

    setname = parse_setname()
    anim = parse_animdata()
    records = setname[0]
    block = anim[0][base_block + dirn]
    arch, parts = party_parts(char_idx)
    hero = HERO_NAMES.get(char_idx, 'char%d' % char_idx)
    ztab = list(elf_bytes(*ZORDER_TABLE_ADDR))
    realcount = {s: list(elf_bytes(*REALCOUNT_ADDR[s])) for s in SLOT_ORDER}

    defines = {}
    atlases = {}
    for slot in SLOT_ORDER:
        sid = parts[slot]
        if sid >= 65535 or sid < 0:
            defines[slot] = None
            atlases[slot] = None
            continue
        src = asset_image_slot(slot, sid)
        defines[slot] = parse_define(slot)[sid]
        atlases[slot] = parse_atlas(src, sid)

    lines = []
    log = lines.append
    log('== verify_paperdoll: %s (charIdx %d, arquetipo %d), modo %s (bloque %d, dir %d) ==' % (hero, char_idx, arch, mode, base_block + dirn, dirn))
    log('block (%d frames) = %s' % (len(block), block))
    log('')

    CELL = 80
    OX, OY = CELL // 2, CELL - 28
    sheet = Image.new('RGBA', (CELL * n_frames, CELL + 14), (46, 46, 54, 255))

    for fi in range(min(n_frames, len(block))):
        k = block[fi]
        rec = records[k]
        config = rec[10]
        poses = dict(zip(SLOT_ORDER, rec[0:10]))
        log('--- frame %d: record %d ---' % (fi, k))
        log('  setname rec: helmet=%d head=%d body=%d sword=%d shield=%d armor=%d rh=%d lh=%d boots=%d etc=%d zconfig=%d'
            % (rec[0], rec[1], rec[2], rec[3], rec[4], rec[5], rec[6], rec[7], rec[8], rec[9], config))

        stages = [s8(ztab[config * 4 + stage]) for stage in range(4)]
        log('  zorder config %d -> stages %s' % (config, stages))

        bframe = poses['body']
        brc = realcount['body'][parts['body']]
        if bframe < 0 or bframe >= brc:
            log('  BODY oculto (frame %d >= realCount %d) -> unidad entera sin dibujar' % (bframe, brc))
            continue
        brec = defines['body'][bframe]

        canvas = Image.new('RGBA', (CELL, CELL), (0, 0, 0, 0))
        drawn = 0

        def draw(slot):
            nonlocal drawn
            f = poses[slot]
            img_id = parts[slot]
            if img_id >= 65535 or img_id < 0:
                log('  %-9s f=%2d  OCULTO (sin imagen: setPartyDefine = -1)' % (slot, f))
                return
            src = asset_image_slot(slot, img_id)
            rc = realcount[slot][img_id] if img_id < len(realcount[slot]) else 0
            if f < 0 or f >= rc:
                log('  %-9s f=%2d  OCULTO (frame >= realCount %d)' % (slot, f, rc))
                return
            img_path = os.path.join(ROOT, src + 'Image', '%sImage_%d.png' % (src, img_id))
            if not os.path.exists(img_path):
                log('  %-9s f=%2d  OCULTO (imagen %s no existe -> carga falla)' % (slot, f, os.path.basename(img_path)))
                return
            frec = defines[slot][f]
            at = atlases[slot]
            s = slot_sprite_idx(slot, frec)
            if at is None or s >= at['n']:
                log('  %-9s f=%2d  OCULTO (sprite %d >= n %s)' % (slot, f, s, at['n'] if at else None))
                return
            if slot == 'body':
                x, y = s8(brec[0]), s8(brec[1])
            elif slot == 'head':
                x = s8(brec[2]) + s8(frec[0]); y = s8(brec[3]) + s8(frec[1])
            elif slot == 'helmet':
                hrec = defines['head'][poses['head']]
                x = s8(brec[2]) + s8(frec[0]) + s8(hrec[2])
                y = s8(brec[3]) + s8(frec[1]) + s8(hrec[3])
            else:
                ax, ay = BODY_ANCHOR[slot]
                x = s8(brec[ax]) + s8(frec[0]); y = s8(brec[ay]) + s8(frec[1])
            spr = atlas_sprite(src, img_id, at, s)
            w, h = spr.size
            canvas.alpha_composite(spr, (OX + x, OY + y))
            drawn += 1
            log('  %-9s f=%2d  sprite=%2d  (w,h)=(%2d,%2d)  celda=(%3d,%3d)  pos=(%4d,%4d)'
                % (slot, f, s, w, h, (s % 5) * at['fw'], (s // 5) * at['fh'], x, y))

        for stage in range(4):
            g = stages[stage]
            if g > 3:
                log('  stage %d: valor %d > 3 -> no dibuja nada' % (stage, g))
                continue
            for slot in ZORDER_GROUPS[g]:
                draw(slot)

        sheet.alpha_composite(canvas, (fi * CELL, 0))
        d = ImageDraw.Draw(sheet)
        d.text((fi * CELL + 2, CELL), str(fi), fill=(220, 220, 220, 255))
        log('  sprites dibujados: %d' % drawn)
        log('')

    os.makedirs(outdir, exist_ok=True)
    png = os.path.join(outdir, '%s_%s_dir%d.png' % (mode, hero, dirn))
    txt = os.path.join(outdir, '%s_%s_dir%d.txt' % (mode, hero, dirn))
    sheet.save(png)
    open(txt, 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    print('PNG -> %s' % png)
    print('TXT -> %s' % txt)


if __name__ == '__main__':
    main()
