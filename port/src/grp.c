#include "grp.h"

#include <stddef.h>

static int g_alpha = 255;
static uint32_t g_color;
static float g_scale = 1.0f;
static int8_t g_scale_type;

/* GL_SetAlpha @ELF 0x6cda0..0x6cdc4 (Ghidra 0x7cda0): cmp r0,#0xff +
 * bgt @0x6cda2-4 -> a > 0xff: movs r0,#0xfe + lsls #22 @0x6cdb8-ba =
 * 0x3f800000 (patron de bits de 1.0f float). a <= 0xff: mvns r3,r0 +
 * asrs #31 + ands @0x6cda6-aa -> a < 0 da 0. El port devuelve el valor
 * guardado para el golden (el asm es void). */
int grp_set_alpha(int a)
{
    if (a > 0xff)
        a = 0x3f800000;
    else if (a < 0)
        a = 0;
    g_alpha = a;
    return g_alpha;
}

/* GRP_SetScaleType @ELF 0x6927c (Ghidra 0x7927c): *(byte *)GOT = (u8)r0
 * (strb @0x69282). GRP_getScaleType @0x6928c: (s8) del mismo byte
 * (ldrb + lsls/asrs 0x18 @0x69292-6). */
void grp_set_scale_type(int t) { g_scale_type = (int8_t)t; }

int grp_get_scale_type(void) { return g_scale_type; }

void grp_set_color(uint32_t c) { g_color = c; }

/* GRP_SetScale(n) @0x79240: factor = n * 0.1 + 1.0 (DAT_00079268 = 0.1f). */
void grp_set_scale(int n) { g_scale = n * 0.1f + 1.0f; }

/* GRP_SetAlign @0x7ccaa (exacto del binario). */
/* Tabla 1:1 de GRP_SetAlign @0x7ccaa (0=nada, 1=centro-x, 2=der-x,
 * 3=centro-y, 4/5=centro-centro, 6=fondo-y, 7=centro-x+fondo-y,
 * 8=der-x+fondo-y). */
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
        *x -= w >> 1;
        *y -= h >> 1;
        return;
    case 5:
        *x -= w >> 1;
        *y -= h >> 1;
        return;
    case 7:
        *x -= w >> 1;
        *y -= h;
        return;
    case 8:
        *x -= w;
        *y -= h;
        return;
    case 3:
        *y -= h >> 1;
        return;
    case 6:
        *y -= h;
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

/* GL_FillRect @0x6d084 = fill_rect_alpha (arriba; recorte por pixel =
 * GRP_ResetDrawPos @0x692d0 del binario, que recorta el rect antes del
 * fill). Helpers de caja del binario, sin dynsym, firma (x,y,w=h,r3),
 * todos via bl GL_FillRect 0x6d084. */

/* Helper 0x68f50: borde 1px clasico, esquinas vacias (4 franjas inset). */
static void box_border_1px(Canvas *vp, int x, int y, int w, int h)
{
    fill_rect_alpha(vp, x + 1, y, w - 2, 1);
    fill_rect_alpha(vp, x + 1, y + h - 1, w - 2, 1);
    fill_rect_alpha(vp, x, y + 1, 1, h - 2);
    fill_rect_alpha(vp, x + w - 1, y + 1, 1, h - 2);
}

/* Helper 0x68fd6: borde 1px con esquinas cortadas 1px (8 fills: 4 franjas
 * inset 2px + 4 pixeles (x+1,y+1)/(x+w-2,y+1)/(x+1,y+h-2)/(x+w-2,y+h-2)). */
static void box_border_cut1(Canvas *vp, int x, int y, int w, int h)
{
    fill_rect_alpha(vp, x + 2, y, w - 4, 1);
    fill_rect_alpha(vp, x + 2, y + h - 1, w - 4, 1);
    fill_rect_alpha(vp, x, y + 2, 1, h - 4);
    fill_rect_alpha(vp, x + w - 1, y + 2, 1, h - 4);
    fill_rect_alpha(vp, x + 1, y + 1, 1, 1);
    fill_rect_alpha(vp, x + 1, y + h - 2, 1, 1);
    fill_rect_alpha(vp, x + w - 2, y + 1, 1, 1);
    fill_rect_alpha(vp, x + w - 2, y + h - 2, 1, 1);
}

/* Helper 0x690c8: borde 1px con esquinas cortadas 2px (12 fills: 4 franjas
 * inset 3px + 8 pixeles de esquina). */
static void box_border_cut2(Canvas *vp, int x, int y, int w, int h)
{
    fill_rect_alpha(vp, x + 3, y, w - 6, 1);
    fill_rect_alpha(vp, x + 3, y + h - 1, w - 6, 1);
    fill_rect_alpha(vp, x, y + 3, 1, h - 6);
    fill_rect_alpha(vp, x + w - 1, y + 3, 1, h - 6);
    fill_rect_alpha(vp, x + 1, y + 2, 1, 1);
    fill_rect_alpha(vp, x + 2, y + 1, 1, 1);
    fill_rect_alpha(vp, x + 1, y + h - 3, 1, 1);
    fill_rect_alpha(vp, x + 2, y + h - 2, 1, 1);
    fill_rect_alpha(vp, x + w - 3, y + 1, 1, 1);
    fill_rect_alpha(vp, x + w - 2, y + 2, 1, 1);
    fill_rect_alpha(vp, x + w - 2, y + h - 3, 1, 1);
    fill_rect_alpha(vp, x + w - 3, y + h - 2, 1, 1);
}

/* GRP_FillBox @0x69370 insn-a-insn (0xf8 B; x=r0, y=r1, w=r2, h=r3,
 * align=[sp+0x50], mode=[sp+0x54]): SetAlign @0x6ccaa + ResetDrawPos
 * @0x692d0 (cull; el raster por software ya recorta por pixel), jt
 * __gnu_thumb1_case_uqi 0x6e990 con r0=mode (bhi @0x693ba: >3 sin dibujo):
 *   mode 0: GL_FillRect(x,y,w,h) entero (bl 0x6d084 @0x6945a).
 *   mode 1: helper 0x68f9e: fill con inset h 1px (3 fills).
 *   mode 2: helper 0x6906c: fill biselado 2px (5 fills).
 *   mode 3: inline @0x693f0..0x6945a: 7 GL_FillRect (bisel 3px sup/inf +
 *           banda central completa).
 * Cierre: GRP_SetAlpha(0xff) @0x6945e SIEMPRE (tambien con mode>3). */
void grp_fill_box(Canvas *vp, int x, int y, int w, int h, int align,
                  int mode)
{
    grp_set_align(&x, &y, w, h, align);
    switch (mode) {
    case 1:
        fill_rect_alpha(vp, x + 1, y, w - 2, 1);
        fill_rect_alpha(vp, x, y + 1, w, h - 2);
        fill_rect_alpha(vp, x + 1, y + h - 1, w - 2, 1);
        break;
    case 2:
        fill_rect_alpha(vp, x + 2, y, w - 4, 1);
        fill_rect_alpha(vp, x + 1, y + 1, w - 2, 1);
        fill_rect_alpha(vp, x, y + 2, w, h - 4);
        fill_rect_alpha(vp, x + 1, y + h - 2, w - 2, 1);
        fill_rect_alpha(vp, x + 2, y + h - 1, w - 4, 1);
        break;
    case 3:
        fill_rect_alpha(vp, x + 3, y, w - 6, 1);
        fill_rect_alpha(vp, x + 2, y + 1, w - 4, 1);
        fill_rect_alpha(vp, x + 1, y + 2, w - 2, 1);
        fill_rect_alpha(vp, x, y + 3, w, h - 6);
        fill_rect_alpha(vp, x + 1, y + h - 3, w - 2, 1);
        fill_rect_alpha(vp, x + 2, y + h - 2, w - 4, 1);
        fill_rect_alpha(vp, x + 3, y + h - 1, w - 6, 1);
        break;
    case 0:
        fill_rect_alpha(vp, x, y, w, h);
        break;
    default:
        break;
    }
    grp_set_alpha(0xff);   /* GRP_SetAlpha(0xff) al final @0x6945e */
}

/* GRP_DrawBox @0x69468 insn-a-insn (0x82 B; x=r0, y=r1, w=r2, h=r3,
 * align=[sp+0x30], mode=[sp+0x34]): SetAlign + ResetDrawPos (cull), jt
 * 0x6e990 (bhi @0x694b2: >3 sin dibujo):
 *   mode 0: GL_DrawRect 0x6cf94 (primitiva GLES; equivalente software:
 *           contorno de 4 franjas con esquinas compartidas).
 *   mode 1: helper 0x68f50: borde 1px clasico, esquinas vacias.
 *   mode 2: helper 0x68fd6: borde 1px, esquinas cortadas 1px.
 *   mode 3: helper 0x690c8: borde 1px, esquinas cortadas 2px.
 * Callers reales: modes 0 (@0x1e580 drawServerRankingInfo), 1 (@0x22a6a
 * drawLoadStatus, @0x61ade drawGameUIMapBox) y 2 (@0x2e154
 * drawItemSimpleInfo, @0x3d6ca drawDetailMiniMap2).
 * Cierre: GRP_SetAlpha(0xff) @0x694e0 SIEMPRE. */
void grp_draw_box(Canvas *vp, int x, int y, int w, int h, int align,
                  int mode)
{
    grp_set_align(&x, &y, w, h, align);
    switch (mode) {
    case 1:
        box_border_1px(vp, x, y, w, h);
        break;
    case 2:
        box_border_cut1(vp, x, y, w, h);
        break;
    case 3:
        box_border_cut2(vp, x, y, w, h);
        break;
    case 0:
        fill_rect_alpha(vp, x, y, w, 1);
        fill_rect_alpha(vp, x, y + h - 1, w, 1);
        fill_rect_alpha(vp, x, y, 1, h);
        fill_rect_alpha(vp, x + w - 1, y, 1, h);
        break;
    default:
        break;
    }
    grp_set_alpha(0xff);   /* GRP_SetAlpha(0xff) al final @0x694e2 */
}

/* GRP_FillBorderBox @0x694ea insn-a-insn (0x106 B; x=r0, y=r1, w=r2,
 * h=r3, fill=[sp+0x40], border=[sp+0x44], align=[sp+0x48],
 * mode=[sp+0x4c]): SetAlign + ResetDrawPos (cull), jt uqi 0x6e990
 * (tabla @0x69544 = [02,16,2a,3e] -> 0x69548/0x69570/0x69598/0x695c0;
 * bhi @0x69536 para >3). Por modo: SetColor(fill) + relleno +
 * SetColor(border) + borde, en una pasada:
 *   mode 0: GL_FillRect(x+1,y+1,w-2,h-2) + GL_DrawRect 0x6cf94.
 *   mode 1: GL_FillRect(x+1,y+1,w-2,h-2) + helper 0x68f50.
 *   mode 2: helper 0x68f9e + helper 0x68fd6.
 *   mode 3: helper 0x6906c + helper 0x690c8.
 *   mode >3: sin dibujo.
 * (Errata de §36.68 del carril EFECTOS: los bordes de los modes 0 y 1
 * estaban intercambiados; tabla verificada byte-exacto.)
 * Cierre: GRP_SetAlpha(0xff) @0x695e6 SIEMPRE. */
void grp_fill_border_box(Canvas *vp, int x, int y, int w, int h,
                         uint32_t fill, uint32_t border, int align,
                         int mode)
{
    grp_set_align(&x, &y, w, h, align);
    switch (mode) {
    case 1:
        grp_set_color(fill);
        fill_rect_alpha(vp, x + 1, y + 1, w - 2, h - 2);
        grp_set_color(border);
        box_border_1px(vp, x, y, w, h);
        break;
    case 2:
        grp_set_color(fill);
        fill_rect_alpha(vp, x + 1, y, w - 2, 1);
        fill_rect_alpha(vp, x, y + 1, w, h - 2);
        fill_rect_alpha(vp, x + 1, y + h - 1, w - 2, 1);
        grp_set_color(border);
        box_border_cut1(vp, x, y, w, h);
        break;
    case 3:
        grp_set_color(fill);
        fill_rect_alpha(vp, x + 2, y, w - 4, 1);
        fill_rect_alpha(vp, x + 1, y + 1, w - 2, 1);
        fill_rect_alpha(vp, x, y + 2, w, h - 4);
        fill_rect_alpha(vp, x + 1, y + h - 2, w - 2, 1);
        fill_rect_alpha(vp, x + 2, y + h - 1, w - 4, 1);
        grp_set_color(border);
        box_border_cut2(vp, x, y, w, h);
        break;
    case 0:
        grp_set_color(fill);
        fill_rect_alpha(vp, x + 1, y + 1, w - 2, h - 2);
        grp_set_color(border);
        fill_rect_alpha(vp, x, y, w, 1);
        fill_rect_alpha(vp, x, y + h - 1, w, 1);
        fill_rect_alpha(vp, x, y, 1, h);
        fill_rect_alpha(vp, x + w - 1, y, 1, h);
        break;
    default:
        break;
    }
    grp_set_alpha(0xff);   /* GRP_SetAlpha(0xff) al final @0x695e6 */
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
    grp_ui_width_box_case(vp, img, iw, ih, x, y, w, 0xf);
}

/* drawGameUIWidthBox @0x71964: casos 0xf, 0x10, 0x11 y 0x14. Case 0xf:
 * strip 0x3c, slice 0x20, edge 0x1b, tile 7, src (0,0), alpha 0xff
 * (botones del menu). Case 0x10: strip 0x1e, slice 0x16, edge 0xe, tile 6,
 * src (0,0) (caja de titulo de drawMainMenuOption @0x3d8bc). Case 0x11:
 * cap 0x14, slice 0x14, edge 6, tile 8, src (0x3c,0), alpha 0xb2 @ELF
 * 0x619e6 (caja de titulo de drawSelectHero @0x40adc). Case 0x14: strip
 * 0x14, slice 0x14, edge 10, tile 3, src (0x1e,0x20), alpha 0xff (toggles
 * de drawOptionData @0x3944c). Skins en base_0 (100x56: strip grande en
 * y0..0x20, cajas pequenas en y0x20..0x38). */
void grp_ui_width_box_case(Canvas *vp, const uint8_t *img, int iw, int ih,
                           int x, int y, int w, int wb_case)
{
    int edge, slice_h, tile, srcx, srcy, cap_off, alpha, n, i, rem;
    if (wb_case == 0x11) {
        edge = 6; slice_h = 0x14; tile = 8;
        srcx = 0x3c; srcy = 0; cap_off = 0x14;
        alpha = 0xb2;
    } else if (wb_case == 0x14) {
        edge = 10; slice_h = 0x14; tile = 3;
        srcx = 0x1e; srcy = 0x20; cap_off = 0x14;
        alpha = 0xff;
    } else if (wb_case == 0x10) {
        edge = 0xe; slice_h = 0x16; tile = 6;
        srcx = 0; srcy = 0; cap_off = 0x1e;
        alpha = 0xff;
    } else {
        edge = 0x1b; slice_h = 0x20; tile = 7;
        srcx = 0; srcy = 0; cap_off = 0x3c;
        alpha = 0xff;
    }
    grp_set_alpha(alpha);          /* [+0x24]: 0xff comun; 0xb2 en caso 0x11 */
    grp_draw_subimage(vp, img, iw, ih, x, y, edge, slice_h, srcx, srcy, 0);
    grp_set_alpha(alpha);
    grp_draw_subimage(vp, img, iw, ih, x + w - edge, y, edge, slice_h,
                      srcx + cap_off - edge, srcy, 0);
    n = (w - edge * 2) / tile;
    for (i = 0; i < n; i++) {
        grp_set_alpha(alpha);
        grp_draw_subimage(vp, img, iw, ih, x + edge + i * tile, y, tile,
                          slice_h, srcx + edge, srcy, 0);
    }
    rem = (w - edge * 2) % tile;
    for (i = 0; i < rem; i++) {
        grp_set_alpha(alpha);
        grp_draw_subimage(vp, img, iw, ih, x + edge + n * tile + i, y, 1,
                          slice_h, srcx + edge, srcy, 0);
    }
}

/* drawGameUIBox @0x71670 + drawGameUIBase4EdgeBox @0x70ea8: caja 9-slice
 * con skin 30x30 de base_1 (360x30, srcx = case*0x1e, casos 0..11).
 * Esquinas 10x10 (aligns 0/2/6/8), tiles 10px desde el centro del skin
 * (horizontal y vertical, con restos de 1px) y fill plano del color del
 * caso a alpha 0xcc (flag de fill activo, p6[8]=0 en el caso 0).
 * Color del caso 0 = 0x040f1f (DAT_00071774 = literal 0x40f1f; coincide
 * con el pixel interior del skin base_1 (4,15,31)). */
void grp_ui_box(Canvas *vp, const uint8_t *img, int iw, int ih,
                int x, int y, int w, int h, int case_idx, uint32_t fill,
                int alpha_fill)
{
    const int edge = 10, tile = 10, strip = 0x1e;
    int srcx = case_idx * strip, n, i, rem;
    if (!img || w < edge * 2 || h < edge * 2)
        return;
    grp_set_alpha(alpha_fill);
    grp_draw_subimage(vp, img, iw, ih, x, y, edge, edge, srcx, 0, 0);
    grp_set_alpha(alpha_fill);
    grp_draw_subimage(vp, img, iw, ih, x + w, y, edge, edge,
                      srcx + strip - edge, 0, 2);
    grp_set_alpha(alpha_fill);
    grp_draw_subimage(vp, img, iw, ih, x, y + h, edge, edge, srcx,
                      strip - edge, 6);
    grp_set_alpha(alpha_fill);
    grp_draw_subimage(vp, img, iw, ih, x + w, y + h, edge, edge,
                      srcx + strip - edge, strip - edge, 8);
    grp_set_color(fill);
    grp_set_alpha(alpha_fill);
    grp_fill_box(vp, x + edge, y + edge, w - edge * 2, h - edge * 2, 0, 0);
    n = (w - edge * 2) / tile;
    rem = (w - edge * 2) % tile;
    for (i = 0; i < n; i++) {
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x + edge + i * tile, y, tile, edge,
                          srcx + edge, 0, 0);
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x + edge + i * tile, y + h - edge,
                          tile, edge, srcx + edge, strip - edge, 0);
    }
    for (i = 0; i < rem; i++) {
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x + edge + n * tile + i, y, 1,
                          edge, srcx + edge, 0, 0);
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x + edge + n * tile + i,
                          y + h - edge, 1, edge, srcx + edge, strip - edge, 0);
    }
    n = (h - edge * 2) / tile;
    rem = (h - edge * 2) % tile;
    for (i = 0; i < n; i++) {
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x, y + edge + i * tile, edge, tile,
                          srcx, edge, 0);
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x + w - edge, y + edge + i * tile,
                          edge, tile, srcx + strip - edge, edge, 0);
    }
    for (i = 0; i < rem; i++) {
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x, y + edge + n * tile + i, edge,
                          1, srcx, edge, 0);
        grp_set_alpha(alpha_fill);
        grp_draw_subimage(vp, img, iw, ih, x + w - edge,
                          y + edge + n * tile + i, edge, 1,
                          srcx + strip - edge, edge, 0);
    }
}

/* ---- u-BM5.70: GL_SetScale / GL_GetScale ------------------------------ */

static int g_gl_scale;                      /* @0x1ec1ac (.bss, inicia 0) */

void gl_set_scale(int n)                    /* @0x6ce88: str r0,[r3] */
{
    g_gl_scale = n;
}

int gl_get_scale(void)                      /* @0x6ce98: ldr r0,[r3] */
{
    return g_gl_scale;
}
