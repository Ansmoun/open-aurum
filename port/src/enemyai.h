/* enemyai.c — updateEnemyUnitCommon @0x64260 (Ghidra 0x74260; ELF = -0x10000)
 * + helpers portados:
 *   searchAndSetEnemyTarget @0x57b80 (busca objetivo min-dist2 < DAT_00057ccc
 *     = 0xf4240 y exige best <= rango global *(0x7cd78) = 15876 px^2)
 *   setNewFreeMove @0x59370 (paso aleatorio de 1 tile via setNewTarget 2)
 *   moveFieldUnitToTarget @0x6a2b4 (persecucion/paseo con slide por ejes)
 *   moveMapP @0x6a12c, getWallDirection @0x69a74, setNewTarget @0x6a870
 *   decideRunByRandomRate @0x6bb80 ELF (una sola llamada getRandom;
 *     el asm @0x6bb86 decide con ese valor)
 *   getMiniDirectionOld @0x70d20 + getArrayDataLength @0x55d30 (el largo del
 *     bloque de ataque llega via hook, paperdoll_block_frames(pd, 2, mini))
 *
 * Estados (u[0x96]): 0 idle/busca, 1 pasea, 2 ataca (anim -> commonAct),
 * 3 persigue, 4 muere (particle + deleteUnit), 5 skill (tinte), 0xa spawn,
 * 0x2d giro de carga. Veneno: frame%5==0 y u[0x2e]>0 resta HP sobre u+0x1c.
 */
#ifndef ENEMYAI_H
#define ENEMYAI_H

#include "unitpool.h"

typedef struct EnemyAIEnv {
    const UnitPoolEnv *pool;      /* board + units + listas/counts */

    /* hooks (NULL = no-op) */
    void (*set_status)(unsigned char *u, int st);          /* setUnitStatus */
    void (*set_damage_print)(void *ud, int type, int px, int py, int value);    /* setDamagePrint */
    void (*particle)(int px, int py, int a, int type, int flag); /* createParticleObject */
    void (*delete_unit)(int type, int idx);                /* deleteUnit */
    void (*put_event)(int p1, int p2, int p3, int p4);
    void (*reward)(unsigned char *u);                      /* getRewardFromTarget (deuda M2d: stub) */
    void (*attack_act)(unsigned char *u);                  /* ACTION_ATTACK_commonAct */
    int (*rand_less)(int n);                               /* getRandom [0,n) */
    int (*attack_anim_len)(unsigned char *u);              /* largo del bloque attack (paperdoll) */

    /* globals runtime del motor (modelados como campos) */
    const unsigned char *cur_map_id;  /* ptr al short id del mapa (NULL = no mapa tipo 6) */
    const unsigned char *map_data;    /* MAP_DATA, records 0x24; short@+0 = tipo */
    unsigned int search_range;        /* *(0x7cd78) = 15876 (126 px^2 * ...) */
    unsigned char leader_idx;         /* byte u[0] del lider (deuda: sin uso en M2c) */
    int *boss_out;                    /* global del boss activo (et==4 lo pone a 0) */
} EnemyAIEnv;

/* updateEnemyUnitCommon @0x64260. */
void enemyai_update(EnemyAIEnv *env, unsigned char *u);

/* searchAndSetEnemyTarget @0x57b80 (expuesta para pruebas). */
int enemyai_search_target(EnemyAIEnv *env, unsigned char *u, int mode,
                          unsigned int range2);

/* Helpers expuestos para el golden (tests/enemyai_test.py, u64). */
int enemyai_get_target_direction1(int dx, int dy);                     /* getTargetDirection1 @0x70dd2 */
void enemyai_set_new_target(unsigned char *u, int mode, int x, int y,
                            int dir);                                  /* setNewTarget @0x6a870 */
int enemyai_get_wall_direction(EnemyAIEnv *env, unsigned char *u);     /* getWallDirection @0x69a74 */
int enemyai_set_new_free_move(EnemyAIEnv *env, unsigned char *u);      /* setNewFreeMove @0x59370 */
void enemyai_move_field_unit_to_target(EnemyAIEnv *env, unsigned char *u,
                                       int chase);   /* moveFieldUnitToTarget @0x6a2b4 */
void enemyai_reset_card_effect(EnemyAIEnv *env, unsigned char *u);   /* resetCardEffect @0x576de */

/* deleteUnit @0x5911c / deleteGroupUnit @0x59088 sobre el pool. */
void unitpool_delete_unit(const UnitPoolEnv *env, int type, int idx);
void unitpool_delete_group_unit(const UnitPoolEnv *env, int type, int monster);

#endif
