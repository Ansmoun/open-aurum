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

#endif
