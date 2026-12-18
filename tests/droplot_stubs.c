/* stubs de link para droplot_golden.c (drop.c completo): las funciones
 * que drop_loot_at no ejercita tienen golden propio (dropget_test.py,
 * inven_* e item_*). */
#include "inventory.h"
#include "item.h"

int inven_put_item(int id, int count, int param_2)
{
    (void)id;
    (void)count;
    (void)param_2;
    return 0;
}

int item_get_weapon_type(int id)
{
    (void)id;
    return -1;
}

int item_check_equip(unsigned char type)
{
    (void)type;
    return 0;
}

int rng_get(int n)
{
    (void)n;
    return 0;
}
