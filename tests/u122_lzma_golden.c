/* u122_lzma_golden.c — conductor dorado de decodeLZMAImage
 * @ELF 0x6b050 (u122). En el binario es un stub vacio: bx lr
 * @0x6b050 y SIN callers bl en .text 0x1ad00..0x6f000 (escaneo de
 * encodings BL Thumb-2). El port (save_decode_lzma_image) es un
 * no-op 1:1; este conductor demuestra caja negra que NO toca
 * memoria: escribe bytes conocidos en un buffer, llama a la
 * funcion y comprueba que el buffer queda identico. Traza
 * determinista por stdin; el espejo independiente es
 * tests/save_lzma_test.py (no llama al C).
 *
 * Comandos:
 *   init           resetea el buffer de trabajo a un patron fijo
 *   lzma           save_decode_lzma_image -> "Z"
 *   rd <off> <n>   vuelca n bytes del buffer "D <hh..>"
 */
#include <stdio.h>
#include <string.h>

#include "save.h"

static unsigned char work[0x40];

/* stub de enlace: este driver no ejercita loadData (el fallback real
 * de save.c, u113 bl 0x284cc @0x5ded4, tiraria de inventory.c). */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
}

static void hexdump(const unsigned char *p, int n)
{
    int i;

    printf("D");
    for (i = 0; i < n; i++)
        printf(" %02x", p[i]);
    printf("\n");
}

int main(void)
{
    char cmd[64];
    int i;

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            for (i = 0; i < 0x40; i++)
                work[i] = (unsigned char)(i * 7 + 3);
        } else if (!strcmp(cmd, "lzma")) {
            save_decode_lzma_image();
            printf("Z\n");
        } else if (!strcmp(cmd, "rd")) {
            int off, n;

            scanf("%d %d", &off, &n);
            hexdump(work + off, n);
        }
    }
    return 0;
}
