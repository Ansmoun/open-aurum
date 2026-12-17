/* gemwrite_golden.c — conductor dorado del cluster gemas-escritura
 * (u522): addGem @0x49cd0, fakeSaveGemData @0x49cec,
 * saveGemData2File @0x4cdd0, saveTempGemFile @0x4ce7c, saveGemData
 * @0x4cf0c (save.c). Lee comandos por stdin e imprime traza
 * determinista; el espejo independiente es tests/gemwrite_test.py.
 *
 * Comandos:
 *   rand <seed>   resetea el LCG del hook getRandom
 *   gem <v>       myGEM = v
 *   add <n>       save_add_gem -> "R <ret>" + "V <myGEM>"
 *   fake          save_fake_save_gem_data
 *   s2f           save_save_gem_data_2_file -> "R <ret>"
 *   temp          save_save_temp_gem_file -> "R <ret>"
 *   sg            save_save_gem_data -> "R <ret>"
 *
 * Tokens de traza (en orden de llamada):
 *   A <size>  mem_alloc · Z mem_free · G <ret> getRandom
 *   W <name> <size> <hex32> FILE_SaveNSData (hook ficticio)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "save.h"

static int32_t my_gem;
static uint32_t g_seed;
static SaveCtx C;

static void log_add(const char *s)
{
    printf("%s\n", s);
}

static void *hk_alloc(int size)
{
    char t[32];
    unsigned char *p = malloc((size_t)size);
    int i;

    /* memoria "no inicializada" determinista: byte i = i & 0xff
     * (fakeSaveGemData guarda buf[0..3] SIN escribir: el int cae en
     * buf[4..7] porque writePoint=4 — quirk fake del binario). */
    for (i = 0; i < size; i++)
        p[i] = (unsigned char)(i & 0xFF);
    snprintf(t, sizeof t, "A %d", size);
    log_add(t);
    return p;
}

static void hk_free(void *p)
{
    free(p);
    log_add("Z");
}

static int hk_rand(int n)
{
    char t[32];
    int r;

    g_seed = g_seed * 1103515245u + 12345u;
    r = (int)(((g_seed >> 16) & 0x7fffu) % (uint32_t)n);
    snprintf(t, sizeof t, "G %d", r);
    log_add(t);
    return r;
}

static int hk_save_ns(const char *name, const uint8_t *buf, int size)
{
    char t[256];
    int i, n = size < 32 ? size : 32;
    int off;

    off = snprintf(t, sizeof t, "W %s %d ", name, size);
    for (i = 0; i < n; i++) {
        snprintf(t + off, (size_t)(sizeof t - off), "%02x", buf[i]);
        off += 2;
    }
    log_add(t);
    return 1;
}

int main(void)
{
    char line[256];

    memset(&C, 0, sizeof C);
    C.mem_alloc = hk_alloc;
    C.mem_free = hk_free;
    C.get_random = hk_rand;
    C.file_save_ns = hk_save_ns;

    while (fgets(line, sizeof line, stdin)) {
        char cmd[32];
        long a = 0;

        if (sscanf(line, "%31s %ld", cmd, &a) < 1)
            continue;
        if (strcmp(cmd, "rand") == 0) {
            g_seed = (uint32_t)a;
        } else if (strcmp(cmd, "gem") == 0) {
            my_gem = (int32_t)a;
        } else if (strcmp(cmd, "add") == 0) {
            char t[64];

            int r = save_add_gem(&my_gem, (int)a);
            snprintf(t, sizeof t, "R %d", r);
            log_add(t);
            snprintf(t, sizeof t, "V %d", (int)my_gem);
            log_add(t);
        } else if (strcmp(cmd, "fake") == 0) {
            save_fake_save_gem_data(&C, &my_gem);
        } else if (strcmp(cmd, "s2f") == 0) {
            char t[64];

            int r = save_save_gem_data_2_file(&C, &my_gem);
            snprintf(t, sizeof t, "R %d", r);
            log_add(t);
        } else if (strcmp(cmd, "temp") == 0) {
            char t[64];

            int r = save_save_temp_gem_file(&C, &my_gem);
            snprintf(t, sizeof t, "R %d", r);
            log_add(t);
        } else if (strcmp(cmd, "sg") == 0) {
            char t[64];

            int r = save_save_gem_data(&C, &my_gem);
            snprintf(t, sizeof t, "R %d", r);
            log_add(t);
        }
    }
    return 0;
}
