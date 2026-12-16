/* Golden de texex.c (GL_DrawTextureEX @0x6d288, ELF). Driver
 * stdin-driven: el test python compara contra un espejo independiente
 * (semantica de §33/§36.8 + tablas re-leidas del ELF).
 *
 * Comandos:
 *   color <r> <g> <b> <a>   m_fRed/Green/Blue/Alpha (0x1ec1b8/b4/b0/bc)
 *   flip <f>                GL_SetFlipType -> 0x79e7e
 *   canvas <w> <h>          crea canvas de fondo {0,0,0,0}
 *   fill <r> <g> <b> <a>    rellena el canvas (para el aditivo)
 *   img <iw> <ih> <seed>    imagen sintetica iw x ih RGBA determinista
 *   draw <x> <y> <w> <h> <sa> <sb> <escala> <argA>  GL_DrawTextureEX
 *   dump                    imprime "PX <i> <j> <r> <g> <b> <a>" por pixel
 *   pend                    imprime "PD <n>"
 *   state                   imprime "ST <r> <g> <b> <a> <flip>"
 */
#include "texex.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Canvas *cv;
static TexExState st;
static uint8_t *img;
static int iw, ih;

static void make_img(int w, int h, int seed)
{
    int i, j;
    free(img);
    iw = w;
    ih = h;
    img = malloc((size_t)w * h * 4);
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            uint8_t *p = img + ((size_t)j * w + i) * 4;
            p[0] = (uint8_t)((i * 37 + seed * 11) & 0xff);
            p[1] = (uint8_t)((j * 53 + seed * 29) & 0xff);
            p[2] = (uint8_t)((i * 13 + j * 7 + seed * 3) & 0xff);
            p[3] = (uint8_t)(((i + j + seed) % 5) * 63);
        }
    }
}

static void dump(void)
{
    int i, j;
    for (j = 0; j < cv->h; j++)
        for (i = 0; i < cv->w; i++) {
            const uint8_t *p = cv->px + ((size_t)j * cv->w + i) * 4;
            printf("PX %d %d %d %d %d %d\n", i, j, p[0], p[1], p[2], p[3]);
        }
}

int main(void)
{
    char line[256];
    texex_init(&st);
    while (fgets(line, sizeof line, stdin)) {
        int x, y, w, h, sa, sb, argA, f, W, H, seed, r, g, b, a;
        float escala;
        if (sscanf(line, "color %d %d %d %d", &r, &g, &b, &a) == 4)
            texex_set_color4f(&st, r / 255.0f, g / 255.0f, b / 255.0f,
                              a / 255.0f);
        else if (sscanf(line, "flip %d", &f) == 1)
            texex_set_flip(&st, f);
        else if (sscanf(line, "canvas %d %d", &W, &H) == 2) {
            free(cv);
            cv = canvas_new(W, H);
        } else if (sscanf(line, "fill %d %d %d %d", &r, &g, &b, &a) == 4) {
            size_t n = (size_t)cv->w * cv->h, k;
            for (k = 0; k < n; k++) {
                cv->px[k * 4] = (uint8_t)r;
                cv->px[k * 4 + 1] = (uint8_t)g;
                cv->px[k * 4 + 2] = (uint8_t)b;
                cv->px[k * 4 + 3] = (uint8_t)a;
            }
        } else if (sscanf(line, "img %d %d %d", &W, &H, &seed) == 3)
            make_img(W, H, seed);
        else if (sscanf(line, "draw %d %d %d %d %d %d %f %d",
                        &x, &y, &w, &h, &sa, &sb, &escala, &argA) == 8)
            texex_draw_texture_ex(cv, &st, img, iw, ih, x, y, w, h,
                                  sa, sb, escala, argA);
        else if (!strncmp(line, "dump", 4))
            dump();
        else if (!strncmp(line, "pend", 4))
            printf("PD %d\n", st.pending);
        else if (!strncmp(line, "state", 5))
            printf("ST %.4f %.4f %.4f %.4f %d\n", st.r, st.g, st.b,
                   st.a, st.flip);
    }
    return 0;
}
