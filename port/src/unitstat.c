/* Subsistema de estado de unidad generica — ver unitstat.h.
 * Fuente: extracted/pdc/setUnitStatus.c (Ghidra 0x78df0 -> ELF 0x68df0),
 * updateUnitActionCount.c (0x78ecc -> 0x68ecc), spawnBossMonster.c
 * (0x7ccb4 -> 0x6ccb4). Verificado contra asm donde el pdc es ambiguo.
 */
#include "unitstat.h"

#include <stddef.h>

/* El struct se superpone al record crudo de 0x1e0: la compilacion falla
 * si algun offset diverge (padding explicito en unitstat.h). */
typedef char unitstat_off_check[
    (offsetof(UnitStat, flag_12) == 0x12 &&
     offsetof(UnitStat, field_14) == 0x14 &&
     offsetof(UnitStat, status_96) == 0x96 &&
     offsetof(UnitStat, s16_a6) == 0xa6 &&
     offsetof(UnitStat, frame_ac) == 0xac &&
     offsetof(UnitStat, timer_ae) == 0xae &&
     offsetof(UnitStat, timer_b8) == 0xb8 &&
     offsetof(UnitStat, mode_c9) == 0xc9 &&
     offsetof(UnitStat, mode_ca_backup) == 0xca &&
     offsetof(UnitStat, tint_cc) == 0xcc &&
     offsetof(UnitStat, tint_d0_backup) == 0xd0 &&
     sizeof(UnitStat) == 0xd4) ? 1 : -1];

/* setUnitStatus @0x68df0. */
void unit_set_status(UnitStat *u, int status, UnitStatHooks *h,
                     unsigned char *pause_byte)
{
    if (u->status_96 != status)
        u->frame_ac = 0; /* *(u16 *)(unit+0xac) = 0 */
    u->status_96 = (signed char)status;

    if (status == 5) {
        if ((short)u->frame_ac == 0) {
            unsigned char b = u->mode_c9;
            if (b != 2 && b != 4) {
                u->mode_ca_backup = b;
                u->tint_d0_backup = u->tint_cc;
                if (b < 8) {
                    unsigned int mask = 1u << b;
                    int tint;
                    if ((mask & 0xb9) == 0) {
                        if ((mask & 6) == 0)
                            return; /* modo 6: sin cambio */
                        u->mode_c9 = 2;
                        tint = 10;
                    } else {
                        u->mode_c9 = 4;
                        tint = UNIT_TINT_NONE;
                    }
                    u->tint_cc = tint;
                }
            }
        }
        return;
    }

    if (status < 6) {
        if (status != 4)
            return;
    } else if (status != 0xb) {
        if (status != 0x2d)
            return;
        if (u->tint_cc == UNIT_TINT_NONE)
            u->mode_c9 = 0;
        return;
    }

    /* status 4 o 0xb */
    if (h->is_hero_unit(u))
        *pause_byte = 0; /* **(char **)0x893A0 = 0 */
    if (u->status_96 == 4 && u->flag_12 == 10 && h->rng(0x5a))
        u->field_14 = 0;
}

/* updateUnitActionCount @0x68ecc. */
void unit_update_action_count(UnitStat *u, int pause_byte)
{
    u->frame_ac = (unsigned short)(u->frame_ac + 1);
    if (0x752f < u->frame_ac)
        u->frame_ac = 0;

    if (pause_byte == 0 && u->s16_a6 != 2) {
        if (u->timer_ae > 0)
            u->timer_ae = (short)(u->timer_ae - 1);
        if (u->timer_b8 > 0)
            u->timer_b8 = (short)(u->timer_b8 - 1);
    }
}

/* spawnBossMonster @0x6ccb4. El pdc sugiere 5 args para spawnMonster pero
 * el asm real llama con (unit, evento s16, cantidad) — r3/r4 son basura
 * residual, no argumentos (bl 0x4926c con solo r0,r1,r2 cargados). */
void boss_spawn_monster(void *unit, int boss_id, int gate_byte_71,
                        UnitStatHooks *h)
{
    int event;
    int count;

    if (boss_id == 0x71) {
        if (gate_byte_71 != 0 && gate_byte_71 != 1 && gate_byte_71 != 2)
            return; /* byte @*(0x89C80) fuera de {0,1,2} */
        count = 4;
        event = 0xEA;
    } else if (boss_id == 0x70) {
        count = 3;
        event = 0xEA;
    } else if (boss_id == 0x6f) {
        count = 3;
        event = 0x91;
    } else {
        count = 5;
        event = 0xEA;
    }
    h->spawn_monster(unit, event, count);
}
