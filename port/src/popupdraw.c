/* popupdraw.c \u2014 draws de popup (ver popupdraw.h para el asm). */
#include "popupdraw.h"

/* drawSimplePopup @0x278b8. */
void popupdraw_simple(const PopupDrawEnv *env)
{
    const unsigned char *info = env->info;       /* bl 0x2785c @0x278bc */
    const unsigned char *area = env->area;       /* bl 0x277bc @0x278c2 */
    const char *text = (const char *)(info + 0x88);
    int h10, half, y, p4;

    if ((uintptr_t)(info + 0x88) == 0)           /* cmp r5,#0 @0x278cc */
        return;
    env->draw_base_bg(area, "OK");               /* bl 0x27868 @0x278d6 */
    h10 = *(const int *)(area + 0x10);           /* ldr r6,[r4,#0x10] */
    half = env->str_half_height(text, h10 - 0x14);  /* bl 0x62622 */
    y = *(const int *)(area + 4)
        - (*(const int *)(area + 0x14) >> 3)     /* asrs #3 @0x278ec */
        - half;
    p4 = *(const int *)(info + 0x84);            /* ldr [r7,#0x7c] */
    env->draw_text(text, *(const int *)area, y, h10 - 0x28,
                   5, 1, p4);                    /* bl 0x622ac @0x27904 */
}

/* drawMutiBoxPopup @0x27910. */
void popupdraw_mutibox(const PopupDrawEnv *env)
{
    const unsigned char *info = env->info;       /* bl 0x2785c @0x27914 */
    const unsigned char *area = env->area;       /* bl 0x277bc @0x2791a */
    const char *text = (const char *)(info + 0x88);
    int p2, h10, half, y, p4;

    if ((uintptr_t)(info + 0x88) == 0)           /* cmp r6,#0 @0x27924 */
        return;
    env->draw_base_bg(area, "OK");               /* bl 0x27868 @0x2792c */
    p2 = *(const int *)info;                     /* ldr r0,[r5] @0x27930 */
    if (p2 != -1) {                              /* adds r3,#1; beq */
        env->side_effect_p2(p2);                 /* bl 0x69228 @0x27936 */
        env->draw_string((const char *)(info + 4),
                         *(const int *)area,
                         *(const int *)(area + 0xc) + 0xc, 1);
    }                                            /* bl 0x6c414 @0x27944 */
    h10 = *(const int *)(area + 0x10);           /* ldr r7,[r4,#0x10] */
    half = env->str_half_height(text, h10 - 0xf);   /* bl 0x62622 */
    y = *(const int *)(area + 4) - half - 0x1e;  /* 0x27956..66 */
    p4 = *(const int *)(info + 0x84);            /* ldr [r5,#0x7c] */
    env->draw_text(text, *(const int *)area, y, h10 - 0x1e,
                   3, 1, p4);                    /* bl 0x622ac @0x2796e */
}
