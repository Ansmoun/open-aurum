#include "cutscene.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* sprintf @setCutScene: "res/cutsceneData/cutsceneData_%d.dat". FILE
 * GetResourceData devuelve el asset completo; el stream de readDataShort
 * recorre el fichero. Asm (ELF 0x2516c): total = cabecera/6 (idiv 6 en
 * 0x351a6..0x351a8) y cada step = malloc(0xc) + 6 readDataShort
 * (0x351d6..0x351f2). checkFinishScene[i] = 0 en la carga (0x351c0..0x351c8
 * almacena r2=0); runCutScene marca 1 al completar. */
int cutscene_set(CutScene *cs, const char *assets_root, int id)
{
    char path[512];
    snprintf(path, sizeof path, "%s/cutsceneData/cutsceneData_%d.dat",
             assets_root, id);
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    unsigned char raw[3 + CUTSCENE_MAX_STEPS * 12];
    size_t size = fread(raw, 1, sizeof raw, f);
    fclose(f);
    if (size < 3)
        return -1;

    unsigned hdr = (unsigned)raw[1] | ((unsigned)raw[2] << 8);
    int total = (int)hdr / 6;      /* idiv 6 de setCutScene @0x351a6 */
    int size_total = (int)(size - 3) / 12;
    if (size_total < total)        /* recorte defensivo si el asset es corto */
        total = size_total;
    if (total > CUTSCENE_MAX_STEPS)
        total = CUTSCENE_MAX_STEPS;

    cs->id = id;
    cs->total = total;
    for (int i = 0; i < total; i++) {
        memcpy(cs->steps[i], raw + 3 + i * 12, 12);
        cs->check_finish[i] = 0;   /* checkFinishScene[i] = 0 (init 0x351c0) */
    }
    cs->count = 0;                 /* cutSceneDataCount = 0 */
    cs->effect_counter = -1;       /* cutSceneEffectCounter = -1 */
    cs->pass = 0;                  /* passCutScene = 0 */
    cs->init = 1;                  /* cutSceneInit = 1 */
    return 0;
}
