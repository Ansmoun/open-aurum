/* Golden de drawGameUIDialogueBox @0x618ac (u-BM5.68). Espejo insn a
 * insn del asm (ver raydlg.h). El inner 0x6131c va como doble que
 * graba los 8 args; GRP_SetAlign es REAL (grp.c). Compila
 * tests/raydlgbox_golden.c + raydlg.c + grp.c + raster.c.
 *
 * argv: x y w h a5 a6 a7 aux8 nullhooks (nullhooks 1 -> draw_inner
 * NULL). st_aux = [aux8, 0, 0, 0]; st_box se inicializa a 0 excepto
 * box[13] = -777 (canario: la funcion no debe tocarlo). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raydlg.h"

static int st_aux[4];
static int st_box[16];
static RayDlgBoxEnv env;

static void stub_inner(int x, int y, int w, int h, int aux8, int *st,
                       int off, int mode)
{
    (void)x; (void)y; (void)w; (void)h; (void)aux8; (void)st;
    (void)off; (void)mode;
}

int main(int argc, char **argv)
{
    int i;

    if (argc != 10)
        return 2;
    st_aux[2] = (int)strtol(argv[8], 0, 0);
    memset(&env, 0, sizeof env);
    env.st_aux = st_aux;
    env.st_box = st_box;
    st_box[13] = -777;
    if (strtol(argv[9], 0, 0) == 0)
        env.draw_inner = stub_inner;
    raydlg_draw_game_ui_dialogue_box(&env,
                                     (int)strtol(argv[1], 0, 0),
                                     (int)strtol(argv[2], 0, 0),
                                     (int)strtol(argv[3], 0, 0),
                                     (int)strtol(argv[4], 0, 0),
                                     (int)strtol(argv[5], 0, 0),
                                     (int)strtol(argv[6], 0, 0),
                                     (int)strtol(argv[7], 0, 0));
    printf("box=");
    for (i = 0; i < 16; i++)
        printf(i ? ",%d" : "%d", st_box[i]);
    printf("|n=%d|", env.inner_n);
    for (i = 0; i < env.inner_n; i++)
        printf(i ? ",%d" : "%d", env.inner_args[i]);
    printf("\n");
    return 0;
}
