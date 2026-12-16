/* Golden de la cola de sonido (u297): play @0x58a94, requestSound
 * @0x58a20, runSound @0x58ad0, stopTick @0x58b48, play2 @0x58b64,
 * setBGM @0x6c114/getBGM @0x6c168, isValidChannel @0x6c0da. El backend
 * JNI va como hooks que loguean; el test python compara contra el
 * espejo independiente (tests/soundq_test.py).
 *
 * Comandos:
 *   g8 <v>              *flag_11c3e8 = v
 *   f8 <v>              *vol_copy_11c3f8 = v
 *   f9 <v>              *vol_pending_11c3f9 = v
 *   fa <v>              *vol_flag_11c3fa = v
 *   c40 <v>             *req_id_11c400 = v (i32)
 *   c41 <v>             *counter_11c41c = v (i32)
 *   c08 <v>             *tail_gate_11c408 = v (i32)
 *   bgm <v>             *bgm_id_1ea138 = v
 *   g3e <v> g3d <v>     gates 0x10673e/0x10673d
 *   md <v>              *mode_106758 = v
 *   type <i> <v>        snd_type_d8d37[i] = v (s8)
 *   st1 <v> b52 <v> b53 <v>   state_110f01 / bytes 0x110952/3
 *   idx <v> tbl <i> <v> idx_110870 / tbl_110954[i]
 *   eid <v> rec12 <v>   entry_ids_110efe[0] / (s16)rec[+0x12]
 *   play <id> <vol>     soundq_play
 *   req <id> <flag>     soundq_request
 *   run                 soundq_run
 *   stop                soundq_stop_tick
 *   p2                  soundq_play2
 *   chan <ch>           soundq_is_valid_channel -> "CH <r>"
 *   bgmset <v>          soundq_bgm_set
 *   dump                "S ..." estado canonico (hooks se loguean)
 */
#include <stdio.h>
#include <string.h>

#include "soundq.h"

static unsigned char flag_11c3e8, vol_copy_11c3f8, vol_pending_11c3f9,
    vol_flag_11c3fa, gate_10673e, gate_10673d, state_110f01, byte_110952,
    byte_110953;
static int req_id_11c400, counter_11c41c, tail_gate_11c408, bgm_id_1ea138,
    mode_106758, idx_110870, last_req_11c3fc;
static signed char snd_type_d8d37[64];
static unsigned short tbl_110954[16];
static short entry_ids_110efe[1];
static short rec12;

static int hook_bgm_is_playing(int id)
{
    printf("JIP %d\n", id);
    return id % 2; /* par = no suena */
}

static void hook_bgm_release(int r0)
{
    printf("JRL %d\n", r0);
}

static void hook_bgm_load(int id)
{
    printf("JLD %d\n", id);
}

static void hook_bgm_start(int flag)
{
    printf("JST %d\n", flag);
}

static void hook_effect_play(int id, int flag)
{
    printf("JEF %d %d\n", id, flag);
}

static void hook_stop_all_effects(void)
{
    printf("JSP\n");
}

static void dump(void)
{
    printf("S flag=%d f8=%d f9=%d fa=%d req=%d last=%d cnt=%d gate=%d "
           "bgm=%d g3e=%d g3d=%d md=%d st=%d b52=%d b53=%d idx=%d\n",
           flag_11c3e8, vol_copy_11c3f8, vol_pending_11c3f9,
           vol_flag_11c3fa, req_id_11c400, last_req_11c3fc,
           counter_11c41c, tail_gate_11c408, bgm_id_1ea138, gate_10673e,
           gate_10673d, mode_106758, state_110f01, byte_110952,
           byte_110953, idx_110870);
}

int main(void)
{
    static SoundQEnv env;
    static unsigned char entries_be2d6[0x24];
    char line[512];

    memset(&env, 0, sizeof(env));
    memset(snd_type_d8d37, -1, sizeof(snd_type_d8d37));
    entries_be2d6[0x12] = 0;
    *(short *)(entries_be2d6 + 0x12) = 0;
    entry_ids_110efe[0] = 0;
    rec12 = 0;
    env.flag_11c3e8 = &flag_11c3e8;
    env.vol_copy_11c3f8 = &vol_copy_11c3f8;
    env.vol_pending_11c3f9 = &vol_pending_11c3f9;
    env.vol_flag_11c3fa = &vol_flag_11c3fa;
    env.last_req_11c3fc = &last_req_11c3fc;
    env.req_id_11c400 = &req_id_11c400;
    env.counter_11c41c = &counter_11c41c;
    env.tail_gate_11c408 = &tail_gate_11c408;
    env.bgm_id_1ea138 = &bgm_id_1ea138;
    env.gate_10673e = &gate_10673e;
    env.gate_10673d = &gate_10673d;
    env.mode_106758 = &mode_106758;
    env.snd_type_d8d37 = snd_type_d8d37;
    env.state_110f01 = &state_110f01;
    env.byte_110952 = &byte_110952;
    env.byte_110953 = &byte_110953;
    env.idx_110870 = &idx_110870;
    env.tbl_110954 = tbl_110954;
    env.entries_be2d6 = entries_be2d6;
    env.entry_ids_110efe = (const unsigned short *)entry_ids_110efe;
    env.bgm_is_playing = hook_bgm_is_playing;
    env.bgm_release = hook_bgm_release;
    env.bgm_load = hook_bgm_load;
    env.bgm_start = hook_bgm_start;
    env.effect_play = hook_effect_play;
    env.stop_all_effects = hook_stop_all_effects;

    req_id_11c400 = -1;
    bgm_id_1ea138 = -1;

    while (fgets(line, sizeof(line), stdin)) {
        int a, b;
        if (sscanf(line, "g8 %i", &a) == 1) flag_11c3e8 = (unsigned char)a;
        else if (sscanf(line, "f8 %i", &a) == 1) vol_copy_11c3f8 = (unsigned char)a;
        else if (sscanf(line, "f9 %i", &a) == 1) vol_pending_11c3f9 = (unsigned char)a;
        else if (sscanf(line, "fa %i", &a) == 1) vol_flag_11c3fa = (unsigned char)a;
        else if (sscanf(line, "c40 %i", &a) == 1) req_id_11c400 = a;
        else if (sscanf(line, "c41 %i", &a) == 1) counter_11c41c = a;
        else if (sscanf(line, "c08 %i", &a) == 1) tail_gate_11c408 = a;
        else if (sscanf(line, "bgm %i", &a) == 1) bgm_id_1ea138 = a;
        else if (sscanf(line, "bgmset %i", &a) == 1) soundq_bgm_set(&env, a);
        else if (sscanf(line, "g3e %i", &a) == 1) gate_10673e = (unsigned char)a;
        else if (sscanf(line, "g3d %i", &a) == 1) gate_10673d = (unsigned char)a;
        else if (sscanf(line, "md %i", &a) == 1) mode_106758 = a;
        else if (sscanf(line, "type %i %i", &a, &b) == 2) snd_type_d8d37[a] = (signed char)b;
        else if (sscanf(line, "st1 %i", &a) == 1) state_110f01 = (unsigned char)a;
        else if (sscanf(line, "b52 %i", &a) == 1) byte_110952 = (unsigned char)a;
        else if (sscanf(line, "b53 %i", &a) == 1) byte_110953 = (unsigned char)a;
        else if (sscanf(line, "idx %i", &a) == 1) idx_110870 = a;
        else if (sscanf(line, "tbl %i %i", &a, &b) == 2) tbl_110954[a] = (unsigned short)b;
        else if (sscanf(line, "eid %i", &a) == 1) entry_ids_110efe[0] = (short)a;
        else if (sscanf(line, "rec12 %i", &a) == 1) { rec12 = (short)a; *(short *)(entries_be2d6 + 0x12) = rec12; }
        else if (sscanf(line, "play %i %i", &a, &b) == 2) soundq_play(&env, a, b);
        else if (sscanf(line, "req %i %i", &a, &b) == 2) soundq_request(&env, a, b);
        else if (sscanf(line, "chan %i", &a) == 1) printf("CH %d\n", soundq_is_valid_channel(a));
        else if (strncmp(line, "run", 3) == 0) soundq_run(&env);
        else if (strncmp(line, "stop", 4) == 0) soundq_stop_tick(&env);
        else if (strncmp(line, "p2", 2) == 0) soundq_play2(&env);
        else if (strncmp(line, "dump", 4) == 0) dump();
    }
    return 0;
}
