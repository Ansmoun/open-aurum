/* effectstate.c — accessors y estado de efectos (ver effectstate.h). */
#include "effectstate.h"

unsigned effectstate_total_frame(const EffectState *m, int idx)
{
    /* 0x66b5a lsls r0,#2 + 0x66b60 ldr r0,[r0,r3]: u32 en tabla +
     * 4*idx con aritmetica de 32 bits (sin chequeo de rango; el
     * indice se escala con signo, igual que el ldr [r0,r3] ARM). */
    return m->g_total_frame_tab[idx];
}

int effectstate_map_particle_index(const EffectState *m)
{
    return m->map_particle_idx;            /* 0x23b2c-4 */
}

void effectstate_set_map_particle_index(EffectState *m, int v)
{
    m->map_particle_idx = v;               /* 0x23b1c-4 */
}

int effectstate_weapon_effect_data_index(const EffectState *m)
{
    return m->weapon_effect_idx;           /* 0x66d60-8 */
}

void effectstate_set_weapon_effect_data_index(EffectState *m, int v)
{
    m->weapon_effect_idx = v;              /* 0x66d50-8 */
}

void effectstate_reset_cutscene_alpha(EffectState *m)
{
    m->cutscene_alpha_a = 0;               /* 0x466ac strb */
    m->cutscene_alpha_b = 0;               /* 0x466b4 strb */
}

int effectstate_skip_make_effect(const EffectState *m, int id, int frame)
{
    int off;                               /* r4: 0..0x20 paso 8 */
    int ret = 0;                           /* r0 (solo init 1a iter) */

    for (off = 0; off != 0x20; off += 8) { /* 0x56aca-ce */
        const short *e = m->g_skip_tab + off / 2; /* 0x56aaa */

        if (id != e[0])                    /* 0x56aae-b0 ldrsh/cmp */
            continue;                      /* 0x56ab2 bne */
        if (frame == e[3]) {               /* 0x56abc-e cmp/beq */
            ret = 0;                       /* 0x56aba movs r0,#0 */
            continue;
        }
        ret = ((frame - e[2]) != 0);       /* 0x56ac0-c8 subs/sbcs */
    }
    return ret;                            /* 0x56ad0 pop */
}
