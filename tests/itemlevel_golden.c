/* Golden de item_set_level (setItemLevel @0x63bb0..0x64226, u279).
 * Driver: el test python le pasa (id, arg3, level) y compara el buffer
 * crudo de 87 bytes contra un espejo independiente calculado desde el
 * ELF original. time() se interpone a constante (1000000) para que la
 * siembra srand48(time+estado) de getRandom sea determinista.
 *
 * Uso:
 *   itemlevel_golden_bin sil <id> <arg3> <level> -> hex de 87 bytes tras
 *                                                  item_set_level(buf,id,arg3,level)
 *   itemlevel_golden_bin set <id>                -> hex tras item_set(buf,id,0x5A)
 *                                                   (rama weapon -> setItemLevel
 *                                                   con level = (s16)opt[+6])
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

static void dump(const unsigned char *buf)
{
    for (int i = 0; i < 87; i++)
        printf("%02x", buf[i]);
    printf("\n");
}

int main(int argc, char **argv)
{
    unsigned char buf[87];

    if (argc < 3) {
        fprintf(stderr, "uso: %s sil <id> <arg3> <level> | set <id>\n", argv[0]);
        return 2;
    }
    memset(buf, 0xAA, sizeof buf);
    if (!strcmp(argv[1], "sil")) {
        if (argc != 5) {
            fprintf(stderr, "uso: %s sil <id> <arg3> <level>\n", argv[0]);
            return 2;
        }
        item_set_level(buf, atoi(argv[2]), atoi(argv[3]), atoi(argv[4]));
        dump(buf);
        return 0;
    }
    if (!strcmp(argv[1], "set")) {
        item_set(buf, atoi(argv[2]), 0x5A);
        dump(buf);
        return 0;
    }
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
