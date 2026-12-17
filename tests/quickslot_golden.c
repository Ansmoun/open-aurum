/* Golden de checkQuickSlotItem @0x299a4 (u282). El test python compara
 * contra un espejo desde el asm del ELF original (contract_hud §17.0,
 * QUIRK corregido u282: skill match devuelve 1, no el id).
 *
 * Uso:
 *   quickslot_golden_bin <id> <recs>  -> recs = lista i:t:v con t=tipo(+0)
 *                          v=item(+2); imprime "ret|tab_dump"
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"

extern unsigned char inven_copy_tab[0x50];

static void parse_recs(char *spec)
{
    memset(inven_copy_tab, 0, sizeof inven_copy_tab);
    while (spec && *spec) {
        char *comma = strchr(spec, ',');
        int i, t, v;

        if (comma)
            *comma = 0;
        if (sscanf(spec, "%d:%d:%d", &i, &t, &v) == 3 && i >= 0 && i < 8) {
            unsigned char *rec = inven_copy_tab + i * 0xa;

            rec[0] = (unsigned char)t;
            rec[1] = 0;
            rec[2] = (unsigned char)(v & 0xff);
            rec[3] = (unsigned char)((v >> 8) & 0xff);
        }
        spec = comma ? comma + 1 : 0;
    }
}

static void dump_tab(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        const unsigned char *rec = inven_copy_tab + i * 0xa;
        int v = (short)(rec[2] | (rec[3] << 8));

        printf("%d:%d", rec[0], v);
        printf(i < 7 ? "," : "|");
    }
}

int main(int argc, char **argv)
{
    int id;

    if (argc != 3)
        return 2;
    id = (int)strtol(argv[1], 0, 0);
    parse_recs(argv[2]);
    printf("%d|", inven_check_quickslot_item(id, inven_copy_tab));
    dump_tab();
    printf("%d\n", inven_check_regist_quickslot_skill(id, inven_copy_tab));
    return 0;
}
