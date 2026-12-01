/* Golden de popupdraw.c (drawSimplePopup @0x278b8 / drawMutiBoxPopup
 * @0x27910). Driver stdin-driven: el test python compara contra un
 * espejo independiente desde el asm (capstone).
 *
 * Comandos:
 *   setarea <i> <v>    area[i] = v (int)
 *   p2 <v> / p4 <v>    info[0] / info[0x84]
 *   half <v>           retorno scriptado de getStrHalfHeight
 *   simple / mutibox   popupdraw_simple / popupdraw_mutibox
 *   dump               log de hooks (BG/C/S/D/h) + half scriptado
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "popupdraw.h"

static unsigned char area[0x40];
static unsigned char info[0x290];
static int half_ret;
static char logbuf[32][64];
static int nlog;

static void h_bg(const unsigned char *a, const char *label)
{
    (void)a;
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "BG %s", label);
}
static int h_half(const char *text, int max_w)
{
    (void)text;
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "h %d", max_w);
    return half_ret;
}
static void h_p2(int p2)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "C %d", p2);
}
static void h_string(const char *text, int x, int y, int f)
{
    (void)text;
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "S %d %d %d", x, y, f);
}
static void h_text(const char *text, int x, int y, int w, int a, int b,
                   int p4)
{
    (void)text;
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "D %d %d %d %d %d %d",
             x, y, w, a, b, p4);
}
static void h_ui_box(int x, int y, int w, int h, int a4, int a5)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "B %d %d %d %d %d %d",
             x, y, w, h, a4, a5);
}
static void h_ui_width_box(int x, int y, int w, int a4, int a5)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "W %d %d %d %d %d",
             x, y, w, a4, a5);
}
static void h_scale(int n)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "X %d", n);
}
static void h_img_alpha(const char *label, int x, int y, int a4, int a5,
                        int a6, int a7, int a8)
{
    (void)label;
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "A %d %d %d %d %d %d %d",
             x, y, a4, a5, a6, a7, a8);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    char line[256];
    PopupDrawEnv env;

    memset(area, 0, sizeof area);
    memset(info, 0, sizeof info);
    env.info = info;
    env.area = area;
    env.draw_base_bg = h_bg;
    env.str_half_height = h_half;
    env.side_effect_p2 = h_p2;
    env.draw_string = h_string;
    env.draw_text = h_text;
    env.draw_ui_box = h_ui_box;
    env.draw_ui_width_box = h_ui_width_box;
    env.draw_image_alphabet = h_img_alpha;
    env.grp_set_scale = h_scale;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "setarea")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 14)
                memcpy(area + i * 4, &v, 4);
        } else if (!strcmp(t, "p2")) {
            int v = (int)strtol(tok(), 0, 0);
            memcpy(info, &v, 4);
        } else if (!strcmp(t, "p4")) {
            int v = (int)strtol(tok(), 0, 0);
            memcpy(info + 0x84, &v, 4);
        } else if (!strcmp(t, "half")) {
            half_ret = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "basebg")) {
            popupdraw_base_bg(&env, "OK");
        } else if (!strcmp(t, "simple")) {
            popupdraw_simple(&env);
        } else if (!strcmp(t, "mutibox")) {
            popupdraw_mutibox(&env);
        } else if (!strcmp(t, "question")) {
            popupdraw_question(&env);
        } else if (!strcmp(t, "dump")) {
            int i;
            for (i = 0; i < nlog && i < 32; i++)
                printf("%s\n", logbuf[i]);
            nlog = 0;
        }
    }
    return 0;
}
