"""
Golden test del paperdoll ESCALADO (drawScalingUnit @0x554b8).

Compara el render C (modo CLI "scaled") contra una referencia Python
independiente que replica la cadena verificada del binario:

  - cadenas de records/visibilidad/zorder identicas a verify_paperdoll.py
    (drawNormalSizeUnit @0x54d50, tablas @0x7c49c..0x7cfac)
  - posiciones escaladas: x = base + off + trunc(off*S/10) con la division
    entera de C (__divsi3 @drawScalingUnit: 0x554b8)
  - tamano del sprite: f = (float)S * 0.1f + 1.0f (GRP_SetScale @0x79240,
    const float 0x3dcccccd en el pool), quad = (w*f, h*f)
    (GL_DrawSubImageEX @0x7dd00); en modos 1/2 drawUnitImg @0x70730 fuerza
    S=10. Muestreo nearest por centro del texel (el filtrado GL real no es
    reproducible offline; se fija la convencion en ambos lados).

Casos:
  (modo, escala) = (9,5) enemigos tipo 1/4 (addNewUnit @0x56df8: factor 1.5x)
                   (2,10) flash de golpe (setUnitStatus @0x68df0: factor 2x)
                   (1,10) modo 1 (drawUnitImg fuerza SetScale(10))
                   (9,0)  factor 1.0 -> debe ser identico al dibujado normal
  ademas: scaled(9,0) == normal, pixel a pixel, en C y en Python.

Uso: python3 tests/scaled_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import verify_paperdoll as V

from PIL import Image, ImageChops

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')
BG = (46, 46, 54)
CELL, OX, OY = 80, 40, 52

CASES = [
    ('idle',   8, 0, 0, 9, 5),
    ('walk',   8, 1, 0, 9, 5),
    ('attack', 8, 0, 0, 9, 5),
    ('death',  4, 0, 0, 9, 5),
    ('idle',   8, 0, 0, 2, 10),
    ('idle',   8, 0, 0, 1, 10),
    ('idle',   8, 0, 0, 9, 0),
    ('idle',   8, 1, 1, 9, 5),
    ('idle',   8, 0, 2, 9, 5),
]


def c_div(a, b):
    """Division entera de C (trunc hacia 0), como __divsi3."""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def f32(x):
    return struct.unpack('<f', struct.pack('<f', x))[0]


def scale_nearest(spr, dw, dh):
    sw, sh = spr.size
    out = Image.new('RGBA', (dw, dh), (0, 0, 0, 0))
    sp, op = spr.load(), out.load()
    for j in range(dh):
        sy = min((2 * j + 1) * sh // (2 * dh), sh - 1)
        for i in range(dw):
            sx = min((2 * i + 1) * sw // (2 * dw), sw - 1)
            op[i, j] = sp[sx, sy]
    return out


def ref_sheet(mode, n_frames, dirn, char_idx, draw_mode, scale):
    """Render de referencia Python del modo escalado (misma cadena que el C)."""
    state = {'idle': 0, 'walk': 1, 'attack': 2, 'death': 4}[mode]
    setname = V.parse_setname()
    anim = V.parse_animdata()
    records = setname[0]
    block = anim[0][V.STATE_BLOCK[state] + dirn]
    _, parts = V.party_parts(char_idx)
    ztab = list(V.elf_bytes(*V.ZORDER_TABLE_ADDR))
    realcount = {s: list(V.elf_bytes(*V.REALCOUNT_ADDR[s])) for s in V.SLOT_ORDER}
    defines, atlases, srcs = {}, {}, {}
    for slot in V.SLOT_ORDER:
        sid = parts[slot]
        if sid >= 65535 or sid < 0:
            defines[slot] = atlases[slot] = None
            continue
        srcs[slot] = V.asset_image_slot(slot, sid)
        defines[slot] = V.parse_define(slot)[sid]
        atlases[slot] = V.parse_atlas(srcs[slot], sid)

    n = min(n_frames, len(block))
    sheet = Image.new('RGBA', (CELL * n, CELL), (0, 0, 0, 0))
    for fi in range(n):
        rec = records[block[fi]]
        poses = dict(zip(V.SLOT_ORDER, rec[0:10]))
        config = rec[10]
        bframe = poses['body']
        brc = realcount['body'][parts['body']]
        if bframe < 0 or bframe >= brc:
            continue
        brec = defines['body'][bframe]
        canvas = Image.new('RGBA', (CELL, CELL), (0, 0, 0, 0))

        def draw(slot):
            f = poses[slot]
            img_id = parts[slot]
            if img_id >= 65535 or img_id < 0:
                return
            rc = realcount[slot][img_id] if img_id < len(realcount[slot]) else 0
            if f < 0 or f >= rc:
                return
            img_path = os.path.join(V.ROOT, srcs[slot] + 'Image',
                                    '%sImage_%d.png' % (srcs[slot], img_id))
            if not os.path.exists(img_path):
                return
            frec = defines[slot][f]
            at = atlases[slot]
            s = V.slot_sprite_idx(slot, frec)
            if at is None or s >= at['n']:
                return
            if slot == 'body':
                x, y = V.s8(brec[0]), V.s8(brec[1])
            elif slot == 'head':
                x, y = V.s8(brec[2]) + V.s8(frec[0]), V.s8(brec[3]) + V.s8(frec[1])
            elif slot == 'helmet':
                hrec = defines['head'][poses['head']]
                x = V.s8(brec[2]) + V.s8(frec[0]) + V.s8(hrec[2])
                y = V.s8(brec[3]) + V.s8(frec[1]) + V.s8(hrec[3])
            else:
                ax, ay = V.BODY_ANCHOR[slot]
                x, y = V.s8(brec[ax]) + V.s8(frec[0]), V.s8(brec[ay]) + V.s8(frec[1])
            px = OX + x + c_div(x * scale, 10)
            py = OY + y + c_div(y * scale, 10)
            spr = V.atlas_sprite(srcs[slot], img_id, at, s)
            w, h = spr.size
            sf = scale if draw_mode == 9 else 10
            fac = f32(f32(sf * f32(0.1)) + 1.0)
            dw = int(f32(w * fac))
            dh = int(f32(h * fac))
            if dw > 0 and dh > 0:
                canvas.alpha_composite(scale_nearest(spr, dw, dh), (px, py))

        for stage in range(4):
            g = V.s8(ztab[config * 4 + stage])
            if g > 3:
                continue
            for slot in V.ZORDER_GROUPS[g]:
                draw(slot)
        sheet.alpha_composite(canvas, (fi * CELL, 0))
    return sheet, n


def flatten(img):
    bg = Image.new('RGBA', img.size, BG + (255,))
    return Image.alpha_composite(bg, img.convert('RGBA')).convert('RGB')


def main():
    if not os.path.exists(BIN):
        print('FALTA binario %s (make en port/)' % BIN)
        return 2
    fails = 0
    for mode, n, dirn, ch, dm, sc in CASES:
        out = '/tmp/golden_scaled_%s_d%d_c%d_m%d_s%d.ppm' % (mode, dirn, ch, dm, sc)
        r = subprocess.run([BIN, ASSETS, 'scaled', mode, out, str(n), str(dirn), str(ch),
                            str(dm), str(sc)], capture_output=True, text=True)
        if r.returncode != 0:
            print('scaled %s m%d s%d: el binario falla (rc=%d): %s'
                  % (mode, dm, sc, r.returncode, r.stderr.strip()))
            fails += 1
            continue
        c = Image.open(out).convert('RGB')
        ref, n_ref = ref_sheet(mode, n, dirn, ch, dm, sc)
        ref = flatten(ref)
        if c.size[0] != ref.size[0]:
            print('scaled %s m%d s%d: ancho incompatible C=%s ref=%s'
                  % (mode, dm, sc, c.size, ref.size))
            fails += 1
            continue
        c = c.crop((0, 0, ref.size[0], ref.size[1]))
        diff = ImageChops.difference(c, ref)
        maxdiff = max(e[1] for e in diff.getextrema())
        bad = sum(diff.convert('L').histogram()[2:])
        print('scaled %s dir%d char%d m%d s%d: maxdiff=%d, pix diff>1: %d/%d'
              % (mode, dirn, ch, dm, sc, maxdiff, bad, c.size[0] * c.size[1]))
        if maxdiff > 1:
            fails += 1

    # autoconsistencia: scaled(9,0) debe ser identico al dibujado normal del C
    r1 = subprocess.run([BIN, ASSETS, 'idle', '/tmp/gsn.ppm', '8', '0', '0'],
                        capture_output=True)
    r2 = subprocess.run([BIN, ASSETS, 'scaled', 'idle', '/tmp/gss.ppm', '8', '0', '0', '9', '0'],
                        capture_output=True)
    if r1.returncode == 0 and r2.returncode == 0:
        same = ImageChops.difference(Image.open('/tmp/gsn.ppm').convert('RGB'),
                                     Image.open('/tmp/gss.ppm').convert('RGB')).getbbox() is None
        print('autoconsistencia scaled(9,0) == normal: %s' % same)
        if not same:
            fails += 1
    else:
        print('autoconsistencia: el binario falla')
        fails += 1

    if fails:
        print('SCALED GOLDEN: %d casos FALLAN' % fails)
        return 1
    print('SCALED GOLDEN: todos los casos verdes (%d + autoconsistencia)' % len(CASES))
    return 0


if __name__ == '__main__':
    sys.exit(main())
