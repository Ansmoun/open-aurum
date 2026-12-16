/* Subsistema BOSS — maquina de estados de AI.
 *
 * updateBossUnit @Ghidra 0x6cd68 (ELF 0x5cd68), setUnitStatus @0x68df0.
 * Los hooks representan llamadas del motor cuyo cuerpo vive fuera del
 * alcance de este modulo (movimiento, efectos, eventos); la maquina de
 * estados, timers y lectura de datos por fase son 1:1 con el binario.
 * Ver docs/contract_boss.md.
 */
#ifndef BOSS_H
#define BOSS_H

#include "enemyai.h"

typedef struct BossUnit BossUnit;

struct BossUnit {
    int id;        /* unit->id (i16 @+2): 0x6f..0x74 */
    int hp;        /* i32 @+0x1c */
    int hp_max;    /* i32 @+0x20 */
    int frame;     /* unit[0xac]: contador de frames del estado actual */
    int ai_state;  /* unit[0x96] */
    int anim_set;  /* unit[0x98]: skill-set actual */
    int flag83;    /* unit[0x83]: persecucion / drop */
    int mode_c9;   /* unit[0xc9]: modo de drawUnitImg (5 = tinte) */
    int tint_cc;   /* unit[0xcc]: color de tinte (0x87d2ee post-skill) */
    int phase;     /* fase de HP (global byte @0x1109cc en el motor) */
    int timer;     /* global i32 @0x11c470 en el motor */
    int repeats;   /* global i32 @0x11c440 en el motor */
    int move_pat;  /* global i32 @0x11c44c en el motor */
    int atk_pat;   /* global i32 @0x11c444 en el motor */
    int guard_off; /* flag de guardia rota (setBossGuardOff) */
};

typedef struct {
    int (*rng)(int n);                                /* getRandom */
    int (*move_to_target)(BossUnit *b);               /* moveBoss2Target: !=0 llego */
    void (*set_target_area)(BossUnit *b);             /* setBossTargetArea */
    void (*skill_effect)(BossUnit *b, int skill_set); /* makeSkillEffect */
    void (*set_direction)(BossUnit *b, int dir);      /* setUnitDirection */
    void (*spawn_minions)(BossUnit *b);               /* spawnBossMonster */
    void (*on_event)(BossUnit *b, int ev);            /* putEvent (0xb/0xf/0x11) */
} BossHooks;

/* setUnitStatus @0x68df0 (parte relevante al boss): cambiar de estado
 * resetea unit[0xac] a 0. */
void boss_set_status(BossUnit *b, int st);

/* setBossDifficultiy @ELF 0x5c078: recalcula la fase por HP y pone el
 * timer en 5 (retardo tras cambio de fase). */
void boss_refresh_phase(BossUnit *b);

/* updateBossUnit @ELF 0x5cd68: un tick de la maquina de estados. */
void boss_update(BossUnit *b, const BossHooks *h);

/* useBossSkill @ELF 0x5cd00 (invocado al pasar de READY a SKILL). */
void boss_use_skill(BossUnit *b, const BossHooks *h);

/* getBossStatusGuardOff @0x6c068 (ELF 0x5c068): devuelve el byte de
 * guardia rota (global 0x11c43f via GOT 0x89c9c). */
int boss_get_status_guard_off(const unsigned char *flag);

/* ---- Cuerpos reales de las portadas falsas flaggeadas por [C05] (u295a) ----
 * El motor trabaja sobre la unidad cruda (stride 0x1e0) y los globals
 * bossArea/bossAreaIndex (0x11c450/0x11c44c); aqui van inyectados. */

/* checkPositionMoveBoss @ELF 0x23810: valida el tile (x,y) del board para
 * la unidad unit_idx (variante boss de checkPositionMoveO @0x23728: sin
 * consulta de walkable +0xd y margen interior solo para tipo 1).
 * strict es el 5o arg del binario; el resultado final no depende de el
 * (sbcs @0x238b0 solo usa el carry de cmp tipo,#2). */
int boss_check_position_move_boss(const unsigned char *units,
                                  unsigned char *board, int x, int y,
                                  int unit_idx, unsigned char strict);

/* setBossTargetArea @ELF 0x5cb34: target de persecucion del boss.
 * e = bossArea + area_index*4 (entrada de 4 s16 {x0,y0,rx,ry});
 * setNewTarget(u, 2, (s16)(x0+getRandom(rx)), (s16)(y0+getRandom(ry)), -1). */
void boss_set_target_area(unsigned char *u, const short *boss_area,
                          int area_index, int (*rng)(int));

/* moveBoss2Target @ELF 0x5cc30: 1 = llego al target (o no hay), 0 = en
 * ruta. moveFieldUnitToTarget(u,1) + check final del tile target con
 * checkPositionMoveBoss cuando 0x1d < u[0xac] <= 0x45. */
int boss_move_2_target(unsigned char *u, EnemyAIEnv *env,
                       int (*rng)(int));
#endif

/* setBossGuardOff @0x6bf3c (ELF 0x5bf3c): escribe el byte de guardia
 * rota (global 0x11c43f via GOT 0x79c9c). */
void boss_set_guard_off(unsigned char *flag, int v);
