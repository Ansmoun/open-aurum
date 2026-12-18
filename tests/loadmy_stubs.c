/* stubs de link para loadmy_golden.c (paperdoll.c completo): las
 * funciones que paperdoll_load_my_* no ejercita tienen golden propio. */
#include <stddef.h>

#include "atlas.h"
#include "datfile.h"
#include "raster.h"

Define *define_load(const char *path)
{
    (void)path;
    return NULL;
}

AnimData *animdata_load(const char *path)
{
    (void)path;
    return NULL;
}

void define_free(Define *d)
{
    (void)d;
}

void animdata_free(AnimData *a)
{
    (void)a;
}

int anim_nblocks(const AnimData *a, int entry)
{
    (void)a;
    (void)entry;
    return 0;
}

int anim_block_len(const AnimData *a, int entry, int block)
{
    (void)a;
    (void)entry;
    (void)block;
    return 0;
}

const uint8_t *anim_block(const AnimData *a, int entry, int block)
{
    (void)a;
    (void)entry;
    (void)block;
    return NULL;
}

Atlas *atlas_load_variant(const char *dat_path, const char *png_path, int variant)
{
    (void)dat_path;
    (void)png_path;
    (void)variant;
    return NULL;
}

void atlas_free(Atlas *a)
{
    (void)a;
}

uint8_t *atlas_sprite(const Atlas *a, int idx, int *w, int *h)
{
    (void)a;
    (void)idx;
    (void)w;
    (void)h;
    return NULL;
}

void canvas_blit(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y)
{
    (void)dst;
    (void)src;
    (void)sw;
    (void)sh;
    (void)x;
    (void)y;
}

void canvas_blit_scaled(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y, int dw, int dh)
{
    (void)dst;
    (void)src;
    (void)sw;
    (void)sh;
    (void)x;
    (void)y;
    (void)dw;
    (void)dh;
}

void canvas_blit_tinted(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y, int mode, int r, int g, int b)
{
    (void)dst;
    (void)src;
    (void)sw;
    (void)sh;
    (void)x;
    (void)y;
    (void)mode;
    (void)r;
    (void)g;
    (void)b;
}
