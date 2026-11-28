import struct, os, sys
from PIL import Image

ROOT = 'extracted/assets/res'
# Orden del SetName extraído del binario
SLOT_ORDER = ['head', 'body', 'sword', 'shield', 'armor', 'righthand', 'lefthand', 'boots', 'etclayer', 'unused', 'helmet']
# IDs por defecto para el Héroe (asumiremos 0 para todo para forzar carga)
SLOT_IDS = {'body':0,'head':0,'helmet':2,'armor':13,'boots':13,'sword':0,'shield':34,'righthand':0,'lefthand':0,'etclayer':13}

def parse_rle_dat(path, block_size):
    if not os.path.exists(path): return []
    with open(path, 'rb') as f:
        data = f.read()
    idx = 0
    if idx >= len(data): return []
    flag = data[idx]; idx += 1
    multiplier = 1
    if flag == 1:
        multiplier = struct.unpack_from('<H', data, idx)[0]; idx += 2
    result = []
    while idx < len(data):
        count = data[idx]; idx += 1
        blocks = []
        for _ in range(count):
            if idx >= len(data): break
            length = data[idx] * multiplier; idx += 1
            block = data[idx:idx+length]; idx += length
            if len(block) < block_size: block += b'\xff' * (block_size - len(block))
            else: block = block[:block_size]
            blocks.append(block)
        result.append(blocks)
    return result

def parse_atlas(path):
    if not os.path.exists(path): return None
    d = open(path, 'rb').read()
    if len(d) < 12: return None
    hp = struct.unpack_from('>I', d, 0)[0]
    n  = struct.unpack_from('>H', d, hp)[0]
    w  = struct.unpack_from('>H', d, hp+2)[0]
    h  = struct.unpack_from('>H', d, hp+4)[0]
    sprites = [struct.unpack_from('>HH', d, hp+6+i*4) for i in range(n)]
    return dict(n=n, w=w, h=h, sprites=sprites)

def parse_define(path, bpf):
    if not os.path.exists(path): return []
    d = open(path, 'rb').read()
    if len(d) < 4: return []
    count = d[3]
    entries = []
    idx = 4
    for i in range(count):
        if idx >= len(d): break
        n = d[idx]; idx += 1
        for k in range(n):
            if idx + 3 > len(d): break
            b = d[idx:idx+bpf]
            x = struct.unpack('b', b[0:1])[0]
            y = struct.unpack('b', b[1:2])[0]
            s = b[2]
            entries.append((x, y, s))
            idx += bpf
    return entries

def main():
    setName_sets = parse_rle_dat(f'{ROOT}/specialSave/setNameDefine.dat', 11)
    if not setName_sets or not setName_sets[0]:
        print("Error: No se encontraron sets."); return
    
    # Set 0, Frame 0
    frame_indices = setName_sets[0][0]
    print(f"Frame indices (Set 0, Frame 0): {list(frame_indices)}")

    canvas = Image.new('RGBA', (250, 250), (30, 30, 30, 255))
    cx, cy = 125, 125

    for i, slot in enumerate(SLOT_ORDER):
        if slot == 'unused': continue
        slot_id = SLOT_IDS[slot]
        f_idx = frame_indices[i]
        
        if f_idx == 0xff:
            print(f"[{slot:10s}] vacío (0xff)")
            continue

        dp = f'{ROOT}/{slot}Data/{slot}Data_{slot_id}.dat'
        pp = f'{ROOT}/{slot}Image/{slot}Image_{slot_id}.png'
        fp = f'{ROOT}/specialSave/{slot}DefineData.dat'

        # Manejo especial para manos: el jugador usa righthandData para ambas
        if slot == 'lefthand' and not os.path.exists(dp):
            dp = f'{ROOT}/righthandData/righthandData_{slot_id}.dat'
            pp = f'{ROOT}/righthandImage/righthandImage_{slot_id}.png'
            fp = f'{ROOT}/specialSave/righthandDefineData.dat'

        data = parse_atlas(dp)
        bpf = 19 if slot == 'body' else 3
        define_flat = parse_define(fp, bpf)

        if not data or not define_flat:
            print(f"[{slot:10s}] Faltan datos o define."); continue
        if f_idx >= len(define_flat):
            print(f"[{slot:10s}] Frame {f_idx} fuera de rango (max {len(define_flat)})"); continue

        x_off, y_off, sprite_idx = define_flat[f_idx]
        if sprite_idx >= len(data['sprites']):
            print(f"[{slot:10s}] Sprite {sprite_idx} fuera de atlas (max {len(data['sprites'])})"); continue

        sx, sy = data['sprites'][sprite_idx]
        img = Image.open(pp).convert('RGBA')
        crop = img.crop((sx, sy, sx + data['w'], sy + data['h']))
        
        # Si es la mano izquierda, hacemos FLIP X
        if slot == 'lefthand':
            crop = crop.transpose(Image.FLIP_LEFT_RIGHT)

        canvas.alpha_composite(crop, (cx + x_off, cy + y_off))
        print(f"[{slot:10s}] Frame {f_idx:3d} | Sprite {sprite_idx:2d} | Offset ({x_off:3d}, {y_off:3d})")

    canvas.save('/tmp/paperdoll_v3.png')
    print("Guardado en /tmp/paperdoll_v3.png")

if __name__ == '__main__':
    main()
