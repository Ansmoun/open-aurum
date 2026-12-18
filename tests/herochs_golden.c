/* herochs_golden.c — conductor dorado de setHeroCharSetNumber
 * @0x46cf4..0x46d51 (u564, paperdoll.c). Espejo independiente:
 * tests/herochs_test.py.
 *
 * Comandos:
 *   a              ejecuta paperdoll_set_hero_char_set_number(env) y
 *                  vuelca los 15 records: R <i> <s16@0> <u8@2> <s16@4>
 *   p <i> <a> <b>  sobreescribe el par i de body_pairs (s16, s16):
 *                  P <i> <a> <b>
 *   A              como 'a' (re-ejecuta tras overrides)
 *
 * Fixture: heroes_tbl 15 x s8 con negativos (0xff=-1, 0xfe=-2, 0x80=-128);
 * cidef records de 0x16 con u16@+0 = setname (puede ser negativo ->
 * round-trip strh/sxth) y u8@+6 = 77; body_table records de 0x14 con
 * s16@+4 = j*5-3 (arg0) y u16@+2 = j*13+5 (fuente del byte out[+2]);
 * 172 pares (i, 77) -> idx = a si 0 <= a <= 171, si no -1. Buffers con
 * padding delante para offsets negativos (cs -1/-2/-128, setname -15,
 * idx -1).
 */
#include <stdio.h>
#include <string.h>

#include "paperdoll.h"

#define HEROES_N 15
#define CIDEF_LO (-130)             /* records negativos accesibles */
#define CIDEF_HI 128                /* records [0,127] */
#define CPAD ((size_t)(-CIDEF_LO) * 0x16)
#define CN ((size_t)(CIDEF_HI)*0x16)
#define BODY_LO (-21)
#define BODY_HI 172
#define BPAD ((size_t)(-BODY_LO) * 0x14)
#define BN ((size_t)(BODY_HI)*0x14)
#define PAIRS_N 172

static unsigned char heroes_tbl[HEROES_N] = {
    0, 1, 2, 3, 4, 5, 6, 7, 0xff, 0xfe, 0x0a, 0x0b, 0x0c, 0x0d, 0x80
};
static unsigned char cidef_buf[CPAD + CN];
static unsigned char body_buf[BPAD + BN];
static unsigned char out_buf[HEROES_N * 8];
static unsigned char pairs_buf[PAIRS_N * 4];

static void put16(unsigned char *p, int v)
{
    p[0] = (unsigned char)(v & 0xff);
    p[1] = (unsigned char)((v >> 8) & 0xff);
}

static void build_fixture(void)
{
    int r, j, i;

    for (r = CIDEF_LO; r < CIDEF_HI; r++) {
        unsigned char *c = cidef_buf + CPAD + (size_t)r * 0x16;
        int setname = ((r * 7 + 11) % 30) - 5;   /* [-5, 24] */

        put16(c, setname & 0xffff);
        c[6] = 77;
    }
    for (j = BODY_LO; j < BODY_HI; j++) {
        unsigned char *t = body_buf + BPAD + (size_t)j * 0x14;

        put16(t + 4, j * 5 - 3);                 /* arg0 */
        put16(t + 2, j * 13 + 5);                /* fuente del byte out[+2] */
    }
    for (i = 0; i < PAIRS_N; i++) {
        put16(pairs_buf + i * 4, i);
        put16(pairs_buf + i * 4 + 2, 77);
    }
}

static void run_and_dump(void)
{
    static PaperdollCostumeEnv costume;
    static PaperdollCharSetEnv env;
    int i;

    costume.body_pairs = pairs_buf;
    env.out = out_buf;
    env.heroes_tbl = heroes_tbl;
    env.char_image_define = cidef_buf + CPAD;
    env.body_table = body_buf + BPAD;
    env.costume = &costume;

    memset(out_buf, 0, sizeof out_buf);
    paperdoll_set_hero_char_set_number(&env);
    for (i = 0; i < HEROES_N; i++) {
        const unsigned char *rec = out_buf + i * 8;
        int v0 = (short)(rec[0] | (rec[1] << 8));
        int v2 = rec[2];
        int v4 = (short)(rec[4] | (rec[5] << 8));

        printf("R %d %d %d %d\n", i, v0, v2, v4);
    }
}

int main(void)
{
    char line[128];

    build_fixture();
    while (fgets(line, sizeof line, stdin)) {
        char op;
        int x = 0, y = 0, z = 0;

        if (sscanf(line, " %c", &op) != 1)
            continue;
        if (op == 'a' || op == 'A') {
            run_and_dump();
        } else if (op == 'p' &&
                   sscanf(line + 1, " %d %d %d", &x, &y, &z) == 3) {
            if (x >= 0 && x < PAIRS_N) {
                put16(pairs_buf + x * 4, y);
                put16(pairs_buf + x * 4 + 2, z);
                printf("P %d %d %d\n", x, (short)y, (short)z);
            }
        }
    }
    return 0;
}
