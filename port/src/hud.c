#include "hud.h"
#include "atlas.h"
#include "gamedata.h"
#include "strtable.h"
#include "uitext.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *g_gage_img;
static int g_gage_w, g_gage_h;

/* imgs de drawWarStat @0x5bfd4 (gamePlayingImg indices: +0x3c/4=15 cara,
 * +0x100/4=64 retrato, +0xfc/4=63 gauge). */
static uint8_t *g_face_img;
static int g_face_w, g_face_h;
static uint8_t *g_portrait_img;
static int g_portrait_w, g_portrait_h;
static uint8_t *g_bar_img;
static int g_bar_w, g_bar_h;

int hud_load(const char *res_root)
{
    char path[512];
    snprintf(path, sizeof path, "%s/img/playing/playing_63.png", res_root);
    g_gage_img = image_load_png(path, &g_gage_w, &g_gage_h);
    if (!g_gage_img)
        fprintf(stderr, "hud: no se pudo cargar %s\n", path);
    snprintf(path, sizeof path, "%s/img/playing/playing_15.png", res_root);
    g_face_img = image_load_png(path, &g_face_w, &g_face_h);
    snprintf(path, sizeof path, "%s/img/playing/playing_64.png", res_root);
    g_portrait_img = image_load_png(path, &g_portrait_w, &g_portrait_h);
    snprintf(path, sizeof path, "%s/img/playing/playing_65.png", res_root);
    g_bar_img = image_load_png(path, &g_bar_w, &g_bar_h);
    return g_gage_img != NULL;
}

void hud_free(void)
{
    free(g_gage_img); g_gage_img = NULL;
    free(g_face_img); g_face_img = NULL;
    free(g_portrait_img); g_portrait_img = NULL;
    free(g_bar_img); g_bar_img = NULL;
}

/* GRP_DrawSubImage(dstX, dstY, w, h, playing_63, srcX, srcY) del asm:
 * slice generico (alto variable; el gauge usa h=6, los buffs 8). */
static void img_slice(Canvas *vp, int dx, int dy, int w, int h, int sx, int sy,
                      const uint8_t *img, int iw, int ih)
{
    if (!img) return;
    for (int j = 0; j < h; j++) {
        int yy = dy + j;
        if (yy < 0 || yy >= vp->h) continue;
        if (sy + j >= ih) continue;
        for (int i = 0; i < w; i++) {
            int xx = dx + i;
            if (xx < 0 || xx >= vp->w) continue;
            int ssx = sx + i, ssy = sy + j;
            if (ssx < 0 || ssx >= iw) continue;
            const uint8_t *s = img + ((size_t)ssy * iw + ssx) * 4;
            if (s[3] == 0) continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = s[0]; p[1] = s[1]; p[2] = s[2]; p[3] = 0xff;
        }
    }
}

/* slices del gauge desde playing_63 (alto 6). */
static void gage_slice(Canvas *vp, int dx, int dy, int w, int sx, int sy)
{
    img_slice(vp, dx, dy, w, 6, sx, sy, g_gage_img, g_gage_w, g_gage_h);
}

/* drawGage @0x39d50 insn-a-insn (0xca B; x=r0, y=r1, w=r2, len=r3):
 * 1. GRP_FillBorderBox(x, y, w, len, fill=0x233145, border=0x233145,
 *    align 0, mode 1) @0x39d6a — fill y borde del MISMO color (literal
 *    @0x39e1c): caja solida 0x233145.
 * 2. GRP_SetColor(0x38bde7) @0x39d6e (literal @0x39e20) y 9 GRP_FillBox
 *    mode 0 (align 0): (x+2,y+1,len,1) @0x39d84 · (x+2,y+2,len,1)
 *    @0x39d9e · (x+2,y+4,len,1) @0x39dae · (x+1,y+2,1,1) @0x39dc4 ·
 *    (x+2+len,y+2,1,1) @0x39ddc · SetColor @0x39de0 · (x+2,y+3,len,1)
 *    @0x39df2 · (x+1,y+3,1,1) @0x39e02 · (x+2+len,y+3,1,1) @0x39e12.
 *    El 4º arg (len) alimenta TAMBIEN la altura de la caja del paso 1
 *    ([sp+0x14] se reutiliza como ancho de las filas del fill).
 * Callers reales: drawNetProcessPopup @0x1d262 (w=0x50,
 * len=0x4c*prog/total via __divsi3 0x6e9b8) y drawProcessItem @0x39f2a
 * (w=0x73, len=0x6f*val/0x14). */
void hud_draw_gage(Canvas *vp, int x, int y, int w, int len)
{
    grp_fill_border_box(vp, x, y, w, len, 0x233145, 0x233145, 0, 1);
    grp_set_color(0x38bde7);
    grp_fill_box(vp, x + 2, y + 1, len, 1, 0, 0);
    grp_fill_box(vp, x + 2, y + 2, len, 1, 0, 0);
    grp_fill_box(vp, x + 2, y + 4, len, 1, 0, 0);
    grp_fill_box(vp, x + 1, y + 2, 1, 1, 0, 0);
    grp_fill_box(vp, x + 2 + len, y + 2, 1, 1, 0, 0);
    grp_set_color(0x38bde7);
    grp_fill_box(vp, x + 2, y + 3, len, 1, 0, 0);
    grp_fill_box(vp, x + 1, y + 3, 1, 1, 0, 0);
    grp_fill_box(vp, x + 2 + len, y + 3, 1, 1, 0, 0);
}

void hud_draw_hpmp_gage(Canvas *vp, int x, int y, int value, int max, int type)
{
    /* r0 = 0x43 (HP) / 0x4a (MP); fill = value * width / max (__aeabi_idiv). */
    int width = (type != 0) ? 0x4a : 0x43;
    if (max == 0) return;
    int fill = value * width / max;

    /* var_1ch = 0xb (HP) / 5 (MP): fila del tile de fill en playing_63. */
    int srcy = (type != 0) ? 5 : 0xb;

    if (fill > 2) {
        fill -= 2;
        int odd = fill & 1;
        int segs = fill >> 1;
        /* loop: slice 2x6 en x + i*2 desde (0x15, srcy); r7 = x + (segs-1)*2. */
        int r7 = x;
        for (int i = 0; i < segs; i++) {
            r7 = x + i * 2;
            gage_slice(vp, r7, y, 2, 0x15, srcy);
        }
        int cx = (segs > 0) ? r7 + 2 : x + 2;
        if (odd) {
            gage_slice(vp, cx, y, 1, 0x15, srcy);
            cx += 1;
        }
        /* cap final 2px desde (0x17, srcy). */
        gage_slice(vp, cx, y, 2, 0x17, srcy);
    } else if (fill > 0) {
        /* segs = odd = 0: solo el cap en r7+2 (r7 = x literal del asm). */
        gage_slice(vp, x + 2, y, 2, 0x17, srcy);
    }
}

/* ------------------------------------------------------------------ */
/* drawWarStat @0x5bfd4 (Ghidra 0x6bfd4) — HUD jugando del estado 12 de
 * gamePlayingPaint @0x65f80. Colores del literal pool del asm:
 *   caja lider: borde 0x71717f, fill 0x25252f (alpha 0x96)
 *   nombre: u[0x6c] ? 0xc083ff : 0xb3b3c4; cara tint 0xbbbbbb
 *   Lv: 0xff9c00; fill EXP compacta: 0xf32f06; parpadeo: 0xff3600
 *   buffs: slices 8x8 de playing_63 en (0x1e,0)/(0x1e,8), blink tick%6<3 */

static void fill_rect(Canvas *vp, int x, int y, int w, int h,
                      uint32_t c, int alpha)
{
    if (w <= 0 || h <= 0)
        return;
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            int xx = x + i, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            int ea = alpha;
            p[0] = (uint8_t)((p[0] * (255 - ea) + ((c >> 16) & 0xff) * ea) / 255);
            p[1] = (uint8_t)((p[1] * (255 - ea) + ((c >> 8) & 0xff) * ea) / 255);
            p[2] = (uint8_t)((p[2] * (255 - ea) + (c & 0xff) * ea) / 255);
            p[3] = 0xff;
        }
}

static void draw_box(Canvas *vp, int x, int y, int w, int h, uint32_t c)
{
    fill_rect(vp, x, y, w, 1, c, 255);
    fill_rect(vp, x, y + h - 1, w, 1, c, 255);
    fill_rect(vp, x, y, 1, h, c, 255);
    fill_rect(vp, x + w - 1, y, 1, h, c, 255);
}

/* GRP_DrawSubImage right-aligned: la barra visible son los w px DERECHOS de
 * la region (srcx = barW - w); slice de alto fijo. */
static void bar_slice(Canvas *vp, int dx, int dy, int w, int h,
                      const uint8_t *img, int iw, int ih, int bar_w, int srcy)
{
    if (!img || w <= 0)
        return;
    int sx = bar_w - w;
    if (sx < 0) { w += sx; sx = 0; }
    if (sx + w > iw)
        w = iw - sx;
    if (w <= 0)
        return;
    for (int j = 0; j < h; j++) {
        int yy = dy + j;
        if (yy < 0 || yy >= vp->h) continue;
        if (srcy + j >= ih) continue;
        for (int i = 0; i < w; i++) {
            int xx = dx + i;
            if (xx < 0 || xx >= vp->w) continue;
            const uint8_t *s = img + ((size_t)(srcy + j) * iw + sx + i) * 4;
            if (s[3] == 0) continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = s[0]; p[1] = s[1]; p[2] = s[2]; p[3] = 0xff;
        }
    }
}

static void blit_alpha(Canvas *vp, const uint8_t *img, int iw, int ih,
                       int x, int y, int alpha)
{
    if (!img)
        return;
    for (int j = 0; j < ih; j++)
        for (int i = 0; i < iw; i++) {
            int xx = x + i, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            const uint8_t *s = img + ((size_t)j * iw + i) * 4;
            if (s[3] == 0)
                continue;
            int ea = s[3] * alpha / 255;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = (uint8_t)((p[0] * (255 - ea) + s[0] * ea) / 255);
            p[1] = (uint8_t)((p[1] * (255 - ea) + s[1] * ea) / 255);
            p[2] = (uint8_t)((p[2] * (255 - ea) + s[2] * ea) / 255);
            p[3] = 0xff;
        }
}

void hud_draw_war_stat(Canvas *vp, const unsigned char *leader,
                       UiTextList *text, int tick)
{
    int sw = vp->w;

    /* rama del lider (status != 4, charIdx >= 0): caja arriba-derecha. */
    int status = *(const unsigned char *)(leader + 0x96);
    int char_idx = *(const short *)(leader + 2);
    int hp = *(const int *)(leader + 0x1c);
    int hpmax = *(const int *)(leader + 0x20);
    if (status != 4 && char_idx >= 0) {
        int bx = sw - 0x87, by = 0x34;
        draw_box(vp, bx, by, 0x87, 0x19, 0x71717f);
        fill_rect(vp, bx + 1, by + 1, 0x85, 0x17, 0x25252f, 0x96);
        const char *key = (const char *)(CHAR_NAME +
                                         (size_t)char_idx * 0x39 + 8);
        const char *name = strtable_get_key(key);
        if (!name) name = key;
        uint32_t name_col =
            (*(const unsigned char *)(leader + 0x6c) != 0) ? 0xc083ffu
                                                           : 0xb3b3c4u;
        if (text)
            uitext_push(text, name, sw - 0x44, 0x36, 1, name_col);
        blit_alpha(vp, g_face_img, g_face_w, g_face_h, sw - 0x83, 0x46, 255);
        char buf[32];
        snprintf(buf, sizeof buf, "Lv %d", (int)*(const short *)(leader + 0x90));
        if (text)
            uitext_push(text, buf, sw - 0x78, 0x40, 0, 0xff9c00);
        /* barra compacta de HP (fill = hp*0x59/hpmax, rojo 0xf32f06). */
        fill_rect(vp, sw - 0x5f, 0x45, 0x5a, 3, 0x000000, 255);
        int exp = (hpmax > 0) ? hp * 0x59 / hpmax : 0;
        fill_rect(vp, sw - 0x5e, 0x46, exp, 1, 0xf32f06, 255);
    }

    /* HUD principal (maptype != 1). */
    blit_alpha(vp, g_portrait_img, g_portrait_w, g_portrait_h, 2, 2, 200);
    fill_rect(vp, 2, 0x1e, 0x32, 0xe, 0x000000, 0x7d);
    char buf2[32];
    snprintf(buf2, sizeof buf2, "Lv %d", (int)*(const short *)(leader + 0x90));
    if (text)
        uitext_push(text, buf2, 0x1b, 0x1f, 1, 0xff9c00);

    int mp = *(const int *)(leader + 0x24);
    int mpmax = *(const int *)(leader + 0x28);
    int third = *(const int *)(leader + 0x88);
    int thirdmax = *(const int *)(leader + 0x8c);

    /* barras right-aligned desde playing_65: HP (0x1f,5,w=fill+2,6, srcx=
     * 0x83-fill, srcy=0), MP (0x1f,0xe,fill+2,5, srcx=0x7b-fill, srcy=6),
 * tercera (0x1f,0x16,fill+2,5, srcx=0x7b-fill, srcy=0xb). */
    if (hp > 0 && hpmax > 0)
        bar_slice(vp, 0x1f, 5, hp * 0x83 / hpmax + 2, 6, g_bar_img, g_bar_w,
                  g_bar_h, 0x83, 0);
    if (mp > 0 && mpmax > 0)
        bar_slice(vp, 0x1f, 0xe, mp * 0x7b / mpmax + 2, 5, g_bar_img, g_bar_w,
                  g_bar_h, 0x7b, 6);
    if (third > 0 && thirdmax > 0)
        bar_slice(vp, 0x1f, 0x16, third * 0x7b / thirdmax + 2, 5, g_bar_img,
                  g_bar_w, g_bar_h, 0x7b, 0xb);

    /* parpadeo del retrato si HP < 30% (alpha = triangulo de tick%12). */
    if (hpmax > 0 && hp * 100 / hpmax < 0x1e) {
        int ph = tick % 12;
        int alpha = (ph < 6) ? ph * 0x14 : ph * -0x14 + 0xf0;
        fill_rect(vp, 2, 2, g_portrait_w, g_portrait_h, 0xff3600, alpha);
    }

    /* buffs: slices 8x8 de playing_63 en (0x1e,0)/(0x1e,8) si u+0xc0/u+0xc4
     * > 0, con blink tick%6 < 3. */
    if (*(const int *)(leader + 0xc0) > 0 && tick % 6 < 3)
        img_slice(vp, 0x3e, 0x1f, 8, 8, 0x1e, 0, g_gage_img, g_gage_w, g_gage_h);
    if (*(const int *)(leader + 0xc4) > 0 && tick % 6 < 3)
        img_slice(vp, 0x52, 0x1f, 8, 8, 0x1e, 8, g_gage_img, g_gage_w, g_gage_h);
}

/* --- prints de dano/critico (A3, u37) ---
 * Globals .bss: pool de dano *(GOT 0x8996c) -> 0x11009c (20 records de
 * 0xc = 0xf0 B) y pool de criticos *(GOT 0x89970) -> 0x110024 (10 records
 * de 0xc = 0x78 B). Record: [0]=tipo (0xff libre), [2]=x s16, [4]=y s16,
 * [6]=ttl u8, [8]=valor u32.
 */

/* initCriticalPrint @0x56b68: [0] = 0xff en los 10 records (0x78 B). */
void hud_init_critical_print(const HudPrintEnv *env)
{
    if (!env->crit_pool)
        return;
    for (int i = 0; i < HUD_CRITPRINT_SLOTS; i++)
        env->crit_pool[(size_t)i * HUD_PRINT_STRIDE] = 0xff;
}

/* initDamagePrint @0x56b80: [0] = 0xff en los 20 records (0xf0 B) +
 * initCriticalPrint (bl 0x46b78). */
void hud_init_damage_print(const HudPrintEnv *env)
{
    if (!env->dmg_pool)
        return;
    for (int i = 0; i < HUD_DMGPRINT_SLOTS; i++)
        env->dmg_pool[(size_t)i * HUD_PRINT_STRIDE] = 0xff;
    hud_init_critical_print(env);
}

/* setDamagePrint @0x566c0: primer record con [0] > 0x7f; y = y - 0x28
 * (o y - 0x14 si tipo 2/4/7/9), ttl 8 (5 si tipo 9). */
void hud_set_damage_print(const HudPrintEnv *env, int type, short x,
                          short y, unsigned int v)
{
    if (!env->dmg_pool)
        return;
    for (int i = 0; i < HUD_DMGPRINT_SLOTS; i++) {
        unsigned char *rec = env->dmg_pool + (size_t)i * HUD_PRINT_STRIDE;
        if (rec[0] <= 0x7f)
            continue;
        rec[0] = (unsigned char)type;
        *(short *)(rec + 2) = x;
        short sy = (short)(y - 0x28);
        if (type == 2 || type == 4 || type == 7 || type == 9)
            sy = (short)(y - 0x14);
        *(short *)(rec + 4) = sy;
        rec[6] = (type == 9) ? 5 : 8;
        *(unsigned int *)(rec + 8) = v;
        return;
    }
}

/* setCriticalPrint @0x56ba0: primer record con [0] > 0x7f; ttl 10. */
void hud_set_critical_print(const HudPrintEnv *env, int type, short x,
                            short y, unsigned int v)
{
    if (!env->crit_pool)
        return;
    for (int i = 0; i < HUD_CRITPRINT_SLOTS; i++) {
        unsigned char *rec = env->crit_pool + (size_t)i * HUD_PRINT_STRIDE;
        if (rec[0] <= 0x7f)
            continue;
        rec[0] = (unsigned char)type;
        *(short *)(rec + 4) = y;
        *(short *)(rec + 2) = x;
        rec[6] = 10;
        *(unsigned int *)(rec + 8) = v;
        return;
    }
}

/* updateDamagePrint @0x56734: por record vivo, y -= 6 salvo tipo > 9 o
 * bit de la mascara 0x301 (tipos 0/8/9); ttl-- y si bajo de 0 (u8 con
 * high bit) libera y desplaza la cola (copia de 0xc sin los bytes de
 * padding 1/3/5/7), dejando el ultimo record libre (pool[0xe4] = 0xff).
 * Un record libre (s8 [0] < 0) corta el barrido. */
void hud_update_damage_print(const HudPrintEnv *env)
{
    if (!env->dmg_pool)
        return;
    for (int i = 0; i < HUD_DMGPRINT_SLOTS; i++) {
        unsigned char *rec = env->dmg_pool + (size_t)i * HUD_PRINT_STRIDE;
        if ((signed char)rec[0] < 0)
            return;
        int type = rec[0];
        if (type > 9 || !((1u << type) & 0x301))
            *(short *)(rec + 4) = (short)(*(short *)(rec + 4) - 6);
        unsigned char t = (unsigned char)(rec[6] - 1);
        rec[6] = t;
        if (t & 0x80) {
            rec[0] = 0xff;
            if (i == HUD_DMGPRINT_SLOTS - 1)
                return;
            for (int j = i; j < HUD_DMGPRINT_SLOTS - 1; j++) {
                unsigned char *d =
                    env->dmg_pool + (size_t)j * HUD_PRINT_STRIDE;
                const unsigned char *s = d + HUD_PRINT_STRIDE;
                d[0] = s[0];
                *(unsigned short *)(d + 2) =
                    *(const unsigned short *)(s + 2);
                *(unsigned short *)(d + 4) =
                    *(const unsigned short *)(s + 4);
                d[6] = s[6];
                *(unsigned int *)(d + 8) =
                    *(const unsigned int *)(s + 8);
            }
            env->dmg_pool[0xe4] = 0xff;
        }
    }
}

/* updateCriticalPrint @0x56bd4: igual sin el ajuste de y ni mascara;
 * la cola se desplaza hasta el record 8 y pool[0x6c] = 0xff. */
void hud_update_critical_print(const HudPrintEnv *env)
{
    if (!env->crit_pool)
        return;
    for (int i = 0; i < HUD_CRITPRINT_SLOTS; i++) {
        unsigned char *rec = env->crit_pool + (size_t)i * HUD_PRINT_STRIDE;
        if ((signed char)rec[0] < 0)
            return;
        unsigned char t = (unsigned char)(rec[6] - 1);
        rec[6] = t;
        if (t & 0x80) {
            rec[0] = 0xff;
            if (i == HUD_CRITPRINT_SLOTS - 1)
                return;
            for (int j = i; j < HUD_CRITPRINT_SLOTS - 1; j++) {
                unsigned char *d =
                    env->crit_pool + (size_t)j * HUD_PRINT_STRIDE;
                const unsigned char *s = d + HUD_PRINT_STRIDE;
                d[0] = s[0];
                *(unsigned short *)(d + 2) =
                    *(const unsigned short *)(s + 2);
                *(unsigned short *)(d + 4) =
                    *(const unsigned short *)(s + 4);
                d[6] = s[6];
                *(unsigned int *)(d + 8) =
                    *(const unsigned int *)(s + 8);
            }
            env->crit_pool[0x6c] = 0xff;
        }
    }
}

/* drawTouchEffect @0x22e6c (u-BM5.80): 1:1 con el trazado capstone fresco
 * (ver hud.h para las 5 erratas del contrato hud §14). */
void hud_draw_touch_effect(const HudTouchEnv *env)
{
    if (*env->game_status == 4)
        return;                              /* beq 0x22eb6 @0x22e78 */

    unsigned idx = (unsigned)*(const int *)(env->touch + 0x14) - 1u;
    if (idx > 3)
        return;                              /* bhi 0x22eb6 @0x22e86 */

    int img;
    switch ((int)idx) {                      /* uqi 0x6e990, tabla @0x22e92 */
    case 0:
        img = *(const int *)(env->draw + 0x30);   /* ldr [r4,#0x30] @0x22e96 */
        break;
    case 1:
        img = *(const int *)(env->draw + 0x34);   /* ldr [r4,#0x34] @0x22e9a */
        break;
    case 2:
        img = *(const int *)(env->draw + 0x38);   /* ldr [r4,#0x38] @0x22ea4 */
        break;
    default:
        env->grp_set_alpha(0x7d);            /* movs r0,#0x7d; bl @0x22e9e-a0 */
        img = *(const int *)(env->draw + 0x38);   /* ldr [r4,#0x38] @0x22ea4 */
        break;
    }

    env->grp_draw_image_ex(img,
                           *(const int *)env->touch,            /* ldm r5! r1 */
                           *((const int *)env->touch + 1),      /* ldm r5! r2 */
                           4, 7, 1);         /* r3=4 @0x22eb0, [sp]=7, [sp+4]=1 */
}

/* ===== Cluster HUD de combate (u-BM5.81) — draws de gamePlayingPaint
 * (contract_combate §5), 1:1 con trazado capstone fresco. ===== */

static int hcd_x(const HudCombatDrawEnv *env, const unsigned char *rec)
{
    return (short)(*(const unsigned short *)(rec + 2) -
                   *(const unsigned short *)(env->field_map + 0x519e));
}

static int hcd_y(const HudCombatDrawEnv *env, const unsigned char *rec)
{
    return (short)(*(const unsigned short *)(rec + 4) -
                   *(const unsigned short *)(env->field_map + 0x51a0));
}

/* drawDamagePrint @0x467c8: bucle de 20 records de 0xc sobre
 * *(0x7996c) (fin en +0xf0 @0x46b42-4c); skip si (s8)rec[0] < 0
 * (bpl/b @0x467e0-8) o tipo > 0xf (@0x46808-c); switch uhi 0x6e9a4
 * tabla @0x46812. */
void hud_draw_damage_print(const HudCombatDrawEnv *env)
{
    const unsigned char *rec = env->dmg_pool;
    const unsigned char *end = env->dmg_pool + 0xf0;

    if (!env->dmg_pool || !env->field_map)
        return;
    while (rec != end) {
        int tipo = (signed char)rec[0];
        int x = hcd_x(env, rec);
        int y = hcd_y(env, rec);
        int sub = (signed char)rec[6];
        unsigned int val = *(const unsigned int *)(rec + 8);

        if (tipo < 0 || tipo > 0xf)
            goto next;                   /* b 0x46b42 @0x467e8/0x4608c */
        switch (tipo) {
        case 0: {                        /* 0x468ee */
            int sc;

            if ((unsigned char)sub == 8)
                sc = 5;
            else if (sub == 7)
                sc = 0xf;
            else if (sub == 6)
                sc = 0xa;
            else if (sub == 5)
                sc = 8;
            else if (sub == 4)
                sc = 5;
            else
                sc = 0;
            env->set_scale(sc);          /* bl 0x69240 @0x46914 */
            if (sub <= 2) {
                unsigned short sy = *(const unsigned short *)(rec + 4);

                sy = (unsigned short)(sy - 6);
                *(unsigned short *)(rec + 4) = sy;   /* strh persistente */
                env->set_alpha((sub + 1) * 0x28);    /* @0x4692e-32 */
            } else if (sub <= 4) {
                env->set_alpha(0xc8);            /* @0x46938-a */
            }
            env->draw_image_number(val, x, y, 4, 0, 0, 3, 0);
            break;                           /* via 0x46956 -> 0x46858 */
        }
        case 1:
            env->set_color(0xff0000);        /* @0x46832-6 */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 2:
        case 4: {                            /* 0x46958 / 0x46994 */
            const void *img = env->playing_imgs[4];

            if (sub <= 2)
                env->set_alpha(sub * 0x32 + 0x37);   /* @0x46972-a */
            env->draw_sub_image(x, y, 0x2f, 0x15, img, 0, 0, 0, 0);
            break;                           /* via 0x46b3e */
        }
        case 3:
            break;                           /* skip @0x46b42 */
        case 5:
            env->set_color(0xff00);          /* @0x46838-a */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 6:
            env->set_color(0xff);            /* @0x4685e */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 7: {                            /* 0x469d2 */
            const void *img = env->playing_imgs[5];

            if (sub <= 2)
                env->set_alpha(sub * 0x32 + 0x37);
            env->draw_image(img, x, y, 0, 0);    /* bl 0x6964a @0x46a02 */
            break;
        }
        case 8: {                            /* 0x46a08 */
            int idx;
            const void *img;

            if (sub == 7) {
                idx = 1;
                env->set_alpha(0xc8);        /* via 0x46b5a -> 0x46a3e */
            } else if (sub == 6) {
                idx = 2;
                env->set_alpha(0xc8);
            } else if (sub == 5) {
                idx = 3;
                env->set_alpha(0xc8);
            } else if (sub == 4) {
                idx = 4;
                env->set_alpha(0xc8);
            } else if (sub > 3) {
                idx = 5;
                env->set_alpha(0xc8);        /* @0x46a3a-40 */
            } else {
                idx = 5;
                env->set_alpha(sub * 0x32);  /* @0x46a28-c */
            }
            img = env->combat_imgs[idx];
            env->draw_image_ex(img, x, y, 4, 7, 1);  /* @0x46a62 */
            break;
        }
        case 9: {                            /* 0x46a94 */
            int ox;
            const void *img;

            if (sub <= 4 && (rec[6] & 1))
                goto next;                   /* bmi 0x46b42 @0x46aa0 */
            ox = (0xa - sub) * 2;            /* @0x46aa2-a6 */
            img = env->combat_imgs[14];
            env->draw_sub_image(x - ox, y - ox, 0xc, 0xc, img,
                                0, 0, 4, 0); /* @0x46adc */
            env->draw_sub_image(x - ox, y + ox, 0xc, 0xc, img,
                                0xc, 0, 4, 0);       /* @0x46afe */
            env->draw_sub_image(x + ox, y - ox, 0xd, 0xc, img,
                                0x18, 0, 4, 0);      /* @0x46b22 */
            env->draw_sub_image(x + ox, y + ox, 0xa, 0xc, img,
                                0x25, 0, 4, 0);      /* @0x46b3e */
            break;
        }
        case 10:
            env->set_color(0x499aff);        /* lit @0x46a7c */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 11:
            env->set_color(0xf03845);        /* lit @0x46a80 */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 12:
            env->set_color(0xe8bb00);        /* lit @0x46a88 */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 13:
            env->set_color(0x12c709);        /* lit @0x46a8c */
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 14:
        case 15: {                           /* 0x4686a / 0x46894 */
            const void *img = env->playing_imgs[0];

            env->set_color((tipo == 14) ? 0x499aff : 0xf03845);
            env->draw_image_number(val, x - 0xf, y, 3, 4, 0, 3, 0);
            env->draw_sub_image_ex(x - 0x1e, y, 0xb, 0xb, img,
                                   0x8b, 0, 3, 4, 0);  /* bl @0x468e0 */
            break;
        }
        }
    next:
        rec += 0xc;                      /* @0x46b44-6 */
    }
}

/* drawCriticalPrint @0x48c50: bucle de 10 records de 0xc sobre
 * *(0x79970) (fin en +0x78 @0x48d16-1c); SOLO dibuja con (s8)rec[0]
 * == 0 (bne 0x48d16 @0x48c7e-80). */
void hud_draw_critical_print(const HudCombatDrawEnv *env)
{
    const unsigned char *rec = env->crit_pool;
    const unsigned char *end = env->crit_pool + 0x78;

    if (!env->crit_pool || !env->field_map)
        return;
    while (rec != end) {
        int tipo = (signed char)rec[0];
        int sub = (signed char)rec[6];
        int scale;
        int x;
        int y2;
        const void *icon;

        if (tipo != 0)
            goto next;                   /* bne 0x48d16 @0x48c7e-80 */
        if (tipo == 0 && sub == 9) {
            env->set_shake(7, 5);        /* bl 0x48124 @0x48c8e */
            env->create_particle((short)*(const short *)(rec + 2),
                                 (short)*(const short *)(rec + 4),
                                 1, 0, 0);  /* bl 0x67b50 @0x48ca0 */
        }
        scale = 0xa - sub;               /* @0x48ca8-aa */
        env->set_scale(scale);           /* bl 0x69240 @0x48cae */
        if (scale > 6)
            env->set_alpha(0x96);        /* @0x48cb6-8 */
        x = hcd_x(env, rec);
        y2 = hcd_y(env, rec) - 0x2d;     /* @0x48cc4-cca */
        icon = env->combat_imgs[0];      /* SIN indice */
        env->draw_image_ex(icon, x, y2 - scale * 6, 4, 0, 0);
        env->set_scale(5);               /* @0x48cf0-2 */
        if (scale > 6)
            env->set_alpha(0x96);        /* @0x48cfa-c */
        env->draw_image_number(*(const unsigned int *)(rec + 8),
                               x, y2, 4, 0, 0, 3, 0);   /* @0x48d12 */
    next:
        rec += 0xc;                      /* @0x48d18 */
    }
}

/* drawGrenade @0x4b5a8: 2 records de 0x24 en *(0x799ac); gates
 * rec[0] != 0 (@0x4b5b4-8) y (s8)rec[1] > 2 (@0x4b5ba-c0). */
void hud_draw_grenade(const HudCombatDrawEnv *env)
{
    const unsigned char *rec = env->grenades;
    int i;

    if (!env->grenades || !env->field_map || !env->effect_imgs ||
        !env->game_counter)
        return;
    for (i = 0; i < 2; i++, rec += 0x24) {
        int frame;
        int x;
        int y;
        const void *img;

        if (rec[0] == 0)
            continue;                    /* beq 0x4b600 @0x4b5b8 */
        if ((signed char)rec[1] <= 2)
            continue;                    /* ble 0x4b600 @0x4b5c0 */
        frame = *env->game_counter % 3;  /* idivmod 0x6ea94 @0x4b5d2 */
        img = env->effect_imgs[frame + 0x37];
        x = (short)(*(const short *)(rec + 6) -
                    *(const short *)(env->field_map + 0x519e));
        y = (short)(*(const short *)(rec + 8) -
                    *(const short *)(env->field_map + 0x51a0));
        env->draw_image(img, x, y, 4, 1);    /* bl 0x6964a @0x4b5fc */
    }
}

/* drawMissile @0x4b620: SetColor(0xff0000) @0x4b62c; 10 records de
 * 0x14 en *(0x79a38); skip si (s16)rec[0] == -0x64 (@0x4b63c-40);
 * celda = *(0x7935c) + tile*0x1e0 + 0xa4 (tile = (s16)rec[0xa]);
 * srcx 0x10 si (s16)celda[+2] == 0, si no 0. */
void hud_draw_missile(const HudCombatDrawEnv *env)
{
    const unsigned char *rec = env->missiles;
    int i;

    if (!env->missiles || !env->field_map || !env->playing_imgs ||
        !env->direct_point)
        return;
    env->set_color(0xff0000);            /* @0x4b624-2c */
    for (i = 0; i < 10; i++, rec += 0x14) {
        int id = (short)*(const short *)(rec + 0);
        int tile;
        const unsigned char *celda;
        int ctype;
        int x;
        int y;
        const void *img;

        if (id == -0x64)
            continue;                    /* beq 0x4b6c8 @0x4b640 */
        tile = (short)*(const short *)(rec + 0xa);
        celda = env->direct_point + tile * 0x1e0 + 0xa4;
        ctype = (short)*(const short *)(celda + 2);
        x = (short)(*(const short *)(rec + 2) -
                    *(const short *)(env->field_map + 0x519e));
        y = (short)(*(const short *)(rec + 4) -
                    *(const short *)(env->field_map + 0x51a0));
        img = env->playing_imgs[58];

        if (ctype == 0)
            env->draw_sub_image(x, y - 0x12, 0x10, 0x10, img,
                                0x10, 0, 1, 1);      /* @0x4b698-c4 */
        else
            env->draw_sub_image(x, y - 0x12, 0x10, 0x10, img,
                                0, 0, 1, 1);         /* @0x4b6c2-c4 */
    }
}
