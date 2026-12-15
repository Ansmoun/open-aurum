/* u120_checkfile_golden.c — conductor dorado de checkSaveFile
 * @ELF 0x606d4..0x60726 y getLoadType @0x22840..0x2284a (u120).
 * Compila junto a port/src/save.c (no toca tests/save_golden.c de
 * BRAVO). Comandos por stdin; traza determinista; el espejo
 * independiente es tests/save_checkfile_test.py (formula
 * recalculada en Python desde el asm, sin llamar al C).
 *
 * Comandos:
 *   init            resetea estado (exists a 0, load_type a 0)
 *   exist <i> <0|1> existence scriptada del fichero i (save0..2)
 *   lt <v>          escribe el tipo de carga (estado previo)
 *   csf             save_check_save_file -> "R <ret>"
 *   glt             save_get_load_type -> "R <ret>"
 */
#include <stdio.h>
#include <string.h>

#include "save.h"

static SaveCtx C;
static int exist[3];
static int32_t load_type;

static const char *const NAMES[3] = { "save0", "save1", "save2" };

static int hook_exist(const char *name)
{
    int i;

    for (i = 0; i < 3; i++)
        if (!strcmp(name, NAMES[i]))
            return exist[i];
    return 0;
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
    C.file_exist = hook_exist;
    C.load_type_793cc = &load_type;

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(exist, 0, sizeof exist);
            load_type = 0;
        } else if (!strcmp(cmd, "exist")) {
            scanf("%d", &i);
            scanf("%d", &exist[i]);
        } else if (!strcmp(cmd, "lt")) {
            scanf("%d", (int *)&load_type);
        } else if (!strcmp(cmd, "csf")) {
            printf("R %d\n", save_check_save_file(&C));
        } else if (!strcmp(cmd, "glt")) {
            printf("R %d\n", save_get_load_type(&C));
        }
    }
    return 0;
}
