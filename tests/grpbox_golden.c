/* Golden de grp.c: GRP_FillBox @0x69370 y GRP_DrawBox @0x69468 (jt de
 * modos + helpers 0x68f50/0x68f9e/0x68fd6/0x6906c/0x690c8). Comandos por
 * stdin; dump = pixeles escritos del canvas. El espejo independiente vive
 * en tests/grpbox_test.py. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grp.h"
#include "raster.h"

static char *tok(void)
{
    return strtok(NULL, " \t\r\n");
}

int main(void)
{
    Canvas *vp = canvas_new(48, 32);
    char line[512];
    int i, j;

    if (!vp)
        return 1;
    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "color")) {
            grp_set_color((uint32_t)strtoul(tok(), 0, 0));
        } else if (!strcmp(t, "alpha")) {
            grp_set_alpha(atoi(tok()));
        } else if (!strcmp(t, "fb")) {
            int x = atoi(tok());
            int y = atoi(tok());
            int w = atoi(tok());
            int h = atoi(tok());
            int a = atoi(tok());
            int m = atoi(tok());

            grp_fill_box(vp, x, y, w, h, a, m);
        } else if (!strcmp(t, "db")) {
            int x = atoi(tok());
            int y = atoi(tok());
            int w = atoi(tok());
            int h = atoi(tok());
            int a = atoi(tok());
            int m = atoi(tok());

            grp_draw_box(vp, x, y, w, h, a, m);
        } else if (!strcmp(t, "fbb")) {
            int x = atoi(tok());
            int y = atoi(tok());
            int w = atoi(tok());
            int h = atoi(tok());
            unsigned f = (unsigned)strtoul(tok(), 0, 0);
            unsigned b = (unsigned)strtoul(tok(), 0, 0);
            int a = atoi(tok());
            int m = atoi(tok());

            grp_fill_border_box(vp, x, y, w, h, f, b, a, m);
        } else if (!strcmp(t, "dump")) {
            printf("C %d %d\n", vp->w, vp->h);
            for (j = 0; j < vp->h; j++)
                for (i = 0; i < vp->w; i++) {
                    const uint8_t *p =
                        vp->px + ((size_t)j * vp->w + i) * 4;

                    if (p[3])
                        printf("P %d %d %d %d %d\n", i, j, p[0], p[1],
                               p[2]);
                }
            printf("END\n");
        }
    }
    canvas_free(vp);
    return 0;
}
