#ifndef DROP_H
#define DROP_H

/* Subsistema de drops en el suelo (drop array 15 x 0x54).
 *
 * Globals .bss del ELF:
 *   dropArray  @ELF 0x1101e4 (15 x 0x54; seccion NOBITS idx16, zero-init:
 *              los records nacen con id=0, el juego los vacia a -1 al
 *              cargar mapa; la inicializacion original esta pendiente).
 *   dropFlag   @ELF 0x10fedf (u8): "hay drop" — setDropItem lo pone a 1
 *              tras alocar un slot (0x4e7bc..be).
 *
 * Record de drop (0x54 B, strh/str/strb verificados con capstone en
 * setDropItem @0x4e73c..0x4e7ac):
 *   +0x00 id (s16, -1 = slot libre)   +0x04 px (u32, cOtP(cPtO(pixel)))
 *   +0x08 py (u32, idem)              +0x0c count (u32, (s16)param_5)
 *   +0x10 (u8) ITEM_DATA[id*9+1]      +0x14 u32 = 0x19
 *   +0x18 u32 = 0xf0                  +0x1c s16 createParticleObject (equip)
 *   +0x20 (u16) ITEM_OPTION_DATA[id*0x1a+6]   +0x22 name strcpy ITEM_NAME[id*0x2d]
 *
 * Helpers de coordenadas (ELF, Thumb, verificados con capstone):
 *   cPtO @0x60d10: (s16)(x / 18u)  — __aeabi_uidiv, DIVISION SIN SIGNO.
 *   cOtP @0x60d04: (s16)(x*18 + 9) — pixel -> centro de tile.
 *
 * checkEquipItem @0x63b3c ya portado en item.h (item_check_equip,
 * (u8)t < 0x11; el asm llamador hace ldrsb del tipo y checkEquipItem
 * re-trunca a u8, bits identicos).
 */

#define DROP_ARRAY_SLOTS 15
#define DROP_RECORD_STRIDE 0x54

#pragma pack(push, 1)
typedef struct {
    short id;               /* +0x00 */
    unsigned char pad_02[2];
    unsigned int px;        /* +0x04 */
    unsigned int py;        /* +0x08 */
    unsigned int count;     /* +0x0c */
    unsigned char f10;      /* +0x10 */
    unsigned char pad_11[3];
    unsigned int f14;       /* +0x14 = 0x19 */
    unsigned int f18;       /* +0x18 = 0xf0 */
    int particle;           /* +0x1c (s16 del retorno) */
    unsigned short f20;     /* +0x20 */
    char name[0x32];        /* +0x22, relleno hasta 0x54 */
} DropRecord;               /* = 0x54 */
#pragma pack(pop)

typedef char drop_record_size_ok[(sizeof(DropRecord) == DROP_RECORD_STRIDE) ? 1 : -1];

extern DropRecord drop_array[DROP_ARRAY_SLOTS];   /* 0x1101e4 */
extern unsigned char drop_flag_any;               /* 0x10fedf */

/* Hooks inyectables (NULL = no-op, desvio documentado):
 *   drop_hook_set_for_equip: setDropItemForEquip @0x4e284 (241 lineas pdc,
 *     pendiente). El asm llama con r0..r3 = (map, id, -1, -1) y stack
 *     (-1, px, py, 1) — 8 argumentos.
 *   drop_hook_create_particle: createParticleObject @0x67b50; el asm usa
 *     el retorno como (s16) en rec+0x1c. */
extern int (*drop_hook_set_for_equip)(void *map, int id, int a2, int a3,
                                      int a4, int a5, int a6, int a7);
extern int (*drop_hook_create_particle)(int px, int py, int a2, int a3, int a4);

int drop_c_pto(unsigned int v);
int drop_c_otp(int v);

/* checkDropObjOk @0x4e078 (Thumb, verificado con capstone): tile (tx,ty)
 * del mapa owner valido para soltar un drop.
 *   ty<0 || tx<0 -> 0; tx >= (s8)map[0x5155] -> 0; ty >= (s8)map[0x5156] -> 0;
 *   (s8)map[tx*0x33 + ty + 0xd] != 0 -> 0 (tile bloqueado);
 *   colision: otro drop (id != -1, idx != self) con cPtO(rec+4)==tx &&
 *   cPtO(rec+8)==ty -> 0 (recorre los 15 slots del dropArray, GOT 0x79ab4).
 * Devuelve r0 (el asm ignora la mitad alta del retorno u64 de Ghidra). */
int drop_check_obj_ok(const unsigned char *map, int self_idx, int tx, int ty);

/* dropValidCheck @0x4e0f4 (Thumb, verificado con capstone 0x4e0f4..0x4e27c):
 * rec = dropArray[slot]. tx = cPtO(rec+4), ty = cPtO(rec+8).
 * Si el tile inicial no sirve, busca anillos r=1..4 en el orden exacto
 * del asm (revisita esquinas, tal cual): fila superior y-r con x creciente,
 * columna izquierda x-r con y creciente, fila inferior y+r con x creciente,
 * columna derecha x+r con y creciente; al hallar, reescribe rec+4 y rec+8
 * con cOtP del tile encontrado. r==5 sin hallar -> return 0 (rec queda con
 * las coords originales).
 * Luego (0x4e270): id = (s16)rec[0]; id < 0 -> 1. Equip (item_check_equip):
 * sub = ITEM_DATA[id*9+1]; sub==3 -> tipo 2; sub==4 -> tipo 1; otro -> 1
 * sin particula; si no, rec+0x1c = (s16)createParticleObject(rec+4,
 * rec+8 - 0x12, 1, tipo, 1) (hook). Devuelve 1 salvo el caso r==5. */
int drop_valid_check(void *owner, int slot);

/* setDropItem @0x4e6ec (ELF, Thumb, verificado con capstone 0x4e6ec..0x4e7d8;
 * GOT base r6 = 0x79eb4 via lit@0x4e7dc):
 *   id == -1 -> return (0x4e704..06).
 *   id >= 0 && item_check_equip((s8)ITEM_DATA[id*9] como u8) ->
 *     setDropItemForEquip(*(GOT 0x79420), id, -1, -1, -1, px, py, 1)
 *     @0x4e71e..36 (hook PENDIENTE) y return.
 *   Drop array (tambien para id < 0, p.ej. -2; 0x4e7cc): primer slot con
 *     (s16)rec[0] == -1 entre 15; ninguno -> return.
 *   Inicializacion en el orden exacto del asm: rec[0]=(u16)id (0x4e750);
 *     rec+4 = cOtP(cPtO(px)) (0x4e752..60); rec+8 = cOtP(cPtO(py))
 *     (0x4e762..78); rec+0x18 = 0xf0 (0x4e76c); rec+0x14 = 0x19 (0x4e774);
 *     rec+0x0c = (u32)(s16)count (0x4e77a); rec+0x10 = (u8)
 *     ITEM_DATA[id*9+1] (0x4e784); rec+0x20 = (u16)
 *     ITEM_OPTION_DATA[id*0x1a+6] (GOT 0x795f0, 0x4e78a..94);
 *     id != -2: strcpy(rec+0x22, ITEM_NAME + id*0x2d) (GOT 0x792fc,
 *     PLT 0x1ad28, 0x4e796..ac); dropValidCheck(owner, slot) (0x4e7b4);
 *     drop_flag_any = 1 (GOT 0x79ab8 -> 0x10fedf, 0x4e7b8..be). */
void drop_set_item(void *owner, int id, int px, int py, int count);

/* clearDropItem @0x4e038: limpia los 15 records (id = -1, +0x1c = -1 si
 * >= 0) y dropItemCheckFlag = 0. Caller: updateGamePlaying @0x55792
 * (paso 1 de la maquina de zonas). */
void drop_clear_all(void);


/* getAutoLootState @0x4ee08 + handleRemoveDropItem @0x4ee18 (u290,
 * verificado capstone; contrato §16.2/§16.3 corregido en u290):
 *   drop_auto_loot = (u8)m_bAutoLoot @0x1101e1 (GOT 0x79af4).
 *   drop_handle_remove: tick de drops llamado por updateDrawWar @0x4efb6
 *   (wiring posterior; war.c lo tiene como hook remove_drop_item).
 * Correcciones §16.3 (asm @0x4ee5a..a4): el modulo es (timer TRAS el
 * decremento) % 0x14 — el contrato decia (timer+1) % 0x14; en el tick
 * de pickup el chequeo timer < 0 NO se ejecuta (ambas ramas continuan
 * con el siguiente record); createParticleObject(px, py-0x12, 1, 1, 0)
 * con retorno ignorado; getDropItem se llama como getDropItem(rec, 1).
 * Hooks: drop_hook_get_item 0x4e7f8 (sin port, §16.1) y
 * drop_hook_free_particle 0x67c10; NULL = neutro (ret 0 / no-op). */
extern unsigned char drop_auto_loot;               /* 0x1101e1 */
extern int (*drop_hook_get_item)(DropRecord *rec, int a2);
extern void (*drop_hook_free_particle)(int idx);

int drop_get_auto_loot(void);
void drop_handle_remove(void);


/* getDropItem @0x4e7f8 (u291, verificado capstone insn a insn; contrato
 * §16.1 con correcciones u291). Env con globals inyectados (slots GOT
 * verificados word-a-word en el ELF):
 *   my_money 0x110aec (GOT 0x79380), blade_money 0x11bbec (GOT 0x79578),
 *   my_gem 0x110ae8 (GOT 0x79400), cur_map_id -> 0x110efe (GOT 0x79324),
 *   map_data 0xbe2d6 (GOT 0x79508, records 0x24, +0 maptype s16),
 *   name_buf 0x10675c (GOT 0x7922c), key_str_1958 0xb879c (GOT 0x79594),
 *   sysmsg_full 0xb877c (GOT 0x79ae8, ret 3), sysmsg_error 0xb875c
 *   (GOT 0x79aec, ret 4), inven_cnt_p0 -> 0x123b49 (GOT 0x792e4),
 *   inven_page0 -> 0x123b4a (GOT 0x792e8).
 * CORRECCIONES §16.1 (u291): el gate inicial es SOLO id == -1 (el asm
 * no chequea id == 0); putItemToInven se llama como
 * putItemToInven(id, 1, (s8)rec[+0x10]) — primer arg el id del drop,
 * NO record[+0x10]; con myGEM > 0x3e7 el drop se consume igualmente
 * (salta al tail: id = -1 + free particula, return 1) sin dar gema ni
 * aviso; getWeaponItemType(id) == -1 consume el drop sin copia al
 * inventario. Retorno: 1 = consumido (tail), 0 = no (rec intacto). */
typedef struct DropGetEnv {
    int my_money;                   /* 0x110aec */
    int blade_money;                /* 0x11bbec */
    int my_gem;                     /* 0x110ae8 */
    const short *cur_map_id;        /* *(0x79324) */
    const unsigned char *map_data;  /* *(0x79508) */
    char *name_buf;                 /* *(0x7922c) */
    const char *key_str_1958;       /* *(0x79594) */
    const char *key_str_2044;       /* rodata 0x7716f (setSimpleInfo) */
    const char *sysmsg_full;        /* *(0x79ae8) */
    const char *sysmsg_error;       /* *(0x79aec) */
    unsigned char *inven_cnt_p0;    /* *(0x792e4) */
    unsigned char *inven_page0;     /* *(0x792e8) */

    const char *(*money_fmt)(void);                  /* rodata 0x75b44 */
    const char *(*loc_str)(const char *key);         /* 0x1cc74 */
    void (*display_txt)(const char *txt, int color); /* 0x48ff8 */
    void (*set_simple_info)(const char *msg);        /* 0x4bf24 */
    void (*save_gem_data)(void);                     /* 0x4cf0c */
    int (*get_item_str_color)(int c);                /* 0x29b40 */
    void (*set_item_level)(unsigned char *dst, int id, int sub,
                           int opt);                 /* 0x63bb0 */
    void (*free_particle)(int idx);                  /* 0x67c10 */
} DropGetEnv;

int drop_get_item(DropRecord *rec, int arg2, DropGetEnv *env);

/* setAutoLootState @0x4edcc (Thumb, fin 0x4edd4; contract_unidades §1,
 * u534): r0 -> byte m_bAutoLoot 0x1101e1 (anchor verificado: lit
 * 0x2ad22 @0x4edd8, base 0x4edd2 -> slot 0x79af4 -> 0x1101e1).
 * Callers: initDropItem @0x4eddc, checkAutoLootItem @0x4f08e,
 * removeCopyItem @0x62dae, putItemToInven @0x651f2, +0x1 @0x119705. */
void drop_set_auto_loot_state(int v);

/* initDropItem @0x4eddc (Thumb, fin 0x4edfe; caller initFunction
 * @0x22746, contract_unidades §1, u534): NO es un memset completo del
 * array — por record de 0x54 escribe SOLO el halfword +0x00 = -1
 * (strh @0x4edf0, sentinela "slot vacio") y el word +0x1c = -1 (str
 * @0x4edf2); 15 records (cota 0x4ec, literal @0x4ee04 = 15*0x54);
 * termina con setAutoLootState(0) (bl 0x4edcc @0x4edfa). Anchor
 * stDropItem: lit 0x2accc @0x4ee00, base 0x4ede8 -> 0x79ab4 ->
 * 0x1101e4 (verificado). */
void drop_init_drop_item(void);

#endif

