/* uibox.c — popup de pregunta izq/der (ver uibox.h). */
#include "uibox.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

UIBaseBox *uibox_init(void)
{
    return (UIBaseBox *)calloc(1, sizeof(UIBaseBox));
}

void uibox_free(UIBaseBox *m)
{
    free(m);
}

static void ub_log(UIBaseBox *m, const char *fmt, ...)
{
    va_list ap;

    if (m->log_count >= 96)
        return;
    va_start(ap, fmt);
    vsnprintf(m->log[m->log_count % 96], sizeof m->log[0], fmt, ap);
    va_end(ap);
    m->log_count++;
}

/* Division con signo truncando hacia cero (__divsi3 @0x6e9b8) y resto
 * idem (idivmod @0x6ea94): en C99 / y % ya truncan hacia cero. */

/* drawGameUIBaseDialogueBox @0x7131c (Ghidra; ELF 0x6131c), unidad u79.
 * Orden ASM 0x61320..0x61666 (ver uibox.h). */
void ui_dialogue_box(UIBaseBox *m, int x, int y, int w, int h,
                     const void *img, const int *p6, int p7, int p8)
{
    int f;
    int iw, ih;
    int q1, r1, q2, r2;
    int i;

    if (!p6)
        return;
    f = (int)(signed char)p6[8];
    iw = w - p6[4] * 2;
    ih = h - p6[5] * 2;

    if (m->grp_set_alpha)
        m->grp_set_alpha(p6[9]);
    m->last_alpha = p6[9];
    if (m->grp_draw_subimage) {
        m->grp_draw_subimage(x, y, p6[4], p6[5], img, p6[0], p6[1], 0, f);
        m->draw_count++;
    }
    ub_log(m, "S %d %d %d %d %d %d 0 %d", x, y, p6[4], p6[5], p6[0],
           p6[1], f);

    if (m->grp_set_alpha)
        m->grp_set_alpha(p6[9]);
    m->last_alpha = p6[9];
    if (m->grp_draw_subimage) {
        m->grp_draw_subimage(x + w, y, p6[4], p6[5], img,
                             p6[0] + p6[2] - p6[4], p6[1], 2, f);
        m->draw_count++;
    }
    ub_log(m, "S %d %d %d %d %d %d 2 %d", x + w, y, p6[4], p6[5],
           p6[0] + p6[2] - p6[4], p6[1], f);

    if (m->grp_set_alpha)
        m->grp_set_alpha(p6[9]);
    m->last_alpha = p6[9];
    if (m->grp_draw_subimage) {
        m->grp_draw_subimage(x, y + h, p6[4], p6[5], img, p6[0],
                             p6[1] + p6[3] - p6[5], 6, f);
        m->draw_count++;
    }
    ub_log(m, "S %d %d %d %d %d %d 6 %d", x, y + h, p6[4], p6[5], p6[0],
           p6[1] + p6[3] - p6[5], f);

    if (m->grp_set_alpha)
        m->grp_set_alpha(p6[9]);
    m->last_alpha = p6[9];
    if (m->grp_draw_subimage) {
        m->grp_draw_subimage(x + w, y + h, p6[4], p6[5], img,
                             p6[0] + p6[2] - p6[4],
                             p6[1] + p6[3] - p6[5], 8, f);
        m->draw_count++;
    }
    ub_log(m, "S %d %d %d %d %d %d 8 %d", x + w, y + h, p6[4], p6[5],
           p6[0] + p6[2] - p6[4], p6[1] + p6[3] - p6[5], f);

    if (f == 0) {
        if (m->grp_set_color) {
            m->grp_set_color((uint32_t)p6[10]);
            m->set_color_count++;
        }
        ub_log(m, "C %d", p6[10]);
        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_fill_box) {
            m->grp_fill_box(x + p6[4], y + p6[5], iw, ih, 0, 0);
            m->fill_count++;
        }
        ub_log(m, "F %d %d %d %d 0 0", x + p6[4], y + p6[5], iw, ih);
        if (p8 > 0) {
            if (m->grp_set_color) {
                m->grp_set_color(UIBOX_COLOR_SPEAKER);
                m->set_color_count++;
            }
            ub_log(m, "C %u", (unsigned)UIBOX_COLOR_SPEAKER);
            if (m->grp_set_alpha)
                m->grp_set_alpha(p6[9]);
            m->last_alpha = p6[9];
            if (m->grp_fill_box) {
                m->grp_fill_box(p7, y + h - p6[5], 0x17, 0x14, 0, 0);
                m->fill_count++;
            }
            ub_log(m, "F %d %d 23 20 0 0", p7, y + h - p6[5]);
        }
    }

    q1 = iw / p6[6];
    for (i = 0; i < q1; i++) {
        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x + p6[4] + i * p6[6], y, p6[6], p6[5],
                                 img, p6[4] + p6[0], p6[1], 0, f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d %d %d %d %d 0 %d", x + p6[4] + i * p6[6], y,
               p6[6], p6[5], p6[4] + p6[0], p6[1], f);
    }
    r1 = iw % p6[6];
    for (i = 0; i < r1; i++) {
        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x + p6[4] + q1 * p6[6] + i, y, 1, p6[5],
                                 img, p6[4] + p6[0], p6[1], 0, f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d 1 %d %d %d 0 %d",
               x + p6[4] + q1 * p6[6] + i, y, p6[5], p6[4] + p6[0],
               p6[1], f);
    }
    for (i = 0; i < iw; i++) {
        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x + p6[4] + i, y + h - p6[5], 1, p6[5],
                                 img, p6[4] + p6[0],
                                 p6[1] + p6[3] - p6[5], 0, f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d 1 %d %d %d 0 %d", x + p6[4] + i,
               y + h - p6[5], p6[5], p6[4] + p6[0],
               p6[1] + p6[3] - p6[5], f);
    }

    q2 = ih / p6[7];
    for (i = 0; i < q2; i++) {
        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x, y + p6[5] + i * p6[7], p6[4], p6[7],
                                 img, p6[0], p6[5] + p6[1], 0, f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d %d %d %d %d 0 %d", x, y + p6[5] + i * p6[7],
               p6[4], p6[7], p6[0], p6[5] + p6[1], f);

        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x + w - p6[4], y + p6[5] + i * p6[7],
                                 p6[4], p6[7], img,
                                 p6[0] + p6[2] - p6[4], p6[1] + p6[5], 0,
                                 f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d %d %d %d %d 0 %d", x + w - p6[4],
               y + p6[5] + i * p6[7], p6[4], p6[7],
               p6[0] + p6[2] - p6[4], p6[1] + p6[5], f);
    }
    r2 = ih % p6[7];
    for (i = 0; i < r2; i++) {
        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x, y + p6[5] + q2 * p6[7] + i, p6[4], 1,
                                 img, p6[0], p6[5] + p6[1], 0, f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d %d 1 %d %d 0 %d", x,
               y + p6[5] + q2 * p6[7] + i, p6[4], p6[0], p6[5] + p6[1],
               f);

        if (m->grp_set_alpha)
            m->grp_set_alpha(p6[9]);
        m->last_alpha = p6[9];
        if (m->grp_draw_subimage) {
            m->grp_draw_subimage(x + w - p6[4],
                                 y + p6[5] + q2 * p6[7] + i, p6[4], 1,
                                 img, p6[0] + p6[2] - p6[4],
                                 p6[1] + p6[5], 0, f);
            m->draw_count++;
        }
        ub_log(m, "S %d %d %d 1 %d %d 0 %d", x + w - p6[4],
               y + p6[5] + q2 * p6[7] + i, p6[4],
               p6[0] + p6[2] - p6[4], p6[1] + p6[5], f);
    }
}

/* drawGameUIMapBox @0x71a98 (Ghidra; ELF 0x61a98), unidad u80. Orden ASM
 * 0x61a98..0x61ae2 (ver uibox.h). */
void ui_map_box(UIBaseBox *m, int x, int y, int w, int h, int alpha)
{
    if (m->grp_set_color) {
        m->grp_set_color(UIBOX_MAPBOX_BORDER);
        m->set_color_count++;
    }
    ub_log(m, "C %u", (unsigned)UIBOX_MAPBOX_BORDER);
    if (m->grp_set_alpha)
        m->grp_set_alpha(alpha);
    m->last_alpha = alpha;
    if (m->grp_fill_box) {
        m->grp_fill_box(x, y, w, h, 0, 2);
        m->fill_count++;
    }
    ub_log(m, "F %d %d %d %d 0 2", x, y, w, h);

    if (m->grp_set_color) {
        m->grp_set_color(UIBOX_MAPBOX_FRAME);
        m->set_color_count++;
    }
    ub_log(m, "C %u", (unsigned)UIBOX_MAPBOX_FRAME);
    if (m->grp_set_alpha)
        m->grp_set_alpha(alpha);
    m->last_alpha = alpha;
    if (m->grp_draw_box) {
        m->grp_draw_box(x + 1, y + 1, w - 2, h - 2, 0, 1);
        m->box_count++;
    }
    ub_log(m, "D %d %d %d %d 0 1", x + 1, y + 1, w - 2, h - 2);
}

/* drawMapBox @0x492ec (Ghidra; ELF 0x392ec), unidad u81. Orden ASM
 * 0x392ec..0x39316 (ver uibox.h). */
void map_box(UIBaseBox *m, int x, int y, int w, int h)
{
    if (m->grp_set_color) {
        m->grp_set_color(UIBOX_MAPBOX_FILL);
        m->set_color_count++;
    }
    ub_log(m, "C %u", (unsigned)UIBOX_MAPBOX_FILL);
    if (m->grp_fill_box) {
        m->grp_fill_box(x + 0xb, y + 0xb, w - 0x16, h - 0x16, 0, 0);
        m->fill_count++;
    }
    ub_log(m, "F %d %d %d %d 0 0", x + 0xb, y + 0xb, w - 0x16, h - 0x16);
}
