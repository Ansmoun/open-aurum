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
