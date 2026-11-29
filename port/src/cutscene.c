#include "cutscene.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* sprintf @setCutScene: "res/cutsceneData/cutsceneData_%d.dat". FILE
 * GetResourceData devuelve el asset completo; el stream de readDataShort
 * recorre el fichero (saveArray + writePoint). total = cabecera/3 ==
 * (size-3)/6 en los 16 ficheros reales. */
int cutscene_set(CutScene *cs, const char *assets_root, int id)
{
    char path[512];
    snprintf(path, sizeof path, "%s/cutsceneData/cutsceneData_%d.dat",
             assets_root, id);
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    unsigned char raw[3 + CUTSCENE_MAX_STEPS * 6];
    size_t size = fread(raw, 1, sizeof raw, f);
    fclose(f);
    if (size < 3)
        return -1;

    unsigned hdr = (unsigned)raw[1] | ((unsigned)raw[2] << 8);
    int total = (int)(size - 3) / 6;
    int hdr_total = (int)hdr / 3;
    if (hdr_total < total)   /* el fichero manda (header = 3*total) */
        total = hdr_total;
    if (total > CUTSCENE_MAX_STEPS)
        total = CUTSCENE_MAX_STEPS;

    cs->id = id;
    cs->total = total;
    for (int i = 0; i < total; i++) {
        memcpy(cs->steps[i], raw + 3 + i * 6, 6);
        cs->check_finish[i] = 1;   /* checkFinishScene[i] = 1 */
    }
    cs->count = 0;                 /* cutSceneDataCount = 0 */
    cs->effect_counter = -1;       /* cutSceneEffectCounter = -1 */
    cs->pass = 0;                  /* passCutScene = 0 */
    cs->init = 1;                  /* cutSceneInit = 1 */
    return 0;
}
