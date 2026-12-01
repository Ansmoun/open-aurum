#ifndef REWARD_H
#define REWARD_H

/* Subsistema de recompensas por muerte de unidad:
 * getRewardFromTarget @ELF 0x50d9c (Ghidra 0x60d9c, Thumb, verificado con
 * capstone /tmp/reward.txt). GOT base r5 = 0x79eb4 (lit@0x51094 = 0x2910c
 * + PC 0x50da8).
 *
 * Tablas de datos (dumpadas a gamedata.h, GOT-only sin simbolo):
 *   QUEST_TABLE @ELF 0xcb904 (73 x 8; el asm itera offsets 0..0x240 hasta
 *     0x248): entry[+0] (s16) id -> indice de questTypeTable, +2 (s16)
 *     grupo enemigo == u[+2], +4 (s16) indice de questKillTable, +6 (s16)
 *     cantidad requerida.
 *   DROP_TABLE @ELF 0xcbb4c (13 x 10 hasta offset 0x82): entry[+0] (s16)
 *     id -> questTypeTable, +2 grupo, +4 (s16) item id, +6 (s16) "poseer
 *     esta cantidad en inventario salta el drop", +8 (s16) tasa.
 *
 * Globals .bss (env, punteros inyectados por el llamador):
 *   cur_map_id     *(0x110efe) (s16)  — currentFieldMap
 *   questTypeTable  0x110dae (s16[]) — GOT 0x7949c; quest ids <= 139
 *   questKillTable  0x110c6e (s16[]) — GOT 0x79498; indices <= 36
 *   toast: 0x110af8 (u16 activo=1), 0x110afc (u16 entry idx),
 *          0x110afa (u16 count), 0x110afe (u16 0x14) — GOT 0x79804/10/14/a34
 *   expAccumulator  0x11bbf0 (int)   — GOT 0x79574
 *   bonusV          0x11c576 (s16)   — GOT 0x797c8
 *   heroSlot        0x11181c (int* = unidad heroe) — GOT 0x79318
 *
 * Flujo 1:1 (0x50d9c..0x50fdc):
 *   1. (s16)u[0xa6] != 1 -> return (0x50dc4).
 *   2. addKill() @0x5af28 (hook; no portado).
 *   3. u[0xd9] != 0 -> return (0x50dd4).
 *   4. B = (u8)MAP_DATA[cur_map*0x24] (ldrh 0x50db6, trunca a u8 0x50dde).
 *      B <= 1: bucle QUEST_TABLE (73 entradas): entry[+2]==(s16)u[+2] &&
 *      questTypeTable[entry[0]]==2 -> old = (u16)questKillTable[idx];
 *      si (s16)old >= entry[+6] sigue con la SIGUIENTE entrada; si no:
 *      incrementa u16, toast (active=1, timer=0x14, quest=idx entrada,
 *      count=nuevo), si (s16)nuevo >= requerido ->
 *      questEmoticonCheck(field_map) @0x24e74 (hook), y BREAK.
 *      B == 0: bucle DROP_TABLE (13 entradas): mismas condiciones ->
 *      searchItemFromInven(entry[+4]) @0x6295c; si found y (s16)found[+2]
 *      >= entry[+6] -> BREAK sin drop (0x50ecc bge 0x50f14); si no,
 *      decideRunByRandomRate(entry[+8]) @0x6bb80 -> setDropItem(field_map,
 *      entry[+4], (s16)u[0x92], (s16)u[0x94], 1) @0x4e6ec; BREAK.
 *   5. type = getEnemyType(u) @0x5b44c (portado en unitpool.c).
 *   6. B == 2 && (type == 4 || type == 1): putEvent(field_map, 2, 0xc, 0, 0)
 *      @0x245dc; endEvenPlayTime() @0x261c8; *(u8*)getCashDungeonPlayStruct()
 *      @0x50d90 = 0 (hooks).
 *   7. cur_map == 1 -> return (0x50f4c; la aldea no paga).
 *   8. switch (s8)B (jumptable @0x50f72, case_uqi: 0,2,3,4 -> 0x50f9e;
 *      1 -> 0x50f78; 5 -> 0x50fbe; otro -> nada):
 *      exp = *(int*)(u+0x88); V = (s16)*bonusV;
 *      casos 0/2/3/4 y 5: getExp(*hero_slot, exp + (unsigned)(exp*V)/100u)
 *        (muls + __aeabi_uidiv SIN signo, 0x50faa/0x50fce; division
 *        entera por 100 con lit 0x64);
 *      caso 1: *(int*)expAccumulator += (s16)(exp + (unsigned)(exp*V)/100u)
 *        (truncado a s16 en 0x50f94..96);
 *      caso 5: tras getExp, B==5 -> bloque boss @0x50fe2 (requiere
 *        type==1: getRandom(4) con wrap mod 6 @0x51002..16, jumptable
 *        @0x51038 de items, setSimpleInfo/setDropItemForEquip/
 *        setUnitStatus) — PENDIENTE, hook boss_reward(u).
 */

typedef struct {
    const unsigned char *map_data;              /* MAP_DATA @0xbe2d6 */
    const short *cur_map_id;                    /* *(short*)0x110efe */
    unsigned char *field_map;                   /* *(GOT 0x79420) */
    short *quest_type_table;                    /* 0x110dae */
    short *quest_kill_table;                    /* 0x110c6e */
    unsigned short *toast_active;               /* 0x110af8 */
    unsigned short *toast_quest;                /* 0x110afc */
    unsigned short *toast_count;                /* 0x110afa */
    unsigned short *toast_timer;                /* 0x110afe */
    int *exp_accumulator;                       /* 0x11bbf0 */
    const short *bonus_v;                       /* 0x11c576 */
    unsigned char **hero_slot;                  /* *(int*)0x11181c */
    void (*add_kill)(void);                     /* addKill @0x5af28 */
    void (*quest_emoticon)(unsigned char *f);   /* 0x24e74 */
    void (*put_event)(unsigned char *f, int a, int b, int c, int d);
                                                /* putEvent @0x245dc */
    void (*end_even_play_time)(void);           /* 0x261c8 */
    unsigned char *(*cash_play_struct)(void);   /* 0x50d90 */
    void (*get_exp)(unsigned char *u, int amount);   /* getExp @0x5fd74 */
    void (*boss_reward)(unsigned char *u);      /* bloque @0x50fe2 PENDIENTE */
    int (*decide_rate)(int rate);               /* 0x6bb80 */
    unsigned char *(*search_inven)(int id);     /* 0x6295c */
    void (*set_drop_item)(void *m, int id, int px, int py,
                          int count);           /* 0x4e6ec */
    int (*enemy_type)(unsigned char *u);        /* 0x5b44c */
} RewardEnv;

void reward_get_from_target(unsigned char *u, const RewardEnv *env);

#endif
