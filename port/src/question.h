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
    void (*set_net_no_touch_time)(void);
                                      /* setNetNoTouchTime @0x6b0e4
                                       * (solo cashItemPayquestionPopupKey) */
} QuestionEnv;

/* questionPopupKey @0x2b1f8: 1 si cerro el popup con tecla de aceptar. */
int question_popup_key(const QuestionEnv *env);

/* drawEventPopup @0x4b388. */
void question_draw_event(const QuestionEnv *env);

/* leftRightQuestionPopupKey @ELF 0x2b050 (Ghidra 0x3b050):
 *   gate draw_flag (0x1066f8, GOT 0x79254) == 0 -> return (ldrb/cmp
 *   @0x2b05a..5e); key = *(int*)*(GOT 0x79258) = 0x1066f4 (@0x2b060..64).
 *   TOGGLE @0x2b08e (confirm ^= 1 con *(GOT 0x79238) = 0x10ede0, igual
 *   que questionPopupKey): teclas 0x34 (beq @0x2b07c), 0x36 (@0x2b08a..8c
 *   bne falla->cae), -3/-4 (adds r1,r2,#4; bge @0x2b06a..6c).
 *   WEAR @0x2b09c: teclas 0x35 (beq @0x2b088) y -5 (adds r2,#5; bne
 *   @0x2b074..76): c = confirm; si c == 0 -> wearItem(*(int*)*(GOT
 *   0x79318) = *(int*)0x11181c, getSortIndex((s8)*(GOT 0x796cc) =
   *(u8*)0x10ea51) (bl 0x630d4 @0x2b0b4, (s8) por lsls/asrs 0x18
 *   @0x2b0b8..ba), 3) (bl 0x5fa70 @0x2b0e0, r2=3 @0x2b0be); si c == 1
 *   (cmp #1/bne @0x2b0c2..c4) -> igual con r2=4 (@0x2b0de); otro c ->
 *   solo setPopupType(0). Despues setPopupType(0) (movs r0,#0/bl 0x29e14
 *   @0x2b0e4..e6) en TODOS los caminos wear/accept.
 *   ACCEPT @0x2b0e4: teclas 0x30 (beq @0x2b084) y -0x10 (adds r1,r2,#0x10;
 *   beq @0x2b072): solo setPopupType(0).
 *   resto: return. */
typedef struct LeftRightEnv {
    const unsigned char *draw_flag;   /* 0x1066f8 (GOT 0x79254) */
    const int *key_global;            /* 0x1066f4 (GOT 0x79258) */
    unsigned char *confirm_byte;      /* *(GOT 0x79238) = 0x10ede0 */
    const int *wear_item_id;          /* *(GOT 0x79318) = 0x11181c */
    const unsigned char *sort_byte;   /* *(GOT 0x796cc) = 0x10ea51 */
    int (*get_sort_index)(int b);     /* getSortIndex @0x630d4 */
    void (*wear_item)(int id, int idx, int slot); /* wearItem @0x5fa70 */
    void (*set_popup_type)(int type); /* setPopupType @0x29e14 */
} LeftRightEnv;

/* leftRightQuestionPopupKey @0x2b050. */
void question_leftright_key(const LeftRightEnv *env);

/* cashItemPayquestionPopupKey @ELF 0x2042c (Ghidra 0x3042c; el pdc
 * decia 0x2f42c por el mismo desvio de -0x1000... verificado: INDEX
 * 0003042c, y en 0x2f42c ELF hay otra funcion). Gemela de
 * questionPopupKey con un side-effect:
 *   gate: *(u8*)*(GOT 0x79254) (= 0x1066f8, mismo draw_flag) == 0 ->
 *   return 0 (ldrb/cmp @0x20436..3a).
 *   setNetNoTouchTime() (bl 0x6b0e4 @0x2043c; INDEX 0007b0e4: llama a
 *   getCurrentMilliseconds @0x6c050 y guarda r0/r1 en el struct net de
 *   *(GOT 0x79e1c); en el caller es puro side-effect, r0/r1 sin usar).
 *   key = *(int*)*(GOT 0x79258) (= 0x1066f4) (ldr r3,[r5] @0x20444).
 *   TOGGLE: key 0x34 (beq @0x2045c), 0x36 (cae @0x20468..6c), -3/-4
 *   (adds r2,r3,#4; bge @0x20448..4c): confirm ^= 1 (ldrb/eors/strb
 *   @0x20474..78 con *(GOT 0x79238) = 0x10ede0) y return 0.
 *   ACCEPT @0x2047c: key 0x30 (beq @0x20486), 0x35 (beq @0x20468),
 *   -5 (adds r3,#5; bne @0x20454..56) y -0x10 (adds r2,r3,#0x10; beq
 *   @0x20452): setPopupType(0) (movs r0,#0/bl 0x29e14 @0x2047c..7e);
 *   relee key (ldr r3,[r5] @0x20482) y si key == 0x30 (beq @0x20486) o
 *   key == -0x10 (adds r3,#0x10; bne @0x2048c) -> confirm = 1 (strb
 *   @0x20494); return 1 en ambos casos.
 *   resto: return 0 (0x20498).
 */
int question_cash_pay_key(const QuestionEnv *env);

/* getSortIndex @0x630d4 (ELF 0x630d4): si el flag @0x10673c (GOT
 * 0x7934c) != 0, idx = tabla u16 @0x11cb62 (GOT 0x79d6c, .bss)[idx];
 * return (s16)idx. Ambos globals son .bss (se llenan en runtime). */
extern unsigned char question_sort_flag;        /* 0x10673c */
extern unsigned short question_sort_tab[0x100]; /* 0x11cb62 */
int question_get_sort_index(int idx);

#endif
