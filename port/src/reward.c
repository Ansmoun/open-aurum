#include "reward.h"
#include "gamedata.h"

static short rd_s16(const unsigned char *p)
{
    return (short)((unsigned)p[0] | ((unsigned)p[1] << 8));
}

/* getRewardFromTarget @0x50d9c (Thumb, capstone /tmp/reward.txt) */
void reward_get_from_target(unsigned char *u, const RewardEnv *env)
{
    short cur_map = *env->cur_map_id;
    unsigned int w = (unsigned)env->map_data[cur_map * 0x24] |
                     ((unsigned)env->map_data[cur_map * 0x24 + 1] << 8);
    unsigned int B = w & 0xFFu;
    int i;

    if ((short)((unsigned)u[0xa6] | ((unsigned)u[0xa7] << 8)) != 1)
        return;
    if (env->add_kill)
        env->add_kill();
    if (u[0xd9] != 0)
        return;
    if (B <= 1) {
        short egid = rd_s16(u + 2);
        for (i = 0; i < 73; i++) {
            const unsigned char *e = QUEST_TABLE + i * 8;
            short eid = rd_s16(e);
            short kidx = rd_s16(e + 4);
            short req = rd_s16(e + 6);
            unsigned int old, new;
            if (rd_s16(e + 2) != egid)
                continue;
            if (env->quest_type_table[eid] != 2)
                continue;
            old = (unsigned short)env->quest_kill_table[kidx];
            if ((short)old >= req)
                continue;
            new = (old + 1) & 0xFFFFu;
            env->quest_kill_table[kidx] = (short)new;
            *env->toast_active = 1;
            *env->toast_timer = 0x14;
            *env->toast_quest = (unsigned short)i;
            *env->toast_count = (unsigned short)new;
            if ((short)new >= req) {
                if (env->quest_emoticon)
                    env->quest_emoticon(env->field_map);
            }
            break;
        }
        if (B == 0) {
            for (i = 0; i < 13; i++) {
                const unsigned char *e = DROP_TABLE + i * 10;
                short eid = rd_s16(e);
                int item = rd_s16(e + 4);
                unsigned char *rec;
                if (rd_s16(e + 2) != egid)
                    continue;
                if (env->quest_type_table[eid] != 2)
                    continue;
                rec = env->search_inven(item);
                if (rec && (short)((unsigned)rec[2] |
                                   ((unsigned)rec[3] << 8)) >=
                              rd_s16(e + 6))
                    break;
                if (!env->decide_rate(rd_s16(e + 8)))
                    continue;
                env->set_drop_item(env->field_map, item,
                                   (short)((unsigned)u[0x92] |
                                           ((unsigned)u[0x93] << 8)),
                                   (short)((unsigned)u[0x94] |
                                           ((unsigned)u[0x95] << 8)),
                                   1);
                break;
            }
        }
    }
    {
        int type = env->enemy_type(u);
        if (B == 2 && (type == 4 || type == 1)) {
            if (env->put_event)
                env->put_event(env->field_map, 2, 0xc, 0, 0);
            if (env->end_even_play_time)
                env->end_even_play_time();
            if (env->cash_play_struct)
                *env->cash_play_struct() = 0;
        }
    }
    if (cur_map == 1)
        return;
    {
        int sb = (signed char)B;
        int exp;
        const short *vp;
        if (sb < 0 || sb > 5)
            return;
        exp = *(int *)(u + 0x88);
        vp = env->bonus_v;
        switch (sb) {
        case 0:
        case 2:
        case 3:
        case 4:
            env->get_exp(*env->hero_slot,
                         (int)(exp + (unsigned int)((unsigned int)exp *
                                (unsigned int)(int)*vp) / 100u));
            break;
        case 1:
            *env->exp_accumulator += (short)(
                exp + (unsigned int)((unsigned int)(int)*vp *
                                     (unsigned int)exp) / 100u);
            break;
        case 5:
            env->get_exp(*env->hero_slot,
                         (int)(exp + (unsigned int)((unsigned int)exp *
                                (unsigned int)(int)*vp) / 100u));
            if (env->boss_reward)
                env->boss_reward(u);
            break;
        }
    }
}
