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

/* Igual que canvas_blit con espejo horizontal del sprite (estela del arma
 * con direccion a la izquierda). */
void canvas_blit_flip(Canvas *dst, const uint8_t *src, int sw, int sh, int x, int y);

/* Igual que canvas_blit pero reescalando el sprite a (dw,dh) con muestreo
 * nearest (aproximacion software del escalado de GL_DrawSubImageEX). */
void canvas_blit_scaled(Canvas *dst, const uint8_t *src, int sw, int sh,
                        int x, int y, int dw, int dh);

/* Blit con tinte (drawUnitImg @0x60730 modos 4/5/6 -> GRP_SetColor + draw EX
 * 0x69668 -> 0x6dd00 -> quad 0x6d288 style 1/4/5 caso comun @0x6d69e):
 * GL_MODULATE (frag = tex*tinte) + glBlendFunc(GL_SRC_ALPHA, GL_ONE) ->
 * aditivo modulado: out.rgb = dst.rgb + tex.rgb*tinte.rgb*(tex.a*tinte.a/255),
 * out.a = dst.a + fa*fa/255 (clamp 255). fa = 0 no modifica destino. */
void canvas_blit_tinted(Canvas *dst, const uint8_t *src, int sw, int sh,
                        int x, int y, int tr, int tg, int tb, int ta);

/* Copia recta (sin alpha) del rectangulo (sx,sy,w,h) de src a (dx,dy) de dst,
 * con recorte por ambos lados. Es el blit del suelo precompuesto que hace
 * drawMap @0x33b3c via GL_DrawSubImage @0x7da80 (la imagen de mapa es opaca). */
void canvas_copy_rect(Canvas *dst, const Canvas *src,
                      int sx, int sy, int w, int h, int dx, int dy);

#endif
