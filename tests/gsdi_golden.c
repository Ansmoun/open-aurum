/* Golden de getSetNameDefineIdx @0x5c258 (u316, re-trazado Fase 2 [C05]):
 * cadenas de bloque por estado (unit[0x96]) vs paperdoll_state_block_full.
 * Construye un AnimData sintetico con longitudes de bloque controladas
 * (3 configs para activar todos los fallbacks de las cadenas) y vuelca
 * el bloque elegido por state x dir x is_hero. Espejo independiente en
 * gsdi_test.py (cadenas copiadas insn a insn del asm). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "datfile.h"
#include "paperdoll.h"

#define NB 24

static AnimData *ad;

static void set_lens(const int *lens)
{
    int b, off = 0;

    for (b = 0; b < NB; b++) {
        ad->off[0][b] = off;
        ad->flat[0][off] = (unsigned char)lens[b];
        memset(ad->flat[0] + off + 1, 0x80 + b, (size_t)lens[b]);
        off += 1 + lens[b];
    }
}

static void run(const char *tag, int is_hero)
{
    static const int states[] = { 0, 1, 2, 3, 4, 5, 6, 0xb, 0xc, 0xe, 0x2d };
    int i, d;

    for (i = 0; i < (int)(sizeof(states) / sizeof(states[0])); i++)
        for (d = 0; d < 4; d++)
            printf("%s %d %d %d %d\n", tag, states[i], d, is_hero,
                   paperdoll_state_block_full(&(Paperdoll){ .anim = ad, .entry = 0 },
                                              states[i], d, is_hero));
}

int main(void)
{
    static const int all[] = { 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
                               3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };
    static const int only0[] = { 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    /* vacios: 4-7, 12-15 (cadenas de 1/2/4/5-noheroe/0xe caen a dir o 0). */
    static const int holes[] = { 2, 2, 2, 2, 0, 0, 0, 0, 2, 2, 2, 2,
                                 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2 };

    ad = calloc(1, sizeof(AnimData));
    ad->count = 1;
    ad->n = calloc(NB, sizeof(int));
    ad->flat = calloc(1, sizeof(uint8_t *));
    ad->off = calloc(1, sizeof(int *));
    ad->n[0] = NB;
    ad->flat[0] = calloc((size_t)NB * 8, 1);
    ad->off[0] = calloc(NB, sizeof(int));

    set_lens(all);
    run("A", 1);
    run("A", 0);
    set_lens(only0);
    run("B", 1);
    run("B", 0);
    set_lens(holes);
    run("C", 1);
    run("C", 0);
    return 0;
}
