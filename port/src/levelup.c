#include "levelup.h"

#include <string.h>

/* Transcripcion 1:1 del asm (Thumb, ELF 0x5fca4..0x5fd42). Verificado
 * instruccion por instruccion con capstone: gate isHeroUnit @0x68d48 (bl
 * 0x58d48 con la unidad en r0), cap `199 < nivel` ANTES de incrementar,
 * resta con clamp a 0 (bpl/movs #0/str), nivel s16, umbral por tramos,
 * +2 en u+0xc0 y +1 en u+0xc4 (adds #2 / adds #1 sobre ldr/str de 32),
 * resetMyStat @0x5d174, refill HP/MP, flag global (s16) = 0x12 via
 * GOT 0x79A88 (pool 0x19d48 + PC 0x5fd40, R_ARM_RELATIVE -> 0x10fee2).
 *
 * Quirk del original portado tal cual: resetMyStat SOBREESCRIBE u+0x88
 * (exp acumulada) con la tabla por kind del nivel nuevo (LAB_0006d354),
 * de modo que el sobrante de exp se pierde al subir de nivel; la barra
 * (drawWarStat) arranca el nivel nuevo desde esa base. */
void levelup_level_up(unsigned char *u, const LevelupEnv *env,
                      IsHeroUnitFn is_hero)
{
    if (!is_hero(u))
        return;
    short lvl = (short)*(const unsigned short *)(u + 0x90);
    if (199 < lvl)
        return;
    int exp = *(int *)(u + 0x88) - *(int *)(u + 0x8c);
    *(int *)(u + 0x88) = exp;
    if (exp < 0)
        *(int *)(u + 0x88) = 0;
    lvl = (short)(lvl + 1);
    *(unsigned short *)(u + 0x90) = (unsigned short)lvl;
    int lv = lvl;
    int thresh;
    if (lv < 0x15) {
        thresh = ((lv + 1) * 9 + 0xb) * lv;
    } else {
        int n = lv * (lv + 1);
        if (lv < 0x1e) {
            thresh = (lv >> 1) * n;
        } else {
            thresh = n * (lv / 3) + 4000;   /* __divsi3 @0x5e9b8 */
        }
    }
    *(int *)(u + 0x8c) = thresh;
    *(int *)(u + 0xc0) += 2;
    *(int *)(u + 0xc4) += 1;
    env->reset_my_stat(u);
    *(int *)(u + 0x1c) = *(int *)(u + 0x20);   /* hp = hpmax */
    *(int *)(u + 0x24) = *(int *)(u + 0x28);   /* mp = mpmax */
    *env->levelup_flag = 0x12;
}

/* checkLevelUp @0x6fd48: nivel < 200 -> mientras exp >= umbral, levelUp.
 * (El original tiene la misma propiedad: en nivel 200 levelUp retorna sin
 * tocar nada; el ciclo solo termina porque el umbral del nivel 200 es
 * 200*201*66+4000 = 2657200 y la exp real queda por debajo.) */
void levelup_check(unsigned char *u, const LevelupEnv *env,
                   IsHeroUnitFn is_hero)
{
    if (*(const short *)(u + 0x90) >= 200)
        return;
    while (*(const int *)(u + 0x88) >= *(const int *)(u + 0x8c))
        levelup_level_up(u, env, is_hero);
}

/* getExp @0x6fd74: gate = *(s16*)cur_map_id_ptr != 1 (mapa 1 = aldea, no
 * da exp); suma; nivel > 199 -> exp = 0; checkLevelUp. */
void levelup_get_exp(unsigned char *u, int amount, const LevelupEnv *env,
                     IsHeroUnitFn is_hero)
{
    if (*env->cur_map == 1)
        return;
    *(int *)(u + 0x88) += amount;
    if (*(const short *)(u + 0x90) > 199)
        *(int *)(u + 0x88) = 0;
    levelup_check(u, env, is_hero);
}
