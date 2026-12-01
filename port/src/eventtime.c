/* eventtime.c — cluster de play-time de eventos (ver eventtime.h). */
#include "eventtime.h"

#include <stddef.h>
#include <sys/time.h>

static int64_t env_get_ms(const EventTimeEnv *env)
{
    return env->get_ms ? env->get_ms() : eventtime_current_ms();
}

/* getCurrentMilliseconds @0x6c050. */
int64_t eventtime_current_ms(void)
{
    struct timeval tv;
    int64_t sec;

    gettimeofday(&tv, NULL);                     /* blx 0x1adac */
    sec = (int64_t)tv.tv_sec * 1000;             /* __muldi3 0x3e8 @0x6c062 */
    return sec + tv.tv_usec / 1000;              /* __divsi3 @0x6c070 */
}

/* startEventPlayTime @0x261a8. */
void eventtime_start(const EventTimeEnv *env, int param)
{
    unsigned char *st = env->st;
    int64_t now = env_get_ms(env);               /* bl 0x6c050 @0x261b8 */

    st[0] = 1;                                   /* strb @0x261b4 */
    *(int *)(st + 4) = param;                    /* str @0x261b6 */
    *(int *)(st + 0x10) = param;                 /* str @0x261bc */
    *(uint32_t *)(st + 8) = (uint32_t)(uint64_t)now;
    *(uint32_t *)(st + 0xc) = (uint32_t)((uint64_t)now >> 32);
}

/* endEvenPlayTime @0x261c8. */
void eventtime_end(const EventTimeEnv *env)
{
    unsigned char *st = env->st;

    st[0] = 0;                                   /* strb r2 @0x261d0 */
    *(int *)(st + 4) = 0;                        /* str r2 @0x261d2 */
}

/* getEventPlayTime @0x2779c. */
int eventtime_get(const EventTimeEnv *env)
{
    return *(int *)(env->st + 4);                /* ldr [r3,#4] @0x277a2 */
}

/* getEventTotalPlayTime @0x277ac. */
int eventtime_get_total(const EventTimeEnv *env)
{
    return *(int *)(env->st + 0x10);             /* ldr [r3,#0x10] @0x277b2 */
}

/* getDrawEventTime @0x2778c. */
int eventtime_get_draw_flag(const EventTimeEnv *env)
{
    return env->st[0];                           /* ldrb [r3] @0x27792 */
}

/* updateEventPlayTime @0x2771c. */
uint64_t eventtime_update(uint64_t ms, const EventTimeEnv *env)
{
    unsigned char *st = env->st;
    uint32_t el_lo, el_hi, count;

    if (st[0] == 0)                              /* ldrb/cmp @0x27724..28 */
        return ms;
    {
        uint64_t now = (uint64_t)env_get_ms(env);/* bl 0x6c050 @0x2772a */
        el_lo = (uint32_t)now - *(uint32_t *)(st + 8);
        el_hi = (uint32_t)((uint64_t)now >> 32)
                - *(uint32_t *)(st + 0xc)
                - ((uint32_t)now < *(uint32_t *)(st + 8));
    }
    if ((int32_t)el_hi <= 0
        && ((int32_t)el_hi != 0 || el_lo <= 999)) /* 0x27736..40: 0x3e7 */
        return ms;

    {
        uint64_t now = (uint64_t)env_get_ms(env);/* bl 0x6c050 @0x27742 */
        count = (uint32_t)*(int *)(st + 4);
        *(uint32_t *)(st + 8) = (uint32_t)now;   /* 0x27748 */
        *(uint32_t *)(st + 0xc) = (uint32_t)((uint64_t)now >> 32);
        count -= 1;
        *(int *)(st + 4) = (int)count;           /* 0x2774e */
        if ((int)count > 0)                      /* cmp #0/bgt @0x27750 */
            return ms;
    }

    /* Fin de cuenta @0x27754..78. */
    env->put_event(2, 0x10, 0x12, 0);            /* bl 0x245dc @0x27764 */
    eventtime_end(env);                          /* bl 0x261c8 @0x27768 */
    *env->get_cash() = 0;                        /* bl 0x50d90 + strb */
    *env->u16_target = 0;                        /* strh r4 @0x27778 */
    return (uint64_t)(uint32_t)(ms >> 32) << 32; /* CONCAT44(param_2, 0) */
}
