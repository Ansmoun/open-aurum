/* Golden de drawDetailMiniMap2 @0x3d4f8 (u315, re-trazado): overlay del
 * grupo MAP_DATA (field +0x1c), fallback r2=1 (gate count<=0), geometria
 * de cajas grp_fill_box/grp_draw_box, conectores (incluidas las 4
 * diagonales corregidas) y borde pulsante. Espejo independiente en
 * mm2_test.py. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grp.h"
#include "minimap.h"
#include "raster.h"

int boot_is_this_touch_phone(void)
{
    return 0;
}

void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 unsigned c)
{
    (void)l;
    (void)text;
    (void)x;
    (void)y;
    (void)align;
    (void)c;
}

#define VW 480
#define VH 320

static MiniMapTex mm;

static void build_mm(void)
{
    int i, j;

    mm.w = 10;
    mm.h = 8;
    mm.tex_w = 20;
    mm.tex_h = 16;
    mm.px = malloc((size_t)mm.tex_w * mm.tex_h * 4);
    for (j = 0; j < mm.tex_h; j++)
        for (i = 0; i < mm.tex_w; i++) {
            unsigned char *p = mm.px + ((size_t)j * mm.tex_w + i) * 4;
            p[0] = (unsigned char)(0x40 + i * 5);
            p[1] = (unsigned char)(0x30 + j * 7);
            p[2] = (unsigned char)(i ^ j);
            p[3] = 0xff;
        }
}

static void dump(Canvas *vp)
{
    unsigned painted = 0, checksum = 0;
    int i, j;

    for (j = 0; j < vp->h; j++)
        for (i = 0; i < vp->w; i++) {
            const unsigned char *p = vp->px + ((size_t)j * vp->w + i) * 4;
            if (p[3] != 0) {
                painted++;
                checksum += (unsigned)(i * 31 + j * 7 + p[0] + p[1] + p[2]);
            }
        }
    printf("painted %u checksum %u\n", painted, checksum);
}

int main(void)
{
    Canvas *vp;

    build_mm();

    /* fase 1: fallback (cur_map=0 -> group 0). */
    vp = canvas_new(VW, VH);
    if (!vp)
        return 1;
    memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
    minimap_draw_overlay(vp, &mm, 240, 160, 0, 30, 50, 0, 7, 180, 144,
                         NULL, NULL);
    dump(vp);
    printf("%02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
           vp->px[((size_t)152 * VW + 230) * 4],
           vp->px[((size_t)152 * VW + 230) * 4 + 1],
           vp->px[((size_t)152 * VW + 230) * 4 + 2],
           vp->px[((size_t)157 * VW + 233) * 4],
           vp->px[((size_t)157 * VW + 233) * 4 + 1],
           vp->px[((size_t)157 * VW + 233) * 4 + 2],
           vp->px[((size_t)167 * VW + 249) * 4],
           vp->px[((size_t)167 * VW + 249) * 4 + 1],
           vp->px[((size_t)167 * VW + 249) * 4 + 2]);
    free(mm.px);

    /* fase 2: grupo 35 de MAP_DATA (cur_map=138, con diagonal conn=7 en
     * el record 142). */
    build_mm();
    vp = canvas_new(VW, VH);
    if (!vp)
        return 1;
    memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
    minimap_draw_overlay(vp, &mm, 240, 160, 138, 30, 50, 0, 7, 180, 144,
                         NULL, NULL);
    dump(vp);
    printf("%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
           vp->px[((size_t)148 * VW + 220) * 4],
           vp->px[((size_t)148 * VW + 220) * 4 + 1],
           vp->px[((size_t)148 * VW + 220) * 4 + 2],
           vp->px[((size_t)135 * VW + 210) * 4],
           vp->px[((size_t)135 * VW + 210) * 4 + 1],
           vp->px[((size_t)135 * VW + 210) * 4 + 2],
           vp->px[((size_t)134 * VW + 215) * 4],
           vp->px[((size_t)163 * VW + 236) * 4],
           vp->px[((size_t)183 * VW + 272) * 4],
           vp->px[((size_t)183 * VW + 272) * 4 + 1],
           vp->px[((size_t)172 * VW + 280) * 4],
           vp->px[((size_t)170 * VW + 280) * 4]);
    minimap_free(&mm);
    return 0;
}
