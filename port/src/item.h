#ifndef ITEM_H
#define ITEM_H

/* checkEquipItem @0x63b3c + getItemSellPrice @0x63b4c
 * (pdc 0x73b3c/0x73b4c). Datos: ITEM_DATA @0xeeaf0 (868 records de 9 B),
 * ITEM_PRICE_DATA @0xed414 (868 records de 4 B u32), resueltos via slots
 * GOT 0x792e0 y 0x79640.
 *
 * ItemRef refleja los offsets que usa getItemSellPrice sobre el item de
 * inventario original (param_1 = short*):
 *   +0x00 id (i16)  +0x10 count (i16)  +0x12 plus (u8) */

typedef struct {
    short id;
    unsigned char pad_02[14];
    short count;
    unsigned char plus;
} ItemRef;

int item_check_equip(unsigned char type);
int item_sell_price(const ItemRef *it);

#endif
