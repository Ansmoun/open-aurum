/* Golden de updateGrenade @0x525ec (u548). Driver stdin-driven; espejo
 * en tests/grenadeupd_test.py.
 *
 * Comandos:
 *   urec <u> <st> <x> <y>      unidad u (0..3): +0x96 = st, +0x92 s16 x,
 *                              +0x94 s16 y
 *   ulist <i> <u>              lista[i] = puntero a unidad u
 *   cnt1 <v>                   unitCounts[1] = v
 *   dir <i> <dx> <dy>          dir_result: s8 [i*2], s8 [i*2+1]
 *   grec <i> <act> <timer> <pasos> <dir> <velx> <vely>
 *   gpos <i> <x> <suby> <sub2> <sub4>
 *   gtgt <i> <u> <fly>         rec[+0x1c] = ptr unidad u (-1 = NULL),
 *                              rec[+0x18] = fly
 *   tft <v>                    total_frame_tab[0x18] = v (defecto 7)
 *   rnd <v>                    encola proximo getRandom(2) (defecto 0)
 *   end                        procesa y vuelca
 *
 * Salida: hooks ("SHAKE a b", "FX px py a dir type frames",
 * "HTL x y r fly") + dump "R <i> act timer pasos dir velx vely x suby
 * sub2 sub4 h10 h12 h14 tgt" + "CNT <v>" + "TX <x> <y>" + "END".
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "combat.h"
#include "effectstate.h"

#define NUNITS 4

static unsigned char grenade_slot[0x48];
static unsigned char units[NUNITS][0x1e0];
static uintptr_t ui_area[64];
static uintptr_t *const ulist = ui_area + 40;
static unsigned char unit_counts[4];
static signed char dir_result[16];
static unsigned total_frame_tab[64];
static int tmp_x, tmp_y, bullet_cnt;
static int rnd_q[16], rnd_n;
static unsigned char *unit_ptr[NUNITS];

static void h_shake(int a, int b)
{
    printf("SHAKE %d %d\n", a, b);
}

static void h_fx(int px, int py, int a, int dir, int type, int frames)
{
    printf("FX %d %d %d %d %d %d\n", px, py, a, dir, type, frames);
}

static void h_htl(int px, int py, int r, int fly)
{
    printf("HTL %d %d %d %d\n", px, py, r, fly);
}

static int h_rnd(int n)
{
    int v = rnd_n ? rnd_q[0] : 0;

    (void)n;
    if (rnd_n) {
        for (int i = 0; i < rnd_n - 1; i++)
            rnd_q[i] = rnd_q[i + 1];
        rnd_n--;
    }
    return v;
}

static int unit_idx(const unsigned char *p)
{
    for (int i = 0; i < NUNITS; i++)
        if (p == unit_ptr[i])
            return i;
    return -1;
}

int main(void)
{
    static GrenadeUpdateEnv env;
    static EffectState est;
    char line[256];
    int v;

    memset(grenade_slot, 0, sizeof grenade_slot);
    memset(units, 0, sizeof units);
    memset(unit_counts, 0, sizeof unit_counts);
    memset(dir_result, 0, sizeof dir_result);
    memset(total_frame_tab, 0, sizeof total_frame_tab);
    total_frame_tab[0x18] = 7;
    tmp_x = tmp_y = bullet_cnt = 0;
    for (int i = 0; i < NUNITS; i++)
        unit_ptr[i] = units[i];
    env.grenade_slot = grenade_slot;
    env.unit_index = (const unsigned char *)((uintptr_t *)ulist - 20);
    env.unit_counts = unit_counts;
    env.tmp_grenade_x = &tmp_x;
    env.tmp_grenade_y = &tmp_y;
    env.launcher_bullet_count = &bullet_cnt;
    env.dir_result = dir_result;
    env.effects = &est;
    est.g_total_frame_tab = total_frame_tab;
    env.set_shake = h_shake;
    env.create_effect_object = h_fx;
    env.hit_target_by_launcher = h_htl;
    env.get_random = h_rnd;

    while (fgets(line, sizeof line, stdin)) {
        int i, a, b, c, d, e, f;

        if (sscanf(line, "urec %d %d %d %d", &i, &a, &b, &c) == 4) {
            units[i][0x96] = (unsigned char)a;
            *(short *)(units[i] + 0x92) = (short)b;
            *(short *)(units[i] + 0x94) = (short)c;
        } else if (sscanf(line, "ulist %d %d", &i, &a) == 2) {
            ulist[i] = (uintptr_t)units[a];
        } else if (sscanf(line, "cnt1 %d", &v) == 1) {
            unit_counts[1] = (unsigned char)v;
        } else if (sscanf(line, "dir %d %d %d", &i, &a, &b) == 3) {
            dir_result[i * 2] = (signed char)a;
            dir_result[i * 2 + 1] = (signed char)b;
        } else if (sscanf(line, "grec %d %d %d %d %d %d %d", &i, &a, &b,
                          &c, &d, &e, &f) == 7) {
            unsigned char *rec = grenade_slot + i * 0x24;

            rec[0] = (unsigned char)a;
            rec[1] = (unsigned char)b;
            rec[2] = (unsigned char)c;
            rec[3] = (unsigned char)d;
            rec[4] = (unsigned char)e;
            rec[5] = (unsigned char)f;
        } else if (sscanf(line, "gpos %d %d %d %d %d", &i, &a, &b, &c,
                          &d) == 5) {
            unsigned char *rec = grenade_slot + i * 0x24;

            *(short *)(rec + 6) = (short)a;
            *(short *)(rec + 8) = (short)b;
            *(short *)(rec + 10) = (short)c;
            *(short *)(rec + 12) = (short)d;
        } else if (sscanf(line, "gtgt %d %d %d", &i, &a, &b) == 3) {
            unsigned char *rec = grenade_slot + i * 0x24;

            *(unsigned char **)(rec + 0x1c) =
                (a < 0) ? (unsigned char *)0 : units[a];
            *(unsigned int *)(rec + 0x18) = (unsigned int)b;
        } else if (sscanf(line, "tft %d", &v) == 1) {
            total_frame_tab[0x18] = (unsigned)v;
        } else if (sscanf(line, "rnd %d", &v) == 1) {
            rnd_q[rnd_n++] = v;
        } else if (line[0] == 'e') {
            combat_update_grenade(&env);
            for (int r = 0; r < 2; r++) {
                unsigned char *rec = grenade_slot + r * 0x24;
                unsigned char *tgt = *(unsigned char **)(rec + 0x1c);

                printf("R %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
                       r, rec[0], rec[1], rec[2], rec[3], rec[4], rec[5],
                       *(unsigned short *)(rec + 6),
                       *(unsigned short *)(rec + 8),
                       *(short *)(rec + 10), *(short *)(rec + 12),
                       *(unsigned short *)(rec + 0x10),
                       *(unsigned short *)(rec + 0x12),
                       *(unsigned short *)(rec + 0x14),
                       tgt ? unit_idx(tgt) : -1);
            }
            printf("CNT %d\n", bullet_cnt);
            printf("TX %d %d\n", tmp_x, tmp_y);
            printf("END\n");
            memset(grenade_slot, 0, sizeof grenade_slot);
            tmp_x = tmp_y = bullet_cnt = 0;
        }
    }
    return 0;
}
