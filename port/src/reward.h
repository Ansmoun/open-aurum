#ifndef REWARD_H
#define REWARD_H

/* Subsistema de recompensas por muerte de unidad:
 * getRewardFromTarget @ELF 0x50d9c (Ghidra 0x60d9c, Thumb, verificado con
 * capstone /tmp/reward.txt). GOT base r5 = 0x79eb4 (lit@0x51094 = 0x2910c
 * + PC 0x50da8). getRandom/decideRunByRandomRate/getfluctuantNumber se
 * llaman directo (rng.c real, @0x6baf4/@0x6bb80/@0x6bbd4).
 *
 * Tablas de datos (dumpadas a gamedata.h, GOT-only sin simbolo):
 *   QUEST_TABLE @ELF 0xcb904 (73 x 8; el asm itera offsets 0..0x240 hasta
 *     0x248): entry[+0] (s16) id -> indice de questTypeTable, +2 (s16)
 *     grupo enemigo == u[+2], +4 (s16) indice de questKillTable, +6 (s16)
 *     cantidad requerida.
 *   DROP_TABLE @ELF 0xcbb4c (13 x 10 hasta offset 0x82): entry[+0] (s16)
 *     id -> questTypeTable, +2 grupo, +4 (s16) item id, +6 (s16) "poseer
 *     esta cantidad en inventario salta el drop", +8 (s16) tasa.
 *   REWARD_B4_ITEMS @0x7788e (u16[8], rama B==4 @0x51194).
 *   REWARD_B2_ITEMS @0x7789e (u16[10], rama *P<0 && B==2 @0x51200).
 *   REWARD_WEIGHTS @0x7ed86 (0xc0): 4 ventanas contiguas de 4 filas x 6
 *     u16 (fila suma 100); la fila la elige (s8)type (tipos 1/4 -> 1) y
 *     la ventana el jumptable @0x512e8: B'0 -> +0x90, B'1 -> +0x30,
 *     B'2 -> +0x60, B'3 -> +0x00.
 *   REWARD_KIND_TAB @0x7ed80 (u8[6] = {0..5}); REWARD_OPT_KIND @0x7ed6e
 *     (u8[2] = {0,1}); REWARD_OPT_BASE @0x7ed70 (u16[8], 4 filas x
 *     (p1,p2)).
 *   GRP_TABLE @0xd91c8 (filas 0x1a, indexada por (s16)u[+2]; 258 filas
 *     dumpadas, max grupo en QUEST/DROP/CASH = 257): +0 (u16) V ajuste
 *     kind 2, +0xc (u16) item kind 5, +0xe (u16) item kind 3.
 *
 * Globals .bss/.data (env, punteros inyectados por el llamador):
 *   cur_map_id     *(0x110efe) (s16)  — currentFieldMap
 *   questTypeTable  0x110dae (s16[]) — GOT 0x7949c; quest ids <= 139
 *   questKillTable  0x110c6e (s16[]) — GOT 0x79498; indices <= 36
 *   toast: 0x110af8 (u16 activo=1), 0x110afc (u16 entry idx),
 *          0x110afa (u16 count), 0x110afe (u16 0x14) — GOT 0x79804/10/14/a34
 *   expAccumulator  0x11bbf0 (int)   — GOT 0x79574
 *   bonusV          0x11c576 (s16)   — GOT 0x797c8
 *   heroSlot        0x11181c (int* = unidad heroe) — GOT 0x79318
 *   bossFlagA       0x110a11 (u8 = 0)          — GOT 0x79ad4
 *   bossFlagD       0x110a12 (u8 = 0)          — GOT 0x798d8
 *   bossBump        0x110a14 (u16 += 2)        — GOT 0x798dc
 *   bossB           0x110a18 (u16, write)      — GOT 0x798d4
 *   bossA           0x110a1a (u16, write)      — GOT 0x798d0
 *   bossSeed        0x110a1c (u16, read/write) — GOT 0x798cc
 *   b4State         0x110a1e (u8, read)        — GOT 0x79598
 *   b2AltFlag       0x1062e8 (u8, read)        — GOT 0x7930c
 *   lastType        0x110006 (u8 = (u8)type)   — GOT 0x79b28
 *   pTime           0x7d01c (int, .data init 0x101d0) — GOT 0x798c8
 *   moneyV          0x11c578 (s16)             — GOT 0x797bc
 *   party           0x1118bc (void*[] = *(0x79318)+0xa0)
 *   partyCount      0x111819 (s8 = *(*(0x794c4))+1)
 *
 * Flujo 1:1 (0x50d9c..0x515e8):
 *   1. (s16)u[0xa6] != 1 -> return (0x50dc4).
 *   2. addKill() @0x5af28 (kill.c real).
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
 *      decideRunByRandomRate(entry[+8]) -> setDropItem(field_map,
 *      entry[+4], (s16)u[0x92], (s16)u[0x94], 1) @0x4e6ec; BREAK.
 *   5. type = getEnemyType(u) @0x5b44c (UNA llamada, 0x50f14; se guarda en
 *      [sp+0x18] y [sp+0x24]).
 *   6. B == 2 && (type == 4 || type == 1): putEvent(field_map, 2, 0xc, 0, 0)
 *      @0x245dc; endEvenPlayTime() @0x261c8; *(u8*)getCashDungeonPlayStruct()
 *      @0x50d90 = 0 (hooks).
 *   7. cur_map == 1 -> return (0x50f4c; la aldea no paga).
 *   8. Si (unsigned)(s8)B > 5 salta directo al tail (0x50fdc, sin exp).
 *      switch (s8)B (jumptable @0x50f72): exp = *(int*)(u+0x88);
 *      V = (s16)*bonusV;
 *      casos 0/2/3/4 y 5: getExp(*hero_slot, exp + (int)((int)exp*V)/100)
 *        (muls + __divsi3 CON signo @0x6e9b8, 0x50faa/0x50fce; CORRECCION:
 *        el commit 9d11f37 decia __aeabi_uidiv, los blx crudos apuntan a
 *        __divsi3);
 *      caso 1: *(int*)expAccumulator += (s16)(exp + (int)((int)exp*V)/100)
 *        y salta DIRECTO al tail (0x50f9c b 0x51152);
 *      0x50fdc: si (s8)B == 5 -> bloque boss @0x50fe2, si no -> tail.
 *   9. Bloque boss @0x50fe2 (solo (s8)B == 5; TODOS sus caminos retornan,
 *      el tail no se ejecuta):
 *      getEnemyType(u) de nuevo @0x50fe4; != 1 -> return (0x515e8).
 *      *(u8*)bossFlagA = 0; r4 = (u16)*bossSeed; getRandom(4);
 *      r4 = (u16)(r4 - 0xee + rand); store; si (s16)r4 > 5: r4 -= 6, store.
 *      r0 = (u16)(r4 + 0xef); store; idx = (s16)r0 - 0xef;
 *      si (unsigned)idx <= 5: jumptable @0x51038 escribe
 *        *bossA y *bossB: {0x16,0x18},{0x19,0x1a},{0x1b,0x16},{0x14,0x1a},
 *        {0x1b,0x20},{0x26,0x19},{0x26,0x19}; caso 7 (inalcanzable: idx
 *        queda en 0..5 tras el wrap) hace SOLO *bossB += 2. En los casos
 *        0..6 sigue en 0x5106a: *(u8*)bossFlagD = 0; *bossBump += 2.
 *      Si (unsigned)idx > 5 (bhi 0x5102a): solo clear + bump.
 *      setSimpleInfo(0x771ac = "New Boar King Spawned!") @0x4bf24 (hook);
 *      r7 = (s8)(getRandom(4) + 5); while (r7 > (s16)r4): r4++ (u16),
 *      setDropItemForEquip(field_map, -1, 0, 1, (s16)u[0x90], (s16)u[0x92],
 *      (s16)u[0x94], 1) @0x4e284 (hook). El pdc dice (0xffffffff,5,1) pero
 *      el asm gana: r2=0 @0x51104, r3=1 @0x51116.
 *      Party loop @0x51128..0x51150: for (i = 0; i < (s8)*partyCount; i++)
 *      setUnitStatus(*party++, 4) @0x58df0 (hook); return (0x51150).
 *  10. Tail comun @0x51152..0x515e8 (B != 5 tras getExp; tambien casos 1 y
 *      B > 5):
 *      if (type == 0 && decideRunByRandomRate(0x28)) return (0x51162).
 *      B == 4 @0x51164: decideRate(0x19)==0 -> return; (s8)u[0x12] != 0xa
 *      -> return; st = *b4State; r0 = (s8)st; si st == 8: r0 = getRandom(8);
 *      r0 <= 7 -> r4 = REWARD_B4_ITEMS[r0], si no 0xffff;
 *      decideRate(0x1e) -> r4++ (u16); (s8)st == 8 -> r4++ (u16);
 *      setDropItem(field_map, (s16)r4, (s16)u[0x92], (s16)u[0x94], 1);
 *      return (0x511de).
 *      P = pTime @0x511e0; si *P < 0:
 *        B == 2: getRandom(10); <=9 -> r1 = REWARD_B2_ITEMS[r0], si no
 *        0x311; setDropItem(field_map, (s16)r1, (s16)u[0x92], (s16)u[0x94],
 *        1); *P = 0x3840; si *b2AltFlag != 0 -> *P = 0x7530.
 *        otro:   setDropItem(field_map, 0x311, (s16)u[0x92], (s16)u[0x94],
 *        1); *P = 0x101d0.
 *      Switch por type @0x5125e (limite de drops [sp+0x34]):
 *        type 0 -> (u8)(getRandom(2)+1); 1/4 -> (u8)(getRandom(3)+4) y
 *        [sp+0x24] = 1; type 2 -> 10; type 3 -> 1; otro -> 0.
 *        *(u8*)lastType = (u8)[sp+0x24]; count = 0; i = 0; prev = 0.
 *      Loop multi-drop @0x515cc (mientras limit > (s16)i):
 *        roll = getRandom(0x65); B' = (s8)B; row = (s8)type * 12.
 *        Seleccion ponderada @0x512dc: si (unsigned)B' <= 3, acc +=
 *        (s16)REWARD_WEIGHTS[win(B') + row + j*2]; si roll <= acc ->
 *        kind = (u8)REWARD_KIND_TAB[j]; j llega a 6 -> kind = prev
 *        (el kind de la iteracion anterior; 0 en la primera).
 *        kind > 5 -> item = -1 (r4 = 0xffff del @0x512aa).
 *        Switch kind @0x51338:
 *          0 -> r4 = 0xfffe (dinero).
 *          1 -> setDropItemForEquip(field_map, -1, slot20, (s8)type,
 *               (s16)u[0x90], (s16)u[0x92], (s16)u[0x94], (s16)count) y
 *               salta al comun (0x513ba b 0x5153e; item queda -1 ->
 *               siguiente).
 *          2 -> optBase fila (s8)type*4: decideRate((s16)p1) -> choice 0;
 *               si no decideRate((s16)(p2*100/(100-p1))) (__divsi3 CON
 *               signo @0x51370) -> choice 1; ambas fallan -> 0x514f0 con
 *               r4 = 0xffff (igual suma rand y puede dropear basura).
 *               optKind[choice] 0 -> path A @0x5144c: getRandom(8) <= 7 ->
 *               r4 = {0x284,0x28b,0x292,0x299,0x2a0,0x2a7,0x2ae,0x2b5}[r],
 *               si no 0xffff; 1 -> path B @0x5148c:
 *               r4 = {0x285,0x28c,0x293,0x29a,0x2a1,0x2a8,0x2af,0x2b6}[r].
 *               Comun @0x514ca: V = (u16)GRP[u[+2]][0]; (u16)(V-3) <= 2 o
 *               V == 7 -> r4++; V == 6 -> r4 += 2; u16 trunc.
 *               Tail kind 2 @0x514f0: u90 = (s16)u[0x90]; u90 > 0x3c ->
 *               r4 += getRandom(3); 0x1e < u90 <= 0x3c -> r4 +=
 *               getRandom(2); u90 <= 0x1e sin random (u16 trunc);
 *               slot20 == 2 -> r4 += getRandom(3) (u16 trunc; slot20 es
               el quirk de stack, ver abajo).
 *          3 -> decideRate(10)==0 -> item -1; si no r4 = (u16)GRP[u[+2]][+0xe].
 *          4 -> decideRate(0x32) -> r4 = 0x31b; si no item -1.
 *          5 -> r4 = (u16)GRP[u[+2]][+0xc].
 *        Comun @0x5153e: item = (s16)r4; == -1 -> siguiente; slot20 =
 *        item (0x5154c: el slot [sp+0x20] se reusa, ver abajo); count = 1;
 *        item == -2 (dinero) @0x51554: c = (u16)((u16)u[0x90] + 2);
 *        q = (s16)c / 10 (__divsi3 CON signo @0x51568);
 *        c = (u16)(c + getfluctuantNumber(q)); V$ = (s16)*moneyV;
 *        q = ((s16)c * V$) / 100 (__divsi3 CON signo @0x5158c);
 *        c = (u16)(c + q); count = c. Si kind != 1: setDropItem(field_map,
 *        slot20, (s16)u[0x92], (s16)u[0x94], (s16)count) @0x4e6ec.
 *        i++ (u16).
 *
 *   QUIRK de stack (verificado con grep de stores a [sp+0x20]): el slot
 *   [sp+0x20] se inicializa con (s8)B @0x512c4 ANTES del loop, pero el
 *   bloque comun lo sobrescribe con el item del drop anterior @0x5154c.
 *   Se releen tres sitios: seleccion ponderada (0x512dc, filtro bhi >3),
 *   check ==2 del kind 2 (0x5150e) y arg 2 del case 1 (0x513b4). La
 *   jumptable de ventanas @0x512e8 solo es alcanzable con slot 0..3 (el
 *   bhi 0x5130a filtra); items previos > 3 saltan el weighting (kind =
 *   prev salvo roll==0 -> kind 0).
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
    int (*decide_rate)(int rate);               /* 0x6bb80 (rng.c) */
    unsigned char *(*search_inven)(int id);     /* 0x6295c */
    void (*set_drop_item)(void *m, int id, int px, int py,
                          int count);           /* 0x4e6ec */
    int (*enemy_type)(unsigned char *u);        /* 0x5b44c */
    unsigned char *boss_flag_a;                 /* 0x110a11 */
    unsigned char *boss_flag_d;                 /* 0x110a12 */
    unsigned short *boss_bump;                  /* 0x110a14 */
    unsigned short *boss_b;                     /* 0x110a18 */
    unsigned short *boss_a;                     /* 0x110a1a */
    unsigned short *boss_seed;                  /* 0x110a1c */
    const unsigned char *b4_state;              /* 0x110a1e */
    const unsigned char *b2_alt_flag;           /* 0x1062e8 */
    unsigned char *last_type;                   /* 0x110006 */
    int *p_time;                                /* 0x7d01c */
    const short *money_v;                       /* 0x11c578 */
    void **party;                               /* 0x1118bc */
    const signed char *party_count;             /* 0x111819 */
    void (*set_unit_status)(void *unit, int st);        /* 0x58df0 */
    void (*set_simple_info)(const char *msg);           /* 0x4bf24 */
    int (*set_drop_item_for_equip)(void *m, int a, int b, int c,
                                   int px, int py, int pz, int count);
                                                /* 0x4e284 */
} RewardEnv;

void reward_get_from_target(unsigned char *u, const RewardEnv *env);

#endif
