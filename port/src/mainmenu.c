#include "mainmenu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "atlas.h"
#include "audio.h"
#include "grp.h"
#include "openimgs.h"
#include "strtable.h"

/* screenW/screenH 0x1ec190/0x1ec18c: ahora vienen del canvas dinamico
 * (vp->w/vp->h); en 480x320 es identico al layout 1:1 original. */

/* closePointToRect @0x32fac: 1 si (px,py) dentro de (x,y,w,h) inclusive. */
static int close_point_to_rect(int px, int py, int x, int y, int w, int h)
{
    return x <= px && px <= x + w && y <= py && py <= y + h;
}

/* drawGameUIBaseWidthBox @0x71208: port compartido en grp.c (es una
 * funcion global del motor; tambien la usa el menu de opciones). */
#define ui_width_box grp_ui_width_box

/* drawMainMenuBG @0x392b4 (exacto). */
static void draw_main_menu_bg(Canvas *vp)
{
    int w0, h0, w1, h1;
    const uint8_t *o0 = openimgs_get(0, &w0, &h0);
    const uint8_t *o1 = openimgs_get(1, &w1, &h1);
    grp_set_color(0);
    grp_fill_box(vp, 0, 0, vp->w, vp->h, 0, 0);
    grp_set_scale(3);
    if (o0)
        grp_draw_image_ex(vp, o0, w0, h0, vp->w / 2, vp->h / 2, 4);
    grp_set_scale(3);
    if (o1)
        grp_draw_image_ex(vp, o1, w1, h1, vp->w / 2 + 0x31, vp->h / 2 - 2, 4);
    grp_set_scale(0);
}

/* drawMainMenu @0x39338 (exacto; sin cancel ni touch: ver adaptaciones).
 * Desviaciones autorizadas por el usuario (port PC/Android):
 *  - texto de la opcion bajo el cursor en 0xe7ad60 (amarillo de UI del
 *    propio motor, pool @ELF 0x22b1c, el mismo de boot TIP_TEXT_0); el
 *    original pinta las 4 filas con el color unico DAT_00039440 0xded7de
 *    y no marca el cursor.
 *  - texto centrado en el boton: y+0x10 (original) con align 4, que en
 *    fe_draw_uitext ahora centra X e Y (semantica exacta de GL_DrawString
 *    via GRP_SetAlign @0x7ccaa; medido: centro de glifo 2y+31 vs centro del
 *    boton 2y+32).
 *  - sin el icono de Facebook (GRP_DrawImage open_6 @0x28,screenH-0x28 =
 *    gotoFaceBook() via JNI; sin funcion en el port, peticion explicita). */
static void draw_main_menu(MainMenu *m, Canvas *vp, UiTextList *text)
{
    static const char *keys[4] = {
        "KEY_STR_0", "KEY_STR_1", "KEY_STR_2", "KEY_STR_3"
    };
    int i, y;

    y = vp->h / 2 - 0x5b;
    for (i = 0; i < 4; i++) {
        ui_width_box(vp, m->base0, m->base0_w, m->base0_h,
                     vp->w - 0xe2, y, 0xc8);
        grp_set_color(0xded7de);                    /* DAT_00039440 */
        const char *s = strtable_get_key(keys[i]);
        if (s)
            uitext_push(text, s, vp->w - 0x7e, y + 0x10, 4,
                        (i == m->cursor) ? 0xe7ad60 : 0xded7de);
        y += 0x32;
    }
}

MainMenu *mainmenu_init(const char *assets_root)
{
    MainMenu *m = calloc(1, sizeof *m);
    char p[512];
    snprintf(p, sizeof p, "%s/img/base/base_0.png", assets_root);
    m->base0 = image_load_png(p, &m->base0_w, &m->base0_h);
    m->w = 480;
    m->h = 320;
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

/* mainMenuTouch @0x3a3d0 (exacto, en release): 4 cajas (m->w-0xe2,
 * CY-0x5b+i*0x32, 200, 0x20) = confirmar i; zona back (m->w-0x24, 4,
 * 0x1f, 0x1f) = estado 6 + cursor 0 (u321); zona (0, h-0x3c, 0x3c,
 * 0x3c) = gotoFaceBook(): sin efecto en el port (JNI), documentado en
 * mainmenu.h. */
void mainmenu_touch(MainMenu *m, Audio *audio, int tx, int ty)
{
    static const signed char dest[5] = {8, 9, 10, 11, 12};  /* @Ghidra 0x8778d */
    int y = m->h / 2 - 0x5b, i;
    for (i = 0; i < 4; i++) {
        if (close_point_to_rect(tx, ty, m->w - 0xe2, y, 200, 0x20)) {
            audio_play_sfx(audio, 0x1b);     /* play(0x1b,0) */
            m->cursor = i;
            m->pending = dest[i];
            return;
        }
        y += 0x32;
    }
    if (close_point_to_rect(tx, ty, m->w - 0x24, 4, 0x1f, 0x1f)) {
        m->pending = 6;                  /* setGameStatusGameMenu(6) @0x2a460 */
        m->cursor = 0;                   /* [sp+0xc] = 0 (ult. result del loop) */
        return;
    }
    /* zona (0, screenH-0x3c, 60, 60) = open_6 -> gotoFaceBook(): sin efecto
     * en el port (abriria la pagina via JNI), documentado en mainmenu.h. */
}

void mainmenu_paint(MainMenu *m, Canvas *vp, UiTextList *text)
{
    m->w = vp->w;   /* para mainmenu_touch (canvas dinamico) */
    m->h = vp->h;
    draw_main_menu_bg(vp);
    draw_main_menu(m, vp, text);
}

int mainmenu_pending(const MainMenu *m) { return m->pending; }

void mainmenu_clear_pending(MainMenu *m) { m->pending = 0; }

/* ===== drawNewGame @0x3af70 (u-D9; trazado en mainmenu.h y §107) ===== */

void mainmenu_paint_new_game_1to1(MainMenuNewGameState *st,
                                  const MainMenuNewGameEnv *env)
{
    int i;

    env->draw_game_ui_width_box(env->ud, 0, 0x14, 0x96, 0, 0x11);
    env->grp_set_color(env->ud, 0x94a6c4);        /* 0x3af86 */
    env->gl_set_font_type(env->ud, 3);            /* 0x3af8c */
    env->gl_draw_string(env->ud, "KEY_STR_0", 0x4b, 0x1e, 4); /* 0x3af9a */
    env->gl_set_font_type(env->ud, 2);            /* 0x3afa2 */
    for (i = 0; i < 3; i++) {
        int y = st->cy - 0x71 + i * 0x54;

        env->draw_game_ui_box(env->ud, st->cx - 0xa0, y, 0x140, 0x50,
                              0, 0);              /* 0x3afd2 */
        env->grp_set_color(env->ud, 0xffffff);    /* 0x3afd8 */
        if (st->save_pos[i] != -1)                /* 0x3afe6-ea */
            env->draw_save_slot(env->ud, st->cx, y + 0xc, i); /* 0x3aff6 */
        else
            env->gl_draw_string(env->ud, "Empty", st->cx, y + 0x28,
                                4);               /* 0x3b008 */
    }
    for (i = 0; i < 3; i++) {
        if (i == *st->p_10edf1)                   /* 0x3b026-2a (relectura) */
            env->grp_draw_image(env->ud,
                                *(void **)((uint8_t *)st->base_img + 0x18),
                                st->cx - 0x74, st->cy - 0x2b + i * 0x54,
                                0);               /* 0x3b03a */
    }
    env->draw_cancel_button(env->ud);             /* 0x3b04a */
}
