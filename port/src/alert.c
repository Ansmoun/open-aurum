/* alert.c \u2014 anillo de alertas de eventos (ver alert.h para el asm). */
#include "alert.h"

/* isAlert @0x4b30c. */
int alert_is(const AlertEnv *env)
{
    int r = *env->read_idx;                      /* 0x4b314..16 */
    int w = *env->write_idx;                     /* 0x4b31c..1e */

    if (r == w)                                  /* beq 0x4b33c @0x4b322 */
        return 0;
    env->set_event_popup((int)(signed char)env->types[r],
                         (int)env->params[r],    /* ldr [r2,r3] @0x4b334 */
                         r * 4,                  /* lsls r2,r2,#2 */
                         (int)(uintptr_t)env->params);
    return 1;                                    /* movs r0,#1 @0x4b33a */
}

/* putNewAlert @0x4b350. */
void alert_put(const AlertEnv *env, int param, unsigned char type)
{
    int idx = *env->write_idx;                   /* ldr r4,[r3] @0x4b35e */

    env->params[idx] = (unsigned int)param;      /* str @0x4b362 */
    env->types[idx] = type;                      /* strb @0x4b36a */
    idx = idx + 1;                               /* adds r4,#1 @0x4b36c */
    *env->write_idx = idx;                       /* str @0x4b36e */
    if (idx > 0x10)                              /* cmp #0x10 @0x4b370 */
        *env->write_idx = 0;                     /* str @0x4b376 */
}

/* nextAlert @0x4b3f0. */
int alert_next(const AlertEnv *env)
{
    int n;

    *env->read_idx = *env->read_idx + 1;         /* 0x4b3f8..fc */
    if (*env->read_idx > 0x10)                   /* cmp #0x10 @0x4b3fe */
        *env->read_idx = 0;                      /* 0x4b402..04 */
    n = *env->read_idx;                          /* ldr r2,[r3] @0x4b406 */
    if (n == *env->write_idx)                    /* cmp @0x4b412 */
        return 1;                                /* movs r0,#1 @0x4b40a */
    env->set_event_popup((int)(signed char)env->types[n],
                         (int)env->params[n],
                         n * 4,                  /* lsls r2,r2,#2 @0x4b420 */
                         (int)(uintptr_t)env->params);
    return 0;                                    /* movs r0,#0 @0x4b42c */
}
