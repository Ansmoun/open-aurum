/* popup.c — cluster de popups (ver popup.h para el desassembly). */
#include "popup.h"

#include <string.h>

/* setPopupPos @0x277fc. */
void popup_set_pos(const PopupEnv *env, int param)
{
    unsigned char *a = env->area;                /* GOT 0x795d0 */
    int h = *env->screen_a;                      /* **(0x79210) @0x2780e..10 */
    int v = *env->screen_b;                      /* **(0x79214) @0x2781e..20 */
    int mid = v - (param >> 1);                  /* asrs r1, r0, #1 */

    *(int *)(a + 0x10) = 0xf0;                   /* 0x27800..06 */
    *(int *)(a + 0x14) = param;                  /* 0x2780a */
    *(int *)(a + 8) = h - 0x78;                  /* 0x27814..16 */
    *(int *)(a + 0) = h;                         /* 0x2781a */
    *(int *)(a + 4) = v;                         /* 0x27826 */
    *(int *)(a + 0xc) = mid;                     /* 0x2782e */
    *(int *)(a + 0x30) = 0x50;                   /* 0x27828..2a */
    *(int *)(a + 0x34) = 0x16;                   /* 0x2782c..30 */
    *(int *)(a + 0x1c) = mid + param - 0x21;     /* 0x27832..42 */
    *(int *)(a + 0x18) = h - 0x28;               /* 0x27834..40 */
    *(int *)(a + 0x20) = h - 0x50;               /* 0x27836..44 */
    *(int *)(a + 0x28) = h + 0xf;                /* 0x2783e..48 */
    *(int *)(a + 0x24) = mid + param - 0x21;     /* 0x27846..4a */
}

/* setPopupType @0x29e14. */
void popup_set_type(const PopupEnv *env, int type)
{
    unsigned char h = 0xb4;                      /* movs r0, #0xb4 */

    *env->type_global = type;                    /* str r0, [r3] @0x29e22 */
    if ((unsigned)(type - 0x17) <= 3)            /* cmp r2,#3/bhi @0x29e26 */
        h = env->height_table[type - 0x17];      /* ldrb [r3, r2] @0x29e30 */
    popup_set_pos(env, h);                       /* bl 0x277fc @0x29e32 */

    if (type == 0xb || type == 9
        || (type >= 0x11 && type <= 0x13)) {     /* 0x29e36..58 */
        env->set_button_info_index(0);           /* bl 0x29b5c */
        env->set_draw_item_info_start_y(0x3e);   /* bl 0x29e04 */
    } else if (type == 6) {                      /* 0x29e3c..88 */
        env->set_dead_server_time();             /* bl 0x6b16c */
    } else if (type == 0) {                      /* 0x29e44..8e */
        *env->byte_11c3fa = 0;                   /* strb r4, [r3] @0x29e94 */
    } else if (type == 0x1a) {                   /* 0x29e52..66 */
        env->check_string_line_num((const char *)(env->info + 0x88),
                                   *(int *)(env->area + 0x10) - 0x14);
        env->set_notice_total_line_count();      /* bl 0x1d4fc */
        env->set_notice_index(0);                /* bl 0x1d4dc */
    }
}

/* setPopupInfo @0x2b334. */
const char *popup_set_info(const PopupEnv *env, const char *text1, int p2,
                           const char *text2, int p4, short p5, int type)
{
    unsigned char *info = env->info;             /* GOT 0x795dc */

    *(int *)(info + 0) = p2;                     /* str r1, [r4] @0x2b348 */
    if (text1) {                                 /* cmp r5,#0 @0x2b34c */
        if (strlen(text1) > 0x80)                /* blx strlen @0x2b352 */
            return text1;                        /* 0x2b394 */
        strcpy((char *)(info + 4), text1);       /* blx strcpy @0x2b35e */
    }
    *(int *)(info + 0x84) = p4;                  /* str r7 @0x2b366 */
    if (text2) {                                 /* cmp r6,#0 @0x2b368 */
        if (strlen(text2) > 0x200)               /* 0x2b372..78 */
            return text1;                        /* 0x2b394 */
        strcpy((char *)(info + 0x88), text2);    /* @0x2b37a..80 */
    }
    *(uint16_t *)(info + 0x288) = (uint16_t)p5;  /* strh @0x2b388..8c */
    popup_set_type(env, type);                   /* bl 0x29e14 @0x2b390 */
    return text1;
}

/* getPopupArea @0x277bc. */
unsigned char *popup_get_area(const PopupEnv *env)
{
    return env->area;
}

/* getPopupType @0x277c8. */
int popup_get_type(const PopupEnv *env)
{
    return *env->type_global;
}

/* getPopupInfo @0x2785c. */
unsigned char *popup_get_info(const PopupEnv *env)
{
    return env->info;
}

/* setPopupNextStepType @0x277d8 (byte @0x10eb0c, GOT 0x795d8). */
void popup_set_next_step_type(const PopupEnv *env, int v)
{
    env->info[-0x40] = (unsigned char)v;         /* strb r0, [r3] @0x277de */
}

/* getPopupNextStepType @0x277e8 (ldrb + sxth @0x277ee..f2). */
int popup_get_next_step_type(const PopupEnv *env)
{
    return (int)(signed char)env->info[-0x40];
}

/* eventPopupKey @0x4b440. */
void popup_event_key(const PopupEnv *env)
{
    int key;

    if (env->draw_flag[0] == 0)                  /* GOT 0x79254 @0x4b448 */
        return;
    key = *env->key_global;                      /* GOT 0x79258 @0x4b454 */
    if (key != -5 && key != 0x35)                /* 0x4b456..5c */
        return;
    if (env->next_alert() == 0)                  /* bl 0x4b3f0 @0x4b45e */
        return;
    popup_set_type(env, 0);                      /* bl 0x29e14 @0x4b468 */
    env->set_game_status_game_playing(1);        /* bl 0x4a8c4 @0x4b46e */
    if ((int16_t)*env->toast_timer < 0)          /* ldrsh @0x4b47a */
        *env->toast_timer = 0x14;                /* strh @0x4b482 */
}

/* initPopupInfo @0x2cb30. */
void popup_init_info(PopupEnv *env)
{
    memset(env->area, 0, 0x38);              /* blx memset @0x2cb3c */
    memset(env->info, 0, 0x28c);             /* blx memset @0x2cb4c */
    memset(env->clr_10eac0, 0, 0x18);        /* blx memset @0x2cb5a */
    memset(env->clr_10ea9c, 0, 0x24);        /* blx memset @0x2cb68 */
    popup_set_type(env, 0);                  /* bl 0x29e14 @0x2cb6e */
    popup_set_processing_type(env, 0);       /* bl 0x27c10 @0x2cb74 */
    popup_set_next_step_type(env, 0);        /* bl 0x277d8 @0x2cb7a */
}

/* setProcessingType @0x27c10. */
void popup_set_processing_type(const PopupEnv *env, int v)
{
    *env->proc_type = (unsigned char)v;      /* strb r0,[r3] @0x27c16 */
}

/* setNoticeIndex @ELF 0x1d4dc..0x1d4e4 (Ghidra 0x2d4dc): *(int *)GOT =
 * r0 (store plano; el port recibe el global por puntero). */
void popup_set_notice_index(int *g, int idx)
{
    *g = idx;                                /* str r0,[r3] @0x1d4e2 */
}

/* setNoticeTotalLineCount @ELF 0x1d4fc..0x1d50e (Ghidra 0x2d4fc):
 * subs r0,#5 @0x1d4fe; *g = r0; si r0 < 0 (bge no tomado) -> 0
 * @0x1d50a-c: guarda max(n - 5, 0). */
void popup_set_notice_total_line_count(int *g, int n)
{
    int v = (int)((unsigned int)n - 5u);
    *g = v;
    if (v < 0)
        *g = 0;
}

/* setDrawItemInfoStartY @ELF 0x29e04..0x29e0c (Ghidra 0x39e04):
 * ldr/add/ldr (GOT 0x79694 -> 0x10eaf8) + str r0,[r3] @0x29e0a:
 * store plano de 32 bits (el port recibe el global por puntero). */
void popup_set_draw_item_info_start_y(int *g, int v)
{
    *g = v;                                  /* str r0,[r3] @0x29e0a */
}
