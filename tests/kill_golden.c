/* Golden de kill.c (addKill @0x5af28, resetKill @0x5aeb4, updateKill
 * @0x5b078, drawKill @0x5b11c, cash dungeon 0x25ad0..0x25b66 y el frame
 * counter @0x1ea100 de updateGame2 @0x22d40). Driver stdin-driven: el
 * test python compara contra un espejo independiente calculado desde el
 * ELF (CASH_DUNGEON_TABLE @0xc357e) y el asm (capstone).
 *
 * Comandos:
 *   kind <n>              *(u8*)0x110a20 (byte crudo, se lee (s8))
 *   frame <n>             *(int*)0x1ea100
 *   st <hex> <v>          byte del cluster 0x11c428+off
 *   st16 <hex> <v>        u16 del cluster 0x11c428+off
 *   cashinit              initCashDungeonMonsterCount @0x25afc
 *   cashidx <id>          getCashDungeonMapIndex @0x25ad0
 *   cashtotal <id>        getCashDungeonMonsterTotalCount @0x25b50
 *   cashupd               updateCashDungeonMonsterTotalCount @0x25b30
 *   add | reset | update | tick | draw
 *   dump                  "K ..." estado canonico
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kill.h"

static int drawn_scale = -1, drawn_number = -1, drawn_x = -1, drawn_y = -1;
static int drawn_img = -1, drawn_imgx = -1, drawn_imgy = -1;

static void cb_scale(int n) { drawn_scale = n; }
static void cb_number(int v, int x, int y, int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    drawn_number = v; drawn_x = x; drawn_y = y;
}
static void cb_img(unsigned int h, int x, int y, int a, int b)
{
    (void)a; (void)b;
    drawn_img = (int)h; drawn_imgx = x; drawn_imgy = y;
}

int main(void)
{
    char line[256];
    KillDrawEnv denv;

    memset(&denv, 0, sizeof denv);
    denv.set_scale = cb_scale;
    denv.draw_number = cb_number;
    denv.draw_img = cb_img;
    while (fgets(line, sizeof line, stdin)) {
        char cmd[32], arg1[32], arg2[32];
        unsigned long a = 0, b = 0;
        int n = sscanf(line, "%31s %31s %31s", cmd, arg1, arg2);
        if (n < 1)
            continue;
        if (n > 1)
            a = strtoul(arg1, 0, 0);
        if (n > 2)
            b = strtoul(arg2, 0, 0);
        if (!strcmp(cmd, "kind")) {
            kill_set_kind((int)(long)a);
        } else if (!strcmp(cmd, "frame")) {
            kill_dbg_frame((int)(long)a);
        } else if (!strcmp(cmd, "add")) {
            kill_add();
        } else if (!strcmp(cmd, "reset")) {
            kill_reset();
        } else if (!strcmp(cmd, "update")) {
            kill_update();
        } else if (!strcmp(cmd, "tick")) {
            kill_frame_tick();
        } else if (!strcmp(cmd, "cashinit")) {
            kill_cash_init();
        } else if (!strcmp(cmd, "cashidx")) {
            printf("IDX %d\n", kill_cash_map_index((int)(long)a));
        } else if (!strcmp(cmd, "cashtotal")) {
            printf("TOT %d\n", kill_cash_total((int)(long)a));
        } else if (!strcmp(cmd, "cashupd")) {
            kill_cash_update_total();
        } else if (!strcmp(cmd, "draw")) {
            kill_dbg_draw_state(0x1a0, (int)(long)a, 0x777);
            drawn_scale = drawn_number = drawn_x = drawn_y = -1;
            drawn_img = drawn_imgx = drawn_imgy = -1;
            kill_draw(&denv);
            printf("DRAW sc=%d num=%d x=%d y=%d img=%d ix=%d iy=%d\n",
                   drawn_scale, drawn_number, drawn_x, drawn_y,
                   drawn_img, drawn_imgx, drawn_imgy);
        } else if (!strcmp(cmd, "st")) {
            kill_dbg_state()[a] = (unsigned char)b;
        } else if (!strcmp(cmd, "st16")) {
            kill_dbg_state()[a] = (unsigned char)(b & 0xFF);
            kill_dbg_state()[a + 1] = (unsigned char)((b >> 8) & 0xFF);
        } else if (!strcmp(cmd, "dump")) {
            unsigned char *st = kill_dbg_state();
            int i;
            printf("K f=%d last=%d streak=%u f428=%u t429=%u sa=%u "
                   "ff=%u q42c=%u t42d=%u ui=%u n430=%u kind=%d",
                   kill_frame_count(),
                   *(int *)(void *)(st + 0x10),
                   *(unsigned short *)(void *)(st + 0xa),
                   st[0], st[1], st[2], st[3], st[4], st[5],
                   *(unsigned short *)(void *)(st + 6),
                   *(unsigned short *)(void *)(st + 8),
                   kill_get_kind());
            for (i = -4; i < 30; i++)
                printf(" %d", kill_get_counter(i));
            printf("\n");
        }
    }
    return 0;
}
