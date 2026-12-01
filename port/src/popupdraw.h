/* popupdraw.h \u2014 draws de popup simple y multibox:
 *   drawSimplePopup  @ELF 0x278b8 (Ghidra 0x378b8)
 *   drawMutiBoxPopup @ELF 0x27910 (Ghidra 0x37910)
 * (drawImagePopup @0x2797c NO portado aun: superficie GRP_DrawSubImage
 *  con atlas runtime; unidad aparte.)
 *
 * Ambos: info = getPopupInfo() (bl 0x2785c), area = getPopupArea() (bl
 * 0x277bc); if ((info + 0x88) != 0) (cmp r5,#0 @0x278cc/@0x27924):
 *   drawSimpleBaseBGPopup(area, "OK") (bl 0x27868; el literal 0x4d49e +
 *   pc = 0x74d76 = "OK", verificado con elfread).
 *
 * drawSimplePopup @0x278b8:
 *   h10 = area[0x10] (ldr r6,[r4,#0x10] @0x278da);
 *   half = getStrHalfHeight(info+0x88, h10 - 0x14) (bl 0x62622 @0x278e2,
 *     r1 = r6-0x14 @0x278e0);
 *   y = area[4] - (area[0x14] >> 3) - half (ldr @0x278e6/e8, asrs #3
 *     @0x278ec, subs @0x278ee..f0);
 *   drawSimpleText(info+0x88, area[0], y, h10 - 0x28, 5, 1,
 *     *(int*)(info+0x84)) (bl 0x622ac @0x27904; sp[0]=5 @0x278f4,
 *     sp[4]=1 @0x278f8, sp[8]=*(info+8+0x7c) @0x278fa).
 *
 * drawMutiBoxPopup @0x27910:
 *   p2 = *(int*)info (ldr r0,[r5] @0x27930); si p2 != -1 (adds r3,#1;
 *   beq @0x27932..34): GRP_SetColor(p2) (bl 0x69228 @0x27936, retorno
 *   ignorado \u2014 r0 se reasigna @0x2793c) y GL_DrawString(info+4,
 *   area[0], area[0xc] + 0xc, 1) (bl 0x6c414 @0x27944, r2 += 0xc
 *   @0x27940);
 *   h10 = area[0x10] (ldr r7 @0x27948);
 *   half = getStrHalfHeight(info+0x88, h10 - 0xf) (bl 0x62622 @0x27952,
 *     subs #0xf @0x27950);
 *   y = area[4] - half - 0x1e (ldm r4!,{r1,r2} @0x27956, subs @0x27958,
 *     subs #0x1e @0x27966);
 *   drawSimpleText(info+0x88, area[0], y, h10 - 0x1e, 3, 1,
 *     *(int*)(info+0x84)) (bl 0x622ac @0x2796e; sp[0]=3 @0x2795a,
 *     sp[4]=1 @0x2795e, sp[8]=*(info+8+0x7c) @0x27962).
 */
#ifndef POPUPDRAW_H
#define POPUPDRAW_H

#include <stdint.h>

typedef struct PopupDrawEnv {
    const unsigned char *info;  /* 0x10eb4c (GOT 0x795dc) */
    const unsigned char *area;  /* 0x10eb14 (GOT 0x795d0) */
    void (*draw_base_bg)(const unsigned char *area, const char *label);
    int (*str_half_height)(const char *text, int max_w);
    void (*side_effect_p2)(int p2); /* bl 0x69228, retorno ignorado */
    void (*draw_string)(const char *text, int x, int y, int flag);
    void (*draw_text)(const char *text, int x, int y, int w, int a4,
                      int a5, int p4);
    /* drawSimpleBaseBGPopup @0x27868 */
    void (*draw_ui_box)(int x, int y, int w, int h, int a4, int a5);
    void (*draw_ui_width_box)(int x, int y, int w, int a4, int a5);
    void (*draw_image_alphabet)(const char *label, int x, int y, int a4,
                                int a5, int a6, int a7, int a8);
} PopupDrawEnv;

/* drawSimplePopup @0x278b8. */
void popupdraw_simple(const PopupDrawEnv *env);

/* drawMutiBoxPopup @0x27910. */
void popupdraw_mutibox(const PopupDrawEnv *env);

/* drawSimpleBaseBGPopup @0x27868 (Ghidra 0x37868): el hook "OK" de los
 * dos draws de arriba, aqui 1:1 con sus 3 draws de motor:
 *   drawGameUIBox @0x61670(area[2], area[3], area[4], area[5], 0, 1)
 *     (args r0..r3 @0x27874..7a, sp[0]=0 @0x2787c, sp[4]=1 @0x2787e,
 *     bl @0x27880);
 *   drawGameUIWidthBox @0x61964(area[6], area[7], area[0xc], 0, 0x10)
 *     (0x27886..8e, sp[0]=0x10 @0x2788c, bl @0x27890);
 *   drawImageAlphabet @0x60998(label, (area[0xc] asrs 1) + area[6],
 *     (area[0x34] asrs 1) + area[7], 4, 0, 1, 0, 0) (asrs r1,r6
 *     @0x2789a con r6=1, adds @0x2789c/a4, r3=4 @0x278a6, sp[0..0xc]=
 *     0,1,0,0 @0x278a8..ae, bl @0x278b0). */
void popupdraw_base_bg(const PopupDrawEnv *env, const char *label);

#endif
