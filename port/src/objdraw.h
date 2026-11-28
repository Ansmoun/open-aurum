/* drawMapObject @ELF 0x46094 + auxiliares (@0x45f10 sombra, @0x45f58
 * animacion, @0x45fa8 humo) — casos especiales de objetos de capa3.
 *
 * El port emite OPS de render (traza) en vez de rasterizar: la validacion
 * golden compara la secuencia completa de llamadas GRP (orden, offsets,
 * alphas, contadores) contra una referencia Python independiente
 * (tests/objdraw_test.py). El camino por defecto (GRP_DrawImage completo)
 * ya esta rasterizado en map.c (map_compose_objects).
 *
 * Globals del motor (resueltos por slot GOT con pc SIN alinear, ver
 * hallazgos 20.7; las direcciones de la primera resolucion eran erroneas):
 *   counter_a = aux_a = 0x1ea100; counter_b = aux_b = 0x10fdb0 (+1 al
 *   final de CADA drawMapObject completado, y tambien entra en la suma de
 *   animacion); shadow_type byte @0x106730; gate byte @0x106980 (id 0x30);
 *   tabla de offsets (bobbing 0x84/85) @0x7d900 = {0,1,2,1,0,-1};
 *   handles de overlays: tabla playing *(0x11c670) indices +0xD4=53,
 *   +0xD8=54, +0xDC=55, +0xE0=56, +0xEC=59, humo +0xD0=52; a18 = tabla
 *   efectos *(0x11c62c) indice 6 (ver docs/contract_map.md 6.6).
 */
#ifndef OBJDRAW_H
#define OBJDRAW_H

typedef void (*obj_emit_fn)(const char *line);

typedef struct ObjEnv {
    int counter_a;
    int counter_b;
    int aux_a;
    int aux_b;
    int shadow_type;      /* byte @0x106730 */
    int gate_30;          /* byte @0x106980 */
    int anim_tab_85[6];   /* @0x7d900 = {0,1,2,1,0,-1}: offset y (idx (ca%12)/2) */
    int img_d4, img_d8, img_dc, img_e0, img_ec; /* tabla *(0x11c670) idx 53/54/55/56/59 */
    int img_a18;          /* tabla efectos *(0x11c62c) idx 6 (ids 0x84/0x85) */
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
