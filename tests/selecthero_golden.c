/* Golden de selecthero.c (selectWeaponKey @0x3a938 + selectHeroTouch
 * @0x3a7b0, adaptacion del selector de heroe del estado 0x17).
 * Driver: el test python le pasa (root, modo, key|tx/ty, w/h, sel) y
 * compara (retval, selectHeroIdx final, sfx disparados) contra un espejo
 * independiente calculado desde el ELF original (selectWeaponKey
 * 0x3a938..0x3aa4a insn-a-insn y los 4 rects de selectHeroTouch §11 de
 * contract_unidades, con closePointToRect 0x22fac verificado: x<=px<=x+w
 * && y<=py<=y+h para coordenadas no negativas).
 *
 * Uso:
 *   selh <root> key <key> <sel>
 *   selh <root> touch <tx> <ty> <w> <h> <sel>
 *   selh <root> enter
 *
 * El size de pantalla para touch se fija igual que en juego: un paint
 * sobre un canvas w×h (selecthero_paint guarda m->w/m->h). Salida:
 * "ret=<n> sel=<n> sfx=<ids|->". El SFX se captura con un stub de
 * audio_play_sfx (el binario llama play(0x1b/0x1c, 0) @0x58a20).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raster.h"
#include "selecthero.h"
#include "uitext.h"

static int g_sfx[8];
static int g_nsfx;

void audio_play_sfx(Audio *a, int id)
{
    (void)a;
    if (g_nsfx < 8)
        g_sfx[g_nsfx++] = id;
}

int main(int argc, char **argv)
{
    if (argc < 3)
        return 2;
    SelectHero *m = selecthero_init(argv[1]);
    if (!m)
        return 3;
    int sel = 0;
    int ret = -1;

    if (strcmp(argv[2], "enter") == 0) {
        selecthero_enter(m, &sel);
    } else if (strcmp(argv[2], "key") == 0 && argc == 5) {
        sel = atoi(argv[4]);
        ret = selecthero_key(m, NULL, atoi(argv[3]), &sel);
    } else if (strcmp(argv[2], "touch") == 0 && argc == 8) {
        int w = atoi(argv[5]), h = atoi(argv[6]);
        Canvas *vp = canvas_new(w, h);
        UiTextList text;
        memset(&text, 0, sizeof text);
        sel = atoi(argv[7]);
        selecthero_paint(m, vp, &text, sel, NULL);
        ret = selecthero_touch(m, NULL, atoi(argv[3]), atoi(argv[4]), &sel);
        canvas_free(vp);
    } else {
        selecthero_free(m);
        return 2;
    }

    printf("ret=%d sel=%d sfx=", ret, sel);
    if (g_nsfx == 0) {
        printf("-");
    } else {
        for (int i = 0; i < g_nsfx; i++)
            printf("%s%x", i ? "," : "", g_sfx[i]);
    }
    printf("\n");
    selecthero_free(m);
    return 0;
}
