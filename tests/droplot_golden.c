/* droplot_golden.c — conductor dorado de handleLootDropItem @0x4e9b0
 * (u555, drop.c). Lee comandos por stdin e imprime traza
 * determinista; el espejo independiente es tests/droplot_test.py.
 * getDropItem 0x4e7f8 tiene su propio golden (dropget_test.py);
 * aqui el hook get_item es un stub con retorno inyectado.
 *
 * Comandos:
 *   px <i> <v> / py <i> <v>   drop_array[i].px/py = v
 *   id <i> <v>                drop_array[i].id = v (s16)
 *   ret <v>                   retorno del hook get_item (stub)
 *   comb <v>                  currentComboType = v (u8)
 *   loot <x> <y>              drop_loot_at -> "R <ret>"
 *   reset                     limpia el array (id=-1) y contadores
 *
 * Tokens de traza (en orden de llamada):
 *   WR <x1> <y1> <x2> <y2> <r>   withinRange (stub: (x1-x2)^2+(y1-y2)^2)
 *   GI <i> <ret>                 get_item (stub)
 *   PLAY 30 0                    play (solo con combo > 0x7f)
 *   R <ret>                      retorno de drop_loot_at
 */
#include <stdio.h>
#include <string.h>

#include "drop.h"

static DropLootEnv E;
static int g_ret;
static unsigned char g_combo;

static int hk_within(int x1, int y1, int x2, int y2)
{
    int dx = x1 - x2, dy = y1 - y2;
    int r = dx * dx + dy * dy;

    printf("WR %d %d %d %d %d\n", x1, y1, x2, y2, r);
    return r;
}

static int hk_get(DropRecord *rec, int a2, DropGetEnv *genv)
{
    (void)a2;
    (void)genv;
    printf("GI %d %d\n", (int)(rec - drop_array), g_ret);
    return g_ret;
}

static void hk_play(int id, int flag)
{
    printf("PLAY %d %d\n", id, flag);
}

static void reset_all(void)
{
    int i;

    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        drop_array[i].id = -1;
        drop_array[i].px = 0;
        drop_array[i].py = 0;
    }
    memset(&E, 0, sizeof E);
    E.within_range = hk_within;
    E.get_item = hk_get;
    E.play = hk_play;
    E.combo_type = &g_combo;
    g_ret = 0;
    g_combo = 0;
}

int main(void)
{
    char line[256];
    int i, v, x, y, r;

    reset_all();
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n')
            continue;
        if (sscanf(line, "px %i %i", &i, &v) == 2) {
            drop_array[i].px = (unsigned int)v;
        } else if (sscanf(line, "py %i %i", &i, &v) == 2) {
            drop_array[i].py = (unsigned int)v;
        } else if (sscanf(line, "id %i %i", &i, &v) == 2) {
            drop_array[i].id = (short)v;
        } else if (sscanf(line, "ret %i", &v) == 1) {
            g_ret = v;
        } else if (sscanf(line, "comb %i", &v) == 1) {
            g_combo = (unsigned char)v;
        } else if (strncmp(line, "reset", 5) == 0) {
            reset_all();
        } else if (sscanf(line, "loot %i %i", &x, &y) == 2) {
            r = drop_loot_at(x, y, &E);
            printf("R %d\n", r);
        }
    }
    return 0;
}
