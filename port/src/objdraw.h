/* drawMapObject @ELF 0x46094 + auxiliares (@0x45f10 sombra, @0x45f58
 * animacion, @0x45fa8 humo) — casos especiales de objetos de capa3.
 *
 * El port emite OPS de render (traza) en vez de rasterizar: la validacion
 * golden compara la secuencia completa de llamadas GRP (orden, offsets,
 * alphas, contadores) contra una referencia Python independiente
 * (tests/objdraw_test.py). El camino por defecto (GRP_DrawImage completo)
 * ya esta rasterizado en map.c (map_compose_objects).
 *
 * Globals del motor (resueltos por slot GOT):
 *   counter_a = 0x1066b0, counter_b = 0x10fb34 (+1 al final de CADA
 *   drawMapObject completado); par aux = 0x1ea100 / 0x10fdb0 (lo usan
 *   drawObjectAnimation y drawSmokeAnimation); shadow_type byte @0x10673c;
 *   gate byte @0x11bbec (id 0x30); tabla de offsets @0x11c7b4 (ids 0x84/85);
 *   handles de overlays: struct @0x106408 campos 0xd4/0xd8/0xdc/0xe0/0xec,
 *   @0x10fb20+0x18 y @0x11c670+0xd0 (identificacion de PNG pendiente,
 *   ver docs/contract_map.md 6.3).
 */
#ifndef OBJDRAW_H
#define OBJDRAW_H

typedef void (*obj_emit_fn)(const char *line);

typedef struct ObjEnv {
    int counter_a;
    int counter_b;
    int aux_a;
    int aux_b;
    int shadow_type;      /* byte @0x10673c */
    int gate_30;          /* byte @0x11bbec */
    int anim_tab_85[6];   /* @0x11c7b4: offset y por variante (idx (ca%12)/2) */
    int img_d4, img_d8, img_dc, img_e0, img_ec; /* struct @0x106408 */
    int img_a18;          /* *(0x10fb20 + 0x18): overlay ids 0x84/0x85 */
    int img_smoke;        /* *(0x11c670 + 0xd0) */
    int img_w, img_h;     /* MC_grpGetImageProperty 0/1 de la imagen del obj */
} ObjEnv;

/* drawMapObject @0x46094: emite ops y aplica el tick (counter_b+1) en las
 * salidas comunes (no en los returns tempranos). x/y = origen en pantalla
 * de la celda (winX + col*18, winY + fila*18); xoff/yoff del struct. */
void obj_draw_object(ObjEnv *env, int id, int img, int xoff, int yoff,
                     int x, int y, obj_emit_fn emit);

/* drawObjectAnimation @0x45f58 */
void obj_draw_animation(ObjEnv *env, int img, int x, int y, int w, int h,
                        int period, int p7, int p8, obj_emit_fn emit);

/* drawSmokeAnimation @0x45fa8 */
void obj_draw_smoke(ObjEnv *env, int x, int y, obj_emit_fn emit);

/* drawObjectShadow @0x45f10 */
void obj_draw_shadow(ObjEnv *env, int img, int x, int y, obj_emit_fn emit);

#endif
