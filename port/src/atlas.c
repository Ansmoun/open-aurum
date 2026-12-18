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
 * (createChangePaletteImage @0x601d4, u-D4: memcpy(png+pltePos+8, map+off,
 * 3*count) con count = chunk_len/3; mapa: n=(s8)dat[4], record k en 5+5k =
 * id (s8) + off BE32; sin match -> off=0). Esta rutina host de
 * atlas_load_variant usa el MISMO layout, verificado insn a insn contra el
 * ELF (trazado u-D4 en atlas.h); la version 1:1 con hooks es
 * atlas_create_change_palette_image. Devuelve el buffer PNG (malloc) o NULL
 * si falla. */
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

/* ===== createChangePaletteImage @0x601d4 (u-D4) ===== */

/* PNG_ReadInt @0x6bea8 == UTIL_ByteToInt @0x6bd74 (codigo identico byte a
 * byte): BE32 con el PRIMER byte con signo. */
static int apal_read_int(const unsigned char *p, int off)
{
    return (int)(signed char)p[off] << 24 | p[off + 1] << 16 |
           p[off + 2] << 8 | p[off + 3];
}

/* PNG_Get_PLTE_POS @0x6bec0: walk de chunks desde 8; type en pos+4..pos+7
 * comparado byte a byte ('P','L','T','E'); siguiente = pos + len + 12. */
static int apal_plte_pos(const unsigned char *png)
{
    int pos = 8;
    for (;;) {
        const unsigned char *h = png + pos;
        if ((signed char)h[4] == 'P' && (signed char)h[5] == 'L' &&
            (signed char)h[6] == 'T' && (signed char)h[7] == 'E')
            return pos;
        pos += apal_read_int(png, pos) + 12;
    }
}

/* PNG_Get_PLTE_COUNT @0x6befc: read_int(png,pos)/3 con idiv con signo
 * (__aeabi_idiv 0x6e9b8). */
static int apal_plte_count(const unsigned char *png, int pos)
{
    return apal_read_int(png, pos) / 3;
}

/* PNG_Write_CRC @0x6bf3c: crc32 (0x6bf0c, zlib) sobre type+data del chunk
 * en pos, escrito BE (0x6be94) tras el data. */
static void apal_write_crc(unsigned char *png, int pos)
{
    int len = apal_read_int(png, pos);
    uint32_t crc = png_crc32(png + pos + 4, (size_t)len + 4);
    unsigned char *p = png + pos + 8 + len;
    p[0] = (unsigned char)(crc >> 24);
    p[1] = (unsigned char)(crc >> 16);
    p[2] = (unsigned char)(crc >> 8);
    p[3] = (unsigned char)crc;
}

/* createChangePaletteImage @0x601d4 (trazado completo en atlas.h). */
void *atlas_create_change_palette_image(const void *res_map, const void *res_png,
                                        int pal_id, const AtlasPalEnv *env)
{
    unsigned char *png = NULL;
    unsigned char *map = NULL;
    int png_handle = 0;
    void *out = NULL;
    int pos, count, off, n, k;

    if (pal_id < 0)
        return env->create_image(res_png, res_png); /* 0x601e8: r0=r1=res_png */
    png_handle = env->file_get_resource_data(res_png, (void **)&png); /* 0x601f0 */
    env->file_get_resource_data(res_map, (void **)&map);              /* 0x601fa */
    pos = apal_plte_pos(png);                                          /* 0x60200 */
    count = apal_plte_count(png, pos);                                 /* 0x60208 */
    n = (int)(signed char)map[4];                                     /* 0x60216 */
    off = 0;                                                          /* 0x6023e */
    for (k = 0; k < n; k++) {                                         /* 0x6021e */
        if ((int)(signed char)map[5 + 5 * k] == pal_id) {
            off = apal_read_int(map, 6 + 5 * k);                       /* 0x60230 */
            break;
        }
    }
    memcpy(png + pos + 8, map + off, (size_t)count * 3);              /* 0x60250 */
    apal_write_crc(png, pos);                                          /* 0x60254 */
    out = env->create_data_image(png, png_handle);                    /* 0x60260 */
    (void)apal_read_int(map, 0);                                       /* 0x6026a */
    env->knl_free(map);                                               /* 0x6026e */
    env->knl_free(png);                                               /* 0x60274 */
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
