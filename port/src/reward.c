#include "reward.h"
#include "gamedata.h"
#include "rng.h"

static short rd_s16(const unsigned char *p)
{
    return (short)((unsigned)p[0] | ((unsigned)p[1] << 8));
}

static unsigned short rd_u16(const unsigned char *p)
{
    return (unsigned short)((unsigned)p[0] | ((unsigned)p[1] << 8));
}

/* Pesos del path A @0x5145a y path B @0x5149a (lits 0x515ec..0x5161c). */
static const unsigned short REWARD_EQUIP_A[8] = {
    0x284, 0x28b, 0x292, 0x299, 0x2a0, 0x2a7, 0x2ae, 0x2b5};
static const unsigned short REWARD_EQUIP_B[8] = {
    0x285, 0x28c, 0x293, 0x29a, 0x2a1, 0x2a8, 0x2af, 0x2b6};

/* getRewardFromTarget @0x50d9c (Thumb, capstone /tmp/reward.txt) */
void reward_get_from_target(unsigned char *u, const RewardEnv *env)
{
    short cur_map = *env->cur_map_id;
    unsigned int w = (unsigned)env->map_data[cur_map * 0x24] |
                     ((unsigned)env->map_data[cur_map * 0x24 + 1] << 8);
    unsigned int B = w & 0xFFu;
    int i;
    int type;
    int sb;
    int slot20;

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

    /* 0x50f14: getEnemyType UNA vez; queda en [sp+0x18]/[sp+0x24]. */
    type = env->enemy_type(u);
    if (B == 2 && (type == 4 || type == 1)) {
        if (env->put_event)
            env->put_event(env->field_map, 2, 0xc, 0, 0);
        if (env->end_even_play_time)
            env->end_even_play_time();
        if (env->cash_play_struct)
            *env->cash_play_struct() = 0;
    }
    if (cur_map == 1)
        return;

    sb = (signed char)B;
    if ((unsigned int)sb > 5u)                  /* 0x50f60 bhi 0x50fdc */
        goto tail;

    {   /* switch (s8)B @0x50f6e: getExp o acumulador. */
        int exp = *(int *)(u + 0x88);
        int prod = (int)((unsigned int)exp *
                         (unsigned int)(int)*env->bonus_v);   /* muls */
        int q = prod / 100;                   /* __divsi3 @0x6e9b8 */
        int amount = (int)((unsigned int)exp + (unsigned int)q);
        switch (sb) {
        case 0:
        case 2:
        case 3:
        case 4:
            env->get_exp(*env->hero_slot, amount);
            break;
        case 1:
            *env->exp_accumulator += (short)amount;
            goto tail;                        /* 0x50f9c b 0x51152 */
        case 5:
            env->get_exp(*env->hero_slot, amount);
            goto boss;                        /* 0x50fdc beq 0x50fe2 */
        }
    }
    goto tail;

boss:   /* bloque boss @0x50fe2: todos sus caminos retornan. */
    if (env->enemy_type(u) != 1)            /* segunda llamada @0x50fe4 */
        return;                             /* 0x515e8 */
    *env->boss_flag_a = 0;                  /* 0x50ff6 */
    {
        unsigned short *seed = env->boss_seed;
        unsigned int r4 = (unsigned int)(unsigned short)*seed;
        unsigned int r0;
        int rnd = rng_get(4);               /* 0x50ffe */
        r4 = (r4 + 0x10000u - 0xeeu + (unsigned int)rnd) & 0xFFFFu;
        *seed = (unsigned short)r4;
        if ((int)(short)r4 > 5) {           /* 0x51010 ble */
            r4 = (r4 + 0x10000u - 6u) & 0xFFFFu;
            *seed = (unsigned short)r4;
        }
        r0 = (r4 + 0xefu) & 0xFFFFu;        /* 0x5101a */
        *seed = (unsigned short)r0;
        {
            int idx = (int)(short)r0 - 0xef;
            if ((unsigned int)idx <= 5u) {
                /* jumptable @0x51038: *bossA = a[idx], *bossB = b[idx].
                 * Caso 7 (0x5107a) es inalcanzable: idx queda en 0..5
                 * tras el wrap mod 6. */
                static const unsigned short av[7] = {
                    0x16, 0x19, 0x1b, 0x14, 0x1b, 0x26, 0x26};
                static const unsigned short bv[7] = {
                    0x18, 0x1a, 0x16, 0x1a, 0x20, 0x19, 0x19};
                *env->boss_a = av[idx];
                *env->boss_b = bv[idx];
            }
            /* 0x5106a (bhi 0x5102a y casos 0..6 caen aqui). */
            *env->boss_flag_d = 0;
            *env->boss_bump = (unsigned short)(*env->boss_bump + 2);
        }
    }
    env->set_simple_info("New Boar King Spawned!");   /* 0x51080, r0=0x771ac */
    {
        unsigned int r4 = (unsigned int)(unsigned short)*env->boss_seed;
        int r7 = (signed char)(rng_get(4) + 5);       /* 0x51084..8e */
        while (r7 > (int)(short)r4) {                 /* 0x51120 */
            r4 = (r4 + 1) & 0xFFFFu;
            env->set_drop_item_for_equip(env->field_map, -1, 0, 1,
                                         (int)(short)rd_s16(u + 0x90),
                                         (int)(short)rd_s16(u + 0x92),
                                         (int)(short)rd_s16(u + 0x94), 1);
        }
    }
    {   /* party loop @0x51128: setUnitStatus(*party++, 4). */
        void **pp = env->party;
        int n = env->party_count[0];
        int k;
        for (k = 0; k < n; k++)
            env->set_unit_status(*pp++, 4);
    }
    return;                                 /* 0x51150 */

tail:   /* tail comun @0x51152..0x515e8 */
    if (type == 0 && rng_decide_rate(0x28)) /* 0x51152..62 */
        return;
    if (sb == 4) {                          /* 0x51164 */
        const unsigned char *st = env->b4_state;
        int r0 = (int)(signed char)st[0];
        unsigned int r4;
        if ((signed char)st[0] == 8)        /* 0x51188 */
            r0 = rng_get(8);
        if ((unsigned int)r0 > 7u)          /* 0x51190 bhi */
            r4 = 0xFFFFu;
        else
            r4 = (unsigned int)rd_u16(REWARD_B4_ITEMS + r0 * 2);
        if (rng_decide_rate(0x1e))          /* 0x511a2 */
            r4 = (r4 + 1) & 0xFFFFu;
        if ((signed char)st[0] == 8)        /* 0x511b2 ldrsb */
            r4 = (r4 + 1) & 0xFFFFu;
        env->set_drop_item(env->field_map, (int)(short)r4,
                           (int)(short)rd_s16(u + 0x92),
                           (int)(short)rd_s16(u + 0x94), 1);
        return;                             /* 0x511de */
    }
    {   /* 0x511e0: P = pTime; *P < 0 -> drop especial y reset. */
        int *P = env->p_time;
        if (*P < 0) {
            if (sb == 2) {
                int r0 = rng_get(10);       /* 0x511f8 */
                int item = (r0 <= 9) ? (int)rd_u16(REWARD_B2_ITEMS +
                                                   r0 * 2) : 0x311;
                env->set_drop_item(env->field_map, (short)item,
                                   (int)(short)rd_s16(u + 0x92),
                                   (int)(short)rd_s16(u + 0x94), 1);
                *P = 0xe1 << 6;             /* 0x3840 @0x51230 */
                if (*env->b2_alt_flag != 0)
                    *P = 0x7530;
            } else {
                env->set_drop_item(env->field_map, 0x311,
                                   (int)(short)rd_s16(u + 0x92),
                                   (int)(short)rd_s16(u + 0x94), 1);
                *P = 0x101d0;               /* 0x5125a */
            }
        }
    }
    /* 0x5125e: switch por type -> limite de drops [sp+0x34];
     * type 1/4 siembran [sp+0x24] = 1 (fila de pesos). */
    {
        int limit = 0;
        int row;
        int prev = 0;
        int count;
        switch (type) {
        case 0:
            limit = (int)(unsigned char)(rng_get(2) + 1);
            break;
        case 1:
        case 4:
            limit = (int)(unsigned char)(rng_get(3) + 4);
            type = 1;                       /* 0x51292 str r7,[sp,#0x24] */
            break;
        case 2:
            limit = 10;
            break;
        case 3:
            limit = 1;
            break;
        default:                            /* bhi 0x51264 */
            limit = 0;
            break;
        }
        *env->last_type = (unsigned char)type;   /* 0x512a6 */
        count = 0;                          /* [sp+0x18] = 0 @0x512a8 */
        i = 0;                              /* [sp+0x1c] = 0 @0x512ac */
        row = (signed char)type * 12;       /* [sp+0x28] @0x512d8 */
        /* [sp+0x20] (slot20) empieza como (s8)B @0x512c4 y el bloque comun
         * lo sobrescribe con el item del drop anterior @0x5154c: la
         * seleccion ponderada (0x512dc), el check ==2 del kind 2 (0x5150e)
         * y el arg 2 del case 1 (0x513b4) leen ESA variable. */
        slot20 = (signed char)B;            /* 0x512c4 */
        while (limit > (short)i) {          /* 0x515cc head */
            int roll = rng_get(0x65);       /* 0x512b2 */
            int bp = slot20;                /* 0x512dc */
            int acc = 0;
            int j = 0;
            int kind = prev;                /* [sp+0x10] = r7 @0x512ca */
            /* 0x512dc: seleccion ponderada. */
            for (;;) {
                if ((unsigned int)bp <= 3u) {
                    /* jumptable @0x512e8: ventana de REWARD_WEIGHTS:
                     * B'0 -> +0x90, B'1 -> +0x30, B'2 -> +0x60, B'3 -> 0. */
                    static const unsigned int woff[4] = {
                        0x90u, 0x30u, 0x60u, 0x00u};
                    acc += (int)rd_s16(REWARD_WEIGHTS + woff[bp] + row +
                                       j * 2);
                }
                if (roll <= acc) {          /* 0x5130c */
                    kind = REWARD_KIND_TAB[j];   /* 0x51318 */
                    break;
                }
                j++;
                if (j == 6) {               /* 0x51324 */
                    kind = prev;            /* 0x51328 */
                    break;
                }
            }
            if ((unsigned int)kind > 5u) {  /* 0x5132e: r4 = 0xffff */
                goto next;                  /* -> item -1 @0x5153e */
            }
            {   /* switch kind @0x51338 */
                unsigned int r4 = 0xFFFFu;  /* 0x512aa */
                switch (kind) {
                case 0:                     /* 0x515dc */
                    r4 = 0xFFFEu;
                    break;
                case 1:                     /* 0x51380 */
                    env->set_drop_item_for_equip(
                        env->field_map, -1, slot20, (signed char)type,
                        (int)(short)rd_s16(u + 0x90),
                        (int)(short)rd_s16(u + 0x92),
                        (int)(short)rd_s16(u + 0x94), (short)count);
                    goto next;              /* 0x513ba -> comun r4=0xffff */
                case 2: {                   /* 0x51344 */
                    int o2 = (signed char)type * 2;
                    int p1 = rd_s16(REWARD_OPT_BASE + o2 * 2);
                    int p2 = rd_s16(REWARD_OPT_BASE + o2 * 2 + 2);
                    int choice;
                    if (rng_decide_rate(p1))            /* 0x51354 */
                        choice = 0;
                    else if (rng_decide_rate(
                             (p2 * 100) / (100 - p1)))  /* __divsi3 @0x51370 */
                        choice = 1;
                    else
                        choice = -1;        /* 0x5137c b 0x514f0 */
                    if (choice >= 0 &&
                        REWARD_OPT_KIND[choice] == 0) {  /* path A */
                        int r = rng_get(8); /* 0x5144e */
                        r4 = (unsigned int)((r <= 7) ? REWARD_EQUIP_A[r]
                                                     : 0xFFFFu);
                    } else if (choice >= 0 &&
                               REWARD_OPT_KIND[choice] == 1) { /* path B */
                        int r = rng_get(8); /* 0x5148e */
                        r4 = (unsigned int)((r <= 7) ? REWARD_EQUIP_B[r]
                                                     : 0xFFFFu);
                    } else {
                        r4 = 0xFFFFu;       /* optKind raro o doble fallo */
                    }
                    if (choice >= 0) {
                        /* comun @0x514ca: ajuste por V = GRP[u[+2]][0]. */
                        const unsigned char *g =
                            GRP_TABLE + rd_s16(u + 2) * 0x1a;
                        unsigned int V = (unsigned int)rd_u16(g);
                        if ((unsigned short)(V - 3) <= 2)
                            r4 = (r4 + 1) & 0xFFFFu;
                        else if ((int)(short)V == 7)
                            r4 = (r4 + 1) & 0xFFFFu;
                        else if ((int)(short)V == 6)
                            r4 = (r4 + 2) & 0xFFFFu;
                    }
                    /* tail kind 2 @0x514f0: ajuste por nivel (u90) y B'. */
                    {
                        int u90 = (int)(short)rd_s16(u + 0x90);
                        if (u90 > 0x3c)             /* 0x514fa */
                            r4 = (r4 + (unsigned int)rng_get(3)) & 0xFFFFu;
                        else if (u90 > 0x1e)        /* 0x514fe */
                            r4 = (r4 + (unsigned int)rng_get(2)) & 0xFFFFu;
                        if (slot20 == 2)            /* 0x5150e */
                            r4 = (r4 + (unsigned int)rng_get(3)) & 0xFFFFu;
                    }
                    break;
                }
                case 3:                     /* 0x513bc */
                    if (!rng_decide_rate(10)) {
                        goto next;          /* 0x513c6 b 0x515e4 */
                    }
                    r4 = (unsigned int)rd_u16(GRP_TABLE +
                                              rd_s16(u + 2) * 0x1a + 0xe);
                    break;
                case 4:                     /* 0x51522 */
                    if (rng_decide_rate(0x32))
                        r4 = 0x31b;         /* 0x515e0 */
                    else
                        goto next;          /* 0x5152c b 0x515e4 */
                    break;
                case 5:                     /* 0x5152e */
                    r4 = (unsigned int)rd_u16(GRP_TABLE +
                                              rd_s16(u + 2) * 0x1a + 0xc);
                    break;
                }
                /* comun @0x5153e */
                {
                    int item = (int)(short)r4;
                    if (item == -1)         /* 0x51542..44 */
                        goto next;
                    slot20 = item;          /* [sp+0x20] @0x5154c */
                    count = 1;              /* [sp+0x18] = 1 @0x5154e */
                    if (item == -2) {       /* 0x51550: camino dinero */
                        unsigned int c = ((unsigned int)rd_u16(u + 0x90) +
                                          2u) & 0xFFFFu;
                        int q1 = (int)(short)c / 10;  /* __divsi3 @0x51568 */
                        int f = rng_fluctuant(q1);    /* 0x5156c */
                        int v;
                        int prod, q2;
                        c = (c + (unsigned int)f) & 0xFFFFu;
                        v = (int)(short)*env->money_v;
                        prod = (int)(short)c * v;     /* muls @0x51588 */
                        q2 = prod / 100;    /* __divsi3 @0x5158c */
                        c = (c + (unsigned int)q2) & 0xFFFFu;
                        count = (int)c;
                    }
                    if (kind == 1)          /* 0x5159a */
                        goto next;
                    env->set_drop_item(env->field_map, item,
                                       (int)(short)rd_s16(u + 0x92),
                                       (int)(short)rd_s16(u + 0x94),
                                       (short)count);
                }
            }
        next:
            i = (i + 1) & 0xFFFFu;          /* 0x515c2 */
            prev = kind;
        }
    }
}
