/* questbook.c \u2014 libro de quests (ver questbook.h para el asm). */
#include "questbook.h"

/* checkShowQuest @0x33dbc. */
void questbook_check_show(const QuestBookEnv *env, int id)
{
    int i;

    *env->show_flag = 0;                          /* strh r3,[r5] @0x33dbe */

    for (i = 0; i != 0x49; i++) {                 /* 0x33df0..f4 */
        const unsigned char *rec = env->main_table + i * 8;
        int rid = (int)(short)(rec[0] | (rec[1] << 8));

        if (rid != id)                            /* cmp r7,r0 @0x33dd0 */
            continue;
        *env->show_flag = 1;                      /* 0x33dd4..d6 */
        *env->show_index = (unsigned short)i;     /* strh @0x33ddc */
        {
            int vi = (int)(short)(rec[4] | (rec[5] << 8));
            *env->show_value = env->value_table[vi];  /* ldrh @0x33dec */
        }
        return;
    }

    for (i = 0; i != 0x26; i++) {                 /* 0x33e34..3a */
        const unsigned char *rec = env->side_table + i * 6;
        int rid = (int)(short)(rec[0] | (rec[1] << 8));

        if (rid != id)                            /* cmp @0x33e06 */
            continue;
        *env->show_flag = 2;                      /* 0x33e0a..0c */
        *env->show_index = (unsigned short)i;     /* strh @0x33e12 */
        {
            int iid = (int)(short)(rec[2] | (rec[3] << 8));
            unsigned char *it = env->search_item(iid);  /* bl 0x6295c */

            if (it == 0)                          /* cmp r0,#0 @0x33e26 */
                *env->show_value = 0;             /* strh r0 @0x33e2a */
            else
                *env->show_value =
                    (unsigned short)(it[2] | (it[3] << 8)); /* ldrh @0x33e2e */
        }
        return;
    }
}

/* getQuestList @0x29910. */
void questbook_get_list(const QuestBookEnv *env, int page)
{
    int base = page * 6;                          /* muls r0,#6 @0x2992c */
    int total = (int)(short)*env->list_total;     /* ldrsh @0x29938 */
    int k;

    for (k = 0; k < 6; k++)                       /* 0x2991e..28 */
        env->list_out[k] = 0xffff;
    for (k = 0; k < 6; k++) {
        if (base + k >= total)                    /* bge 0x29966 @0x29958 */
            break;
        env->list_out[k] = env->list_src[base + k];  /* ldrh/strh */
    }
}
