"""
Golden test del paperdoll: compara el render del port C (PPM) contra la
referencia Python (docs/evidencia/*.png) con tolerancia +-1 por canal.

Uso: python3 tests/golden_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))
BIN  = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

from PIL import Image, ImageChops

BG = (46, 46, 54)
CASES = [('idle', 8, d, 'tests/evidencia/idle_allen_dir%d.png' % d, 0) for d in range(4)] \
      + [('walk', 8, d, 'tests/evidencia/walk_allen_dir%d.png' % d, 0) for d in range(4)] \
      + [('attack', 8, d, 'tests/evidencia/attack_allen_dir%d.png' % d, 0) for d in range(4)] \
      + [('death', 4, 0, 'tests/evidencia/death_allen_dir0.png', 0)] \
      + [('idle', 8, 0, 'tests/evidencia/idle_simurg_dir0.png', 1),
         ('idle', 8, 0, 'tests/evidencia/idle_enoshu_dir0.png', 2)]

# mapas: binario <root> map <mapId> <out.ppm>; referencia = floor PNG (fondo negro)
MAP_CASES = [1, 0, 3]

def flatten_rgba(img, bg=BG):
    bg = Image.new('RGBA', img.size, bg + (255,))
    return Image.alpha_composite(bg, img.convert('RGBA')).convert('RGB')

def main():
    if not os.path.exists(BIN):
        print('FALTA binario %s (make en port/)' % BIN)
        return 2
    fails = 0
    for mode, n, dirn, ref_path, char_idx in CASES:
        out = '/tmp/golden_%s_d%d.ppm' % (mode, dirn)
        r = subprocess.run([BIN, ASSETS, mode, out, str(n), str(dirn), str(char_idx)], capture_output=True, text=True)
        if r.returncode != 0:
            print('%s: el binario falla (rc=%d): %s' % (mode, r.returncode, r.stderr.strip()))
            fails += 1
            continue
        c = Image.open(out)
        ref = Image.open(os.path.join(ROOT, ref_path))
        if c.size[0] != ref.size[0] or c.size[1] > ref.size[1]:
            print('%s: tamano incompatible C=%s ref=%s' % (mode, c.size, ref.size))
            fails += 1
            continue
        c = c.crop((0, 0, c.size[0], c.size[1]))
        ref = ref.crop((0, 0, c.size[0], c.size[1]))
        a, b = flatten_rgba(c), flatten_rgba(ref)
        diff = ImageChops.difference(a, b)
        extrema = diff.getextrema()
        maxdiff = max(e[1] for e in extrema)
        hist = diff.convert('L').histogram()
        bad = sum(hist[2:])   # pixeles con diff L > 1
        total = c.size[0] * c.size[1]
        print('%s: maxdiff=%d, pixeles con diff>1: %d/%d (%.3f%%)'
              % (mode, maxdiff, bad, total, 100.0 * bad / total))
        if maxdiff > 1:
            fails += 1
    for map_id in MAP_CASES:
        out = '/tmp/golden_map%d.ppm' % map_id
        r = subprocess.run([BIN, ASSETS, 'map', str(map_id), out], capture_output=True, text=True)
        if r.returncode != 0:
            print('map%d: el binario falla (rc=%d): %s' % (map_id, r.returncode, r.stderr.strip()))
            fails += 1
            continue
        c = Image.open(out)
        ref = Image.open(os.path.join(ROOT, 'tests/evidencia/map_%d_floor.png' % map_id))
        if c.size != ref.size:
            print('map%d: tamano incompatible C=%s ref=%s' % (map_id, c.size, ref.size))
            fails += 1
            continue
        a, b = flatten_rgba(c, (0, 0, 0)), flatten_rgba(ref, (0, 0, 0))
        diff = ImageChops.difference(a, b)
        maxdiff = max(e[1] for e in diff.getextrema())
        print('map%d: maxdiff=%d' % (map_id, maxdiff))
        if maxdiff > 1:
            fails += 1
    for map_id in MAP_CASES:
        out = '/tmp/golden_mapfull%d.ppm' % map_id
        r = subprocess.run([BIN, ASSETS, 'mapfull', str(map_id), out], capture_output=True, text=True)
        if r.returncode != 0:
            print('mapfull%d: el binario falla (rc=%d): %s' % (map_id, r.returncode, r.stderr.strip()))
            fails += 1
            continue
        c = Image.open(out)
        ref = Image.open(os.path.join(ROOT, 'tests/evidencia/map_%d_full.png' % map_id))
        if c.size != ref.size:
            print('map%d: tamano incompatible C=%s ref=%s' % (map_id, c.size, ref.size))
            fails += 1
            continue
        a, b = flatten_rgba(c, (0, 0, 0)), flatten_rgba(ref, (0, 0, 0))
        diff = ImageChops.difference(a, b)
        maxdiff = max(e[1] for e in diff.getextrema())
        print('mapfull%d: maxdiff=%d' % (map_id, maxdiff))
        if maxdiff > 1:
            fails += 1

    total_casos = len(CASES) + len(MAP_CASES) * 2
    if fails:
        print('GOLDEN: %d/%d casos FALLAN' % (fails, total_casos))
        return 1
    print('GOLDEN: todos los casos verdes')
    return 0

if __name__ == '__main__':
    sys.exit(main())
