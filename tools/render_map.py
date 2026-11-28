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
import sys
from collections import Counter

from PIL import Image, ImageDraw

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "extracted", "assets", "res")
TILE = 18
ATLAS_COLS = 10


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
    """createFullMap @0x49aa4: capa1 desde resultimage_VV, capa2 encima desde resultimage_id2."""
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
                out.paste(img1.crop((cell[0], cell[1], cell[0] + TILE, cell[1] + TILE)), (x * TILE, y * TILE))
            v2 = m["c2"][x][y]
            # el motor dibuja capa2 salvo valor 0xFFFF; con bytes solo llega 255,
            # cuyo tile (5,25) cae fuera de todo atlas -> GL lo recorta a nada.
            cell2 = atlas_cell(img2, v2)
            if cell2 is None:
                skipped2 += 1
            else:
                out.paste(img2.crop((cell2[0], cell2[1], cell2[0] + TILE, cell2[1] + TILE)), (x * TILE, y * TILE))
                drawn2 += 1
    return out, skipped1, skipped2, drawn2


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
    print("TXT:", tp)


if __name__ == "__main__":
    main()
