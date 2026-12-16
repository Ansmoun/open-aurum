/* Golden de item.c (setItem @0x64230 + getWeaponItemType @0x63894).
 * Driver: el test python le pasa ids y compara el buffer crudo de 87 bytes
 * contra un espejo independiente calculado desde el ELF original.
 *
 * Uso:
 *   item_set_golden_bin set <id>   -> hex de 87 bytes tras item_set(buf,id,0x5A)
 *   item_set_golden_bin wt <id>    -> item_get_weapon_type(id)
 *
 * time() se interpone a constante (1000000): la rama weapon de set llama
 * setItemLevel (u279), que consume getRandom (srand48(time+estado)).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "item.h"

time_t time(time_t *t)
{
    (void)t;
    return 1000000;
}

int main(int argc, char **argv)
{
    unsigned char buf[87];

    if (argc != 3) {
        fprintf(stderr, "uso: %s set|wt <id>\n", argv[0]);
        return 2;
    }
    int id = atoi(argv[2]);
    if (!strcmp(argv[1], "wt")) {
        printf("%d\n", item_get_weapon_type(id));
        return 0;
    }
    if (strcmp(argv[1], "set")) {
        fprintf(stderr, "modo desconocido: %s\n", argv[1]);
        return 2;
    }
    memset(buf, 0xAA, sizeof buf);
    item_set(buf, id, 0x5A);
    for (int i = 0; i < (int)sizeof buf; i++)
        printf("%02x", buf[i]);
    printf("\n");
    return 0;
}
