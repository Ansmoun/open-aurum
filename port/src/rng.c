#define _XOPEN_SOURCE 600

#include "rng.h"

#include <stdlib.h>
#include <time.h>

unsigned int rng_state_tab[16] = {
    0x20u, 0x10u, 0x1u, 0xc1u, 0x15du, 0xc8u, 0x324u, 0x929u,
    0xcafu, 0x11ecu, 0xd5cu, 0x16a9u, 0x926u, 0xb43u, 0xe00u, 0x573u,
};                                       /* 0xb777c (.data) */
unsigned int rng_state_idx;              /* 0x1e9cfc (.bss, 0) */

/* urand @0x6bace: blx 0x1ad88 (lrand48) x3, stitch 31 bits. */
static unsigned int rng_urand(void)
{
    unsigned int a = (unsigned int)lrand48();
    unsigned int b = (unsigned int)lrand48();
    unsigned int c = (unsigned int)lrand48();
    return ((c & 0x7fu) << 24) | ((b & 0xfffu) << 12) | (a & 0xfffu);
}

int rng_get(int n)
{
    unsigned int i = rng_state_idx;
    unsigned int a = rng_state_tab[i];
    unsigned int b = rng_state_tab[(i + 13u) & 15u];
    unsigned int r6, t, j, out;

    a = a ^ (a << 16) ^ b;               /* 0x6bb14..18 */
    r6 = (b << 15) ^ a;                  /* 0x6bb1a..1c */
    b = b ^ (b >> 11);                   /* 0x6bb1e..20 */
    t = b ^ r6;                          /* 0x6bb26 */
    j = (i + 15u) & 15u;                 /* 0x6bb24..28 */
    rng_state_tab[i] = t;                /* 0x6bb2e */
    rng_state_idx = j;                   /* 0x6bb32 */
    {
        unsigned int tj = rng_state_tab[j];
        out = ((tj << 2) ^ tj) ^ r6 ^ t ^ (b << 28) ^
              ((t << 5) & 0xda442d20u) ^ (r6 << 18);   /* 0x6bb34..52 */
    }
    rng_state_tab[j] = out;
    if (n > 0) {
        unsigned int r = rng_urand();
        unsigned int tt = (unsigned int)time(NULL);
        srand48((long)(unsigned int)(tt + out));  /* 0x6bb58..5e, wrap 32 bit */
        r = rng_urand();                 /* 0x6bb62 */
        r = r % (unsigned int)n;         /* idivmod + abs 0x6bb68..70 */
        return (int)r;
    }
    return 0;                            /* movs r0, #0 @0x6bb50 */
}

int rng_decide_rate(int rate)
{
    int v = rng_get(10000);              /* 0x6bb84..86 */
    int r4 = 0;
    if (rate <= 0)
        return 0;                        /* 0x6bb8e..90 */
    r4 = 1;
    if (rate > 0x64)
        return 1;                        /* 0x6bb94..96 */
    if (100 % rate != 0) {               /* 0x6bb98..a2 */
        int d = 100 / rate;              /* uidiv 0x6bba8 */
        int m = v % d;                   /* 0x6bbb0 */
        r4 = (m == 0);                   /* rsbs/adcs 0x6bbb4..b6 */
    } else {
        int m = v % 100;                 /* 0x6bbbe */
        r4 = (m < rate);                 /* 0x6bbc2..c6 */
    }
    return (unsigned char)r4;
}

int rng_fluctuant(int n)
{
    int r4 = 0;
    if (n == 0)
        return 0;                        /* 0x6bbd6..d8 */
    r4 = rng_get(n) + 1;                 /* 0x6bbda..e0 */
    if (rng_decide_rate(0x32) != 0)      /* 0x6bbe2..ea */
        r4 = -r4;                        /* 0x6bbec */
    return r4;
}
