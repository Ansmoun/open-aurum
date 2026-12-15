/* Golden de effectstate.c (getEffectTotalFrame @0x66b58,
 * get/setMapParticleIndex @0x23b2c/0x23b1c,
 * get/setWeaponEffectDataIndex @0x66d60/0x66d50,
 * resetCutSceneAlphaEffect @0x466a4, skipMakeEffect @0x56a9c — ELF).
 * Driver stdin-driven: el test python compara contra un espejo
 * independiente (semantica del asm).
 *
 * Comandos:
 *   mp <v>            setMapParticleIndex(v)
 *   gmp               getMapParticleIndex -> "MP <v>"
 *   wp <v>            setWeaponEffectDataIndex(v)
 *   gwp               getWeaponEffectDataIndex -> "WP <v>"
 *   tf <i> <v>        tabla_total_frame[i] = v (poke)
 *   gtf <i>           getEffectTotalFrame(i) -> "TF <v>"
 *   alpha <a> <b>     poke de los 2 bytes de alpha de cutscene
 *   reset             resetCutSceneAlphaEffect
 *   skip <id> <frame> skipMakeEffect -> "SK <v>"
 *   ent <i> <e0> <e2> <e3>   poke entrada i de la tabla skip
 *                     (e1 no es leida por el asm; se deja 0)
 *   dump              estado + contadores
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "effectstate.h"

static EffectState env;
static EffectState *m = &env;

static unsigned tab_area[128];
static unsigned *tab_tf = tab_area + 16; /* margen para idx negativos: el asm no chequea rango */
static short tab_skip[4 * 4];

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static void dump(void)
{
    printf("mp %d\n", m->map_particle_idx);
    printf("wp %d\n", m->weapon_effect_idx);
    printf("alpha %d %d\n", m->cutscene_alpha_a, m->cutscene_alpha_b);
}

int main(void)
{
    char line[512];

    memset(m, 0, sizeof *m);
    memset(tab_area, 0, sizeof tab_area);
    memset(tab_skip, 0, sizeof tab_skip);
    m->g_total_frame_tab = tab_tf;
    m->g_skip_tab = tab_skip;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "mp")) {
            effectstate_set_map_particle_index(m, (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "gmp")) {
            printf("MP %d\n", effectstate_map_particle_index(m));
        } else if (!strcmp(t, "wp")) {
            effectstate_set_weapon_effect_data_index(m,
                                                     (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "gwp")) {
            printf("WP %d\n", effectstate_weapon_effect_data_index(m));
        } else if (!strcmp(t, "tf")) {
            char *is = tok();
            char *vs = tok();

            tab_tf[(int)strtol(is, 0, 0)] = (unsigned)strtol(vs, 0, 0);
        } else if (!strcmp(t, "gtf")) {
            printf("TF %u\n", effectstate_total_frame(m,
                                                      (int)strtol(tok(), 0, 0)));
        } else if (!strcmp(t, "alpha")) {
            char *as = tok();
            char *bs = tok();

            m->cutscene_alpha_a = (unsigned char)atoi(as);
            m->cutscene_alpha_b = (unsigned char)atoi(bs);
        } else if (!strcmp(t, "reset")) {
            effectstate_reset_cutscene_alpha(m);
        } else if (!strcmp(t, "skip")) {
            char *ids = tok();
            char *fs = tok();

            printf("SK %d\n", effectstate_skip_make_effect(m,
                                                           (int)strtol(ids, 0, 0),
                                                           (int)strtol(fs, 0, 0)));
        } else if (!strcmp(t, "ent")) {
            char *is = tok();
            char *e0 = tok();
            char *e2 = tok();
            char *e3 = tok();
            int i = atoi(is);
            short *e = tab_skip + i * 4;

            e[0] = (short)strtol(e0, 0, 0);
            e[1] = 0;
            e[2] = (short)strtol(e2, 0, 0);
            e[3] = (short)strtol(e3, 0, 0);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
