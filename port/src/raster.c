#include "raster.h"
#include <stdlib.h>
#include <string.h>

typedef unsigned int UINT32;

Canvas *canvas_new(int w, int h)
{
    Canvas *c = malloc(sizeof(Canvas));
    c->w = w; c->h = h;
    c->px = calloc((size_t)w * h, 4);
    return c;
}

void canvas_free(Canvas *c)
{
    if (!c) return;
    free(c->px);
    free(c);
}

/* Mezcla alpha entera idéntica a PIL (ImagingAlphaComposite, src over dst):
 * divisores redondeados con precisión extra; src.a == 0 copia el destino.
 * Esto hace el golden test determinista frente a la referencia Python. */
#define SHIFTFORDIV255(a) ((((a) >> 8) + (a)) >> 8)

void canvas_blit(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y)
{
    for (int sy = 0; sy < sh; sy++) {
        int dy = y + sy;
        if (dy < 0 || dy >= dst->h) continue;
        for (int sx = 0; sx < sw; sx++) {
            int dx = x + sx;
            if (dx < 0 || dx >= dst->w) continue;
            const uint8_t *s = src + ((size_t)sy * sw + sx) * 4;
            uint8_t *dp = dst->px + ((size_t)dy * dst->w + dx) * 4;
            if (s[3] == 0) continue;
            UINT32 blend = (UINT32)dp[3] * (255 - s[3]);
            UINT32 outa255 = (UINT32)s[3] * 255 + blend;
            UINT32 coef1 = (UINT32)s[3] * 255 * 255 * 128 / outa255;
            UINT32 coef2 = 255 * 128 - coef1;
            for (int ch = 0; ch < 3; ch++) {
                UINT32 t = (UINT32)s[ch] * coef1 + (UINT32)dp[ch] * coef2;
                dp[ch] = SHIFTFORDIV255(t + (0x80 << 7)) >> 7;
            }
            dp[3] = SHIFTFORDIV255(outa255 + 0x80);
        }
    }
}

/* Blit reescalado (drawScalingUnit @0x554b8): GL_DrawSubImageEX @0x7dd00 dibuja
 * un quad de (w*f, h*f) con f = 1 + S*0.1f (GRP_SetScale @0x79240,
 * calcScaledSize @0x5fa5c). El filtrado del motor es GL; aqui se aproxima con
 * muestreo nearest por centro del texel (misma convencion que PIL NEAREST)
 * para que el golden contra la referencia Python sea determinista. */
void canvas_blit_flip(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y)
{
    for (int sy = 0; sy < sh; sy++) {
        int dy = y + sy;
        if (dy < 0 || dy >= dst->h) continue;
        for (int sx = 0; sx < sw; sx++) {
            int dx = x + sx;
            if (dx < 0 || dx >= dst->w) continue;
            const uint8_t *s = src + ((size_t)sy * sw + (sw - 1 - sx)) * 4;
            uint8_t *dp = dst->px + ((size_t)dy * dst->w + dx) * 4;
            if (s[3] == 0) continue;
            UINT32 blend = (UINT32)dp[3] * (255 - s[3]);
            UINT32 outa255 = (UINT32)s[3] * 255 + blend;
            UINT32 coef1 = (UINT32)s[3] * 255 * 255 * 128 / outa255;
            UINT32 coef2 = 255 * 128 - coef1;
            for (int ch = 0; ch < 3; ch++) {
                UINT32 t = (UINT32)s[ch] * coef1 + (UINT32)dp[ch] * coef2;
                dp[ch] = SHIFTFORDIV255(t + (0x80 << 7)) >> 7;
            }
            dp[3] = SHIFTFORDIV255(outa255 + 0x80);
        }
    }
}

void canvas_blit_scaled(Canvas *dst, const uint8_t *src, int sw, int sh,
                        int x, int y, int dw, int dh)
{
    if (dw <= 0 || dh <= 0) return;
    for (int dy0 = 0; dy0 < dh; dy0++) {
        int dy = y + dy0;
        if (dy < 0 || dy >= dst->h) continue;
        int sy = (2 * dy0 + 1) * sh / (2 * dh);
        if (sy >= sh) sy = sh - 1;
        for (int dx0 = 0; dx0 < dw; dx0++) {
            int dx = x + dx0;
            if (dx < 0 || dx >= dst->w) continue;
            int sx = (2 * dx0 + 1) * sw / (2 * dw);
            if (sx >= sw) sx = sw - 1;
            const uint8_t *s = src + ((size_t)sy * sw + sx) * 4;
            uint8_t *dp = dst->px + ((size_t)dy * dst->w + dx) * 4;
            if (s[3] == 0) continue;
            UINT32 blend = (UINT32)dp[3] * (255 - s[3]);
            UINT32 outa255 = (UINT32)s[3] * 255 + blend;
            UINT32 coef1 = (UINT32)s[3] * 255 * 255 * 128 / outa255;
            UINT32 coef2 = 255 * 128 - coef1;
            for (int ch = 0; ch < 3; ch++) {
                UINT32 t = (UINT32)s[ch] * coef1 + (UINT32)dp[ch] * coef2;
                dp[ch] = SHIFTFORDIV255(t + (0x80 << 7)) >> 7;
            }
            dp[3] = SHIFTFORDIV255(outa255 + 0x80);
        }
    }
}

/* Tinte 1:1 de drawUnitImg modos 4/5/6 (trazado u-BM5.45/u-BM5.47): MODULATE
 * + (GL_SRC_ALPHA, GL_ONE). mul8 redondeado fija la convencion entera que el
 * golden Python replica; GL en punto fijo no especifica redondeo identico. */
static UINT32 mul8(UINT32 a, UINT32 b)
{
    return (a * b + 127u) / 255u;
}

void canvas_blit_tinted(Canvas *dst, const uint8_t *src, int sw, int sh,
                        int x, int y, int tr, int tg, int tb, int ta)
{
    for (int sy = 0; sy < sh; sy++) {
        int dy = y + sy;
        if (dy < 0 || dy >= dst->h) continue;
        for (int sx = 0; sx < sw; sx++) {
            int dx = x + sx;
            if (dx < 0 || dx >= dst->w) continue;
            const uint8_t *s = src + ((size_t)sy * sw + sx) * 4;
            UINT32 fa = mul8((UINT32)s[3], (UINT32)ta);
            if (fa == 0) continue;
            uint8_t *dp = dst->px + ((size_t)dy * dst->w + dx) * 4;
            const UINT32 tint[3] = { (UINT32)tr, (UINT32)tg, (UINT32)tb };
            for (int ch = 0; ch < 3; ch++) {
                UINT32 frag = mul8((UINT32)s[ch], tint[ch]);
                UINT32 add = mul8(frag, fa);
                UINT32 v = (UINT32)dp[ch] + add;
                dp[ch] = (uint8_t)(v > 255u ? 255u : v);
            }
            UINT32 va = (UINT32)dp[3] + mul8(fa, fa);
            dp[3] = (uint8_t)(va > 255u ? 255u : va);
        }
    }
}

void canvas_copy_rect(Canvas *dst, const Canvas *src,
                      int sx, int sy, int w, int h, int dx, int dy)
{
    for (int j = 0; j < h; j++) {
        int ddy = dy + j;
        int ssy = sy + j;
        if (ddy < 0 || ddy >= dst->h || ssy < 0 || ssy >= src->h) continue;
        for (int i = 0; i < w; i++) {
            int ddx = dx + i;
            int ssx = sx + i;
            if (ddx < 0 || ddx >= dst->w || ssx < 0 || ssx >= src->w) continue;
            memcpy(dst->px + ((size_t)ddy * dst->w + ddx) * 4,
                   src->px + ((size_t)ssy * src->w + ssx) * 4, 4);
        }
    }
}
