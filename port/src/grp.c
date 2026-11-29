#include "grp.h"

#include <stddef.h>

static int g_alpha = 255;
static uint32_t g_color;
static float g_scale = 1.0f;

void grp_set_alpha(int a)
{
    if (a < 0) a = 0;
    if (a >= 256) a = 255;
    g_alpha = a;
}

void grp_set_color(uint32_t c) { g_color = c; }

/* GRP_SetScale(n) @0x79240: factor = n * 0.1 + 1.0 (DAT_00079268 = 0.1f). */
void grp_set_scale(int n) { g_scale = n * 0.1f + 1.0f; }

/* GRP_SetAlign @0x7ccaa (exacto del binario). */
void grp_set_align(int *x, int *y, int w, int h, int align)
{
    if (align - 1u >= 8)
        return;
    switch (align) {
    case 1:
        *x -= w >> 1;
        return;
    case 2:
        *x -= w;
        return;
    case 4:
    case 5:
        *x -= w >> 1;
        *y -= h >> 1;
        return;
    case 7:
        *x -= w >> 1;
        *y -= h >> 1;
        return;
    case 8:
        *x -= w;
        *y -= h >> 1;
        return;
    case 3:
        *y -= h >> 1;
        return;
    }
}

/* Mezcla "over" del motor (glBlendFunc SRC_ALPHA/ONE_MINUS_SRC_ALPHA). */
static void blit_one(Canvas *vp, const uint8_t *s, int xx, int yy)
{
    int a = (s[3] * g_alpha) / 255;
    uint8_t *p;
    if (a <= 0)
        return;
    if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
        return;
    p = vp->px + ((size_t)yy * vp->w + xx) * 4;
    if (a >= 255) {
        p[0] = s[0]; p[1] = s[1]; p[2] = s[2];
    } else {
        p[0] = (uint8_t)((s[0] * a + p[0] * (255 - a)) / 255);
        p[1] = (uint8_t)((s[1] * a + p[1] * (255 - a)) / 255);
        p[2] = (uint8_t)((s[2] * a + p[2] * (255 - a)) / 255);
    }
    p[3] = 0xff;
}

static int clampi(int v, int lo, int hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

void grp_draw_subimage_ex(Canvas *vp, const uint8_t *img, int iw, int ih,
                          int x, int y, int w, int h,
                          int sx, int sy, int align)
{
    int dw, dh, x0, y0, x1, y1, i, j;
    if (!img || w <= 0 || h <= 0)
        return;
    dw = (int)(w * g_scale);
    dh = (int)(h * g_scale);
    grp_set_align(&x, &y, dw, dh, align);
    x0 = x > 0 ? x : 0;
    y0 = y > 0 ? y : 0;
    x1 = x + dw < vp->w ? x + dw : vp->w;
    y1 = y + dh < vp->h ? y + dh : vp->h;
    for (j = y0; j < y1; j++) {
        int v = clampi(sy + (j - y) * h / dh, 0, ih - 1);
        const uint8_t *row = img + ((size_t)v * iw) * 4;
        for (i = x0; i < x1; i++) {
            int u = clampi(sx + (i - x) * w / dw, 0, iw - 1);
            blit_one(vp, row + (size_t)u * 4, i, j);
        }
    }
    grp_set_alpha(0xff);        /* GL_SetAlpha(0xff) al final @0x7dd00 */
    g_scale = 1.0f;             /* GL_SetScale(0x3f800000) al final */
}

void grp_draw_image_ex(Canvas *vp, const uint8_t *img, int iw, int ih,
                       int x, int y, int align)
{
    grp_draw_subimage_ex(vp, img, iw, ih, x, y, iw, ih, 0, 0, align);
}

void grp_draw_subimage(Canvas *vp, const uint8_t *img, int iw, int ih,
                       int x, int y, int w, int h, int sx, int sy,
                       int align)
{
    float keep = g_scale;
    g_scale = 1.0f;
    grp_draw_subimage_ex(vp, img, iw, ih, x, y, w, h, sx, sy, align);
    g_scale = keep;   /* GL_DrawSubImage solo resetea alpha (ya hecho arriba) */
}

static void fill_rect_alpha(Canvas *vp, int x, int y, int w, int h)
{
    int i, j;
    if (w <= 0 || h <= 0)
        return;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            int xx = x + i, yy = y + j;
            int a = g_alpha;
            uint8_t *p;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = (uint8_t)(((g_color >> 16) & 0xff) * a / 255 +
                             p[0] * (255 - a) / 255);
            p[1] = (uint8_t)(((g_color >> 8) & 0xff) * a / 255 +
                             p[1] * (255 - a) / 255);
            p[2] = (uint8_t)((g_color & 0xff) * a / 255 +
                             p[2] * (255 - a) / 255);
            p[3] = 0xff;
        }
}

/* GRP_FillBox @0x79370 (mode 1 = FUN_00078f9e). */
void grp_fill_box(Canvas *vp, int x, int y, int w, int h, int align,
                  int mode)
{
    grp_set_align(&x, &y, w, h, align);
    if (mode == 1) {
        fill_rect_alpha(vp, x + 1, y, w - 2, 1);
        fill_rect_alpha(vp, x, y + 1, w, h - 2);
        fill_rect_alpha(vp, x + 1, y + h - 1, w - 2, 1);
    } else {
        fill_rect_alpha(vp, x, y, w, h);
    }
    grp_set_alpha(0xff);   /* GRP_SetAlpha(0xff) al final @0x79370 */
}

/* GRP_DrawBox @0x79468 (case 1 del jumptable). */
void grp_draw_box(Canvas *vp, int x, int y, int w, int h, int align)
{
    grp_set_align(&x, &y, w, h, align);
    fill_rect_alpha(vp, x, y, w, 1);
    fill_rect_alpha(vp, x, y + h - 1, w, 1);
    fill_rect_alpha(vp, x, y, 1, h);
    fill_rect_alpha(vp, x + w - 1, y, 1, h);
    grp_set_alpha(0xff);
}

/* drawGameUIBaseWidthBox @0x71208 con el struct del caso 0xf (drawGameUIWidthBox
 * @0x71964): alpha 255, edge 0x1b, slice h 0x20, tile 7, src (0,0) (p5[1]=0:
 * boton superior y0..31 de base_0; la franja inferior y32..55 tiene huecos
 * transparentes en x30/x49 que cruzan los tiles), strip
 * 0x3c, align tabla[0] @Ghidra 0x878f2 = -1 (sin ajuste). El struct del
 * original es el global 0x11c8b4; aqui es local (un solo caso). */
void grp_ui_width_box(Canvas *vp, const uint8_t *img, int iw, int ih,
                      int x, int y, int w)
{
    const int edge = 0x1b, slice_h = 0x20, tile = 7, srcx = 0, srcy = 0;
    int n, i, rem;
    grp_set_alpha(0xff);                                  /* puVar1[9] */
    grp_draw_subimage(vp, img, iw, ih, x, y, edge, slice_h, srcx, srcy, 0);
    grp_set_alpha(0xff);
    grp_draw_subimage(vp, img, iw, ih, x + w - edge, y, edge, slice_h,
                      srcx + 0x3c - edge, srcy, 0);
    n = (w - edge * 2) / tile;
    for (i = 0; i < n; i++) {
        grp_set_alpha(0xff);
        grp_draw_subimage(vp, img, iw, ih, x + edge + i * tile, y, tile,
                          slice_h, srcx + edge, srcy, 0);
    }
    rem = (w - edge * 2) % tile;
    for (i = 0; i < rem; i++) {
        grp_set_alpha(0xff);
        grp_draw_subimage(vp, img, iw, ih, x + edge + n * tile + i, y, 1,
                          slice_h, srcx + edge, srcy, 0);
    }
}
