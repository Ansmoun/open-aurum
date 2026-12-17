/* Golden de createNewUnitImage @0x434e4 (contract_unidades §16, u539).
 *
 * CLI: cnuimage <caso>   Casos: g7, g12, g0, gneg.
 * Recurso sintetico (offset BE s32 + header count/cw/ch BE s16 + pares
 * (w,h) BE s16) y hooks que logean RES/CTX/FREE. Espejo independiente:
 * tests/createnewunitimage_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "atlas.h"

static unsigned char res_g7[64];
static unsigned char res_g12[80];
static unsigned char res_g0[16];
static unsigned char res_gneg[16];
static void *out_slots[16];
static void **out_base;
static AtlasUnitImgEnv env;

static int hk_res(const void *res, void **buf)
{
    *buf = (void *)(uintptr_t)res;
    printf("RES\n");
    return 0;
}

static int hk_b2i(const unsigned char *p, int off)
{
    return (signed char)p[off] << 24 | p[off + 1] << 16 |
           p[off + 2] << 8 | p[off + 3];
}

static int hk_b2s(const unsigned char *p, int off)
{
    return (signed char)p[off] << 8 | p[off + 1];
}

static int hk_ctx(void *dest, void *img, int x, int y, int w, int h)
{
    printf("CTX %d %d %d %d %d\n",
           (int)((void **)dest - out_base), x, y, w, h);
    (void)img;
    return 0;
}

static void hk_free(void *p)
{
    (void)p;
    printf("FREE\n");
}

static void put_header(unsigned char *r, int t, int count, int cw, int ch)
{
    r[0] = (unsigned char)(t >> 24);
    r[1] = (unsigned char)(t >> 16);
    r[2] = (unsigned char)(t >> 8);
    r[3] = (unsigned char)t;
    r[t] = (unsigned char)(count >> 8);
    r[t + 1] = (unsigned char)count;
    r[t + 2] = (unsigned char)(cw >> 8);
    r[t + 3] = (unsigned char)cw;
    r[t + 4] = (unsigned char)(ch >> 8);
    r[t + 5] = (unsigned char)ch;
}

static void put_pairs(unsigned char *r, int t, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        r[t + 6 + 4 * i] = (unsigned char)((10 + i) >> 8);
        r[t + 7 + 4 * i] = (unsigned char)(10 + i);
        r[t + 8 + 4 * i] = (unsigned char)((20 + i) >> 8);
        r[t + 9 + 4 * i] = (unsigned char)(20 + i);
    }
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "g7";
    int i;

    memset(out_slots, 0, sizeof out_slots);
    out_base = out_slots;
    memset(&env, 0, sizeof env);
    env.file_get_resource_data = hk_res;
    env.byte_to_int = hk_b2i;
    env.byte_to_short = hk_b2s;
    env.create_sub_texture = hk_ctx;
    env.knl_free = hk_free;

    put_header(res_g7, 8, 7, 20, 24);
    put_pairs(res_g7, 8, 7);
    put_header(res_g12, 8, 12, 16, 16);
    put_pairs(res_g12, 8, 12);
    put_header(res_g0, 8, 0, 20, 24);
    put_header(res_gneg, 8, -1, 20, 24);

    if (!strcmp(cs, "g7"))
        atlas_create_new_unit_image((void *)0x5000, res_g7, out_slots, &env);
    else if (!strcmp(cs, "g12"))
        atlas_create_new_unit_image((void *)0x5000, res_g12, out_slots, &env);
    else if (!strcmp(cs, "g0"))
        atlas_create_new_unit_image((void *)0x5000, res_g0, out_slots, &env);
    else if (!strcmp(cs, "gneg"))
        atlas_create_new_unit_image((void *)0x5000, res_gneg, out_slots, &env);
    else
        return 2;
    (void)i;
    return 0;
}
