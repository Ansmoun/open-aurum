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

#include <stdint.h>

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

/* ---- cluster menú blade / skill-info (contract_combate §2, u153;
 * u-BM5.83): checkRegistQuickSlotSkill @0x29974, drawBladeSimpleInfo
 * @0x32810, bladeSimpleInfoKey @0x32c9c, bladeSimpleInfoTouch
 * @0x32d48. GOT base de las 4: 0x79eb4 (verificada insn a insn).
 * u-BM5.84 añade drawSkillSimpleInfo @0x32da4 (contract_combate §3,
 * u154). */
#define BLADE_INFO_QUICKSLOT_ROWS 8
#define BLADE_INFO_QUICKSLOT_STRIDE 0xa
#define BLADE_INFO_NAME_STRIDE 0x40
#define BLADE_INFO_CHAR_NAME_STRIDE 0x39
#define BLADE_INFO_ICON_SRCOFF_BASE 0x276
#define BLADE_INFO_ICON_SRCOFF_STRIDE 0x12
#define BLADE_INFO_SKILL_REC_STRIDE 0x1a
#define BLADE_INFO_SKILL_NAME_STRIDE 0x27
#define BLADE_INFO_SKILL_EXP_STRIDE 0x6b
#define BLADE_INFO_ACTIVE_DETAIL_STRIDE 0xe
#define BLADE_INFO_PASSIVE_DETAIL_STRIDE 5

typedef struct BladeInfoEnv {
    /* globals del original */
    const uint8_t *select_idx;       /* *(0x796f0) -> 0x10ea3e u8 */
    const uint8_t *select_idx2;      /* *(0x796fc) -> 0x10ea3d u8 */
    uint8_t *select_blade;           /* *(0x7958c) -> 0x7d808 u8 */
    const uint8_t *bkey;             /* *(0x79254) -> 0x1066f8 u8 */
    const int *keycode;              /* *(0x79258) -> 0x1066f4 s32 */
    const uint8_t *quickslots;       /* *(0x795c4) -> 0x106f0c .bss
                                      * (filas 0xa: tipo s8 @0, id s16 @2) */
    uint8_t *blade_level;            /* *(0x79550) -> 0x11bc09 (s8 por blade; key fn lo escribe) */
    uint8_t *blade_points;           /* *(0x79590) -> 0x11bbf7 (ACCESO
                                      * stride 4: pts[idx*4], quirk §2.3) */
    const uint8_t *summon_data;      /* *(0x795bc) -> 0x100418 (fila 0xa:
                                      * step u16 @2, skill u16 @8) */
    const uint8_t *skill_data;       /* *(0x795cc) -> 0xe339e (QUIRK §2.2:
                                      * la id del icono se lee de
                                      * SKILL_DATA+0x1a FIJA) */
    const char *blade_name;          /* *(0x79568) -> 0x7d686 (stride 0x40) */
    const char *char_name;           /* *(0x797e0) -> 0x102210 (stride 0x39) */
    const char *blade_skill_name;    /* *(0x797e4) -> 0x7d2b4 (stride 0x40) */
    const char *blade_skill_exp;     /* *(0x797e8) -> 0x7d134 (stride 0x40) */
    const void *const *skill_icon_img; /* *(0x797dc) -> 0x11c5e0 (slots
                                        * de 4 B, idx = id s16) */
    const int32_t *gp_792d4;         /* *(0x792d4) -> 0x11c670 handles
                                      * (+0x8c fondo, +0xc0 pie) */
    const uint8_t *locale;           /* *(0x793e8) -> 0x106978 u8 */
    const int32_t *cx;               /* *(0x79210) -> 0x1ec188 s32 */
    const int32_t *scrheight;        /* *(0x79200) -> 0x1ec18c s32 */
    char *tmp_buffer;                /* *(0x7922c) -> 0x10675c */
    const uint8_t *add_skill_lvl;    /* *(0x797ec) -> 0x11c31d (u8 por
                                      * skill; leido ldrsb) */
    const uint8_t *my_skill_lvl;     /* *(0x795ec) -> 0x11c37f (u8 por
                                      * skill; leido ldrsb) */
    const uint8_t *active_detail;    /* *(0x797f0) -> 0xdd19e (fila por
                                      * detailIdx, stride 0xe; s16 @2,
                                      * @4, @6, @8, @0xa, @0xc) */
    const uint8_t *passive_detail;   /* *(0x797f8) -> 0xdd0ee (fila por
                                      * detailIdx, stride 5; s8 @1..@4) */
    const char *skill_korean_name;   /* *(0x79790) -> 0xe24b0 (stride
                                      * 0x27) */
    const char *skill_front_exp;     /* *(0x797f4) -> 0xdfbba (stride
                                      * 0x6b) */
    const void *const *unit_index0;  /* *(0x79318) -> 0x11181c: celda
                                      * con ptr a raiz de unidades;
                                      * heroVal = *(s16*)(*cell + 0x90) */
    const uint8_t *locale2;          /* *(0x79de8) -> 0x1d6414 (byte
                                      * bajo; ERRATA u-BM5.84: los
                                      * checks de locale de §3 leen
                                      * esta var, no game_locale
                                      * 0x793e8) */

    void *ud;
    int (*get_blade_data_value)(int idx, int which);   /* @0x5809c */
    int (*get_blade_skill_value)(int idx);             /* @0x584cc */
    void (*gl_set_font_type)(int v);                   /* @0x6c278 */
    void (*grp_draw_image)(const void *img, int x, int y, int a, int b);
                                                       /* @0x6964a */
    void (*grp_draw_sub_image)(int x, int y, int w, int h,
                               const void *img, int srcoff, int a,
                               int b, int c);          /* @0x69618 */
    void (*grp_set_color)(int color);                  /* @0x69228 */
    void (*draw_simple_text)(const char *txt, int x, int y, int color,
                             int align_, int f, int shadow);
                                                       /* @0x622ac */
    void (*draw_thick_string)(const char *s, int x, int y, int f);
                                                       /* @0x61e82 */
    const char *(*get_localized_string)(const char *key); /* @0x1cc74 */
    void (*set_popup_type)(int type);                  /* @0x29e14 */
    void (*play)(int id, int flag);                    /* @0x58a20 */
    const int *(*get_touch_event)(void);               /* @0x22e24 */
    int (*ready_touch_press)(void);                    /* @0x22d60 */
    int (*close_point_to_rect)(int x, int y, int rx, int ry, int w,
                               int h);                 /* @0x22fac */
    void (*draw_button_info_window2)(int x, int y, int a); /* @0x29cf0 */
    void (*gl_draw_string)(const char *s, int x, int y, int align_);
                                                       /* @0x6c414 */
    int (*get_active_skill_detail_index)(int id);      /* @0x569b8 */
    int (*get_passive_skill_detail_index)(int id);     /* @0x569e0 */
} BladeInfoEnv;

int blade_info_check_regist_quickslot_skill(const BladeInfoEnv *env,
                                            int skill_id);
void blade_info_draw_blade_simple_info(BladeInfoEnv *env);
void blade_info_blade_simple_info_key(BladeInfoEnv *env);
void blade_info_blade_simple_info_touch(BladeInfoEnv *env);
void blade_info_draw_skill_simple_info(BladeInfoEnv *env, int x, int y,
                                       int skill_idx);

#endif
