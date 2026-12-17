#ifndef UNITPOOL_H
#define UNITPOOL_H

/* Subsistema de pool de unidades + colocacion en el mapa.
 * Funciones originales (direccion ELF):
 *   cPtO @0x60d10, cOtP @0x60d04
 *   getUnitFromPool @0x46dc0, addNewUnit @0x46df8
 *   setEnemyUnitType @0x596f4, getEnemyType @0x5b44c
 *   setNpcUnitType @0x69724, setOurUnitType @0x6975c
 *   checkPositionMoveO @0x23728, dropUnit @0x238cc
 *   setUnitObjPosition @0x58d94, setUnitMapObjPosition @0x235d0
 *   spawnMonster @0x4926c
 *
 * Globals (slots GOT resueltos con tools/xref_data.py):
 *   unitIndexCount *(0x111818): byte+type = contador por tipo;
 *                                byte[1] = unidades tipo 1 (enemigos)
 *   unitIndex      *(0x11181c): [(type*0x28+n)*4] = ptr unidad;
 *                                lista enemigos en +0xa0
 *   directPoint    *(0x1119fc): pool de unidades, stride 0x1e0, 0x28 (40)
 *   maxEnemySpawn **(0x7d03a):  byte, cap de monstruos vivos
 *   fieldMap       *(0x116508): board del mapa
 *   spawnUnit      **(0x110020): recibe ptr de la unidad al aparecer boss
 *   spawnMonsterCount **(0x10ff9a): u16, se pone a 0x1e cuando et==4
 *
 * Board (map struct apuntado por fieldMap):
 *   +0x000d + x*0x33 + y        : byte walkable (0 = libre)
 *   +0x4728 + x*0x33 + y + 4    : byte ocupante (-1 vacio, 0x7f muro,
 *                                 idx|0x80 objeto solido, idx unidad)
 *   +0x5155                     : width (byte con signo)
 *   +0x5156                     : height (byte con signo)
 *
 * Unidad (stride 0x1e0):
 *   +0x00 idx (byte)   +0x02 monsterId (i16)   +0x12 kind (byte)
 *   +0x04 arch (i16)   +0x06..0x10 trajes por slot (setUnitImageNumber;
 *          helmet 6, head 7, body u16 8..9, sword a, shield b, armor c,
 *          righthand d, lefthand e, boots f, etclayer 10; -1 = oculto)
 *   +0x92 x pix (u16)  +0x94 y pix (u16)       +0xa6 type (i16)
 *   +0xc9 mode         +0xcc tint (u32)        +0xd4 img (byte)
 *   +0xd8 used (byte)  +0xd9 es-monstruo (byte)
 */

#include "unitstat.h"
#include "blade.h"

typedef struct UnitPoolEnv {
    unsigned char *unit_counts;
    unsigned char *unit_index;
    unsigned char *units;
    unsigned char *max_enemy_spawn;
    unsigned char *field_map;
    unsigned char **spawn_unit_out;
    unsigned short *spawn_monster_count_out;
    UnitStatHooks *status_hooks;
    unsigned char *pause_byte;
    unsigned char *gplay_ready_status;
                                                              /* 0x1101e0 */
    /* hook de funcion grande aun no portada */
    void (*set_my_stat)(unsigned char *u, int is_enemy);
    void (*return_unit_to_pool)(unsigned char *u); /* @0x46d64 */
} UnitPoolEnv;

short unitpool_c_pto(int px);
short unitpool_c_otp(int tile);
unsigned char *unitpool_get_unit_from_pool(const UnitPoolEnv *env);
void unitpool_set_enemy_unit_type(const UnitPoolEnv *env, unsigned char *u,
                                  int monster_id);
int unitpool_get_enemy_type(unsigned char *u);
void unitpool_set_npc_unit_type(const UnitPoolEnv *env, unsigned char *u,
                                int type_id);
void unitpool_set_our_unit_type(const UnitPoolEnv *env, unsigned char *u,
                                int type_id);
unsigned char *unitpool_add_new_unit(const UnitPoolEnv *env, int monster_id,
                                     int type);
int unitpool_check_position_move_o(const UnitPoolEnv *env, int x, int y,
                                   int unit_idx, unsigned char strict);
void unitpool_set_unit_obj_position(unsigned char *unit, int x, int y);
int unitpool_set_unit_map_obj_position(const UnitPoolEnv *env, int x, int y,
                                       unsigned char idx, unsigned char force);
int unitpool_drop_unit(const UnitPoolEnv *env, unsigned int x, unsigned int y,
                       int unit_idx, unsigned char set_status);
void unitpool_spawn_monster(const UnitPoolEnv *env, unsigned char *event_unit,
                            int monster_id, int count);

/* removeUnitPosition @0x33598: libera el tile (0xff) si el ocupante es
 * idx; cotas con w/h bytes con signo. */
void unitpool_remove_unit_position(const UnitPoolEnv *env, int tx, int ty,
                                   int idx);

/* deleteUnit @0x5911c: saca de la lista `type` la unidad con u[0] == idx
 * (removeUnitPosition + retorno al pool + shift + count--). */
void unitpool_delete_unit(const UnitPoolEnv *env, int type, int idx);

/* deleteGroupUnit @0x59088: saca de la lista `type` TODAS las unidades con
 * monster id (u[2]) == monster_id. */
void unitpool_delete_group_unit(const UnitPoolEnv *env, int type,
                                int monster_id);

/* resetOurUnitStat @0x5ad1a: resets + formulas de stats del lider
 * (spawnMyUnit @0x5b898 la llama con arg1 = getBladeDataValue(id 9)).
 * Los clamps finales corren tambien con u[0xa6] != 0. */
void unitpool_reset_our_unit_stat(unsigned char *u, int arg1);

/* spawnMyUnit @0x5b898 (508 B, fin 0x5ba72; caller paintGame bl
 * @0x230fa): invoca las unidades del blade equipado.
 *   Gates: (s8)*select_blade >= 0 @0x5b8a8-b4 y (s16)*cool_time <= 0
 *   @0x5b8bc-c4. Lider = primera entrada del ptr table (unitIndex[0]).
 *   Fase 1 @0x5b902-5e: barrido BACKWARDS de las entradas 1..n0-1 del
 *   grupo 0 (n0 = byte leido UNA vez @0x5b908; el bucle usa el registro,
 *   no relee counts) con setDamagePrint(8, (s16)u[0x92],
 *   (s16)(u16[0x94]+0x28), 8) @0x5b93a y deleteUnit(0, (s8)u[0])
 *   @0x5b94a. Luego lider[0x24] (s32) -= getBladeDataValue(sb, 8)
 *   @0x5b960-6a (gate de presupuesto @0x5b8f6-900: salir si < coste).
 *   Fase 2 @0x5b97e-0x5ba60: n = (s8)(u8)getBladeDataValue(sb, 1);
 *   tipo = (s16)u16 @BLADE_SUMMON_DATA[sb*0xa+2] (0x795bc -> 0x100418);
 *   por iteracion: addNewUnit(tipo, 0) @0x5b982 (NULL -> solo i++),
 *   resetOurUnitStat(u, (s16)getBladeDataValue(sb, 9)) @0x5b992,
 *   dropUnit(fieldMap, cPtO(lider[0x92]), cPtO(lider[0x94]), (s8)u[0], 0)
 *   @0x5b9c0, setUnitStatus(u, 0) @0x5b9c8, createParticleObject
 *   ((s16)u[0x92], (s16)u[0x94], 1, 0, 0) @0x5b9de (retorno ignorado) y
 *   stats: bdv(sb,5)->u32[0x20]=u32[0x1c]; bdv(sb,3)->u32[0x40]=u32[0x38];
 *   bdv(sb,7)->u8[0x83]; bdv(sb,4)->u16[0x70]; bdv(sb,6)->u32[0x18] y
 *   u32[0x14]=v*v (QUIRK cuadrado); bdv(sb,0)->u16[0x1d8]=u16[0x1da].
 *   Cierre @0x5ba62-6e: *cool_time_total (0x79898 -> 0x7d806) = 0x12c y
 *   *cool_time (0x7989c -> 0x11bbf4) = 0x12c (cooldown 300 frames). */
typedef struct SpawnMyUnitEnv {
    const UnitPoolEnv *pool;
    unsigned char *select_blade;     /* *(0x7958c) -> 0x7d808 (byte) */
    unsigned short *cool_time;       /* *(0x7989c) -> 0x11bbf4 */
    unsigned short *cool_time_total; /* *(0x79898) -> 0x7d806 */
    const unsigned char *summon_tbl; /* *(0x795bc) -> 0x100418, filas 0xa */
    /* getBladeDataValue @0x5809c via hook (unitpool.c no enlaza blade.c;
     * los callers pasan blade_get_blade_data_value). */
    int (*blade_data_value)(const BladeEnv *env, int idx, int which);
    const BladeEnv *blade;
    void (*set_damage_print)(void *ud, int type, int px, int py, int value);
    void *dp_ud;
    void (*set_unit_status)(unsigned char *u, int st); /* @0x58df0 */
    void (*particle_create)(int px, int py, int a, int type, int flag);
} SpawnMyUnitEnv;

void unitpool_spawn_my_unit(const SpawnMyUnitEnv *env);

/* setNewUnitAndItem @0x4d76c (0x1f6 B, fin 0x4d962; pool 0x4d964-0x4d9b0;
 * caller updateGamePlaying @0x5577c): creacion del heroe en partida nueva
 * (contract_unidades §8, u527).
 *   1. hero = addNewUnit(0, 0) @0x4d772 (r0 = r1 = 0).
 *   2. heroID (0x11c5a1) = (byte)selectUnitId (0x10ee00) @0x4d78a; el
 *      resto de la funcion usa cls = (s8)heroID @0x4d78e-92.
 *   3. Stats base: CLASS_BASE_STAT_DATA (0x100460), records 0xc por clase
 *      @0x4d794: rec[+0] -> heroStr1 (0x11c59c), rec[+6] -> heroVit1
 *      (0x11c58a), rec[+4] -> heroInt1 (0x11c590), rec[+2] -> heroDex1
 *      (0x11c596), todos halfwords (orden de escritura del ASM
 *      0x4d79c-0x4d7ba: STR, VIT, INT, DEX).
 *   4. heroItemEquipAvailable (0x11c4e1): 17 flags, step 3 @0x4d7c6-e4;
 *      v = ITEM_EQUIP_AVAILABLE_DATA (0x1ea104)[cls + k*3] @0x4d7ca;
 *      QUIRK @0x4d7cc-d4: v == 0 escribe 1, v == 1 escribe 0, otro valor
 *      no cambia (invierte el flag).
 *   5. heroItemEquipDetail (0x11c4df): [0] = invert(ITEM_EQUIP_DETAIL_DATA
 *      (0x100496)[cls]) @0x4d7ea-0x4d802 y [1] = invert([cls+3])
 *      @0x4d806-0x4d81e, misma inversion 0<->1.
 *   6. Equipo inicial: CLASS_BASE_ITEM_DATA (0xed3ea), records 0xe; cada
 *      bloque = putItemToInven(id, 1, 0) @0x65178 + searchItemIdx(
 *      mainItemInven (0x123b4a), (s8)mainInvenMaxSize[0], id) @0x62784 +
 *      wearItem(hero, idx, slot) @0x5fa70:
 *      rec[+0] -> slot 3 SIN gate @0x4d82e-58; rec[+4] -> slot 6 con gate
 *      id >= 0 @0x4d86a; freeMyShield(hero) @0x4d89c corre SIEMPRE (esta
 *      fuera del gate del armor, antes del shield); rec[+2] -> slot 4 con
 *      gate @0x4d8b0; rec[+6] -> slot 1 con gate @0x4d8ee.
 *   7. resetMyStat(hero) @0x4d91e; hero[0x1c] = hero[0x20] y
 *      hero[0x24] = hero[0x28] (HP/MP = max) @0x4d922-28; setHeroStartPos()
 *      @0x4d92a.
 *   8. initRankingScore((s8)currentSavePos (0x110a20)[0]) @0x4d936 (red,
 *      OMITIDA); loadGemDataFromFile() @0x4d93a; shareLoadData() @0x4d93e
 *      (red, OMITIDA, retorno ignorado); initUnitAllBuffInfo(hero)
 *      @0x4d944.
 *   9. Cutscene fade @0x4d94e-0x4d95e: cutSceneEffectAlpha (0x106995) = 1
 *      (byte), cutSceneEffectColor (0x106990) = 0 (word),
 *      cutSceneEffectAlphaValue (0x10698c) = 0xff (halfword).
 * Anchors GOT (base r4 = 0x79eb4 via lit 0x2c734 @0x4d964, 18 slots
 * verificados mecanicamente): selectUnitId 0x79860, heroID 0x794a4,
 * heroStr1 0x79708, CLASS_BASE_STAT_DATA 0x79a9c, heroVit1 0x79720,
 * heroInt1 0x79718, heroDex1 0x79710, ITEM_EQUIP_AVAILABLE_DATA 0x79aa0,
 * heroItemEquipAvailable 0x795a4, ITEM_EQUIP_DETAIL_DATA 0x79aa4,
 * heroItemEquipDetail 0x795a8, CLASS_BASE_ITEM_DATA 0x79aa8,
 * mainItemInven 0x792e8, mainInvenMaxSize 0x792f8, currentSavePos
 * 0x7927c, cutSceneEffectAlpha 0x79480, cutSceneEffectColor 0x79484,
 * cutSceneEffectAlphaValue 0x79488. */
typedef struct SetNewUnitAndItemEnv {
    const UnitPoolEnv *pool;
    const unsigned char *select_unit_id;      /* 0x10ee00 */
    unsigned char *hero_id;                   /* 0x11c5a1 */
    unsigned short *hero_str1;                /* 0x11c59c */
    unsigned short *hero_dex1;                /* 0x11c596 */
    unsigned short *hero_int1;                /* 0x11c590 */
    unsigned short *hero_vit1;                /* 0x11c58a */
    const unsigned char *class_base_stat;     /* 0x100460, records 0xc */
    const unsigned char *equip_available;     /* 0x1ea104 */
    unsigned char *hero_equip_available;      /* 0x11c4e1, 17 flags */
    const unsigned char *equip_detail;        /* 0x100496 */
    unsigned char *hero_equip_detail;         /* 0x11c4df, 2 flags */
    const unsigned char *class_base_item;     /* 0xed3ea, records 0xe */
    const unsigned char *main_item_inven;     /* 0x123b4a */
    const unsigned char *main_inven_max_size; /* 0x123b48, (s8)[0] */
    const unsigned char *current_save_pos;    /* 0x110a20 */
    short *next_field_map;                    /* 0x110efc (u530) */
    unsigned char *cut_scene_alpha;           /* 0x106995 */
    unsigned int *cut_scene_color;            /* 0x106990 */
    unsigned short *cut_scene_alpha_value;    /* 0x10698c */
    void (*put_item_to_inven)(int id, int count, int a2);      /* 0x65178 */
    int (*search_item_idx)(const unsigned char *arr, int max, int id);
                                                              /* 0x62784 */
    void (*wear_item)(unsigned char *unit, int idx, int slot); /* 0x5fa70 */
    void (*free_my_shield)(unsigned char *unit);               /* 0x59084 */
    void (*reset_my_stat)(unsigned char *u);                   /* 0x5d174 */
    void (*set_hero_start_pos)(const UnitPoolEnv *pool,
                               short *next_field_map);
                                                              /* 0x58db4 */
    void (*init_ranking_score)(int pos);                     /* 0x1dce8 */
    void (*load_gem_data_from_file)(void);                   /* 0x4d510 */
    int (*share_load_data)(void);                            /* 0x4d668 */
    void (*init_unit_all_buff_info)(unsigned char *u);       /* 0x569a0 */
} SetNewUnitAndItemEnv;

void unitpool_set_new_unit_and_item(const SetNewUnitAndItemEnv *env);

/* newGameUnit @0x58c80 (Thumb, fin 0x58cd2; pool 0x58cd4-0x58cd8;
 * caller updateLoad +0xba, contract_unidades §3, u529): inicializa un
 * record de unidad nuevo.
 *   - words +0x14/+0x18/+0x1c/+0x20/+0x24/+0x28 = 1 (seis flags de
 *     capa/estado activos) @0x58c8a-94; byte +0x11 = 0 @0x58c96.
 *   - bytes +0x2c = 1, +0x2d = 1, +0x2e = 0 @0x58c9a-9e; byte +0x83 =
 *     9 @0x58ca2; word +0x88 = 0 @0x58ca8; WORD +0x8c = 0xa
 *     @0x58caa — CORRECCION u529: el contrato decía "byte +0x8c =
 *     0xa", pero es un store de WORD (str r5,[r4,#4]): también deja a
 *     0 los bytes +0x8d/+0x8e/+0x8f; bytes +0x96 = 0 y +0x97 = 0
 *     @0x58cac-ae; byte +0xc8 = 0xff @0x58cb4.
 *   - comboCount (0x11c48c) = 0 @0x58cbc — anchor verificado: lit
 *     0x20f70 @0x58cd4, base add pc 0x58cbc -> slot 0x79c2c ->
 *     0x11c48c (doble indirección: r4 = *(0x79c2c) = &comboCount).
 *   - byte +0x00 = type (arg2) @0x58cbe; halfword +0x90 = 1
 *     @0x58cc4; words +0xc0 y +0xc4 = 0 @0x58ccc-ce. */
void unitpool_new_game_unit(unsigned char *u, int type,
                            unsigned char *combo_count);

/* setHeroStartPos @0x58db4 (Thumb, fin 0x58ddc, sin pool; caller
 * setNewUnitAndItem @0x4d92a, contract_unidades §3, u530): posicion
 * inicial del heroe.
 *   - hero = unitIndex[0] — en el port, *(u32*)unit_index es el indice
 *     del record (x0x1e0 sobre units), igual que en spawn_my_unit.
 *   - halfword +0x92 = 0x120 @0x58dc4 (strh), halfword +0x94 = 0x1c2
 *     @0x58dca (strh) — tiles (16, 25) con celda de 18 px.
 *   - byte +0x97 = 4 (direccion) @0x58dd0 (strb).
 *   - nextFieldMap (0x110efc) = 1 @0x58dda (strh) — anchor verificado:
 *     lit 0x2054e @0x58de4, base add pc 0x58dda -> slot 0x79328;
 *     unitIndex: lit 0x2055a @0x58de0, base 0x58dbe -> 0x79318. */
void unitpool_set_hero_start_pos(const UnitPoolEnv *pool,
                                 short *next_field_map);

/* loadFieldEnemy @0x47ab8 (Thumb, fin 0x47ad0; caller
 * updateGamePlaying +0xf0, contract_unidades §3, u531): pone a 0 los
 * 30 halfwords de estado del campo enemigo.
 *   - board + 0x523e + i*0xa, i en 0..0x12c paso 0xa (strh @0x47aca;
 *     literal directa 0x523e @0x47ad4, sin GOT).
 *   - stride 0xa, cota 0x12c = 0x96<<1 (lsls @0x47ac0). */
void unitpool_load_field_enemy(unsigned char *board);

/* setAllUnitPosition @0x474a0 (Thumb, fin 0x475cc, pool 0x475d0-0x475dc;
 * callers runCutScene +0x53a, updateGamePlaying +0xfc, createEventBoss
 * @0x5c014, contract_unidades §3, u531):
 *   - Grupo 2 primero (unitIndex + 0x140, count (s8)unitIndexCount[2],
 *     ldrsb @0x474fa), luego grupo 1 (unitIndex + 0xa0, count
 *     (s8)unitIndexCount[1] @0x47546): por record
 *     setUnitMapObjPosition(board, cPtO(rec+0x92), cPtO(rec+0x94),
 *     (s8)rec[0], 1) — bl 0x235d0 @0x474ee/0x4753e.
 *   - checkGatePos(unitIndex[0]) — bl 0x47364 @0x4754e (hook, no
 *     portada).
 *   - Heroe: si (s16)hero+0x92 >= 0 (@0x4755c, ldrsh) -> x = cPtO(+0x92),
 *     y = cPtO(+0x94); si no -> x = (s8)board[0x5155] >> 1, y =
 *     (s8)board[0x5156] >> 1 (literales directas 0x5155/0x5156
 *     @0x475d8/@0x475dc, asrs #1). En ambos: dropUnit(board, x, y,
 *     (s8)hero[0], 1) — bl 0x238cc @0x4759e.
 *   - putEvent(board, 2, 0, cPtO(hero+0x92), cPtO(hero+0x94)) — bl
 *     0x245dc @0x475c6, releendo +0x92/+0x94 DESPUES del dropUnit
 *     (hook). Anchors verificados: unitIndex lit 0x31e6c @0x475d0
 *     base 0x474ac -> 0x79318; unitIndexCount lit 0x3200e @0x475d4
 *     base 0x474b6 -> 0x794c4. */
typedef struct SetAllUnitPositionEnv {
    const UnitPoolEnv *pool;
    void *board;
    void (*check_gate_pos)(unsigned char *hero);           /* 0x47364 */
    void (*put_event)(void *board, int p1, int p2, int x, int y);
                                                           /* 0x245dc */
} SetAllUnitPositionEnv;

void unitpool_set_all_unit_position(const SetAllUnitPositionEnv *env);

/* clearFieldAllUnit @0x47a54 (Thumb, fin 0x47aaa, pool 0x47aac-0x47ab4;
 * callers setLoadType +0x62, updateLoad @0x22c8e, updateGamePlaying
 * @0x55798, contract_unidades §3, u532):
 *   - flag = (mode >= 1) — subs r3,r0,#1 + sbcs r0,r3 @0x47a58-5a
 *     (r0 sigue siendo mode en el sbcs; strb del byte @0x47a64).
 *   - Bucle de 3 grupos (r4 += 0xa0 por grupo): grupo 0 SOLO se limpia
 *     si flag != 0 — CORRECCION u532: el contrato decia "si es el
 *     grupo 0 y flag != 0 -> se preserva", invertido. El ASM va con
 *     flag != 0 al bloque de borrado (bne 0x47a72 -> 0x47a82) y con
 *     flag == 0 salta al siguiente grupo (b 0x47a74 -> 0x47a98).
 *     Callers corroboran: updateGamePlaying pasa mode=0 (preserva al
 *     grupo propio, limpia enemigos/NPC), updateLoad mode=1 (borra los
 *     3 grupos).
 *   - Por grupo: count = (s8)unitIndexCount[g] (ldrsb @0x47a8e, leido
 *     UNA vez antes del bucle); returnUnitToPool(unitIndex[g][j]) para
 *     j < count (bl 0x46d64 @0x47a7a, hook); unitIndexCount[g] = 0
 *     (strb @0x47a96).
 *   - Final: *(u32*)spawnUnit (0x110020) = 0 (str @0x47aa8; lit
 *     0x31edc @0x47ab4, base 0x47aa8 -> 0x79984). Anchors verificados:
 *     unitIndex lit 0x318b6 @0x47aac base 0x47a62 -> 0x79318;
 *     unitIndexCount lit 0x31a3a @0x47ab0 base 0x47a8a -> 0x794c4. */
void unitpool_clear_field_all_unit(int mode, const UnitPoolEnv *pool,
                                   void (*return_unit_to_pool)(
                                       unsigned char *rec));

/* removeUnitFromGroup @0x47d78 (Thumb, fin 0x47dd0, pool 0x47dd4-0x47ddc;
 * caller deleteGroupUnit @0x490ea, contract_unidades §2, u533):
 *   - Si arg3 != 0 (@0x47d82-4): returnUnitToPool(
 *     unitIndex[group*0x28 + slot]) (bl 0x46d64 @0x47d94, hook).
 *   - Compactacion: count = (u8)unitIndexCount[group] (ldrb @0x47da4);
 *     bucle j = slot+1 .. (s8)count-1 (@0x47dc0-c8: bound leido como
 *     (s8) de [sp+4], r6 incrementado ANTES del cmp) desplaza
 *     unitIndex[group*0x28 + j-1] = unitIndex[group*0x28 + j] (u32).
 *   - unitIndexCount[group] = (u8)(count - 1) (strb ip-1 @0x47dca-ce;
 *     QUIRK: count = 0 -> 0xff, count = 0xff -> 0xfe, el store usa el
 *     count SIN signo menos 1 mientras el bound del bucle usa el CON
 *     signo). Anchors: GOT base 0x79eb4 (lit 0x32130 @0x47dd4, base
 *     0x47d84); unitIndex 0xfffff464 -> 0x79318; unitIndexCount
 *     0xfffff610 -> 0x794c4 (verificados). */
void unitpool_remove_unit_from_group(const UnitPoolEnv *pool, int group,
                                     int slot, int do_return_unit,
                                     void (*return_unit_to_pool)(
                                         unsigned char *rec));

/* searchUnit @0x491e4 (Thumb, fin 0x4921c, pool 0x4921c; callers
 * checkDialogHeadAndEmoticon @0x4a286, 0x4a4e6, 0x4a5d2,
 * contract_unidades §2, u536): barrido de los 40 records de
 * directPoint (0x1119fc, slot 0x7935c — en el port, env->units);
 * type = ldrh [rec+2] con (s16); si (s16)type <= 0xe se trata como
 * vacio (0); match -> return rec base (i*0x1e0); agotado -> 0.
 * Anchor verificado: lit 0x3016e @0x4921c, base 0x491ee -> 0x7935c. */
unsigned char *unitpool_search_unit(const UnitPoolEnv *env, int type);

/* searchUnitByPos @0x49220 (Thumb, fin 0x49264, pool 0x49268; callers
 * checkDialogHeadAndEmoticon @0x4a2e2, 0x4a542, 0x4a62c,
 * contract_unidades §2, u536): match si cPtO((s16)rec+0x92) == x &&
 * cPtO((s16)rec+0x94) == y (cPtO = division s16/0x12); return rec
 * base o 0. Anchor verificado: lit 0x30130 @0x49268, base 0x4922c ->
 * 0x7935c (slot compartido con searchUnit). */
unsigned char *unitpool_search_unit_by_pos(const UnitPoolEnv *env,
                                           int x, int y);

/* setGameReadyStatus @0x479e0 (Thumb, fin 0x479e8; callers setLoadType
 * +0x7c, setGameStatusGamePlaying +0xa2, contract_unidades §2, u536):
 * r0 -> byte m_byGPlayReadyStatus 0x1101e0. Anchor verificado: lit
 * 0x31fca @0x479ec, base 0x479e6 -> slot 0x799b0 -> 0x1101e0. */
void unitpool_set_game_ready_status(const UnitPoolEnv *env, int v);

/* checkAndRemoveWarUnitToTarget @0x47088 (Thumb, fin 0x470b6;
 * contract_combate §12.1, u540 — verificado insn a insn): devuelve al
 * pool las unidades del grupo 1 (enemigos): for i < (s8)counts[1]:
 * return_unit_to_pool(units + index[0x28+i]*0x1e0); al final
 * counts[1] = 0. Anchors verificados (bytes crudos): lit 0x32432
 * @0x470b8, base 0x47092 -> 0x794c4; lit 0x3227a @0x470bc, base
 * 0x4709e -> 0x79318. Caller: updateLoad @+0x108. */
void unitpool_check_and_remove_war_unit_to_target(
    const UnitPoolEnv *pool,
    void (*return_unit_to_pool)(unsigned char *rec));

/* destroyMonster @0x49338 (Thumb, fin 0x49366; contract_combate §12.5,
 * u540 — verificado insn a insn): marca con estado 4 las unidades del
 * grupo 1 desde el SLOT 1 (ldm r6! con r6 = unitIndex + 0xa4, salta el
 * slot 0): for i = 1; (s8)i < (s8)counts[1]; i++ (u8 wrap):
 * set_unit_status(units + index[0x28+i]*0x1e0, 4). Anchors verificados
 * (bytes crudos): lit @0x49368, base 0x49344 -> 0x79318; lit @0x4936c,
 * base 0x49348 -> 0x794c4. Caller: updateBossUnit @+0x2b2. */
void unitpool_destroy_monster(const UnitPoolEnv *pool,
                              void (*set_unit_status)(unsigned char *u,
                                                      int st));

/* Variantes _env del port de DELTA (agente bravo): misma logica, env
 * autoconsistente (close_unit_between como funciones publicas sobre
 * unitpool_close_unit_between_impl). */
int unitpool_close_unit_between_o(const unsigned char *unit, int x,
                                  int y, int radio);
int unitpool_close_unit_between_up(const unsigned char *unit, int x,
                                   int y, int radio);
void unitpool_check_and_remove_war_unit_to_target_env(const UnitPoolEnv *env);
void unitpool_clear_unit_position(const UnitPoolEnv *env);
void unitpool_destroy_monster_env(const UnitPoolEnv *env, int arg1);

#endif
