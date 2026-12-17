/* Golden de newGameUnit @0x58c80 (contract_unidades §3, u529).
 *
 * CLI: newgameunit <fill> <type>
 * Rellena un record de 0x1e0 con <fill> (excepto u[0] y la palabra
 * del comboCount) y llama unitpool_new_game_unit. Dump:
 *   NGU <hex completo de los 0x1e0 bytes> CC <combo_count>
 * Espejo: tests/newgameunit_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unitpool.h"

int main(int argc, char **argv)
{
    static unsigned char u[0x1e0];
    static unsigned char combo;
    int fill, type, i;

    if (argc != 4) {
        fprintf(stderr, "uso: newgameunit <fill> <type>\n");
        return 2;
    }
    fill = (int)strtol(argv[2], NULL, 0);
    type = (int)strtol(argv[3], NULL, 0);
    memset(u, (unsigned char)fill, sizeof u);
    combo = 0x77;
    u[0] = 0;
    unitpool_new_game_unit(u, type, &combo);
    printf("NGU");
    for (i = 0; i < (int)sizeof u; i++)
        printf("%02x", u[i]);
    printf(" CC %d\n", combo);
    return 0;
}
