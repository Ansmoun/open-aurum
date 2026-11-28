#include "item.h"
#include "gamedata.h"

/* checkEquipItem @0x63b3c:
 *   lsls r3,r0,#24; lsrs r3,r3,#24   ; r3 = (u8)type
 *   movs r2,#0x10; movs r0,#0
 *   cmp r2,r3; adcs r0,r0            ; r0 = carry = (0x10 >= type)
 * Equivalente: type < 0x11. */
int item_check_equip(unsigned char type)
{
    return type <= 0x10;
}

/* getItemSellPrice @0x63b4c:
 *   type = (u8)ITEM_DATA[id*9 + 0]        (slot GOT 0x792e0)
 *   if (checkEquipItem(type)) {
 *       plus = (u8)item[0x12]
 *       if (plus > 4) return 0
 *       mult = {10, 20, 50, 50, 50}[plus]  (jumptable case_uqi @0x6e990)
 *       return (int)(short)item[0x10] * mult
 *   }
 *   price = *(u32*)&ITEM_PRICE_DATA[id*4]  (slot GOT 0x79640)
 *   return (int)(price / 10u)              (__aeabi_uidiv @0x6e9b8) */
int item_sell_price(const ItemRef *it)
{
    int id = it->id;
    unsigned char type = (unsigned char)ITEM_DATA[id * 9];
    if (item_check_equip(type)) {
        unsigned char plus = (unsigned char)it->plus;
        if (plus > 4)
            return 0;
        int mult = (plus == 0) ? 10 : (plus == 1) ? 20 : 50;
        return (int)it->count * mult;
    }
    const unsigned char *p = &ITEM_PRICE_DATA[id * 4];
    unsigned int price = (unsigned)p[0] | ((unsigned)p[1] << 8) |
                         ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
    return (int)(price / 10u);
}
