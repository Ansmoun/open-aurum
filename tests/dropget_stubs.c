#include "inventory.h"
#include "item.h"

extern int stub_put(int id, int count, int param_2);
extern int stub_wt(int id);
extern int stub_check_equip(unsigned char t);

int inven_put_item(int id, int count, int param_2)
{
    return stub_put(id, count, param_2);
}

int item_get_weapon_type(int id)
{
    return stub_wt(id);
}

int item_check_equip(unsigned char type)
{
    return stub_check_equip(type);
}
