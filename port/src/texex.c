/* texex.c — GL_DrawTextureEX @0x6d288, port software (ver texex.h). */
#include "texex.h"

#include <stddef.h>

/* Color primario fijo de los modos COMBINE (lits @0x6d710/14/18 +
 * 0.5f inline @0x6d71c; glColor4f 0x6d708..): 0.646/0.794/0.557/0.5. */
static const uint32_t texex_prim_rgb[3] = {
    0x3f256042u, 0x3f4b4396u, 0x3f0e978du
};

static float f32(uint32_t bits)
{
    float f;
    __builtin_memcpy(&f, &bits, 4);
    return f;
}

static float texex_prim[4];

static void texex_prim_init(void)
{
    texex_prim[0] = f32(texex_prim_rgb[0]);
    texex_prim[1] = f32(texex_prim_rgb[1]);
    texex_prim[2] = f32(texex_prim_rgb[2]);
    texex_prim[3] = 0.5f;
}

static float clamp01(float v)
{
    if (v < 0.0f)
        return 0.0f;
    if (v > 1.0f)
        return 1.0f;
    return v;
}

void texex_init(TexExState *st)
{
    texex_prim_init();
    st->r = 1.0f;
    st->g = 1.0f;
    st->b = 1.0f;
    st->a = 1.0f;
    st->flip = 0;
    st->pending = 0;
}

void texex_set_color4f(TexExState *st, float r, float g, float b, float a)
{
    st->r = r;
    st->g = g;
    st->b = b;
    st->a = a;
}

void texex_set_flip(TexExState *st, int f)
{
    st->flip = f;
}

static uint8_t clamp255(int v)
{
    if (v < 0)
        return 0;
    if (v > 255)
        return 255;
    return (uint8_t)v;
}

/* Pipeline COMBINE de los modos 2/3 (§36.8.2/§36.8.3), software con la
 * misma imagen en todas las unidades (RESUELTO con evidencia estatica
 * u-BM5.22: GL_DrawTextureEX 0x6d288 NUNCA llama glBindTexture en la
 * unidad 0 — el unico glBindTexture @0x6d400 viene DESPUES de
 * glActiveTexture(GL_TEXTURE1) 0x84c1 @0x6d3f2 (PLT 0x1aefc; censo:
 * exactamente 8 blx, 4 en EX + 4 en la cola 0x6d8f6-91a que desactiva
 * unidades 1-3 y RESTAURA GL_TEXTURE0 0x84c0 @0x6d91a) — por lo que
 * unit0 muestrea la textura bound por el caller y las unidades 1..3
 * reciben glEnable + glBindTexture([r5]) explicitos dentro de EX.
 * in = texel RGBA 0..255; out RGBA 0..255.
 *   mode 2 (0x6d37c): unit0 INTERPOLATE(tex, {1,1,1,0.5}) [env A pool
 *     0x77a7c], alpha REPLACE/TEXTURE; unit1 DOT3_RGB(prev, primario).
 *   mode 3 (0x6d45a): idem + unit2 MODULATE con env B {1.2,1.0,0.8,1.0}
 *     (pool 0x77a8c, SRC0=CONSTANT op SRC_COLOR) y unit3 INTERPOLATE con
 *     env C {0,0,0,1} inline (SRC0=TEXTURE, SRC1=PREVIOUS, SRC2=
 *     CONSTANT op ONE_MINUS_SRC_ALPHA -> peso 1-1=0: quirk, la unidad
 *     3 es matemáticamente no-op). Alpha final = textura en ambos. */
static void texex_combine(int argA, const uint8_t *in, uint8_t *out)
{
    float env_b[3] = { 1.2f, 1.0f, 0.8f };
    float t[3], p0[3], d;
    int k;

    for (k = 0; k < 3; k++)
        t[k] = in[k] / 255.0f;

    /* unit0: INTERPOLATE tex*0.5 + {1,1,1}*0.5 (env A {1,1,1,0.5}) */
    for (k = 0; k < 3; k++)
        p0[k] = t[k] * 0.5f + 0.5f;

    /* unit1: DOT3_RGB(prev, primary) = 4*sum((a-.5)(b-.5)), clamp [0,1] */
    d = 0.0f;
    for (k = 0; k < 3; k++)
        d += (p0[k] - 0.5f) * (texex_prim[k] - 0.5f);
    d = clamp01(4.0f * d);

    if (argA == 2) {
        out[0] = (uint8_t)(clamp01(d) * 255.0f + 0.5f);
        out[1] = out[0];
        out[2] = out[0];
        out[3] = in[3];
        return;
    }
    /* unit2: MODULATE constant B * prev (clamp al final);
     * unit3: INTERPOLATE con peso 1-env(C).a = 0 -> prev (no-op). */
    for (k = 0; k < 3; k++)
        t[k] = clamp01(env_b[k] * d);
    out[0] = (uint8_t)(t[0] * 255.0f + 0.5f);
    out[1] = (uint8_t)(t[1] * 255.0f + 0.5f);
    out[2] = (uint8_t)(t[2] * 255.0f + 0.5f);
    out[3] = in[3];
}

/* Blend final por argA sobre un pixel dst (RGBA) con texel src ya
 * muestreado. dev=1 escribe, dev=0 descarta (fuera del quad). */
static void texex_blend(TexExState *st, int argA, const uint8_t *src,
                        uint8_t *dst)
{
    float mr, mg, mb, ma;
    uint8_t px[4];

    if (argA == 2 || argA == 3) {
        texex_combine(argA, src, px);
        src = px;
        mr = mg = mb = 1.0f;
        ma = 1.0f;
    } else if (argA == 1 || argA == 4 || argA == 5) {
        mr = st->r;
        mg = st->g;
        mb = st->b;
        ma = st->a;
    } else if (argA == 6 || argA == 7) {
        mr = 1.0f;
        mg = 1.0f;
        mb = 1.0f;
        ma = st->a;
    } else {
        mr = 1.0f;
        mg = 1.0f;
        mb = 1.0f;
        ma = st->a;
    }

    if (argA == 6 || argA == 7) {
        float k = (src[3] / 255.0f) * ma;
        dst[0] = clamp255((int)(dst[0] + src[0] * mr * k + 0.5f));
        dst[1] = clamp255((int)(dst[1] + src[1] * mg * k + 0.5f));
        dst[2] = clamp255((int)(dst[2] + src[2] * mb * k + 0.5f));
        dst[3] = clamp255((int)(dst[3] + src[3] * k + 0.5f));
        return;
    }
    {
        int sa = (int)(src[3] * ma + 0.5f);
        int sr = (int)(src[0] * mr + 0.5f);
        int sg = (int)(src[1] * mg + 0.5f);
        int sb = (int)(src[2] * mb + 0.5f);
        if (sr > 255) sr = 255;
        if (sg > 255) sg = 255;
        if (sb > 255) sb = 255;
        if (sa > 255) sa = 255;
        dst[0] = clamp255((sr * sa + dst[0] * (255 - sa)) / 255);
        dst[1] = clamp255((sg * sa + dst[1] * (255 - sa)) / 255);
        dst[2] = clamp255((sb * sa + dst[2] * (255 - sa)) / 255);
        dst[3] = clamp255(sa + dst[3] * (255 - sa) / 255);
    }
}

/* Inversa del transform de la tabla flip @0x6d778: (X,Y) offset desde
 * el translate -> (lx,ly) local del quad. Devuelve 0 si el flip es
 * invalido (el case_uqi tiene 8 casos, 0..7; >7 no ocurre por uqi). */
static int texex_inv(int flip, float X, float Y, float *lx, float *ly)
{
    switch (flip) {
    case 0: *lx = X;  *ly = Y;  break;
    case 1: *lx = -X; *ly = Y;  break;
    case 2: *lx = X;  *ly = -Y; break;
    case 3: *lx = -Y; *ly = X;  break;
    case 4: *lx = -X; *ly = -Y; break;
    case 5: *lx = Y;  *ly = -X; break;
    case 6: *lx = Y;  *ly = X;  break;
    case 7: *lx = -Y; *ly = -X; break;
    default: return 0;
    }
    return 1;
}

void texex_draw_texture_ex(Canvas *vp, TexExState *st,
                           const uint8_t *img, int iw, int ih,
                           int x, int y, int w, int h,
                           int sa, int sb, float escala, int argA)
{
    float dx, dy, tx, ty;
    float xmin, xmax, ymin, ymax;
    int i, j, x0, x1, y0, y1;

    if (!vp || !img || w <= 0 || h <= 0 || iw <= 0 || ih <= 0)
        return;
    dx = w * escala * 0.5f;
    dy = h * escala * 0.5f;
    if (dx <= 0.0f || dy <= 0.0f)
        return;

    switch (st->flip) {
    case 1: case 2: case 4:
    case 0: default:  tx = (float)x + dx; ty = (float)y + dy; break;
    case 3: case 5: case 6: case 7:
        tx = (float)x + dy; ty = (float)y + dy - dx; break;
    }

    xmin = 0.0f; xmax = 0.0f; ymin = 0.0f; ymax = 0.0f;
    {
        static const float cl[4] = { -1.0f, 1.0f, -1.0f, 1.0f };
        static const float cy[4] = { -1.0f, -1.0f, 1.0f, 1.0f };
        int k;
        for (k = 0; k < 4; k++) {
            float lx, ly, X, Y;
            lx = cl[k] * dx;
            ly = cy[k] * dy;
            switch (st->flip) {
            case 1: X = -lx; Y = ly;  break;
            case 2: X = lx;  Y = -ly; break;
            case 3: X = ly;  Y = -lx; break;
            case 4: X = -lx; Y = -ly; break;
            case 5: X = -ly; Y = lx;  break;
            case 6: X = ly;  Y = lx;  break;
            case 7: X = -ly; Y = -lx; break;
            default: X = lx; Y = ly;  break;
            }
            X += tx;
            Y += ty;
            if (k == 0 || X < xmin) xmin = X;
            if (k == 0 || X > xmax) xmax = X;
            if (k == 0 || Y < ymin) ymin = Y;
            if (k == 0 || Y > ymax) ymax = Y;
        }
    }
    x0 = (int)xmin; y0 = (int)ymin;
    x1 = (int)xmax + 1; y1 = (int)ymax + 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > vp->w) x1 = vp->w;
    if (y1 > vp->h) y1 = vp->h;

    for (j = y0; j < y1; j++) {
        for (i = x0; i < x1; i++) {
            float X = (float)i - tx;
            float Y = (float)j - ty;
            float lx, ly, t, u, v;
            int col, row;
            const uint8_t *src;
            if (!texex_inv(st->flip, X, Y, &lx, &ly))
                continue;
            if (lx < -dx || lx > dx || ly < -dy || ly > dy)
                continue;
            t = (lx + dx) / (2.0f * dx);
            u = (float)sa + t * (float)w;
            t = (ly + dy) / (2.0f * dy);
            v = (float)sb + t * (float)h;
            col = (int)u;
            row = (int)v;
            if (col < sa) col = sa;
            if (col > sa + w - 1) col = sa + w - 1;
            if (row < sb) row = sb;
            if (row > sb + h - 1) row = sb + h - 1;
            src = img + ((size_t)row * (size_t)iw + (size_t)col) * 4;
            texex_blend(st, argA, src,
                        vp->px + ((size_t)j * (size_t)vp->w + (size_t)i) * 4);
        }
    }
}
