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

/* ---- cluster unidades en campo (contract_combate §12, u162;
 * u-BM5.85): checkAndRemoveWarUnitToTarget @0x47088,
 * clearUnitPosition @0x23624, closeUnitBetweenO @0x47b22,
 * closeUnitBetweenUP @0x47cd0, destroyMonster @0x49338. Los slots de
 * unit_index guardan INDICES (u[0]) en el host (convencion de
 * addNewUnit); closeUnitBetweenUP es duplicado byte a byte de
 * closeUnitBetweenO (alias historico del binario). */
void unitpool_check_and_remove_war_unit_to_target(const UnitPoolEnv *env);
void unitpool_clear_unit_position(const UnitPoolEnv *env);
int unitpool_close_unit_between_o(const unsigned char *unit, int x,
                                  int y, int radio);
int unitpool_close_unit_between_up(const unsigned char *unit, int x,
                                   int y, int radio);
void unitpool_destroy_monster(const UnitPoolEnv *env, int arg1);

#endif
