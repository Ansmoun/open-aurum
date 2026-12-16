/* Helpers de render GRP/GL del motor — port de las funciones reales del
 * binario (libGameNDKLIB.so). Compartidos por boot.c y mainmenu.c porque en
 * el original son funciones globales del motor.
 *
 * Estado de render global (los resets por-llamada replican los del binario):
 *   g_alpha  GL_SetAlpha @0x7cda0 (negativo->0, >=256->255)
 *   g_color  GRP_SetColor @0x69228
 *   g_scale  GRP_SetScale(n) @0x79240: factor = n*0.1 + 1.0 (DAT_00079268)
 *
 * Mezcla: out = src*A + dst*(1-A), A = alpha_imagen x g_alpha
 * (glBlendFunc SRC_ALPHA/ONE_MINUS_SRC_ALPHA).
 */
#ifndef GRP_H
#define GRP_H

#include <stdint.h>

#include "raster.h"

/* GL_SetAlpha @0x6cda0: a > 0xff -> 0x3f800000 (bits de 1.0f),
 * a < 0 -> 0, si no a. Devuelve el valor guardado (golden; asm void). */
int grp_set_alpha(int a);
/* GRP_SetScaleType @0x6927c / GRP_getScaleType @0x6928c: byte de estado
 * con lectura (s8). */
void grp_set_scale_type(int t);
int grp_get_scale_type(void);
void grp_set_color(uint32_t c);
void grp_set_scale(int n);

/* GRP_SetAlign @0x7ccaa (param_1=x, param_2=y; w/h YA escalados). */
void grp_set_align(int *x, int *y, int w, int h, int align);

/* GL_DrawSubImageEX @0x7dd00: (x,y) dest, (w,h) dest SIN escalar, sub-rect
 * (sx,sy) de img; aplica g_scale a w/h (trunc, __fixsfsi), luego align;
 * muestreo con clamp de borde (GLES CLAMP_TO_EDGE para NPOT). Reset final
 * de alpha=255 y scale=1.0 como el binario. */
void grp_draw_subimage_ex(Canvas *vp, const uint8_t *img, int iw, int ih,
                          int x, int y, int w, int h,
                          int sx, int sy, int align);

/* GRP_DrawImageEX @0x79736 -> GL_DrawImageEX @0x7de50: imagen completa. */
void grp_draw_image_ex(Canvas *vp, const uint8_t *img, int iw, int ih,
                       int x, int y, int align);

/* GRP_DrawSubImage @0x79618 -> GL_DrawSubImage @0x7da80: SIN escala. */
void grp_draw_subimage(Canvas *vp, const uint8_t *img, int iw, int ih,
                       int x, int y, int w, int h, int sx, int sy,
                       int align);

/* GRP_FillBox @0x69370 (insn-a-insn, jt uqi 0x6e990): mode 0 = rect
 * completo (GL_FillRect); mode 1 = helper 0x68f9e (fill inset 1px);
 * mode 2 = helper 0x6906c (fill biselado 2px); mode 3 = inline de 7
 * fills (bisel 3px sup/inf + banda central); mode >3 = sin dibujo.
 * Resetea alpha a 0xff siempre. */
void grp_fill_box(Canvas *vp, int x, int y, int w, int h, int align,
                  int mode);

/* GRP_DrawBox @0x69468 (insn-a-insn, jt uqi 0x6e990): mode 0 = contorno
 * 1px (GL_DrawRect 0x6cf94, esquinas compartidas); mode 1 = helper
 * 0x68f50 (borde 1px, esquinas vacias); mode 2 = helper 0x68fd6 (borde
 * 1px, esquinas cortadas 1px); mode 3 = helper 0x690c8 (borde 1px,
 * esquinas cortadas 2px); mode >3 = sin dibujo. Resetea alpha a 0xff
 * siempre. */
void grp_draw_box(Canvas *vp, int x, int y, int w, int h, int align,
                  int mode);

/* GRP_FillBorderBox @0x694ea (insn-a-insn, jt uqi 0x6e990): fill+borde
 * en una pasada con SetColor(fill)/SetColor(border): mode 0 = fill
 * (x+1,y+1,w-2,h-2) + GL_DrawRect; mode 1 = mismo fill + helper 0x68f50;
 * mode 2 = helper 0x68f9e + 0x68fd6; mode 3 = helper 0x6906c + 0x690c8;
 * mode >3 = sin dibujo. Resetea alpha a 0xff siempre. */
void grp_fill_border_box(Canvas *vp, int x, int y, int w, int h,
                         uint32_t fill, uint32_t border, int align,
                         int mode);

/* drawGameUIBaseWidthBox @0x71208 (caso 0xf de drawGameUIWidthBox @0x71964):
 * caja ancha con skin base_0 (edge 0x1b, slice 0x20, tile 7, strip 0x3c,
 * src (0,0), alpha 255). Funcion global del motor compartida por el menu
 * principal y las opciones. */
void grp_ui_width_box(Canvas *vp, const uint8_t *img, int iw, int ih,
                      int x, int y, int w);

/* drawGameUIWidthBox @0x71964 con caso explicito (0xf y 0x14; el 0x14 son
 * los toggles 20x20 de drawOptionData @0x3944c, src (0x1e,0x20) de base_0). */
void grp_ui_width_box_case(Canvas *vp, const uint8_t *img, int iw, int ih,
                           int x, int y, int w, int wb_case);

/* drawGameUIBox @0x71670 + drawGameUIBase4EdgeBox @0x70ea8: caja 9-slice
 * con skin 30x30 de base_1 (srcx = case*0x1e, casos 0..11), esquinas 10x10,
 * tiles 10px y fill plano del color dado a alpha 0xcc (caso 0 del original:
 * fill 0x040f1f). */
void grp_ui_box(Canvas *vp, const uint8_t *img, int iw, int ih,
                int x, int y, int w, int h, int case_idx, uint32_t fill,
                int alpha_fill);

/* ---- u-BM5.70: GL_SetScale / GL_GetScale ------------------------------ */

/* Par setter/getter de 1 palabra @ELF 0x6ce88 / 0x6ce98 (Ghidra
 * 0x7ce88/0x7ce98; verificado con capstone en u-BM5.70): str r0 /
 * ldr r0 sobre *(GOT 0x79e78) = 0x1ec1ac (variable en .bss, inicia
 * 0; idiom 'add rX,pc' con PC crudo insn+4, igual que 0x79d30).
 * Independiente del g_scale de GRP_SetScale 0x69240 (ese vive en
 * otra variable y ademas aplica factor n*0.1+1.0). Consumidores por
 * matriz: grp.c, paperdoll.c (la ruta de unidades no la llama,
 * paperdoll.c:178). */
void gl_set_scale(int n);
int gl_get_scale(void);

#endif
