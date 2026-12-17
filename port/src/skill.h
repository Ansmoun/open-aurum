/* skill.h — sistema de misiles (M2b unidad 3):
 * searchMissileSlot @0x5b4d0, clearMissile @0x5b494, putMissile @0x5b4f8,
 * getTargetDirection @0x70da2, updateMissile @0x63bb8.
 * Record de misil: 10 shorts (0x14 B):
 *   [0]=id (-100 libre, -50 impacto en curso, -1 teledirigido),
 *   [1]=px, [2]=py, [3]=p2 (<<1 si p5), [4]=target idx (-1 = recto),
 *   [5]=shooter idx, [6]=ttl (1000; 0xb4 si id==-1 y p5; u16@0x18 del
 *   shooter si id==-1 y !p5), [7]=0xe (paso por tick), [8]=dir, [9]=cnt.
 * Slots GOT (Ghidra = ELF + 0x10000): array 0x89a38, units 0x8935c,
 * dir_tbl 0x89490, pausa *(0x893a0), map id 0x89324, map data 0x89508.
 */
#ifndef SKILL_H
#define SKILL_H

#include "unitpool.h"

#define SKILL_MISSILE_SLOTS 15
#define SKILL_MISSILE_STRIDE 10

/* Pool de objetos de skill (A3): 50 records de 0x5c; dword 0 del
 * record = indice asignado o -1 si libre. */
#define SKILL_OBJECT_SLOTS 50
#define SKILL_OBJECT_STRIDE 0x5c
#define SKILL_OBJECT_POOL_BYTES 0x11f8

typedef struct SkillObjEnv {
    unsigned char *pool;             /* *(0x89e38) -> 0x1e8b04 */
    unsigned int *counts;            /* m_pstSkill *(0x79e3c) -> 0x1e8a3c */
    int *active_count;               /* *(0x89e40) -> 0x1e8a38 */
    unsigned char *flag_byte;        /* *(0x89e44) -> 0x1e8a37 */
    const unsigned char *can_use_map_byte; /* *(0x89afc) -> 0x11018c */
    unsigned char **pst;             /* vista puntero de m_pstSkill para
                                      * hosts de 64 bits (updateAllSkill
                                      * Object); NULL en drivers u32. */
} SkillObjEnv;

typedef struct SkillEnv {
    unsigned char *missiles;
    unsigned char *units;
    const unsigned char *unit_counts;   /* *(0x894c4) -> 0x111818 */
    const unsigned char *unit_index;    /* *(0x89318) -> 0x11181c */
    const unsigned char *dir_tbl;
    const unsigned char *pause_byte;
    const unsigned char *cur_map_id;
    const unsigned char *map_data;

    void *ud;
    void (*set_damage_print)(void *ud, int type, int px, int py, int v);
    void (*set_status)(unsigned char *u, int st);
    void (*delete_unit)(int type, int idx);
    void (*set_game_status_game_playing)(int v);
    void (*set_popup_info)(void *ud, int a, int b, int c, int d, int e,
                           int f);
    void (*play)(void *ud, int id);
    void (*check_defense_mode)(void *ud);
    void (*create_particle)(int px, int py, int a, int type, int flag);
    int (*decide_run)(int rate);
    void (*fly_to_the_moon)(unsigned char *att, unsigned char *tgt,
                            int arg);
    int (*normal_hit_unit)(unsigned char *att, unsigned char *tgt);
} SkillEnv;

int skill_search_missile_slot(const SkillEnv *env);
void skill_clear_missile(const SkillEnv *env);
void skill_put_missile(SkillEnv *env, int id, int p2,
                       const unsigned char *target,
                       const unsigned char *shooter, int p5);
void skill_update_missile(SkillEnv *env);
int skill_get_target_direction(int x1, int y1, int x2, int y2);

/* hitTargetByLauncher @0x62560 (A3): normalHitUnit + flyMeToTheMoon
 * sobre los enemigos (unitIndex + 0xa0, counts[1]) en radio range2
 * (withinRange @0x57ad8). Atacante = list[0] (lider). */
void skill_hit_target_by_launcher(const SkillEnv *env, int px, int py,
                                  int range2, int fly);

/* makeSkillEffect @0x66cd0 (u46) + helpers. Tablas reales del
 * binario (Ghidra = ELF + 0x10000): multiobj 0xd91a8 (4 x {s16 skill,
 * s16 count}, stride 8, GOT 0x79bd0), moving 0xdd00c (26 filas de 5 B:
 * [0] = skill s8, [3] = flag boom, GOT 0x79bcc), tbl0x12 0xd9a66
 * (s16@0 por fila, stride 0x12, GOT 0x79bf8), dir de boom 0x7d8c0
 * (pares s8 dx/dy, GOT 0x79490). NULL en una tabla = neutro (count 1,
 * sin moving, p6 0, sin boom). */
typedef struct SkillFxEnv {
    const SkillObjEnv *sobj;          /* getSkillObject + contador/array */
    const unsigned char *skill_data;  /* SKILL_DATA 0xe339e: sfx s16 @skill*0x1a+8 */
    const unsigned char *tbl0x12;     /* 0xd9a66: p6 = s16[skill*0x12] */
    const unsigned char *moving_tbl;  /* 0xdd00c */
    const unsigned char *multiobj_tbl;/* 0xd91a8 */
    const unsigned char *boom_dir_tbl;/* 0x7d8c0 */
    const unsigned char *cos_tbl;     /* *(0x79e48) -> 0xb7a8c, 360 s16 */
    const unsigned char *sin_tbl;     /* *(0x79e4c) -> 0xb77bc, 360 s16 */
    const unsigned char *rh_delay_tbl;/* 0x778bb, 23 s8 (skill - 0x14) */
    const unsigned char *del_delay_tbl;/* 0x778d2, 21 s8 (skill - 0x15) */
    const unsigned char *effect_objs; /* *(0x79d8c) -> 0x130a84, records de 0x2c */

    /* u48: movers con pool. NULL = no-op neutro (sin busqueda de
     * objetivo ni movimiento de unidad). unit_pool = *(GOT 0x7935c)
     * -> 0x1119fc (records de 0x1e0); board = *(GOT 0x79420) ->
     * fieldMap; radio = *(GOT 0x791f8) y golem = *(GOT 0x79200);
     * get_random = getRandom @0x6baf4 (urand + idivmod, valor absoluto
     * del resto), hook para tests. */
    const UnitPoolEnv *pool;          /* units + field_map + listas */
    unsigned char leader_idx;         /* isHeroUnit @0x68d48 */
    const int *range_ptr;             /* radio de busqueda (100 si heroe) */
    const int *range2_ptr;            /* golemCanon: r7 == 0xa / 0xb..0x10 */
    int (*get_random)(int);           /* getRandom(n) = |urand() % n| */

    /* u49: dispatcher updateSkill @0x67bc4. Hooks para los callees
     * aun no portados (createSkillEffect @0x66b5c, setSkillBuff
     * @0x67b18, attackEnemyUsingSkill @0x67418); play ya existe.
     * NULL = no-op neutro. */
    void (*create_skill_effect)(unsigned char *rec, int cnt);
    void (*set_skill_buff)(void *ud, unsigned char *unit, int skill);
    void (*attack_enemy)(void *ud, unsigned char *rec);

    void *ud;
    void (*play)(void *ud, int id, int v);
} SkillFxEnv;

/* Objetos de skill (A3). NULL en el pool = no-op neutro. */
void skill_init_objects(const SkillObjEnv *env);
unsigned char *skill_get_object(const SkillObjEnv *env);
void skill_release_all_objects(const SkillObjEnv *env);
int skill_current_count(const SkillObjEnv *env);
unsigned int *skill_pst_objects(const SkillObjEnv *env);
int skill_check_can_use_map(const SkillObjEnv *env);
void skill_update_all_objects(const SkillObjEnv *env, const SkillFxEnv *fx);

/* makeSkillEffect @0x66cd0 (u46). */
int skill_multi_object_count(const SkillFxEnv *env, int skill);
int skill_moving_index(const unsigned char *tbl, int skill);
int skill_divide_direction(int dir, int count, int idx);
unsigned char *skill_create_object(const SkillFxEnv *env, int x, int y,
                                   int dir, int skill, int caster,
                                   int p6);
void skill_boomerang_init_pos(const SkillFxEnv *env, unsigned char *obj,
                              int dir);
void skill_make_effect(const SkillFxEnv *env, unsigned char *u);

/* Movers de objetos de skill (u47). rec = record de 0x5c del pool.
 * Tablas reales (Ghidra = ELF + 0x10000): dir/pares s8 = *(GOT
 * 0x79490) -> 0x7d8c0 (32 B usados, pares por dir); cos = *(GOT
 * 0x79e48) -> 0xb7a8c y sin = *(GOT 0x79e4c) -> 0xb77bc (360 s16,
 * escala 1024); delays righthand = 0x778bb (23 s8, skill - 0x14) y
 * deletes = 0x778d2 (21 s8, skill - 0x15); effect objects = *(GOT
 * 0x79d8c) -> 0x130a84 (records de 0x2c, dword 8 = ref y 0x24/0x28
 * contador). */
int skill_math_sin(const SkillFxEnv *env, int a);
int skill_math_cos(const SkillFxEnv *env, int a);
const unsigned char *skill_get_effect_object(const SkillFxEnv *env,
                                             int idx);
void skill_free_effect_object(const SkillFxEnv *env, int idx);
void skill_delete_moving_effect_object(const SkillFxEnv *env,
                                       unsigned char *rec);
void skill_update_base_moving_pos(const SkillFxEnv *env,
                                  unsigned char *rec, int speed);
void skill_update_straight_pause_moving_pos(const SkillFxEnv *env,
                                            unsigned char *rec, int delay,
                                            int speed);
void skill_update_righthand_rotation_moving_pos(const SkillFxEnv *env,
                                                unsigned char *rec,
                                                int delay, int speed);
void skill_update_boomerang_pos(const SkillFxEnv *env,
                                unsigned char *rec);
void skill_update_meteor_pos(const SkillFxEnv *env, unsigned char *rec,
                             int delay, int speed);

/* Movers con pool (u48). unidad = pool->units + (u32)rec[8]*0x1e0;
 * busqueda = searchCloseTargetInsideRange @0x5bbe8 con w = h = R y
 * mode 1, R = 100 si unidad heroe (isHeroUnit) o *(GOT 0x791f8) si
 * no. shuffle @0x6bd4a = Fisher-Yates sobre n dwords con j =
 * getRandom(i). Tabla randrot = 8 dwords 0x7d114 {0..7} y contador
 * static 0x11bbe8, ambos dentro de skill.c (como en el binario). */
void skill_shuffle(unsigned int *tbl, int n, int (*get_random)(int));
void skill_update_moving_to_enemy_pos(const SkillFxEnv *env,
                                      unsigned char *rec, int delay);
void skill_update_unit_moving_forward(const SkillFxEnv *env,
                                      unsigned char *rec, int speed);
void skill_update_chase_enemy_pos(const SkillFxEnv *env,
                                  unsigned char *rec, int speed);
void skill_update_random_rotation_moving_pos(const SkillFxEnv *env,
                                             unsigned char *rec, int delay,
                                             int speed);
void skill_update_golem_canon_pos(const SkillFxEnv *env,
                                  unsigned char *rec, int delay);
void skill_update_shuriken_attak_pos(const SkillFxEnv *env,
                                     unsigned char *rec, int delay,
                                     int speed);

/* updateSkill @0x67bc4 (u49): dispatcher del record de skill. Lee
 * delay s16 @skill*0x12+2 y arg u16 @+4 de tbl0x12, fila de 5 B de
 * moving_tbl (skill, delay s8, speed s8, op s8, sound s8), dispara
 * el mover segun op (0..0xa), sincroniza/purga los effect objects de
 * rec+0x34 (count s8 @0x30) y aplica los gates de setSkillBuff
 * (cnt == rec[0x2c] && s16 skill_data @skill*0x1a+4) y
 * attackEnemyUsingSkill (delay/cnt/mod). */
void skill_update_skill(const SkillFxEnv *env, unsigned char *rec);

#endif

/* Buffs de unidad (A3): initBuffStruct @0x7ba6c, updateBuffStruct
 * @0x7ba7a, updateSkillBuff @0x67dd8. Record 0xc: [0] activo,
 * [4] cnt i32, [8] max i32. NULL = no-op neutro. */
void skill_init_buff(unsigned char *b);
void skill_update_buff(unsigned char *b);
void skill_update_buffs(unsigned char *u, void (*delete_pet)(int));

/* useSkill @0x67674 (u45): cast de skill activa. skill_use_tbl =
 * SKILL_DATA (stride 0x1a, kind s16 @+4); pick/gate bytes =
 * *(GOT 0x79a78) -> 0x110a0c y *(GOT 0x79368/0x7936c) ->
 * 0x110f05/0x110f04; make_skill_effect = makeSkillEffect @0x66cd0
 * (u46, NULL = no-op neutro). */
struct BladeEnv;
typedef struct SkillUseEnv {
    const unsigned char *skill_use_tbl;
    unsigned char leader_idx;        /* isHeroUnit @0x68d48 */
    unsigned char *pick_byte;
    unsigned char *gate_byte_a;
    unsigned char *gate_byte_b;
    void *ud;
    void (*set_status)(void *ud, unsigned char *u, int st);
    void (*make_skill_effect)(void *ud, unsigned char *u);
} SkillUseEnv;
int skill_use(const SkillUseEnv *env, const struct BladeEnv *benv,
              unsigned char *u, int skill);
