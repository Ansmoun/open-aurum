/* datfile.h — parsers de los .dat de definicion del motor original.
 *
 * Formatos (verificados contra el binario, EOF exacto; ver README_HECHO.md):
 *   *DefineData.dat  : [flag=1][mult:u16 LE][count:u8] + count x [n:u8][n x mult B]
 *                      bpf = mult (body 19, head 5, resto 3); offsets i8.
 *   setNameDefine.dat: [flag=1][mult=11:u16 LE][count:u8] + count x [n:u8][n x 11 B]
 *   animDataDefine.dat:[flag=0][count:u8] + count x [n:u8][n x [len:u8][len B]]
 */
#ifndef DATFILE_H
#define DATFILE_H

#include <stdint.h>

typedef struct {
    int count;       /* numero de entradas (149) */
    int mult;        /* bytes por record */
    int *n;          /* records por entrada */
    uint8_t **data;  /* records aplanados por entrada (n[i] * mult bytes) */
} Define;

typedef struct {
    int count;       /* numero de entradas (149) */
    int *n;          /* bloques por entrada */
    uint8_t **flat;  /* bloques concatenados por entrada */
    int **off;       /* [entrada][bloque] = offset dentro de flat[entrada] */
} AnimData;

Define *define_load(const char *path);
AnimData *animdata_load(const char *path);

int anim_nblocks(const AnimData *a, int entry);
int anim_block_len(const AnimData *a, int entry, int block);
const uint8_t *anim_block(const AnimData *a, int entry, int block);

void define_free(Define *d);
void animdata_free(AnimData *a);

#endif
