/* atlas.h — atlas de sprites: cabecera .dat + PNG, recorte por subtextura.
 *
 * createNewUnitImage @0x534e4 (Ghidra): grid de 5 columnas;
 * sprite i = (i%5*fw, i/5*fh, w_i, h_i). El par del header es el TAMANO (w,h)
 * del sprite; el contenido esta anclado a la esquina sup-izq de la celda.
 */
#ifndef ATLAS_H
#define ATLAS_H

#include <stdint.h>

typedef struct {
    int n;
    uint16_t fw, fh;      /* celda del grid */
    uint16_t *wh;         /* n pares (w,h) */
    uint8_t *png;         /* PNG completo en RGBA */
    int png_w, png_h;
} Atlas;

Atlas *atlas_load_variant(const char *dat_path, const char *png_path, int variant);
void atlas_free(Atlas *a);

/* Devuelve un sprite recortado (malloc, RGBA). NULL si idx fuera de rango. */
uint8_t *atlas_sprite(const Atlas *a, int idx, int *w, int *h);

/* Carga un PNG suelto en RGBA (malloc; liberar con free). NULL si falla. */
uint8_t *image_load_png(const char *path, int *w, int *h);

/* createNewUnitImage @0x434e4 (Thumb, 152 B, dynsym #1303; contract_unidades
 * §16 — CORREGIDO u539 con capstone: el trazado u244 invertia los args y
 * leia mal el count; la version correcta coincide con c05_fase2_retrazado
 * .md:3524). Firma real:
 *   createNewUnitImage(img r0, res r1, texOut r2):
 *     FILE_GetResourceData 0x6c20c(res, &buf) — el RECURSO es r1;
 *     T     = UTIL_ByteToInt 0x6bd74(buf, 0)  — OFFSET del header (BE s32),
 *             NO el count;
 *     count = UTIL_ByteToShort 0x6bd9e(buf, T)      (BE s16, cota del bucle);
 *     cw    = UTIL_ByteToShort(buf, T+2)            (celda X);
 *     ch    = UTIL_ByteToShort(buf, T+4)            (celda Y);
 *     por i < count: w_i = ByteToShort(buf, T+6+4i), h_i = ByteToShort(buf,
 *     T+8+4i); GL_CreateSubTextureByImage 0x6cab4(r0 = texOut (AVANZA 4 por
 *     sprite — puntero al slot, no valor), r1 = img (r0 de entrada),
 *     r2 = (i%5)*cw, r3 = ch*(i/5), sp[0] = w_i, sp[4] = h_i) — idivmod
 *     0x6ea94 + idiv 0x6e9b8; MC_knlFree 0x6bfc4(buf) al final.
 * Env con hooks (sin port propio de FILE_/UTIL_): NULL = no debe ocurrir
 * (el driver siempre los provee). */
typedef struct AtlasUnitImgEnv {
    int (*file_get_resource_data)(const void *res, void **buf); /* 0x6c20c */
    int (*byte_to_int)(const unsigned char *p, int off);        /* 0x6bd74 */
    int (*byte_to_short)(const unsigned char *p, int off);      /* 0x6bd9e */
    int (*create_sub_texture)(void *dest, void *img, int x, int y,
                              int w, int h);                    /* 0x6cab4 */
    void (*knl_free)(void *p);                                  /* 0x6bfc4 */
} AtlasUnitImgEnv;

void atlas_create_new_unit_image(void *img, const void *res, void **tex_out,
                                 const AtlasUnitImgEnv *env);

#endif
