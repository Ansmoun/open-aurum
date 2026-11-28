#include "hud.h"
#include "atlas.h"
#include <stdio.h>
#include <stdlib.h>

static uint8_t *g_gage_img;
static int g_gage_w, g_gage_h;

int hud_load(const char *res_root)
{
    char path[512];
    snprintf(path, sizeof path, "%s/img/playing/playing_63.png", res_root);
    g_gage_img = image_load_png(path, &g_gage_w, &g_gage_h);
    if (!g_gage_img)
        fprintf(stderr, "hud: no se pudo cargar %s\n", path);
    return g_gage_img != NULL;
}

void hud_free(void)
{
    free(g_gage_img);
    g_gage_img = NULL;
}

/* GRP_DrawSubImage(dstX, dstY, w, 6, playing_63, srcX, srcY) del asm. */
static void gage_slice(Canvas *vp, int dx, int dy, int w, int sx, int sy)
{
    if (!g_gage_img) return;
    for (int j = 0; j < 6; j++) {
        int yy = dy + j;
        if (yy < 0 || yy >= vp->h) continue;
        for (int i = 0; i < w; i++) {
            int xx = dx + i;
            if (xx < 0 || xx >= vp->w) continue;
            int ssx = sx + i, ssy = sy + j;
            if (ssx < 0 || ssx >= g_gage_w || ssy >= g_gage_h) continue;
            const uint8_t *s = g_gage_img + ((size_t)ssy * g_gage_w + ssx) * 4;
            if (s[3] == 0) continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = s[0]; p[1] = s[1]; p[2] = s[2]; p[3] = 0xff;
        }
    }
}

void hud_draw_gage_frame(Canvas *vp, int x, int y, int width, int type)
{
    /* rama type==0 borde rojo oscuro / MP azul oscuro (colores del fill). */
    uint8_t br = (type != 0) ? 0x20 : 0x40;
    uint8_t bg = (type != 0) ? 0x20 : 0x20;
    uint8_t bb = (type != 0) ? 0x30 : 0x60;
    for (int j = -1; j < 8; j++) {
        int yy = y + j;
        if (yy < 0 || yy >= vp->h) continue;
        for (int i = -1; i < width + 1; i++) {
            int xx = x + i;
            if (xx < 0 || xx >= vp->w) continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            if (j == -1 || j == 7 || i == -1 || i == width) {
                p[0] = br; p[1] = bg; p[2] = bb;
            } else {
                p[0] = 0x18; p[1] = 0x14; p[2] = 0x18;
            }
            p[3] = 0xff;
        }
    }
}

void hud_draw_hpmp_gage(Canvas *vp, int x, int y, int value, int max, int type)
{
    /* r0 = 0x43 (HP) / 0x4a (MP); fill = value * width / max (__aeabi_idiv). */
    int width = (type != 0) ? 0x4a : 0x43;
    if (max == 0) return;
    int fill = value * width / max;

    /* var_1ch = 0xb (HP) / 5 (MP): fila del tile de fill en playing_63. */
    int srcy = (type != 0) ? 5 : 0xb;

    if (fill > 2) {
        fill -= 2;
        int odd = fill & 1;
        int segs = fill >> 1;
        /* loop: slice 2x6 en x + i*2 desde (0x15, srcy); r7 = x + (segs-1)*2. */
        int r7 = x;
        for (int i = 0; i < segs; i++) {
            r7 = x + i * 2;
            gage_slice(vp, r7, y, 2, 0x15, srcy);
        }
        int cx = (segs > 0) ? r7 + 2 : x + 2;
        if (odd) {
            gage_slice(vp, cx, y, 1, 0x15, srcy);
            cx += 1;
        }
        /* cap final 2px desde (0x17, srcy). */
        gage_slice(vp, cx, y, 2, 0x17, srcy);
    } else if (fill > 0) {
        /* segs = odd = 0: solo el cap en r7+2 (r7 = x literal del asm). */
        gage_slice(vp, x + 2, y, 2, 0x17, srcy);
    }
}
