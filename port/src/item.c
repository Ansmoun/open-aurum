#include "item.h"
#include "gamedata.h"

#include <string.h>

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

/* getWeaponItemType @0x63894 (ELF, Thumb, verificado con capstone):
 *   r2 = 0xff
 *   if (id >= 0) {
 *       r1 = ITEM_DATA[id*9]            (pool 0x15a3c @0x6389a + PC 0x638a4
 *                                        -> GOT ELF 0x792e0 -> 0xeeaf0)
 *       if (r1 <= 0x10) {
 *           r3 = pool 0x14138 @0x638aa + PC 0x638b0 + 0xb = 0x779f3
 *           r2 = WEAPON_TYPE_TAB[r1]    (0x638b0: ldrb r2,[r3,r1])
 *       }
 *   }
 *   return (s8)r2                       (lsls/asrs 0x18)
 * Tabla @0x779f3 (17 B): {0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1}. */
static const signed char WEAPON_TYPE_TAB[17] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
};

int item_get_weapon_type(int id)
{
    signed char ret = -1;
    if (id >= 0) {
        unsigned char type = ITEM_DATA[id * 9];
        if (type <= 0x10)
            ret = WEAPON_TYPE_TAB[type];
    }
    return ret;
}

/* getItemWeaponStyle @0x638c0 (ELF, Thumb, verificado con capstone):
 *   r0 = (s8)id; r3 = -1
 *   if ((u8)r0 <= 9) r3 = WEAPON_STYLE_TAB[r0]
 *   return (s8)r3
 * Tabla @0x77a04 (10 B, verificada con elfread; pool 0x14118 @0x638ca
 * + PC 0x638d0 + 0x1c, junto a INVEN_CAT_TAB @0x779e8). */
static const unsigned char WEAPON_STYLE_TAB[10] = {
    0, 0, 0, 0, 1, 1, 1, 2, 2, 3,
};

int item_get_weapon_style(int id)
{
    unsigned char b = (unsigned char)(signed char)id;
    if (b > 9)
        return -1;
    return (signed char)WEAPON_STYLE_TAB[b];
}

/* setItem @0x64230 (ELF, Thumb, verificado con capstone):
 *   push {r0,r1,r2,r4-r7,lr}; r4 = out; r7 = id; [sp,#4] = param_3
 *   r6 = getWeaponItemType(id)                            (bl 0x63894)
 *   if (r6 != -1)                                         (0x64240/42)
 *       setItemLevel(out, id, param_3,
 *                    (s16)ITEM_OPTION_DATA[id*0x1a + 6])  (0x64244..5a;
 *                    GOT ELF 0x795f0 -> 0xe7bc2, stride 0x1a = 868*0x1a)
 *       return                                            (0x6425e)
 *   rama no-weapon, en el orden exacto del asm:
 *     0x64262 *(short*)(out+0x02) = 1
 *     0x64268 *(short*)(out+0x00) = (short)id
 *     0x6427a strcpy(out+0x2a, ITEM_NAME + id*0x2d)  (blx 0x1ad28)
 *     0x64276 *(short*)(out+0x10) = 0
 *     0x64288 *(out+0x12) = (u8)param_3   (ldr r0,[sp,#4])
 *     0x64284 *(out+0x04) = 0
 *     0x64296/98/9a *(short*)(out+0x06/08/0a) = r6 = -1
 *     0x6429c *(out+0x0c) = 0
 *     0x6429e *(short*)(out+0x0e) = 0
 *     0x642a2 r2 = ITEM_DATA[id*9 + 1]   (pool 0x1504e @0x64286 + PC 0x64292
 *                                         -> GOT ELF 0x792e0 -> 0xeeaf0)
 *     0x642a4/6 *(short*)(out+0x14/0x16) = -1
 *     0x642a8 *(out+0x12) = r2           (sobrescribe el param_3)
 *     0x642aa..b4 *(out+0x18..0x1d) = r6 = 0xff
 *     0x642b6..c0 *(short*)(out+0x1e..0x28) = 0
 *   Bytes 0x05, 0x0d y 0x13 quedan sin tocar. */
void item_set(unsigned char *out, int id, int param_3)
{
    int wt = item_get_weapon_type(id);
    if (wt != -1) {
        /* rama weapon: setItemLevel @0x73bb0 pendiente (jumptables + RNG) */
        return;
    }
    ItemRefFull *it = (ItemRefFull *)out;
    it->f_02 = 1;
    it->id = (short)id;
    strcpy(it->name, ITEM_NAME[id]);
    it->f_10 = 0;
    it->f_12 = (unsigned char)param_3;
    it->f_04 = 0;
    it->f_06 = -1;
    it->f_08 = -1;
    it->f_0a = -1;
    it->f_0c = 0;
    it->f_0e = 0;
    {
        unsigned char b1 = ITEM_DATA[id * 9 + 1];
        it->f_14 = -1;
        it->f_16 = -1;
        it->f_12 = b1;
    }
    {
        int i;
        for (i = 0; i < 6; i++)
            it->f_18[i] = 0xff;
        for (i = 0; i < 6; i++)
            it->f_1e[i] = 0;
    }
}
