/* Golden de drawKeyInfo @0x3d2bc (u307). Espejo independiente del asm:
 * gate isThisTouchPhone (bne 0x3d2fe), tabla s8 de 23 bytes @.rodata
 * 0x77819, GRP_DrawSubImage destino 11x11 con sub-rect (off*11, 0).
 * El atlas es sintetico: 7 iconos de 11x11 con color distinto cada uno
 * (rojo = 0x20 + col*0x20). Verifica el icono dibujado y el borde intacto. */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "grp.h"
#include "minimap.h"

/* Doble de prueba del gate boot_is_this_touch_phone @0x691b4 (el real
 * vive en boot.c y arrastra audio/imagenes; el gate ya esta cubierto por
 * los goldens de boot). */
static int g_golden_touch;
void golden_set_touch(int v)
{
    g_golden_touch = v;
}
int boot_is_this_touch_phone(void)
{
    return g_golden_touch;
}

#define AW 77
#define AH 11

static unsigned char atlas[AW * AH * 4];
static unsigned char bg[AW * AH * 4];
static Canvas *vp;

static void build_atlas(void)
{
    int col, i, j;

    memset(atlas, 0, sizeof atlas);
    for (col = 0; col < 7; col++)
        for (j = 0; j < AH; j++)
            for (i = 0; i < 11; i++) {
                unsigned char *p =
                    atlas + (((size_t)j * AW + col * 11 + i) * 4);
                p[0] = (unsigned char)(0x20 + col * 0x20);
                p[1] = 0x10;
                p[2] = 0x10;
                p[3] = 0xff;
            }
}

static int px(int x, int y)
{
    const unsigned char *p = vp->px + ((size_t)y * vp->w + x) * 4;
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

/* llamar con idx y devolver el pixel (0,0) del icono dibujado en (1,1). */
static int draw_and_sample(int idx)
{
    minimap_draw_key_info(vp, idx, 1, 1, atlas, AW, AH);
    return px(1, 1);
}

static void reset(void)
{
    memcpy(vp->px, bg, (size_t)vp->w * vp->h * 4);
}

int main(void)
{
    int fails = 0;
    int got, want;

    vp = canvas_new(32, 32);
    if (!vp)
        return 1;
    memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
    memcpy(bg, vp->px, (size_t)vp->w * vp->h * 4);
    build_atlas();

    /* gate: touch phone -> sin dibujo (bne 0x3d2fe). */
    golden_set_touch(1);
    reset();
    draw_and_sample(0x23);
    if (px(1, 1) != 0 || px(11, 11) != 0) {
        printf("FALLO gate-touch: %d %d\n", px(1, 1), px(11, 11));
        fails++;
    }

    golden_set_touch(0);

    /* tabla completa: col = tabla[idx-0x23], color = 0x20 + col*0x20. */
    static const int table[23] = { 6, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0,
                                   0, 0, 1, 0, 2, 0, 0, 0, 3, 0, 4 };
    int k;
    for (k = 0; k < 23; k++) {
        reset();
        got = draw_and_sample(0x23 + k);
        want = (0x20 + table[k] * 0x20) | 0x001000 | 0x100000 |
               0xff000000;
        if (got != want) {
            printf("FALLO tabla[%d]: got %06x want %06x\n", k,
                   got & 0xffffff, want & 0xffffff);
            fails++;
        }
    }

    /* fuera de rango: r0 se queda 0 (retorno del gate) -> icono 0. */
    reset();
    got = draw_and_sample(0x22);
    want = 0x20 | 0x001000 | 0x100000 | 0xff000000;
    if (got != want) {
        printf("FALLO fuera-abajo: %06x\n", got & 0xffffff);
        fails++;
    }
    reset();
    got = draw_and_sample(0x3a);
    if (got != want) {
        printf("FALLO fuera-arriba: %06x\n", got & 0xffffff);
        fails++;
    }

    /* destino exacto 11x11 en (1,1): (12,1) y (1,12) intactos. */
    reset();
    draw_and_sample(0x23);
    if (px(12, 1) != 0 || px(1, 12) != 0 || px(2, 2) == 0) {
        printf("FALLO rect: %d %d %d\n", px(12, 1), px(1, 12), px(2, 2));
        fails++;
    }

    if (fails) {
        printf("FALLOS: %d\n", fails);
        return 1;
    }
    printf("OK 28 checks\n");
    return 0;
}
