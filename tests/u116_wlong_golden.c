/* u116_wlong_golden.c — conductor dorado de save_write_data_long
 * (writeDataLong @ELF 0x496b8..0x498de, u116). Compila junto a
 * port/src/save.c (no toca tests/save_golden.c de BRAVO). Lee
 * comandos por stdin, traza determinista; el espejo independiente es
 * tests/save_wlong_test.py (formula recalculada en Python desde el
 * asm, sin llamar al C).
 *
 * Comandos:
 *   init        resetea buffer 0x1000 a cero, pos = 0 -> "P 0"
 *   pos <v>     fija el cursor -> "P <pos>"
 *   long <v>    save_write_data_long(v) -> "P <pos tras escribir>"
 *   dump <n>    "D <hex de buf[0..n-1]>"
 */
#include <stdio.h>
#include <string.h>

#include "save.h"

static SaveCtx C;
static unsigned char buf[0x1000];

/* Stub de enlace: este driver no ejercita loadData, y el fallback real
 * de save.c (u113, bl 0x284cc @0x5ded4) tiraria de inventory.c entero.
 * save_write_data_long @0x496b8 no llama a nada. */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
}

int main(void)
{
    char cmd[64];

    C.buf = buf;
    C.pos = 0;
    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(buf, 0, sizeof buf);
            C.buf = buf;
            C.pos = 0;
            printf("P 0\n");
        } else if (!strcmp(cmd, "pos")) {
            int p;
            if (scanf("%d", &p) != 1)
                return 2;
            C.pos = p;
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "long")) {
            long long v;
            if (scanf("%lld", &v) != 1)
                return 2;
            save_write_data_long(&C, v);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "dump")) {
            int n, i;
            if (scanf("%d", &n) != 1)
                return 2;
            printf("D ");
            for (i = 0; i < n; i++)
                printf("%02x", buf[i]);
            printf("\n");
        } else {
            return 2;
        }
    }
    return 0;
}
