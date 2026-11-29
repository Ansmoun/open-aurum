#include "mainmenu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "atlas.h"
#include "audio.h"
#include "grp.h"
#include "openimgs.h"
#include "strtable.h"

#define MM_SCREEN_W 480   /* screenW 0x1ec190 (canvas del port = virtual) */
#define MM_SCREEN_H 320   /* screenH 0x1ec18c */
#define MM_XC (MM_SCREEN_W / 2)   /* 0x1ec188 = virtualW >> 1 @0x2b1f4 */
#define MM_YC (MM_SCREEN_H / 2)   /* 0x1ec184 = virtualH >> 1 @0x2b1f4 */

struct MainMenu {
    unsigned char cursor;        /* 0x10edf0 (GOT 0x8925c) */
    int pending;                 /* setGameStatusGameMenu pendiente */

    uint8_t *base0;              /* base_imgs[0] @0x11c7b4: skin de las cajas */
    int base0_w, base0_h;
};

/* closePointToRect @0x32fac: 1 si (px,py) dentro de (x,y,w,h) inclusive. */
static int close_point_to_rect(int px, int py, int x, int y, int w, int h)
{
    return x <= px && px <= x + w && y <= py && py <= y + h;
}

/* drawGameUIBaseWidthBox @0x71208 con el struct del caso 0xf (drawGameUIWidthBox
 * @0x71964): alpha 255, edge 0x1b, slice h 0x20, tile 7, src (0,0) (p5[1]=0:
 * boton superior y0..31 de base_0; la franja inferior y32..55 tiene huecos
 * transparentes en x30/x49 que cruzan los tiles), strip
 * 0x3c, align tabla[0] @Ghidra 0x878f2 = -1 (sin ajuste). El struct del
 * original es el global 0x11c8b4; aqui es local (un solo caso). */
static void ui_width_box(Canvas *vp, const uint8_t *img, int iw, int ih,
                         int x, int y, int w)
{
    const int edge = 0x1b, slice_h = 0x20, tile = 7, srcx = 0, srcy = 0;
    int n, i, rem;
    grp_set_alpha(0xff);                                  /* puVar1[9] */
    grp_draw_subimage(vp, img, iw, ih, x, y, edge, slice_h, srcx, srcy, 0);
    grp_set_alpha(0xff);
    grp_draw_subimage(vp, img, iw, ih, x + w - edge, y, edge, slice_h,
                      srcx + 0x3c - edge, srcy, 0);
    n = (w - edge * 2) / tile;
    for (i = 0; i < n; i++) {
        grp_set_alpha(0xff);
        grp_draw_subimage(vp, img, iw, ih, x + edge + i * tile, y, tile,
                          slice_h, srcx + edge, srcy, 0);
    }
    rem = (w - edge * 2) % tile;
    for (i = 0; i < rem; i++) {
        grp_set_alpha(0xff);
        grp_draw_subimage(vp, img, iw, ih, x + edge + n * tile + i, y, 1,
                          slice_h, srcx + edge, srcy, 0);
    }
}

/* drawMainMenuBG @0x392b4 (exacto). */
static void draw_main_menu_bg(Canvas *vp)
{
    int w0, h0, w1, h1;
    const uint8_t *o0 = openimgs_get(0, &w0, &h0);
    const uint8_t *o1 = openimgs_get(1, &w1, &h1);
    grp_set_color(0);
    grp_fill_box(vp, 0, 0, MM_SCREEN_W, MM_SCREEN_H, 0, 0);
    grp_set_scale(3);
    if (o0)
        grp_draw_image_ex(vp, o0, w0, h0, MM_XC, MM_YC, 4);
    grp_set_scale(3);
    if (o1)
        grp_draw_image_ex(vp, o1, w1, h1, MM_XC + 0x31, MM_YC - 2, 4);
    grp_set_scale(0);
}

/* drawMainMenu @0x39338 (exacto; sin cancel ni touch: ver adaptaciones). */
static void draw_main_menu(MainMenu *m, Canvas *vp, UiTextList *text)
{
    static const char *keys[4] = {
        "KEY_STR_0", "KEY_STR_1", "KEY_STR_2", "KEY_STR_3"
    };
    int i, y, fb_w, fb_h;
    const uint8_t *fb;

    y = MM_YC - 0x5b;
    for (i = 0; i < 4; i++) {
        ui_width_box(vp, m->base0, m->base0_w, m->base0_h,
                     MM_SCREEN_W - 0xe2, y, 0xc8);
        grp_set_color(0xded7de);                    /* DAT_00039440 */
        const char *s = strtable_get_key(keys[i]);
        if (s)
            uitext_push(text, s, MM_SCREEN_W - 0x7e, y + 0x10, 4, 0xded7de);
        y += 0x32;
    }
    /* GL_SetFontType(1): sin efecto en la sustitucion de fuente del port. */
    fb = openimgs_get(6, &fb_w, &fb_h);   /* GRP_DrawImage open_6 (Facebook) */
    if (fb)
        grp_draw_image_ex(vp, fb, fb_w, fb_h, 0x28, MM_SCREEN_H - 0x28, 4);
}

MainMenu *mainmenu_init(const char *assets_root)
{
    MainMenu *m = calloc(1, sizeof *m);
    char p[512];
    snprintf(p, sizeof p, "%s/img/base/base_0.png", assets_root);
    m->base0 = image_load_png(p, &m->base0_w, &m->base0_h);
    openimgs_load(assets_root);          /* BG y Facebook (globals 0x11c798) */
    return m;
}

void mainmenu_free(MainMenu *m)
{
    free(m->base0);
    free(m);
}

/* mainMenuKey @0x3a324 (exacto; key = codigo del motor). */
void mainmenu_key(MainMenu *m, Audio *audio, int key)
{
    static const signed char dest[5] = {8, 9, 10, 11, 12};  /* @Ghidra 0x87788 */
    if (key == 0)
        return;
    if (key == -1 || key == 0x32) {          /* arriba */
        m->cursor = (m->cursor == 0) ? 3 : m->cursor - 1;
        return;
    }
    if (key == -2 || key == 0x38) {          /* abajo */
        m->cursor = (m->cursor == 3) ? 0 : m->cursor + 1;
        return;
    }
    if (key == -0x10 || key == 0x30) {       /* back -> titulo (estado 6) */
        m->pending = 6;
        return;
    }
    if (key == -5 || key == 0x35) {          /* confirmar */
        audio_play_sfx(audio, 0x1b);         /* play(0x1b,0) */
        m->pending = (m->cursor <= 4) ? dest[m->cursor] : 0;
    }
}

/* mainMenuTouch @0x3a3d0 (exacto, en release; sin zona cancel: ver
 * adaptaciones). */
void mainmenu_touch(MainMenu *m, Audio *audio, int tx, int ty)
{
    static const signed char dest[5] = {8, 9, 10, 11, 12};  /* @Ghidra 0x8778d */
    int y = MM_SCREEN_H - 0x5b, i;
    for (i = 0; i < 4; i++) {
        if (close_point_to_rect(tx, ty, MM_SCREEN_W - 0xe2, y, 200, 0x20)) {
            audio_play_sfx(audio, 0x1b);     /* play(0x1b,0) */
            m->cursor = i;
            m->pending = dest[i];
            return;
        }
        y += 0x32;
    }
    /* zona (0, screenH-0x3c, 60, 60) = open_6 -> gotoFaceBook(): sin efecto
     * en el port (abriria la pagina via JNI), documentado en mainmenu.h. */
}

void mainmenu_paint(MainMenu *m, Canvas *vp, UiTextList *text)
{
    draw_main_menu_bg(vp);
    draw_main_menu(m, vp, text);
}

int mainmenu_pending(const MainMenu *m) { return m->pending; }

void mainmenu_clear_pending(MainMenu *m) { m->pending = 0; }
