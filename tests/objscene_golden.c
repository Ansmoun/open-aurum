/* objscene_golden.c — conductor dorado de los objetos de escena básicos
 * @0x45d46/0x45e14/0x466a0 (u563, map.c). Espejo independiente:
 * tests/objscene_test.py.
 *
 * Comandos:
 *   n <id>            newGameObject(obj, id)          -> N <obj[0]>
 *   f                 freeImageGameObject(obj, hook)  -> DT <tex> (si destruye)
 *                                                       + S <obj[1]>
 *   e                 drawObjectEffect()              -> NOOP
 *   t <tex>           pone obj[1] = tex crudo
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "map.h"

static unsigned int obj[4];

static void hk_destroy(void *tex)
{
    printf("DT %ld\n", (long)(tex - (void *)0));
}

int main(void)
{
    char line[128];
    int a;

    while (fgets(line, sizeof line, stdin)) {
        char op;
        if (sscanf(line, " %c %i", &op, &a) < 1)
            continue;
        switch (op) {
        case 'n':
            map_new_game_object(obj, (unsigned int)a);
            printf("N %u\n", obj[0]);
            break;
        case 't':
            obj[1] = (unsigned int)a;
            break;
        case 'f':
            map_free_image_game_object(obj, hk_destroy);
            printf("S %u\n", obj[1]);
            break;
        case 'e':
            map_draw_object_effect();
            printf("NOOP\n");
            break;
        default:
            break;
        }
    }
    return 0;
}
