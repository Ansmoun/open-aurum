#include "atlas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static uint16_t be16(const uint8_t *p) { return (uint16_t)((p[0] << 8) | p[1]); }
static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* CRC32 de chunks PNG (createChangePaletteImage -> PNG_Write_CRC). */
static uint32_t png_crc32(const uint8_t *data, size_t n)
{
    uint32_t c = 0xffffffffu;
    for (size_t i = 0; i < n; i++) {
        c ^= data[i];
        for (int k = 0; k < 8; k++)
            c = (c >> 1) ^ (0xedb88320u & (uint32_t)(-(int32_t)(c & 1)));
    }
    return c ^ 0xffffffffu;
}

/* Carga el PNG en memoria y sustituye la PLTE por la paleta de la variante
 * (createChangePaletteImage @0x701d4: memcpy(png+pltePos+8, dat+offset, n*3)).
 * Devuelve el buffer PNG (malloc) o NULL si falla. */
static uint8_t *load_png_with_variant(const char *png_path, const uint8_t *dat,
                                      size_t dat_len, int variant, size_t *out_len)
{
    FILE *f = fopen(png_path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long fsz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *png = malloc((size_t)fsz);
    if (fread(png, 1, (size_t)fsz, f) != (size_t)fsz) { free(png); fclose(f); return NULL; }
    fclose(f);

    if (variant < 0) { *out_len = (size_t)fsz; return png; }

    int count = dat[4];
    uint32_t pal_off = 0;
    int found = 0;
    for (int i = 0; i < count; i++) {
        size_t e = 5 + (size_t)i * 5;
        if (e + 5 > dat_len) break;
        if (dat[e] == variant) { pal_off = be32(dat + e + 1); found = 1; break; }
    }
    if (!found) { free(png); return NULL; }

    /* localizar chunk PLTE: tras IHDR (8 + 4+4+13+4) */
    size_t pos = 8;
    while (pos + 8 <= (size_t)fsz) {
        uint32_t clen = be32(png + pos);
        if (memcmp(png + pos + 4, "PLTE", 4) == 0) break;
        pos += 12 + clen;
    }
    if (pos + 8 > (size_t)fsz) { free(png); return NULL; }
    uint32_t n = be32(png + pos);
    if (pos + 8 + n > (size_t)fsz || pal_off + n > dat_len) { free(png); return NULL; }
    memcpy(png + pos + 8, dat + pal_off, n);
    uint32_t crc = png_crc32(png + pos + 4, n + 4);
    *(uint32_t *)(png + pos + 8 + n) = __builtin_bswap32(crc);
    *out_len = (size_t)fsz;
    return png;
}

Atlas *atlas_load_variant(const char *dat_path, const char *png_path, int variant)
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
    size_t png_len = 0;
    uint8_t *png_bytes = load_png_with_variant(png_path, d, (size_t)fsz, variant, &png_len);
    free(d);
    if (!png_bytes) {
        fprintf(stderr, "atlas_load: PNG falla %s\n", png_path);
        atlas_free(a);
        return NULL;
    }
    int channels;
    a->png = stbi_load_from_memory(png_bytes, (int)png_len, &a->png_w, &a->png_h, &channels, 4);
    free(png_bytes);
    if (!a->png) {
        fprintf(stderr, "atlas_load: decodificacion falla %s\n", png_path);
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

/* createNewUnitImage @0x434e4 (u539; ver contract_unidades §16 corregido y
 * cabecera en atlas.h). */
void atlas_create_new_unit_image(void *img, const void *res, void **tex_out,
                                 const AtlasUnitImgEnv *env)
{
    void *buf = NULL;
    int t, count, cw, ch, i, off;
    const unsigned char *ubuf;

    env->file_get_resource_data(res, &buf);
    ubuf = buf;
    t = env->byte_to_int(ubuf, 0);
    count = env->byte_to_short(ubuf, t);
    cw = env->byte_to_short(ubuf, t + 2);
    ch = env->byte_to_short(ubuf, t + 4);
    off = t + 6;
    for (i = 0; i < count; i++) {
        int w = env->byte_to_short(ubuf, off);
        int h = env->byte_to_short(ubuf, off + 2);
        env->create_sub_texture(tex_out, img, (i % 5) * cw, (i / 5) * ch,
                                w, h);
        off += 4;
        tex_out++;
    }
    env->knl_free(buf);
}
