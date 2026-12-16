/* Golden de hud_draw_gage (drawGage @0x39d50, ELF). Comandos por stdin:
 *   gage x y w len   -> hud_draw_gage(canvas, x, y, w, len)
 *   dump             -> pixeles escritos
 * El espejo independiente vive en tests/hudgage_test.py. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hud.h"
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
        if (!strcmp(t, "gage")) {
            int x = atoi(tok());
            int y = atoi(tok());
            int w = atoi(tok());
            int len = atoi(tok());

            hud_draw_gage(vp, x, y, w, len);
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
