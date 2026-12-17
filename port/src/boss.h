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
 * strict es el 5o arg del binario y decide la cola: tipo del ocupante == 2
 * -> 0, resto (strict != 0) (u542: el carry del sbcs @0x238b0 viene del
 * subs dir-1 previo, que pisa el del cmp tipo,#2). */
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

/* ---- initEventBoss / createEventBoss @ELF 0x5bd5c / 0x5bf4c (u296) ---- */

/* initEventBoss @ELF 0x5bd5c: bossHitStatus[0..3] = 0xe (global 0x11c448
 * via GOT 0x799a0, @0x5bd60..0x5bd6e); si boss_id - 0x6f <= 5 (@0x5bd62,
 * cmp #5 / bls @0x5bd70) copia a bossArea la tabla de 16 s16 del boss
 * (jumptable uqi @0x5bd80 via __gnu_thumb1_case_uqi @0x6e990, convencion
 * target = (lr&~1) + 2*tabla[idx]: targets 0x5bd86/0x5bd8e/0x5bdca/
 * 0x5bdec/0x5be60/0x5be22; tablas decodificadas insn a insn, ver
 * contract_combate.md §15.1 — refuta la hipotesis de u165: cada boss
 * tiene la suya). Tail @0x5be94..0x5bea6 incondicional:
 * bossAreaIndex (0x11c44c via GOT 0x79c78) = -1, bossSkillNum
 * (0x11c444 via GOT 0x79c7c) = -1. */
void boss_init_event(int boss_id, short *boss_area,
                     unsigned char *boss_hit_status, int *boss_area_index,
                     int *boss_skill_num);

typedef struct {
    const UnitPoolEnv *pool;                     /* addNewUnit @0x46df8 */
    unsigned char *board;                        /* fieldMap @0x116508 */
    const unsigned char *special_battle_number;  /* [0] s8 @0x110a1f */
    unsigned char *const *unit_index;            /* unitIndex: [0]=ptr unidad 0 */
    unsigned char *last_hit_target_number;       /* @0x110a39 */
    unsigned char *guard_flag;                   /* @0x11c43f */
    short *boss_area;
    unsigned char *boss_hit_status;              /* 4 bytes */
    int *boss_area_index;
    int *boss_skill_num;
    void (*set_all_unit_position)(unsigned char *board);  /* @0x474a0 */
    void (*set_camera)(unsigned char *board, int mode, int a, int b);
    void (*update_camera)(unsigned char *board);
} BossEventEnv;

/* createEventBoss @ELF 0x5bf4c. setAllUnitPosition (@0x474a0, solo usa
 * r0), setCamera (@0x23fe4, r0=board r1=2 r2=-1 r3=(s8)*unitIndex[0]) y
 * updateCamera (@0x24098) van como hooks. Flujo:
 *   sbn = (s8)specialBattleNumber[0] (@0x5bf58); si (u32)sbn <= 6
 *   (@0x5bf5a bhi): jt uqi @0x5bf62 = {0x71,0x70,0x72,0x6f,0x74,0x73,
 *   0x74} -> u = addNewUnit(id, 1) @0x46df8 + initEventBoss(id)
 *   @0x5bd5c. Escaneo del mapa de objetos (base 0x32d8 en el binario;
 *   con y empezando en 1 la primera lectura cae en 0x32da, la base real
 *   del array): para x < (s8)board[0x5155], para y en 1..(s8)
 *   board[0x5156] (QUIRK @0x5bfcc: y se incrementa antes de usarse, asi
 *   que y=0 no se escanea y y=h se lee una vez; el limite del lazo
 *   externo es 0x5155 y el del interno 0x5156): si (s16)objeto
 *   [x*0x66 + y*2 + 0x32d8] == 0xb6 (@0x5bfd8) ->
 *   setUnitObjPosition(u, x, y) @0x58d94 (r1=x -> u[0x92]=x*18+9,
 *   r2=y -> u[0x94]) y corta el lazo interno; el externo sigue (la
 *   ultima fila con match gana). Luego setAllUnitPosition(board),
 *   setCamera(board, 2, -1, (s8)*unitIndex[0]), updateCamera(board),
 *   lastHitTargetNumber = u[0] (@0x5c03a ldrb [r5]) y setBossGuardOff(0)
 *   (@0x5c044, r0=0). El binario con sbn > 6 deja u=0 y crashea en el
 *   scan/lastHit: contrato de caller (solo se invoca con sbn 0..6); el
 *   port omite el uso de u si no hay unidad. */
void boss_create_event(const BossEventEnv *env);
#endif

/* setBossGuardOff @0x6bf3c (ELF 0x5bf3c): escribe el byte de guardia
 * rota (global 0x11c43f via GOT 0x79c9c). */
void boss_set_guard_off(unsigned char *flag, int v);

/* ===== u-BM5.88: efecto de preparación de ataque del boss
 * (contract_combate §10.1) — 1:1 con trazado capstone fresco
 * (fase0_dis 0x5caa0..0x5cb2e). Caller: updateBossUnit @+0xb0. ===== */

typedef struct BossReadyFxEnv {
    const int *boss_skill_num;      /* **(GOT 0x79c7c) -> 0x11c444 */
    const signed char *phase;       /* *(GOT 0x79c80): fase del boss (s8;
                                     * el port la modela como puntero vivo;
                                     * boss_data_value la fija a 0 si > 2) */
    void *ud;
    int (*create_effect_object)(void *ud, int x, int y, int flag,
                                int dir, int type, int total); /* 0x66c64 */
    int (*effect_total_frame)(void *ud, int type);  /* 0x66b58 (deuda A5) */
} BossReadyFxEnv;

/* callBossReadyAttackEffect @0x5caa0 (0x8e B): v0 = getBossDataValue(
 * boss, 3 * *boss_skill_num + 7) (port real boss_data_value con
 * boss_id = (s16)boss[2] y fase *phase); si (s16)boss[2] != 0x72 no
 * hace nada. v0 == 0x23 y arg2 == 1 -> createEffectObject(
 * (s16)boss[0x92], (s16)boss[0x94] + 0x3c, 0, (s8)boss[0x97], 0x14,
 * effectTotalFrame(0x14)); v0 == 0x24 y arg2 ∈ {5, 2} ->
 * createEffectObject((s16)boss[0x92] - 0x3c, (s16)boss[0x94] - 0x73,
 * 1, (s8)boss[0x97], 0x5b, effectTotalFrame(0x5b)) — el total se pide
 * ANTES de ajustar y (orden asm @0x5cae0/0x5cb12). Anchor verificado:
 * 0x5caac + 0x1d1d0 = 0x79c7c. */
void boss_call_ready_attack_effect(const BossReadyFxEnv *env,
                                   const unsigned char *boss, int arg2);
