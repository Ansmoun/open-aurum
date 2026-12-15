/* Golden de screenfx.c (setScreenEffect @0x67904, getScreenEffect
 * @0x67924, updateScreenEffect @0x67930, drawBackScreenEffect
 * @0x679ac, drawFrontScreenEffect @0x67a04, updateShake @0x48fa8 —
 * ELF). Driver stdin-driven: el test python compara el log de hooks
 * contra un espejo independiente (semantica del asm).
 *
 * Comandos:
 *   set <tipo> <modo> <color> <nivel> <duracion>  screenfx_set
 *   update          screenfx_update
 *   drawback        screenfx_draw_back
 *   drawfront       screenfx_draw_front
 *   shake           screenfx_update_shake
 *   st <i> <v>      st[i] = v (poke directo del estado)
 *   wh <w> <h>      valores de *g_screen_w / *g_screen_h
 *   trig <v>        shake_trig = v (u8)
 *   flag <v>        shake_flag = v (u8)
 *   cnt <v>         shake_cnt = v (u16)
 *   dump            estado completo + contadores
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "screenfx.h"

static ScreenFx env;
static ScreenFx *m = &env;

static int screen_w_val;
static int screen_h_val;

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static int h_get16(void)
{
    printf("G16 %d\n", 0x1234);
    return 0x1234;
}

static void h_set16(int c)
{
    printf("S16 %d\n", c);
}

static void h_color(unsigned c)
{
    printf("C %u\n", c);
}

static void h_alpha(int a)
{
    printf("A %d\n", a);
}

static void h_fill(int x, int y, int w, int h, int align, int mode)
{
    printf("F %d %d %d %d %d %d\n", x, y, w, h, align, mode);
}

static void dump(void)
{
    int i;

    printf("st");
    for (i = 0; i < 6; i++)
        printf(" %d", m->st[i]);
    printf("\n");
    printf("reset %d %d\n", m->reset_a, m->reset_b);
    printf("shake %d %d %d\n", m->shake_cnt, m->shake_flag,
           m->shake_trig);
    printf("counts %d %d %d %d %d\n", m->get16_count, m->set16_count,
           m->color_count, m->alpha_count, m->fill_count);
}

int main(void)
{
    char line[512];

    memset(m, 0, sizeof *m);
    m->grp_get16bitcolor = h_get16;
    m->grp_set16bitcolor = h_set16;
    m->grp_set_color = h_color;
    m->grp_set_alpha = h_alpha;
    m->grp_fill_box = h_fill;
    m->g_screen_w = &screen_w_val;
    m->g_screen_h = &screen_h_val;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "set")) {
            int tipo = atoi(tok());
            int modo = (int)strtol(tok(), 0, 0);
            int color = (int)strtol(tok(), 0, 0);
            int nivel = (int)strtol(tok(), 0, 0);
            int dur = atoi(tok());

            screenfx_set(m, tipo, modo, color, nivel, dur);
        } else if (!strcmp(t, "update")) {
            screenfx_update(m);
        } else if (!strcmp(t, "drawback")) {
            screenfx_draw_back(m);
        } else if (!strcmp(t, "drawfront")) {
            screenfx_draw_front(m);
        } else if (!strcmp(t, "shake")) {
            screenfx_update_shake(m);
        } else if (!strcmp(t, "st")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);

            m->st[i] = v;
        } else if (!strcmp(t, "wh")) {
            screen_w_val = atoi(tok());
            screen_h_val = atoi(tok());
        } else if (!strcmp(t, "trig")) {
            m->shake_trig = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "flag")) {
            m->shake_flag = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "cnt")) {
            m->shake_cnt = (unsigned short)atoi(tok());
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
