/* Golden de questbook.c (checkShowQuest @0x33dbc / getQuestList
 * @0x29910). Driver stdin-driven: el test python compara contra un
 * espejo independiente desde el asm (capstone).
 *
 * Comandos:
 *   mrec <i> <id> <x> <vidx> <y>   record main[i] (8 bytes, s16 x4)
 *   srec <i> <id> <item> <x>       record side[i] (6 bytes, s16 x3)
 *   vt <i> <v>                     value_table[i] (u16)
 *   itm <i> <id> <val>             item simulado de searchItemFromInven
 *                                  (items[i][0..1] = id, [2..3] = val)
 *   total <v>                      *(s16*)list_total
 *   lsrc <i> <v>                   list_src[i] (u16)
 *   check <id>                     questbook_check_show
 *   list <page>                    questbook_get_list
 *   dump                           flag/index/value + list_out[6] + tablas
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "questbook.h"

static unsigned char main_tab[0x49 * 8];
static unsigned char side_tab[0x26 * 6];
static unsigned short value_tab[0x100];
static unsigned short total_s;
static unsigned short src_tab[0x100];
static unsigned short list_out[6];
static unsigned short show_flag, show_index, show_value;

static unsigned char items[8][8];

static unsigned char *fake_search(int id)
{
    int i;
    for (i = 0; i < 8; i++) {
        int iid = items[i][0] | (items[i][1] << 8);
        if (iid == id)
            return items[i];
    }
    return 0;
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static void put16(unsigned char *p, int v)
{
    p[0] = (unsigned char)(v & 0xff);
    p[1] = (unsigned char)((v >> 8) & 0xff);
}

int main(void)
{
    char line[512];
    QuestBookEnv env;

    memset(main_tab, 0, sizeof main_tab);
    memset(side_tab, 0, sizeof side_tab);
    memset(value_tab, 0, sizeof value_tab);
    memset(src_tab, 0, sizeof src_tab);
    env.show_flag = &show_flag;
    env.show_index = &show_index;
    env.show_value = &show_value;
    env.main_table = main_tab;
    env.side_table = side_tab;
    env.value_table = value_tab;
    env.search_item = fake_search;
    env.list_out = list_out;
    env.list_total = &total_s;
    env.list_src = src_tab;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "mrec")) {
            int i = atoi(tok());
            int id = (int)strtol(tok(), 0, 0);
            int x = (int)strtol(tok(), 0, 0);
            int vidx = (int)strtol(tok(), 0, 0);
            int y = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 0x49) {
                put16(main_tab + i * 8, id);
                put16(main_tab + i * 8 + 2, x);
                put16(main_tab + i * 8 + 4, vidx);
                put16(main_tab + i * 8 + 6, y);
            }
        } else if (!strcmp(t, "srec")) {
            int i = atoi(tok());
            int id = (int)strtol(tok(), 0, 0);
            int item = (int)strtol(tok(), 0, 0);
            int x = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 0x26) {
                put16(side_tab + i * 6, id);
                put16(side_tab + i * 6 + 2, item);
                put16(side_tab + i * 6 + 4, x);
            }
        } else if (!strcmp(t, "vt")) {
            int i = (int)strtol(tok(), 0, 0);
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 0x100)
                value_tab[i] = (unsigned short)v;
        } else if (!strcmp(t, "itm")) {
            int i = atoi(tok());
            int id = (int)strtol(tok(), 0, 0);
            int val = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 8) {
                put16(items[i], id);
                put16(items[i] + 2, val);
            }
        } else if (!strcmp(t, "total")) {
            total_s = (unsigned short)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "lsrc")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 0x100)
                src_tab[i] = (unsigned short)v;
        } else if (!strcmp(t, "check")) {
            questbook_check_show(&env, (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "list")) {
            questbook_get_list(&env, atoi(tok()));
        } else if (!strcmp(t, "dump")) {
            int i;
            printf("F %d I %d V %d\n", show_flag, show_index, show_value);
            printf("L");
            for (i = 0; i < 6; i++)
                printf(" %d", (short)list_out[i]);
            printf("\n");
        }
    }
    return 0;
}
