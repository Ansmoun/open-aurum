/* question.h \u2014 questionPopupKey + drawEventPopup:
 *   questionPopupKey @ELF 0x2b1f8 (Ghidra 0x3b1f8; el 0x2a1f8 del indice
 *                     preliminar era un desvio de -0x1000)
 *   drawEventPopup   @ELF 0x4b388 (Ghidra 0x5b388)
 *
 * questionPopupKey @0x2b1f8 (r4 = GOT base 0x79eb4):
 *   gate: *(u8*)*(GOT 0x79254) (= 0x1066f8, draw_flag del popup) == 0 ->
 *   return 0 (ldrb/cmp @0x2b202..06). key = *(int*)*(GOT 0x79258)
 *   (= 0x1066f4) (@0x2b20c). Dispatch verificado rama a rama:
 *     TOGGLE (0x2b236): key 0x34 (beq @0x2b224), 0x36 (cae @0x2b232..34),
 *     -3 y -4 (adds r2,r3,#4; bge @0x2b212..14): confirm ^= 1
 *     (ldrb/eors/strb @0x2b23c..40 con *(GOT 0x79238) = 0x10ede0) y
 *     return 0.
 *     ACCEPT (0x2b244): key 0x30 (beq @0x2b22c), 0x35 (beq @0x2b230),
 *     -5 (adds r3,#5; bne @0x2b21c..1e) y -0x10 (adds r2,r3,#0x10; beq
 *     @0x2b218..1a): setPopupType(0) (bl 0x29e14 @0x2b246); luego si key
 *     == 0x30 (beq @0x2b24e) o key == -0x10 (adds r3,#0x10; bne @0x2b252..54)
 *     -> confirm = 1 (strb @0x2b25c); return 1 en ambos casos.
 *     resto: return 0 (0x2b260).
 *
 * drawEventPopup @0x4b388: t = getPopupType() (bl 0x277c8 @0x4b38a);
 *   switch (cmp/bne/beq @0x4b38e..a6): 0 -> nada (beq @0x4b390); 1 ->
 *   drawSimplePopup @0x278b8 (bl @0x4b3a8); 2 y 0x17 -> drawMutiBoxPopup
 *   @0x27910 (bl @0x4b3ae); 3 -> drawImagePopup @0x2797c (bl @0x4b3b4);
 *   resto -> nada.
 */
#ifndef QUESTION_H
#define QUESTION_H

#include <stdint.h>

typedef struct QuestionEnv {
    const unsigned char *draw_flag;   /* 0x1066f8 (GOT 0x79254) */
    const int *key_global;            /* 0x1066f4 (GOT 0x79258) */
    unsigned char *confirm_byte;      /* *(GOT 0x79238) = 0x10ede0 */
    void (*set_popup_type)(int type); /* setPopupType @0x29e14 */
    int (*get_popup_type)(void);      /* getPopupType @0x277c8 */
    void (*draw_simple)(void);        /* drawSimplePopup @0x278b8 */
    void (*draw_mutibox)(void);       /* drawMutiBoxPopup @0x27910 */
    void (*draw_image)(void);         /* drawImagePopup @0x2797c */
} QuestionEnv;

/* questionPopupKey @0x2b1f8: 1 si cerro el popup con tecla de aceptar. */
int question_popup_key(const QuestionEnv *env);

/* drawEventPopup @0x4b388. */
void question_draw_event(const QuestionEnv *env);

#endif
