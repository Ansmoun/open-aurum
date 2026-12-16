/* Golden de drawGameUIBaseWidthBox @0x61208 (u311, re-trazado): el port
 * grp_ui_width_box (skin duro caso 0xf: edge 0x1b, slice 0x20, tile 7,
 * src (0,0), alpha 255). Verifica la geometria del asm sobre un skin
 * sintetico 100x56: borde izq src(0,0,0x1b,0x20), borde der
 * src(0x3c-0x1b,0), tiles medios w=7 src(0x1b,0), restos 1px src(0x1b,0). */
#include <stdio.h>
#include <string.h>

#include "grp.h"
#include "raster.h"

#define SW 100
#define SH 56

static unsigned char skin[SW * SH * 4];
static Canvas *vp;

static void build_skin(void)
{
    int i, j;

    for (j = 0; j < SH; j++)
        for (i = 0; i < SW; i++) {
            unsigned char *p = skin + ((size_t)j * SW + i) * 4;
            p[0] = (unsigned char)(0x10 + i);
            p[1] = (unsigned char)(0x20 + j);
            p[2] = (unsigned char)(i ^ j);
            p[3] = 0xff;
        }
}

static unsigned painted, checksum;

static void scan(void)
{
    int i, j;

    painted = 0;
    checksum = 0;
    for (j = 0; j < vp->h; j++)
        for (i = 0; i < vp->w; i++) {
            const unsigned char *p = vp->px + ((size_t)j * vp->w + i) * 4;
            if (p[3] != 0) {
                painted++;
                checksum += (unsigned)(i * 31 + j * 7 + p[0] + p[1] + p[2]);
            }
        }
}

int main(void)
{
    vp = canvas_new(120, 40);
    if (!vp)
        return 1;
    build_skin();
    memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
    grp_ui_width_box(vp, skin, SW, SH, 5, 1, 100);
    scan();
    printf("painted %u checksum %u\n", painted, checksum);
    /* muestras: izq (5,1) src(0,0); der (78,1) src(0x21,0); medio
     * (32,1) src(0x1b,0); resto (74,1) src(0x1b,0); fuera (104,1). */
    printf("%02x %02x %02x %02x %02x\n",
           vp->px[((size_t)1 * 120 + 5) * 4],
           vp->px[((size_t)1 * 120 + 78) * 4],
           vp->px[((size_t)1 * 120 + 32) * 4],
           vp->px[((size_t)1 * 120 + 74) * 4],
           vp->px[((size_t)1 * 120 + 104) * 4]);
    return 0;
}
