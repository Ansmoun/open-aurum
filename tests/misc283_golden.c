/* Golden de getNumberWidthCount @0x6bc90 y getWeaponStylePointIdx
 * @0x5b84c (u283). El test python compara contra espejos desde el asm
 * del ELF original (contract_events §29, contract_inventario §13.3).
 *
 * Uso:
 *   misc283_golden_bin num <n>
 *   misc283_golden_bin wp <weapon_byte> <hex tabla>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"
#include "item.h"
#include "uitext.h"

int main(int argc, char **argv)
{
    if (argc < 3)
        return 2;
    if (!strcmp(argv[1], "num")) {
        printf("%d\n", uitext_number_width_count(
                   (int)strtol(argv[2], 0, 0)));
        return 0;
    }
    if (!strcmp(argv[1], "wp")) {
        unsigned char table[0x100];
        unsigned char weapon;
        const char *hex = argv[3];
        int i, n = 0;

        weapon = (unsigned char)strtol(argv[2], 0, 0);
        while (hex[2 * n] && hex[2 * n + 1] && n < 0x100) {
            char b[3];

            b[0] = hex[2 * n];
            b[1] = hex[2 * n + 1];
            b[2] = 0;
            table[n] = (unsigned char)strtol(b, 0, 16);
            n++;
        }
        for (i = n; i < 0x100; i++)
            table[i] = 0;
        printf("%d\n", item_weapon_style_point_idx(&weapon, table));
        return 0;
    }
    return 2;
}
