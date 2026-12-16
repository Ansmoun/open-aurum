/* Golden de getAutoLootState 0x4ee08 + handleRemoveDropItem 0x4ee18
 * (u290). Compila tests/droptick_golden.c + drop.c + item.c +
 * unitstatus.c + rng.c (drop.c arrastra ITEM_DATA). Uso:
 * droptick_golden <seed> <frames>. Dump:
 * flag|auto_loot|get_calls,get_a2s...|free_calls,free_idxs...|parts|regs.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "drop.h"

static int get_calls;
static int get_a2[64];
static int get_idx[64];
static int free_calls;
static int free_idx[64];
static int part_calls;
static int part_px[64];
static int part_py[64];

static int hk_get(DropRecord *rec, int a2)
{
    if (get_calls < 64) {
        get_a2[get_calls] = a2;
        get_idx[get_calls] = rec->id;
    }
    get_calls++;
    return (get_calls % 3) ? 1 : 0;
}

static void hk_free(int idx)
{
    if (free_calls < 64)
        free_idx[free_calls] = idx;
    free_calls++;
}

static int hk_part(int px, int py, int a2, int a3, int a4)
{
    (void)a2; (void)a3; (void)a4;
    if (part_calls < 64) {
        part_px[part_calls] = px;
        part_py[part_calls] = py;
    }
    part_calls++;
    return 0;
}

static unsigned int rnd(unsigned int *s)
{
    *s = *s * 1103515245u + 12345u;
    return (*s >> 16) & 0x7fff;
}

static void dump(void)
{
    int i;

    printf("%u|%u|%d|", drop_flag_any, drop_auto_loot, get_calls);
    for (i = 0; i < get_calls && i < 64; i++)
        printf(i ? ",%d/%d" : "%d/%d", get_idx[i], get_a2[i]);
    printf("|%d|", free_calls);
    for (i = 0; i < free_calls && i < 64; i++)
        printf(i ? ",%d" : "%d", free_idx[i]);
    printf("|%d|", part_calls);
    for (i = 0; i < part_calls && i < 64; i++)
        printf(i ? ",%d/%d" : "%d/%d", part_px[i], part_py[i]);
    printf("|");
    for (i = 0; i < DROP_ARRAY_SLOTS; i++)
        printf(i ? ",%d/%u/%d" : "%d/%u/%d", drop_array[i].id,
               drop_array[i].f18, drop_array[i].particle);
    printf("\n");
}

int main(int argc, char **argv)
{
    unsigned int s;
    int frames, f, i;

    if (argc != 3)
        return 2;
    s = (unsigned int)strtol(argv[1], 0, 0);
    frames = (int)strtol(argv[2], 0, 0);
    if (frames < 1 || frames > 64)
        return 2;

    drop_hook_get_item = hk_get;
    drop_hook_free_particle = hk_free;
    drop_hook_create_particle = hk_part;
    drop_auto_loot = (unsigned char)(rnd(&s) % 2);
    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        int kind = (int)(rnd(&s) % 3);
        int id = (kind == 0) ? -1 : (int)(rnd(&s) % 4) - 1;

        memset(&drop_array[i], 0, sizeof drop_array[i]);
        drop_array[i].id = (short)id;
        drop_array[i].f18 = rnd(&s) % 0x100;
        drop_array[i].particle = (int)(rnd(&s) % 6) - 2;
        drop_array[i].px = rnd(&s) % 1000;
        drop_array[i].py = rnd(&s) % 1000;
    }
    drop_flag_any = (unsigned char)(rnd(&s) % 2);

    for (f = 0; f < frames; f++)
        drop_handle_remove();
    dump();
    return 0;
}
