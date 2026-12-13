/* Golden de uibox.c (drawGameUIBaseDialogueBox @0x6131c, ELF). Driver
 * stdin-driven: el test python compara el log de hooks contra un espejo
 * independiente (semantica del asm).
 *
 * Comandos:
 *   p6 <i> <v>        p6[i] (11 ints: 0..10)
 *   box <x> <y> <w> <h> <p7> <p8>  args del draw
 *   draw              ui_dialogue_box
 *   dump              contadores + log completo
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "uibox.h"

static int p6[11];
static UIBaseBox env;
static UIBaseBox *m = &env;

static void h_alpha(int a) { m->last_alpha = a; }
static void h_color(unsigned c)
{
    printf("C %u\n", c);
}
static void h_ds(int x, int y, int w, int h, const void *img, int sx,
                 int sy, int align, int flag)
{
    (void)img;
    printf("S %d %d %d %d %d %d %d %d\n", x, y, w, h, sx, sy, align,
           flag);
}
static void h_fb(int x, int y, int w, int h, int align, int mode)
{
    printf("F %d %d %d %d %d %d\n", x, y, w, h, align, mode);
}
static void h_db(int x, int y, int w, int h, int align, int mode)
{
    printf("D %d %d %d %d %d %d\n", x, y, w, h, align, mode);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static void dump(void)
{
    int i;

    printf("counts %d %d %d %d %d\n", m->draw_count, m->fill_count,
           m->box_count, m->set_color_count, m->last_alpha);
    printf("log %d", m->log_count);
    for (i = 0; i < m->log_count; i++)
        printf("|%s", m->log[i]);
    printf("\n");
}

int main(void)
{
    char line[512];

    memset(m, 0, sizeof *m);
    m->grp_set_alpha = h_alpha;
    m->grp_set_color = h_color;
    m->grp_draw_subimage = h_ds;
    m->grp_fill_box = h_fb;
    m->grp_draw_box = h_db;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "p6")) {
            char *is = tok();
            char *vs = tok();

            p6[(int)strtol(is, 0, 0)] = (int)strtol(vs, 0, 0);
        } else if (!strcmp(t, "box")) {
            int x = atoi(tok());
            int y = atoi(tok());
            int w = atoi(tok());
            int h = atoi(tok());
            int p7 = atoi(tok());
            int p8 = atoi(tok());

            ui_dialogue_box(m, x, y, w, h, (const void *)1, p6, p7, p8);
        } else if (!strcmp(t, "mapbox")) {
            int a1 = atoi(tok());
            int a2 = atoi(tok());
            int a3 = atoi(tok());
            int a4 = atoi(tok());
            int a5 = (int)strtol(tok(), 0, 0);

            ui_map_box(m, a1, a2, a3, a4, a5);
        } else if (!strcmp(t, "fillbox")) {
            int a1 = atoi(tok());
            int a2 = atoi(tok());
            int a3 = atoi(tok());
            int a4 = atoi(tok());

            map_box(m, a1, a2, a3, a4);
        } else if (!strcmp(t, "draw")) {
            ui_dialogue_box(m, 0, 0, 0, 0, (const void *)1, p6, 0, 0);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
