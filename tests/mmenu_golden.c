/* Golden de mainMenuKey @0x2a324 + mainMenuTouch @0x2a3d0 (u321,
 * re-trazado Fase 2 [C05]: key exacto + touch con las 3 zonas del
 * binario — 4 cajas, zona back (w-0x24, 4, 0x1f, 0x1f), zona
 * gotoFaceBook sin efecto). Espejo independiente en mmenu_test.py.
 * audio_play_sfx se stubbea (audio.c exige raylib); se cuenta la
 * llamada play(0x1b). */
#include <stdio.h>
#include <stdlib.h>

#include "mainmenu.h"

static int sfx_last = -1;
static int sfx_count;

void audio_play_sfx(Audio *a, int id)
{
    (void)a;
    sfx_last = id;
    sfx_count++;
}

int main(void)
{
    static const int keys[] = { -1, -2, -5, -0x10, 0x30, 0x32, 0x38,
                                0x35, 0, 7 };
    static const int pts[][2] = { { 354, 85 },  { 354, 117 },
                                  { 354, 149 }, { 354, 181 },
                                  { 100, 100 }, { 459, 19 },
                                  { 30, 290 },  { 254, 69 },
                                  { 453, 34 },  { 476, 35 } };
    MainMenu *m = mainmenu_init("");
    int i;

    if (!m) return 1;
    for (i = 0; i < (int)(sizeof(keys) / sizeof(keys[0])); i++) {
        mainmenu_clear_pending(m);
        sfx_count = 0;
        m->cursor = (unsigned char)(i % 4);
        mainmenu_key(m, NULL, keys[i]);
        printf("K %d %d %d %d\n", keys[i], m->cursor,
               mainmenu_pending(m), sfx_count);
    }
    for (i = 0; i < (int)(sizeof(pts) / sizeof(pts[0])); i++) {
        mainmenu_clear_pending(m);
        sfx_count = 0;
        m->cursor = 2;
        mainmenu_touch(m, NULL, pts[i][0], pts[i][1]);
        printf("T %d %d %d %d %d\n", pts[i][0], pts[i][1], m->cursor,
               mainmenu_pending(m), sfx_count);
    }
    mainmenu_free(m);
    return 0;
}
