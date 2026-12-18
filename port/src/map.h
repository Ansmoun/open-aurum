/* map.h — subsistema de mapa: parseo de mapData_N.dat y composicion del suelo.
 *
 * Contrato: docs/contract_map.md (addrs Ghidra; ELF = Ghidra - 0x10000).
 *   loadMap @0x35b6c, loadTile @0x33358, createFullMap @0x49aa4,
 *   drawMap @0x33b3c, resetMapBoard @0x3366c,
 *   readDataByte @0x59a2c / readDataShort @0x59a50 (LE).
 */
#ifndef MAP_H
#define MAP_H

#include "raster.h"

typedef struct {
    int id, w, h, vv, id2;
    uint8_t *capa1;        /* w*h; tile(x,y) = [x*h + y] */
    uint8_t *capa2;        /* w*h; 255 = sin overlay */
    uint16_t *capa3;       /* w*h LE; 0xFFFF = vacio */
    uint8_t *flags;        /* w*h; 0 = transitable, 1 = loadTile, 2 = footprint (pendiente) */
    int n_objlist;         /* lista compartida 0xB4/0xB5 (map +0x5238/+0x523A) */
    uint16_t objlist[256][4]; /* [x, y, 0, tipo(1=objeto, 2=portal)] */
    long consumed, total;
    uint8_t *events;       /* cola de loadEvent (sin portar); events_len = total-consumed */
    int events_len;
} GameMap;

GameMap *map_load_file(const char *path, const char *res_root);
void map_free(GameMap *m);

/* createFullMap @0x49aa4: compone el suelo (w*18 x h*18) desde
 * res/resultimage/resultimage_{VV,id2}.png (atlas de 10 columnas de 18).
 * Copia directa del tile (reemplazo, sin mezcla alpha), como la referencia
 * Python (PIL paste sin mask). Devuelve NULL si falta un atlas. */
Canvas *map_compose_floor(const GameMap *m, const char *res_root);

/* drawMap @0x33b3c (camino por defecto de drawMapObject @0x56094): objetos
 * capa3 <0x91 con tileInfo fp>=1, imagen completa res/objImage/objImage_%d.png
 * anclada a (x*18+xoff, y*18+yoff). Devuelve cuantos dibujo. */
int map_compose_objects(Canvas *base, const GameMap *m, const char *res_root);

/* Ids capa3 con rama animada en drawMapObject @0x56094 (obj_draw_object):
 * 21/24/25 (agua-fuentes), 46/47 (alfa pulsante), 48 (portal), 132/133
 * (bobbing + overlay). En el motor NO se dibujan como imagen completa:
 * drawMapObject emite SUBIMGEX de un solo frame (w*idx del atlas). */
int map_obj_id_animated(int v);

/* loadImageGameObject @0x55d4c: offset px de anclaje del objeto id
 * (tileInfo 5 B/id) para img de altura img_h. 0 = sin imagen (fp < 1). */
int map_obj_anchor(int oid, int img_h, int *ox, int *oy);

/* ---- u563: objetos de escena (contract_paperdoll §7, u149; asm
 * verificado insn a insn). newGameObject @0x45d46: obj[0] = id (1 word,
 * nada más). freeImageGameObject @0x45e14..0x45e26: if (obj[1] != 0)
 * destroy_texture(obj[1]) (GL_DestroyTexture 0x6cc84) y obj[1] = 0.
 * drawObjectEffect @0x466a0: STUB original — la funcion entera es
 * `bx lr` (no-op verificado en el binario; no hay nada que portear). */
void map_new_game_object(unsigned int *obj, unsigned int id);   /* 0x45d46 */
void map_free_image_game_object(unsigned int *obj,
                                void (*destroy_texture)(void *)); /* 0x45e14 */
void map_draw_object_effect(void);                              /* 0x466a0 */

#endif
