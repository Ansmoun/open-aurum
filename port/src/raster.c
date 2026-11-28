#include "raster.h"
#include <stdlib.h>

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
