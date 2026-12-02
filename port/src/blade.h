/* blade.h — habilidades de blade (M2b unidad 4):
 * setBladeSkillEffect @0x68518, getBladeSkillValue @0x684cc,
 * getBladeDataValue @0x6809c (solo caso 2), getSkillDetailDataValue
 * @0x6757c, getActiveSkillDetailDataIndex @0x669b8,
 * getPassiveSkillDetailDataIndex @0x669e0.
 * Tablas GOT (Ghidra = ELF + 0x10000), pobladas en runtime:
 *   blade_tbl  *(0x895bc)  6 filas x 10 B: id s16 @2, tipo u16 @8
 *   skill_type *(0x895cc)  tipo s8 @ idx*0x1a
 *   active     *(0x897f0)  filas 0xe: id s16 @0, v3 s16 @6, v2 s16 @8
 *   passive    *(0x897f8)  filas 5: id s8 @0, v3 s8 @1, v2 s8 @2
 *   lvl        *(0x89550)  nivel s8 por skill
 *   slot       *(0x89c04)  3 bytes por skill (tipo de ranura)
 *   bonus      *(0x89590)  3 bytes por skill (bonus)
 *   rec        *(0x8956c)  registro (0x14*idx + lvl - 1), 0x10 B: tipo u16 @0xe
 *   c4         *(0x8958c)  byte 0 = id de skill para el caso 4 (recursion)
 *   c6         *(0x899b8)  sub-registros stride 0x1a: +4 s16 (caso 6),
 *                          +6 s16 (caso 7), indexados por blade_tbl id @2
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

#endif
