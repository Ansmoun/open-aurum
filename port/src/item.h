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

/* ItemRef real construido por setItem @0x74230 (Ghidra; ELF 0x64230):
 * 87 = 0x57 bytes. getWeaponItemType @0x73894 (ELF 0x63894) decide rama.
 * Rama weapon (tipo 0..0x10) llama setItemLevel @0x73bb0 con
 * (s16)ITEM_OPTION_DATA[id*0x1a + 6] (GOT ELF 0x795f0 -> 0xe7bc2;
 * stride 0x1a confirmado: 0x5828 = 868*0x1a) — PORTADA en item_set_level
 * (u279, item.c). Rama no-weapon (getItemItemType == -1) es determinista y
 * ya esta portada en item_set(). */
#pragma pack(push, 1)
typedef struct {
    short id;               /* +0x00 */
    short f_02;             /* +0x02 = 1 */
    unsigned char f_04;     /* +0x04 = 0 (rareza; RNG solo en rama weapon) */
    unsigned char f_05;     /* +0x05 SIN tocar por setItem (rama no-weapon) */
    short f_06;             /* +0x06 = -1 */
    short f_08;             /* +0x08 = -1 */
    short f_0a;             /* +0x0a = -1 */
    unsigned char f_0c;     /* +0x0c = 0 */
    unsigned char f_0d;     /* +0x0d SIN tocar */
    short f_0e;             /* +0x0e = 0 */
    short f_10;             /* +0x10 = 0 (getItemSellPrice: multiplicando) */
    unsigned char f_12;     /* +0x12 = ITEM_DATA[id*9+1] (sell price: plus) */
    unsigned char f_13;     /* +0x13 SIN tocar */
    short f_14;             /* +0x14 = -1 */
    short f_16;             /* +0x16 = -1 */
    unsigned char f_18[6];  /* +0x18..0x1d = 0xff */
    short f_1e[6];          /* +0x1e..0x28 = 0 */
    char name[45];          /* +0x2a: strcpy de ITEM_NAME[id*0x2d] (clave
                             * KEY_STR_n cruda; el render resuelve via
                             * getLocalizedString @0x2cc74) */
} ItemRefFull;              /* 0x57 = 87 bytes */
#pragma pack(pop)

int item_check_equip(unsigned char type);
int item_sell_price(const ItemRef *it);

/* getWeaponItemType @0x73894 (ELF 0x63894, Thumb): id<0 o
 * ITEM_DATA[id*9] > 0x10 -> -1; si no WEAPON_TYPE_TAB[tipo] con la tabla
 * de 17 bytes @ELF 0x779f3 (pool 0x14138 @0x638aa + PC 0x638b0 + 0xb):
 * tipos 0..8 -> 0, tipos 9..16 -> 1. */
int item_get_weapon_type(int id);

/* getItemWeaponStyle @0x738c0 (ELF 0x638c0, Thumb): (s8)id; si
 * (u8)(s8)id > 9 -> -1; si no WEAPON_STYLE_TAB[id] con la tabla de 10
 * bytes @ELF 0x77a04: estilos 0..3 -> 0, 4..6 -> 1, 7..8 -> 2, 9 -> 3. */
int item_get_weapon_style(int id);

/* setItem @0x74230 (ELF 0x64230, Thumb): constructor del ItemRef real.
 * out87 = buffer de 87 bytes (el asm no lo inicializa). param_3 se escribe
 * en +0x12 y luego se SOBREESCRIBE con ITEM_DATA[id*9+1] (0x64288 ->
 * 0x642a8); se transcribe en el orden exacto del asm. Rama weapon
 * (getWeaponItemType != -1): setItemLevel @0x73bb0 portada en
 * item_set_level (u279); el buffer queda relleno (level, refs, opciones,
 * slots). Precondicion del asm: 0 <= id < 868
 * (los llamadores nunca pasan ids fuera de la tabla). */
void item_set(unsigned char *out87, int id, int param_3);

/* setItemLevel @0x73bb0 (ELF 0x63bb0..0x64226, Thumb, verificado con
 * capstone, u279): rellena el ItemRefFull dst (87 B) para items weapon/
 * armor (getWeaponItemType != -1). Ver item.c para el trazado completo y
 * las 3 correcciones binarias al contrato §6 (limite 0x363; overwrite de
 * +0x12 con subtype > 2 sin checkEquipItem; bound del loop de opciones =
 * nº de dados del bono salvaje, no (s8)dst[+0x12]). param_3 -> +0x12
 * inicial; level = (s16)ITEM_OPTION_DATA[id*0x1a + 6] (lo pasa setItem).
 * Llama a getRandom (rng_get): determinista solo con time fijado. */
void item_set_level(unsigned char *dst, int id, int arg3, int level);

/* checkBlockSocketItem @0x742d0 (ELF 0x642d0, Thumb): rec == NULL ->
 * 0; id = (s16)rec[0]; checkEquipItem(ITEM_DATA[id*9]) == 0 -> 0;
 * return (u8)((s8)rec[4] < (s16)ITEM_OPTION_DATA[id*0x1a + 0x18])
 * (GOT 0x795f0 -> 0xe7bc2, stride 0x1a, s16 en +0x18). */
int item_check_block_socket(const unsigned char *rec);

/* checkEmptySocketItem @0x74320 (ELF 0x64320, Thumb): rec == NULL o
 * id < 0 o checkEquipItem(ITEM_DATA[id*9]) == 0 -> 0; si alguno de
 * los primeros (s8)rec[4] slots (s16)rec[6 + 2k] es < 0 -> 1; si no
 * 0 (loop b cond @0x6435a, adds r4,#2 + ldrsh [r4,#4] @0x6434e-52). */
int item_check_empty_socket(unsigned char *rec);

/* ---- u283: getWeaponStylePointIdx ------------------------------------- */

/* getWeaponStylePointIdx @0x5b84c (contract_inventario §13.3; asm
 * re-verificado con capstone en u283; r0 se ignora en el binario).
 * w = (u8)*weapon_ptr (runtime, *(0x7a9a4) init -1); (s8)w < 0 -> -1;
 * si no (s8)(u8)(style_table[(s8)w] + 5*w) (tabla 0x11c5a2, adyacente a
 * heroID 0x11c5a1; stride 5). Globals inyectados como params. */
int item_weapon_style_point_idx(const unsigned char *weapon_ptr,
                                const unsigned char *style_table);

#endif
