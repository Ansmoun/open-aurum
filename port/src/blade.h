/* blade.h — habilidades de blade (M2b unidad 4):
 * setBladeSkillEffect @0x68518, getBladeSkillValue @0x684cc,
 * getBladeDataValue @0x6809c (solo caso 2), getSkillDetailDataValue
 * @0x6757c, getActiveSkillDetailDataIndex @0x669b8,
 * getPassiveSkillDetailDataIndex @0x669e0.
 * Tablas GOT (Ghidra = ELF + 0x10000). Los punteros valen desde el
 * fichero (no .bss) y apuntan a datos estaticos del ELF ya extraidos en
 * gamedata.h:
 *   blade_tbl  *(0x895bc) -> BLADE_SUMMON_DATA @0x100418 (6x10 B:
 *                          id s16 @2, tipo u16 @8)
 *   skill_type *(0x895cc) -> SKILL_DATA @0xe339e (98 filas x 0x1a:
 *                          tipo s8 @0, activo s16 @2, pasivo s16 @4)
 *   active     *(0x897f0) -> ACTIVE_SKILL_DETAIL_DATA @0xdd19e (0x3f x 0xe:
 *                          id s16 @0, v3 s16 @6, v2 s16 @8)
 *   passive    *(0x897f8) -> PASSIVE_SKILL_DETAIL_DATA @0xdd0ee (0x23 x 5:
 *                          id s8 @0, v3 s8 @1, v2 s8 @2)
 *   slot       *(0x89c04) -> BLADE_DATA @0x7d434 (18 B: 3 bytes por skill)
 *   rec        *(0x8956c) -> BLADE_DUNGEON_DATA @0xc378e (0x10 B por fila:
 *                          tipo u16 @0xe)
 *   c4         *(0x8958c) -> selectBlade @0x7d808 (1 byte: id de skill para
 *                          la recursion del caso 4)
 *   c6         *(0x899b8) -> CHAR_DATA @0x10049c (stride 0x1a: +4 s16 caso 6,
 *                          +6 s16 caso 7, indexados por blade_tbl id @2)
 * Otras (getters de skill, u33):
 *   moving     *(GOT @0x79bcc) -> MOVING_SKILL_DATA @0xdd00c (26 filas x 5:
 *                          id s8 @0; getMovingSkillIndex @0x66a04)
 *   my_lvl     *(GOT @0x795ec) -> mySkillLevel @0x11c37f (98 B, .bss):
 *                          nivel del jugador por skill id
 *   add_lvl    *(GOT @0x797ec) -> addSkillLevel @0x11c31d (98 B, .bss):
 *                          nivel anadido por skill id
 * Excepciones en .bss (runtime, mejoras de skill; NULL = estado inicial):
 *   lvl        *(0x89550) -> bladeLevel @0x11bc09 (6 bytes, .bss)
 *   bonus      *(0x89590) -> bladePoints @0x11bbf7 (18 bytes, .bss)
 */
#ifndef BLADE_H
#define BLADE_H

#define BLADE_TBL_ROWS 6
#define BLADE_TBL_STRIDE 10
#define BLADE_SKILL_TYPE_STRIDE 0x1a
#define BLADE_ACTIVE_ROWS 0x3f
#define BLADE_ACTIVE_STRIDE 0xe
#define BLADE_PASSIVE_ROWS 0x23
#define BLADE_PASSIVE_STRIDE 5

typedef struct BladeEnv {
    const unsigned char *blade_tbl;
    const unsigned char *skill_type_tbl;
    const unsigned char *active_tbl;
    const unsigned char *passive_tbl;
    const unsigned char *lvl_tbl;
    const unsigned char *slot_tbl;
    const unsigned char *bonus_tbl;
    const unsigned char *rec_tbl;
    const unsigned char *c4_tbl;
    const unsigned char *c6_tbl;
    const unsigned char *moving_skill_tbl;
    const unsigned char *my_skill_lvl_tbl;
    const unsigned char *add_skill_lvl_tbl;
    int unit_count;
    const unsigned char *unit1;
    unsigned char *leader;

    void *ud;
    int (*is_boss)(void *ud, const unsigned char *u);
    int (*enemy_type)(void *ud, const unsigned char *u);
    int (*decide_run)(int rate);
    void (*set_unit_status)(unsigned char *u, int st);
    void (*set_base_weapon_effect)(void *ud, unsigned char *u, int eff);
    void (*set_damage_print)(void *ud, int type, int px, int py, int v);
} BladeEnv;

int blade_get_blade_data_value_lvl(const BladeEnv *env, int idx);
int blade_get_blade_data_value(const BladeEnv *env, int idx, int which);
int blade_get_blade_skill_value(const BladeEnv *env, int idx);
void blade_set_blade_skill_effect(BladeEnv *env, const unsigned char *rec,
                                  unsigned char *target, int p3);
int blade_get_active_skill_detail_index(const BladeEnv *env, int id);
int blade_get_passive_skill_detail_index(const BladeEnv *env, int id);
int blade_get_skill_detail_data_value(const BladeEnv *env, int idx,
                                      int base);
int blade_get_active_skill_require_mp(const BladeEnv *env, int id, int lvl);
int blade_get_active_skill_detail_data_total_counter(const BladeEnv *env,
                                                     int id, int lvl);
int blade_get_moving_skill_index(const BladeEnv *env, int id);
int blade_get_blade_skill(const BladeEnv *env, int type);

#endif
