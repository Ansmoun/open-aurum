#ifndef EFFECTOBJ_H
#define EFFECTOBJ_H

/* Dispatcher de dibujo de EFFECT OBJECTS (carril M5, B-M5.5).
 * Port 1:1 de fcn.0006776c (ELF 0x6776c..0x678e2, Thumb), trazado
 * insn-a-insn en docs/fase0_efectos_particulas.md §36.84 con dump
 * /tmp/bf2/effobj_draw.asm. Opera sobre los records 0x2c del pool de
 * efectos (mismo layout que EffectImgPool.recs, §36.83).
 *
 * Tablas del original (slots GOT, ancla ELF 0x79eb4, literales del
 * pool 0x678e4..0x67900 verificados byte a byte):
 *   total   *(0x79d88) -> m_anEffectTotalFrameData  (u32 por tipo)
 *   anim    *(0x79da4) -> m_anEffectAnimationData   (u32, 0x50 B/tipo;
 *                        entry = tipo*0x50 + dir*0x14 + frame%total,
 *                        el lsls #2 @0x677d0 convierte a bytes)
 *   action  *(0x79da8) -> m_anEffectActionSetData   (records 0x14 B:
 *                        +0 id ImageSet, +4 flipType, +8 alpha,
 *                        +0xc scale, +0x10 selector)
 *   iset    *(0x79dac) -> m_anEffectImageSetData    (records 0xc B:
 *                        +0 id imagen, +4 offX, +8 offY; base
 *                        is_id*0xc + tipo*0x120)
 *   img     *(0x79a3c) -> m_cEffectImage (handles, 398)
 *   camx/camy *(0x79468)/(0x7946c) -> g_nCameraX/g_nCameraY
 * GRP usados: SetAlpha 0x69230, SetScale 0x69240, SetFlipType 0x692a0,
 * DrawImageEX 0x69736 (r3=0, sp[0]=flip, sp[4]=flag). Draws especiales
 * por tipo (0x62/0x8a/0xb9/0xba/0xc5/0xca -> 0x67158/0x67190/0x673dc/
 * 0x67568/0x67628/0x676bc) llegan como hooks: su port 1:1 es unidad
 * aparte (§1.5-§1.11 de contract_combate.md ya los traza).
 *
 * CORRECCIÓN a §19.1 (docs/contract_combate.md): el re-llamado de
 * dirección se dispara cuando el byte obj[5] es IMPAR (test de bit0
 * con lsls r1,r3,#0x1f; bpl @0x67786-8a, bytes crudos 07 d9), no
 * cuando es < 0 como decía el doc.
 *
 * Desviaciones documentadas: (1) total==0 no divide (el binario
 * moriría por div-by-zero; sin callers con total 0 — misma postura
 * que drawParticleObject B-M5.3 con mod==0); (2) frame<0 produce
 * índice de anim negativo tal cual (el binario lee fuera de tabla;
 * el port replica la aritmética sin guarda). */

#include <stdint.h>

#define EFFECTOBJ_REC_SIZE 0x2c   /* mismo record que el pool de efectos */

typedef struct EffectObjDraw EffectObjDraw;

/* Record de effect object (ver §36.83/§19.1): +0 tipo u32, +4 capa u8,
 * +5 mini-dir s8, +0xc x base, +0x10 y base, +0x14/+0x18 scr x/y
 * (escritos aquí), +0x24 frame s32, +0x28 a6. */
struct EffectObjDraw {
    const uint32_t *total_table;    /* *(0x79d88) */
    const uint32_t *anim_table;     /* *(0x79da4) */
    const uint32_t *action_table;   /* *(0x79da8) */
    const uint32_t *iset_table;     /* *(0x79dac) */
    const uint32_t *image_table;    /* *(0x79a3c) handles */
    const int32_t  *camera_x;       /* *(0x79468) */
    const int32_t  *camera_y;       /* *(0x7946c) */

    /* getMiniDirectionOld @0x60d20. Hook. */
    int (*mini_dir)(int dir);
    /* GRP hooks (0x69230/0x69240/0x692a0). */
    void (*set_alpha)(int a);
    void (*set_scale)(int s);
    void (*set_flip_type)(int f);
    /* GRP_DrawImageEX @0x69736: (img, x, y, p3=0, flip, flag). Hook. */
    void (*draw_image_ex)(int img, int x, int y, int p3, int flip,
                          int flag);
    /* Draws especiales portados 1:1 (B-M5.8): drawLaserEffect 0x673dc
     * (t=0xb9, (img, frame)) y drawBossSkillLaser 0x67568 (t=0xba,
     * (obj, img) — el dispatcher pasa r1 vivo con el handle). */

    /* drawLaser 0x67260 (B-M5.7): decideRunByRandomRate @0x6bb80
     * (consume rand_less(10000)), GRP_SetColor @0x69228,
     * GRP_DrawLine @0x69368 y GRP_DrawSubImageEX @0x69668
     * (x, y, w, h, img, sp4, sp8, spC, sp10, sp14). */
    int (*decide_rate)(int n);
    void (*set_color)(uint32_t c);
    void (*draw_line)(int x1, int y1, int x2, int y2);
    void (*draw_sub_image_ex)(int x, int y, int w, int h, int img,
                              int s4, int s8, int sc, int s10, int s14);

    /* Slots de laser dinámicos, doble deref (B-M5.8): *(0x79200) ->
     * ptr al valor Y (V) y *(0x791f8) -> ptr al valor X (W) que
     * drawLaserEffect usa como coordenada viva. */
    const int32_t *const *laser_y_slot;    /* *(0x79200) */
    const int32_t *const *laser_x_slot;    /* *(0x791f8) */

    /* Beams portados 1:1 (B-M5.6): 0x79210/0x79214 (dims de pantalla
     * para RedRush), *(0x79490) (tabla s8 de pares por obj[5] para
     * YellowFocus), GRP_DrawImage 0x6964a y GRP_DrawSubImage 0x69618. */
    const int32_t *screen_w;                /* *(0x79210) */
    const int32_t *screen_h;                /* *(0x79214) */
    const int8_t  *focus_type_table;        /* *(0x79490) */
    void (*draw_image)(int img, int x, int y, int p3, int a);
    void (*draw_sub_image)(int x, int y, int w, int p3, int img,
                           int s4, int s8, int sc, int s10);
};

/* fcn.0006776c (ELF 0x6776c): dibuja un effect object activo. */
void effectobj_draw(const EffectObjDraw *d, void *obj);

/* Draws especiales portados 1:1 (B-M5.6, llamados por el dispatcher): */
void effectobj_draw_red_rush_beam(const EffectObjDraw *d, int img,
                                  int dir);                   /* 0x67158 */
void effectobj_draw_yellow_focus_beam(const EffectObjDraw *d,
                                      void *obj, int img);    /* 0x67190 */
void effectobj_draw_boss_canon_beam(const EffectObjDraw *d,
                                    void *obj, int img);      /* 0x67628 */
void effectobj_draw_boss_marduk_beam(const EffectObjDraw *d,
                                     void *obj, int img);     /* 0x676bc */

/* Wrappers de capa (B-M5.9): drawFrontAllEffect @0x68e64 (0x74 B) y
 * drawBackAllEffect @0x68ed8 (0x78 B; el "0x2c8 B" de §1 era Ghidra
 * fundiendo el cuerpo con los helpers 0x68f50+, corregido en §6.1).
 * Recorren el pool de efectos (list *(0x79d90) / count *(0x79d94)) y el
 * de partículas (*(0x79dbc) / *(0x79dc0)) — literales resueltos con
 * ancla pc-rel: FR 0x68ec8/0x68ecc/0x68ed4/0x68ed0, BK
 * 0x68f40/0x68f44/0x68f4c/0x68f48. Gates 1:1: efectos byte rec[4]
 * (front: !=0; back: ==0) + s32 rec[0x24] >= 0; partículas byte
 * rec[8] (front: !=0; back: ==0). Quirks de flujo reproducidos: NULL
 * en la lista de efectos CORTA el loop 1 (beq 0x68eb6/0x68f2e ->
 * adds r5,r0,#0 con r0=0 y caída al header del loop 2); NULL en la
 * lista de partículas TERMINA la función entera (beq 0x68ec4/0x68f3c
 * -> pop). drawBackAllEffect llama PRIMERO a drawBackScreenEffect
 * 0x679ac (bl @0x68edc). El port toma los pools como arrays de
 * punteros + punteros a contador (equivalente de los slots GOT) y
 * los draws de partícula/pantalla como hooks (particle_draw_object
 * 0x68d74, B-M5.3; screenfx_draw_back 0x679ac, u83). */
typedef void (*EffectObjParticleDrawFn)(void *pool, uint8_t *rec);
typedef void (*EffectObjScreenDrawFn)(void *m);

/* drawFrontAllEffect @0x68e64: capa DELANTE. */
void effectobj_draw_front_all(const EffectObjDraw *d,
                              void *const *fx_list, const int32_t *fx_count,
                              void *const *pt_list, const int32_t *pt_count,
                              void *particle_pool,
                              EffectObjParticleDrawFn particle_draw);

/* drawBackAllEffect @0x68ed8: fundido de pantalla + capa DETRAS. */
void effectobj_draw_back_all(const EffectObjDraw *d,
                             void *const *fx_list, const int32_t *fx_count,
                             void *const *pt_list, const int32_t *pt_count,
                             void *particle_pool,
                             EffectObjParticleDrawFn particle_draw,
                             void *screenfx, EffectObjScreenDrawFn screen_draw);

/* drawLaser 0x67260 (B-M5.7): rayo Bresenham de (x1,y1) a (x2,y2) con
 * img; color_seg -> SetColor inicial, color_line -> SetColor previo a
 * DrawLine. Ambos ejes iterados con __divsi3; decideRunByRandomRate(100)
 * elige grosor (EX siempre para rate=100; SubImage queda para otros
 * rates). */
void effectobj_draw_laser(const EffectObjDraw *d, int img, int x1, int y1,
                          int x2, int y2, int color_line, int color_seg);

/* drawLaserEffect 0x673dc (B-M5.8, t=0xb9): ráfaga de drawLaser según
 * frame (case_uqi 0x6e990, tabla @0x673fc): 0 -> 2 rayos, 1 -> 4,
 * 2 y 3 -> 5 (comparten handler, bytes 0x40/0x40), >3 (default/bhi
 * 0x674e6) -> los mismos 5 con color_seg 0xffffff. V = **(0x79200),
 * W = **(0x791f8). */
void effectobj_draw_laser_effect(const EffectObjDraw *d, int img,
                                 int frame);

/* drawBossSkillLaser 0x67568 (B-M5.8, t=0xba): 2 drawLaser con
 * A = **(0x79468) / B = **(0x7946c) (cámaras) y campos obj
 * +0xc/+0x10/+0x1c/+0x20; si obj[0x1c] > obj[0xc] los extremos van
 * sobre el par x (±0xa) con y2 −0x7d, si no sobre el par y. */
void effectobj_draw_boss_skill_laser(const EffectObjDraw *d, void *obj,
                                     int img);

#endif /* EFFECTOBJ_H */
