"""
Render offline del SUELO de un mapa (mapData_N.dat) contra los assets reales.

Referencia: libGameNDKLIB.so (addrs Ghidra; ELF = Ghidra - 0x10000).

  loadMap @0x35b6c        parseo de res/mapData/mapData_%d.dat (lector global
                          readDataByte @0x59a2c / readDataShort @0x59a50, LE).
  loadTile @0x33358       carga res/tileSet/tileSet_%d.dat (2 B: [n][x]) para
                          VV y para id2; marca flags=1 si capa >= n.
  createFullMap @0x49aa4  compone el suelo: por celda dibuja el tile capa1 desde
                          resultimage_VV y ENCIMA el tile capa2 desde
                          resultimage_id2 (si capa2 != 0xFFFF); tile v ->
                          src = (v % 10 * 18, v / 10 * 18) en un atlas de
                          10 columnas de 18x18 (GL_DrawSubImageFull).
  drawMap @0x33b3c        pinta esa imagen compuesta 1:1 con la camara
                          (GL_DrawSubImage), luego unidades y objetos capa3 por
                          filas (z-order por Y). Tiles 18x18 top-down
                          (resetMapBoard @0x3366c: pixelW = w*18, pixelH = h*18).

Formato mapData_N.dat (verificado byte a byte con mapData_0/1/2/3):
  [id=4][w][h][3 bytes sin usar][VV]           cabecera (8 B hasta capa1)
  capa1 : w*h bytes   (tile x,y en offset x*h + y; valor = indice de tile)
  [3 bytes sin usar][id2]
  capa2 : w*h bytes   (255 = sin overlay: su tile (5,25) cae fuera del atlas)
  [3 bytes sin usar]
  capa3 : w*h SHORTS LE (0xFFFF = vacio; <0x91 objeto via tileInfo;
          0xB4 objeto de lista, 0xB5 portal, 0xB7 spawn de coordenadas,
          >=0x91 spawn de unidad via tabla de triples)
  [3 bytes sin usar]
  eventos (loadEvent, no portado todavia)

Colision (flags por celda, byte @struct+0xD, stride 0x33):
  flags = 0 -> transitable (checkPositionMove @0x3369c devuelve flags==0;
             checkNextFieldMovePos @0x3452c cancela el paso si devuelve 0)
  flags = 1 -> bloqueado por loadTile (capa1 >= n(VV) o capa2 >= n(id2))
  flags = 2 -> bloqueado por footprint de capa3 (loadMap, requiere tileInfo)

Uso:
  python3 tools/render_map.py <mapId> [outdir]
    -> outdir/map_<id>_floor.png  (suelo compuesto, w*18 x h*18)
       outdir/map_<id>_walk.png   (overlay de transitabilidad verde/rojo)
       outdir/map_<id>.txt        (resumen + ASCII de transitabilidad)
"""
import os
import struct
import sys
from collections import Counter

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..", "extracted", "assets", "res")
SO = os.path.join(HERE, "..", "extracted", "lib", "armeabi", "libGameNDKLIB.so")
TILE = 18
ATLAS_COLS = 10


def elf_read(vaddr, n):
    """Lee n bytes de la vaddr ELF del .so (via PT_LOAD)."""
    d = open(SO, "rb").read()
    phoff = struct.unpack_from("<I", d, 28)[0]
    phentsize = struct.unpack_from("<H", d, 42)[0]
    phnum = struct.unpack_from("<H", d, 44)[0]
    for i in range(phnum):
        off = phoff + i * phentsize
        p_type, p_offset, p_vaddr = struct.unpack_from("<III", d, off)
        p_filesz = struct.unpack_from("<I", d, off + 16)[0]
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            o = p_offset + vaddr - p_vaddr
            return d[o:o + n]
    raise ValueError("addr 0x%x fuera de PT_LOAD" % vaddr)


def load_tileinfo():
    """Tabla tileInfo (5 B/id, 0x91 ids): [fp i8][b1 i8][xoff i8][yoff i8][solid u8].

    Puntero estatico @ELF 0x79510 (Ghidra 0x89510) -> tabla @ELF 0xbaaca
    (Ghidra 0xcaaca, en .data). Nunca se reescribe en runtime (unicas xrefs:
    loadMap @0x35d8e y loadImageGameObject @0x55d7e, ambas lectura)."""
    ptr = struct.unpack("<I", elf_read(0x79510, 4))[0]
    return elf_read(ptr, 0x91 * 5)


def obj_offset(ti, oid, img_h):
    """Offsets px del objeto (loadImageGameObject @0x55d4c).

    xoff = ((adj >> 1) * 18) + ti[oid*5+2] con adj segun fp:
      1->0; 2,3,4->fp-2; 5->fp-4; 6->fp-6; otro->0; luego max(adj,0).
    yoff = ti[oid*5+3] - imgH + 18."""
    fp = ti[oid * 5]
    if fp >= 128:
        fp -= 256
    if fp < 1:
        return None
    if fp == 1:
        adj = 0
    elif fp in (2, 3, 4):
        adj = fp - 2
    elif fp == 5:
        adj = fp - 4
    elif fp == 6:
        adj = fp - 6
    else:
        adj = 0
    if adj < 0:
        adj = 0
    xo = (adj >> 1) * TILE + (ti[oid * 5 + 2] - 256 if ti[oid * 5 + 2] >= 128 else ti[oid * 5 + 2])
    yo = (ti[oid * 5 + 3] - 256 if ti[oid * 5 + 3] >= 128 else ti[oid * 5 + 3]) - img_h + TILE
    return xo, yo


def load_tileset_counts(res_root):
    """tileSet_%d.dat = [n][x] (2 B); n = primer indice bloqueado (loadTile @0x33358)."""
    counts = {}
    d = os.path.join(res_root, "tileSet")
    for f in os.listdir(d):
        if not f.endswith(".dat"):
            continue
        i = int(f.split("_")[1].split(".")[0])
        b = open(os.path.join(d, f), "rb").read()
        counts[i] = (b[0], b[1])
    return counts


def parse_map(path):
    b = open(path, "rb").read()
    p = 0
    rid = b[p]; p += 1
    w = b[p]; p += 1
    h = b[p]; p += 1
    p += 3
    vv = b[p]; p += 1
    capa1 = [[b[p + x * h + y] for y in range(h)] for x in range(w)]
    p += w * h
    p += 3
    id2 = b[p]; p += 1
    capa2 = [[b[p + x * h + y] for y in range(h)] for x in range(w)]
    p += w * h
    p += 3
    capa3 = [[b[p + 2 * (x * h + y)] | (b[p + 2 * (x * h + y) + 1] << 8) for y in range(h)]
             for x in range(w)]
    p += w * h * 2
    p += 3
    return dict(id=rid, w=w, h=h, vv=vv, id2=id2, c1=capa1, c2=capa2, c3=capa3,
                consumed=p, total=len(b), events=b[p:])


def atlas_cell(atlas, v):
    """Coordenadas (px) del tile v en el atlas de 10 columnas (createFullMap @0x49aa4)."""
    cols = atlas.size[0] // TILE
    rows = atlas.size[1] // TILE
    if v < 0 or (v // ATLAS_COLS) >= rows:
        return None
    sx = (v % ATLAS_COLS) * TILE
    sy = (v // ATLAS_COLS) * TILE
    if (v % ATLAS_COLS) >= cols:
        return None
    return (sx, sy)


def compose_floor(m, res_root):
    """createFullMap @0x49aa4: capa1 desde resultimage_VV, capa2 encima desde resultimage_id2.

    Los tiles se dibujan con GL_DrawSubImageFull = quad GL con glBlendFunc
    (alpha blend), NO paste en crudo: los margenes transparentes de capa2 dejan
    ver capa1 debajo. Fondo: GRP_SetColor(0) + GRP_FillBox negro."""
    img1 = Image.open(os.path.join(res_root, "resultimage", "resultimage_%d.png" % m["vv"])).convert("RGBA")
    img2 = Image.open(os.path.join(res_root, "resultimage", "resultimage_%d.png" % m["id2"])).convert("RGBA")
    out = Image.new("RGBA", (m["w"] * TILE, m["h"] * TILE), (0, 0, 0, 255))
    skipped1 = skipped2 = drawn2 = 0
    for x in range(m["w"]):
        for y in range(m["h"]):
            v1 = m["c1"][x][y]
            cell = atlas_cell(img1, v1)
            if cell is None:
                skipped1 += 1
            else:
                out.alpha_composite(img1.crop((cell[0], cell[1], cell[0] + TILE, cell[1] + TILE)), (x * TILE, y * TILE))
            v2 = m["c2"][x][y]
            # el motor dibuja capa2 salvo valor 0xFFFF; con bytes solo llega 255,
            # cuyo tile (5,25) cae fuera de todo atlas -> GL lo recorta a nada.
            cell2 = atlas_cell(img2, v2)
            if cell2 is None:
                skipped2 += 1
            else:
                out.alpha_composite(img2.crop((cell2[0], cell2[1], cell2[0] + TILE, cell2[1] + TILE)), (x * TILE, y * TILE))
                drawn2 += 1
    return out, skipped1, skipped2, drawn2


def compose_objects(base, m, res_root, ti):
    """Objetos capa3 sobre el suelo (drawMap @0x33b3c + drawMapObject @0x56094).

    Solo se dibuja el camino por defecto de drawMapObject (GRP_DrawImage de la
    imagen completa en x*18+xoff, y*18+yoff): los ids con casos especiales
    (5, 10, 53, 78, 79, 88...) usan drawObjectAnimation/alpha dependiente del
    tick y quedan pendientes. Los ids de atlas animado (21, 24, 25, 46, 47,
    48, 132, 133) se excluyen: drawMapObject dibuja UN solo frame via
    SUBIMGEX (w*idx), la imagen completa los pintaria repetidos a la derecha.
    drawMap solo atiende capa3 < 0x91 con imagen creada (fp >= 1).
    Compone directamente sobre `base` (una sola mezcla alpha, igual que el port C)."""
    cache = {}
    drawn = []
    for x in range(m["w"]):
        for y in range(m["h"]):
            v = m["c3"][x][y]
            if v == 0xFFFF or v >= 0x91 or v in (21, 24, 25, 46, 47, 48, 132, 133):
                continue
            fp = ti[v * 5]
            if fp >= 128:
                fp -= 256
            if fp < 1:
                continue
            if v not in cache:
                im = Image.open(os.path.join(res_root, "objImage", "objImage_%d.png" % v)).convert("RGBA")
                cache[v] = im
            im = cache[v]
            off = obj_offset(ti, v, im.size[1])
            if off is None:
                continue
            base.alpha_composite(im, (x * TILE + off[0], y * TILE + off[1]))
            drawn.append((v, x, y))
    return drawn


def walkability(m, ts_counts):
    """flags: 0 libre; 1 = capa >= n (loadTile); 2 = footprint capa3 (requiere tileInfo)."""
    n1 = ts_counts[m["vv"]][0]
    n2 = ts_counts[m["id2"]][0]
    walk = [[(m["c1"][x][y] < n1) and (m["c2"][x][y] < n2) for y in range(m["h"])] for x in range(m["w"])]
    return walk, n1, n2


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    map_id = int(sys.argv[1])
    outdir = sys.argv[2] if len(sys.argv) > 2 else "docs/evidencia"
    res_root = os.path.normpath(ROOT)
    os.makedirs(outdir, exist_ok=True)

    m = parse_map(os.path.join(res_root, "mapData", "mapData_%d.dat" % map_id))
    ts = load_tileset_counts(res_root)
    floor, sk1, sk2, dr2 = compose_floor(m, res_root)
    walk, n1, n2 = walkability(m, ts)
    ti = load_tileinfo()
    full = floor.copy()
    drawn = compose_objects(full, m, res_root, ti)

    fp = os.path.join(outdir, "map_%d_floor.png" % map_id)
    floor.save(fp)
    wk = Image.new("RGBA", floor.size, (0, 0, 0, 255))
    dw = ImageDraw.Draw(wk)
    for x in range(m["w"]):
        for y in range(m["h"]):
            c = (40, 160, 60, 255) if walk[x][y] else (150, 30, 30, 255)
            dw.rectangle([x * TILE, y * TILE, x * TILE + TILE - 1, y * TILE + TILE - 1], fill=c)
    wp = os.path.join(outdir, "map_%d_walk.png" % map_id)
    wk.save(wp)
    fp2 = os.path.join(outdir, "map_%d_full.png" % map_id)
    full.save(fp2)

    free = sum(1 for row in walk for v in row if v)
    c3 = Counter(v for row in m["c3"] for v in row if v != 0xFFFF)
    lines = []
    lines.append("mapData_%d.dat: id=%d w=%d h=%d VV=%d id2=%d" % (map_id, m["id"], m["w"], m["h"], m["vv"], m["id2"]))
    lines.append("suelo: %dx%d px (%d x %d tiles de 18)  -> %s" % (floor.size[0], floor.size[1], m["w"], m["h"], fp))
    lines.append("capa1 desde resultimage_%d (n1=%d), capa2 desde resultimage_%d (n2=%d); tiles overlay=%d" % (
        m["vv"], n1, m["id2"], n2, dr2))
    lines.append("fuera de atlas: capa1=%d capa2=%d (el motor los recorta igual)" % (sk1, sk2))
    lines.append("transitables: %d/%d (%.1f%%)" % (free, m["w"] * m["h"], 100.0 * free / (m["w"] * m["h"])))
    lines.append("capa3 no vacios: %d; top: %s" % (sum(c3.values()), c3.most_common(10)))
    lines.append("objetos capa3 dibujados: %d (ids %s)" % (
        len(drawn), sorted(set(v for v, _, _ in drawn))))
    lines.append("bytes: consumidos=%d total=%d eventos=%d (pendiente loadEvent)" % (
        m["consumed"], m["total"], m["total"] - m["consumed"]))
    lines.append("transitabilidad ('.'=libre '#'=bloqueado '*'=capa3 no vacio):")
    for x in range(m["w"]):
        row = ""
        for y in range(m["h"]):
            ch = "." if walk[x][y] else "#"
            if m["c3"][x][y] != 0xFFFF:
                ch = "*"
            row += ch
        lines.append("%2d %s" % (x, row))
    tp = os.path.join(outdir, "map_%d.txt" % map_id)
    open(tp, "w").write("\n".join(lines) + "\n")
    print("\n".join(lines[:8]))
    print("PNG:", fp)
    print("PNG:", fp2)
    print("TXT:", tp)


if __name__ == "__main__":
    main()
