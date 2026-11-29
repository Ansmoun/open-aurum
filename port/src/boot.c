/* boot.c — arranque 1:1: logos + pantalla de carga + titulo animado + musica.
 *
 * Todo el flujo esta portado del pseudocodigo y del binario (direcciones en
 * espacio Ghidra = ELF + 0x10000):
 *
 *   startGameInit @0x32934        locale -> estado inicial (4 en es)
 *   setGameStatusGameMenu @0x39eac  cases 1/3/4/6/7 (logo, titulo, menu)
 *   handleLogo @0x38db4           alpha +15/hold ms/-15/freeTmpImgs
 *   drawViolence @0x3a7f0         estado 1 (solo locale ko; inalcanzable es)
 *   drawOddyArtsLogo @0x38e3c     estado 4: logo2.png blanca 2000ms
 *   setLoadType @0x32884          case 0: paso=0 total=8, playStatus 3
 *   updateLoad @0x32b90           jumptable ELF 0x22bba; paso 6 =
 *                                 loadOpenImgs @0x70354; paso 8 @0x22c5c ->
 *                                 setGameStatusGameMenu(6)+playStatus 1
 *   drawLoadStatus @0x32a00       barra 0xb4x8 en (xc-0x60, screenH-0x18)
 *                                 (borde 0x413a2f, relleno 0xcf680d mode 1),
 *                                 base_24 (elem 24 de loadBaseImg @0x70288,
 *                                 "res/img/base/base_%d.png") a SetScale(10),
 *                                 tip TIP_TEXT_0 del arsc en (xc, yc-0x19)
 *                                 color 0xe7ad60 (pool @ELF 0x22b1c)
 *   openPaint @0x50ccc            jumptable ELF 0x40cfe; tail @0x51060:
 *                                 counter 0x10ede8 += 1 en TODOS los estados
 *   drawGameTitle @0x38ee0        fases del titulo sobre el counter
 *   gameTitleTouch @0x3a4d0 / gameTitleKey @0x3a4ac
 *                                 play(0x1c) + setGameStatusGameMenu(7)
 *
 * Semantica de render portada de GL:
 *   GRP_SetScale(n) @0x79240: factor = n*0.1 + 1.0 (DAT_00079268 = 0.1f).
 *   GRP_SetAlign @0x7ccaa: 1/2 = centro-x (2 usa w completo), 3 = centro-y,
 *     4/5 = centro, 7/8 = como 1/2 + centro-y.
 *   GL_DrawSubImageEX @0x7dd00: aplica la escala SOLO a w/h (trunc), luego
 *     align; al terminar resetea alpha=255 (GL_SetAlpha @0x7cda0), rotacion,
 *     escala=1.0 y flip. GL_DrawSubImage @0x7da80 NO aplica escala.
 *   GL_SetAlpha @0x7cda0: negativo->0, >=256->255.
 *   GRP_FillBox @0x79370: mode 0 = rect entero, mode 1 = 3 rects con bordes
 *     sup/inf inset (FUN_00078f9e); al final SetAlpha(0xff).
 *   GRP_SetColor: color RGB global de los fills.
 *
 * Adaptaciones minimas (documentadas, sin evidencia de invento):
 *   - locale: el original lo recibe por JNI (getPlatformInstance); aqui se
 *     lee LANG (ko->1, ja->2, resto->0 como @0x32934).
 *   - version del titulo: getPlatformVersion @0x2ce4c via JNI; aqui "1.0.2"
 *     (versionName del APK original).
 *   - isThisTouchPhone()==1 en Android: drawGameTitle usa el camino touch
 *     (src (0,0) 0x9d x 0xc de open_4); es el que porta este fichero.
 *   - pasos 1-5 y 7 de updateLoad cargan datos del motor (0x7e280, 0x63510,
 *     0x3c4ae/0x36ea6, 0x4d658, tabla de 40 items r5*480, 0x636c8); en el
 *     port esos datos se cargan en world_setup, aqui el paso solo avanza.
 *   - loadBaseImg @0x70288 carga 50 base_%d + 4 shadow_%d para toda la UI;
 *     el boot solo necesita base_24 (drawLoadStatus), las demas llegaran con
 *     las rebanadas de UI (R2+).
 *   - el flag de sonido del case 6 (BGM_StopMusic + play(0,1) = BGM 0 en
 *     loop) se asume activo: el port siempre tiene audio inicializado.
 *   - "touch" = click de raton / Enter / Espacio (no hay pantalla tactil).
 *   - RAYAPP_BOOT_CONFIRM_AT=N (env): auto-confirma el titulo en el frame N
 *     (solo verificacion automatica del handover boot -> menu).
 */
#include "boot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "atlas.h"
#include "audio.h"

#define BOOT_SCREEN_W 480   /* screenW 0x1ec190 (canvas del port = virtual) */
#define BOOT_SCREEN_H 320   /* screenH 0x1ec18c */
#define BOOT_XC (BOOT_SCREEN_W / 2)   /* 0x1ec188 = virtualW >> 1 @0x2b1f4 */
#define BOOT_YC (BOOT_SCREEN_H / 2)   /* 0x1ec184 = virtualH >> 1 @0x2b1f4 */

struct Boot {
    char root[256];
    Audio *audio;

    int game_menu_status;        /* 0x10edec (GOT 0x8969c) */
    int game_play_status;        /* 0x106758 (GOT 0x893d0) */
    int counter;                 /* 0x10ede8 (GOT 0x89660) */
    int popup_type;              /* setPopupType @0x39eac */

    int logo_status;             /* setLogoStatus/getLogoStatus */
    short logo_alpha;            /* 0x11c5ca (GOT 0x89658) */
    unsigned proc_t0;            /* setProcessTime @0x61d9c */
    unsigned now_ms;             /* reloj virtual: frames * 50 */

    uint8_t *tmp_img;            /* 0x11c5cc (GOT 0x8965c) */
    int tmp_w, tmp_h;

    uint8_t *open_imgs[7];       /* 0x11c798 (GOT 0x89664), loadOpenImgs */
    int open_w[7], open_h[7];

    uint8_t *load_img;           /* base_24, elem 24 de 0x11c7b4 (GOT 0x892bc) */
    int load_w, load_h;

    unsigned char paso;          /* 0x10674c (GOT 0x893d8) */
    unsigned char total;         /* 0x10674a (GOT 0x893dc) */
    int load_type;               /* 0x106750 (GOT 0x893cc) */

    unsigned paint_counter;      /* 0x1ea100 (GOT 0x89250), blink del prompt */
    int confirm_at;              /* RAYAPP_BOOT_CONFIRM_AT (-1 = off) */
    int finished;
};

/* ---- estado de render global del motor (GL_Set*; lo resetea cada draw) --- */
static int g_alpha = 255;        /* GL_SetAlpha @0x7cda0 */
static uint32_t g_color;         /* GRP_SetColor @0x69228 */
static float g_scale = 1.0f;     /* GL_SetScale @0x69240 */

static void set_alpha(int a)     /* GL_SetAlpha @0x7cda0 */
{
    if (a < 0) a = 0;
    if (a >= 256) a = 255;
    g_alpha = a;
}

static void set_color(uint32_t c) { g_color = c; }

/* GRP_SetScale(n) @0x79240: factor = n * 0.1 + 1.0 (DAT_00079268 = 0.1f). */
static void set_scale(int n) { g_scale = n * 0.1f + 1.0f; }

/* GRP_SetAlign @0x7ccaa (param_1=x, param_2=y; w/h YA escalados). */
static void grp_set_align(int *x, int *y, int w, int h, int align)
{
    if (align - 1u >= 8)
        return;
    switch (align) {
    case 1:
        *x -= w >> 1;
        return;
    case 2:
        *x -= w;
        return;
    case 4:
    case 5:
        *x -= w >> 1;
        *y -= h >> 1;
        return;
    case 7:
        *x -= w >> 1;
        *y -= h >> 1;
        return;
    case 8:
        *x -= w;
        *y -= h >> 1;
        return;
    case 3:
        *y -= h >> 1;
        return;
    }
}

/* Mezcla "over" del motor: out = src*A + dst*(1-A), A = alpha_imagen *
 * g_alpha (glBlendFunc SRC_ALPHA/ONE_MINUS_SRC_ALPHA con glColor4f alpha). */
static void blit_one(Canvas *vp, const uint8_t *s, int xx, int yy)
{
    int a = (s[3] * g_alpha) / 255;
    uint8_t *p;
    if (a <= 0)
        return;
    if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
        return;
    p = vp->px + ((size_t)yy * vp->w + xx) * 4;
    if (a >= 255) {
        p[0] = s[0]; p[1] = s[1]; p[2] = s[2];
    } else {
        p[0] = (uint8_t)((s[0] * a + p[0] * (255 - a)) / 255);
        p[1] = (uint8_t)((s[1] * a + p[1] * (255 - a)) / 255);
        p[2] = (uint8_t)((s[2] * a + p[2] * (255 - a)) / 255);
    }
    p[3] = 0xff;
}

/* GL_DrawSubImageEX @0x7dd00: (x,y) dest, (w,h) dest SIN escalar, sub-rect
 * (sx,sy) de img; aplica g_scale a w/h (trunc, __fixsfsi), luego align;
 * flip sin uso en el boot (todas las llamadas pasan 0). */
static void grp_draw_subimage_ex(Canvas *vp, const uint8_t *img, int iw, int ih,
                                 int x, int y, int w, int h,
                                 int sx, int sy, int align)
{
    int dw, dh, x0, y0, x1, y1, i, j;
    if (!img || w <= 0 || h <= 0)
        return;
    dw = (int)(w * g_scale);
    dh = (int)(h * g_scale);
    grp_set_align(&x, &y, dw, dh, align);
    x0 = x > 0 ? x : 0;
    y0 = y > 0 ? y : 0;
    x1 = x + dw < vp->w ? x + dw : vp->w;
    y1 = y + dh < vp->h ? y + dh : vp->h;
    for (j = y0; j < y1; j++) {
        int v = sy + (j - y) * h / dh;
        const uint8_t *row = img + ((size_t)v * iw) * 4;
        for (i = x0; i < x1; i++) {
            int u = sx + (i - x) * w / dw;
            if (u < 0 || v < 0 || u >= iw || v >= ih)
                continue;
            blit_one(vp, row + (size_t)u * 4, i, j);
        }
    }
    set_alpha(0xff);            /* GL_SetAlpha(0xff) al final @0x7dd00 */
    g_scale = 1.0f;             /* GL_SetScale(0x3f800000) al final */
}

/* GRP_DrawImageEX @0x79736 -> GL_DrawImageEX @0x7de50: imagen completa. */
static void grp_draw_image_ex(Canvas *vp, const uint8_t *img, int iw, int ih,
                              int x, int y, int align)
{
    grp_draw_subimage_ex(vp, img, iw, ih, x, y, iw, ih, 0, 0, align);
}

/* GRP_DrawSubImage @0x79618 -> GL_DrawSubImage @0x7da80: SIN escala. */
static void grp_draw_subimage(Canvas *vp, const uint8_t *img, int iw, int ih,
                              int x, int y, int w, int h, int sx, int sy,
                              int align)
{
    float keep = g_scale;
    g_scale = 1.0f;
    grp_draw_subimage_ex(vp, img, iw, ih, x, y, w, h, sx, sy, align);
    g_scale = keep;   /* GL_DrawSubImage solo resetea alpha (ya hecho arriba) */
}

static void fill_rect_alpha(Canvas *vp, int x, int y, int w, int h)
{
    int i, j;
    if (w <= 0 || h <= 0)
        return;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            int xx = x + i, yy = y + j;
            int a = g_alpha;
            uint8_t *p;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = (uint8_t)(((g_color >> 16) & 0xff) * a / 255 +
                             p[0] * (255 - a) / 255);
            p[1] = (uint8_t)(((g_color >> 8) & 0xff) * a / 255 +
                             p[1] * (255 - a) / 255);
            p[2] = (uint8_t)((g_color & 0xff) * a / 255 +
                             p[2] * (255 - a) / 255);
            p[3] = 0xff;
        }
}

/* GRP_FillBox @0x79370: mode 0 = GL_FillRect completo; mode 1 = FUN_00078f9e
 * (3 rects: borde sup/inf inset 1px + centro completo). Resetea alpha. */
static void grp_fill_box(Canvas *vp, int x, int y, int w, int h, int align,
                         int mode)
{
    grp_set_align(&x, &y, w, h, align);
    if (mode == 1) {
        fill_rect_alpha(vp, x + 1, y, w - 2, 1);
        fill_rect_alpha(vp, x, y + 1, w, h - 2);
        fill_rect_alpha(vp, x + 1, y + h - 1, w - 2, 1);
    } else {
        fill_rect_alpha(vp, x, y, w, h);
    }
    set_alpha(0xff);   /* GRP_SetAlpha(0xff) al final @0x79370 */
}

/* GRP_DrawBox @0x79468: contorno 1px con el color actual (case 1 del
 * jumptable); resetea alpha al final. */
static void grp_draw_box(Canvas *vp, int x, int y, int w, int h, int align)
{
    grp_set_align(&x, &y, w, h, align);
    fill_rect_alpha(vp, x, y, w, 1);
    fill_rect_alpha(vp, x, y + h - 1, w, 1);
    fill_rect_alpha(vp, x, y, 1, h);
    fill_rect_alpha(vp, x + w - 1, y, 1, h);
    set_alpha(0xff);
}

/* ---- carga de imagenes (createImage @0x60662 guarda el puntero) --------- */

static void boot_create_tmp(Boot *b, const char *rel)   /* createImage(tmpImg) */
{
    char p[512];
    if (b->tmp_img)
        free(b->tmp_img);
    b->tmp_img = NULL;
    snprintf(p, sizeof p, "%s/%s", b->root, rel);
    b->tmp_img = image_load_png(p, &b->tmp_w, &b->tmp_h);
}

/* freeTmpImgs @0x6066c */
static void boot_free_tmp(Boot *b)
{
    free(b->tmp_img);
    b->tmp_img = NULL;
    b->tmp_w = b->tmp_h = 0;
}

/* loadOpenImgs @0x70354: "res/img/open/open_%d.png" para i 0..6 (solo si el
 * slot esta vacio, como el sprintf+createImage original). */
static void load_open_imgs(Boot *b)
{
    int i;
    for (i = 0; i < 7; i++) {
        char p[512];
        if (b->open_imgs[i])
            continue;
        snprintf(p, sizeof p, "%s/img/open/open_%d.png", b->root, i);
        b->open_imgs[i] = image_load_png(p, &b->open_w[i], &b->open_h[i]);
    }
}

/* ---- logica del boot ---------------------------------------------------- */

static void set_load_type(Boot *b, int lt);   /* @0x32884 */

/* setGameStatusGameMenu @0x39eac (solo los cases del arranque). */
static void set_game_status_game_menu(Boot *b, int st)
{
    b->game_menu_status = st;
    b->popup_type = -1;          /* @0x39eac: popupType = 0xffffffff */
    switch (st) {
    case 1:   /* createImage(tmpImg, "res/img/open/open_3.png") + setLogoStatus */
        boot_create_tmp(b, "img/open/open_3.png");
        b->logo_alpha = 0;
        b->logo_status = 0;
        break;
    case 3:   /* "res/img/tmp/logo1.png" SIN setLogoStatus (huérfano: sin
               * callers con literal 3 en este build; documentado) */
        boot_create_tmp(b, "img/tmp/logo1.png");
        b->logo_alpha = 0;
        break;
    case 4:   /* createImage(tmpImg, "res/img/tmp/logo2.png") + setLogoStatus */
        boot_create_tmp(b, "img/tmp/logo2.png");
        b->logo_alpha = 0;
        b->logo_status = 0;
        break;
    case 6:
        b->popup_type = 0;       /* setPopupType(0) */
        /* GRP_SetScaleType(0): no-op efectivo (GRP_getScaleType @0x7928c sin
         * ningun caller en este build, verificado con bl-scan). */
        if (b->audio) {
            audio_play_bgm(b->audio, 0);   /* BGM_StopMusic + play(0,1): BGM 0 */
            fprintf(stderr, "boot: titulo (BGM 0 en loop)\n");
        }
        b->counter = 0;      /* 0x10ede8 = 0 @0x39eac */
        b->proc_t0 = b->now_ms;        /* setProcessTime() */
        break;
    case 7:    /* reset flags + connectNetwork(0) si startDataP==0 (online) */
        b->finished = 1;   /* handover al menu principal del port */
        break;
    default:
        break;
    }
}

/* handleLogo @0x38db4. Devuelve 1 al terminar el fade-out. */
static int handle_logo(Boot *b, unsigned hold_ms)
{
    short a;
    if (b->logo_status == 1) {
        if (b->now_ms - b->proc_t0 >= hold_ms)   /* getProcessTime @0x61db4 */
            b->logo_status = 2;
    } else if (b->logo_status == 2) {
        a = (short)(b->logo_alpha - 0xf);
        b->logo_alpha = a;
        if (a < 1) {
            b->logo_alpha = 0;
            boot_free_tmp(b);                    /* freeTmpImgs @0x6066c */
            return 1;
        }
        return 0;
    } else if (b->logo_status == 0) {
        a = (short)(b->logo_alpha + 0xf);
        if (a < 0xff) {
            b->logo_alpha = a;
            return 0;
        }
        b->logo_alpha = 0xff;
        b->logo_status = 1;
        b->proc_t0 = b->now_ms;                  /* setProcessTime @0x61d9c */
        return 0;
    }
    return 0;
}

/* drawViolence @0x3a7f0 (estado 1; solo locale ko — inalcanzable en es). */
static void draw_violence(Boot *b, Canvas *vp)
{
    set_color(0xffffff);   /* pool @ELF 0x2a850 = 0xffffff */
    grp_fill_box(vp, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H, 0, 0);
    set_alpha(b->logo_alpha);
    grp_draw_image_ex(vp, b->tmp_img, b->tmp_w, b->tmp_h,
                      BOOT_XC, BOOT_YC - 0x14, 4);
    if (handle_logo(b, 0xbb8))              /* pool @ELF 0x2a870 = 3000 ms */
        set_game_status_game_menu(b, 4);
}

/* drawOddyArtsLogo @0x38e3c (estado 4). */
static void draw_oddy_arts_logo(Boot *b, Canvas *vp)
{
    set_color(0xffffff);   /* pool @ELF 0x28ec0 = 0xffffff */
    grp_fill_box(vp, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H, 0, 0);
    set_alpha(b->logo_alpha);
    /* GRP_DrawSubImage(x, y, w-1, h-1, logo2, 0, 0, 4, 0) — sin escala */
    grp_draw_subimage(vp, b->tmp_img, b->tmp_w, b->tmp_h,
                      BOOT_XC, BOOT_YC, b->tmp_w - 1, b->tmp_h - 1, 0, 0, 4);
    if (handle_logo(b, 2000))               /* movs r0,#0xfa; lsls #3 = 0x7d0 */
        set_load_type(b, 0);
}

/* setLoadType @0x32884 (case 0). */
static void set_load_type(Boot *b, int lt)
{
    b->paso = 0;           /* 0x10674c = 0 */
    b->load_type = lt;     /* 0x106750 */
    if (lt == 0)
        b->total = 8;      /* 0x10674a = 8 */
    else if (lt == 3)
        b->total = 6;
    b->game_play_status = 3;   /* setGamePlayStatus(3) */
}

/* updateLoad @0x32b90: jumptable ELF 0x22bba sobre el paso (1..8), tail
 * comun @0x22cc8: paso += 1. */
static void update_load(Boot *b)
{
    int p = b->paso;
    if (b->load_type == 0 && p >= 1 && p <= 8) {
        switch (p) {
        case 6:
            load_open_imgs(b);       /* loadOpenImgs @0x70354 */
            break;
        case 8:                      /* @ELF 0x22c5c */
            set_game_status_game_menu(b, 6);
            b->game_play_status = 1; /* setGamePlayStatus(1) */
            break;
        default:
            /* pasos 1-5 y 7: cargas de datos del motor (0x7e280, 0x63510,
             * 0x3c4ae/0x36ea6, 0x4d658, tabla de 40 items, 0x636c8); en el
             * port esos datos se cargan en world_setup (adaptacion
             * documentada en la cabecera). */
            break;
        }
    }
    b->paso++;   /* tail comun @ELF 0x22cc8 */
}

/* drawLoadStatus @0x32a00. */
static void draw_load_status(Boot *b, Canvas *vp, UiTextList *text)
{
    int fill_w;
    set_color(0);
    grp_fill_box(vp, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H, 0, 0);
    set_scale(10);   /* factor 2.0 */
    /* DrawImageEX(base_24, -0x3c, screenH-0x3c, 3): engranaje grande abajo-
     * izquierda, medio fuera de pantalla (geometria original). */
    grp_draw_image_ex(vp, b->load_img, b->load_w, b->load_h,
                      -0x3c, BOOT_SCREEN_H - 0x3c, 3);
    set_color(0x413a2f);   /* pool @ELF 0x22b00 */
    grp_draw_box(vp, BOOT_XC - 0x60, BOOT_SCREEN_H - 0x18, 0xb4, 8, 0);
    set_color(0xcf680d);   /* pool @ELF 0x22b04 */
    fill_w = (int)((signed char)b->paso) * 0xb0 / (int)((signed char)b->total);
    grp_fill_box(vp, BOOT_XC - 0x5e, BOOT_SCREEN_H - 0x16, fill_w, 4, 0, 1);
    /* SetFontType(3) + drawSimpleText(strtable[0x1066e8] = "TIP_TEXT_0" (el
     * indice 0x1066e8 solo lo escribe _INIT_0: siempre 0), (xc, yc-0x19),
     * w 0xdc, color 0xe7ad60) + SetFontType(2). TIP_TEXT_0 extraido del
     * resources.arsc (via tools/extract_strings.py). */
    uitext_push(text,
                "Put potions and skills on Quick slots to use them instantly!",
                BOOT_XC, BOOT_YC - 0x19, 1, 0xe7ad60);
}

/* drawGameTitle @0x38ee0: fases sobre el counter 0x10ede8. */
static void draw_game_title(Boot *b, Canvas *vp, UiTextList *text)
{
    int sw = BOOT_SCREEN_W, sh = BOOT_SCREEN_H;
    int xc = BOOT_XC, yc = BOOT_YC;
    int frame = b->counter;
    const uint8_t *o0 = b->open_imgs[0], *o1 = b->open_imgs[1];
    const uint8_t *o2 = b->open_imgs[2], *o4 = b->open_imgs[4];
    const uint8_t *o5 = b->open_imgs[5];

    set_color(0);
    grp_fill_box(vp, 0, 0, sw, sh, 0, 0);

    if (frame < 0x14) {
        /* fundido de negro: alpha = 255 - frame*20 */
        set_scale(3);
        grp_draw_image_ex(vp, o0, b->open_w[0], b->open_h[0], xc, yc, 4);
        set_color(0);
        set_alpha(0xff - frame * 0x14);
        grp_fill_box(vp, 0, 0, sw, sh, 0, 0);
        /* vestigio del original: logoAlpha decae 15/frame (clamp 0) */
        if (b->logo_alpha > 0xf)
            b->logo_alpha = (short)(b->logo_alpha - 0xf);
        else
            b->logo_alpha = 0;
    } else if (frame < 0x1c) {
        if (frame - 0x18 < 2) {
            /* pulsillo de entrada del logo: scale 3 (frame 0x18), 2 (0x19) */
            set_scale(0x1b - frame);
            grp_draw_image_ex(vp, o0, b->open_w[0], b->open_h[0],
                              xc - 4, yc - 4, 4);
        } else {
            set_scale(3);
            grp_draw_image_ex(vp, o0, b->open_w[0], b->open_h[0], xc, yc, 4);
        }
        if (frame > 0x18) {
            set_scale(3);
            grp_draw_image_ex(vp, o1, b->open_w[1], b->open_h[1],
                              xc + 0x31, yc - 2, 4);
            /* GRP_SetScaleType(scaleType==0): no-op (documentado) */
            return;
        }
        /* emblema gigante encogiendo: alpha 1000-frame*40, scale 150-frame*5 */
        set_alpha(1000 - frame * 0x28);
        set_scale(150 - frame * 5);
        grp_draw_image_ex(vp, o1, b->open_w[1], b->open_h[1],
                          xc + 0x31, yc - 2, 4);
    } else if (frame <= 0x22) {
        set_scale(3);
        grp_draw_image_ex(vp, o0, b->open_w[0], b->open_h[0], xc, yc, 4);
        set_scale(3);
        grp_draw_image_ex(vp, o1, b->open_w[1], b->open_h[1],
                          xc + 0x31, yc - 2, 4);
    } else if (frame <= 0x2c) {
        set_scale(3);
        grp_draw_image_ex(vp, o0, b->open_w[0], b->open_h[0], xc, yc, 4);
        set_scale(3);
        grp_draw_image_ex(vp, o1, b->open_w[1], b->open_h[1],
                          xc + 0x31, yc - 2, 4);
        /* banner (open_2) fade-in: alpha = frame*20 - 661 (DAT_00039278) */
        set_alpha(frame * 0x14 - 661);
        if (sw > 299) {   /* DAT_0003927c = 0x12b */
            set_scale(3);
            grp_draw_image_ex(vp, o2, b->open_w[2], b->open_h[2],
                              xc, yc + 5, 1);
        } else {
            set_scale(3);
            grp_draw_subimage_ex(vp, o2, b->open_w[2], b->open_h[2],
                                 xc, yc + 5, 0x98, 0x28, 0, 0, 1);
            set_alpha(frame * 0x14 - 661);
            set_scale(3);
            grp_draw_subimage_ex(vp, o2, b->open_w[2], b->open_h[2],
                                 xc, yc + 5, 0x82, 0x28, 0xa3, 0, 1);
        }
        if (frame == 0x2c)
            b->proc_t0 = b->now_ms;   /* setProcessTime() @0x2c */
    } else {
        set_scale(3);
        grp_draw_image_ex(vp, o0, b->open_w[0], b->open_h[0], xc, yc, 4);
        set_scale(3);
        grp_draw_image_ex(vp, o1, b->open_w[1], b->open_h[1],
                          xc + 0x31, yc - 2, 4);
        if (sw > 299) {
            set_scale(3);
            grp_draw_image_ex(vp, o2, b->open_w[2], b->open_h[2],
                              xc, yc + 5, 1);
        } else {
            set_scale(3);
            grp_draw_subimage_ex(vp, o2, b->open_w[2], b->open_h[2],
                                 xc, yc + 5, 0x98, 0x28, 0, 0, 1);
            set_scale(3);
            grp_draw_subimage_ex(vp, o2, b->open_w[2], b->open_h[2],
                                 xc, yc + 5, 0x82, 0x28, 0xa3, 0, 1);
        }
        /* strcpy(buf, version) + GL_DrawString(buf, 5, 5, 0) color 0x8a8fb4
         * (pool @ELF 0x29288); version = versionName del APK (documentado). */
        uitext_push(text, "1.0.2", 5, 5, 0, 0x8a8fb4);
        set_scale(3);
        grp_draw_image_ex(vp, o5, b->open_w[5], b->open_h[5],
                          xc, sh - 0x14, 4);
        /* prompt parpadeante: paint_counter % 10 <= 7 */
        if (b->paint_counter % 10 <= 7) {
            /* isThisTouchPhone()==1 en Android: camino touch (src (0,0),
             * 0x9d x 0xc de open_4, align 1) — documentado. */
            set_scale(3);
            grp_draw_subimage_ex(vp, o4, b->open_w[4], b->open_h[4],
                                 xc, sh - 0x34, 0x9d, 0xc, 0, 0, 1);
        }
    }
}

/* openPaint @0x50ccc (solo los estados del boot; los demas estados del menu
 * son rebanadas R2+). */
static void open_paint(Boot *b, Canvas *vp, UiTextList *text)
{
    int st = b->game_menu_status;
    /* drawMainMenuBG primero si (1 << st) & 0x00f9ff80 (DAT_00050fc0):
     * estados 7-15, 16-19, 23, 24 — ninguno del arranque logistico. */
    switch (st) {
    case 1:
        draw_violence(b, vp);
        break;
    case 3:   /* drawPublishLogo @0x3a4e8 — huérfano en este build */
    case 4:
        draw_oddy_arts_logo(b, vp);
        break;
    case 6:
        draw_game_title(b, vp, text);
        /* counter > 0x2d: gameTitleTouch @0x3a4d0 + gameTitleKey @0x3a4ac
         * (entrada via boot_confirm desde rayapp) */
        break;
    default:
        break;
    }
    b->counter++;   /* tail comun @0x51060: counter += 1 en TODOS los estados */
    if (st == 6 && b->counter > 0x64)
        b->counter = 0x64;   /* clamp @0x50d5e */
}

/* ---- API ----------------------------------------------------------------- */

Boot *boot_init(const char *assets_root, Audio *audio)
{
    Boot *b = calloc(1, sizeof *b);
    const char *lang;
    int locale = 0;
    if (!b)
        return NULL;
    snprintf(b->root, sizeof b->root, "%s", assets_root);
    b->audio = audio;

    /* startGameInit @0x32934: setLocaleType (ko_KR/ko->1, ja_JP/ja->2,
     * resto->0 — strings en .rodata G084beb-G084bfa); locale via JNI en el
     * original, aqui LANG (adaptacion documentada). */
    lang = getenv("LANG");
    if (lang) {
        if (strstr(lang, "ko"))
            locale = 1;
        else if (strstr(lang, "ja"))
            locale = 2;
    }
    /* locale 1 -> estado 1 (violencia); resto -> estado 4 (logo OddyArts). */
    set_game_status_game_menu(b, locale == 1 ? 1 : 4);
    b->game_play_status = 1;   /* setGamePlayStatus(1) */
    b->confirm_at = -1;
    {
        const char *ca = getenv("RAYAPP_BOOT_CONFIRM_AT");
        if (ca)
            b->confirm_at = atoi(ca);
    }
    return b;
}

void boot_free(Boot *b)
{
    int i;
    if (!b)
        return;
    boot_free_tmp(b);
    for (i = 0; i < 7; i++)
        free(b->open_imgs[i]);
    free(b->load_img);
    free(b);
}

void boot_frame(Boot *b, Canvas *vp, UiTextList *text)
{
    b->now_ms += 50;   /* reloj virtual 20fps (GLSurfaceView sleep 50ms) */
    b->paint_counter++;

    /* verificacion automatica: gameTitleTouch/gameTitleKey en frame N */
    if (b->confirm_at >= 0 && (int)b->paint_counter == b->confirm_at)
        boot_confirm(b);

    /* updateGame2 @0x32d0c: playStatus 3 -> updateLoad @0x32b90 */
    if (b->game_play_status == 3)
        update_load(b);

    /* paintGame2 @0x32ec4: playStatus 3 -> drawLoadStatus; resto -> openPaint
     * (case 1 de su jumptable ELF 0x22ede: playStatus 1 -> bl openPaint) */
    if (b->game_play_status == 3)
        draw_load_status(b, vp, text);
    else
        open_paint(b, vp, text);
}

void boot_confirm(Boot *b)
{
    if (b->game_menu_status == 6 && b->counter > 0x2d) {
        audio_play_sfx(b->audio, 0x1c);   /* play(0x1c) @0x3a4d0 */
        set_game_status_game_menu(b, 7);  /* setGameStatusGameMenu(7) */
    }
}

int boot_finished(const Boot *b) { return b->finished; }
