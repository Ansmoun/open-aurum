/* define_load / animdata_load — replica del parseo del motor original.
 *
 * Evidencia binaria: la carga salta el byte COUNT tras leer [flag][mult]
 * (iVar5 = iVar5 + 1 en checkAndCreateSetAndAnim / checkAndCreate*).
 * El parse falla (abort) si el archivo no se consume hasta EOF exacto.
 */
#include "datfile.h"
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

Define *define_load(const char *path)
{
    long size;
    uint8_t *d = read_file(path, &size);
    if (!d) { fprintf(stderr, "define_load: no se pudo abrir %s\n", path); return NULL; }

    Define *def = calloc(1, sizeof(Define));
    long i = 0;
    int mult = 1;
    int flag = d[i]; i += 1;
    if (flag == 1) {
        mult = d[i] | (d[i + 1] << 8); i += 2;
    }
    int count = d[i]; i += 1;

    def->count = count;
    def->mult = mult;
    def->n = calloc((size_t)count, sizeof(int));
    def->data = calloc((size_t)count, sizeof(uint8_t *));
    for (int e = 0; e < count; e++) {
        int n = d[i]; i += 1;
        def->n[e] = n;
        def->data[e] = malloc((size_t)(n * mult > 0 ? n * mult : 1));
        memcpy(def->data[e], d + i, (size_t)(n * mult));
        i += (long)n * mult;
    }
    if (i != size) {
        fprintf(stderr, "define_load: %s no consume EOF exacto (%ld de %ld)\n", path, i, size);
        define_free(def); free(d); return NULL;
    }
    free(d);
    return def;
}

AnimData *animdata_load(const char *path)
{
    long size;
    uint8_t *d = read_file(path, &size);
    if (!d) { fprintf(stderr, "animdata_load: no se pudo abrir %s\n", path); return NULL; }

    AnimData *a = calloc(1, sizeof(AnimData));
    long i = 0;
    int flag = d[i]; i += 1;           /* flag = 0 */
    (void)flag;
    int count = d[i]; i += 1;

    a->count = count;
    a->n = calloc((size_t)count, sizeof(int));
    a->flat = calloc((size_t)count, sizeof(uint8_t *));
    a->off = calloc((size_t)count, sizeof(int *));
    for (int e = 0; e < count; e++) {
        int n = d[i]; i += 1;
        a->n[e] = n;
        a->off[e] = calloc((size_t)(n ? n : 1), sizeof(int));
        long start = i;
        for (int b = 0; b < n; b++) {
            a->off[e][b] = (int)(i - start);
            int len = d[i]; i += 1;
            i += len;
        }
        long total = i - start;
        a->flat[e] = malloc((size_t)(total ? total : 1));
        memcpy(a->flat[e], d + start, (size_t)total);
    }
    if (i != size) {
        fprintf(stderr, "animdata_load: %s no consume EOF exacto (%ld de %ld)\n", path, i, size);
        animdata_free(a); free(d); return NULL;
    }
    free(d);
    return a;
}

int anim_nblocks(const AnimData *a, int entry) { return a->n[entry]; }

int anim_block_len(const AnimData *a, int entry, int block)
{
    int off = a->off[entry][block];
    return a->flat[entry][off];
}

const uint8_t *anim_block(const AnimData *a, int entry, int block)
{
    int off = a->off[entry][block];
    return a->flat[entry] + off + 1;
}

void define_free(Define *d)
{
    if (!d) return;
    for (int e = 0; e < d->count; e++) free(d->data[e]);
    free(d->data); free(d->n); free(d);
}

void animdata_free(AnimData *a)
{
    if (!a) return;
    for (int e = 0; e < a->count; e++) {
        free(a->flat[e]);
        free(a->off[e]);
    }
    free(a->flat); free(a->off); free(a->n); free(a);
}
