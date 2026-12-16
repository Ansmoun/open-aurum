/* Golden de PNG_Write_CRC @0x6bf3c (0x7bf3c): sello CRC32 de un chunk PNG.
 *
 * Trazado (u-BM5.65):
 *   0x6bf3c  PNG_Write_CRC(png, pos)
 *     - bl 0x6bea8: clen = BE32(png+pos) (lee 4 bytes big-endian del header);
 *     - bl 0x6bf0c: crc = crc32(png+pos+4, clen+4), bucle zlib estandar
 *       (init r4=-1; por byte: r6=(byte^r4)&0xff; r4=(r4>>8)^tabla[r6]);
 *       tabla 256 u32 en .bss (pool 0x6bf38 -> slot GOT 0x79e50 -> 0x1e9d00),
 *       construida en runtime por make_crc_table @0x6be3c (poly 0xedb88320,
 *       semilla r6=1, 8 shifts/entrada, stm r3!), con memset 0x400 previo
 *       (wrapper @0x6be7a: memset(r0,0,0x400) blx 0x1ad10 + bl 0x6be3c);
 *     - bl 0x6be94: escribe crc como BE32 en png+pos+8+clen
 *       (asrs #0x18/#0x10/#8 + strb x4), devuelve pos+8+clen+4 en r0.
 *
 * El driver reusa png_crc32/be32 del port (atlas.c incluido: son static) y
 * aplica el orden exacto del asm. El espejo python (pngcrc_test.py) replica
 * make_crc_table + el bucle de 0x6bf0c y contrasta contra zlib.crc32.
 *
 * Comandos:
 *   crc <hex>          crc32 del buffer -> "CRC %08x"
 *   wrap <pos> <hex>   aplica PNG_Write_CRC al chunk en pos -> "WRAP <hex>"
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "../port/src/atlas.c"

static void png_write_crc(uint8_t *png, size_t pos)
{
    uint32_t clen = be32(png + pos);
    uint32_t crc = png_crc32(png + pos + 4, clen + 4);
    uint8_t *p = png + pos + 8 + clen;
    p[0] = (uint8_t)(crc >> 24);
    p[1] = (uint8_t)(crc >> 16);
    p[2] = (uint8_t)(crc >> 8);
    p[3] = (uint8_t)crc;
}

static int hexval(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static size_t hexdecode(const char *s, uint8_t *out, size_t cap)
{
    size_t n = 0;
    while (s[0] && s[1]) {
        int hi = hexval((unsigned char)s[0]);
        int lo = hexval((unsigned char)s[1]);
        if (hi < 0 || lo < 0) break;
        if (n >= cap) break;
        out[n] = (uint8_t)((hi << 4) | lo);
        n++;
        s += 2;
    }
    return n;
}

int main(void)
{
    char line[8192];
    while (fgets(line, sizeof line, stdin)) {
        char *cmd = strtok(line, " \t\n");
        if (!cmd) continue;
        if (strcmp(cmd, "crc") == 0) {
            char *hex = strtok(NULL, " \t\n");
            uint8_t buf[4096];
            size_t n = hex ? hexdecode(hex, buf, sizeof buf) : 0;
            printf("CRC %08x\n", png_crc32(buf, n));
        } else if (strcmp(cmd, "wrap") == 0) {
            char *poss = strtok(NULL, " \t\n");
            char *hex = strtok(NULL, " \t\n");
            static uint8_t buf[4096];
            size_t n = hex ? hexdecode(hex, buf, sizeof buf) : 0;
            size_t pos = poss ? (size_t)strtoul(poss, NULL, 10) : 0;
            if (pos + 8 <= n) {
                uint32_t clen = be32(buf + pos);
                size_t need = pos + 8 + clen + 4;
                uint8_t *big = (uint8_t *)calloc(need, 1);
                memcpy(big, buf, n < need ? n : need);
                png_write_crc(big, pos);
                for (size_t i = 0; i < need; i++) printf("%02x", big[i]);
                printf("\n");
                free(big);
            } else {
                printf("ERR\n");
            }
        }
    }
    return 0;
}
