/* question.c \u2014 questionPopupKey + drawEventPopup (ver question.h). */
#include "question.h"

/* questionPopupKey @0x2b1f8. */
int question_popup_key(const QuestionEnv *env)
{
    int key;

    if (*env->draw_flag == 0)                    /* ldrb/cmp @0x2b202..06 */
        return 0;
    key = *env->key_global;                      /* ldr r3,[r5] @0x2b20c */

    if (key == 0x34 || key == 0x36
        || key == -3 || key == -4) {             /* 0x2b212..36 */
        *env->confirm_byte ^= 1;                 /* eors/strb @0x2b23c..40 */
        return 0;
    }
    if (key == 0x30 || key == 0x35
        || key == -5 || key == -0x10) {          /* 0x2b218..30 */
        env->set_popup_type(0);                  /* bl 0x29e14 @0x2b246 */
        if (key == 0x30 || key == -0x10)         /* 0x2b24c..54 */
            *env->confirm_byte = 1;              /* strb @0x2b25c */
        return 1;                                /* movs r0,#1 @0x2b258 */
    }
    return 0;                                    /* 0x2b260 */
}

/* drawEventPopup @0x4b388. */
void question_draw_event(const QuestionEnv *env)
{
    int t = env->get_popup_type();               /* bl 0x277c8 @0x4b38a */

    if (t == 1)                                  /* beq/bne @0x4b39a */
        env->draw_simple();                      /* bl 0x278b8 @0x4b3a8 */
    else if (t == 2 || t == 0x17)                /* 0x4b392/a2..a4 */
        env->draw_mutibox();                     /* bl 0x27910 @0x4b3ae */
    else if (t == 3)                             /* beq @0x4b3a0 */
        env->draw_image();                       /* bl 0x2797c @0x4b3b4 */
}

/* leftRightQuestionPopupKey @0x2b050. */
void question_leftright_key(const LeftRightEnv *env)
{
    int key, c;

    if (*env->draw_flag == 0)                    /* ldrb/cmp @0x2b05a..5e */
        return;
    key = *env->key_global;                      /* ldr r2,[r2] @0x2b064 */

    if (key == 0x34 || key == 0x36
        || key == -3 || key == -4) {             /* 0x2b06a..8e */
        *env->confirm_byte ^= 1;                 /* eors/strb @0x2b094..98 */
        return;
    }
    if (key == 0x35 || key == -5) {              /* 0x2b074..88 */
        c = *env->confirm_byte;                  /* ldrb @0x2b0a0 */
        if (c == 0)                              /* cmp/bne @0x2b0a4 */
            env->wear_item(*env->wear_item_id,   /* ldr r4,[r2] @0x2b0ac */
                           env->get_sort_index(  /* bl 0x630d4 @0x2b0b4 */
                               (int)(signed char)*env->sort_byte),
                           3);                   /* movs r2,#3 @0x2b0be */
        else if (c == 1)                         /* cmp #1 @0x2b0c2 */
            env->wear_item(*env->wear_item_id,
                           env->get_sort_index(
                               (int)(signed char)*env->sort_byte),
                           4);                   /* movs r2,#4 @0x2b0de */
        env->set_popup_type(0);                  /* bl 0x29e14 @0x2b0e6 */
        return;
    }
    if (key == 0x30 || key == -0x10)             /* 0x2b072/084 */
        env->set_popup_type(0);                  /* bl 0x29e14 @0x2b0e6 */
}

/* cashItemPayquestionPopupKey @0x2042c. */
int question_cash_pay_key(const QuestionEnv *env)
{
    int key;

    if (*env->draw_flag == 0)                    /* ldrb/cmp @0x20436..3a */
        return 0;
    env->set_net_no_touch_time();                /* bl 0x6b0e4 @0x2043c */
    key = *env->key_global;                      /* ldr r3,[r5] @0x20444 */

    if (key == 0x34 || key == 0x36
        || key == -3 || key == -4) {             /* 0x20446..6c */
        *env->confirm_byte ^= 1;                 /* eors/strb @0x20474..78 */
        return 0;
    }
    if (key == 0x30 || key == 0x35
        || key == -5 || key == -0x10) {          /* 0x2047c..8c */
        env->set_popup_type(0);                  /* bl 0x29e14 @0x2047e */
        if (key == 0x30 || key == -0x10)         /* 0x20482..8c */
            *env->confirm_byte = 1;              /* strb @0x20494 */
        return 1;                                /* movs r0,#1 @0x20488 */
    }
    return 0;                                    /* 0x20498 */
}

unsigned char question_sort_flag;        /* 0x10673c (GOT 0x7934c) */
unsigned short question_sort_tab[0x100]; /* 0x11cb62 (GOT 0x79d6c) */

/* getSortIndex @0x630d4 (ELF, Thumb, verificado con capstone):
 *   r3 = *(GOT 0x7934c) = 0x10673c; if (*(u8*)0x10673c != 0) {
 *       r3 = *(GOT 0x79d6c) = 0x11cb62 (tabla u16 en .bss)
 *       idx = *(u16*)(0x11cb62 + idx*2)   (lsls #1 @0x630e2 + ldrh)
 *   }
 *   return (s16)idx. */
int question_get_sort_index(int idx)
{
    if (question_sort_flag != 0)
        idx = question_sort_tab[idx];
    return (short)idx;
}
