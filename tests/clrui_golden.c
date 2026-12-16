/* Golden de releaseAllEffectObjects 0x66b80 + clearAllUiEffects 0x4b4b4
 * (u305). Compila con zone.c + sus deps. zone_release_all_effect_objects
 * REAL del port sobre pools sinteticos; los otros 4 callees inyectados
 * como hooks con log de orden (patron u286). Uso: clrui_golden <esc>.
 * Dump: "L:n1 n2 .." (orden de llamada), "SH:ud a b" (args de set_shake),
 * "R:+8 bytes x32" implicito via checks, "C:<count>", "F:<flag>".
 * Escenarios:
 *  0: hooks presentes, pools con basura -> reset exacto (solo +8 = -1,
 *     resto intacto), tab a 0, count 0, flag 0, orden 1..5, shake (ud,0,0)
 *  1: hooks NULL -> mismo orden log y mismo reset (la composicion no
 *     depende de los callees)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

static void *shake_ud_got;
static int shake_a_got;
static int shake_b_got;

static void my_init(void) { }
static void my_clear(void) { }
static void my_shake(void *ud, int a, int b)
{
    shake_ud_got = ud;
    shake_a_got = a;
    shake_b_got = b;
}
static void my_rel_skill(void) { }

#define NREC 32
#define REC 0x2cu

static unsigned int recs[NREC * REC / 4];
static unsigned int tab[NREC];
static int count;
static unsigned char sflag;

int main(int argc, char **argv)
{
    int scen = argc > 1 ? atoi(argv[1]) : 0;
    ZoneClearUiEnv env;
    unsigned int i;
    int j;

    memset(recs, 0, sizeof(recs));
    memset(tab, 0, sizeof(tab));
    for (i = 0; i < sizeof(recs) / 4; i++)
        recs[i] = 0x01020304u + i * 0x101u;
    for (j = 0; j < NREC; j++)
        tab[j] = 0xdead00u + (unsigned)j;
    count = 123456;
    sflag = 7;
    shake_ud_got = (void *)0;
    shake_a_got = shake_b_got = -1;

    memset(&env, 0, sizeof(env));
    env.pool.effect_recs = recs;
    env.pool.effect_ptr_tab = tab;
    env.pool.effect_count = &count;
    env.pool.effect_sort_flag = &sflag;
    if (scen == 0) {
        env.init_damage_print = my_init;
        env.clear_missile = my_clear;
        env.set_shake = my_shake;
        env.shake_ud = (void *)0x1234abcdUL;
        env.release_all_skill_objects = my_rel_skill;
    }

    zone_clear_all_ui_effects(&env);

    printf("L:");
    for (j = 0; j < env.log_n; j++)
        printf(" %d", env.log[j]);
    printf("\nSH:%lu %d %d\n", (unsigned long)shake_ud_got,
           shake_a_got, shake_b_got);
    for (j = 0; j < NREC; j++) {
        int v = *(int *)((unsigned char *)recs + (unsigned)j * REC + 8);

        printf("%d ", v == -1);
    }
    printf("\n");
    for (j = 0; j < NREC; j++)
        printf("%d ", tab[j] == 0);
    printf("\nC:%d F:%d\n", count, sflag);
    return 0;
}
