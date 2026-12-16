/* Golden de drawImageNumber @0x6084c (0x7084c, 320 B): port kill.c
 * (kill_draw_image_number) sobre grp.c real. Comandos por stdin; dump =
 * pixeles del canvas. El espejo independiente vive en killnum_test.py
 * (semantica asm: contador 0x6bc90, jt uqi 0x60888, idivmod 0x6ea94,
 * GRP_DrawSubImageEX 0x69668 -> GL_DrawSubImageEX 0x6dd00).
 * Atlas: una tira por estilo, paso uniforme 210 px (max celda 21), a4=210
 * y a5=h en todos los escenarios; sx = digit*celda. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grp.h"
#include "kill.h"
#include "raster.h"

#define STRIDE 210
#define MAXH 20

static char *tok(void)
{
    return strtok(NULL, " \t\r\n");
}

static uint8_t *atlas_new(int cw, int h)
{
    int d, u, v;
    uint8_t *img = calloc((size_t)STRIDE * MAXH, 4);

    if (!img)
        return NULL;
    for (d = 0; d < 10; d++)
        for (v = 0; v < h; v++)
            for (u = 0; u < cw; u++) {
                uint8_t *p = img + ((size_t)v * STRIDE + d * cw + u) * 4;
                int a = ((u + v + d) % 16 == 0) ? 0 : 128 + (u * 3 + v) % 64;

                p[0] = (uint8_t)((d * 25 + u * 7 + v * 3) % 256);
                p[1] = (uint8_t)((d * 11 + v * 5) % 256);
                p[2] = (uint8_t)((u * 13) % 256);
                p[3] = (uint8_t)a;
            }
    return img;
}

int main(void)
{
    Canvas *vp = canvas_new(220, 90);
    const unsigned char *tbl_a[16];
    const unsigned char *tbl_b[16];
    uint8_t *atl[6];
    char line[512];

    if (!vp)
        return 1;
    memset(tbl_a, 0, sizeof tbl_a);
    memset(tbl_b, 0, sizeof tbl_b);
    atl[0] = atlas_new(8, 9);    /* estilo 0 -> tbl_a[0x3c>>2] */
    atl[1] = atlas_new(14, 17);  /* estilo 3 -> tbl_b[4>>2] */
    atl[2] = atlas_new(21, 20);  /* estilo 6 -> tbl_b[8>>2] */
    atl[3] = atlas_new(4, 7);    /* estilo 5 -> tbl_b[0x30>>2] */
    atl[4] = atlas_new(5, 7);    /* estilo 7 -> tbl_b[0x2c>>2] */
    atl[5] = atlas_new(6, 7);    /* estilo 8 -> tbl_b[0x28>>2] */
    tbl_a[0x3c >> 2] = atl[0];
    tbl_b[4 >> 2] = atl[1];
    tbl_b[8 >> 2] = atl[2];
    tbl_b[0x30 >> 2] = atl[3];
    tbl_b[0x2c >> 2] = atl[4];
    tbl_b[0x28 >> 2] = atl[5];

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "draw")) {
            int num = atoi(tok());
            int x = atoi(tok());
            int y = atoi(tok());
            int a3 = atoi(tok());
            int a4 = atoi(tok());
            int a5 = atoi(tok());
            int style = atoi(tok());
            int spacing = atoi(tok());
            int scale = atoi(tok());
            int alpha = atoi(tok());

            kill_draw_image_number(vp, tbl_a, tbl_b, num, x, y, a3, a4, a5,
                                   style, spacing, scale, alpha);
        } else if (!strcmp(t, "dump")) {
            int i, j;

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
    for (int k = 0; k < 6; k++)
        free(atl[k]);
    return 0;
}
