/* Golden del subsistema de nivel (levelup.c) contra el asm:
 * levelUp @0x6fca4, checkLevelUp @0x6fd48, getExp @0x6fd74 (ELF
 * 0x5fca4/0x5fd48/0x5fd74, Thumb, verificado con capstone). */
#include "levelup.h"

#include <stdio.h>
#include <string.h>

static unsigned char U[0x1e0];
static int rs_calls;
static short cur_map, flag;
static int last_reset_level;

static void fake_reset(unsigned char *u)
{
    rs_calls++;
    last_reset_level = *(const short *)(u + 0x90);
    /* el resetMyStat real SOBREESCRIBE u[0x88] con la tabla por kind
     * (LAB_0006d354, default kind: (nivel-1)*5); aqui reproducimos esa
     * rama default para comprobar el orden y el sobrante perdido. */
    int lvl = *(const short *)(u + 0x90);
    *(int *)(u + 0x88) = (lvl - 1) * 5;
}

static int always_hero(unsigned char *u) { (void)u; return 1; }
static int never_hero(unsigned char *u) { (void)u; return 0; }

static int fails;
#define dbg(...) fprintf(stderr, __VA_ARGS__)

static void chk(const char *what, long got, long want)
{
    if (got != want) {
        printf("FALLO %s: got %ld want %ld\n", what, got, want);
        fails++;
    } else {
        printf("OK   %s = %ld\n", what, got);
    }
}

/* umbral esperado: transcripcion de levelUp @0x6fca4 en python */
static long expect_threshold(long lvl)
{
    if (lvl < 0x15) return ((lvl + 1) * 9 + 0xb) * lvl;
    long n = lvl * (lvl + 1);
    if (lvl < 0x1e) return (lvl >> 1) * n;
    return n * (lvl / 3) + 4000;
}

int main(void)
{
    LevelupEnv env = { fake_reset, &cur_map, &flag };

    /* 1) curva completa niveles 2..60 vs la formula del asm */
    memset(U, 0, sizeof U);
    cur_map = 2; flag = 0;
    for (int lvl = 1; lvl <= 60; lvl++) {
        *(int *)(U + 0x88) = 100000000;   /* exp sobrante */
        *(int *)(U + 0x8c) = 0x1e;
        *(short *)(U + 0x90) = (short)lvl;
        *(int *)(U + 0xc0) = 0;
        *(int *)(U + 0xc4) = 0;
        rs_calls = 0;
        levelup_level_up(U, &env, always_hero);
        char what[64];
        snprintf(what, sizeof what, "umbral nivel %d", lvl + 1);
        chk(what, *(const int *)(U + 0x8c), expect_threshold(lvl + 1));
        snprintf(what, sizeof what, "nivel tras subir desde %d", lvl);
        chk(what, *(const short *)(U + 0x90), lvl + 1);
        snprintf(what, sizeof what, "stat points nivel %d", lvl);
        chk(what, *(const int *)(U + 0xc0), 2);
        chk(what, *(const int *)(U + 0xc4), 1);
        snprintf(what, sizeof what, "resetMyStat llamado (nivel desde %d)", lvl);
        chk(what, rs_calls, 1);
        snprintf(what, sizeof what, "flag = 0x12 (nivel desde %d)", lvl);
        chk(what, flag, 0x12);
        snprintf(what, sizeof what, "hp = hpmax (nivel desde %d)", lvl);
        chk(what, *(const int *)(U + 0x1c), *(const int *)(U + 0x20));
        snprintf(what, sizeof what, "mp = mpmax (nivel desde %d)", lvl);
        chk(what, *(const int *)(U + 0x24), *(const int *)(U + 0x28));
        /* sobrante perdido: resetMyStat deja u[0x88] = (nivel-1)*5 */
        snprintf(what, sizeof what, "exp clobber kind default nivel %d", lvl + 1);
        chk(what, *(const int *)(U + 0x88), (lvl) * 5);
    }

    /* 2) init de setMyStat heroe: nivel 1, exp 0, umbral 0x1e -> getExp
     * bajo el umbral no sube nivel */
    memset(U, 0, sizeof U);
    cur_map = 2; flag = 0;
    *(int *)(U + 0x88) = 0;      /* setMyStat new game */
    *(int *)(U + 0x8c) = 0x1e;
    *(short *)(U + 0x90) = 1;
    *(int *)(U + 0x20) = 55;     /* hpmax */
    *(int *)(U + 0x28) = 33;     /* mpmax */
    *(int *)(U + 0x1c) = 10;
    *(int *)(U + 0x24) = 5;
    rs_calls = 0;
    levelup_get_exp(U, 29, &env, always_hero);
    chk("29 exp < 30: nivel", *(const short *)(U + 0x90), 1);
    chk("29 exp: acumulada", *(const int *)(U + 0x88), 29);
    chk("29 exp: sin reset", rs_calls, 0);
    levelup_get_exp(U, 1, &env, always_hero);
    chk("30 exp: nivel", *(const short *)(U + 0x90), 2);
    chk("30 exp: umbral nuevo", *(const int *)(U + 0x8c), expect_threshold(2));
    chk("30 exp: hp lleno", *(const int *)(U + 0x1c), 55);
    chk("30 exp: mp lleno", *(const int *)(U + 0x24), 33);

    /* 3) cascada multi-nivel: 100000 exp de golpe desde nivel 1 */
    memset(U, 0, sizeof U);
    cur_map = 2; flag = 0;
    *(int *)(U + 0x88) = 0;
    *(int *)(U + 0x8c) = 0x1e;
    *(short *)(U + 0x90) = 1;
    *(int *)(U + 0x88) = 100000;
    levelup_check(U, &env, always_hero);
    int lv_end = *(const short *)(U + 0x90);
    /* el ciclo avanza mientras la exp tras el clobber de resetMyStat siga
     * >= umbral; reproducimos el ciclo completo en python con la misma
     * semantica para comparar el nivel final y el umbral */
    long exp2 = 100000, thr = 0x1e;
    int lv = 1, steps = 0;
    while (lv < 200 && exp2 >= thr && steps < 1000) {
        exp2 -= thr; if (exp2 < 0) exp2 = 0;
        lv++;
        thr = expect_threshold(lv);
        exp2 = (lv - 1) * 5;   /* clobber resetMyStat */
        steps++;
    }
    chk("cascada: nivel final", lv_end, lv);
    chk("cascada: umbral final", *(const int *)(U + 0x8c), thr);
    chk("cascada: exp final", *(const int *)(U + 0x88), exp2);

    /* 4) gate de mapa: en el mapa 1 getExp no otorga */
    memset(U, 0, sizeof U);
    cur_map = 1;
    *(int *)(U + 0x88) = 0;
    *(int *)(U + 0x8c) = 0x1e;
    *(short *)(U + 0x90) = 1;
    levelup_get_exp(U, 500, &env, always_hero);
    chk("mapa 1: sin exp", *(const int *)(U + 0x88), 0);
    chk("mapa 1: nivel", *(const short *)(U + 0x90), 1);

    /* 5) no-heroe: levelUp es no-op (isHeroUnit @0x68d48). NOTA: getExp +
     * checkLevelUp con exp >= umbral en un no-heroe CUELGA tambien en el
     * original (levelUp retorna sin decrementar); los llamadores asm
     * (runResult/getRewardFromTarget/gamePlayingPaint) solo le pasan
     * heroes, asi que esa ruta no se ejercita. */
    memset(U, 0, sizeof U);
    cur_map = 2;
    *(int *)(U + 0x88) = 500;
    *(int *)(U + 0x8c) = 10;
    *(short *)(U + 0x90) = 7;
    rs_calls = 0;
    levelup_level_up(U, &env, never_hero);
    chk("no-heroe: exp intacta", *(const int *)(U + 0x88), 500);
    chk("no-heroe: nivel", *(const short *)(U + 0x90), 7);
    chk("no-heroe: sin reset", rs_calls, 0);

    /* 6) cap: nivel 200 -> getExp pone exp a 0; levelUp no toca nada */
    memset(U, 0, sizeof U);
    cur_map = 2; flag = 0;
    *(short *)(U + 0x90) = 201;
    *(int *)(U + 0x88) = 7;
    *(int *)(U + 0x8c) = 10;
    rs_calls = 0;
    levelup_get_exp(U, 100, &env, always_hero);
    chk("nivel 201: exp a 0", *(const int *)(U + 0x88), 0);
    chk("nivel 201: nivel intacto", *(const short *)(U + 0x90), 201);
    chk("nivel 201: sin reset", rs_calls, 0);
    levelup_level_up(U, &env, always_hero);
    chk("levelUp en 201: nivel intacto", *(const short *)(U + 0x90), 201);
    chk("levelUp en 201: exp intacta", *(const int *)(U + 0x88), 0);

    printf(fails ? "FALLOS: %d\n" : "TODO OK (%d fallos)\n", fails);
    return fails != 0;
}
