/* uibox.h — drawGameUIBaseDialogueBox (unidad u79, carril B2 BRAVO).
 *
 * Port 1:1 de la funcion FALTANTE (docs/fase0_eventos_cutscene.md §2):
 *
 *   drawGameUIBaseDialogueBox @0x7131c (Ghidra; ELF 0x6131c, 0x354 B,
 *   394 insns)
 *
 * Verificacion 1:1 (metodologia del admin 2026-12-12): ASM Thumb
 * desensamblado (capstone) completo 0x6131c..0x6166a y cruzado con el
 * pdc extracted/pdc/drawGameUIBaseDialogueBox.c. La nota del doc sobre
 * el "artifact" del pdc en los loops derechos se cerro contra el ASM:
 * los 5 loops de bordes usan contadores (i) y productos q*tile (NUNCA
 * acumulacion de punteros).
 *
 * Firma ASM: (x, y, w, h, img, p6, p7, p8) — 9-slice parametrizada por
 * el struct base box p6 (global 0x11c8b4 del motor; initUIBaseBox):
 *   p6[0]  sx del atlas         p6[1]  sy del atlas
 *   p6[2]  ancho del strip      p6[3]  alto del strip
 *   p6[4]  edge horizontal      p6[5]  edge vertical
 *   p6[6]  tile horizontal      p6[7]  tile vertical
 *   p6[8]  char flag de fill (baja; (char)p6[8] == 0 => fill ON)
 *   p6[9]  alpha (GRP_SetAlpha en cada draw)
 *   p6[10] color del fill (GRP_SetColor)
 *
 * Hooks (citas ELF = bl en el ASM; Ghidra = +0x10000):
 *   grp_set_alpha    @0x69230  grp_set_color     @0x69228
 *   grp_draw_subimage @0x69618 grp_fill_box      @0x69370
 *
 * Secuencia ASM 0x61320..0x61666:
 *   4 esquinas (aligns 0/2/6/8) con GRP_DrawSubImage(x,y,e_w,e_h,img,
 *   sx,sy,align,(char)p6[8]) y SetAlpha(p6[9]) antes de cada una;
 *   interior iw = w - 2*e_w, ih = h - 2*e_h;
 *   si (char)p6[8] == 0: SetColor(p6[10]); SetAlpha; FillBox(x+e_w,
 *   y+e_h, iw, ih, 0, 0); si p8 > 0: SetColor(0x2d2e59) (literal pool
 *   @ELF 0x6166c), SetAlpha, FillBox(p7, y+h-e_h, 0x17, 0x14, 0, 0)
 *   (marcador de hablante);
 *   borde sup: q1 = iw / p6[6] (__divsi3 blx 0x6e9b8) tiles + r1 = iw %
 *   p6[6] (idivmod blx 0x6ea94) columnas de 1px, sy = p6[1];
 *   borde inf: iw columnas de 1px (h = e_h), y = y+h-e_h,
 *   sy = p6[1]+p6[3]-e_h;
 *   bordes izq/der: q2 = ih / p6[7] tiles + r2 = ih % p6[7] filas de
 *   1px, altura tile o 1, sx = p6[0] (izq) / p6[0]+p6[2]-e_w (der),
 *   sy = p6[1]+e_h.
 *
 * Sin inventar: hooks inyectables (NULL = llamada omitida, documentado
 * por caso). Cableado en rayapp.c/Makefile es del COORDINADOR (PREGUNTA
 * ref: rayapp.c).
 */
#ifndef UIBOX_H
#define UIBOX_H

#include <stdint.h>

typedef struct UIBaseBox UIBaseBox;

struct UIBaseBox {
    /* hooks de dibujo (todas las citas ELF; Ghidra = +0x10000) */
    void (*grp_set_alpha)(int a);                       /* @0x69230 */
    void (*grp_set_color)(uint32_t c);                  /* @0x69228 */
    void (*grp_draw_subimage)(int x, int y, int w, int h,
                              const void *img, int sx, int sy, int align,
                              int flag);                /* @0x69618 */
    void (*grp_fill_box)(int x, int y, int w, int h, int align, int mode);
                                                        /* @0x69370 */
    void (*grp_draw_box)(int x, int y, int w, int h, int align, int mode);
                                                        /* @0x69468 */

    /* registro para el golden */
    int draw_count;                /* GRP_DrawSubImage */
    int fill_count;                /* GRP_FillBox */
    int box_count;                 /* GRP_DrawBox */
    int set_color_count;           /* GRP_SetColor */
    int last_alpha;                /* ultimo GRP_SetAlpha */
    char log[96][80];
    int log_count;
};

UIBaseBox *uibox_init(void);
void uibox_free(UIBaseBox *m);

/* drawGameUIBaseDialogueBox @0x7131c (Ghidra; ELF 0x6131c), unidad u79. */
void ui_dialogue_box(UIBaseBox *m, int x, int y, int w, int h,
                     const void *img, const int *p6, int p7, int p8);

/* drawGameUIMapBox @0x71a98 (Ghidra; ELF 0x61a98), unidad u80: marco del
 * minimapa. ASM 0x61a98..0x61ae2: SetColor(0x2b2b2b) (word 0x61ae4);
 * SetAlpha(alpha); FillBox(x, y, w, h, 0, 2); SetColor(0xc6c6c6) (word
 * 0x61ae8); SetAlpha(alpha); DrawBox(x+1, y+1, w-2, h-2, 0, 1)
 * (GRP_DrawBox @0x69468, align=0 mode=1). */
void ui_map_box(UIBaseBox *m, int x, int y, int w, int h, int alpha);

/* drawMapBox @0x392ec (ELF; Ghidra 0x492ec), unidad u81: interior del
 * minimapa. ASM 0x392ec..0x39316: SetColor(0xffffe3) (word 0x39318);
 * FillBox(x+0xb, y+0xb, w-0x16, h-0x16, 0, 0). */
void map_box(UIBaseBox *m, int x, int y, int w, int h);

/* literales (ELF; Ghidra = +0x10000) */
#define UIBOX_COLOR_SPEAKER 0x2d2e59u   /* word 0x6166c del pool */
#define UIBOX_MAPBOX_BORDER 0x2b2b2bu   /* word 0x61ae4 del pool */
#define UIBOX_MAPBOX_FRAME  0xc6c6c6u   /* word 0x61ae8 del pool */
#define UIBOX_MAPBOX_FILL   0xffffe3u   /* word 0x39318 del pool */

#endif
