/* selecthero.c — seleccion de personaje (estado 0x17 de gameMenuStatus).
 * Ver selecthero.h para el desglose 1:1 con direcciones del binario. */
#include "selecthero.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "atlas.h"
#include "audio.h"
#include "grp.h"
#include "strtable.h"

/* heroSel @0x10e998 (GOT 0x796ac), dialogImgNumber, tmpHeroUnit y los
 * contadores de pantalla (SCRWIDTH 0x1ec190, CX 0x1ec188, CY 0x1ec184)
 * viven en rayapp/Canvas; el canvas dinamico de menus da SCRWIDTH=vp->w,
 * SCRHEIGHT=vp->h=320, CX=vp->w/2, CY=vp->h/2. */

struct SelectHero {
    const char *root;            /* assets_root (para dialogHead) */

    uint8_t *base0;              /* base_imgs[0] @0x11c7b4: skins de cajas */
    int base0_w, base0_h;
    uint8_t *base1;              /* skin 9-slice de drawGameUIBox */
    int base1_w, base1_h;
    uint8_t *dots;               /* base_4 18x6: 2 mitades de 6x6 */
    int dots_w, dots_h;
    uint8_t *arr_l;              /* base_38 22x20 */
    int arr_l_w, arr_l_h;
    uint8_t *arr_r;              /* base_39 22x20 */
    int arr_r_w, arr_r_h;
    uint8_t *overlay;            /* base_49 480x320 (vineta negra) */
    int overlay_w, overlay_h;
    int edge_l, edge_r;          /* alpha medio de las columnas del borde */
    uint8_t *head;               /* dialogHeadImg (dialogHead_<n>.png) */
    int head_w, head_h;

    int w, h;                    /* canvas real (para touch, como mainmenu) */

    unsigned frame_ac;           /* u16@0xac del tmpHeroUnit (addNewUnit lo
                                  * deja a 0; updateUnitActionCount @0x68ecc
                                  * lo incrementa cada frame y drawUnit hace
                                  * frame % bloque del estado). */
};

/* closePointToRect @0x32fac: 1 si (px,py) dentro de (x,y,w,h) inclusive. */
static int close_point_to_rect(int px, int py, int x, int y, int w, int h)
{
    return x <= px && px <= x + w && y <= py && py <= y + h;
}

/* loadDialogHeadImg @0x5a0b8 con dialogImgNumber=sel: sprintf
 * "dialogHead/dialogHead_%d.png" + createImage (freeDialogHeadImg antes). */
static void load_dialog_head(SelectHero *m, int sel)
{
    char p[512];
    free(m->head);
    m->head = NULL;
    snprintf(p, sizeof p, "%s/dialogHead/dialogHead_%d.png", m->root, sel);
    m->head = image_load_png(p, &m->head_w, &m->head_h);
}

void selecthero_enter(SelectHero *m, int *sel)
{
    /* setGameStatusGameMenu case 0x17 @ELF 0x2a0b8: heroSel=0,
     * dialogImgNumber=0, loadDialogHeadImg(); addNewUnit(0*6,0) lo hace
     * rayapp (paperdoll). */
    *sel = 0;
    m->frame_ac = 0;   /* unidad nueva: addNewUnit deja el contador a 0 */
    load_dialog_head(m, 0);
}

/* cambio de heroe por flecha (LAB_0004a840 de selectHeroTouch / rama de
 * flechas de selectWeaponKey): dialogImgNumber=sel + loadDialogHeadImg.
 * El deleteUnit/addNewUnit del unit preview lo hace rayapp. */
static int change_sel(SelectHero *m, int *sel, int v)
{
    *sel = v;
    load_dialog_head(m, *sel);
    return SELH_CHANGED;
}

int selecthero_touch(SelectHero *m, Audio *audio, int tx, int ty,
                     int *sel)
{
    int cy = m->h / 2;

    /* flecha der (SCRWIDTH-0x4b, CY+0x32, 0x28, 0x28) */
    if (close_point_to_rect(tx, ty, m->w - 0x4b, cy + 0x32, 0x28, 0x28)) {
        int v = (*sel == 2) ? 0 : *sel + 1;
        return change_sel(m, sel, v);
    }
    /* flecha izq (SCRWIDTH-0xf5, CY+0x32, 0x28, 0x28) */
    if (close_point_to_rect(tx, ty, m->w - 0xf5, cy + 0x32, 0x28, 0x28)) {
        int v = (*sel == 0) ? 2 : *sel - 1;
        return change_sel(m, sel, v);
    }
    /* confirm (SCRWIDTH-0xf0, CY+0x6e, 200, 0x20): dialogImgNumber=0 +
     * freeDialogHeadImg + deleteUnit + selectUnitId=sel + setLoadType(1);
     * sin SFX (el teclado si: selectWeaponKey play(0x1b)). */
    if (close_point_to_rect(tx, ty, m->w - 0xf0, cy + 0x6e, 200, 0x20)) {
        free(m->head);
        m->head = NULL;
        return SELH_CONFIRM;
    }
    /* cancel (SCRWIDTH-0x1f, 0, 0x1f, 0x1f): liberar + estado 8 + play(0x1c) */
    if (close_point_to_rect(tx, ty, m->w - 0x1f, 0, 0x1f, 0x1f)) {
        free(m->head);
        m->head = NULL;
        audio_play_sfx(audio, 0x1c);             /* play(0x1c,0) */
        return SELH_CANCEL;
    }
    return SELH_NONE;
}

int selecthero_key(SelectHero *m, Audio *audio, int key, int *sel)
{
    switch (key) {
    case -3:                                     /* izq (o keypad 0x34) */
    case 0x34:
        return change_sel(m, sel, (*sel == 0) ? 2 : *sel - 1);
    case -4:                                     /* der (o keypad 0x36) */
    case 0x36:
        return change_sel(m, sel, (*sel == 2) ? 0 : *sel + 1);
    case -5:                                     /* confirmar (o 0x35) */
    case 0x35:
        free(m->head);
        m->head = NULL;
        audio_play_sfx(audio, 0x1b);             /* play(0x1b,0) */
        return SELH_CONFIRM;
    case -0x10:                                  /* cancel (o 0x30) */
    case 0x30:
        free(m->head);
        m->head = NULL;
        audio_play_sfx(audio, 0x1c);
        return SELH_CANCEL;
    default:
        return SELH_NONE;
    }
}

/* drawSimpleText @0x622ac -> GL_DrawMultiString @0x7c4f4 con ancho 0xb4 y
 * max 5 lineas: el wrap lo hace el render de texto de Android (textura
 * pre-renderizada). Sustitucion documentada: corte por palabras a 30
 * caracteres (0xb4 / 6 px de avance de la fuente 5x7) y 5 lineas. */
static void push_wrapped(UiTextList *text, const char *s, int x, int y,
                         uint32_t color)
{
    char line[64];
    int start = 0, i = 0, lines = 0;

    while (s[start] && lines < 5) {
        int cut = -1, last = start;
        for (i = start; i - start < 30 && s[i]; i++) {
            if (s[i] == ' ')
                cut = i;
            last = i;
        }
        if (!s[i]) {
            cut = (int)strlen(s);
        } else if (cut <= start) {
            cut = i;                    /* palabra mas larga que la linea */
        }
        if (cut - start >= (int)sizeof line)
            cut = start + (int)sizeof line - 1;
        memcpy(line, s + start, (size_t)(cut - start));
        line[cut - start] = 0;
        uitext_push(text, line, x, y + lines * 10, 0, color);
        lines++;
        start = cut;
        while (s[start] == ' ')
            start++;
        (void)last;
    }
}

void selecthero_paint(SelectHero *m, Canvas *vp, UiTextList *text, int sel,
                      const Paperdoll *pd)
{
    int sw = vp->w, cy = vp->h / 2;
    const char *s;

    m->w = vp->w;   /* para selecthero_touch (canvas dinamico) */
    m->h = vp->h;

    /* 1. retrato anclado abajo-izquierda (GRP_DrawImage align 6). */
    if (m->head)
        grp_draw_image_ex(vp, m->head, m->head_w, m->head_h, 0, vp->h, 6);

    /* 2. drawDarkBackground @0x501b4: base_49 centrado (CX,CY) align 4.
     * Adaptacion documentada: en canvas mas ancho que 480 las franjas
     * laterales se rellenan con negro al alpha medio de la columna del
     * borde de base_49 (la imagen es negra pura con vineta de alpha). */
    if (m->overlay) {
        grp_draw_image_ex(vp, m->overlay, m->overlay_w, m->overlay_h,
                          sw / 2, cy, 4);
        if (vp->w > m->overlay_w) {
            int gap = (vp->w - m->overlay_w) / 2;
            if (m->edge_l > 0) {
                grp_set_color(0);
                grp_set_alpha(m->edge_l);
                grp_fill_box(vp, 0, 0, gap + 1, vp->h, 0, 0);
            }
            if (m->edge_r > 0) {
                grp_set_color(0);
                grp_set_alpha(m->edge_r);
                grp_fill_box(vp, vp->w - gap - 1, 0, gap + 1, vp->h, 0, 0);
            }
        }
    }

    /* 3. caja titulo caso 0x11 (0, 0x14, 0xd2). */
    grp_ui_width_box_case(vp, m->base0, m->base0_w, m->base0_h, 0, 0x14,
                          0xd2, 0x11);

    /* 4. titulo CHARACTER (KEY_STR_5) en (0x69, 0x1e) align 4. */
    grp_set_color(0x94a6c4);
    s = strtable_get(5);
    if (s)
        uitext_push(text, s, 0x69, 0x1e, 4, 0x94a6c4);

    /* 5. panel derecho: drawGameUIBox(SCRWIDTH-0xfa, CY-0x64, 0xdc, 200,0,0). */
    grp_ui_box(vp, m->base1, m->base1_w, m->base1_h, sw - 0xfa, cy - 0x64,
               0xdc, 200, 0, 0x040f1f, 0xcc);

    /* 6. nombre (KEY_STR_261+sel) via drawThickString @0x61e82: 2 draws
     * (x+1 y x) para el grosor. */
    s = strtable_get(261 + sel);
    if (s) {
        uitext_push(text, s, sw - 0x8c + 1, cy - 0x4b, 4, 0xef7d6b);
        uitext_push(text, s, sw - 0x8c, cy - 0x4b, 4, 0xef7d6b);
    }

    /* 7. preview paperdoll (drawUnit con tmpHeroUnit) top-left. El frame es
     * el del contador de unidad 1:1: updateUnitActionCount @0x68ecc
     * incrementa u16@0xac cada frame y drawUnit usa frame % bloque
     * (paperdoll_block_frames) -> animacion de idle en bucle. */
    if (pd) {
        int nf = paperdoll_block_frames(pd, STATE_IDLE, 0);
        int fi = (nf > 0) ? (int)(m->frame_ac % (unsigned)nf) : 0;
        paperdoll_draw_frame(pd, STATE_IDLE, 0, fi, vp, sw - 0x8c, cy - 0x14);
        m->frame_ac++;
    }

    /* 8. descripcion HERO_0..2 con wrap 0xb4 px, 5 lineas, 0xceb67b. */
    s = strtable_get_hero_feature(sel);
    if (s)
        push_wrapped(text, s, sw - 0xe6, cy - 0xa, 0xceb67b);

    /* 9. flechas izq/der. */
    if (m->arr_l)
        grp_draw_image_ex(vp, m->arr_l, m->arr_l_w, m->arr_l_h,
                          sw - 0xe1, cy + 0x46, 4);
    if (m->arr_r)
        grp_draw_image_ex(vp, m->arr_r, m->arr_r_w, m->arr_r_h,
                          sw - 0x37, cy + 0x46, 4);

    /* 10. dots: mitad izq (sx=0) activa, mitad der (sx=6) inactiva. */
    if (m->dots) {
        for (int i = 0; i < 3; i++) {
            grp_draw_subimage(vp, m->dots, m->dots_w, m->dots_h,
                              sw - 0xa4 + i * 0xf, cy + 0x46, 6, 6,
                              (sel == i) ? 0 : 6, 0, 4);
        }
    }

    /* 11. boton Select (skin caso 0xf). */
    grp_ui_width_box_case(vp, m->base0, m->base0_w, m->base0_h, sw - 0xf0,
                          cy + 0x6e, 200, 0xf);

    /* 12. "Select" (KEY_STR_6) en (SCRWIDTH-0x8c, CY+0x7e) align 4. */
    grp_set_color(0xded7de);
    s = strtable_get(6);
    if (s)
        uitext_push(text, s, sw - 0x8c, cy + 0x7e, 4, 0xded7de);

    /* drawCancelButton @0x60bdc: touch-only (omitido en PC, ver
     * selecthero.h). */
}

SelectHero *selecthero_init(const char *assets_root)
{
    SelectHero *m = calloc(1, sizeof *m);
    char p[512];

    m->root = assets_root;
    snprintf(p, sizeof p, "%s/img/base/base_0.png", assets_root);
    m->base0 = image_load_png(p, &m->base0_w, &m->base0_h);
    snprintf(p, sizeof p, "%s/img/base/base_1.png", assets_root);
    m->base1 = image_load_png(p, &m->base1_w, &m->base1_h);
    snprintf(p, sizeof p, "%s/img/base/base_4.png", assets_root);
    m->dots = image_load_png(p, &m->dots_w, &m->dots_h);
    snprintf(p, sizeof p, "%s/img/base/base_38.png", assets_root);
    m->arr_l = image_load_png(p, &m->arr_l_w, &m->arr_l_h);
    snprintf(p, sizeof p, "%s/img/base/base_39.png", assets_root);
    m->arr_r = image_load_png(p, &m->arr_r_w, &m->arr_r_h);
    snprintf(p, sizeof p, "%s/img/base/base_49.png", assets_root);
    m->overlay = image_load_png(p, &m->overlay_w, &m->overlay_h);
    if (m->overlay) {
        long sl = 0, sr = 0;
        for (int y = 0; y < m->overlay_h; y++) {
            sl += m->overlay[((size_t)y * m->overlay_w) * 4 + 3];
            sr += m->overlay[((size_t)y * m->overlay_w + m->overlay_w - 1)
                             * 4 + 3];
        }
        m->edge_l = (int)(sl / m->overlay_h);
        m->edge_r = (int)(sr / m->overlay_h);
    }
    return m;
}

void selecthero_free(SelectHero *m)
{
    if (!m)
        return;
    free(m->base0);
    free(m->base1);
    free(m->dots);
    free(m->arr_l);
    free(m->arr_r);
    free(m->overlay);
    free(m->head);
    free(m);
}
