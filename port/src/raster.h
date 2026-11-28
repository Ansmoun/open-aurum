/* raster.h — canvas RGBA y composicion "over" (equivalente software a
 * GL_CreateSubTextureByImage + la mezcla alpha del motor). */
#ifndef RASTER_H
#define RASTER_H

#include <stdint.h>

typedef struct {
    int w, h;
    uint8_t *px;   /* RGBA, fila por fila */
} Canvas;

Canvas *canvas_new(int w, int h);
void canvas_free(Canvas *c);

/* Mezcla src (RGBA) sobre dst en (x,y) con la formula "over" de alpha recto.
 * Recorta lo que caiga fuera del canvas. */
void canvas_blit(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y);

/* Igual que canvas_blit pero reescalando el sprite a (dw,dh) con muestreo
 * nearest (aproximacion software del escalado de GL_DrawSubImageEX). */
void canvas_blit_scaled(Canvas *dst, const uint8_t *src, int sw, int sh,
                        int x, int y, int dw, int dh);

#endif
