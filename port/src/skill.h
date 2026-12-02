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

#define SKILL_MISSILE_SLOTS 15
#define SKILL_MISSILE_STRIDE 10

/* Pool de objetos de skill (A3): 50 records de 0x5c; dword 0 del
 * record = indice asignado o -1 si libre. */
#define SKILL_OBJECT_SLOTS 50
#define SKILL_OBJECT_STRIDE 0x5c
#define SKILL_OBJECT_POOL_BYTES 0x11f8

typedef struct SkillObjEnv {
    unsigned char *pool;             /* *(0x89e38) -> 0x1e8b04 */
    unsigned int *counts;            /* *(0x89e3c) -> 0x1e8a3c */
    int *active_count;               /* *(0x89e40) -> 0x1e8a38 */
    unsigned char *flag_byte;        /* *(0x89e44) -> 0x1e8a37 */
    const unsigned char *can_use_map_byte; /* *(0x89afc) -> 0x11018c */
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

/* Objetos de skill (A3). NULL en el pool = no-op neutro. */
void skill_init_objects(const SkillObjEnv *env);
unsigned char *skill_get_object(const SkillObjEnv *env);
void skill_release_all_objects(const SkillObjEnv *env);
int skill_current_count(const SkillObjEnv *env);
unsigned int *skill_pst_objects(const SkillObjEnv *env);
int skill_check_can_use_map(const SkillObjEnv *env);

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
