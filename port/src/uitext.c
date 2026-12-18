#include "uitext.h"

#include <stdio.h>
#include <string.h>

#include "raster.h"

void uitext_clear(UiTextList *l) { l->n = 0; }

void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 uint32_t color)
{
    if (l->n >= UITEXT_MAX)
        return;
    UiTextReq *r = &l->req[l->n++];
    snprintf(r->text, sizeof r->text, "%s", text);
    r->x = x;
    r->y = y;
    r->align = align;
    r->color = color;
}

/* Rasterizacion CPU de la UiTextList sobre el canvas: SOLO verificacion
 * headless (RAYAPP_TEXT_CANVAS=1 en modo --png; el juego normal rasteriza
 * el texto en la capa de ventana con fe_draw_uitext). Fuente bitmap 5x7
 * propia (sustitucion documentada de la fuente del sistema del motor,
 * igual que DrawText en la capa de ventana). Unknowns se dibujan como
 * caja llena. */
static const struct { unsigned char ch, rows[7]; } GLYPHS[] = {
#include "uitext_font.inc"
};

void uitext_draw_canvas(UiTextList *l, Canvas *vp)
{
    for (int i = 0; i < l->n; i++) {
        const UiTextReq *r = &l->req[i];
        int len = (int)strlen(r->text);
        int w = len * 6;
        int x0 = r->x, y0 = r->y;
        /* Misma tabla de align que fe_draw_uitext (GRP_SetAlign @0x7ccaa):
         * 1/2 centro-x, 3 centro-y, 4/5 centro-x+y, 6/7/8 fondo-y; alto de
         * glifo 7. */
        if (r->align == 1 || r->align == 2 || r->align == 4 ||
            r->align == 5 || r->align == 7 || r->align == 8)
            x0 -= w / 2;
        if (r->align == 3 || r->align == 4 || r->align == 5)
            y0 -= 3;
        else if (r->align >= 6)
            y0 -= 7;
        for (int c = 0; c < len; c++) {
            const unsigned char *rows = NULL;
            for (size_t g = 0; g < sizeof GLYPHS / sizeof GLYPHS[0]; g++)
                if (GLYPHS[g].ch == (unsigned char)r->text[c]) {
                    rows = GLYPHS[g].rows;
                    break;
                }
            for (int j = 0; j < 7; j++) {
                int bits = rows ? rows[j] : 0x1e;
                for (int k = 0; k < 5; k++) {
                    if (!((bits >> (4 - k)) & 1))
                        continue;
                    int xx = x0 + c * 6 + k, yy = y0 + j;
                    if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                        continue;
                    uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
                    p[0] = (uint8_t)(r->color >> 16);
                    p[1] = (uint8_t)(r->color >> 8);
                    p[2] = (uint8_t)r->color;
                    p[3] = 0xff;
                }
            }
        }
    }
}

/* getNumberWidthCount @ELF 0x6bc90..0x6bcac (Thumb, verificado con
 * capstone en u283; contract_events §29, u265). Bucle: r3 = cnt + sign
 * (@0x6bca2), cnt++, blx __aeabi_idiv entre 10 mientras n > 0; sign =
 * ((n-1)|n) >>> 31 @0x6bc92-98 = 1 sii n <= 0. n=0 -> 1; n<0 -> 1. */
int uitext_number_width_count(int n)
{
    int sign = (int)(((unsigned int)(n - 1) | (unsigned int)n) >> 31);
    int cnt = 0;
    int r;

    for (;;) {
        r = cnt + sign;                 /* adds r3, r4, r5 @0x6bca2 */
        cnt++;                          /* adds r4, #1 @0x6bca4 */
        if (n <= 0)
            break;                      /* cmp/bgt @0x6bca6-8 */
        n /= 10;                        /* blx __aeabi_idiv @0x6bc9e */
    }
    return r;                           /* adds r0, r3, #0 @0x6bcaa */
}

/* packColorFields @ELF 0x6cb1c..0x6cb50 (Thumb, trazado §109, u-D11):
 * helper interno de GL_CreateTextTexture @0x6cb58 y
 * GL_CreateMultiTextTexture @0x6cb9c. El original lee tres campos int de
 * objetos Java via JNI (blx 0x6f5cc/0x6f9c0 con r0=objeto, r1=firma) y
 * empaqueta (f1<<16)|(f2<<8)|f3 SIN mascaras de 8 bits: los desbordes de
 * f1/f2/f3 se OR-an a los bits altos (quirk 1:1, OR no suma). Aqui recibe
 * los tres valores ya leidos; el pack es identico. */
uint32_t uitext_pack_color_fields(uint32_t f1, uint32_t f2, uint32_t f3)
{
    return (f1 << 16) | (f2 << 8) | f3;
}
