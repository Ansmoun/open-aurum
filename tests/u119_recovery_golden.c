/* u119_recovery_golden.c — conductor dorado de setSendSaveData
 * @ELF 0x1d37c..0x1d412 y makeRecoverySaveData @0x1d42c..0x1d4ae
 * (u119). Compila junto a port/src/save.c (no toca
 * tests/save_golden.c de BRAVO). Comandos por stdin; traza
 * determinista; el espejo independiente es
 * tests/save_recovery_test.py (formula recalculada en Python desde
 * el asm, sin llamar al C).
 *
 * Comandos:
 *   init            resetea estado (struct de red a 0, ficheros
 *                   scriptados vacios, log de saves vacio)
 *   netoff <0|1>    1 -> hook get_network_struct retorna NULL
 *   gsize <i> <n>   tamano scriptado del fichero i (0..4; 0 = no
 *                   existe para file_ns_size)
 *   fload <i> <hh..> end   payload hex del fichero i
 *   poke <off> <hh..>     escribe bytes en base+0xc14+off (estado
 *                   previo del buffer de recovery)
 *   snd             save_send_save_data -> "R <off>" + hexdump
 *                   "B <hh..>" de base+0xc14..+off
 *   rec             save_make_recovery_save_data -> una linea
 *                   "S <i> <name> <hh..>" por fichero grabado
 *   clear           limpia el log de saves (entre recs)
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "save.h"

static SaveCtx C;
static unsigned char netbase[0x1000];
static int netoff_flag;
static int fsize[5];
static unsigned char fdata[5][0x400];
static int fdata_n[5];

struct Saved {
    int idx;
    char name[16];
    int size;
    unsigned char data[0x400];
};
static struct Saved saved_log[8];
static int saved_n;

static const char *const NAMES[5] = {
    "save0", "save1", "save2", "shareData", "list"
};

static void *hook_net(void)
{
    if (netoff_flag)
        return (void *)0;
    return netbase;
}

static int hook_size(const char *name)
{
    int i;

    for (i = 0; i < 5; i++)
        if (!strcmp(name, NAMES[i]))
            return fsize[i];
    return 0;
}

static int hook_load(const char *name, unsigned char *buf)
{
    int i;

    for (i = 0; i < 5; i++)
        if (!strcmp(name, NAMES[i])) {
            memcpy(buf, fdata[i], (size_t)fdata_n[i]);
            return fdata_n[i];
        }
    return 0;
}

static int hook_save(const char *name, const unsigned char *buf, int size)
{
    int i;

    for (i = 0; i < 5; i++)
        if (!strcmp(name, NAMES[i])) {
            saved_log[saved_n].idx = i;
            strcpy(saved_log[saved_n].name, name);
            saved_log[saved_n].size = size;
            memcpy(saved_log[saved_n].data, buf, (size_t)size);
            saved_n++;
            return size;
        }
    return 0;
}

/* stub de enlace: este driver no ejercita loadData (el fallback real
 * de save.c, u113 bl 0x284cc @0x5ded4, tiraria de inventory.c). */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
}

static void parse_hex(unsigned char *dst, int *n)
{
    char tok[8192];

    *n = 0;
    while (scanf("%8191s", tok) == 1 && strcmp(tok, "end") != 0) {
        int k;

        for (k = 0; tok[k] && tok[k + 1]; k += 2) {
            unsigned v;

            sscanf(tok + k, "%2x", &v);
            dst[(*n)++] = (unsigned char)v;
        }
    }
}

static void hexdump(const unsigned char *p, int n)
{
    int i;

    printf("B");
    for (i = 0; i < n; i++)
        printf(" %02x", p[i]);
    printf("\n");
}

int main(void)
{
    char cmd[64];
    int i;

    memset(&C, 0, sizeof C);
    C.get_network_struct = hook_net;
    C.file_ns_size = hook_size;
    C.file_load_ns = hook_load;
    C.file_save_ns = hook_save;

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(netbase, 0, sizeof netbase);
            netoff_flag = 0;
            memset(fsize, 0, sizeof fsize);
            memset(fdata, 0, sizeof fdata);
            memset(fdata_n, 0, sizeof fdata_n);
            saved_n = 0;
        } else if (!strcmp(cmd, "netoff")) {
            scanf("%d", &netoff_flag);
        } else if (!strcmp(cmd, "gsize")) {
            scanf("%d", &i);
            scanf("%d", &fsize[i]);
        } else if (!strcmp(cmd, "fload")) {
            scanf("%d", &i);
            parse_hex(fdata[i], &fdata_n[i]);
        } else if (!strcmp(cmd, "poke")) {
            unsigned char tmp[0x400];
            int off, n;

            scanf("%d", &off);
            parse_hex(tmp, &n);
            memcpy(netbase + 0xc14 + off, tmp, (size_t)n);
        } else if (!strcmp(cmd, "snd")) {
            int r = save_send_save_data(&C);

            printf("R %d\n", r);
            if (r > 0)
                hexdump(netbase + 0xc14, r);
        } else if (!strcmp(cmd, "rec")) {
            saved_n = 0;
            save_make_recovery_save_data(&C);
            for (i = 0; i < saved_n; i++) {
                printf("S %d %s ", saved_log[i].idx, saved_log[i].name);
                hexdump(saved_log[i].data, saved_log[i].size);
            }
        } else if (!strcmp(cmd, "clear")) {
            saved_n = 0;
        }
    }
    return 0;
}
