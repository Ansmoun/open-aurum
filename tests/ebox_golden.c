/* Golden de drawGameUIBase4EdgeBox @0x60ea8 (u312, re-trazado): el port
 * grp_ui_box (skin base_1 30x30, edge=slice=10, tile=10, strip=0x1e).
 * Verifica la geometria del asm sobre un skin sintetico 60x60 con
 * esquinas, fill, tiras top/bottom e izq/der (pares), restos 1px y
 * muestras puntuales. */
#include <stdio.h>
#include <string.h>

#include "grp.h"
#include "raster.h"

#define SW 60
#define SH 60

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

int main(void)
{
    unsigned painted = 0, checksum = 0;
    int i, j;

    vp = canvas_new(80, 60);
    if (!vp)
        return 1;
    build_skin();
    memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
    grp_ui_box(vp, skin, SW, SH, 3, 2, 53, 44, 0, 0x040f1f, 0xff);
    for (j = 0; j < vp->h; j++)
        for (i = 0; i < vp->w; i++) {
            const unsigned char *p = vp->px + ((size_t)j * vp->w + i) * 4;
            if (p[3] != 0) {
                painted++;
                checksum += (unsigned)(i * 31 + j * 7 + p[0] + p[1] + p[2]);
            }
        }
    printf("painted %u checksum %u\n", painted, checksum);
    /* muestras: TL (3,2) src(0,0); TR (46,2) src(0x14,0) (align 2 del
     * binario desplaza x-=w); BL (3,36) src(0,0x14) (align 6 y-=h);
     * BR (46,36) src(0x14,0x14) (align 8); fill (20,20); tira izq (3,32). */
    printf("%02x %02x %02x %02x %02x %02x\n",
           vp->px[((size_t)2 * 80 + 3) * 4],
           vp->px[((size_t)2 * 80 + 46) * 4],
           vp->px[((size_t)36 * 80 + 3) * 4],
           vp->px[((size_t)36 * 80 + 46) * 4],
           vp->px[((size_t)20 * 80 + 20) * 4],
           vp->px[((size_t)32 * 80 + 3) * 4]);
    return 0;
}
