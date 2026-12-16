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

#endif
