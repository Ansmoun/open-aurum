/* Golden de createSkillScreenEffect @0x56ad8 + createSkillEffect @0x56b5c
 * (u550). Driver stdin-driven; espejo en tests/skillexec_test.py.
 *
 * Comandos:
 *   u <skill> <b30> <bc> <bd> <p20> <p24>   unit[+4] w, +0x30 b, +0xc b,
 *                                           +0xd b, +0x20/+0x24 words
 *   scr <s0 s1 s2> <sf0..14> <cg0..14> <al0..14> <tt0..14>   (63 nums)
 *   eff <skill> <fd0..39> <td0..39> <mv0..39> <ht0..17> <vw0..39>
 *                                           bloque del skill (resto:
 *                                           fd = -1, resto 0)
 *   f <frame>                              frame de disparo (defecto 4)
 *   skip <i> <id> <e2> <e3>                g_skip_tab[i] = id,-,e2,e3
 *   tft <i> <v>                            total_frame_tab[i] = v
 *   fx <mode>                              1 = createEffectObject -> -1
 *   end                                    procesa y vuelca
 *
 * Salida: hooks ("SCR t m c a d", "FX px py a dir type frames" +
 * handle) + "R30 <v>" + "RH <10 handles unit+0x34..0x5b>" + "END".
 * Defaults .bss: todo 0 (fd se rellena a -1 al volar el bloque eff).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "combat.h"
#include "effectstate.h"

#define NSKILL 10

static unsigned char unit[0x100];
static signed char sd[3], sf[15], cg[15], tt[15];
static int cs[8];
static short al[15];
static unsigned char vw[NSKILL * 0x28];
static signed char fd[NSKILL * 0x28], mv[NSKILL * 0x28];
static short td[NSKILL * 0x28], ht[NSKILL * 0x12];
static unsigned total_frame_tab[64];
static short skip_tab[32];
static int frame = 4, fx_mode, fx_counter;

static void h_scr(int t, int m, int c, int a, int d)
{
    printf("SCR %d %d %d %d %d\n", t, m, c, a, d);
}

static int h_fx(int px, int py, int a, int dir, int type, int frames)
{
    int h = fx_mode ? -1 : fx_counter++;

    printf("FX %d %d %d %d %d %d %d\n", px, py, a, dir, type, frames, h);
    return h;
}

static void h_cse(const unsigned char *u, int f)
{
    static SkillScreenEffectEnv senv;

    senv.skill_data = sd;
    senv.start_frame = sf;
    senv.colorset = cs;
    senv.color_grid = cg;
    senv.alpha_data = al;
    senv.total_data = tt;
    senv.set_screen_effect = h_scr;
    combat_create_skill_screen_effect_hooks(u, f, &senv);
}

static void reset_all(void)
{
    memset(unit, 0, sizeof unit);
    memset(sd, 0, sizeof sd);
    memset(sf, 0, sizeof sf);
    memset(cs, 0, sizeof cs);
    memset(cg, 0, sizeof cg);
    memset(al, 0, sizeof al);
    memset(tt, 0, sizeof tt);
    memset(fd, 0xff, sizeof fd);
    memset(td, 0, sizeof td);
    memset(mv, 0, sizeof mv);
    memset(ht, 0, sizeof ht);
    memset(vw, 0, sizeof vw);
    memset(total_frame_tab, 0, sizeof total_frame_tab);
    memset(skip_tab, 0, sizeof skip_tab);
    frame = 4;
    fx_mode = 0;
    fx_counter = 0;
}

int main(void)
{
    static SkillEffectEnv env;
    static EffectState est;
    char line[4096];

    reset_all();
    env.frame_data = fd;
    env.type_data = td;
    env.moving_data = mv;
    env.hit_data = ht;
    env.view_data = vw;
    env.effects = &est;
    env.create_skill_screen_effect = h_cse;
    env.create_effect_object = h_fx;
    est.g_total_frame_tab = total_frame_tab;
    est.g_skip_tab = skip_tab;

    while (fgets(line, sizeof line, stdin)) {
        int n[64], k, i, v;

        if (sscanf(line, "u %d %d %d %d %d %d", &k, &n[0], &n[1], &n[2],
                   &n[3], &n[4]) == 6) {
            *(int *)(unit + 4) = k;
            unit[0x30] = (unsigned char)n[0];
            unit[0xc] = (unsigned char)n[1];
            unit[0xd] = (unsigned char)n[2];
            *(int *)(unit + 0x20) = n[3];
            *(int *)(unit + 0x24) = n[4];
        } else if (strncmp(line, "scr ", 4) == 0) {
            const char *p = line + 4;
            char *q;

            for (i = 0; i < 63; i++) {
                long w = strtol(p, &q, 0);

                if (q == p)
                    break;
                p = q;
                if (i < 3)
                    sd[i] = (signed char)w;
                else if (i < 18)
                    sf[i - 3] = (signed char)w;
                else if (i < 33)
                    cg[i - 18] = (signed char)w;
                else if (i < 48)
                    al[i - 33] = (short)w;
                else
                    tt[i - 48] = (signed char)w;
            }

        } else if (sscanf(line, "eff %d%n", &k, &v) == 1) {
            signed char *base = fd + k * 0x28;
            short *tbase = td + k * 0x28;
            short *hbase = ht + k * 0x12;
            char *p = line + v;

            memset(base, 0xff, 0x28);
            memset(tbase, 0, 0x28 * 2);
            memset(mv + k * 0x28, 0, 0x28);
            memset(hbase, 0, 0x12 * 2);
            memset(vw + k * 0x28, 0, 0x28);
            for (i = 0; i < 0x28; i++)
                if (sscanf(p, "%d%n", &n[0], &v) == 1) {
                    base[i] = (signed char)n[0];
                    p += v;
                } else
                    break;
            for (i = 0; i < 0x28; i++)
                if (sscanf(p, "%d%n", &n[0], &v) == 1) {
                    tbase[i] = (short)n[0];
                    p += v;
                } else
                    break;
            for (i = 0; i < 0x28; i++)
                if (sscanf(p, "%d%n", &n[0], &v) == 1) {
                    mv[k * 0x28 + i] = (signed char)n[0];
                    p += v;
                } else
                    break;
            for (i = 0; i < 0x12; i++)
                if (sscanf(p, "%d%n", &n[0], &v) == 1) {
                    hbase[i] = (short)n[0];
                    p += v;
                } else
                    break;
            for (i = 0; i < 0x28; i++)
                if (sscanf(p, "%d%n", &n[0], &v) == 1) {
                    vw[k * 0x28 + i] = (unsigned char)n[0];
                    p += v;
                } else
                    break;
        } else if (sscanf(line, "f %d", &v) == 1) {
            frame = v;
        } else if (sscanf(line, "skip %d %d %d %d", &k, &n[0], &n[1],
                          &n[2]) == 4) {
            skip_tab[k * 4] = (short)n[0];
            skip_tab[k * 4 + 2] = (short)n[1];
            skip_tab[k * 4 + 3] = (short)n[2];
        } else if (sscanf(line, "tft %d %d", &k, &v) == 2) {
            total_frame_tab[k] = (unsigned)v;
        } else if (sscanf(line, "fx %d", &v) == 1) {
            fx_mode = v;
        } else if (line[0] == 'e') {
            combat_create_skill_effect(unit, frame, &env);
            printf("R30 %d\n", unit[0x30]);
            printf("RH");
            for (i = 0; i < 10; i++)
                printf(" %d", *(int *)(unit + 0x34 + i * 4));
            printf("\nEND\n");
            reset_all();
        }
    }
    return 0;
}
