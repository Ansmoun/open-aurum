/* u117_joypad_golden.c — conductor dorado de saveJoypad2File
 * @ELF 0x49d3c..0x49e28 y loadJoypadFromFile @0x49e30..0x49f3c (u117).
 * Compila junto a port/src/save.c (no toca tests/save_golden.c de
 * BRAVO). Comandos por stdin; traza determinista; el espejo
 * independiente es tests/save_joypad_test.py (formula recalculada en
 * Python desde el asm, sin llamar al C).
 *
 * Comandos:
 *   init            resetea estado (jp/dt/cur a 0, contadores a 0,
 *                   fexist = 0, sin fload payload)
 *   jp <i> <v>      jp_10fe1c[i] = v (0..27)
 *   dt <a> <b> <c> <f>   dt_11bbb0 = {a,b,c,f}
 *   cur <a> <b> <c> <d> <e>  cur_10fff0 = {a,b,c,d,e}
 *   fexist <0|1>    retorno del hook file_exist
 *   gcton           activa el hook get_current_time (solo cuenta)
 *   fload <hh..>    payload hex que el hook file_load_ns copia al buf
 *   sj              save_save_joypad_2_file -> "R <ret>"
 *   lj              save_load_joypad_from_file -> "R <ret>"
 *   jpdump          "J <28 ints separados por espacio>"
 *   dtdump          "T <4 ints>"
 *   savedump        "S <hex del snapshot del hook file_save_ns>"
 *                   (el hook copia lo pasado a file_save_ns)
 *   stats           "M <allocs> <frees>"
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "save.h"

static SaveCtx C;
static int32_t jp[28];
static int32_t dt[4];
static int32_t cur[5];
static int fexist_ret;
static int gct_on, gct_calls;
static unsigned char fload_payload[0x3e8];
static int fload_n;
static unsigned char save_snap[0x3e8];
static int save_snap_n;
static char save_name[64];
static int allocs, frees;

static void *track_alloc(int size)
{
    unsigned char *p = malloc((size_t)size);

    if (p)
        memset(p, 0, (size_t)size);
    allocs++;
    return p;
}

static void track_free(void *p)
{
    free(p);
    frees++;
}

static int hook_exist(const char *name)
{
    (void)name;
    return fexist_ret;
}

static void hook_gct(void)
{
    gct_calls++;
}

static int hook_load(const char *name, unsigned char *buf)
{
    (void)name;
    memcpy(buf, fload_payload, (size_t)fload_n);
    return fload_n;
}

static int hook_save(const char *name, const unsigned char *buf, int size)
{
    snprintf(save_name, sizeof save_name, "%s", name);
    if (size > 0x3e8)
        size = 0x3e8;
    memcpy(save_snap, buf, (size_t)size);
    save_snap_n = size;
    return 1;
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
    C.jp_10fe1c = jp;
    C.dt_11bbb0 = dt;
    C.cur_10fff0 = cur;
    C.mem_alloc = track_alloc;
    C.mem_free = track_free;
    C.file_exist = hook_exist;
    C.file_load_ns = hook_load;
    C.file_save_ns = hook_save;

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(jp, 0, sizeof jp);
            memset(dt, 0, sizeof dt);
            memset(cur, 0, sizeof cur);
            memset(fload_payload, 0, sizeof fload_payload);
            memset(save_snap, 0, sizeof save_snap);
            fexist_ret = 0;
            gct_on = 0;
            gct_calls = 0;
            fload_n = 0;
            save_snap_n = 0;
            save_name[0] = 0;
            allocs = 0;
            frees = 0;
            printf("I\n");
        } else if (!strcmp(cmd, "jp")) {
            int idx, v;
            if (scanf("%d %d", &idx, &v) != 2)
                return 2;
            jp[idx] = v;
        } else if (!strcmp(cmd, "dt")) {
            int a, b, c, f;
            if (scanf("%d %d %d %d", &a, &b, &c, &f) != 4)
                return 2;
            dt[0] = a; dt[1] = b; dt[2] = c; dt[3] = f;
        } else if (!strcmp(cmd, "cur")) {
            int a, b, c, d, e;
            if (scanf("%d %d %d %d %d", &a, &b, &c, &d, &e) != 5)
                return 2;
            cur[0] = a; cur[1] = b; cur[2] = c; cur[3] = d; cur[4] = e;
        } else if (!strcmp(cmd, "fexist")) {
            if (scanf("%d", &fexist_ret) != 1)
                return 2;
        } else if (!strcmp(cmd, "gcton")) {
            C.get_current_time = gct_on ? NULL : hook_gct;
            gct_on = !gct_on;
            printf("G %d\n", gct_on);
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
        } else if (!strcmp(cmd, "sj")) {
            printf("R %d\n", save_save_joypad_2_file(&C));
        } else if (!strcmp(cmd, "lj")) {
            printf("R %d\n", save_load_joypad_from_file(&C));
        } else if (!strcmp(cmd, "jpdump")) {
            printf("J");
            for (i = 0; i < 28; i++)
                printf(" %d", jp[i]);
            printf("\n");
        } else if (!strcmp(cmd, "dtdump")) {
            printf("T %d %d %d %d\n", dt[0], dt[1], dt[2], dt[3]);
        } else if (!strcmp(cmd, "savedump")) {
            printf("N %s\n", save_name);
            printf("S ");
            for (i = 0; i < save_snap_n; i++)
                printf("%02x", save_snap[i]);
            printf("\n");
        } else if (!strcmp(cmd, "stats")) {
            printf("M %d %d %d\n", allocs, frees, gct_calls);
        } else {
            return 2;
        }
    }
    return 0;
}
