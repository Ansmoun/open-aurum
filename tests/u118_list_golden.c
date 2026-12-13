/* u118_list_golden.c — conductor dorado de loadList
 * @ELF 0x49acc..0x49bf2 (u118). Compila junto a port/src/save.c (no
 * toca tests/save_golden.c de BRAVO). Comandos por stdin; traza
 * determinista; el espejo independiente es tests/save_list_test.py
 * (formula recalculada en Python desde el asm, sin llamar al C).
 *
 * Comandos:
 *   init            resetea estado (globals a 0, fexist = 0, sin
 *                   payload, contadores a 0)
 *   fexist <0|1>    retorno del hook file_exist
 *   fload <hh..> end   payload hex que el hook file_load_ns copia a
 *                   buf[0..] (el fichero completo; readData* arrancan
 *                   en pos = 0)
 *   arg <v>         argumento entero de save_load_list (el retorno)
 *   lse <i> <v>     pre-inyecta ls_e_10ee20[i] (estado previo)
 *   sll             save_load_list -> "R <ret>"
 *   ls1dump         "A <3 s16> | <3 u8> | <3 s16>"
 *   ls2dump         "B <15 s32>"
 *   ls3dump         "C <3 s32> | <3 s32>"
 *   ls4dump         "D <3 s32> | <3 s32> | <3 s32> | <3 s32> | <u8>"
 *   stats           "M <savelist_calls> <play_status> <menu_status>"
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "save.h"

static SaveCtx C;
static int16_t ls_cnt[3];
static uint8_t ls_bytes[3];
static int16_t ls_x[3];
static int32_t ls_ints[15];
static int32_t ls_a[3], ls_b[3], ls_c[3], ls_d[3], ls_e[3], ls_f[3];
static uint8_t ls_flag[1];
static int fexist_ret, arg_val;
static unsigned char fload_payload[0x3e8];
static int fload_n;
static int savelist_calls, play_status, menu_status;

static void *track_alloc(int size)
{
    void *p = malloc((size_t)size);

    if (p)
        memset(p, 0, (size_t)size);
    return p;
}

static int hook_exist(const char *name)
{
    (void)name;
    return fexist_ret;
}

static int hook_load(const char *name, unsigned char *buf)
{
    (void)name;
    memcpy(buf, fload_payload, (size_t)fload_n);
    return fload_n;
}

static void hook_savelist(void)
{
    savelist_calls++;
}

static void hook_play(int v)
{
    play_status = v;
}

static void hook_menu(int v)
{
    menu_status = v;
}

/* stub de enlace: este driver no ejercita loadData (el fallback real
 * de save.c, u113 bl 0x284cc @0x5ded4, tiraria de inventory.c). */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
}

int main(void)
{
    char cmd[64];
    int i;

    memset(&C, 0, sizeof C);
    C.ls_cnt_110a2c = ls_cnt;
    C.ls_bytes_110a28 = ls_bytes;
    C.ls_x_110a22 = ls_x;
    C.ls_ints_1109d0 = ls_ints;
    C.ls_a_10ee74 = ls_a;
    C.ls_b_10ee64 = ls_b;
    C.ls_c_10ee48 = ls_c;
    C.ls_d_10ee34 = ls_d;
    C.ls_e_10ee20 = ls_e;
    C.ls_f_10ee0c = ls_f;
    C.ls_flag_110a20 = ls_flag;
    C.mem_alloc = track_alloc;
    C.mem_free = free;
    C.file_exist = hook_exist;
    C.file_load_ns = hook_load;
    C.save_list_fn = hook_savelist;
    C.set_game_play_status = hook_play;
    C.set_game_status_game_menu = hook_menu;

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(ls_cnt, 0, sizeof ls_cnt);
            memset(ls_bytes, 0, sizeof ls_bytes);
            memset(ls_x, 0, sizeof ls_x);
            memset(ls_ints, 0, sizeof ls_ints);
            memset(ls_a, 0, sizeof ls_a);
            memset(ls_b, 0, sizeof ls_b);
            memset(ls_c, 0, sizeof ls_c);
            memset(ls_d, 0, sizeof ls_d);
            memset(ls_e, 0, sizeof ls_e);
            memset(ls_f, 0, sizeof ls_f);
            memset(ls_flag, 0, sizeof ls_flag);
            memset(fload_payload, 0, sizeof fload_payload);
            fexist_ret = 0;
            arg_val = 0;
            fload_n = 0;
            savelist_calls = 0;
            play_status = 0;
            menu_status = 0;
            printf("I\n");
        } else if (!strcmp(cmd, "fexist")) {
            if (scanf("%d", &fexist_ret) != 1)
                return 2;
        } else if (!strcmp(cmd, "arg")) {
            if (scanf("%d", &arg_val) != 1)
                return 2;
        } else if (!strcmp(cmd, "lse")) {
            int idx, v;
            if (scanf("%d %d", &idx, &v) != 2)
                return 2;
            ls_e[idx] = v;
        } else if (!strcmp(cmd, "fload")) {
            char hex[8];
            fload_n = 0;
            while (scanf("%7s", hex) == 1) {
                if (!strcmp(hex, "end"))
                    break;
                fload_payload[fload_n++] =
                    (unsigned char)strtol(hex, NULL, 16);
            }
            printf("L %d\n", fload_n);
        } else if (!strcmp(cmd, "sll")) {
            printf("R %d\n", save_load_list(&C, arg_val));
        } else if (!strcmp(cmd, "ls1dump")) {
            printf("A %d %d %d | %d %d %d | %d %d %d\n",
                   ls_cnt[0], ls_cnt[1], ls_cnt[2],
                   ls_bytes[0], ls_bytes[1], ls_bytes[2],
                   ls_x[0], ls_x[1], ls_x[2]);
        } else if (!strcmp(cmd, "ls2dump")) {
            printf("B");
            for (i = 0; i < 15; i++)
                printf(" %d", ls_ints[i]);
            printf("\n");
        } else if (!strcmp(cmd, "ls3dump")) {
            printf("C %d %d %d | %d %d %d\n",
                   ls_a[0], ls_a[1], ls_a[2],
                   ls_b[0], ls_b[1], ls_b[2]);
        } else if (!strcmp(cmd, "ls4dump")) {
            printf("D %d %d %d | %d %d %d | %d %d %d | %d %d %d | %d\n",
                   ls_c[0], ls_c[1], ls_c[2],
                   ls_d[0], ls_d[1], ls_d[2],
                   ls_e[0], ls_e[1], ls_e[2],
                   ls_f[0], ls_f[1], ls_f[2],
                   ls_flag[0]);
        } else if (!strcmp(cmd, "stats")) {
            printf("M %d %d %d\n", savelist_calls, play_status,
                   menu_status);
        } else {
            return 2;
        }
    }
    return 0;
}
