/* map.c — parseo de mapData_N.dat, flags de colision y composicion del suelo.
 *
 * Referencias (Ghidra; ELF = Ghidra - 0x10000):
 *   loadMap @0x35b6c        orden de lectura del .dat (docs/contract_map.md 2)
 *   loadTile @0x33358       flags=1 si capa >= n(tileSet_%d.dat [n][x])
 *   createFullMap @0x49aa4  composicion del suelo (capa1 + overlay capa2)
 *   resetMapBoard @0x3366c  pixelW = w*18, pixelH = h*18
 *   drawMap @0x33b3c        objetos capa3 <0x91 por filas (z-order por Y)
 *   loadImageGameObject @0x55d4c  offsets px del objeto (tabla tileInfo)
 *
 * Pendiente (documentado en contract_map.md 8): casos especiales de
 * drawMapObject (animados/tick), footprints flags=2, loadEvent.
 */
#include "map.h"
#include "atlas.h"
#include "tables.h"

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

GameMap *map_load_file(const char *path, const char *res_root)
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

    /* flags: DOS escritores en el binario.
     *
     * 1) loadMap @0x35b6c (loop de capa3, readDataShort): valor capa3 v
     *    < 0x91 con tileinfo[v*5+4] == 0 -> flags = 2 en un rango de
     *    'fp' columnas (tileinfo[v*5+0] con signo) centrado segun
     *    uVar8 = (fp>>1) - 1 si fp >= 0, (fp>>1) si fp < 0:
     *    columnas x - uVar8 .. x + fp - uVar8 - 1 (escribe board[x*0x33+y+0xd]).
     * 2) loadTile @0x33358: capa1 >= n(tileSet_VV[0]) o
     *    (s16)(s8)capa2 >= n(tileSet_id2[0]) -> flags = 1. capa2 vacia
     *    (0xff) se almacena como -1 firmado en el board -> nunca bloquea.
     * Ambos marcan bloqueado (checkPositionMove solo mira == 0). */
    m->flags = calloc(1, (size_t)wh);
    for (int x = 0; x < m->w; x++) {
        for (int y = 0; y < m->h; y++) {
            unsigned v = m->capa3[x * m->h + y];
            if (v >= 0x91)
                continue;
            int fp = (signed char)tileinfo_bytes[v * 5];
            if (tileinfo_bytes[v * 5 + 4] != 0 || fp <= 0)
                continue;
            int half = (fp >> 1) - 1;
            for (int cx = x - half; cx < x + fp - half; cx++) {
                if (cx < 0 || cx >= m->w)
                    continue;
                m->flags[cx * m->h + y] = 2;
            }
        }
    }
    char ts1[256], ts2[256];
    snprintf(ts1, sizeof ts1, "%s/tileSet/tileSet_%d.dat", res_root, m->vv);
    snprintf(ts2, sizeof ts2, "%s/tileSet/tileSet_%d.dat", res_root, m->id2);
    long l1, l2;
    uint8_t *t1 = read_all(ts1, &l1);
    uint8_t *t2 = read_all(ts2, &l2);
    int n1 = (t1 && l1 >= 1) ? t1[0] : 256;
    int n2 = (t2 && l2 >= 1) ? t2[0] : 256;
    free(t1);
    free(t2);
    for (int i = 0; i < wh; i++) {
        int v2 = (int8_t)m->capa2[i];
        if (m->capa1[i] >= n1 || v2 >= n2)
            m->flags[i] = 1;
    }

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
    /* createFullMap dibuja cada tile con GL_DrawSubImageFull = quad GL con
     * glBlendFunc (alpha blend), NO copia en crudo: capa2 con margenes
     * transparentes deja ver capa1 debajo. La fila del tile es contigua en
     * el atlas (stride TILE), pero entre filas media el stride del atlas. */
    for (int yy = 0; yy < TILE; yy++)
        canvas_blit(dst, atlas + ((size_t)(sy + yy) * aw + sx) * 4, TILE, 1,
                    dx, dy + yy);
}

/* loadImageGameObject @0x55d4c: offset px del objeto id (tileInfo 5 B/id). */
static int obj_offset(const uint8_t *ti, int oid, int img_h, int *ox, int *oy)
{
    int fp = (int8_t)ti[oid * 5];
    if (fp < 1) return 0;
    int adj;
    switch (fp) {
    case 1: adj = 0; break;
    case 2: case 3: case 4: adj = fp - 2; break;
    case 5: adj = fp - 4; break;
    case 6: adj = fp - 6; break;
    default: adj = 0; break;
    }
    if (adj < 0) adj = 0;
    *ox = (adj >> 1) * TILE + (int8_t)ti[oid * 5 + 2];
    *oy = (int8_t)ti[oid * 5 + 3] - img_h + TILE;
    return 1;
}

/* Anclaje publico (para los ids animados que el front-end dibuja en vivo). */
int map_obj_anchor(int oid, int img_h, int *ox, int *oy)
{
    return obj_offset(tileinfo_bytes, oid, img_h, ox, oy);
}

int map_obj_id_animated(int v)
{
    return v == 21 || v == 24 || v == 25 || v == 46 || v == 47 ||
           v == 48 || v == 132 || v == 133;
}

/* drawMap @0x33b3c (solo el camino por defecto de drawMapObject @0x56094:
 * GRP_DrawImage de la imagen completa; los ids animados se excluyen porque
 * el motor dibuja un solo frame del atlas por drawMapObject). Compone
 * directamente sobre `base` (una sola mezcla alpha, igual que la
 * referencia Python). Devuelve cuantos objetos dibujo. */
int map_compose_objects(Canvas *base, const GameMap *m, const char *res_root)
{
    uint8_t *cache[0x91] = {0};
    int cw[0x91] = {0}, chh[0x91] = {0}, have[0x91] = {0};
    int drawn = 0;
    for (int x = 0; x < m->w; x++) {
        for (int y = 0; y < m->h; y++) {
            int v = m->capa3[x * m->h + y];
            if (v == 0xFFFF || v >= 0x91 || map_obj_id_animated(v)) continue;
            int ox, oy;
            if (!have[v]) {
                char p[256];
                snprintf(p, sizeof p, "%s/objImage/objImage_%d.png", res_root, v);
                cache[v] = image_load_png(p, &cw[v], &chh[v]);
                have[v] = 1;
            }
            if (!cache[v]) continue;
            if (!obj_offset(tileinfo_bytes, v, chh[v], &ox, &oy)) continue;
            canvas_blit(base, cache[v], cw[v], chh[v], x * TILE + ox, y * TILE + oy);
            drawn++;
        }
    }
    for (int v = 0; v < 0x91; v++)
        free(cache[v]);
    return drawn;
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
    /* createFullMap @0x49aa4: GRP_SetColor(0) + GRP_FillBox negro y luego
     * tiles por alpha blend; sobre fondo negro opaco (el framebuffer se
     * muestra negro donde no hay tile). */
    for (size_t i = 0; i < (size_t)out->w * out->h; i++)
        out->px[i * 4 + 3] = 255;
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

/* ---- u563: objetos de escena (contract_paperdoll §7; asm verificado
 * insn a insn con capstone). */
void map_new_game_object(unsigned int *obj, unsigned int id)
{
    obj[0] = id;                       /* @0x45d46 str r1,[r0] */
}

void map_free_image_game_object(unsigned int *obj,
                                void (*destroy_texture)(void *))
{
    if (obj[1]) {                      /* @0x45e18 ldr/cmp/beq */
        destroy_texture((void *)(long)obj[1]);   /* bl 0x6cc84 @0x45e1e */
        obj[1] = 0;                    /* @0x45e22/24 */
    }
}

void map_draw_object_effect(void)
{
    /* stub original: 0x466a0 bx lr — no-op en el binario. */
}
