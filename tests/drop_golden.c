/* Golden de drop.c. Driver stdin-driven: el test python siembra estado y
 * compara contra un espejo independiente calculado desde el ELF.
 *
 * Comandos:
 *   map <w> <h>          mapa falso (w/h s8 en +0x5155/+0x5156, flags a 0)
 *   block <tx> <ty>      marca tile bloqueado (+tx*0x33+ty+0xd)
 *   unblock <tx> <ty>
 *   reset                dropArray y flag a .bss (cero)
 *   free <slot>          rec.id = -1
 *   seed <slot> <id>     rec.id = id
 *   rawxy <slot> <x> <y> rec+4/rec+8 = (u32)x / (u32)y crudos
 *   set <id> <px> <py> <count>   drop_set_item
 *   valid <slot>         drop_valid_check -> "R <ret>"
 *   dump                 "ST ..." estado canonico de flag + 15 records
 */
#include <stdio.h>
#include <string.h>

#include "drop.h"

static unsigned char mapbuf[0x6000];

static int hook_eq(void *map, int id, int a2, int a3, int a4, int a5,
                   int a6, int a7)
{
    (void)map;
    printf("EQ %d %d %d %d %d %d %d\n", id, a2, a3, a4, a5, a6, a7);
    return 0;
}

static int hook_pt(int px, int py, int a2, int a3, int a4)
{
    (void)a2;
    (void)a4;
    printf("PT %d %d %d\n", px, py, a3);
    return a3;
}

static void dump(void)
{
    int i;
    printf("ST %u", (unsigned)drop_flag_any);
    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        const DropRecord *r = &drop_array[i];
        printf(" %d,%u,%u,%u,%u,%u,%u,%d,%u,%s",
               r->id, r->px, r->py, r->count, r->f10, r->f14, r->f18,
               r->particle, r->f20, r->name);
    }
    printf("\n");
}

int main(void)
{
    char cmd[32];
    drop_hook_set_for_equip = hook_eq;
    drop_hook_create_particle = hook_pt;
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "map")) {
            int w, h;
            if (scanf("%d %d", &w, &h) != 2)
                return 1;
            memset(mapbuf, 0, sizeof(mapbuf));
            mapbuf[0x5155] = (unsigned char)w;
            mapbuf[0x5156] = (unsigned char)h;
        } else if (!strcmp(cmd, "block") || !strcmp(cmd, "unblock")) {
            int tx, ty;
            if (scanf("%d %d", &tx, &ty) != 2)
                return 1;
            mapbuf[tx * 0x33 + ty + 0xd] = cmd[0] == 'b' ? 1 : 0;
        } else if (!strcmp(cmd, "reset")) {
            memset(drop_array, 0, sizeof(drop_array));
            drop_flag_any = 0;
        } else if (!strcmp(cmd, "free")) {
            int s;
            if (scanf("%d", &s) != 1)
                return 1;
            drop_array[s].id = -1;
        } else if (!strcmp(cmd, "seed")) {
            int s, id;
            if (scanf("%d %d", &s, &id) != 2)
                return 1;
            drop_array[s].id = (short)id;
        } else if (!strcmp(cmd, "rawxy")) {
            int s, x, y;
            if (scanf("%d %d %d", &s, &x, &y) != 3)
                return 1;
            drop_array[s].px = (unsigned int)x;
            drop_array[s].py = (unsigned int)y;
        } else if (!strcmp(cmd, "set")) {
            int id, px, py, count;
            if (scanf("%d %d %d %d", &id, &px, &py, &count) != 4)
                return 1;
            drop_set_item(mapbuf, id, px, py, count);
        } else if (!strcmp(cmd, "valid")) {
            int s;
            if (scanf("%d", &s) != 1)
                return 1;
            printf("R %d\n", drop_valid_check(mapbuf, s));
        } else if (!strcmp(cmd, "clear")) {
            drop_clear_all();          /* clearDropItem @0x4e038 */
        } else if (!strcmp(cmd, "dump")) {
            dump();
        } else {
            return 2;
        }
    }
    return 0;
}
