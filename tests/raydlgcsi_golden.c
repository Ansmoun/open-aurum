/* Golden de loadCutSceneImage @0x470c0 (u-BM5.69). Espejo insn a insn
 * del asm (ver raydlg.h; quirk del 5o call de la rama B: chequea
 * +0x10, escribe +0xc). createImage 0x60280 va como doble que graba
 * (offset de slot, path). Compila tests/raydlgcsi_golden.c + raydlg.c.
 *
 * argv: mode h0 h1 h2 h3 h4 h5 nullhook */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raydlg.h"

static unsigned short mode_v;
static unsigned int imgs[6];
static RayDlgCutsceneEnv env;

static int rec_slot[8];
static const char *rec_path[8];
static int rec_n;

static int stub_create(unsigned int *slot, const char *path)
{
    rec_slot[rec_n] = (int)((unsigned char *)slot -
                            (unsigned char *)imgs);
    rec_path[rec_n] = path;
    *slot = 0xCAFEu + (unsigned)rec_n;
    rec_n++;
    return 0;
}

int main(int argc, char **argv)
{
    int i;

    if (argc != 9)
        return 2;
    mode_v = (unsigned short)strtol(argv[1], 0, 0);
    for (i = 0; i < 6; i++)
        imgs[i] = (unsigned int)strtol(argv[2 + i], 0, 0);
    memset(&env, 0, sizeof env);
    env.mode = &mode_v;
    env.imgs = imgs;
    if (strtol(argv[8], 0, 0) == 0)
        env.create_image = stub_create;
    raydlg_load_cutscene_image(&env);
    printf("calls=%d", rec_n);
    for (i = 0; i < rec_n; i++)
        printf("|%d,%s", rec_slot[i], rec_path[i]);
    printf("|imgs=");
    for (i = 0; i < 6; i++)
        printf(i ? ",%u" : "%u", imgs[i]);
    printf("|log=");
    for (i = 0; i < env.log_n; i++)
        putchar(env.log[i]);
    printf("\n");
    return 0;
}
