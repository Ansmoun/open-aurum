/* questionpopup.h — popup de pregunta izq/der (unidades u77-u78, carril
 * B2 BRAVO).
 *
 * Port 1:1 de las 2 funciones FALTANTE
 * (docs/fase0_eventos_cutscene.md §2; pdc drawLeftRightQuestionPopup.c /
 * leftRightQuestionPopupTouch.c):
 *
 *   drawLeftRightQuestionPopup   @0x37f50 (Ghidra; ELF 0x27f50, 0x128 B)
 *   leftRightQuestionPopupTouch  @0x3af78 (Ghidra; ELF 0x2af78, 0xd8 B)
 *
 * Verificacion 1:1 (metodologia del admin 2026-12-12): ASM Thumb
 * desensamblado (capstone) completo; orden de dibujo y ramas del ASM.
 *
 * Globals del original (todas ELF; forma Ghidra = +0x10000):
 *   0x11c7b4  u32 tabla de imagenes UI (GOT 0x892bc — la MISMA ui_imgs de
 *             questbookui.h): +0x44 icono del titulo (draw), +0x18 cursor
 *             de seleccion (draw)
 *   0xcccccc  color literal de GRP_SetColor (word 0x28068 del pool)
 *   0x75bf1   "KEY_STR_1977" (Ghidra 0x85bf1) — etiqueta izq (GL_DrawString)
 *   0x75bfe   "KEY_STR_1978" (Ghidra 0x85bfe) — etiqueta der
 *   0x10ede0  char flag de lado seleccionado (GOT 0x89238): 0 = izq
 *             (cursor sobre caja izq), otro = der
 *   0x11181c  s32 id del item a equipar (GOT 0x89318; touch)
 *   0x10ea51  char sort index (GOT 0x896cc; touch, via getSortIndex)
 *
 * Hooks (citas ELF = bl en el ASM; Ghidra = +0x10000):
 *   getPopupInfo        @0x2785c  getPopupArea      @0x277bc
 *   drawGameUIBox       @0x61670  GRP_DrawImage     @0x6964a
 *   getStrHalfHeight    @0x62622  drawSimpleText    @0x622ac
 *   drawGameUIWidthBox  @0x61964  GRP_SetColor      @0x69228
 *   GL_DrawString       @0x6c414  getTouchEvent     @0x22e24
 *   readyTouchPress     @0x22d60  closePointToRect  @0x22fac
 *   getSortIndex        @0x630d4  wearItem          @0x5fa70
 *   setPopupType        @0x29e14  play              @0x58a20
 *
 * Estructura del popup (palabras u32 del area):
 *   [0],[1]   x,y del texto del enunciado (info+0x88)
 *   [2]..[5]  caja de fondo (x,y,w,h) del drawGameUIBox
 *   [8],[9]   caja IZQ (x,y); [0xa],[0xb] caja DER (x,y)
 *   [0xc],[0xd]  w,h de ambas cajas (drawGameUIWidthBox y etiquetas)
 *   info+0x84 color del enunciado; info+0x88 puntero al texto
 *
 * Sin inventar: hooks inyectables (NULL = llamada omitida, documentado
 * por caso). El cableado en rayapp.c/Makefile es del COORDINADOR
 * (PREGUNTA ref: rayapp.c).
 */
#ifndef QUESTIONPOPUP_H
#define QUESTIONPOPUP_H

#include <stdint.h>

typedef struct QuestionPopup QuestionPopup;

struct QuestionPopup {
    /* globals inyectables (direcciones ELF citadas arriba) */
    const uint32_t *ui_imgs;       /* 0x11c7b4 */
    const uint8_t *side_flag;      /* *0x10ede0 (char; 0 = izq) */
    const int *item_id;            /* *0x11181c */
    const char *sort_byte;         /* *0x10ea51 */

    /* hooks de dibujo */
    uintptr_t (*get_popup_info)(void);                  /* @0x2785c (r0 =
                                                         * puntero; en
                                                         * ARM32 es u32) */
    const uint32_t *(*get_popup_area)(void);            /* @0x277bc */
    void (*draw_game_ui_box)(int x, int y, int w, int h, int a4, int a5);
                                                        /* @0x61670 */
    void (*grp_draw_image)(uint32_t img, int x, int y, int a3, int a4);
                                                        /* @0x6964a */
    int (*get_str_half_height)(const char *str, int w); /* @0x62622 */
    void (*draw_simple_text)(const char *str, int x, int y, int w, int a4,
                             int a5, uint32_t color);   /* @0x622ac */
    void (*draw_game_ui_width_box)(int x, int y, int w, int a4, int a5);
                                                        /* @0x61964 */
    void (*grp_set_color)(uint32_t c);                  /* @0x69228 */
    void (*gl_draw_string)(const char *str, int x, int y, int a3);
                                                        /* @0x6c414 */

    /* hooks de touch */
    const uint8_t *(*get_touch_event)(void);            /* @0x22e24 */
    int (*ready_touch_press)(void);                     /* @0x22d60 */
    int (*close_point_to_rect)(int px, int py, int x, int y, int w, int h);
                                                        /* @0x22fac */
    int (*get_sort_index)(int cls);                     /* @0x630d4 */
    void (*wear_item)(int item, int sort, int hand);    /* @0x5fa70 */
    void (*set_popup_type)(int t);                      /* @0x29e14 */
    void (*play)(int id, int flag);                     /* @0x58a20 */

    /* registro para el golden */
    int wear_count;                /* wearItem */
    int last_wear_item, last_wear_sort, last_wear_hand;
    int spt_count;                 /* setPopupType */
    int last_spt;
    int play_count;                /* play */
    int last_play_id, last_play_flag;
    int draw_log_count;
    char draw_log[32][80];
};

QuestionPopup *questionpopup_init(void);
void questionpopup_free(QuestionPopup *m);

/* drawLeftRightQuestionPopup @0x37f50 (Ghidra; ELF 0x27f50), unidad u77. */
void questionpopup_draw(QuestionPopup *m);

/* leftRightQuestionPopupTouch @0x3af78 (Ghidra; ELF 0x2af78), unidad u78. */
void questionpopup_touch(QuestionPopup *m);

/* literales de strings rodata (ELF; Ghidra = +0x10000) */
#define QUESTIONPOPUP_KEY_STR_1977 0x75bf1
#define QUESTIONPOPUP_KEY_STR_1978 0x75bfe
#define QUESTIONPOPUP_COLOR_LABELS 0xccccccu

#endif
