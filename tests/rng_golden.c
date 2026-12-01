/* Golden de rng.c. Driver: siembra el estado xorshift y compara contra un
 * espejo python (tests/rng_test.py) que implementa lrand48 (LCG 48 bit,
 * estandar XSI) + el xorshift, desde el asm (NO desde el C del port).
 *
 * time() se interpone a constante para que la siembra srand48(time+estado)
 * sea determinista (el original la hace con el reloj real, .rel.plt
 * time @0x79f14).
 *
 * Uso:
 *   rng_golden get <n>                        -> r0 (consume lrand48 si n>0)
 *   rng_golden raw                            -> r0 con n=0 (solo xorshift)
 *   rng_golden decide <rate>                  -> r0
 *   rng_golden fluct <n>                      -> r0
 *   rng_golden seq <k> <n>                    -> k resultados de rng_get(n)
 *   rng_golden seqdecide <k> <rate>           -> k de decide_rate
 *   rng_golden seqraw <k>                     -> k x (r0 idx tab...) de get(0)
 * Cada ejecucion arranca con el estado del archivo (proceso nuevo).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "rng.h"

time_t time(time_t *t)
{
    (void)t;
    return 1000000;
}

int main(int argc, char **argv)
{
    int i;
    if (argc < 2) {
        fprintf(stderr, "uso insuficiente\n");
        return 2;
    }
    if (!strcmp(argv[1], "get")) {
        printf("%d\n", rng_get(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "raw")) {
        int r0 = rng_get(0);
        printf("%d %u", r0, rng_state_idx);
        for (i = 0; i < 16; i++)
            printf(" %u", rng_state_tab[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "decide")) {
        printf("%d\n", rng_decide_rate(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "fluct")) {
        printf("%d\n", rng_fluctuant(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "seq")) {
        int k = atoi(argv[2]);
        int n = atoi(argv[3]);
        for (i = 0; i < k; i++)
            printf("%d ", rng_get(n));
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "seqdecide")) {
        int k = atoi(argv[2]);
        int rate = atoi(argv[3]);
        for (i = 0; i < k; i++)
            printf("%d ", rng_decide_rate(rate));
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "seqraw")) {
        int k = atoi(argv[2]);
        for (i = 0; i < k; i++) {
            int r0 = rng_get(0);
            int s;
            printf("%d %u", r0, rng_state_idx);
            for (s = 0; s < 16; s++)
                printf(" %u", rng_state_tab[s]);
            printf("\n");
        }
        return 0;
    }
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
