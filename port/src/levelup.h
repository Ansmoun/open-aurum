/* levelup.h — subsistema de experiencia/nivel: getExp @0x6fd74,
 * checkLevelUp @0x6fd48 y levelUp @0x6fca4 (Ghidra 0x6fd74/0x6fd48/0x6fca4,
 * ELF 0x5fd74/0x5fd48/0x5fca4, Thumb).
 *
 * Semantica de los offsets de unidad (desambiguada con los consumidores de
 * UI: drawWarStat @0x5cc16 barra `u[0x88]*0x7b/u[0x8c]` y
 * drawInGameMenuCharInfo sprintf "%d/%d"):
 *   u+0x88 (s32) = EXP ACUMULADA de la unidad;
 *   u+0x8c (s32) = UMBRAL de exp del nivel actual;
 *   u+0x90 (s16) = nivel (cap duro 200);
 *   u+0xc0 (s32) = puntos de stat (+2 por nivel);
 *   u+0xc4 (s32) = puntos de habilidad (+1 por nivel).
 * setMyStat @0x6ff54 inicializa: heroe nueva partida u[0x88]=0, u[0x8c]=0x1e,
 * u[0x90]=1; rama comun u[0x88]=0, u[0x8c]=10 y despues u[0x88] = tabla de
 * exp por kind/nivel de mapa (ya portada en mystat.c set_exp_by_level).
 *
 * Cableado pendiente (NO inventar): los llamadores asm de getExp son
 * runResult @0x362ec (x3, dentro del jumptable @0x36358 que Ghidra no
 * recupera — Analisis asm pendiente), getRewardFromTarget @0x60d9c (x2) y
 * gamePlayingPaint @0x65f80 (x1). */
#ifndef LEVELUP_H
#define LEVELUP_H

typedef struct {
    void (*reset_my_stat)(unsigned char *u);   /* resetMyStat @0x5d174 */
    const short *cur_map;                      /* cur_map_id_ptr @0x89324
                                                  (GOT ELF 0x79324 -> 0x110efe);
                                                  el original compara el (s16)
                                                  mapa actual != 1 */
    short *levelup_flag;                       /* global @0x10fee2
                                                  (GOT ELF 0x79A88): levelUp la
                                                  fija a 0x12 al terminar */
} LevelupEnv;

typedef int (*IsHeroUnitFn)(unsigned char *u);  /* isHeroUnit @0x68d48 */

void levelup_level_up(unsigned char *u, const LevelupEnv *env,
                      IsHeroUnitFn is_hero);    /* levelUp @0x6fca4 */
void levelup_check(unsigned char *u, const LevelupEnv *env,
                   IsHeroUnitFn is_hero);       /* checkLevelUp @0x6fd48 */
void levelup_get_exp(unsigned char *u, int amount, const LevelupEnv *env,
                     IsHeroUnitFn is_hero);     /* getExp @0x6fd74 */

#endif
