/* combat.h — combate núcleo melee (M2a): normalHitUnit @0x61634 y su órbita
 * (pdc Ghidra; ELF = Ghidra - 0x10000; base de slots GOT = 0x89eb4).
 *
 * Funciones originales portadas:
 *   elementDamage @0x575e0, withinRange @0x57ad8, closeUnitBetweenPoint
 *   @0x57cfc, closeUnitBetween @0x57b52, setHitNewPos @0x673e8,
 *   getTargetDirectionU @0x70d3c, isBoss @0x57778, canBossDamage @0x57734,
 *   checkActivatedSkillBuff @0x677ec, getUnitUseBuffIndex @0x66a54,
 *   getUnitAffectedBuffIndex @0x66a84, decideRunByRandomRate @0x7bb80,
 *   searchCloseTarget @0x5bb3c, searchCloseTargetInsideRange @0x5bbe8,
 *   setUnitAttackDirection @0x5bd34,
 *   searchSwordUnitAttack @0x5bef0, hitSwordAttack @0x63f04,
 *   normalHitUnit @0x61634, addHit @0x6afa4, addKill @0x6af28,
 *   ACTION_ATTACK_commonAct @0x64070, isHeroUnit @0x68d48,
 *   setUnitDirection @0x68de8. Contrato: docs/contract_combat.md.
 *
 * Globals del motor (slots sobre la base 0x89eb4, todos runtime salvo los
 * anotados): el original guarda PUNTEROS; el port modela los valores como
 * campos directos (divergencia documentada). Tablas que M2a deja en NULL
 * se comportan neutras, igual que el binario con los slots a 0.
 *
 * Tipos de unidad (u16 @0xa6): 0 = party (líder + miembros), 1 = enemigo,
 * 2 = NPC. isHeroUnit = "es la unidad líder" (compara byte u[0]).
 *
 * RNG: getRandom @0x7baf4 es nondeterminista (hallazgos 20.3) -> hook
 * rand_less(n) con contrato [0, n). decideRunByRandomRate consume SIEMPRE
 * una llamada rand_less(10000) antes de decidir (fiel al asm 0x6bb80).
 */
#ifndef COMBAT_H
#define COMBAT_H

struct SkillEnv;
struct BladeEnv;

#include "unitpool.h"

#define COMBAT_INIT_RANGE2 0xf4240   /* DAT_0005bd30: cota de búsqueda */

typedef struct CombatEnv {
    const UnitPoolEnv *pool;         /* units (stride 0x1e0) + listas */

    /* --- globals runtime modelados como valores --- */
    unsigned char leader_idx;        /* **(0x89318): byte u[0] del líder */
    int leader_count;                /* **(0x89320): 0 en fichero; >0 corta
                                      * normalHitUnit tras print 7 (asm
                                      * 0x516d2 -> 0x524de -> epilogo) */
    unsigned char attack_dir_gate;   /* **(0x89354): 0 en fichero -> setUnitAttackDirection no-op */
    unsigned char sword_queue_byte;  /* **(0x89370): searchSwordUnitAttack lo pone a 0 */
    int sword_active;                /* **(0x89a70): searchSwordUnitAttack lo pone a 1 */
    short weapon_combo_short;        /* **(0x899a8): -1 = sin arma; >=0 abre la rama líder (M2b) */
    signed char combo_hero_idx;      /* **(0x899a4 / 0x8927c): héroe del combo (s8) */
    unsigned char combo_idx;         /* **(0x894a4): índice de combo (solo M2b) */
    unsigned char stat_pair_mode;    /* byte *(0x89b48): 0 = stats físicos 0x34/0x38,
                                      * !=0 = modo 1 0x3c/0x40 (varianza M2b) */
    unsigned short combo_counter;    /* u16 (0x89c48) */
    unsigned char combo_byte;        /* (0x89c4c) */
    short max_combo;                 /* s16 (0x89c50) */
    int combo_max_tbl[4];            /* (0x8926c): max combo por héroe */
    int kill_count_tbl[4];           /* (0x89268): kills por héroe (addKill) */
    unsigned char combo_flag_f;      /* (0x89c54) */
    unsigned char combo_flag_10;     /* (0x89c58) */
    unsigned int hit_cur;            /* (0x89250) */
    unsigned int hit_last;           /* (0x89c5c) */
    unsigned short kill_streak;      /* u16 (0x89c38), init 1 */
    unsigned int kill_prev;          /* (0x89c34) */
    unsigned char kill_flag_f;       /* (0x89c3c) */
    unsigned char kill_flag_10;      /* (0x89c44) */

    /* --- tablas runtime (NULL = comportamiento neutro M2a) --- */
    const unsigned char *combo_unit;         /* (0x895c0): unidad para kind
                                              * de combo (s16@0x13e) y kind de
                                              * esquiva (s16@0x1a8) */
    const unsigned char *tbl9;               /* (0x892e0): 9 bytes por kind */
    const unsigned char *skill_use_tbl;      /* (0x895cc): stride 0x1a, 0x62
                                              * records; short@+4 = kind */
    const signed char *buff_index_tbl;       /* (0x878b4): 7 bytes (0x37..0x3d) */
    const unsigned char *cur_map_id_ptr;     /* (0x89324): ptr al short id
                                              * del mapa actual (NO es de arma:
                                              * hitSwordAttack @0x63f04 lo usa
                                              * como indice de MAP_DATA) */
    const unsigned char *map_data_tbl;       /* (0x89508): MAP_DATA, records
                                              * 0x24; short@+0 = tipo de MAPA
                                              * (6 = espada instakill) */
    const unsigned char *boss_damage_status; /* (0x899a0): 4 status que
                                              * bloquean daño a boss */
    const unsigned char *char_data;          /* (0x899b8): CHAR_DATA @ELF 0x10049c */
    const unsigned char *dir_tbl;            /* (0x89490): tabla dir de golpe
                                              * (2 bytes por dir), runtime */
    const signed char *enemy_skill_detail_base; /* *(int*)0x897ec: base s8
                                      * por skill (ruta enemiga de
                                      * attackEnemyInCircle/Rect) */
    const signed char *enemy_skill_detail_add;  /* *(int*)0x895ec: add s8
                                      * por skill (se suma al base) */
    const unsigned char *skill_tbl0x12;         /* (0x89bf8): records de
                                      * 0x12 por skill: s16@+6 mult de
                                      * dir_tbl, u8@+8 shape, s16@+0xa w,
                                      * s16@+0xc h, u16@+0xe modo,
                                      * s16@+0x10 fly (attackEnemyUsingSkill) */

    /* --- createAttackEffect @0x32fec (tablas rodata, neutras a 0) --- */
    const unsigned char *attack_effect_tbl;    /* *(int*)0x89444: s8 por
                                      * (row*0x29+i); < 0 = terminador */
    const unsigned char *attack_effect_id_tbl; /* *(int*)0x89448: s16 id
                                      * de efecto por (row*0x52+i*2) */
    const unsigned char *attack_effect_kind_tbl; /* *(int*)0x8944c: s8
                                      * kind (2 -> 1; dir 4 -> 0) */

    /* --- M2b: combo de arma del lider (slots resueltos sobre la base
     * GOT 0x89eb4; el original guarda PUNTEROS a bytes/tablas escritos en
     * runtime por el init del party; el port modela los escalares como
     * campos directos y las tablas como punteros NULL-ables, neutras a 0,
     * misma convencion M2a). Addrs = slot Ghidra del puntero. */
    unsigned char *leader_unit;      /* *(int*)P, P = *(int*)0x89318:
                                      * unidad lider (updateCombo/setCombo
                                      * escriben s16@0xac y leen dir) */
    const unsigned char *combo_action_tbl; /* *(int*)0x89b9c: accion de combo
                                      * byte = tbl[(cidx*5 + hero)*0x58 + wcs] */
    unsigned char combo_action_byte; /* *(int*)0x894c8: accion actual */
    unsigned char sword_trace_flag;  /* *(int*)0x89ba0: traza activa */
    signed char sword_trace_dir;     /* *(int*)0x89ba4: dir de la traza */
    unsigned char sword_trace_cnt;   /* *(int*)0x89bac: n puntos (cap 10) */
    unsigned short sword_trace_x[10];/* *(int*)0x89ba8: px por punto */
    unsigned short sword_trace_y[10];/* *(int*)0x89bb0: py por punto */
    unsigned char combo_state_byte;  /* *(int*)0x89368: 8 = golpe en curso */
    unsigned char combo_state2_byte; /* *(int*)0x8936c: 8 en key especial */
    unsigned char combo_gate_89a6c;  /* *(int*)0x89a6c */
    unsigned char combo_delay_byte;  /* *(int*)0x89a5c: cadencia (escrita
                                      * por setCombo; gate de updateCombo) */
    unsigned char combo_next_type_byte; /* *(int*)0x89a54: proximo tipo */
    unsigned char combo_flag_89a64;  /* *(int*)0x89a64 */
    unsigned char combo_flag_89a60;  /* *(int*)0x89a60 */
    unsigned char combo_special_gate;/* *(int*)0x89440 (rama hero==2) */
    unsigned char combo_key_gate;    /* *(int*)0x8940c (s8 > 0 en key) */
    signed char combo_want_dir;      /* *(int*)0x89a68 (s8, key especial) */
    signed char combo_hero2;         /* *(int*)0x894a8 (s8, getNextComboType) */
    unsigned char combo_cursor;      /* *(int*)0x89a48 */
    unsigned char *combo_hero_tbl;   /* *(int*)0x89a40: por hero idx
                                      * (>=0x80 = tecla disponible) */
    unsigned char *combo_tbl_a;      /* *(int*)0x89a50: costes/limites
                                      * (setCombo columna hero stride 5;
                                      * getNext fila hero*5+j) */
    unsigned char *combo_tbl_b;      /* *(int*)0x89a58: fila (hero*5+cidx)*10 */
    unsigned char *combo_tbl_c;      /* *(int*)0x89a44: estado por wcs */
    unsigned char *combo_tbl_d;      /* *(int*)0x89a4c: fila (hero*5+wcs)*0x14 */
    const unsigned char *col_map_base; /* *(int*)0x89420: struct compartido;
                                      * bytes de colision +x*0x33+y+0x472c */
    struct SkillEnv *skill;          /* putMissile @0x5b4f8 (M2b unidad 3) */

    /* --- u-BM5.79: buffs de skill (contract_combate §7.3-7.5, §10.2,
     * §10.5-10.6, §11). Slots ELF 0x79c00/0x797dc; scroll = board
     * +0x519e/+0x51a0 (los escribe camera_tick; el wiring los copia). */
    const unsigned int *skill_icon_pos_tbl; /* *(int*)0x89c00: 22 u32 =
                                      * skill idx con icono de buff, en
                                      * orden de dibujo (u160) */
    const void *skill_icon_img;      /* *(int*)0x897dc: base del array de
                                      * imagenes; handle = *(u32*)(base+8) */
    int field_scroll_x;              /* board+0x519e (u160) */
    int field_scroll_y;              /* board+0x51a0 (u160) */

    /* --- M2b unidad 2: hitWeaponAttack @0x6340c --- */
    const unsigned char *combo_hit_tbl; /* *(int*)0x89b70: accion =
                                      * tbl[(cidx*5+hero)*0x58 + wcs] */
    const unsigned char *combo_area_tbl[5]; /* tablas de area por hero
                                      * (records: 0/1/3/4 = s8[7] en
                                      * 0x89b4c/0x89b50/0x89b54/0x89b58,
                                      * index next*7; 2 = s16 stride 0xe
                                      * en 0x89b74, index next*0xe) */
    unsigned int combo_89b78;        /* *(int*)0x89b78: la rama s16
                                      * escribe 0x1081 */

    /* --- u44: skillHitUnit @0x62818 (globals runtime; el original
     * guarda PUNTEROS, el port modela escalares como campos y pools/
     * tablas como punteros NULL-ables, neutros a 0). */
    short skill_party_stat;          /* *(s16)*(0x897c0) -> 0x11c57e:
                                      * stat del heroe del scaling 0x53 */
    int skill_miss_gate;             /* *(int)*(0x89320) -> 0x11bba8:
                                      * > 0 = fallo fijo (print 7) */
    const unsigned char *dmg_kind_byte; /* *(int*)0x8927c -> 0x110a20:
                                      * byte kind del ultimo objetivo
                                      * (indexa max_dmg_tbl, s8) */
    int *max_dmg_tbl;                /* *(int*)0x89270 -> 0x10ee20:
                                      * max dano por kind (int[4] via *4) */
    unsigned char *skill_pick_byte;  /* *(int*)0x8938c -> 0x110a39:
                                      * unidad elegida por el heroe
                                      * (se escribe u[0] del objetivo) */
    unsigned char *skill_gate_byte;  /* *(int*)0x89390 -> 0x110a38:
                                      * se escribe 0x14 si pick < 0x80 */
    const unsigned char *roster_units; /* *(int*)0x8935c -> 0x1119fc:
                                      * pool para el look del tail
                                      * (records 0x1e0, status @0x96) */
    unsigned int enemy_target_range2; /* *(int)*(0x89b64) -> 0x7cd78
                                      * (estatico 0x3e04): rango^2 de
                                      * searchAndSetEnemyTarget */

    /* --- hooks (NULL = no-op) --- */
    int (*rand_less)(int n);                 /* getRandom: [0, n) */
    void (*set_damage_print)(void *ud, int type, int px, int py, int value);
    void (*put_event)(void *ud, int p1, int p2, int p3, int p4);
    void (*set_game_status)(void *ud, int st);
    void (*get_reward)(void *ud, unsigned char *target);       /* M2d */
    void (*set_shake)(void *ud, int a, int b); /* setShake @0x58124 */
    void (*fly_to_the_moon)(void *ud, unsigned char *attacker,
                            unsigned char *target, int arg); /* @0x5778c */
    int (*shoot_grenade)(void *ud, unsigned char *target, int arg);
                                      /* shootGrenade @0x5ba0c; 0 = fallo */
    void (*set_blade_skill_effect)(void *ud, unsigned char *attacker,
                                   unsigned char *target, int dmg); /* skills */
    void (*set_status)(void *ud, unsigned char *u, int st);    /* setUnitStatus */
    void (*delete_unit)(void *ud, int type, int idx);          /* deleteUnit */
    void (*particle)(void *ud, int px, int py, int a, int type, int flag);
    void (*play_sound)(void *ud, int id);    /* play(id, 0) @0x68a20 (SFX) */
    int (*search_enemy_target)(void *ud, unsigned char *u, int mode,
                               unsigned int range2); /* @0x47b80 */
    int (*effect_total_frame)(void *ud, int type);  /* getEffectTotalFrame
                                      * @0x76b58 (A5, deuda) */
    void (*create_effect_object)(void *ud, int px, int py, int a, int dir,
                                 int type, int frames); /* @0x76c64 (A5) */
    void (*grp_draw_sub_image)(void *ud, int x, int y, int w, int h,
                               const void *img, int sx, int sy, int a8);
                                      /* GRP_DrawSubImage @0x79618 (u160;
                                       * NULL = no se emite la llamada) */

    void *ud;
    void *status_ud;                 /* ud del hook set_status */
} CombatEnv;

/* elementDamage @0x575e0: suma de los 4 pares max(e + e*r/-300, 0)
 * (divisor DAT_00057660 = -300; clamp con x & ~(x>>31)). */
int combat_element_damage(int e1, int e2, int e3, int e4,
                          short r1, short r2, short r3, short r4);

/* withinRange @0x57ad8: (x1-x2)^2 + (y1-y2)^2. */
int combat_within_range(int x1, int y1, int x2, int y2);

/* hitElementDamage @0x57664 (ELF 0x47664). */
int combat_hit_element_damage(int a, int b, int c, int d, int elem);

/* set/getWeaponEffectDataIndex @0x76d50/0x76d60 (ELF 0x66d50/0x66d60). */
void combat_set_weapon_effect_data_index(unsigned int *slot, int v);
int combat_get_weapon_effect_data_index(const unsigned int *slot);

/* setWeaponDamageEffect @0x58d38 (ELF 0x48d38): particula de impacto de
 * arma + setShake segun el bit de grupo de effbit_tbl[eff*9]; elem = 0
 * auto-detecta el stat dominante (ver detalle en combat.c). */
void combat_set_weapon_damage_effect(const CombatEnv *env,
                                     const unsigned char *stats,
                                     const unsigned char *fx,
                                     const unsigned short *wtype_tbl,
                                     const unsigned char *effbit_tbl,
                                     int kind, int elem);

/* closeUnitBetweenPoint @0x57cfc: 1 si (ux,uy) cae dentro de la caja
 * (px,py,w,h) (replica literal del truco de signo del original). */
unsigned combat_close_unit_between_point(int px, int py, int w, int h,
                                         int ux, int uy);

/* closeUnitBetween @0x57b52: distancia^2 entre dos unidades (0x92/0x94). */
int combat_close_unit_between(const unsigned char *a, const unsigned char *b);

/* closeUnitBetweenO @0x57b22 / closeUnitBetweenUP @0x57cd0 (contract_combate
 * §12.3/§12.4, u540): 1 si radio^2 >= (u[0x92]-x)^2 + (u[0x94]-y)^2 (truco
 * adcs del original: carry de cmp rad2,d2 + bits de signo). Cuerpos
 * IDENTICOS byte a byte en el binario (duplicado/alias historico, §12.4):
 * una sola implementacion con dos simbolos. */
unsigned combat_close_unit_between_o(const unsigned char *u, int x, int y,
                                     int radius);
unsigned combat_close_unit_between_up(const unsigned char *u, int x, int y,
                                      int radius);


/* Clúster imágenes de combate (contract_combate §6.1-6.3, u541):
 * freeCombatEffectImgs @0x604d0 (17 entradas step 4 sobre
 * *(GOT 0x79968) = 0x11c62c: GL_DestroyTexture 0x6cc84 + entrada = 0;
 * anchors verificados con bytes crudos: lit @0x604fc base 0x604dc ->
 * 0x79968, lit @0x60500 base 0x604f8 -> 0x79458), freeSkillIconImgs
 * @0x60638 (3 entradas sobre *(GOT 0x797dc) = 0x11c5e0) y
 * loadSkillIconImgs @0x605f4 (i 0..2: si slot vacio, sprintf(tmpBuffer,
 * "res/img/skillicon/skillicon_%d.png" @0x773b3, i) + createImage
 * 0x60280(&slot, tmpBuffer)). Ambos frees terminan con
 * *g_nFreeMemory (0x10670c, via slot 0x79458) = 0. */
typedef struct CombatImgEnv {
    void **combat_effect_img;   /* *(GOT 0x79968) */
    void **skill_icon_img;      /* *(GOT 0x797dc) */
    unsigned int *free_memory;  /* *(GOT 0x79458) -> 0x10670c */
    char *tmp_buffer;           /* *(GOT 0x7922c) */
    const char *skillicon_fmt;  /* rodata 0x773b3 */

    void (*gl_destroy_texture)(void *tex);              /* 0x6cc84 */
    void (*create_image)(void **out, const char *path); /* 0x60280 */
} CombatImgEnv;

void combat_free_effect_imgs(const CombatImgEnv *env);
void combat_free_skill_icon_imgs(const CombatImgEnv *env);
void combat_load_skill_icon_imgs(const CombatImgEnv *env);

/* setHitNewPos @0x673e8: dirs 2/6 intercambian w/h; luego centra la caja. */
void combat_set_hit_new_pos(int *x, int *y, int *w, int *h, int dir);

/* getTargetDirectionU @0x70d3c: 0 down / 2 left / 4 up / 6 right por
 * dominancia de |dx| vs |dy| (empate -> dx). */
int combat_get_target_direction_u(const unsigned char *a, const unsigned char *b);

/* isBoss @0x57778: kind byte @0x12 == 6. */
int combat_is_boss(const unsigned char *u);

/* canBossDamage @0x57734: no-boss -> 1; boss -> status @0x96 fuera de la
 * tabla de 4 (NULL = tabla vacia -> 1). */
int combat_can_boss_damage(const CombatEnv *env, const unsigned char *u);

/* isHeroUnit @0x68d48: u[0] == byte del líder. */
int combat_is_hero_unit(const CombatEnv *env, const unsigned char *u);

/* setUnitDirection @0x68de8: u[0x97] = dir. */
void combat_set_unit_direction(unsigned char *u, int dir);

/* getUnitUseBuffIndex @0x66a54: cuenta records con short@+4 == kind antes
 * del record `skill` (stride 0x1a, 0x62 records); -1 si no esta. */
int combat_get_unit_use_buff_index(const CombatEnv *env, int kind, int skill);

/* checkActivatedSkillBuff @0x677ec: kind = tbl[skill*0x1a+4]; 1 -> u[0x160+
 * idx*0xc], 2 -> u[0xdc+idx*0xc]; tabla NULL -> 0. */
int combat_check_activated_skill_buff(const CombatEnv *env,
                                      const unsigned char *u, int skill);

/* getUnitAffectedBuffIndex @0x66a84: skill 0x37..0x3d -> byte de la tabla
 * de 7; tabla NULL -> -1. */
int combat_get_unit_affected_buff_index(const CombatEnv *env, int skill);

/* decideRunByRandomRate @0x7bb80: consume rand_less(10000) SIEMPRE;
 * n <= 0 -> 0; n >= 0x65 -> 1; 100%n == 0 -> v % (100/n) == 0;
 * si no -> (v % 100) < n. */
int combat_decide_run_by_random_rate(const CombatEnv *env, int n);

/* searchCloseTargetInsideRange @0x5bbe8: mejor objetivo dentro de la caja
 * (modo 0: closeUnitBetweenPoint + withinRange < 0xf4240) o del radio w
 * (modo 1: withinRange <= w*w). Lista contraria al tipo del atacante
 * (tipo 0 -> enemigos +0xa0/counts[1]; tipo 1 -> nuestros +0/counts[0]);
 * filtro u[0] < 0x80 && u[0x96] != 4. Devuelve units + idx*0x1e0 o 0. */
unsigned char *combat_search_close_target(const CombatEnv *env,
                                          const unsigned char *origin);
unsigned char *combat_search_close_target_inside_range(const CombatEnv *env,
                                                       const unsigned char *attacker,
                                                       int px, int py, int w, int h,
                                                       int mode);

/* setUnitAttackDirection @0x5bd34: con gate 0 (fichero) o sin dir_tbl es
 * no-op; si no, caja de golpe desde dir_tbl, busqueda modo 0 y respaldo
 * modo 1 con el rango de CHAR_DATA[charIdx*0x1a+4]. */
void combat_set_unit_attack_direction(CombatEnv *env, unsigned char *u);

/* searchSwordUnitAttack @0x5bef0: dirección + status 2 + setCombo + cola. */
void combat_search_sword_unit_attack(CombatEnv *env, unsigned char *u);

/* attackEnemyInRect @0x632e0 / attackEnemyInCircle @0x631bc: ataque en
 * área sobre la lista del pool según a6 (1 -> base/counts[0], detail 1;
 * resto -> +0xa0/counts[1], detail = (s8)base[skill] + (s8)add[skill]
 * con skill >= 0). Filtro: u[0] < 0x80 y status != 4. skill < 0 ->
 * normalHitUnit; skill >= 0 -> skillHitUnit (benv NULL solo válido con
 * los gates de skillHitUnit de lado); siempre flyMeToTheMoon. */
void combat_attack_enemy_in_rect(CombatEnv *env, const struct BladeEnv *benv,
                                 unsigned char *attacker, int x, int y,
                                 int w, int h, int fly, int skill);
void combat_attack_enemy_in_circle(CombatEnv *env, const struct BladeEnv *benv,
                                   unsigned char *attacker, int x, int y,
                                   int radius, int fly, int skill);

/* attackEnemyUsingSkill @0x67418: peticion de ataque por skill (req +4
 * skill, +8 idx del pool 0x8935c, +0xc dir byte, +0x20 px, +0x24 py).
 * record = skill_tbl0x12 + skill*0x12. detail = 1; si el atacante es
 * heroe: (s8)((u8)base[skill] + (u8)add[skill]) (0x897ec/0x895ec).
 * mult != 0 -> px += mult * (s8)dir_tbl[dir*2]; py += mult *
 * (s8)dir_tbl[dir*2 + 1]. shape 0 -> setHitNewPos(&px,&py,&w,&h,dir).
 * modo 0 -> searchCloseTargetInsideRange(unit, px, py, w, h, (s8)shape);
 * target != 0 -> skillHitUnit(unit, skill, detail, target) +
 * flyMeToTheMoon(unit, target, fly). modo 1 -> shape 0 =
 * attackEnemyInRect(unit, px, py, w, h, fly, skill); shape 1 =
 * attackEnemyInCircle(unit, px, py, r=w, fly, skill); resto = nada. */
void combat_attack_enemy_using_skill(CombatEnv *env,
                                     const struct BladeEnv *benv,
                                     const unsigned char *req);

/* createAttackEffect @0x32fec: recorre 0x29 entradas de la fila row
 * (cidx*5+hero); byte < 0 = terminador; byte == match (wcs) -> efecto
 * via hooks getEffectTotalFrame + createEffectObject (px/py del record;
 * kind 2 -> 1, kind != 2 y dir 4 -> 0, resto kind). */
void combat_create_attack_effect(CombatEnv *env, unsigned char *u,
                                 int row, int match);

/* hitSwordAttack @0x63f04: normalHitUnit sobre la lista contraria dentro
 * del rango^2 (u32 @0x14); rama de mapa tipo 6 (espada instakill sobre el
 * objetivo marcado) solo con cur_map_id_ptr (0x89324) + map_data_tbl
 * (0x89508). */
void combat_hit_sword_attack(CombatEnv *env, unsigned char *attacker);

/* normalHitUnit @0x61634: núcleo melee completo (gates, esquiva, puntería,
 * stats/defensa/crítico/elementos, hp, prints, muerte, flinch). Devuelve 0
 * en las salidas tempranas (el original devuelve 1; los llamadores lo
 * ignoran). Las skills con tabla NULL saltan naturalmente. */
int combat_normal_hit_unit(CombatEnv *env, unsigned char *attacker,
                           unsigned char *target);

/* addHit @0x6afa4: contador de combo + byte 6 + max por héroe + sync.
 * NO cableado dentro de normalHitUnit en M2a (su ruta real pasa por la
 * varianza de arma M2b); se llama como función independiente. */
void combat_add_hit(CombatEnv *env);

/* addKill @0x6af28: kill count por héroe + racha (updateCashDungeonMonster
 * TotalCount queda como deuda M2d). */
void combat_add_kill(CombatEnv *env);

/* ACTION_ATTACK_commonAct @0x64070: rama líder (combo/arma) es M2b y con
 * weapon_combo_short < 0 es no-op fiel; rama no-líder: objetivo u16@0xa0/
 * 0xa2, attackType de CHAR_DATA[charIdx*0x1a+2] (1 = putMissile, deuda),
 * resto hitSwordAttack; timer u16@0xae y status 0. */
void combat_action_attack_common_act(CombatEnv *env, unsigned char *u);

/* setCombo @0x5b76c: reinicia s16@0xac del lider, suma costes de
 * combo_tbl_a (columna hero, stride 5), pide el proximo tipo a
 * getNextComboType @0x5b6f0 y escribe la cadencia: combo_delay_byte
 * (0x89a5c) = suma inclusiva de combo_tbl_b, s16@0xac y weapon_combo_short
 * (0x899a8) = (s8)suma exclusiva. Con combo_hero_idx < 0 o tablas NULL es
 * no-op (neutro). */
void combat_set_combo(CombatEnv *env);

/* resetCombo @0x5b980: combo_tbl_c[0] = 0, combo_next_type_byte = 0xff,
 * weapon_combo_short = -1, combo_hero_tbl[hero] = 0xff,
 * combo_flag_89a60 = 0. Con combo_hero_idx < 0 no hace nada. */
void combat_reset_combo(CombatEnv *env);

/* updateCombo @0x5be14: maquina de frames del combo del lider (combo_state
 * 8 o gate 0x89a6c), consume la cadencia (s16@0xac vs combo_delay_byte),
 * setUnitAttackDirection, rama por bit de combo_hero_idx (0x1b vs bit 2)
 * y setCombo / setUnitStatus(0). Lider NULL = no-op (el original
 * desreferencia; el port es neutro). */
void combat_update_combo(CombatEnv *env);

/* checkSpecialComboKey @0x5b87c: teclas especiales por hero idx
 * (jumptable @0x5b8a8 = [0x17,0x17,0x03,0x17,0x17]: casos {0,1,3,4} ->
 * 0x5b8d6, caso 2 -> 0x5b8ae; tabla de casos @0x8786c = 1,3,5,7).
 * Requiere combo_hero_tbl[idx] >= 0x80. */
void combat_check_special_combo_key(CombatEnv *env);

/* moveMapSword @0x6a1c0: paso de la espada en el suelo: pre-chequeo del
 * medio paso (dir_tbl * 0x12 px) contra la colision del board
 * (checkPositionMoveO @0x33728) y paso completo step*(dx,dy) con moveMapP
 * @0x6a12c. Sin dir_tbl o board es no-op. */
void combat_move_map_sword(CombatEnv *env, unsigned char *u, int dir,
                           int step);

/* checkPositionMoveO @0x33728 (copia local sobre env->pool): 1 = la celda
 * (tx,ty) admite a la unidad idx; margen de borde interior para enemigos
 * con ocupante de bit7 claro; bloquea ocupante distinto de uno mismo que
 * no sea NPC (salvo flag5). */
int combat_check_position_move_o(const CombatEnv *env, int tx, int ty,
                                 int unit_idx, unsigned char flag5);

/* moveMapP @0x6a12c: libera la celda actual del board, aplica (dx,dy) a
 * px/py (s16) y ocupa la nueva; devuelve 1 si cambio de tile. */
int combat_move_map_p(CombatEnv *env, unsigned char *u, int dx, int dy,
                      unsigned char flag5);

/* skillHitUnit @0x62818 (ELF 0x52818): dano de skill activa unidad a
 * unidad. skill = id de skill (indice de skill_use_tbl para el SFX y de
 * getSkillDetailDataValue), detail_base = 3er arg de la misma. Requiere
 * BladeEnv (detalles de skill 0x2d..0x53, my/add lvl, getBladeSkill(4)).
 * Contrato completo en docs/contract_combat.md 12.11. */
void combat_skill_hit_unit(CombatEnv *env, const struct BladeEnv *benv,
                           unsigned char *attacker, int skill,
                           int detail_base, unsigned char *target);

/* hitWeaponAttack @0x6340c: golpe de arma del lider. Gate wcs >= 0 y
 * tabla de accion (0x89b70) no NULL; accion = tbl[(cidx*5+hero)*0x58 +
 * wcs] (bit7 = sin golpe); action 2 = setShake(2|4) por hero (hero 2
 * sale sin shake); action 0/1 = mode-byte 0x89b48 (stat_pair_mode),
 * record de area por hero (tbl 0x89b4c/50/74/54/58 index (s8)next):
 * [0] shape (0 = rect + setHitNewPos, 1 = circle), [1] modo (0 = busqueda
 * + normalHitUnit + flyMeToTheMoon, 2 en cidx == grenade), [2] multiplicador
 * de dir_tbl sobre px/py, [3]/[4] w/h, [6] arg de fly; SFX play(0xd/0xe/0xf)
 * por hero (0/3, 1/4, 2). Tablas NULL = neutro. */
void combat_hit_weapon_attack(CombatEnv *env);

/* drawCriticalPrint @0x48c50 (u544, contract_combate §5.2): records de
 * 0xc de criticalPrint (0x110024 via GOT 0x79970, 10 entradas, fin
 * +0x78). Hooks de handles crudos (patron DropDrawEnv u538). */
typedef struct CombatPrintEnv {
    const unsigned char *field_map;      /* *(GOT 0x79420) */
    const unsigned char *critical_print; /* *(GOT 0x79970) -> 0x110024 */
    void *const *combat_effect_img;      /* *(GOT 0x79968) */

    void (*set_shake)(int a, int b);                    /* 0x48124 */
    void (*create_particle)(int x, int y, int a3, int a4, int a5);
                                                        /* 0x67b50 */
    void (*grp_set_scale)(int n);                       /* 0x69240 */
    void (*grp_set_alpha)(int a);                       /* 0x69230 */
    void (*grp_draw_image_ex)(void *img, int x, int y, int a4, int a5,
                              int a6);                  /* 0x69736 */
    void (*draw_image_number)(unsigned int v, int x, int y, int a4,
                              int a5, int a6, int a7, int a8);
                                                        /* 0x6084c */
} CombatPrintEnv;

void combat_draw_critical_print(const CombatPrintEnv *env);

/* drawDamagePrint @0x467c8 (u545, contract_combate §5.1): switch de 16
 * casos (jumptable uhi @0x46812) sobre 20 records de 0xc de damagePrint
 * (*(0x79eb4 + 0x78) = 0x11009c). Hooks de handles crudos. */
typedef struct DamagePrintEnv {
    unsigned char *damage_print;         /* records 0x11009c, 20 x 0xc */
    const unsigned char *field_map;      /* *(0x79eb4 - 0xa94 = 0x79420) */
    void *const *game_playing_img;       /* *(0x79eb4 - 0xbe0 = 0x792d4) */
    void *const *combat_effect_img;      /* *(0x79eb4 - 0x54c = 0x79968) */

    void (*grp_set_color)(int c);                       /* 0x69228 */
    void (*grp_set_scale)(int n);                       /* 0x69240 */
    void (*grp_set_alpha)(int a);                       /* 0x69230 */
    void (*draw_image_number)(unsigned int v, int x, int y, int a4,
                              int a5, int a6, int a7, int a8);
                                                        /* 0x6084c */
    void (*grp_draw_sub_image_ex)(int x, int y, int w, int h, void *img,
                                  int srcx, int srcy, int p8, int p9,
                                  int p10);             /* 0x69668 */
    void (*grp_draw_subimage)(int x, int y, int w, int h, void *img,
                              int srcy, int a7, int a8, int a9);
                                                        /* 0x69618 */
    void (*grp_draw_image)(void *img, int x, int y, int a4, int a5);
                                                        /* 0x6964a */
    void (*grp_draw_image_ex)(void *img, int x, int y, int a4, int a5,
                              int a6);                  /* 0x69736 */
} DamagePrintEnv;

void combat_draw_damage_print(DamagePrintEnv *env);

/* drawGrenade @0x4b5a8 (u546, contract_combate §5.3): 2 records de 0x24
 * en grenadeSlot (*(0x799ac) = 0x10feec). */
typedef struct GrenadeDrawEnv {
    const unsigned char *grenade_slot;   /* *(GOT 0x799ac) -> 0x10feec */
    const unsigned char *field_map;      /* *(GOT 0x79420) */
    const unsigned int *game_counter;    /* *(GOT 0x79250) -> 0x1ea100 */
    void *const *effect_image;           /* *(GOT 0x79a3c) m_cEffectImage */

    void (*grp_draw_image)(void *img, int x, int y, int a4, int a5);
                                                        /* 0x6964a */
} GrenadeDrawEnv;

void combat_draw_grenade(const GrenadeDrawEnv *env);

/* drawMissile @0x4b620 (u547, contract_combate §5.4): 10 records de 0x14
 * en missileData (*(GOT 0x79a38) = 0x1106d0; el §5.4 decía 0x79a34,
 * errata). directPoint (*(GOT 0x7935c) = 0x1119fc; el §5.4 decía
 * 0x79358) y gamePlayingImg (*(GOT 0x792d4) = 0x11c670; el §5.4 decía
 * 0x793DC). Hooks de handles crudos. */
typedef struct MissileDrawEnv {
    const unsigned char *missile_data;   /* *(GOT 0x79a38) -> 0x1106d0 */
    const unsigned char *direct_point;   /* *(GOT 0x7935c) -> 0x1119fc */
    const unsigned char *field_map;      /* *(GOT 0x79420) -> 0x116508 */
    void *const *game_playing_img;       /* *(GOT 0x792d4) -> 0x11c670 */

    void (*grp_set_color)(int c);                       /* 0x69228 */
    void (*grp_draw_subimage)(int x, int y, int w, int h, void *img,
                              int a6, int a7, int a8, int a9);
                                                        /* 0x69618 */
} MissileDrawEnv;

void combat_draw_missile(const MissileDrawEnv *env);

/* updateGrenade @0x525ec (u548, contract_combate §14.1): tick de las
 * 2 granadas (0x24 bytes) de grenadeSlot (*(GOT 0x799ac) = 0x10feec).
 * Historial +0x10/+0x12/+0x14, deteccion de impacto sobre la lista de
 * unidades (unitIndex (*(GOT 0x79318) = 0x11181c) + 0xa0, entradas = punteros
 * crudos a record de unidad; count = (s8)unitCounts[1], GOT 0x794c4 ->
 * 0x111818), objetivo crudo en rec[+0x1c] y rec[+0x18] = arg fly de
 * hitTargetByLauncher. Hooks de handles crudos. */
typedef struct GrenadeUpdateEnv {
    unsigned char *grenade_slot;         /* *(GOT 0x799ac) -> 0x10feec */
    const unsigned char *unit_index;     /* *(GOT 0x79318) -> 0x11181c */
    const unsigned char *unit_counts;    /* *(GOT 0x794c4) -> 0x111818 */
    int *tmp_grenade_x;                  /* *(GOT 0x79b68) */
    int *tmp_grenade_y;                  /* *(GOT 0x79b6c) */
    int *launcher_bullet_count;          /* *(GOT 0x79a70) */
    const signed char *dir_result;       /* *(GOT 0x79490), 2 s8 por dir */
    const struct EffectState *effects;   /* getEffectTotalFrame 0x66b58 */

    void (*set_shake)(int a, int b);                    /* 0x48124 */
    void (*create_effect_object)(int px, int py, int a, int dir,
                                 int type, int frames); /* 0x66c64 */
    void (*hit_target_by_launcher)(int px, int py, int range2, int fly);
                                                        /* 0x52560 */
    int (*get_random)(int n);                           /* 0x6baf4 */
} GrenadeUpdateEnv;

void combat_update_grenade(const GrenadeUpdateEnv *env);

/* callBossReadyAttackEffect @0x5caa0 (u549, contract_combate §10.1):
 * efecto de preparacion de ataque del boss (solo tipo 0x72; v0 de
 * getBossDataValue @0x5becc con idx = 3*bossSkillNum + 7, slot
 * *(GOT 0x79c7c) = 0x11c444). Hooks de handles crudos. */
typedef struct BossReadyEnv {
    const int *boss_skill_num;           /* *(GOT 0x79c7c) -> 0x11c444 */
    const struct EffectState *effects;   /* getEffectTotalFrame 0x66b58 */

    void (*create_effect_object)(int px, int py, int flag, int dir,
                                 int type, int frames); /* 0x66c64 */
    int (*get_boss_data_value)(int boss_id, int fase, int idx);
                                                        /* 0x5becc */
} BossReadyEnv;

void combat_call_boss_ready_attack_effect(const unsigned char *boss,
                                          int arg2,
                                          const BossReadyEnv *env);

/* createSkillScreenEffect @0x56ad8 (u550, contract_habilidades §7.1):
 * elige la fila del skill ((u32)unit[+4], ldr word) en SKILL_DATA
 * (*(GOT 0x79bd4) = 0xd91a5, 3 s8 de ids) y escanea su fila de
 * START_FRAME (*(GOT 0x79bd8) = 0xd9196, 3x5 s8); byte < 0 = RETURN
 * inmediato (bmi, el §7.1 decia "siguiente fila"). Al match de frame,
 * idx = fila*5 + col: color = colorset[(s8)grid[idx]] (colorset
 * *(GOT 0x79bdc) = 0x7d864, grid *(GOT 0x79be0) = 0xd9178), alpha =
 * (s16)alpha[idx] (*(GOT 0x79be4) = 0xd915a), total = (s8)total[idx]
 * (*(GOT 0x79be8) = 0xd9187) y setScreenEffect(0, 0, color, alpha,
 * total) @0x67904. Errata: los slots SI van por GOT (el §7.1 decia
 * "rodata sin GOT"). */
typedef struct SkillScreenEffectEnv {
    const signed char *skill_data;       /* *(GOT 0x79bd4) -> 0xd91a5 */
    const signed char *start_frame;      /* *(GOT 0x79bd8) -> 0xd9196 */
    const int *colorset;                 /* *(GOT 0x79bdc) -> 0x7d864 */
    const signed char *color_grid;       /* *(GOT 0x79be0) -> 0xd9178 */
    const short *alpha_data;             /* *(GOT 0x79be4) -> 0xd915a */
    const signed char *total_data;       /* *(GOT 0x79be8) -> 0xd9187 */

    void (*set_screen_effect)(int tipo, int modo, int color, int nivel,
                              int duracion);            /* 0x67904 */
} SkillScreenEffectEnv;

void combat_create_skill_screen_effect_hooks(const unsigned char *unit, int frame,
                                       const SkillScreenEffectEnv *env);

/* createSkillEffect @0x56b5c (u550, contract_habilidades §7.2):
 * r7 = (u8)unit[+0x30] (contador circular de 10 handles);
 * createSkillScreenEffect(unit, frame) @0x56b78; skill = (u32)unit[+4];
 * si skill == 3 o 0x14 -> r7 = 0. Loop i 0..0x27: f = (s8)FRAME_DATA
 * [skill*0x28+i] (*(GOT 0x79bec) = 0xdc634), f < 0 = RETURN (bmi);
 * type = (s16)TYPE_DATA[skill*0x28+i] (*(GOT 0x79bf0) = 0xdb284);
 * si (s8)unit[+0xd] > 0, skipMakeEffect(skill, type) @0x56a9c != 0
 * salta; tipos 0x7b/0x7c espejados por bit0 de (u8)unit[+0xc];
 * moving = (s8)MOVING[i] (*(GOT 0x79bf4) = 0xd9ed4): <= 1 -> total =
 * (s16)HIT_DATA[skill*0x12] - f (*(GOT 0x79bf8) = 0xd9a66), si no ->
 * getEffectTotalFrame(type); view = (u8)VIEW_DATA[i] (*(GOT 0x79bfc) =
 * 0xda8ac); createEffectObject(*(u32)unit[+0x20], *(u32)unit[+0x24],
 * view, (s8)unit[+0xc], type, total) — orden real (el contrato decia
 * "view, total, type"); handle < 0 = RETURN; si (MOVING[i] & 1) == 0
 * guarda handle en unit[((s8)r7+0xc)*4+4] (gate real, el contrato
 * decia "arg3[i]&1"); r7 == 9 -> 0, si no r7++; unit[+0x30] = (u8)r7. */
typedef struct SkillEffectEnv {
    const signed char *frame_data;       /* *(GOT 0x79bec) -> 0xdc634 */
    const short *type_data;              /* *(GOT 0x79bf0) -> 0xdb284 */
    const signed char *moving_data;      /* *(GOT 0x79bf4) -> 0xd9ed4 */
    const short *hit_data;               /* *(GOT 0x79bf8) -> 0xd9a66 */
    const unsigned char *view_data;      /* *(GOT 0x79bfc) -> 0xda8ac */
    const struct EffectState *effects;   /* 0x66b58 / 0x56a9c */

    void (*create_skill_screen_effect)(const unsigned char *unit, int frame);
                                                        /* 0x56ad8 */
    int (*create_effect_object)(int px, int py, int flag, int dir,
                                int type, int frames);  /* 0x66c64 */
} SkillEffectEnv;

void combat_create_skill_effect(unsigned char *unit, int frame,
                                const SkillEffectEnv *env);

/* setSkillAffectedBuff @0x57838 (u551, contract_combate §7.3): aplica el
 * buff de la skill a target: idx = getUnitAffectedBuffIndex(arg0, skill)
 * (0x56a84, hook; < 0 = return); lvl = isHeroUnit(arg0) (0x58d48, hook;
 * el ASM pasa arg0, no target) ? (s8)mySkillLevel[skill]
 * (*(GOT 0x795ec) = 0x11c37f) + (s8)addSkillLevel[skill]
 * (*(GOT 0x797ec) = 0x11c31d) : 1; total = getActiveSkillDetailDataTotal
 * Counter(skill, lvl) (0x5772c, hook); base = target + 0xc*idx:
 * base[+0x1a8] = 1, *(int*)(base+0x1ac) = -1, *(int*)(base+0x1b0) =
 * total. Quirk skills 0x37/0x38: FX visual con coords (s16)target[+0x92]
 * / +0x94 y dir (s8)target[+0x97], flag 1: 0x37 -> total(0xb4) + total
 * (0xb5); 0x38 -> total(0xb4) + total(0xb6); getEffectTotalFrame 0x66b58
 * via EffectState. */
typedef struct SkillAffectedBuffEnv {
    const signed char *my_skill_level;   /* *(GOT 0x795ec) -> 0x11c37f */
    const signed char *add_skill_level;  /* *(GOT 0x797ec) -> 0x11c31d */
    const struct EffectState *effects;   /* getEffectTotalFrame 0x66b58 */

    int (*get_unit_affected_buff_index)(const unsigned char *arg0, int skill);
                                                        /* 0x56a84 */
    int (*is_hero_unit)(const unsigned char *u);        /* 0x58d48 */
    int (*get_total_counter)(int skill, int lvl);       /* 0x5772c */
    int (*create_effect_object)(int px, int py, int flag, int dir,
                                int type, int frames); /* 0x66c64 */
} SkillAffectedBuffEnv;

void combat_set_skill_affected_buff(const unsigned char *arg0,
                                    unsigned char *target, int skill,
                                    const SkillAffectedBuffEnv *env);

/* writeDataBuff @0x577bc + readDataBuff @0x577d4 (u552, §10.2): serial
 * del registro de buff {u8 activo, s32 +4, s32 +8}. Write: boolean
 * (u8)rec[0] (0x498ec), int rec[+4] y rec[+8] (0x49470). Read: rec[0] =
 * (u8)readBoolean (0x49c38), rec[+4] = rec[+8] = readInt (0x49a94). */
typedef struct DataBuffWriteEnv {
    void (*write_boolean)(int v);        /* 0x498ec */
    void (*write_int)(int v);            /* 0x49470 */
} DataBuffWriteEnv;

typedef struct DataBuffReadEnv {
    int (*read_boolean)(void);           /* 0x49c38 */
    int (*read_int)(void);               /* 0x49a94 */
} DataBuffReadEnv;

void combat_write_data_buff(const unsigned char *rec,
                            const DataBuffWriteEnv *env);
void combat_read_data_buff(unsigned char *rec,
                           const DataBuffReadEnv *env);

/* getPlusAbilityByBuf @0x58018 (u553, contract_combate §10.2): bonus de
 * ability por buf. hero = isHeroUnit(unit) (0x58d48, hook): si hero,
 * lvl = (s8)mySkillLevel[buf] (*(GOT 0x795ec) = 0x11c37f) +
 * (s8)addSkillLevel[buf] (*(GOT 0x797ec) = 0x11c31d) y lvl <= 0 ->
 * return 0; si no hero lvl = 1. buf ∈ {0x2c, 0x2f..0x32, 0x35} ->
 * checkActivatedSkillBuff(unit, buf) (0x577ec, hook) != 0 -> return
 * getSkillDetailDataValue(buf, lvl) (0x5757c, hook); buf ∈
 * {0x51..0x53} -> si (u32)unit[+0x1c] <= 0x28*(u32)unit[+0x20]/0x64
 * (uidivmod 0x6e9b8; r0 = 0 antes del cmp @0x5807e) -> return
 * getSkillDetailDataValue(buf, lvl); otros buf -> 0. */
typedef struct PlusAbilityEnv {
    const signed char *my_skill_level;   /* *(GOT 0x795ec) -> 0x11c37f */
    const signed char *add_skill_level;  /* *(GOT 0x797ec) -> 0x11c31d */

    int (*is_hero_unit)(const unsigned char *u);        /* 0x58d48 */
    int (*check_activated_skill_buff)(const unsigned char *u, int skill);
                                                        /* 0x577ec */
    int (*get_skill_detail_data_value)(int skill, int lvl);
                                                        /* 0x5757c */
} PlusAbilityEnv;

int combat_get_plus_ability_by_buf(const unsigned char *unit, int buf,
                                   const PlusAbilityEnv *env);
/* --- u-BM5.79: buffs de skill (contract_combate §7.3-7.5, §8.7, §10.2,
 * §10.5-10.6, §11). Regiones de buff del unit (stride 0xc; struct:
 * +0 activo u8, +4 timer s32, +8 total s32):
 *   +0xdc 11 structs (initUnitUseBuff; escribe setSkillBuff type 2)
 *   +0x160  6 structs (initUnitUseSummon; escribe setSkillBuff type 1)
 *   +0x1a8  4 structs (initUnitAffectedBuff; escriben setSkillAffectedBuff
 *           y setSummonAffectedBuff)
 * benv NULL = total/detail 0 (equivalente a BladeEnv vacia: las tablas
 * NULL de blade devuelven 0). */

/* initUnitUseBuff @0x56948: 11 structs @+0xdc+0xc*i. */
void combat_init_unit_use_buff(unsigned char *u);

/* initUnitUseSummon @0x56964: 6 structs @+0x160+0xc*i. */
void combat_init_unit_use_summon(unsigned char *u);

/* initUnitAffectedBuff @0x56982: 4 structs @+0x1a8+0xc*i. */
void combat_init_unit_affected_buff(unsigned char *u);

/* setSkillAffectedBuff @0x57838: idx = getUnitAffectedBuffIndex(skill)
 * (1 arg); lvl = isHeroUnit(CASTER) ? (s8)my+(s8)add : 1; total =
 * getActiveSkillDetailDataTotalCounter(skill, lvl). Escribe el struct
 * recibido del TARGET (arg2, no arg1): target[0x1a8+0xc*idx] = 1,
 * +0x1ac = -1, +0x1b0 = total. QUIRK skills 0x37/0x38: 2 efectos
 * (0xb4+0xb5 / 0xb4+0xb6) en (s16)target[0x92/0x94], dir (s8)[0x97],
 * createEffectObject(a = 0xc*idx, dir). ERRATA §7.3: caster (arg1) solo
 * alimenta isHeroUnit; los writes/coords van sobre arg2. */
void combat_set_skill_affected_buff_env(CombatEnv *env,
                                    const struct BladeEnv *benv,
                                    const unsigned char *caster,
                                    unsigned char *target, int skill);

/* setSkillAllAffectedBuff @0x57958: buff de area. rec =
 * skill_tbl0x12[skill*0x12]: mult s16@+6, modo u8@+8, w s16@+0xa,
 * h s16@+0xc, tipo u16@+0xe. x/y del unit + mult*dir_tbl[dir*2(+1)]
 * (dir = (u8)unit[0x97]); modo 0 -> setHitNewPos. tipo 0 ->
 * searchCloseTargetInsideRange(unit, x, y, w, h, (s8)modo) ->
 * setSkillAffectedBuff(unit, target, skill). tipo 1 -> itera el pool
 * (a6 s16@0xa6: 1 -> unitIndex/counts[0]; resto -> +0xa0/counts[1];
 * filtro u[0] > 0x7f y (s8)u[0x96] == 4): modo 0 ->
 * closeUnitBetweenPoint(x, y, w, h, ux, uy); modo 1 -> withinRange(x, y,
 * ux, uy) <= w*w; resto -> sin loop (ERRATA §7.4: no es paridad, modo
 * >= 2 no aplica nada). skill_tbl0x12 NULL = no-op. */
void combat_set_skill_all_affected_buff(CombatEnv *env,
                                        const struct BladeEnv *benv,
                                        const unsigned char *unit, int skill);

/* setSkillBuff @0x57b18: dispatch. rec = skill_use_tbl[skill*0x1a];
 * slot = getUnitUseBuffIndex((s8)rec[4], skill). ERRATA §7.5 (gate
 * invertido): rec[0] == 1 -> SALIR (el asm hace beq al epilogo); igual
 * con type == 0. total = getActiveSkillDetailDataTotalCounter(skill,
 * lvl) con lvl = isHeroUnit ? (s8)my+(s8)add : 1. type 3 ->
 * setSkillAllAffectedBuff; type 1 -> base[0x160/0x164/0x168];
 * type 2 -> base[0xdc/0xe0/0xe4] (base = unit + 0xc*slot). */
void combat_set_skill_buff(CombatEnv *env, const struct BladeEnv *benv,
                           unsigned char *unit, int skill);

/* getPlusAbilityByBuf @0x58018: lvl = isHeroUnit ? (s8)my+(s8)add : 1
 * (lvl <= 0 con hero -> 0). buf 0x2c/0x2f..0x32/0x35: gate
 * checkActivatedSkillBuff(unit, buf); buf 0x51..0x53: gate
 * (int)u[0x1c] <= 0x28*(int)u[0x20]/0x64 (hipotesis 40% HP); resto -> 0.
 * Si pasa el gate -> getSkillDetailDataValue(buf, lvl). */
int combat_get_plus_ability_by_buf_env(CombatEnv *env,
                                   const struct BladeEnv *benv,
                                   const unsigned char *unit, int buf);

/* drawHeroBuffIcon @0x57e50 (arg2 r1 sin uso en el asm): recorre los 22
 * skills de skill_icon_pos_tbl; type == 3 -> dibuja si el byte activo
 * del struct afectado (unit[0x1a8+0xc*idx]) != 0; type 1..2 ->
 * checkActivatedSkillBuff; resto -> lvl (s8)my+(s8)add > 0 y (int)
 * u[0x1c] <= 0x28*(int)u[0x20]/0x64. Dibujo via hook grp_draw_sub_image:
 * ERRATA §10.5 — COLUMNA vertical: (x=2, y=0x41+0x14*drawn, 0x12, 0x12,
 * img = *(u32*)(skill_icon_img+8), sx=sy=a8=0). */
void combat_draw_hero_buff_icon(CombatEnv *env, const unsigned char *unit,
                                int arg2);

/* drawMonsterBuffIcon @0x57f20: recolecta hasta 22 indices i de
 * skill_icon_pos_tbl con type 3 (byte activo) o 1..2
 * (checkActivatedSkillBuff); type <= 0 NO se muestra (sin rama de nivel).
 * Dibujo: x0 = (s16)u[0x92] - field_scroll_x + 1 - 9*n;
 * y0 = (s16)u[0x94] - field_scroll_y - 0x3c; por icono
 * grp_draw_sub_image(x0 + 0x14*i, y0, 0x12, 0x12, img,
 * sx = 0x12*buffer[i], 0, 0). */
void combat_draw_monster_buff_icon(CombatEnv *env, const unsigned char *unit);

/* setSummonAffectedBuff @0x5867c: idx = getUnitAffectedBuffIndex(0x3c);
 * llama getBladeSkill(4) con resultado SIN uso (confirmado en asm
 * @0x5868e); escribe target[0x1a8+0xc*idx] = 1, +0x1ac = -1,
 * +0x1b0 = total. */
void combat_set_summon_affected_buff(CombatEnv *env,
                                     const struct BladeEnv *benv,
                                     unsigned char *target, int total);

/* setSummonBuff @0x586b8: buff del summon del blade. hero = primera
 * entrada de unitIndex; rec fijo = skill_tbl0x12[85*0x12] (offset
 * 0x3f6): alcance u16@+0, modo u16@+2 (u8 en uso), w s16@+4, h s16@+6,
 * tipo u16@+8. getBladeSkill(4) <= 0 -> nada. x/y = hero[0x92/0x94] +
 * alcance*dir_tbl[dir*2(+1)] (dir = (u8)hero[0x97]); modo u8 0 ->
 * setHitNewPos. tipo 0 -> searchCloseTargetInsideRange ->
 * setSummonAffectedBuff(hero, target, total); tipo 1 -> mismo bucle de
 * pool que setSkillAllAffectedBuff (modo 0 close / modo 1 within <=
 * w*w); resto nada. ERRATA §11.1: el bl de getBladeSkill es @0x586fc
 * -> 0x58608 (no 0x586cc). */
void combat_set_summon_buff(CombatEnv *env, const struct BladeEnv *benv,
                            int total);

#endif

/* getElementDamageType @0x47698 (ELF, dynsym; 0x46 B) — u-BM5.81, 1:1
 * con trazado capstone fresco (fase0_dis 0x47698..0x476de). d1..d4
 * (r0..r3, int); elem = (s8)arg5 ([sp+0xc] tras push {r4,r5,lr});
 * gate (unsigned)(elem-1) > 3 -> 0 (@0x476a6-aa); switch uqi 0x6e990
 * tabla @0x476b0 = 02 08 0c 11:
 *   elem 1 -> 3 si d1 > 0, si no 0 (idioma (d1>>31)-d1 con asrs+ands
 *     @0x476b4-bc; ERRATA §6.4: el contrato decia "3 si d1 < 0" — el
 *     signo es INVERTIDO, el asm prueba d1 > 0 estricto, d1==0 -> 0);
 *   elem 2 -> 1 si d3 > 0 (@0x476c0-c4, lsrs);
 *   elem 3 -> 4 si d2 > 0 (@0x476c8-ce, lsls 2);
 *   elem 4 -> 2 si d4 > 0 (@0x476d2-d8, lsls 1);
 *   resto  -> 0 (@0x476da). Caller: logica de golpe fcn.00051d30 bl
 *   @0x51fa4. */
int combat_get_element_damage_type(int d1, int d2, int d3, int d4,
                                   int elem);

/* ===== Clúster granada + arma actual (u-BM5.82, contract_combate §14)
 * — 1:1 con trazado capstone fresco (fase0_dis 0x525ec..0x527f0 y
 * 0x5b338..0x5b436). ===== */

/* Slots GOT §14.0 verificados con pyelftools crudo (addends
 * R_ARM_GLOB_DAT; ERRATAS del contrato: equipItemInven vive en
 * *(0x795c0), no 0x79ea8; currentWeaponType en *(0x799a4), no
 * 0x79ec4; los valores 0x11e872 / 0x7d040 sí son correctos): */
typedef struct CombatGrenadeEnv {
    unsigned char *grenades;           /* *(0x799ac) = 0x10feec,
                                        * 2 records de 0x24 */
    unsigned char *const *unit_table2; /* (*(0x79318)) + 0xa0:
                                        * entradas = ptr a unidad */
    const unsigned char *unit_count;   /* *(0x794c4); count[1] = byte +1 */
    short *tmp_x;                      /* *(0x79b68) tmpGrenadeX */
    short *tmp_y;                      /* *(0x79b6c) tmpGrenadeY */
    int *launcher_bullet_count;        /* *(0x79a70) */
    const signed char *directions;     /* *(0x79490) directionResult */
    /* Los punteros a unidad del record (+0x18/+0x1c) son slots de 4 B
     * en el ARM; el port los modela como u32 1-based (0 = null) que se
     * resuelven con units[slot-1] — desviación de representación, el
     * layout 0x24 del record queda intacto. */
    unsigned char *const *units;

    void *ud;
    void (*set_shake)(void *ud, int a, int b);           /* 0x48124 */
    int (*effect_total_frame)(void *ud, int type);       /* 0x66b58 */
    void (*create_effect_object)(void *ud, int x, int y, int a,
                                 int dir, int type, int frames);
                                       /* 0x66c64; asm: (x, y, 1, 0,
                                        * 0x18, total) — ERRATA §14.1:
                                        * r3=0, [sp]=0x18, [sp+4]=total */
    void (*hit_target_by_launcher)(void *ud, int x, int y, int arg,
                                   void *target);        /* 0x52560 */
    int (*rand)(int n);                /* getRandom [0, n) */
} CombatGrenadeEnv;

/* updateGrenade @0x525ec (0x204 B): tick de las granadas en vuelo
 * (2 records de 0x24). Campos: +0 activo, +1 timer, +2 pasos, +3 dir,
 * +4/+5 vel (s8), +6 x, +8 y (s16), +0xe/0x10/0x12/0x14 historial
 * (s16), +0x18 y +0x1c ptrs objetivo. Por record:
 *   activo == 0 -> siguiente; historial: +0x12 = +0xe, +0x14 = +0x10,
 *   +0xe = x, +0x10 = y; impacto: tabla 2 de unidades (count[1]) con
 *   unit[0x96] == 4 skip y withinRange(x, y, u[0x92], u[0x94]-0x14)
 *   <= 0x270 (negativo cuenta como hit, adcs @0x52666); si no,
 *   target (+0x1c): si target[0x96] == 4 -> +0x1c = 0, si no mismo
 *   withinRange; sin target: closeUnitBetweenPoint(x, y, 0x26, 0x26,
 *   sub[2], sub[4]) != 0 (ERRATA §14.1: el 1er arg es x, no sub[0]).
 *   timer++ siempre; (s8)timer > 0x1e o hit -> explota: setShake(2,4),
 *   tmpX/tmpY = x/y, total = getEffectTotalFrame(0x18),
 *   createEffectObject(x, y, 1, 0, 0x18, total),
 *   hitTargetByLauncher(x, y, 0x1081, *(rec+0x18)), +0 = 0,
 *   launcherBulletCount = 1. Avance: x += (s8)+4 *
 *   directionResult[dir*2]; y += (s8)+5 * directionResult[dir*2+1]
 *   (ERRATA §14.1: signos s8 y fuente de la tabla, no "(u8)+4");
 *   +2--; si (s8)+2 < 0: dir = getTargetDirection(x+0xf, y+0xf,
 *   target[0x92/0x94] o sub[2]/sub[4] si +0x1c == 0 — ERRATA: el
 *   contrato omitía el fallback) y +2 = getRandom(2)+1. */
void combat_update_grenade_env(const CombatGrenadeEnv *env);

typedef struct CombatWTypeEnv {
    const unsigned char *equip;        /* *(0x795c0) = 0x11e872;
                                        * +0x13e / +0x1a8 s16 arma 1/2 */
    const unsigned char *item_data;    /* *(0x792e0) = 0xeeaf0;
                                        * stride 9, +0 u8 tipo */
    unsigned char *current;            /* *(0x799a4) = 0x7d040 (u8) */
    const unsigned char *hero_id;      /* *(0x794a4) = 0x11c5a1 */

    int (*weapon_style)(int id);       /* getItemWeaponStyle 0x638c0 */
    void (*free_attack)(void *ud, int wi);   /* freeAttackEffectImages
                                              * 0x67038 */
    void (*set_weapon_index)(void *ud, int v); /* setWeaponEffectDataIndex
                                                * 0x66d50 */
    void (*load_attack)(void *ud);     /* loadAttackEffectImages 0x66ebc */
    void *ud;
} CombatWTypeEnv;

/* ===== Clúster shake/halo/alpha de unidad (u-BM5.86, contract_combate
 * §13.2/§13.3) — 1:1 con trazado capstone fresco (fase0_dis 0x46eb8..0x46f2c
 * y 0x5ca54..0x5ca92). updateShake @0x48fa8 y resetCutSceneAlphaEffect
 * @0x466a4 ya portadas (screenfx.c u83 / effectstate.c u84). ===== */

/* drawUnitHalo @0x46eb8 (caller drawUnit @0x5c8ca, main.c) y drawAlphaUnit
 * @0x5ca54 (caller drawMap @0x23d80). GRP_SetAlpha @0x69230,
 * GRP_DrawImageEX @0x69736 y drawUnit @0x5c83c (portado en main.c) llegan
 * como hooks (NULL = no se emite la llamada). */
typedef struct CombatUnitDrawEnv {
    const int *game_counter;           /* **(GOT 0x79250) -> g_nGameCounter
                                        * 0x1ea100 (doble deref) */
    const void *const *combat_imgs;    /* *(GOT 0x79968) = 0x11c62c:
                                        * handles u32 por efecto */
    const short *scroll_x;             /* board+0x519e (ldrsh) */
    const short *scroll_y;             /* board+0x51a0 (ldrsh) */

    void *ud;
    void (*set_alpha)(void *ud, int a);               /* GRP_SetAlpha */
    void (*draw_image_ex)(void *ud, const void *img, int x, int y,
                          int a3, int a4, int a5);    /* GRP_DrawImageEX */
    void (*draw_unit)(void *ud, unsigned char *u, int x, int y, int mode);
} CombatUnitDrawEnv;

/* drawUnitHalo @0x46eb8 (0x74 B): halo bajo la unidad. Si unit != 0 y
 * (u16)unit[+2] - 0x53 <= 0x15 (tipos 0x53..0x68): tipo = (s8)halo_tbl[idx]
 * (tabla rodata ELF 0x77840, -1 = sin halo); si tipo != -1:
 *   t = ((s8)unit[0] + *game_counter) % 0x14 (idivmod 0x6ea94; C trunc);
 *   alpha = 10*t + 0x64 si t <= 9 (bgt con signo: incluye t < 0), si no
 *   0x12c - 10*t; SetAlpha(alpha) — ERRATA §13.2: el contrato decía
 *   "(alpha, 200)", r1 en el bl es 10*t residual, SetAlpha es de 1 arg;
 *   img = combat_imgs[tipo + 6] — ERRATA: el contrato decía "(idx+6)";
 *   DrawImageEX(img, x, y, 4, 7, 1) — ERRATA: el contrato decía
 *   "(x, y, img, ...)". ERRATA extra: el tipo 0x68 (idx 0x15) SÍ dibuja
 *   (tabla 0x00, img = combat_imgs[6]); el contrato decía que no. */
void combat_draw_unit_halo(const CombatUnitDrawEnv *env,
                           const unsigned char *unit, int x, int y);

/* drawAlphaUnit @0x5ca54 (0x3e B): unidad semitransparente. unit[0xc9] = 3;
 * *(int*)(unit+0xcc) = 0x64; x = (s16)unit[0x92] - *scroll_x,
 * y = (s16)unit[0x94] - *scroll_y; drawUnit(unit, x, y, -1) (4 args,
 * r3 = -1 — CONFIRMADO u-BM5.53); al final unit[0xc9] = 0. */
void combat_draw_alpha_unit(const CombatUnitDrawEnv *env, unsigned char *unit);

/* ===== Clúster skill effects de combate (u-BM5.87, contract_combate
 * §7.1/§7.2) — 1:1 con trazado capstone fresco (fase0_dis 0x56ad8..0x56b3c
 * y 0x56b5c..0x56c78). setSkillAffectedBuff/AllAffected/Buff ya portadas
 * (combat_set_skill_*_buff); quedan las 2 creadoras de efectos. ===== */

struct EffectState;

/* Slots §7.0 verificados con words crudos (anchor 0x79eb4: add r6,pc
 * @0x56b7e, 0x56b82 + 0x23332; r4 = 0x56ae4 + 0x233d0 en §7.1):
 * 0x79bd4 skill por fila / 0x79bd8 start / 0x79bdc colorSet /
 * 0x79be0 color idx / 0x79be4 alpha / 0x79be8 total / 0x79bec frame /
 * 0x79bf0 tipo / 0x79bf4 moving / 0x79bf8 hit / 0x79bfc view. */
typedef struct CombatSkillFxEnv {
    const unsigned char *fx_skill_tbl;  /* s8 por fila (3 filas) */
    const unsigned char *fx_start_tbl;  /* s8[5] por fila; < 0 = aborta */
    const unsigned int *fx_color_set;   /* colores u32, idx<<2 */
    const signed char *fx_color_tbl;    /* s8[15]: idx = fila*5 + frame */
    const short *fx_alpha_tbl;          /* s16[15] (ldrsh) */
    const signed char *fx_total_tbl;    /* s8[15] */
    const unsigned char *frame_data;    /* u8[0x28] por skill; < 0 = fin */
    const short *frame_type_data;       /* s16[0x28] por skill */
    const unsigned char *moving_data;   /* u8[0x28] por skill */
    const short *hit_data;              /* s16 stride 0x12 (9 entradas) */
    const unsigned char *view_data;     /* u8[0x28] por skill */

    const struct EffectState *estate;   /* skipMakeEffect (port real u84);
                                         * NULL = nunca salta */
    void *ud;
    void (*set_screen_effect)(void *ud, int tipo, int modo, int color,
                              int nivel, int dur);       /* 0x67904 */
    int (*create_effect_object)(void *ud, int a1, int a2, int view,
                                int a4, int type, int dur); /* 0x66c64 */
    int (*effect_total_frame)(void *ud, int type); /* 0x66b58 (deuda A5) */
} CombatSkillFxEnv;

/* createSkillScreenEffect @0x56ad8 (0xc4 B): efecto de pantalla de la
 * skill *(int*)(unit+4). 3 filas: si (s8)fx_skill_tbl[fila] == skill,
 * busca frame en (s8)fx_start_tbl[fila*5 + f] (f = 0..4); un byte < 0
 * aborta TODO (bmi @0x56af8, pop); al acertar:
 *   idx = fila*5 + f; color = fx_color_set[(s8)fx_color_tbl[idx]];
 *   setScreenEffect(0, 0, color, (s16)fx_alpha_tbl[idx],
 *   (s8)fx_total_tbl[idx]) — ERRATA §7.1: el contrato no menciona los
 *   2 primeros args a 0 (r0/r1 en el bl @0x56b2e). */
void combat_create_skill_screen_effect(const CombatSkillFxEnv *env,
                                       const unsigned char *unit, int frame);

/* createSkillEffect @0x56b5c (0x11e B): objetos de efecto de la skill
 * *(int*)(unit+4) en el frame dado. Llama SIEMPRE a
 * createSkillScreenEffect; skills 3/0x14 resetean el contador unit[0x30].
 * Por efecto i = 0..0x27 con f = (s8)frame_data[skill*0x28+i]:
 *   f < 0 -> fin; f != frame -> siguiente;
 *   si (s8)unit[0xd] > 0 y skipMakeEffect(skill, tipo) -> siguiente
 *   (port real effectstate_skip_make_effect, estate);
 *   tipo == 0x7b requiere bit0 de unit[0xc] EN 0 y tipo == 0x7c en 1
 *   (@0x56bd6-da / @0x56be4-e8, condiciones OPUESTAS);
 *   dur = (s8)moving_data[...] <= 1
 *         ? (s16)hit_data[skill*9] - f
 *         : effectTotalFrame(tipo) (hook, deuda A5);
 *   handle = createEffectObject(*(int*)(unit+0x20), *(int*)(unit+0x24),
 *            (u8)view_data[...], (s8)unit[0xc], tipo, dur);
 *   handle < 0 -> fin; bit0 de moving_data -> no guarda;
 *   *(int*)(unit + (cnt+0xc)*4 + 4) = handle; cnt = (cnt == 9) ? 1 :
 *   (u8)(cnt+1); unit[0x30] = cnt. */
void combat_create_skill_effect_env(const CombatSkillFxEnv *env,
                                unsigned char *unit, int frame);

/* getCurrentWeaponType @0x5b338 (0xfe B): estilo combinado de las dos
 * armas equipadas. t1/t2 = (s16)equip[+0x13e]/[+0x1a8]; aX = tX >= 0 ?
 * ITEM_DATA[tX*9] : 0xff. s1 = weaponStyle((s8)a1):
 *   -1            -> r4 = 0xff (rama free-only);
 *   2             -> 2 (ERRATA §14.2: SIN mirar style2, el contrato
 *                    inventaba "style2 ∈ {2,3} -> 4");
 *   style2 == 3   -> 0 (ERRATA: no estaba en el contrato);
 *   0 o 1         -> a2 == 0xff ? s1 : (s1 == 1 ? 4 :
 *                    (style2 == 1 ? 4 : 3)) (ERRATA: el contrato
 *                    decía "style1 == 0 -> 0" sin condições);
 *   resto         -> 0xff (rama free-only).
 * Update: si (s8)r4 != (s8)*current: free(heroID[0]*5 + old) si
 * old >= 0; set(heroID[0]*5 + r4); load(). Rama 0xff: solo free si
 * old >= 0, sin set/load. Retorna (s8)r4. */
int combat_get_current_weapon_type(const CombatWTypeEnv *env);
