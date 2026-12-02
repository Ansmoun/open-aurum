#include "unitstatus.h"
#include "rng.h"

#include <stdint.h>
#include <string.h>

/* setUnitStatus @0x58df0 (Thumb, capstone 0x58df0..0x58ec0) */
void unitstatus_set(unsigned char *u, int status, const UnitStatusEnv *env)
{
    if ((int)(signed char)u[0x96] != status)         /* 0x58df8..fe */
        *(unsigned short *)(u + 0xac) = 0;           /* 0x58e00..06 */
    u[0x96] = (unsigned char)status;                 /* 0x58e08 */

    if (status == 5) {                               /* 0x58e0a..0c */
        if ((short)((unsigned)u[0xac] | ((unsigned)u[0xad] << 8)) != 0)
            return;                                  /* 0x58e60..64 */
        {
            unsigned char b = u[0xc9];               /* 0x58e6a */
            unsigned int bit;
            if (b == 2 || b == 4)                    /* 0x58e70..76 */
                return;
            u[0xca] = b;                             /* 0x58e7c */
            *(int *)(u + 0xd0) = *(int *)(u + 0xcc); /* 0x58e7e..84 */
            if (b > 7)                               /* 0x58e88 bhi */
                return;
            bit = 1u << b;                           /* 0x58e8a..8c */
            if (bit & 0xb9u) {                       /* 0x58e92 */
                u[0xc9] = 4;                         /* 0x58ea4..a6 */
                *(int *)(u + 0xcc) = (int)0x00ffffffu;   /* DAT_00068ec8 */
            } else {
                if (!(bit & 6u))                     /* 0x58e96..9a */
                    return;
                u[0xc9] = 2;                         /* 0x58e9c..9e */
                *(int *)(u + 0xcc) = 10;             /* 0x58ea0..aa */
            }
        }
        return;
    }
    if (status != 4 && status != 0xb) {              /* 0x58e10..1e */
        if (status != 0x2d)                          /* 0x58e1a..1c */
            return;
        if (*(int *)(u + 0xcc) == (int)0x00ffffffu) {/* 0x58eb2..b8 */
            u[0xc9] = 0;                             /* 0x58eba..be */
        }
        return;
    }
    /* 0x58e20: comun de status 4 y 0xb. */
    if (env->is_hero && env->is_hero(u)) {           /* 0x58e22..28 */
        if (env->hero_flag)
            *env->hero_flag = 0;                     /* 0x58e2a..32 */
    }
    if ((int)(signed char)u[0x96] == 4 &&            /* 0x58e34..40 */
        (int)(signed char)u[0x12] == 0x0a &&         /* 0x58e42..48 */
        rng_decide_rate(0x5a)) {                     /* 0x58e4a..52 */
        *(int *)(u + 0x14) = 0;                      /* 0x58e54..56 */
    }
}

/* setBaseWeaponEffect @0x47712 (Ghidra 0x57712): u[0xd4] = effect
 * (0x47714-1a); si effect == 0x22 (0x4771c-1e): u[0xc9] = 0
 * (0x47720-24), setUnitStatus(u, 0x2d) (bl 0x58df0) @0x47728 y
 * u[0xd5] = 0x1e (0x4772c-30). Llamadores: normalHitUnit @0x523d8 y
 * setBladeSkillEffect @0x58592 (scan BL del .text). */
void unitstatus_set_base_weapon_effect(unsigned char *u, int effect,
                                       const UnitStatusEnv *env)
{
    if (!u)
        return;
    u[0xd4] = (unsigned char)effect;
    if (effect != 0x22)
        return;
    u[0xc9] = 0;
    unitstatus_set(u, 0x2d, env);
    u[0xd5] = 0x1e;
}

/* setSimpleInfo @0x4bf24 */
void info_set_simple_info(char *buf, const char *msg)
{
    strcpy(buf, msg);                                /* PLT 0x1ad28 */
    *(int *)(buf + 0x40) = 0x23;                     /* 0x4bf34..36 */
}

/* endEvenPlayTime @0x261c8 */
void info_end_even_play_time(unsigned char *st)
{
    st[0] = 0;                                       /* 0x261d0 */
    *(int *)(st + 4) = 0;                            /* 0x261d2 */
}

/* getCashDungeonPlayStruct @0x50d90 */
void *info_get_cash_play_struct(int *global)
{
    return (void *)(uintptr_t)*global;               /* 0x50d94 */
}
