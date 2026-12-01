/* strhalf.h — getStrHalfHeight @0x62622 (Ghidra 0x72622, tamano 12):
 *
 *   push {r3,r4,r5,lr} @0x62622;
 *   r5 = maxw (adds r5,r1,#0 @0x62624);
 *   r4 = text (adds r4,r0,#0 @0x62626);
 *   bl GL_GetFontType @0x62628 (0x6c288, sin args);
 *   r1 = maxw, r2 = r0 (font type), r0 = text @0x6262c..30;
 *   bl GL_GetMultilineStringHeight @0x62632 (0x6c3de);
 *   asrs r0,#1 @0x62636; pop.
 *
 * Es decir: mitad (redondeo hacia abajo, asr) de la altura de la
 * cadena multilinea en la fuente actual. Los dos calls GL son
 * runtime -> hooks.
 */
#ifndef STRHALF_H
#define STRHALF_H

typedef struct StrHalfEnv {
    int (*gl_get_font_type)(void);                    /* bl 0x6c288 */
    int (*gl_get_multiline_string_height)(const char *text,
                                          int max_w,
                                          int font_type);
                                                      /* bl 0x6c3de */
} StrHalfEnv;

int str_half_height(const StrHalfEnv *env, const char *text, int max_w);

#endif
