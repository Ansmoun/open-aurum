/* Golden de createChangePaletteImage @0x601d4 (u-D4; trazado en atlas.h).
 *
 * CLI: changepal <caso>  Casos: match, fallback, neg, negpal.
 * PNG sintetico con chunk PLTE (2 colores) + mapa de paletas sintetico
 * (header 4 B + n (s8) + records 5 B: id (s8) + off BE32; paletas de 6 B).
 * Hooks que logean y esnifan el PNG mutado (chunk PLTE + CRC en hex).
 * Espejo independiente: tests/changepal_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "atlas.h"

static unsigned char res_map[64];
static unsigned char res_png[64];
static unsigned char png_copy[64];

static void *hk_create_image(const void *a, const void *b)
{
    printf("CREATE_IMAGE %d %d\n", a == (const void *)res_png,
           b == (const void *)res_png);
    return (void *)0x1111;
}

static void *hk_create_data_image(const void *data, int handle)
{
    const unsigned char *d = (const unsigned char *)data;
    int pos = 8, len, i;
    for (;;) {
        if (d[pos + 4] == 'P' && d[pos + 5] == 'L' && d[pos + 6] == 'T' &&
            d[pos + 7] == 'E')
            break;
        pos += ((d[pos] << 24) | (d[pos + 1] << 16) | (d[pos + 2] << 8) |
                d[pos + 3]) + 12;
    }
    len = (d[pos] << 24) | (d[pos + 1] << 16) | (d[pos + 2] << 8) | d[pos + 3];
    printf("CREATE_DATA_IMAGE handle=%d pos=%d len=%d plte=", handle, pos,
           len);
    for (i = 0; i < len + 4; i++)
        printf("%02x", d[pos + 4 + i]);
    printf("\n");
    return (void *)0x2222;
}

static int hk_res(const void *res, void **buf)
{
    if (res == (const void *)res_map) {
        *buf = (void *)res_map;
        printf("RES map\n");
        return 77;
    }
    memcpy(png_copy, res_png, sizeof res_png);
    *buf = png_copy;
    printf("RES png\n");
    return 55;
}

static void hk_free(void *p)
{
    printf("FREE %s\n", p == (void *)png_copy ? "png" :
                        p == (void *)res_map ? "map" : "?");
}

static AtlasPalEnv env;

static void put_be32(unsigned char *p, int v)
{
    p[0] = (unsigned char)(v >> 24);
    p[1] = (unsigned char)(v >> 16);
    p[2] = (unsigned char)(v >> 8);
    p[3] = (unsigned char)v;
}

/* PNG minimo: sig + IHDR (len 13) + PLTE (len 6: 2 colores x3) + IEND. */
static void build_png(int r0, int g0, int b0, int r1, int g1, int b1)
{
    memcpy(res_png, "\x89PNG\r\n\x1a\n", 8);
    put_be32(res_png + 8, 13);
    memcpy(res_png + 12, "IHDR", 4);
    put_be32(res_png + 24, 0);
    put_be32(res_png + 33, 6);
    memcpy(res_png + 37, "PLTE", 4);
    res_png[41] = (unsigned char)r0;
    res_png[42] = (unsigned char)g0;
    res_png[43] = (unsigned char)b0;
    res_png[44] = (unsigned char)r1;
    res_png[45] = (unsigned char)g1;
    res_png[46] = (unsigned char)b1;
    put_be32(res_png + 47, 0);
    memcpy(res_png + 51, "IEND", 4);
    put_be32(res_png + 55, 0);
}

/* Mapa: 4 B header + n (s8) + records 5 B (id s8, off BE32) + paletas. */
static void build_map(int n, const int *ids, const int *offs,
                      const unsigned char *pals, int pals_len)
{
    int i;
    memset(res_map, 0, sizeof res_map);
    res_map[0] = 'P';
    res_map[1] = 'A';
    res_map[2] = 'L';
    res_map[3] = 'M';
    res_map[4] = (unsigned char)n;
    for (i = 0; i < n; i++) {
        res_map[5 + 5 * i] = (unsigned char)(signed char)ids[i];
        put_be32(res_map + 6 + 5 * i, offs[i]);
    }
    memcpy(res_map + 16, pals, (size_t)pals_len);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "match";
    unsigned char pals[18] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60,
                              0xAA, 0xBB, 0xCC, 0x01, 0x02, 0x03,
                              0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x11};

    memset(&env, 0, sizeof env);
    env.file_get_resource_data = hk_res;
    env.create_image = hk_create_image;
    env.create_data_image = hk_create_data_image;
    env.knl_free = hk_free;

    if (!strcmp(cs, "match")) {
        int ids[2] = {1, 0};
        int offs[2] = {16, 22};
        build_png(0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00);
        build_map(2, ids, offs, pals, 18);
        atlas_create_change_palette_image(res_map, res_png, 1, &env);
    } else if (!strcmp(cs, "fallback")) {
        int ids[2] = {1, 0};
        int offs[2] = {16, 22};
        build_png(0x01, 0x02, 0x03, 0x04, 0x05, 0x06);
        build_map(2, ids, offs, pals, 18);
        atlas_create_change_palette_image(res_map, res_png, 9, &env);
    } else if (!strcmp(cs, "neg")) {
        int ids[3] = {1, 0, -2};
        int offs[3] = {16, 22, 28};
        build_png(0, 0, 0, 0, 0, 0);
        build_map(3, ids, offs, pals, 18);
        atlas_create_change_palette_image(res_map, res_png, -2, &env);
    } else if (!strcmp(cs, "negpal")) {
        int ids[2] = {1, 0};
        int offs[2] = {16, 22};
        build_png(0, 0, 0, 0, 0, 0);
        build_map(2, ids, offs, pals, 18);
        atlas_create_change_palette_image(res_map, res_png, -3, &env);
    } else {
        return 2;
    }
    return 0;
}
