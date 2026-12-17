/* hud.h — HUD del campo: drawHPMPGage @0x37de2 (Ghidra 0x47de2).
 *
 * gamePlayingImg es un array de 74 punteros (loadPlayingImgs @0x603d6 carga
 * res/img/playing/playing_%d.png por indice); drawHPMPGage usa el handle
 * gamePlayingImg + 0xfc = indice 0x3f = playing_63.png (datos en handle+8).
 * El fill son slices de 2x6 px desde el tile (0x15, 0xb) para HP (type 0) o
 * (0x15, 0x5) para MP (type 1); slice impar de 1px y cap final de 2px desde
 * (0x17, srcy). El marco del gauge de imagen lo pinta el caller (funcion
 * corrompida en el pdc). drawGage @0x39d50 (barra de progreso de los
 * popups de red) tiene port 1:1 propio: hud_draw_gage. */
#ifndef HUD_H
#define HUD_H

#include "raster.h"
#include "grp.h"
#include "uitext.h"

/* Carga playing_63/15/64/65.png (gauge, cara, retrato, fills de barras).
 * 0 si fallo el gauge. */
int hud_load(const char *res_root);
void hud_free(void);

/* drawGage @0x39d50 1:1: caja solida 0x233145 (FillBorderBox mode 1 con
 * fill=border) + 9 FillBox mode 0 del color 0x38bde7; len alimenta la
 * altura de la caja y la longitud de las filas (asm @0x39d54-0x39e12). */
void hud_draw_gage(Canvas *vp, int x, int y, int w, int len);

/* drawHPMPGage(x, y, value, max, type): pinta el fill exactamente como el
 * asm (segments 2px + impar 1px + cap 2px, alto 6). El caller original esta
 * corrompido: type 0/1 se cablea como HP/MP en el rayapp (los tiles
 * sugieren HP/EXP). */
void hud_draw_hpmp_gage(Canvas *vp, int x, int y, int value, int max, int type);

/* drawWarStat @0x5bfd4 (HUD jugando del estado 12 de gamePlayingPaint):
 * caja del lider arriba-derecha (nombre, cara playing_15, Lv, barra compacta
 * de HP), retrato playing_64 a alpha 200, caja Lv, barras HP/MP/tercera
 * right-aligned desde playing_65 (slices con srcx = barW - w), parpadeo del
 * retrato si HP < 30% (triangulo de tick%12) y buffs 8x8 de playing_63.
 * El texto sale por UiTextList (raylib lo rasteriza tras UpdateTexture). */
void hud_draw_war_stat(Canvas *vp, const unsigned char *leader,
                       UiTextList *text, int tick);

/* drawTouchEffect @0x22e6c (ELF; dynsym #522, 88 B): efecto visual del
 * toque en pantalla, 1:1 con trazado capstone fresco (u-BM5.80). Gates:
 *   1) game status **(GOT 0x793d0) = 0x106758 == 4 -> return (beq
 *      @0x22e78; el contrato hud §14 lo citaba como nextFieldMap
 *      0x110efc — ERRATA, la ancla real es 0x793d0);
 *   2) contador de frames desde el press *(GOT 0x7932c -> struct touch
 *      0x1066d0) campo +0x14 (int, ver globals.md 0x1066d0 (+1) u229):
 *      subs #1 / cmp #3 / bhi @0x22e82-86 -> solo dibuja con contador
 *      en [1,4] (el contrato §14 lo citaba como load_type 0x106750 con
 *      gate 1..4 — ERRATA, mismo rango por casualidad);
 *   switch (contador-1) via trampolin __gnu_thumb1_case_uqi 0x6e990,
 *      tabla uqi @0x22e92 = 02 04 09 06 (r0 ya trae contador-1 del
 *      gate; el contrato §14 lo citaba como *(u8*)obj — ERRATA):
 *      0 -> img = draw[0x30] @0x22e96;
 *      1 -> img = draw[0x34] @0x22e9a;
 *      2 -> img = draw[0x38] @0x22ea4 (SIN SetAlpha; el contrato §14
 *           atribuia el alpha al caso 2 — ERRATA);
 *      3 -> GRP_SetAlpha(0x7d) bl 0x69230 @0x22e9e-a0 y img =
 *           draw[0x38] @0x22ea4;
 *   draw = *(GOT 0x792bc) (el contrato §14 citaba 0x792b8/0x10ee04 del
 *      quest book — ERRATA);
 *   y cerrando en 0x22ea6: GRP_DrawImageEX bl 0x69736 @0x22eb2 con
 *      (img, x = touch[0], y = touch[4] del ldm r5! {r1,r2}
 *      @0x22ea8, r3 = 4, [sp] = 7, [sp+4] = 1) — el contrato §14
 *      citaba "r3=1, [sp]=7, [sp+4]=4" — ERRATA (r3 y [sp+4]
 *      invertidos). Caller ÚNICO: paintGame2 0x22ec4 bl @0x22f5e. */
typedef struct HudTouchEnv {
    const int *game_status;    /* **(GOT 0x793d0) = 0x106758 */
    const unsigned char *touch;  /* *(GOT 0x7932c) = 0x1066d0: x [0], y [4],
                                  * contador de press [0x14] */
    const unsigned char *draw;   /* *(GOT 0x792bc): imgs [0x30]/[0x34]/[0x38] */
    void (*grp_set_alpha)(int a);
    /* GRP_DrawImageEX @0x69736: (img, x, y, p3, flip, flag). */
    void (*grp_draw_image_ex)(int img, int x, int y, int p3, int flip,
                              int flag);
} HudTouchEnv;

void hud_draw_touch_effect(const HudTouchEnv *env);

#endif

/* Prints de dano/critico (A3, u37): logicos sobre el pool .bss
 * 0x11009c (20 records de 0xc) / 0x110024 (10 records de 0xc).
 * Record: [0]=tipo (0xff libre), [2]=x s16, [4]=y s16, [6]=ttl u8,
 * [8]=valor u32. El dibujo (drawDamagePrint/drawCriticalPrint) queda
 * como hook de presentacion. */
#define HUD_DMGPRINT_SLOTS 20
#define HUD_CRITPRINT_SLOTS 10
#define HUD_PRINT_STRIDE 0xc

typedef struct HudPrintEnv {
    unsigned char *dmg_pool;   /* *(0x8996c) -> 0x11009c */
    unsigned char *crit_pool;  /* *(0x89970) -> 0x110024 */
} HudPrintEnv;

void hud_init_damage_print(const HudPrintEnv *env);
void hud_init_critical_print(const HudPrintEnv *env);
void hud_set_damage_print(const HudPrintEnv *env, int type, short x,
                          short y, unsigned int v);
void hud_set_critical_print(const HudPrintEnv *env, int type, short x,
                            short y, unsigned int v);
void hud_update_damage_print(const HudPrintEnv *env);
void hud_update_critical_print(const HudPrintEnv *env);

/* Cluster HUD de combate — u-BM5.81, port 1:1 de 4 draws de
 * gamePlayingPaint (contract_combate §5) con trazado capstone fresco:
 *   drawDamagePrint   @0x467c8 (0x398 B) — hud_draw_damage_print
 *   drawCriticalPrint @0x48c50 (0xd4 B) — hud_draw_critical_print
 *   drawGrenade       @0x4b5a8 (0x78 B) — hud_draw_grenade
 *   drawMissile       @0x4b620 (0xc4 B) — hud_draw_missile
 *
 * ERRATAS del contrato §5 corregidas con el trazado (detalle en
 * ESTADO-BRAVO §u-BM5.81):
 *   (1) §5.0/§5.1: el pool damagePrint sale de *(GOT 0x7996c), no de
 *       0x79eb0 (el anchor 0x79eb4 con offset 0xfffffab8 resuelve a
 *       0x7996c; hud.h ya lo modelaba asi). criticalPrint SI es
 *       *(0x79970) (anchor @0x48c5a + lit 0x30d16 = 0x79970).
 *   (2) §5.0: "GRP_SetAlphaTable 0x69240" — ERRATA: 0x69240 es
 *       GRP_SetScale (ASM-VERIFICACION.md y grp.c; los casos lo usan
 *       como escala, no como tabla de alpha).
 *   (3) §5.1 casos 12/13: la tabla uhi @0x46812 da 0x468e6/0x468ea ->
 *       SetColor(0xe8bb00)/SetColor(0x12c709) + draw comun; el
 *       contrato los mandaba al bloque 0x46880 (numero + recorte).
 *       Los casos con numero + recorte son el 14 y el 15.
 *   (4) §5.1 caso 9 (cruz): los 4 DrawSubImage son DIAGONALES
 *       (x-ox,y-ox / x-ox,y+ox / x+ox,y-ox / x+ox,y+ox) con srcx
 *       0/0xc/0x18/0x25 y w 0xc/0xc/0xd/0xa; el contrato los daba
 *       orthogonales y sin srcx.
 *   (5) §5.1 casos 2/4: argumentos IDENTICOS (el contrato decia "args
 *       sp distintos"); img = *(gamePlayingImg+0x10), draw (x, y,
 *       0x2f, 0x15, img, 0, 0, 0, 0) via 0x69618.
 *   (6) §5.1 caso 0: la mutacion rec[4] -= 6 es persistente (strh al
 *       pool) pero el draw usa la y ORIGINAL (r5 se calculo antes).
 *   (7) §5.2: el icono del critico es *(combatEffectImg) SIN indice
 *       (el contrato decia *(img + scale*2)); el -0x2d y el -6*scale
 *       van sobre la Y tras scroll (x2 del contrato es en realidad
 *       y'); el numero va en (x', y'-0x2d) y el icono en
 *       (x', y'-0x2d-6*scale).
 *   (8) §5.3: grenadeSlot = *(GOT 0x799ac) (globals.md 0x10feec), no
 *       0x79eac como decia §5.0.
 *   (9) §5.4: missileData = *(GOT 0x79a38), no 0x79a34 (ese slot es
 *       el toast timer de quest 0x110afe, globals.md 282); la base
 *       0x1106d0 queda como hipotesis (slot GLOB_DAT sin addend).
 *       directPoint = *(GOT 0x7935c) (globals.md 1751), no 0x79358
 *       (que es el gate u8 0x106739). Ambas ramas dibujan
 *       DrawSubImage(x, y-0x12, 0x10, 0x10, img, srcx, 0, 1, 1) con
 *       srcx 0x10 (celda[+2]==0) o 0 (resto); [sp+0x10] = 1 en ambas
 *       (el contrato decia 0 en la rama A).
 *
 * Los casos del damage print (tabla uhi @0x46812, 16 entradas):
 *   0  escala por rec[6] (8->5, 7->0xf, 6->0xa, 5->8, 4->5, resto 0)
 *      + rec[6]<=2: rec[4]-=6 y SetAlpha((rec[6]+1)*0x28); 3..4:
 *      SetAlpha(0xc8); draw (val, x, y, 4, 0, 0, 3, 0)
 *   1  SetColor(0xff0000) + comun;  5  SetColor(0xff00) + comun
 *   6  SetColor(0xff) + comun;     10  SetColor(0x499aff) + comun
 *   11  SetColor(0xf03845) + comun; 12  SetColor(0xe8bb00) + comun
 *   13  SetColor(0x12c709) + comun
 *   comun = drawImageNumber(val, x, y, 4, 4, 0, 3, 0) bl 0x6084c
 *   2/4   alpha 0x32*rec[6]+0x37 si rec[6]<=2; DrawSubImage(gameImg
 *         +0x10) 0x2f x 0x15;  3  skip;  7  DrawImage(gameImg+0x14)
 *   8     icono critico: idx 7->1, 6->2, 5->3, 4->4 (SetAlpha 0xc8),
 *         <=3 -> idx 5 con SetAlpha(0x32*rec[6]), resto idx 5 +
 *         SetAlpha(0xc8); DrawImageEX(*(combatImg+idx*4), x, y, 4,7,1)
 *   9     cruz diagonal (skip si rec[6]<=4 && rec[6]&1); ox = 2*(0xa-
 *         (s8)rec[6]); 4 DrawSubImage de *(combatImg+0x38)
 *   14    SetColor(0x499aff) + numero (val, x-0xf, y, 3, 4, 0, 3, 0)
 *         + recorte DrawSubImageEX 0x69668(x-0x1e, y, 0xb, 0xb, img,
 *         0x8b, 0, 3, 4, 0) con img = **(0x792d4)
 *   15    igual con SetColor(0xf03845) */
typedef struct HudCombatDrawEnv {
    const unsigned char *dmg_pool;     /* *(0x7996c) = 0x11009c, 20x0xc */
    const unsigned char *crit_pool;    /* *(0x79970) = 0x110024, 10x0xc */
    const unsigned char *grenades;     /* *(0x799ac) = 0x10feec, 2x0x24 */
    const unsigned char *missiles;     /* *(0x79a38), 10x0x14 */
    const unsigned char *field_map;    /* *(0x79420) = 0x116508; scroll
                                        * u16 +0x519e x, +0x51a0 y */
    const int *game_counter;           /* *(0x79250) = 0x1ea100 */
    /* Tablas de handles de imagen: en el ARM son slots de 4 B
     * (ldr [base, off]); aqui son arrays de punteros con stride
     * natural, indexadas por slot = off / 4. */
    const void *const *effect_imgs;    /* *(0x79a3c) = 0x1303c4 */
    const void *const *combat_imgs;    /* *(0x79968) = 0x11c62c */
    const void *const *playing_imgs;   /* *(0x792d4) = 0x11c670 */
    const unsigned char *direct_point; /* *(0x7935c) = 0x1119fc */

    void (*set_scale)(int s);          /* GRP_SetScale bl 0x69240 */
    void (*set_alpha)(int a);          /* GRP_SetAlpha bl 0x69230 */
    void (*set_color)(unsigned int c); /* GRP_SetColor bl 0x69228 */
    void (*set_shake)(int a, int b);   /* setShake bl 0x48124 */
    void (*create_particle)(int x, int y, int a2, int a3, int a4);
                                       /* createParticleObject bl 0x67b50 */
    void (*draw_image_number)(unsigned int v, int x, int y, int a3,
                              int s4, int s5, int s6, int s7);
                                       /* drawImageNumber bl 0x6084c */
    void (*draw_sub_image)(int x, int y, int a2, int a3,
                           const void *img, int s4, int s5, int s6,
                           int s7);    /* GRP_DrawSubImage bl 0x69618 */
    void (*draw_sub_image_ex)(int x, int y, int a2, int a3,
                              const void *img, int s4, int s5, int s6,
                              int s7, int s8);
                                       /* GRP_DrawSubImageEX bl 0x69668 */
    void (*draw_image)(const void *img, int x, int y, int a3, int s4);
                                       /* GRP_DrawImage bl 0x6964a */
    void (*draw_image_ex)(const void *img, int x, int y, int a3,
                          int s4, int s5);
                                       /* GRP_DrawImageEX bl 0x69736 */
} HudCombatDrawEnv;

void hud_draw_damage_print(const HudCombatDrawEnv *env);
void hud_draw_critical_print(const HudCombatDrawEnv *env);
void hud_draw_grenade(const HudCombatDrawEnv *env);
void hud_draw_missile(const HudCombatDrawEnv *env);
