/* popupdraw.c \u2014 draws de popup (ver popupdraw.h para el asm). */
#include <stdio.h>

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

/* drawQuestionPopup @0x27ab0. */
void popupdraw_question(const PopupDrawEnv *env)
{
    const unsigned char *info = env->info;       /* bl 0x2785c @0x27ab4 */
    const unsigned char *area = env->area;       /* bl 0x277bc @0x27aba */
    const char *text = (const char *)(info + 0x88);
    int h10, half, y, p4;

    if ((uintptr_t)(info + 0x88) == 0)           /* cmp r7,#0 @0x27ac4 */
        return;
    env->grp_set_scale(0);                       /* movs r0,#0; bl 0x69240 */
    env->draw_ui_box(*(const int *)(area + 8),   /* bl 0x61670 @0x27ade */
                     *(const int *)(area + 0xc),
                     *(const int *)(area + 0x10),
                     *(const int *)(area + 0x14), 0, 1);
    h10 = *(const int *)(area + 0x10);           /* ldr r3,[r4,#0x10] */
    half = env->str_half_height(text, h10 - 0x14);  /* bl 0x62622 @0x27aec */
    y = *(const int *)(area + 4)
        - (*(const int *)(area + 0x14) >> 3)     /* asrs #3 @0x27b06 */
        - half - 5;                              /* subs #5 @0x27b0a */
    p4 = *(const int *)(info + 0x84);            /* ldr [r7,#0x7c] */
    env->draw_text(text, *(const int *)area, y, h10 - 0x28,
                   3, 1, p4);                    /* bl 0x622ac @0x27b12 */
    env->draw_ui_width_box(*(const int *)(area + 0x20),  /* bl 0x61964 */
                           *(const int *)(area + 0x24),
                           *(const int *)(area + 0x30), 0, 0x10);
    env->draw_ui_width_box(*(const int *)(area + 0x28),  /* bl 0x61964 */
                           *(const int *)(area + 0x2c),
                           *(const int *)(area + 0x30), 0, 0x10);
    env->draw_image_alphabet("YES",              /* lit 0x7521d @0x27b7c */
                             (*(const int *)(area + 0x30) >> 1)
                                 + *(const int *)(area + 0x20),
                             (*(const int *)(area + 0x34) >> 1)
                                 + *(const int *)(area + 0x24),
                             4, 0, 1, 0, 0);     /* bl 0x60998 @0x27b52 */
    env->draw_image_alphabet("NO",               /* lit 0x75221 @0x27b80 */
                             (*(const int *)(area + 0x30) >> 1)
                                 + *(const int *)(area + 0x28),
                             (*(const int *)(area + 0x34) >> 1)
                                 + *(const int *)(area + 0x2c),
                             4, 0, 1, 0, 0);     /* bl 0x60998 @0x27b74 */
}

/* drawProcessingPopup @0x27c34. */
void popupdraw_processing(const PopupDrawEnv *env, const char *text,
                          int with_ani)
{
    int h = *env->screen_a;                      /* ldr r6,[r3] @0x27c4e */
    int v = *env->screen_b;                      /* ldr r5,[r3] @0x27c5a */
    char buf[0x20];                              /* sp+0x14 @0x27ca2 */

    env->draw_ui_box(h - 0x50, v - 0x3a, 0xa0, 0x75,
                     0, 1);                      /* bl 0x61670 @0x27c74 */
    if (text != 0) {                             /* cmp r7,#0 @0x27c78 */
        int t = *env->proc_tick & 3;             /* ands r3,r2,#3 */
        char c3 = (t == 0) ? ' ' : '.';
        char c4 = (t == 0 || t == 1) ? ' ' : '.';
        char c5 = (t == 2) ? ' ' : '.';

        sprintf(buf, "%s%c%c%c", text, c3, c4, c5);
                                                 /* blx 0x1ad34 @0x27ca4 */
        env->side_effect_p2(0xff7e69);           /* bl 0x69228 @0x27caa */
        env->draw_string(buf, h + 5, v - 0xf,
                         4);                     /* bl 0x6c414 @0x27cb8 */
    }
    if (with_ani != 0)                           /* cmp @0x27cbc..c0 */
        env->draw_processing_ani(h, v + 0x19);   /* bl 0x61c98 @0x27cc8 */
}

/* totalPopupKey @0x2b294. */
int popupdraw_total_key(const PopupDrawEnv *env)
{
    int key;

    if (*env->draw_flag == 0)                    /* ldrb/cmp @0x2b29c..a0 */
        return 0;
    key = *env->key_global;                      /* ldr r3,[r3] @0x2b2a8 */

    if (key == 0x30 || key == 0x35
        || key == -5 || key == -0x10) {          /* 0x2b2aa..be */
        env->set_popup_type(0);                  /* bl 0x29e14 @0x2b2c2 */
        return 1;                                /* movs r0,#1 @0x2b2c6 */
    }
    return 0;                                    /* 0x2b2ca */
}

/* readyTouchPress @0x22d60: (record[0x10] != 0) — subs r3,r0,#1 +
 * sbcs r0,r0,r3 @0x22d68..c (0 -> 0, cualquier otro valor -> 1). */
int popupdraw_touch_ready(const unsigned char *rec)
{
    return rec[0x10] != 0;
}

/* hit test @0x22fac (5 args en r0..r3 + sp[0xc]/sp[0x10]):
 * rx <= x <= rx+w && ry <= y <= ry+h, inclusivo y con semantica
 * con signo (lsrs/asrs/adcs @0x22fc4..cc = comparacion con signo del
 * borde inferior). */
static int popupdraw_zone_hit(int x, int y, int rx, int ry, int w, int h)
{
    if (rx > x)                       /* cmp r2,r4; bgt @0x22fb2..b4 */
        return 0;
    if (x > rx + w)                   /* adds r2,r2,r5; cmp r4; bgt */
        return 0;
    if (ry > y)                       /* cmp r3,r1; bgt @0x22fbe..c0 */
        return 0;
    return y <= ry + h;               /* adds r3,r3,r2; adcs @0x22fc6..cc */
}

/* pressTouchKeyEvent @0x22f88: if (*flag == 0) { *flag = 1; *arg = key; }
 * (ldrb/cmp/bne @0x22f8e..92, movs/strb @0x22f94..6, str @0x22f9e). */
static void popupdraw_press_touch_key(const PopupDrawEnv *env, int key)
{
    if (*env->touch_key_flag == 0) {
        *env->touch_key_flag = 1;
        *env->touch_key_arg = key;
    }
}

/* totalPopupTouch @0x27a78. */
void popupdraw_total_touch(const PopupDrawEnv *env)
{
    int tx, ty;
    const unsigned char *area = env->area;   /* bl 0x277bc @0x27a80 */

    if (popupdraw_touch_ready(env->touch_record))
        return;                              /* bne 0x27aac @0x27a8c */
    tx = *(const int *)env->touch_record;    /* ldm r5!,{r0,r1} @0x27a8e */
    ty = *((const int *)env->touch_record + 1);
    if (popupdraw_zone_hit(tx, ty,
                           *(const int *)(area + 0x18),   /* ldr [r4,#0x18] */
                           *(const int *)(area + 0x1c),   /* ldr [r4,#0x1c] */
                           *(const int *)(area + 0x30),   /* ldr [r4,#0x30] */
                           *(const int *)(area + 0x34))) { /* ldr [r4,#0x34] */
        popupdraw_press_touch_key(env, -5);  /* movs r0,#5; rsbs @0x27aa4..a8 */
    }
}

static int popupdraw_tail(const PopupDrawEnv *env)
{
    popupdraw_total_touch(env);                  /* bl 0x27a78 @0x2b322 */
    return popupdraw_total_key(env);             /* bl 0x2b294 @0x2b326 */
}

/* drawBasePopup @0x2b2d8. */
int popupdraw_base(const PopupDrawEnv *env)
{
    int t = env->get_popup_type();               /* bl 0x277c8 @0x2b2da */

    if (t == 0)                                  /* subs/beq @0x2b2e0..e2 */
        return 0;
    env->grp_set_scale(0);                       /* bl 0x69240 @0x2b2e6 */
    if (t == 1) {                                /* 0x2b2f0..f4 */
        popupdraw_simple(env);                   /* bl 0x278b8 @0x2b300 */
        return popupdraw_tail(env);              /* b 0x2b322 */
    }
    if (t == 2 || t == 0x17) {                   /* 0x2b2ea..ec, fa..fe */
        popupdraw_mutibox(env);                  /* bl 0x27910 @0x2b306 */
    } else if (t == 3) {                         /* 0x2b2f6..f8 */
        popupdraw_image(env);                    /* bl 0x2797c @0x2b30c */
        return popupdraw_tail(env);              /* b 0x2b322 */
    }
    if (t <= 0x17 && ((1u << t) & 0x80000eu) != 0)
                                                 /* 0x2b312..20 */
        return popupdraw_tail(env);
    return 0;                                    /* 0x2b32c */
}

/* drawImagePopup @0x2797c. */
void popupdraw_image(const PopupDrawEnv *env)
{
    const unsigned char *info = env->info;       /* bl 0x2785c @0x27980 */
    const unsigned char *area = env->area;       /* bl 0x277bc @0x27986 */
    const char *text = (const char *)(info + 0x88);
    const unsigned char *main_s;
    const unsigned char *entry;
    const void *const *arr;
    int p2, y, x, y2, p5;

    if ((uintptr_t)(info + 0x88) == 0)           /* cmp r6,#0 @0x27990 */
        return;
    popupdraw_base_bg(env, "OK");                /* lit 0x74d76 @0x27998 */
    p2 = *(const int *)info;                     /* ldr r0,[r5] @0x2799c */
    if (p2 != -1) {                              /* adds/beq @0x2799e..a0 */
        env->side_effect_p2(p2);                 /* bl 0x69228 @0x279a2 */
        env->draw_string((const char *)(info + 4),
                         *(const int *)area,
                         *(const int *)(area + 0xc) + 0xf,
                         1);                     /* adds r2,#0xf @0x279ac */
    }
    y = *(const int *)(area + 4)
        + (*(const int *)(area + 0x14) >> 4)     /* asrs #4 @0x279ba */
        - 0x23;                                  /* subs #0x23 @0x279be */
    env->side_effect_p2(*(const int *)(info + 0x84));
                                                 /* ldr [r3,#0x7c] @0x279c6 */
    env->draw_string(text, *(const int *)area, y,
                     1);                         /* bl 0x6c414 @0x279d4 */
    p5 = *(const short *)(info + 0x288);         /* ldrsh [r5,0x288] */
    if (p5 == -1)                                /* adds/beq @0x279de..e0 */
        return;
    x = *(const int *)area;                      /* str [sp,0x1c] @0x279e8 */
    y2 = *(const int *)(area + 4)
         + (*(const int *)(area + 0x14) >> 4);   /* @0x279ea..f0 */
    main_s = env->grp_main();                    /* *(GOT 0x792d4) */
    env->grp_draw_image(*(const int *)(main_s + 0x8c), x, y2,
                        4, 0);                   /* bl 0x6964a @0x27a04 */
    if (p5 == 2000) {                            /* cmp 0x7d0 @0x27a12 */
        env->grp_draw_image(*(const int *)(main_s + 0xac), x, y2,
                            4, 0);               /* bl 0x6964a @0x27a22 */
        return;
    }
    entry = env->grp_anim_table() + p5 * 9;      /* @0x27a2a..36 */
    arr = env->grp_img_array();                  /* *(GOT 0x792dc) */
    env->grp_draw_subimage(x, y2, 0x12, 0x12,
                           arr[(int)(signed char)entry[8]],
                           (int)(signed char)entry[3] * 0x12,
                           0, 4, 0);             /* bl 0x69618 @0x27a5e */
}

/* drawSimpleBaseBGPopup @0x27868. */
void popupdraw_base_bg(const PopupDrawEnv *env, const char *label)
{
    const unsigned char *a = env->area;          /* r4 = param_1 */

    env->draw_ui_box(*(const int *)(a + 8),      /* 0x27874..80 */
                     *(const int *)(a + 0xc),
                     *(const int *)(a + 0x10),
                     *(const int *)(a + 0x14), 0, 1);
    env->draw_ui_width_box(*(const int *)(a + 0x18),   /* 0x27886..90 */
                           *(const int *)(a + 0x1c),
                           *(const int *)(a + 0x30), 0, 0x10);
    env->draw_image_alphabet(label,              /* 0x27894..b0 */
                             (*(const int *)(a + 0x30) >> 1)
                                 + *(const int *)(a + 0x18),
                             (*(const int *)(a + 0x34) >> 1)
                                 + *(const int *)(a + 0x1c),
                             4, 0, 1, 0, 0);
}
