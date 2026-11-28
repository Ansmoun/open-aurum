/* map.c — parseo de mapData_N.dat, flags de colision y composicion del suelo.
 *
 * Referencias (Ghidra; ELF = Ghidra - 0x10000):
 *   loadMap @0x35b6c        orden de lectura del .dat (docs/contract_map.md 2)
 *   loadTile @0x33358       flags=1 si capa >= n(tileSet_%d.dat [n][x])
 *   createFullMap @0x49aa4  composicion del suelo (capa1 + overlay capa2)
 *   resetMapBoard @0x3366c  pixelW = w*18, pixelH = h*18
 *
 * Pendiente (documentado en contract_map.md 8): footprints de capa3
 * (requiere la tabla tileInfo), loadEvent.
 */
#include "map.h"
#include "atlas.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TILE 18
#define ATLAS_COLS 10

static uint8_t *read_all(const char *path, long *len)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *d = malloc((size_t)sz);
    if (!d || fread(d, 1, (size_t)sz, f) != (size_t)sz) { free(d); fclose(f); return NULL; }
    fclose(f);
    *len = sz;
    return d;
}

GameMap *map_load_file(const char *path)
{
    long len;
    uint8_t *d = read_all(path, &len);
    if (!d) return NULL;

    GameMap *m = calloc(1, sizeof(GameMap));
    long p = 0;
    m->id = d[p++];
    m->w = d[p++];
    m->h = d[p++];
    p += 3;                                   /* skip 3 (loadMap) */
    m->vv = d[p++];                           /* +0x515C */
    int wh = m->w * m->h;
    m->capa1 = malloc((size_t)wh);
    memcpy(m->capa1, d + p, (size_t)wh);
    p += wh;
    p += 3;
    m->id2 = d[p++];                          /* +0x515E */
    m->capa2 = malloc((size_t)wh);
    memcpy(m->capa2, d + p, (size_t)wh);
    p += wh;
    p += 3;
    m->capa3 = malloc(sizeof(uint16_t) * (size_t)wh);
    for (int i = 0; i < wh; i++)
        m->capa3[i] = (uint16_t)(d[p + i * 2] | (d[p + i * 2 + 1] << 8));
    p += wh * 2;
    p += 3;

    /* flags (loadTile @0x33358): capa1 >= n(VV) o capa2 >= n(id2) -> 1 */
    m->flags = calloc(1, (size_t)wh);
    char ts1[256], ts2[256];
    snprintf(ts1, sizeof ts1, "tileSet/tileSet_%d.dat", m->vv);
    snprintf(ts2, sizeof ts2, "tileSet/tileSet_%d.dat", m->id2);
    long l1, l2;
    uint8_t *t1 = read_all(ts1, &l1);
    uint8_t *t2 = read_all(ts2, &l2);
    int n1 = (t1 && l1 >= 1) ? t1[0] : 256;
    int n2 = (t2 && l2 >= 1) ? t2[0] : 256;
    free(t1);
    free(t2);
    for (int i = 0; i < wh; i++)
        if (m->capa1[i] >= n1 || m->capa2[i] >= n2)
            m->flags[i] = 1;

    /* capa3: lista compartida de objetos (0xB4, tipo 1) y portales (0xB5, tipo 2) */
    for (int i = 0; i < wh && m->n_objlist < 256; i++) {
        uint16_t v = m->capa3[i];
        if (v == 0xB4 || v == 0xB5) {
            uint16_t *e = m->objlist[m->n_objlist++];
            e[0] = (uint16_t)(i / m->h);
            e[1] = (uint16_t)(i % m->h);
            e[2] = 0;
            e[3] = (v == 0xB4) ? 1 : 2;
        }
    }

    m->consumed = p;
    m->total = len;
    m->events_len = (int)(len - p);
    m->events = malloc((size_t)m->events_len);
    memcpy(m->events, d + p, (size_t)m->events_len);
    free(d);
    return m;
}

void map_free(GameMap *m)
{
    if (!m) return;
    free(m->capa1);
    free(m->capa2);
    free(m->capa3);
    free(m->flags);
    free(m->events);
    free(m);
}

static void blit_tile(Canvas *dst, const uint8_t *atlas, int aw, int ah,
                      int v, int dx, int dy)
{
    int sx = (v % ATLAS_COLS) * TILE;
    int sy = (v / ATLAS_COLS) * TILE;
    if (v < 0 || (v / ATLAS_COLS) >= ah / TILE || (v % ATLAS_COLS) >= aw / TILE)
        return;   /* fuera del atlas: GL recorta a nada (createFullMap @0x49aa4) */
    for (int y = 0; y < TILE; y++) {
        int py = dy + y;
        if (py < 0 || py >= dst->h) continue;
        const uint8_t *s = atlas + ((size_t)(sy + y) * aw + sx) * 4;
        uint8_t *o = dst->px + ((size_t)py * dst->w + dx) * 4;
        memcpy(o, s, (size_t)TILE * 4);
    }
}

Canvas *map_compose_floor(const GameMap *m, const char *res_root)
{
    char p1[256], p2[256];
    snprintf(p1, sizeof p1, "%s/resultimage/resultimage_%d.png", res_root, m->vv);
    snprintf(p2, sizeof p2, "%s/resultimage/resultimage_%d.png", res_root, m->id2);
    int aw, ah, bw, bh;
    uint8_t *img1 = image_load_png(p1, &aw, &ah);
    uint8_t *img2 = image_load_png(p2, &bw, &bh);
    if (!img1 || !img2) {
        free(img1);
        free(img2);
        return NULL;
    }
    Canvas *out = canvas_new(m->w * TILE, m->h * TILE);
    for (int x = 0; x < m->w; x++) {
        for (int y = 0; y < m->h; y++) {
            int i = x * m->h + y;
            int dx = x * TILE, dy = y * TILE;
            blit_tile(out, img1, aw, ah, m->capa1[i], dx, dy);
            if (m->capa2[i] != 255)   /* != 0xFFFF en el motor; 255 cae fuera del atlas */
                blit_tile(out, img2, bw, bh, m->capa2[i], dx, dy);
        }
    }
    free(img1);
    free(img2);
    return out;
}
