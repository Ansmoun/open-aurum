/* dialog.c — replica de loadDialogBuffer @0x5a77c (parse) y de la seleccion
 * de ruta por idioma (sprintf @0x5a7b0-0x5a7c6).
 *
 * El motor lee con un cursor compartido (readDataByte/readDataShort/
 * readDataString @0x59a2c/0x59a50/0x59c60): u16 little-endian, payload crudo
 * + NUL. El buffer global del dialogo (malloc len+1 por entry) se libera con
 * clearDialogBuffer al recargar.
 */
#include "dialog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *read_file(const char *path, long *size)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = malloc(n ? (size_t)n : 1);
    if (!buf) { fclose(f); return NULL; }
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); fclose(f); return NULL; }
    fclose(f);
    *size = n;
    return buf;
}

Dialog *dialog_load(const char *path)
{
    long size;
    uint8_t *d = read_file(path, &size);
    if (!d) return NULL;

    long i = 0;
    int count = d[i]; i += 1;

    Dialog *dg = calloc(1, sizeof(Dialog));
    dg->count = count;
    dg->entries = calloc((size_t)(count ? count : 1), sizeof(DialogEntry));

    for (int e = 0; e < count; e++) {
        if (i + 4 > size) { dialog_free(dg); free(d); return NULL; }
        int speaker = d[i] | (d[i + 1] << 8); i += 2;
        int len = d[i] | (d[i + 1] << 8); i += 2;
        if (i + len > size) { dialog_free(dg); free(d); return NULL; }
        dg->entries[e].speaker = speaker;
        dg->entries[e].len = len;
        dg->entries[e].text = malloc((size_t)len + 1);
        memcpy(dg->entries[e].text, d + i, (size_t)len);
        dg->entries[e].text[len] = 0;
        i += len;
    }
    if (i != size) { dialog_free(dg); free(d); return NULL; }
    free(d);
    return dg;
}

void dialog_free(Dialog *d)
{
    if (!d) return;
    for (int e = 0; e < d->count; e++) free(d->entries[e].text);
    free(d->entries);
    free(d);
}

void dialog_scene_path(char *buf, int bufsize, const char *assets_root,
                       int lang, int scene)
{
    /* sprintf @0x5a7b0: lang 0 -> EDIADATA (EN), lang 2 -> JDIADATA (JP),
     * resto -> diaData (KO). El port anade lang 1 -> SDIADATA (ES, UTF-8,
     * generado por tools/pack_sdiadata.py). */
    if (lang == 0)
        snprintf(buf, (size_t)bufsize, "%s/EDIADATA%d.dat", assets_root, scene);
    else if (lang == 1)
        snprintf(buf, (size_t)bufsize, "%s/SDIADATA%d.dat", assets_root, scene);
    else if (lang == 2)
        snprintf(buf, (size_t)bufsize, "%s/JDIADATA%d.dat", assets_root, scene);
    else
        snprintf(buf, (size_t)bufsize, "%s/diaData/diaData_%d.dat", assets_root, scene);
}
