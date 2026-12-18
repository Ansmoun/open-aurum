/* uitext.h — peticiones de texto para el front-end raylib.
 *
 * El motor resuelve y dibuja texto con GL_DrawString @0x7c414 (fuente
 * bitmap propia, con getLocalizedString dentro). El port pinta los pixeles
 * del mundo/HUD en el canvas CPU y deja el TEXTO al front-end (raylib
 * DrawText tras UpdateTexture, coords canvas x2 en la ventana 960x640),
 * como ya hace el dialogo. Los subsistemas (hud/minimap) encolan
 * peticiones y rayapp las rasteriza.
 */
#ifndef UITEXT_H
#define UITEXT_H

#include <stdint.h>

#include "raster.h"

#define UITEXT_MAX 24
#define UITEXT_LEN 128

typedef struct {
    char text[UITEXT_LEN];
    int x, y;          /* coords canvas (VIEW 480x320) */
    int align;         /* 0 = izq, 1 = centro, 4 = centro (motor) */
    uint32_t color;    /* 0xRRGGBB */
} UiTextReq;

typedef struct {
    UiTextReq req[UITEXT_MAX];
    int n;
} UiTextList;

void uitext_clear(UiTextList *l);
void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 uint32_t color);

/* Hook de verificacion headless (RAYAPP_TEXT_CANVAS=1 con --png): rasteriza
 * la lista sobre el canvas CPU con fuente 5x7 propia. NO se usa en juego
 * normal (alli el texto va a la capa de ventana, fe_draw_uitext). */
void uitext_draw_canvas(UiTextList *l, Canvas *vp);

/* ---- u283: getNumberWidthCount ---------------------------------------- */

/* getNumberWidthCount @0x6bc90 (contract_events §29, u265; asm
 * re-verificado con capstone en u283): digitos decimales de n con n>0
 * tras la division (bucle blx __aeabi_idiv mientras n>0), + 1 si
 * n <= 0 (sign = ((n-1)|n) >>> 31). n=0 -> 1; n<0 -> 1. */
int uitext_number_width_count(int n);

#endif

/* packColorFields @ELF 0x6cb1c (helper de GL_CreateTextTexture @0x6cb58 /
 * GL_CreateMultiTextTexture @0x6cb9c; trazado §109, u-D11):
 * (f1<<16)|(f2<<8)|f3 sin mascaras de 8 bits (quirk de desbordes OR). */
uint32_t uitext_pack_color_fields(uint32_t f1, uint32_t f2, uint32_t f3);
