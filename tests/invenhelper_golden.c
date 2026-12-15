/* Golden del clúster cooltime/pos/set (u280): checkInvenItemUse @0x4f224,
 * setInvenSameGroupTypeCooltime @0x4f294, getEquipItemPosFromInvenItem
 * @0x639c4, getSetItemTypeId @0x639f0, contador @0x4f204/0x4f214.
 * El test python compara contra un espejo desde el ELF original.
 *
 * Uso:
 *   invenhelper_golden_bin pos <id>            -> inven_get_equip_item_pos
 *   invenhelper_golden_bin setid <id>          -> inven_get_set_item_type_id
 *   invenhelper_golden_bin use <idx> <recs>    -> recs = lista i:t:v:c con
 *                            t=tipo(+0) v=item(+2) c=cool(+6); imprime
 *                            "ret|recs|cnt"
 *   invenhelper_golden_bin cool <idx> <recs>   -> igual tras setSameGroup
 *   invenhelper_golden_bin cnt <v>             -> set+get contador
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
        int i, t, v, c;

        if (comma)
            *comma = 0;
        if (sscanf(spec, "%d:%d:%d:%d", &i, &t, &v, &c) == 4 && i >= 0 &&
            i < 8) {
            unsigned char *rec = inven_copy_tab + i * 0xa;

            rec[0] = (unsigned char)t;
            rec[1] = 0;
            rec[2] = (unsigned char)(v & 0xff);
            rec[3] = (unsigned char)((v >> 8) & 0xff);
            rec[6] = (unsigned char)(c & 0xff);
            rec[7] = (unsigned char)((c >> 8) & 0xff);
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
        int c = (short)(rec[6] | (rec[7] << 8));

        printf("%d:%d:%d:%d", rec[0], v, c,
               (short)(rec[8] | (rec[9] << 8)));
        printf(i < 7 ? "," : "\n");
    }
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "uso: %s pos|setid|use|cool|cnt ...\n", argv[0]);
        return 2;
    }
    if (!strcmp(argv[1], "pos")) {
        unsigned char rec[2];

        rec[0] = (unsigned char)(atoi(argv[2]) & 0xff);
        rec[1] = (unsigned char)((atoi(argv[2]) >> 8) & 0xff);
        printf("%d\n", inven_get_equip_item_pos(rec));
        return 0;
    }
    if (!strcmp(argv[1], "setid")) {
        printf("%d\n", inven_get_set_item_type_id(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "cnt")) {
        inven_set_cooltime_counter(atoi(argv[2]));
        printf("%d\n", inven_get_cooltime_counter());
        return 0;
    }
    if ((!strcmp(argv[1], "use") || !strcmp(argv[1], "cool")) && argc == 4) {
        int idx = atoi(argv[2]);
        int ret;

        parse_recs(argv[3]);
        inven_set_cooltime_counter(0);
        if (argv[1][0] == 'u') {
            ret = inven_check_item_use(idx);
        } else {
            inven_set_same_group_type_cooltime(idx);
            ret = 0;
        }
        printf("%d|", ret);
        printf("%d|", inven_get_cooltime_counter());
        dump_tab();
        return 0;
    }
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
