/* u121_datakey_golden.c — conductor dorado de encodeDataWithKey
 * @ELF 0x6e7bc..0x6e7ec, decodeDataWithKey @0x6e878..0x6e8a8,
 * getStartDataP @0x6b3a0 y MyReadFile @0x6b030..0x6b04e (u121).
 * Compila junto a port/src/save.c (no toca tests/save_golden.c de
 * BRAVO). Comandos por stdin; traza determinista; el espejo
 * independiente es tests/save_datakey_test.py (formula recalculada
 * en Python desde el asm, sin llamar al C).
 *
 * Comandos:
 *   init              resetea buffer de trabajo y cursor de stream
 *   wb <off> <hh..> end     escribe bytes en el buffer de trabajo
 *   rd <off> <n>      vuelca n bytes del buffer "D <hh..>"
 *   enc <start> <len> <hh..> end   encodeDataWithKey con key hex
 *   dec <start> <len> <hh..> end   decodeDataWithKey con key hex
 *   sdset <v>         escribe el valor del slot 0x79e2c
 *   gsdp              getStartDataP -> "R <v>"
 *   mbase <hh..> end  carga el stream de MyReadFile
 *   mrf <off> <len>   MyReadFile -> "R <len>" + "D <hh..>" dst +
 *                     "P <avance>" (cursor relativo al stream)
 *                     + "B <hh..>" bytes del stream sin leer
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "save.h"

static SaveCtx C;
static uint8_t work[0x100];
static uint8_t stream[0x100];
static int stream_n;
static intptr_t cursor;
static void *sd_slot;

/* stub de enlace: este driver no ejercita loadData (el fallback real
 * de save.c, u113 bl 0x284cc @0x5ded4, tiraria de inventory.c). */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
}

static void parse_hex(unsigned char *dst, int *n)
{
    char tok[8192];

    *n = 0;
    while (scanf("%8191s", tok) == 1 && strcmp(tok, "end") != 0) {
        int k;

        for (k = 0; tok[k] && tok[k + 1]; k += 2) {
            unsigned v;

            sscanf(tok + k, "%2x", &v);
            dst[(*n)++] = (unsigned char)v;
        }
    }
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

    memset(&C, 0, sizeof C);
    C.start_data_79e2c = &sd_slot;

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(work, 0, sizeof work);
            memset(stream, 0, sizeof stream);
            stream_n = 0;
            cursor = (intptr_t)stream;
            sd_slot = (void *)0;
        } else if (!strcmp(cmd, "wb")) {
            unsigned char tmp[0x100];
            int off, n;

            scanf("%d", &off);
            parse_hex(tmp, &n);
            memcpy(work + off, tmp, (size_t)n);
        } else if (!strcmp(cmd, "rd")) {
            int off, n;

            scanf("%d %d", &off, &n);
            hexdump(work + off, n);
        } else if (!strcmp(cmd, "enc") || !strcmp(cmd, "dec")) {
            unsigned char key[0x80];
            int start, len, klen;

            scanf("%d %d", &start, &len);
            parse_hex(key, &klen);
            key[klen] = 0;
            if (cmd[0] == 'e')
                save_encode_data_with_key(work, start, len, key);
            else
                save_decode_data_with_key(work, start, len, key);
        } else if (!strcmp(cmd, "sdset")) {
            long long v;

            scanf("%lld", &v);
            sd_slot = (void *)(size_t)v;
        } else if (!strcmp(cmd, "gsdp")) {
            printf("R %lld\n", (long long)(size_t)save_get_start_data_p(&C));
        } else if (!strcmp(cmd, "mbase")) {
            parse_hex(stream, &stream_n);
        } else if (!strcmp(cmd, "mrf")) {
            unsigned char dst[0x100];
            int off, len, r;

            scanf("%d %d", &off, &len);
            memset(dst, 0, sizeof dst);
            r = save_my_read_file(off, &cursor, dst, len);
            printf("R %d\n", r);
            if (len > 0)
                hexdump(dst, len);
            printf("P %d\n", (int)(cursor - (intptr_t)stream));
            printf("B");
            for (i = 0; i < stream_n; i++)
                printf(" %02x", stream[i]);
            printf("\n");
        }
    }
    return 0;
}
