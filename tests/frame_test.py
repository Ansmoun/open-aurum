"""
Golden end-to-end del FRAME de juego (drawMap @0x33b3c completo).

Compara el render C (modo CLI "frame") contra una referencia Python que
combina las tres piezas ya verificadas por separado:

  1. Suelo + objetos capa3: tools/render_map.py (createFullMap @0x49aa4 +
     drawMapObject @0x56094 camino por defecto) — ya golden en green_test.
  2. Camara: misma referencia de tests/camera_test.py (setCamera modo 0 +
     updateCamera + clamps), screen 480x320 via initScreenSize @0x2b1f4.
  3. Paperdoll normal: misma cadena de tests/scaled_test.py con factor 1.0
     (drawNormalSizeUnit @0x54d50; equivalente a scaled modo 9 escala 0,
     autoconsistencia ya verificada), en la posicion de pantalla de
     drawMap: (unit[0x92] - camX_draw, unit[0x94] - camY_draw).

El recorte del viewport replica el GL_DrawSubImage de drawMap: si draw < 0
el origen pasa al destino y el rectangulo se estrecha; si no, source = draw
y se recorta contra mapW/mapH.

Uso: python3 tests/frame_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, HERE)
import render_map as RM
import verify_paperdoll as V
import camera_test as CT

from PIL import Image, ImageChops

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
RES = os.path.join(ROOT, 'extracted', 'assets', 'res')
W, H = 480, 320

# (mapId, camTileX, camTileY, units "char@tx:ty,...", etiqueta)
CASES = [
    (0, 20, 15, '0@20:15,1@22:16,2@19:17', 'centro con 3 heroes'),
    (0, 2, 2, '0@4:4', 'esquina superior izquierda'),
    (0, 30, 26, '0@30:26,1@31:26', 'borde inferior'),
    (0, 0, 0, '0@1:1', 'camara en origen'),
    (3, 10, 10, '0@10:10', 'mapa chico'),
]


def ref_unit_frame(canvas, char_idx, ox, oy):
    """Dibuja el frame 0 idle dir 0 del personaje char_idx en (ox, oy) de canvas.
    Misma cadena que ref_sheet de scaled_test con escala 0 (factor 1.0)."""
    setname = V.parse_setname()
    anim = V.parse_animdata()
    records = setname[0]
    block = anim[0][V.STATE_BLOCK[0] + 0]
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

    rec = records[block[0]]
    poses = dict(zip(V.SLOT_ORDER, rec[0:10]))
    config = rec[10]
    bframe = poses['body']
    brc = realcount['body'][parts['body']]
    if bframe < 0 or bframe >= brc:
        return
    brec = defines['body'][bframe]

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
        px, py = ox + x, oy + y
        spr = V.atlas_sprite(srcs[slot], img_id, at, s)
        w, h = spr.size
        if w > 0 and h > 0:
            canvas.alpha_composite(spr, (px, py))

    for stage in range(4):
        g = V.s8(ztab[config * 4 + stage])
        if g > 3:
            continue
        for slot in V.ZORDER_GROUPS[g]:
            draw(slot)


def ref_frame(map_id, cam_tx, cam_ty, units):
    m = RM.parse_map(os.path.join(RES, 'mapData', 'mapData_%d.dat' % map_id))
    ti = RM.load_tileinfo()
    base, _, _, _ = RM.compose_floor(m, RES)
    RM.compose_objects(base, m, RES, ti)

    cam = CT.Ref()
    cam.screen_size_init(W, H, 0)
    cam.camera_init(m['w'] * RM.TILE, m['h'] * RM.TILE)
    cam.camera_set(0, cam_tx, cam_ty, [], [])
    env = {'off_x': cam.off_x, 'off_y': cam.off_y, 'render_w': cam.render_w,
           'render_h': cam.render_h, 'shake_flag': 0, 'shake_dir': 1,
           'shake_byte': [0]}
    cam.update(env, [], [])
    dx, dy = cam.draw_x, cam.draw_y

    vp = Image.new('RGBA', (W, H), (0, 0, 0, 255))
    if dx < 0:
        ddx, sx, w = -dx, 0, W + dx
    else:
        ddx, sx, w = 0, dx, W
        if base.size[0] < dx + w:
            w += base.size[0] - (dx + w)
    if dy < 0:
        ddy, sy, h = -dy, 0, H + dy
    else:
        ddy, sy, h = 0, dy, H
        if base.size[1] < dy + h:
            h += base.size[1] - (dy + h)
    vp.paste(base.crop((sx, sy, sx + w, sy + h)), (ddx, ddy))

    # Registro en el grid del board (setUnitMapObjPosition @0x335d0 force=1)
    # y bucle de dibujo de drawMap @0x33b3c: fila exterior 0x517c..0x5184,
    # columna interior 0x5178..0x5180, celda = grid[col*0x33 + row].
    specs = [u for u in units.split(',') if u]
    upxs, upys, chs = [], [], []
    n_tiles = cam.map_w_tiles
    grid = bytearray(n_tiles * 0x33 + 0x33)
    for i in range(len(grid)):
        grid[i] = 0xFF
    for spec in specs:
        ch, tx, ty = [int(v) for v in spec.split('@')[0:1] + spec.split('@')[1].split(':')]
        col, row = CT.ctop(tx) // 18, CT.ctop(ty) // 18
        grid[col * 0x33 + row] = len(chs)
        chs.append(ch)
        upxs.append(CT.ctop(tx))
        upys.append(CT.ctop(ty))
    for row in range(cam.draw_row0, cam.draw_row1 + 1):
        if row < 0 or row >= 0x33:
            continue
        for col in range(cam.draw_col0, cam.draw_col1 + 1):
            if col < 0 or col >= n_tiles:
                continue
            uid = grid[col * 0x33 + row]
            if uid in (0x7F, 0xFF) or uid >= len(chs):
                continue
            ref_unit_frame(vp, chs[uid], upxs[uid] - dx, upys[uid] - dy)
    bg = Image.new('RGBA', vp.size, (0, 0, 0, 255))
    return Image.alpha_composite(bg, vp).convert('RGB'), cam.draw_x, cam.draw_y


def main():
    if not os.path.exists(BIN):
        print('FALTA binario %s (make en port/)' % BIN)
        return 2
    fails = 0
    for map_id, ctx, cty, units, label in CASES:
        out = '/tmp/golden_frame_%d_%d_%d.ppm' % (map_id, ctx, cty)
        r = subprocess.run([BIN, RES, 'frame', str(map_id), out, str(ctx), str(cty), units],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('frame %s: el binario falla (rc=%d): %s' % (label, r.returncode, r.stderr.strip()))
            fails += 1
            continue
        c = Image.open(out).convert('RGB')
        ref, dx, dy = ref_frame(map_id, ctx, cty, units)
        if c.size != ref.size:
            print('frame %s: tamano incompatible C=%s ref=%s' % (label, c.size, ref.size))
            fails += 1
            continue
        diff = ImageChops.difference(c, ref)
        maxdiff = max(e[1] for e in diff.getextrema())
        bad = sum(diff.convert('L').histogram()[2:])
        print('frame %s: cam=(%d,%d), maxdiff=%d, pix diff>1: %d/%d'
              % (label, dx, dy, maxdiff, bad, c.size[0] * c.size[1]))
        if maxdiff > 1:
            fails += 1
    if fails:
        print('FRAME GOLDEN: %d/%d casos FALLAN' % (fails, len(CASES)))
        return 1
    print('FRAME GOLDEN: todos los casos verdes (%d)' % len(CASES))
    return 0


if __name__ == '__main__':
    sys.exit(main())
