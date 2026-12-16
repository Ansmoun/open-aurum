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
