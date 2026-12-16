/* Cola de sonido del ELF (u297) — ver soundq.h. */
#include <stddef.h>

#include "soundq.h"

int soundq_is_valid_channel(int ch)
{
    return ch > 0xc ? 1 : 0; /* @0x6c0da..0x6c0e0 */
}

void soundq_bgm_set(SoundQEnv *a, int id)
{
    *a->bgm_id_1ea138 = id; /* @0x6c114..0x6c11a */
}

int soundq_bgm_get(const SoundQEnv *a)
{
    return *a->bgm_id_1ea138; /* @0x6c168..0x6c170 */
}

void soundq_play(SoundQEnv *a, int id, int vol)
{
    if (soundq_is_valid_channel(id)) { /* @0x58a9a */
        a->effect_play(id, vol >= 1 ? 1 : 0); /* @0x58ac2..c8 sbcs */
        return;
    }
    if (a->bgm_is_playing(id)) /* @0x58aa2 */
        return;
    a->bgm_release(0); /* @0x58aaa (r0 = 0 del retorno anterior) */
    soundq_bgm_set(a, id); /* @0x6c134: set + load */
    a->bgm_load(id);
    a->bgm_start(vol >= 1 ? 1 : 0); /* @0x58ab6..ba sbcs */
}

void soundq_request(SoundQEnv *a, int id, int flag)
{
    if (*a->gate_10673e == 0 && a->snd_type_d8d37[id] == 1) /* @0x58a2a */
        return;
    if (*a->gate_10673d == 0 && a->snd_type_d8d37[id] == 0) /* @0x58a3a */
        return;
    if (*a->req_id_11c400 < 0) { /* @0x58a58 */
        *a->req_id_11c400 = id; /* @0x58a5c */
        *a->vol_pending_11c3f9 = (unsigned char)flag; /* @0x58a62 */
    } else if ((signed char)*a->vol_pending_11c3f9 != 0xa) { /* @0x58a6a */
        *a->req_id_11c400 = id; /* @0x58a6e */
    }
    *a->vol_pending_11c3f9 = 0xa; /* @0x58a70 */
}

void soundq_run(SoundQEnv *a)
{
    if (*a->flag_11c3e8 == 0) /* @0x58ada */
        return;
    if (*a->req_id_11c400 < 0) /* @0x58ae6 */
        return;
    soundq_play(a, *a->req_id_11c400, (int)*a->vol_flag_11c3fa); /* @0x58af0 */
    *a->last_req_11c3fc = *a->req_id_11c400; /* @0x58af6..fa */
    *a->vol_pending_11c3f9 = *a->vol_copy_11c3f8; /* @0x58b04..06 */
    *a->counter_11c41c = *a->vol_flag_11c3fa != 0 ? -1 : 1; /* @0x58b0a */
    *a->req_id_11c400 = -1; /* @0x58b1a */
    *a->flag_11c3e8 = 0; /* @0x58b20 */
}

void soundq_stop_tick(SoundQEnv *a)
{
    a->stop_all_effects(); /* @0x58b4a */
    if (*a->flag_11c3e8 != 0) /* @0x58b54 */
        *a->flag_11c3e8 = 0; /* @0x58b5a */
}

void soundq_play2(SoundQEnv *a)
{
    if (*a->gate_10673e == 0) /* @0x58b6e */
        return;
    if (*a->counter_11c41c > 0 && *a->vol_flag_11c3fa == 0) /* @0x58b7c */
        (*a->counter_11c41c)++; /* @0x58b88 */
    if (*a->counter_11c41c <= 0x14) /* @0x58b8e */
        return;
    if (*a->mode_106758 != 2) /* @0x58b98 */
        return;
    int st = *a->state_110f01; /* @0x58ba0 */
    if ((unsigned int)(st - 1) > 1) /* @0x58ba4 bhi */
        return;
    if (st == 2) { /* @0x58ba8 */
        int v = a->tbl_110954[*a->idx_110870]; /* @0x58bb4 ldrh */
        if ((unsigned int)(v - 0x6a) <= 1 || v == 0x6e) /* @0x58bbc..ca */
            return;
    } else {
        if (*a->byte_110952 != 0 || *a->byte_110953 != 0) /* @0x58bd2..de */
            return;
    }
    const unsigned char *rec = a->entries_be2d6 +
        0x24 * (size_t)(short)*(const short *)a->entry_ids_110efe; /* @0x58bec */
    /* los dos checks del scan saltan al TAIL (0x58c1c), no a la salida:
     * -1 -> beq 0x58c1c @0x58bf8; bgm >= 0 -> bge 0x58c1c @0x58c00. */
    if ((short)*(const short *)(rec + 0x12) != -1 &&
        soundq_bgm_get(a) < 0) {
        soundq_request(a, (short)*(const short *)(rec + 0x12), 1); /* @0x58c10 */
        *a->flag_11c3e8 = 1; /* @0x58c1a */
    }
    if (*a->req_id_11c400 == -1) /* @0x58c24 */
        return;
    if (*a->tail_gate_11c408 == 0) /* @0x58c2e */
        return;
    soundq_stop_tick(a); /* @0x58c30 */
    *a->flag_11c3e8 = 1; /* @0x58c3a */
}
