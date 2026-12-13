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
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "popupdraw.h"

static unsigned char area[0x40];
static unsigned char info[0x290];
static unsigned char mains[0xb0];
static unsigned char tbl[9 * 32];
static const void *imgarr[16];
static int half_ret;
static unsigned char drawflag;
static int keyg, ptype;
static int psa, psb, tickv;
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
static void h_set_type(int t)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "T%d", t);
}
static int h_get_type(void) { return ptype; }
static unsigned char touchrec[0x11];   /* record 0x1066d0 (u97) */
static unsigned char tflag;            /* 0x1066b4 (GOT 0x79248) */
static int targ;                       /* 0x10edf1 (GOT 0x7925c) */
static void h_ani(int x, int y)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0], "N %d %d", x, y);
}
static const unsigned char *h_main(void) { return mains; }
static const unsigned char *h_table(void) { return tbl; }
static const void *const *h_imgarr(void) { return imgarr; }
static void h_gimg(int img, int x, int y, int a3, int a4)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0],
             "G %d %d %d %d %d", img, x, y, a3, a4);
}
static void h_gsub(int x, int y, int a2, int a3, const void *img,
                   int off, int a6, int a7, int a8)
{
    snprintf(logbuf[nlog++ % 32], sizeof logbuf[0],
             "U %d %d %d %d %d %d %d %d %d",
             x, y, a2, a3, (int)(uintptr_t)img, off, a6, a7, a8);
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
    env.grp_draw_image = h_gimg;
    env.grp_draw_subimage = h_gsub;
    env.grp_main = h_main;
    env.grp_anim_table = h_table;
    env.grp_img_array = h_imgarr;
    env.draw_flag = &drawflag;
    env.key_global = &keyg;
    env.get_popup_type = h_get_type;
    env.set_popup_type = h_set_type;
    env.touch_record = touchrec;
    env.touch_key_flag = &tflag;
    env.touch_key_arg = &targ;
    env.screen_a = &psa;
    env.screen_b = &psb;
    env.proc_tick = &tickv;
    env.draw_processing_ani = h_ani;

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
        } else if (!strcmp(t, "flag")) {
            drawflag = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "keyv")) {
            keyg = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "tready")) {
            touchrec[0x10] = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "treci")) {
            int o = (int)strtol(tok(), 0, 0);
            int v = (int)strtol(tok(), 0, 0);
            if (o == 0 || o == 4)
                memcpy(touchrec + o, &v, 4);
        } else if (!strcmp(t, "tflag")) {
            tflag = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "targ")) {
            targ = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "tdump")) {
            printf("tf=%d ta=%d\n", tflag, targ);
        } else if (!strcmp(t, "ptype")) {
            ptype = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "procscr")) {
            psa = (int)strtol(tok(), 0, 0);
            psb = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "tick")) {
            tickv = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "procpop")) {
            char *s = tok();
            int ani = atoi(tok());
            popupdraw_processing(&env, strcmp(s, "--") ? s : 0, ani);
        } else if (!strcmp(t, "base")) {
            printf("rb=%d\n", popupdraw_base(&env));
        } else if (!strcmp(t, "p5")) {
            short v = (short)strtol(tok(), 0, 0);
            memcpy(info + 0x288, &v, 2);
        } else if (!strcmp(t, "mainf")) {
            int o = (int)strtol(tok(), 0, 0);
            int v = (int)strtol(tok(), 0, 0);
            if (o >= 0 && o < 0xb0)
                memcpy(mains + o, &v, 4);
        } else if (!strcmp(t, "tbl")) {
            int i = atoi(tok());
            int b3 = (int)strtol(tok(), 0, 0);
            int b8 = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 32) {
                tbl[i * 9 + 3] = (unsigned char)b3;
                tbl[i * 9 + 8] = (unsigned char)b8;
            }
        } else if (!strcmp(t, "arrp")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 16)
                imgarr[i] = (const void *)(uintptr_t)v;
        } else if (!strcmp(t, "image")) {
            popupdraw_image(&env);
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
