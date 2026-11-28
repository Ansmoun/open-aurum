"""
Render de prueba del paperdoll de Allen (charIdx=0) contra los assets reales.

Cadena replicada (evidencia Ghidra sobre libGameNDKLIB.so):
  drawUnit @0x6c83c
    -> getSetNameDefineIdx @0x6c258 : animDataDefine[(state,dir)][counter] -> record_idx
    -> record SetName de 11 B: [helmet,head,body,sword,shield,armor,righthand,
                               lefthand,boots,etclayer] + zorder (byte 10)
    -> drawNormalSizeUnit @0x54d50 :
         pos_slot = (x,y) + body_frame[dx/dy_slot] + slot_frame[x/y]
         sprite   = DefineData_frame[sprite_src]
  createNewUnitImage @0x534e4 : atlas grid 5 col; x=col*fw, y=row*fh, (w,h) del par.
  Visibilidad: pose >= defineRealCount[b0]  ->  slot no se dibuja.

Uso: python3 tools/verify_paperdoll.py [salida.png] [n_frames]
"""
import struct, sys, os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', 'extracted', 'assets', 'res')
SAVE = os.path.join(ROOT, 'specialSave')
SO   = os.path.join(HERE, '..', 'extracted', 'lib', 'armeabi', 'libGameNDKLIB.so')

ALLEN = {'helmet':2,'head':0,'body':0,'sword':0,'shield':34,
         'armor':13,'righthand':13,'lefthand':13,'boots':13,'etclayer':13}
SETNAME_ORDER = ['helmet','head','body','sword','shield','armor',
                 'righthand','lefthand','boots','etclayer']
BODY_DX = {'head':2,'sword':4,'shield':6,'armor':8,
           'righthand':10,'lefthand':12,'boots':14,'etclayer':16}

def s8(v):
    """Los offsets en DefineData son i8 (252 -> -4, confirmado contra Aurum.md 4.6)."""
    return v - 256 if v > 127 else v

def parse_define(path):
    d = open(path,'rb').read()
    flag = d[0]; i = 1; mult = 1
    if flag == 1:
        mult = struct.unpack_from('<H', d, 1)[0]; i = 3
    count = d[i]; i += 1
    ents = []
    for _ in range(count):
        n = d[i]; i += 1
        ents.append([d[i+k*mult:i+(k+1)*mult] for k in range(n)]); i += n*mult
    return ents

def parse_setname():
    d = open(os.path.join(SAVE,'setNameDefine.dat'),'rb').read()
    i = 3; ents = []
    while i < len(d):
        n = d[i]; i += 1
        ents.append([d[i+k*11:i+(k+1)*11] for k in range(n)]); i += n*11
    return ents

def parse_animdata():
    d = open(os.path.join(SAVE,'animDataDefine.dat'),'rb').read()
    i = 1; ents = []
    while i < len(d):
        n = d[i]; i += 1
        blocks = []
        for k in range(n):
            if i + 66 > len(d): break
            blocks.append(d[i:i+66]); i += 66
        ents.append(blocks)
    return ents

def parse_atlas(slot, sid):
    p = f'{ROOT}/{slot}Data/{slot}Data_{sid}.dat'
    if not os.path.exists(p): return None
    d = open(p,'rb').read()
    hp = struct.unpack_from('>I', d, 0)[0]
    n, fw, fh = struct.unpack_from('>HHH', d, hp)
    wh = [struct.unpack_from('>HH', d, hp+6+i*4) for i in range(n)]
    return {'n': n, 'fw': fw, 'fh': fh, 'wh': wh}

USE_ANCHOR = False   # True = restar (sx,sy) del header a la posicion del sprite

def atlas_sprite(slot, sid, atlas, idx):
    """Modelo D (validado: 8/8 atlas cuadran exacto con el PNG):
    celda completa (col*fw, row*fh, fw, fh) sobre grid de 5 columnas.
    El par (sx,sy) del header = ancla del sprite (uso pendiente de verificar)."""
    img = Image.open(f'{ROOT}/{slot}Image/{slot}Image_{sid}.png').convert('RGBA')
    col, row = idx % 5, idx // 5
    x, y = col * atlas['fw'], row * atlas['fh']
    return img.crop((x, y, x+atlas['fw'], y+atlas['fh']))

def read_zorder_table():
    from elftools.elf.elffile import ELFFile
    f = open(SO,'rb'); elf = ELFFile(f)
    for s in elf.iter_segments():
        if s['p_type']=='PT_LOAD' and s['p_vaddr'] <= 0x7cfac < s['p_vaddr']+s['p_filesz']:
            f.seek(s['p_offset'] + 0x7cfac - s['p_vaddr'])
            return list(f.read(96))
    return None

def main():
    out = sys.argv[1] if len(sys.argv) > 1 else '/tmp/allen_proof.png'
    NF = int(sys.argv[2]) if len(sys.argv) > 2 else 8

    records = parse_setname()[0]
    anim    = parse_animdata()[0]
    block0  = anim[0]
    ztab    = read_zorder_table()

    defines, atlases = {}, {}
    for slot, sid in ALLEN.items():
        src = 'righthand' if slot == 'lefthand' else slot
        defines[slot] = parse_define(f'{SAVE}/{src}DefineData.dat')[sid]
        atlases[slot] = parse_atlas(src, sid)

    n_frames = min(NF, len(block0))
    CELL = 96
    sheet = Image.new('RGBA', (CELL*n_frames, CELL+14), (40,40,46,255))

    for fi in range(n_frames):
        rec = records[block0[fi]]
        zi  = rec[10]
        cases = ztab[zi*4:zi*4+4] if ztab and zi*4+4 <= len(ztab) else [0,1,2,3]
        poses = dict(zip(SETNAME_ORDER, rec[0:10]))

        def frame_of(slot):
            pi = poses[slot]
            if pi >= len(defines[slot]):
                return None
            return defines[slot][pi]

        bf = frame_of('body')
        if bf is None: continue
        bx, by, bsrc = s8(bf[0]), s8(bf[1]), bf[18]

        canvas = Image.new('RGBA', (CELL, CELL), (0,0,0,0))
        def draw(slot, f):
            if f is None: return
            src = 'righthand' if slot=='lefthand' else slot
            at = atlases[slot]
            if at is None or not os.path.exists(f'{ROOT}/{src}Image/{src}Image_{ALLEN[src]}.png'):
                return
            x, y, s = s8(f[0]), s8(f[1]), (f[18] if slot=='body' else f[2])
            if s >= at['n']: return
            ox, oy = (bx, by) if slot=='body' else (bx + s8(bf[BODY_DX[slot]]) + x,
                                                   by + s8(bf[BODY_DX[slot]+1]) + y)
            src_id = ALLEN['righthand' if slot=='lefthand' else slot]
            spr = atlas_sprite(slot if slot!='lefthand' else 'righthand', src_id, at, s)
            if USE_ANCHOR:
                ax, ay = at['wh'][s]
                ox, oy = ox - ax, oy - ay
            canvas.alpha_composite(spr, (CELL//2 + ox, CELL//2 + 8 + oy))

        for case in cases:
            if case == 0:
                draw('head', frame_of('head')); draw('helmet', frame_of('helmet'))
            elif case == 1:
                draw('body', bf)
                for s in ('boots','etclayer','armor'): draw(s, frame_of(s))
            elif case == 2:
                for s in ('righthand','sword'): draw(s, frame_of(s))
            elif case == 3:
                for s in ('lefthand','shield'): draw(s, frame_of(s))

        sheet.alpha_composite(canvas, (fi*CELL, 0))

    sheet.save(out)
    print(f"OK {n_frames} frames -> {out}")
    print("recs usados:", [block0[k] for k in range(n_frames)])
    print("poses body:", [records[block0[k]][2] for k in range(n_frames)],
          "(orden A: byte2=body)")

if __name__ == '__main__':
    main()
