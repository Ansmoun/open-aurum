#include "atlas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static uint16_t be16(const uint8_t *p) { return (uint16_t)((p[0] << 8) | p[1]); }

Atlas *atlas_load(const char *dat_path, const char *png_path)
{
    FILE *f = fopen(dat_path, "rb");
    if (!f) return NULL;
    uint8_t hdr[4];
    if (fread(hdr, 1, 4, f) != 4) { fclose(f); return NULL; }
    uint32_t hp = ((uint32_t)hdr[0] << 24) | ((uint32_t)hdr[1] << 16) |
                  ((uint32_t)hdr[2] << 8) | hdr[3];
    fseek(f, 0, SEEK_END);
    long fsz = ftell(f);
    if ((long)hp + 6 > fsz) { fclose(f); return NULL; }
    uint8_t *d = malloc((size_t)fsz);
    fseek(f, 0, SEEK_SET);
    if (fread(d, 1, (size_t)fsz, f) != (size_t)fsz) { free(d); fclose(f); return NULL; }
    fclose(f);

    Atlas *a = calloc(1, sizeof(Atlas));
    a->n = be16(d + hp);
    a->fw = be16(d + hp + 2);
    a->fh = be16(d + hp + 4);
    a->wh = malloc(sizeof(uint16_t) * 2 * (size_t)a->n);
    for (int i = 0; i < a->n; i++) {
        a->wh[i * 2] = be16(d + hp + 6 + i * 4);
        a->wh[i * 2 + 1] = be16(d + hp + 6 + i * 4 + 2);
    }
    free(d);

    int channels;
    a->png = stbi_load(png_path, &a->png_w, &a->png_h, &channels, 4);
    if (!a->png) {
        fprintf(stderr, "atlas_load: PNG falla %s\n", png_path);
        atlas_free(a);
        return NULL;
    }
    return a;
}

void atlas_free(Atlas *a)
{
    if (!a) return;
    free(a->wh);
    stbi_image_free(a->png);
    free(a);
}

uint8_t *image_load_png(const char *path, int *w, int *h)
{
    int ch;
    uint8_t *raw = stbi_load(path, w, h, &ch, 4);
    if (!raw) return NULL;
    size_t sz = (size_t)(*w) * (*h) * 4;
    uint8_t *out = malloc(sz);
    if (!out) { stbi_image_free(raw); return NULL; }
    memcpy(out, raw, sz);
    stbi_image_free(raw);
    return out;
}

uint8_t *atlas_sprite(const Atlas *a, int idx, int *w, int *h)
{
    if (idx < 0 || idx >= a->n) return NULL;
    int sw = a->wh[idx * 2], sh = a->wh[idx * 2 + 1];
    int cx = (idx % 5) * a->fw, cy = (idx / 5) * a->fh;
    uint8_t *out = malloc((size_t)sw * sh * 4);
    for (int y = 0; y < sh; y++) {
        for (int x = 0; x < sw; x++) {
            int px = cx + x, py = cy + y;
            const uint8_t *s;
            uint8_t o[4] = {0, 0, 0, 0};
            if (px < a->png_w && py < a->png_h)
                s = a->png + ((size_t)py * a->png_w + px) * 4;
            else
                s = o;
            memcpy(out + ((size_t)y * sw + x) * 4, s, 4);
        }
    }
    *w = sw; *h = sh;
    return out;
}
