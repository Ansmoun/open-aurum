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
    /* drawSimpleBaseBGPopup @0x27868 / drawQuestionPopup @0x27ab0 */
    void (*draw_ui_box)(int x, int y, int w, int h, int a4, int a5);
    void (*draw_ui_width_box)(int x, int y, int w, int a4, int a5);
    void (*draw_image_alphabet)(const char *label, int x, int y, int a4,
                                int a5, int a6, int a7, int a8);
    void (*grp_set_scale)(int n);     /* bl 0x69240 @0x27ace */
    /* drawImagePopup @0x2797c */
    void (*grp_draw_image)(int img, int x, int y, int a3, int a4);
                                      /* GRP_DrawImage bl 0x6964a */
    void (*grp_draw_subimage)(int x, int y, int a2, int a3,
                              const void *img, int off, int a6,
                              int a7, int a8);
                                      /* GRP_DrawSubImage bl 0x69618 */
    const unsigned char *(*grp_main)(void);
                                      /* *(GOT 0x792d4) = 0x11c670 */
    const unsigned char *(*grp_anim_table)(void);
                                      /* *(GOT 0x792e0) = 0xeeaf0 */
    const void *const *(*grp_img_array)(void);
                                      /* *(GOT 0x792dc) = 0x11c5ec */
    /* drawBasePopup @0x2b2d8 / totalPopupKey @0x2b294 */
    const unsigned char *draw_flag;   /* *(GOT 0x79254) = 0x1066f8 */
    const int *key_global;            /* *(GOT 0x79258) = 0x1066f4 */
    int (*get_popup_type)(void);      /* getPopupType @0x277c8 */
    void (*set_popup_type)(int type); /* setPopupType @0x29e14 */
    /* totalPopupTouch @0x27a78 (u97, port real de la cadena):
     *   touch record *(GOT 0x7932c) = 0x1066d0 (x = [0], y = [4],
     *   ready = byte[0x10]);
     *   pressTouchKeyEvent @0x22f88: flag *(GOT 0x79248) = 0x1066b4,
     *   arg *(GOT 0x7925c) = 0x10edf1. */
    const unsigned char *touch_record;
    unsigned char *touch_key_flag;
    int *touch_key_arg;
    /* drawProcessingPopup @0x27c34 */
    const int *screen_a;              /* **(0x79210) -> 0x1ec188 */
    const int *screen_b;              /* **(0x79214) -> 0x1ec184 */
    const int *proc_tick;             /* **(GOT 0x79250) -> 0x1ea100 */
    void (*draw_processing_ani)(int x, int y);
                                      /* drawProcessingAni bl 0x61c98 */
} PopupDrawEnv;

/* readyTouchPress @0x22d60: (record[0x10] != 0) (subs+sbcs @0x22d68..c). */
int popupdraw_touch_ready(const unsigned char *rec);

/* totalPopupTouch @0x27a78: if (!readyTouchPress(record) &&
 * hit(record.x, record.y, area[0x18], area[0x1c], area[0x30],
 * area[0x34])) pressTouchKeyEvent(-5) (rsbs @0x27aa6). */
void popupdraw_total_touch(const PopupDrawEnv *env);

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

/* drawQuestionPopup @0x27ab0 (Ghidra 0x37ab0; el draw de la ventana
 * YES/NO — la de controles de la intro usa esta familia):
 *   if ((info + 0x88) != 0) (cmp r7,#0 @0x27ac4):
 *   GRP_SetScale(0) (movs r0,#0/bl 0x69240 @0x27ac8..ce);
 *   drawGameUIBox(area[2], area[3], area[4], area[5], 0, 1)
 *     (0x27ad2..de); h10 = area[0x10]; half = getStrHalfHeight(info+0x88,
 *   h10-0x14) (bl 0x62622 @0x27aec); drawSimpleText(info+0x88, area[0],
 *   area[4] - (area[5] asrs 3) - half - 5, h10-0x28, 3, 1,
 *   *(int*)(info+0x84)) (0x27af0..b12; subs #5 @0x27b0a, subs #0x28
 *   @0x27b0c, sp = 3,1,p4);
 *   drawGameUIWidthBox(area[8], area[9], area[0xc], 0, 0x10)
 *     (bl 0x61964 @0x27b22);
 *   drawGameUIWidthBox(area[0xa], area[0xb], area[0xc], 0, 0x10)
 *     (bl 0x61964 @0x27b30);
 *   drawImageAlphabet("YES" (lit@0x27b7c = 0x4d6d5+pc = 0x7521d,
 *   elfread), (area[0xc] asrs 1) + area[8], (area[0x34] asrs 1) +
 *   area[9], 4, 0, 1, 0, 0) (bl 0x60998 @0x27b52);
 *   drawImageAlphabet("NO" (lit@0x27b80 = 0x4d6b7+pc = 0x75221),
 *   (area[0xc] asrs 1) + area[0xa], (area[0x34] asrs 1) + area[0xb],
 *   4, 0, 1, 0, 0) (bl 0x60998 @0x27b74). */
void popupdraw_question(const PopupDrawEnv *env);

/* drawImagePopup @0x2797c (Ghidra 0x3797c; el draw del popup tipo 3
 * en drawEventPopup):
 *   gate (info+0x88) != 0 (cmp r6,#0 @0x27990).
 *   popupdraw_base_bg(area, "OK") (lit@0x27a68 = 0x4d3dc+pc(0x2799a) =
 *   0x74d76, elfread = 4f 4b 00; bl 0x27868 @0x27998).
 *   p2 = *(int*)info; si p2 != -1 (adds/beq @0x2799c..a0):
 *   side_effect_p2(p2) (bl 0x69228 @0x279a2 = GRP_SetColor);
 *   draw_string(info+4, area[0], area[0xc]+0xf, 1) (adds r2,#0xf
 *   @0x279ac; bl 0x6c414 @0x279b0).
 *   y = area[4] + (area[0x14] asrs 4) - 0x23 (0x279b4..c0);
 *   side_effect_p2(*(int*)(info+0x84)) (ldr r0,[r3,#0x7c]
 *   @0x279c6; bl 0x69228 @0x279c8);
 *   draw_string(info+0x88, area[0], y, 1) (bl 0x6c414 @0x279d4).
 *   p5 = s16 en info+0x288 (ldrsh [r5,0xa2<<2] @0x279d8..dc);
 *   p5 == -1 -> return (adds/beq @0x279de..e0).
 *   x = area[0] (str [sp,0x1c] @0x279e8);
 *   y2 = area[4] + (area[0x14] asrs 4) (@0x279ea..f0).
 *   main = *(GOT 0x792d4) = 0x11c670 (lit@0x27a6c = 0x518de +
 *   pc(0x279f6) = 0x792d4; ldr [r4] @0x279f4).
 *   GRP_DrawImage(*(int*)(main+0x8c), x, y2, 4, 0) (bl 0x6964a
 *   @0x27a04; r3=4, sp[0]=0).
 *   p5 == 2000 (0xfa<<3=0x7d0, cmp @0x27a12):
 *   GRP_DrawImage(*(int*)(main+0xac), x, y2, 4, 0) (adds r4,#0xac
 *   @0x27a16; bl 0x6964a @0x27a22) y return.
 *   sino: entry = *(GOT 0x792e0) + p5*9 (lit@0x27a70 = 0x518ae +
 *   pc(0x27a32) = 0x792e0; lsls r0,r1,#3 + adds r1,r0,r1 = p5*9
 *   @0x27a2a..32; table inicial 0xeeaf0);
 *   idx = (s8)entry[8] (ldrsb [r2,#8] @0x27a3a);
 *   img = (*(GOT 0x792dc) = 0x11c5ec)[idx] (lsls r1,#2; ldr r3,
 *   [r1,r3] @0x27a40..42);
 *   GRP_DrawSubImage(x, y2, 0x12, 0x12, img, (s8)entry[3]*0x12,
 *   0, 4, 0) (ldrb [r2,#3]/sxt/muls r2,r3,r2 con r3=0x12
 *   @0x27a48..54; sp = img, off, 0, 4, 0 @0x27a46..5c; bl 0x69618
 *   @0x27a5e).
 */
void popupdraw_image(const PopupDrawEnv *env);

/* totalPopupKey @0x2b294 (Ghidra 0x3b294; llamado por drawBasePopup
 * tras totalPopupTouch):
 *   gate: *(u8*)*(GOT 0x79254) (= 0x1066f8, draw_flag) == 0 -> return 0
 *   (ldrb/cmp/beq @0x2b29c..a0).
 *   key = *(int*)*(GOT 0x79258) (= 0x1066f4) (ldr r3,[r3] @0x2b2a8).
 *   ACCEPT: key 0x30 (beq @0x2b2ba), 0x35 (beq @0x2b2be), -5 (adds
 *   r2,r3,#5; beq @0x2b2aa..ac) y -0x10 (adds r3,#0x10; bne @0x2b2b2..4):
 *   setPopupType(0) (movs r0,#0/bl 0x29e14 @0x2b2c0..c2) y return 1
 *   (movs r0,#1 @0x2b2c6). SIN toggle keys y SIN escribir confirm
 *   (a diferencia de questionPopupKey).
 *   resto: return 0 (0x2b2ca).
 */
int popupdraw_total_key(const PopupDrawEnv *env);

/* drawBasePopup @0x2b2d8 (Ghidra 0x3b2d8; dispatcher de los draws de
 * popup + input total):
 *   t = getPopupType() (bl 0x277c8 @0x2b2da); t == 0 -> return 0
 *   (subs/beq @0x2b2e0..e2).
 *   GRP_SetScale(0) (movs r0,#0; bl 0x69240 @0x2b2e6).
 *   t == 1 (cmp/bne @0x2b2f0..f2) -> drawSimplePopup (bl 0x278b8
 *   @0x2b300) y va al tail.
 *   t == 2 o 0x17 (beq @0x2b2ec; cmp/beq @0x2b2fa..fc) ->
 *   drawMutiBoxPopup (bl 0x27910 @0x2b306) y CAE a la mascara
 *   (b 0x2b312 @0x2b30a).
 *   t == 3 (cmp/beq @0x2b2f6..f8) -> drawImagePopup (bl 0x2797c
 *   @0x2b30c) y va al tail.
 *   mascara @0x2b312..20: t > 0x17 (bhi) o ((1 << t) & 0x80000e) == 0
 *   (lit@0x2b330 = 0x80000e; lsls r3,r4; tst) -> return 0.
 *   tail @0x2b322: totalPopupTouch (bl 0x27a78 @0x2b322, INDEX
 *   00037a78; hook) + return totalPopupKey (bl 0x2b294 @0x2b326).
 */
int popupdraw_base(const PopupDrawEnv *env);

/* drawProcessingPopup @0x27c34 (Ghidra 0x37c34; el popup de
 * "Procesando..." con puntos animados):
 *   h = **(0x79210) (ldr r6,[r3] @0x27c4e), v = **(0x79214)
 *   (ldr r5,[r3] @0x27c5a), tick = **(GOT 0x79250) (str [sp,#8]
 *   @0x27c68; *(0x79250) = 0x1ea100).
 *   drawGameUIBox(h-0x50, v-0x3a, 0xa0, 0x75, 0, 1) (bl 0x61670
 *   @0x27c74; sp[0]=0, sp[4]=1).
 *   if (text != 0) (cmp r7,#0 @0x27c78): t = tick & 3
 *   (ands r3,r2,#3 @0x27c7e..80); puntos: t==0 -> ' ',' ',' '
 *   (0x27cce..d6..90); t==1 -> '.',' ',' ' (0x27cd2); t==2 ->
 *   '.','.',' ' (0x27c88..92); t==3 -> '.','.','.' (0x27c94..96).
 *   sprintf(sp+0x14, "%s%c%c%c" (lit@0x27cf8 = 0x4df46 +
 *   pc(0x27ca2) = 0x75be8, elfread 25 73 25 63 25 63 25 63 00),
 *   text, p3, p4, p5) (blx 0x1ad34 @0x27ca4).
 *   GRP_SetColor(0xff7e69) (ldr r0,[pc,#0x50] = lit@0x27cfc
 *   0xff7e69 CONSTANTE directa; bl 0x69228 @0x27caa).
 *   GL_DrawString(buf, h+5, v-0xf, 4) (bl 0x6c414 @0x27cb8).
 *   if (param2 != 0) (ldr [sp,#0xc]/cmp @0x27cbc..c0):
 *   drawProcessingAni(h, v+0x19) (bl 0x61c98 @0x27cc8).
 *   (El stack protector con *(GOT 0x792f4) es artefacto del host
 *   ARM y no se porta.)
 */
void popupdraw_processing(const PopupDrawEnv *env, const char *text,
                          int with_ani);

#endif
