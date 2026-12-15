/* Golden del clúster equip-group + equiplimitvalue (u281):
 * checkEquipGroupTypeItem @0x5d0c0, checkRighthand @0x5d114,
 * checkLefthand @0x5d144, getEquipGroupItemId @0x64cec,
 * equiplimitvalue @0x66afc. time() interpuerta a 1000000 (getRandom).
 *
 * Uso:
 *   equipgrp_golden_bin grp <rh> <lh> <type>  -> 3 líneas c/r/l
 *   equipgrp_golden_bin gid <group> <sub>     -> índice elegido
 *   equipgrp_golden_bin lim <id> <kind>       -> equiplimitvalue
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "inventory.h"

time_t time(time_t *t)
{
    (void)t;
    return 1000000;
}

int main(int argc, char **argv)
{
    static unsigned char equip_inven[8 * 0x6a];

    if (argc != 5 && argc != 4) {
        fprintf(stderr, "uso: %s grp <rh> <lh> <type> | gid <g> <s> | "
                        "lim <id> <kind>\n", argv[0]);
        return 2;
    }
    if (!strcmp(argv[1], "grp")) {
        int rh = atoi(argv[2]), lh = atoi(argv[3]), type = atoi(argv[4]);

        equip_inven[0x13e] = (unsigned char)(rh & 0xff);
        equip_inven[0x13f] = (unsigned char)((rh >> 8) & 0xff);
        equip_inven[0x1a8] = (unsigned char)(lh & 0xff);
        equip_inven[0x1a9] = (unsigned char)((lh >> 8) & 0xff);
        printf("%d\n", inven_check_equip_group_type_item(equip_inven, type));
        printf("%d\n",
               inven_check_righthand_equip_group_type_item(equip_inven, type));
        printf("%d\n",
               inven_check_lefthand_equip_group_type_item(equip_inven, type));
        return 0;
    }
    if (!strcmp(argv[1], "gid") && argc == 4) {
        printf("%d\n", inven_get_equip_group_item_id(atoi(argv[2]),
                                                     atoi(argv[3])));
        return 0;
    }
    if (!strcmp(argv[1], "lim") && argc == 4) {
        printf("%d\n", inven_equip_limit_value(atoi(argv[2]),
                                               atoi(argv[3])));
        return 0;
    }
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
