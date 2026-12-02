/* Golden de inventory.c. Driver: el test python siembra estado y compara
 * contra un espejo independiente calculado desde el ELF.
 *
 * Uso:
 *   inv_golden type <id>
 *   inv_golden check <cat> <max> <cur> <nfilled> <countper> <id> <count>
 *   inv_golden search <cat> <max> <cur> <nfilled> <countper> <id>
 *   inv_golden totals <cat> <max> <cur> <nfilled> <countper> <id>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"
#include "gamedata.h"

static unsigned char *arr_of(int cat)
{
    if (cat == 0)
        return &inven_main[0][0];
    if (cat == 1)
        return &inven_stuff[0][0];
    return &inven_card[0][0];
}

static int slots_of(int cat)
{
    if (cat == 0)
        return INVEN_MAIN_SLOTS;
    if (cat == 1)
        return INVEN_STUFF_SLOTS;
    return INVEN_CARD_SLOTS;
}

static unsigned char *max_of(int cat)
{
    if (cat == 0)
        return &inven_main_max_size;
    if (cat == 1)
        return &inven_stuff_max_size;
    return &inven_card_max_size;
}

static unsigned char *cur_of(int cat)
{
    if (cat == 0)
        return &inven_main_cur_size;
    if (cat == 1)
        return &inven_stuff_cur_size;
    return &inven_card_cur_size;
}

static void seed(int cat, int max, int cur, int nfilled, int countper, int id)
{
    unsigned char *arr = arr_of(cat);
    memset(arr, 0, (size_t)slots_of(cat) * INVEN_RECORD_STRIDE);
    *max_of(cat) = (unsigned char)max;
    *cur_of(cat) = (unsigned char)cur;
    inven_hook_byte_1101e1 = 0;
    for (int i = 0; i < nfilled; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        rec[0] = (unsigned char)(id & 0xFF);
        rec[1] = (unsigned char)((id >> 8) & 0xFF);
        rec[2] = (unsigned char)(countper & 0xFF);
        rec[3] = (unsigned char)((countper >> 8) & 0xFF);
    }
}

static void put_s16(unsigned char *p, int v)
{
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
}

static void stash_seed(int nstash, int sid, int scount)
{
    int i;
    memset(inven_stash, 0xFF, sizeof(inven_stash));
    inven_stash_max_size = 16;
    inven_stash_cur_size = (unsigned char)nstash;
    item_max_num = 50;
    for (i = 0; i < nstash; i++) {
        put_s16(inven_stash[i], sid);
        put_s16(inven_stash[i] + 2, scount);
    }
}

static void stash_dump(int n)
{
    int i;
    for (i = 0; i < n; i++) {
        unsigned char *rec = inven_stash[i];
        printf(" %d:%d",
               (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8)),
               (unsigned)rec[2] | ((unsigned)rec[3] << 8));
    }
    printf(" | %d", inven_stash_cur_size);
}

static void cat_seed(int cat, int max, int cur, int n, int id, int count)
{
    unsigned char *arr = arr_of(cat);
    int i;
    memset(arr, 0xFF, (size_t)slots_of(cat) * INVEN_RECORD_STRIDE);
    *max_of(cat) = (unsigned char)max;
    *cur_of(cat) = (unsigned char)cur;
    for (i = 0; i < n; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        put_s16(rec, id);
        put_s16(rec + 2, count);
    }
}

static char strip_log[64];
static int strip_loglen;
static int strip_cs_ret;

static void slog(char c, int v)
{
    static const char hex[] = "0123456789ABCDEF";

    strip_log[strip_loglen++] = c;
    strip_log[strip_loglen++] = hex[(v >> 4) & 0xf];
    strip_log[strip_loglen++] = hex[v & 0xf];
}

static void s_free_helmet(void *u) { (void)u; slog('h', 0); }
static void s_free_sword(void *u) { (void)u; slog('s', 0); }
static void s_free_shield(void *u) { (void)u; slog('d', 0); }
static void s_chg_armor(void *u, int v) { (void)u; slog('a', v); }
static void s_chg_rh(void *u, int v) { (void)u; slog('r', v); }
static void s_chg_lh(void *u, int v) { (void)u; slog('l', v); }
static void s_chg_boots(void *u, int v) { (void)u; slog('b', v); }
static void s_chg_etc(void *u, int v) { (void)u; slog('e', v); }
static void s_chg_head(void *u, int v) { (void)u; slog('H', v); }
static void s_chg_body(void *u, int v) { (void)u; slog('B', v); }
static void s_chg_anim(void *u, int v) { (void)u; slog('A', v); }
static void s_reset_stat(void *u) { (void)u; slog('R', 0); }
static int s_get_cs(void) { return strip_cs_ret; }
static int s_get_wtype(void) { return 0x57; }

static int *wear_msg_log;
static int *wear_msg_n;

static char gather_log[256];
static int gather_loglen;

static void glog(const char *fmt, int a, int b, int c)
{
    gather_loglen += sprintf(gather_log + gather_loglen, fmt, a, b, c);
}

static void g_remove(int id, int n, int idx)
{
    glog("R%d,%d,%d;", id, n, idx);
}

static void g_put(int id, int n, int flag)
{
    (void)flag;
    glog("P%d,%d,0;", id, n, 0);
}

static InvenGatherEnv gather_env;

static void s_wear_popup(int a, int b, int msg, int color, int e, int f)
{
    (void)a; (void)b; (void)color; (void)e; (void)f;
    wear_msg_log[(*wear_msg_n)++] = msg;
}

static unsigned int grpid_seed;

static int test_rng(int n)
{
    unsigned int v;

    grpid_seed = grpid_seed * 2654435761u + 12345u;
    v = grpid_seed & 0x7fffffffu;
    return n > 0 ? (int)(v % (unsigned int)n) : 0;
}

static void cat_dump(int cat, int n)
{
    unsigned char *arr = arr_of(cat);
    int i;
    for (i = 0; i < n; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        printf(" %d:%d",
               (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8)),
               (unsigned)rec[2] | ((unsigned)rec[3] << 8));
    }
    printf(" | %d", *cur_of(cat));
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "uso insuficiente\n");
        return 2;
    }
    if (!strcmp(argv[1], "type")) {
        printf("%d\n", inven_get_item_inven_type(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "eqgroup") && argc == 5) {
        inven_equip_max_size = 8;
        inven_equip_cur_size = 0;
        memset(inven_equip, 0xFF, sizeof(inven_equip));
        put_s16(inven_equip[3], atoi(argv[2]));
        put_s16(inven_equip[4], atoi(argv[3]));
        printf("%d\n", inven_check_equip_group_type(atoi(argv[4])));
        return 0;
    }
    if (!strcmp(argv[1], "eqrh") && argc == 4) {
        inven_equip_max_size = 8;
        inven_equip_cur_size = 0;
        memset(inven_equip, 0xFF, sizeof(inven_equip));
        put_s16(inven_equip[3], atoi(argv[2]));
        printf("%d\n", inven_check_righthand_equip_group_type(atoi(argv[3])));
        return 0;
    }
    if (!strcmp(argv[1], "eqlh") && argc == 4) {
        inven_equip_max_size = 8;
        inven_equip_cur_size = 0;
        memset(inven_equip, 0xFF, sizeof(inven_equip));
        put_s16(inven_equip[4], atoi(argv[2]));
        printf("%d\n", inven_check_lefthand_equip_group_type(atoi(argv[3])));
        return 0;
    }
    if ((!strcmp(argv[1], "blksock") || !strcmp(argv[1], "emptysock")) &&
        argc >= 3) {
        unsigned char buf[16];
        memset(buf, 0, sizeof(buf));
        if (!strcmp(argv[2], "null")) {
            if (!strcmp(argv[1], "blksock"))
                printf("%d\n", inven_check_block_socket(0));
            else
                printf("%d\n", inven_check_empty_socket(0));
            return 0;
        }
        put_s16(buf, atoi(argv[2]));
        buf[4] = (unsigned char)atoi(argv[3]);
        if (!strcmp(argv[1], "blksock")) {
            printf("%d\n", inven_check_block_socket(buf));
        } else {
            int i;
            for (i = 0; i < 3; i++)
                put_s16(buf + 6 + i * 2, atoi(argv[4 + i]));
            printf("%d\n", inven_check_empty_socket(buf));
        }
        return 0;
    }
    if (!strcmp(argv[1], "sstash") && argc == 5) {
        unsigned char *r;
        stash_seed(atoi(argv[2]), atoi(argv[3]), 1);
        r = inven_search_item_from_stash(atoi(argv[4]));
        if (!r)
            printf("-1\n");
        else
            printf("%d\n", (int)(r - &inven_stash[0][0]) / INVEN_RECORD_STRIDE);
        return 0;
    }
    if (!strcmp(argv[1], "rstash") && argc == 6) {
        int cur = atoi(argv[2]);
        int nid = atoi(argv[3]);
        int id = atoi(argv[4]);
        int i;
        stash_seed(cur, id, 1);
        for (i = nid; i < cur; i++)
            put_s16(inven_stash[i], id + 1);
        inven_remove_stash_item(atoi(argv[5]));
        printf("%d", inven_stash_cur_size);
        stash_dump(cur);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "tostash") && argc == 8) {
        int cat = atoi(argv[2]);
        int nA = atoi(argv[3]);
        int countA = atoi(argv[4]);
        int idx = atoi(argv[5]);
        int id = atoi(argv[6]);
        int nstash = atoi(argv[7]);
        int ret;
        cat_seed(cat, 10, nA, nA, id, countA);
        stash_seed(nstash, nstash ? id + 1 : 0, 1);
        ret = inven_move_item_to_stash(arr_of(cat), idx);
        printf("%d |", ret);
        stash_dump(16);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "tostash2") && argc == 9) {
        int cat = atoi(argv[2]);
        int nA = atoi(argv[3]);
        int countA = atoi(argv[4]);
        int idx = atoi(argv[5]);
        int id = atoi(argv[6]);
        int nstash = atoi(argv[7]);
        int scount = atoi(argv[8]);
        int ret;
        cat_seed(cat, 10, nA, nA, id, countA);
        stash_seed(nstash, id, scount);
        ret = inven_move_item_to_stash(arr_of(cat), idx);
        printf("%d |", ret);
        stash_dump(16);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "fromstash") && argc == 9) {
        int cat = atoi(argv[2]);
        int id = atoi(argv[3]);
        int scount = atoi(argv[4]);
        int idx = atoi(argv[5]);
        int nmain = atoi(argv[6]);
        int mcount = atoi(argv[7]);
        int mmax = atoi(argv[8]);
        int ret;
        memset(inven_stash, 0xFF, sizeof(inven_stash));
        inven_stash_max_size = 16;
        inven_stash_cur_size = (unsigned char)(idx + 1);
        put_s16(inven_stash[idx], id);
        put_s16(inven_stash[idx] + 2, scount);
        cat_seed(cat, mmax, nmain, nmain, id, mcount);
        ret = inven_move_item_from_stash(idx);
        printf("%d |", ret);
        cat_dump(cat, mmax);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "stash") && argc == 9) {
        int max = atoi(argv[2]);
        int cur = atoi(argv[3]);
        int per = atoi(argv[4]);
        int nmain = atoi(argv[5]);
        int nstash = atoi(argv[6]);
        int id = atoi(argv[7]);
        int i;
        memset(inven_main, 0, sizeof(inven_main));
        memset(inven_stuff, 0, sizeof(inven_stuff));
        memset(inven_card, 0, sizeof(inven_card));
        inven_main_max_size = 16;
        inven_main_cur_size = (unsigned char)nmain;
        inven_stuff_max_size = 8;
        inven_stuff_cur_size = 0;
        inven_card_max_size = 8;
        inven_card_cur_size = 0;
        memset(inven_stash, 0xFF, sizeof(inven_stash));
        inven_stash_max_size = (unsigned char)max;
        inven_stash_cur_size = (unsigned char)cur;
        item_max_num = (short)per;
        for (i = 0; i < nmain; i++)
            put_s16(inven_main[i], id);
        for (i = 0; i < nstash; i++)
            put_s16(inven_stash[i], id);
        printf("%d\n", inven_check_full_stash(id, atoi(argv[8])));
        return 0;
    }
    if (!strcmp(argv[1], "settype") && argc == 3) {
        printf("%d\n", inven_get_set_item_type_id(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "setcount") && argc == 19) {
        int i;
        memset(inven_equip, 0, sizeof(inven_equip));
        for (i = 0; i < 8; i++) {
            put_s16(inven_equip[i], atoi(argv[3 + i * 2]));
            inven_equip[i][0x12] = (unsigned char)atoi(argv[4 + i * 2]);
        }
        printf("%d\n", inven_equip_set_item_type_count(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "limitval") && argc == 4) {
        printf("%d\n", inven_equip_limit_value(atoi(argv[2]),
                                               atoi(argv[3])));
        return 0;
    }
    if (!strcmp(argv[1], "grpid") && argc == 5) {
        grpid_seed = (unsigned)atoi(argv[4]);
        inven_rng = test_rng;
        printf("%d\n", inven_get_equip_group_item_id(atoi(argv[2]),
                                                     atoi(argv[3])));
        return 0;
    }
    if (!strcmp(argv[1], "eqpos") && argc == 3) {
        unsigned char buf[4];

        put_s16(buf, atoi(argv[2]));
        printf("%d\n", inven_get_equip_item_pos_from_inven_item(buf));
        return 0;
    }
    if (!strcmp(argv[1], "eqlev") && argc == 5) {
        grpid_seed = (unsigned)atoi(argv[4]);
        inven_rng = test_rng;
        printf("%d\n", inven_get_equip_item_with_enemy_level(
                           atoi(argv[2]), atoi(argv[3])));
        return 0;
    }
    if (!strcmp(argv[1], "ct") && argc >= 6) {
        int id = atoi(argv[3]);
        int n = atoi(argv[5]);
        int i, ret = 0;

        if ((argc - 6) != n * 4) {
            fprintf(stderr, "uso insuficiente\n");
            return 2;
        }
        memset(inven_cooltime, 0, sizeof(inven_cooltime));
        for (i = 0; i < n; i++) {
            unsigned char *p = inven_cooltime[i];
            int rid = atoi(argv[7 + i * 4]);
            int c6 = atoi(argv[8 + i * 4]);
            int c8 = atoi(argv[9 + i * 4]);

            p[0] = (unsigned char)atoi(argv[6 + i * 4]);
            p[2] = (unsigned char)(rid & 0xFF);
            p[3] = (unsigned char)((rid >> 8) & 0xFF);
            p[6] = (unsigned char)(c6 & 0xFF);
            p[7] = (unsigned char)((c6 >> 8) & 0xFF);
            p[8] = (unsigned char)(c8 & 0xFF);
            p[9] = (unsigned char)((c8 >> 8) & 0xFF);
        }
        inven_cooltime_counter = atoi(argv[4]);
        if (!strcmp(argv[2], "use")) {
            ret = inven_check_item_use(id);
        } else {
            inven_set_same_group_type_cooltime(id);
            ret = 0;
        }
        printf("%d %d", ret, inven_cooltime_counter);
        for (i = 0; i < 10; i++) {
            unsigned char *p = inven_cooltime[i];

            printf(" %d:%d:%d:%d",
                   (signed char)p[0],
                   (short)((unsigned)p[2] | ((unsigned)p[3] << 8)),
                   (short)((unsigned)p[6] | ((unsigned)p[7] << 8)),
                   (short)((unsigned)p[8] | ((unsigned)p[9] << 8)));
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "strip") && argc == 9) {
        int idx = atoi(argv[2]);
        int max = atoi(argv[3]);
        int cur = atoi(argv[4]);
        int cs = atoi(argv[5]);
        int id = atoi(argv[6]);
        int p12 = atoi(argv[7]);
        int nocc = atoi(argv[8]);
        int i, ret;
        static InvenStripEnv env;
        int dummy_unit = 0;

        memset(inven_main, 0xFF, sizeof(inven_main));
        memset(inven_equip, 0xFF, sizeof(inven_equip));
        memset(inven_char_set_data, 0, sizeof(inven_char_set_data));
        inven_main_max_size = (unsigned char)max;
        inven_main_cur_size = (unsigned char)cur;
        for (i = 0; i < nocc; i++) {
            inven_main[i][0] = 100;
            inven_main[i][1] = 0;
        }
        if (idx >= 0 && idx < 8) {
            for (i = 0; i < INVEN_RECORD_STRIDE; i++)
                inven_equip[idx][i] = (unsigned char)(i * 7 + 3);
            inven_equip[idx][0] = (unsigned char)(id & 0xFF);
            inven_equip[idx][1] = (unsigned char)((id >> 8) & 0xFF);
            inven_equip[idx][0x12] = (unsigned char)p12;
        }
        if (cs >= 0) {
            inven_char_set_data[cs * 8 + 0] = (unsigned char)(cs * 3 + 0x10);
            inven_char_set_data[cs * 8 + 1] = (unsigned char)((cs * 3 + 0x10) >> 8);
            inven_char_set_data[cs * 8 + 2] = (unsigned char)(cs * 5 + 0x20);
            inven_char_set_data[cs * 8 + 4] = (unsigned char)(cs * 7 + 0x30);
            inven_char_set_data[cs * 8 + 5] = (unsigned char)((cs * 7 + 0x30) >> 8);
        }
        env.free_my_helmet = s_free_helmet;
        env.free_my_sword = s_free_sword;
        env.free_my_shield = s_free_shield;
        env.change_armor = s_chg_armor;
        env.change_righthand = s_chg_rh;
        env.change_lefthand = s_chg_lh;
        env.change_boots = s_chg_boots;
        env.change_etc_layer = s_chg_etc;
        env.change_head = s_chg_head;
        env.change_body = s_chg_body;
        env.change_set_anim = s_chg_anim;
        env.reset_my_stat = s_reset_stat;
        env.get_char_set_type = s_get_cs;
        env.get_current_weapon_type = s_get_wtype;
        strip_loglen = 0;
        strip_cs_ret = cs;
        inven_cur_weapon_type = 0;
        ret = inven_strip_item(&dummy_unit, idx, &env);
        printf("%d %u %s ", ret, (unsigned)inven_main_cur_size, strip_log);
        for (i = 0; i < INVEN_RECORD_STRIDE; i++)
            printf("%02x", inven_main[cur][i]);
        if (idx >= 0 && idx < 8)
            printf(" %d", (short)((unsigned)inven_equip[idx][0] |
                                  ((unsigned)inven_equip[idx][1] << 8)));
        else
            printf(" NA");
        printf(" %u\n", (unsigned)inven_cur_weapon_type);
        return 0;
    }
    if (!strcmp(argv[1], "miidx") && argc == 3) {
        short v = (short)atoi(argv[2]);

        inven_main_sel_ptr = &v;
        printf("%d\n", inven_get_main_item_index());
        return 0;
    }
    if (!strcmp(argv[1], "addgem") && argc == 4) {
        inven_gem_count = atoi(argv[2]);
        inven_add_gem(atoi(argv[3]));
        printf("%d\n", inven_gem_count);
        return 0;
    }
    if (!strcmp(argv[1], "wearchk") && argc == 15) {
        int id = atoi(argv[2]);
        int p2 = atoi(argv[3]);
        unsigned char rec[INVEN_RECORD_STRIDE];
        int msg_log[8];
        int msg_n = 0;
        static InvenWearCheckEnv env;
        int i, ret;
        unsigned char unitbuf[0x100];

        memset(rec, 0, sizeof(rec));
        rec[0] = (unsigned char)(id & 0xFF);
        rec[1] = (unsigned char)((id >> 8) & 0xFF);
        rec[0x10] = (unsigned char)(atoi(argv[9]) & 0xFF);
        rec[0x11] = (unsigned char)((atoi(argv[9]) >> 8) & 0xFF);
        inven_hero_class = (unsigned char)atoi(argv[4]);
        memset(inven_wear_flags, 0, sizeof(inven_wear_flags));
        inven_wear_flags[0x42] = (unsigned char)atoi(argv[5]);
        inven_wear_flags[0x44] = (unsigned char)atoi(argv[6]);
        memset(inven_equip, 0xFF, sizeof(inven_equip));
        inven_equip[3][0] = (unsigned char)(atoi(argv[7]) & 0xFF);
        inven_equip[3][1] = (unsigned char)((atoi(argv[7]) >> 8) & 0xFF);
        memset(unitbuf, 0, sizeof(unitbuf));
        unitbuf[0x90] = (unsigned char)(atoi(argv[8]) & 0xFF);
        unitbuf[0x91] = (unsigned char)((atoi(argv[8]) >> 8) & 0xFF);
        inven_hero_unit = unitbuf;
        memset(inven_job_allow, 1, sizeof(inven_job_allow));
        if (id >= 0 && id < 868)
            inven_job_allow[(signed char)ITEM_DATA[id * 9]] =
                (unsigned char)atoi(argv[14]);
        for (i = 0; i < 4; i++)
            inven_wear_min_lvl[i] = (unsigned short)atoi(argv[10 + i]);
        env.set_popup_info = s_wear_popup;
        wear_msg_log = msg_log;
        wear_msg_n = &msg_n;
        ret = inven_check_wear_item(rec, p2, &env);
        printf("%d", ret);
        for (i = 0; i < msg_n; i++)
            printf(" %d", msg_log[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "sort") && argc >= 3) {
        int mode = atoi(argv[2]);
        int nvals = argc - 3;
        unsigned char *recs;
        unsigned char *curp;
        short *arr;
        int maxn, i;

        switch (mode) {
        case 0: recs = inven_main[0]; curp = &inven_main_cur_size;
                arr = inven_sort_main; maxn = INVEN_MAIN_SLOTS; break;
        case 1: recs = inven_stuff[0]; curp = &inven_stuff_cur_size;
                arr = inven_sort_stuff; maxn = INVEN_STUFF_SLOTS; break;
        case 2: recs = inven_card[0]; curp = &inven_card_cur_size;
                arr = inven_sort_card; maxn = 96; break;
        case 3: recs = inven_stash[0]; curp = &inven_stash_cur_size;
                arr = inven_sort_stash; maxn = 64; break;
        case 5: recs = inven_aux3[0]; curp = &inven_aux3_cur_size;
                arr = inven_sort_aux3; maxn = 3; break;
        default:
            printf("-");              /* modo 4 / >5: sin efecto */
            for (i = 0; i < nvals; i++)
                printf(" %d", atoi(argv[3 + i]));
            printf("\n");
            return 0;
        }
        if (nvals > maxn)
            return 2;
        memset(recs, 0, (size_t)maxn * INVEN_RECORD_STRIDE);
        for (i = 0; i < nvals; i++) {
            int v = atoi(argv[3 + i]);

            recs[i * INVEN_RECORD_STRIDE] = (unsigned char)(v & 0xFF);
            recs[i * INVEN_RECORD_STRIDE + 1] =
                (unsigned char)((v >> 8) & 0xFF);
        }
        memset(arr, 0xEE, (size_t)maxn * sizeof(short));
        *curp = (unsigned char)nvals;
        inven_sort_inventory(mode);
        printf("%d", mode);
        for (i = 0; i < nvals; i++)
            printf(" %d", arr[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "gather") && argc >= 3) {
        int count = atoi(argv[2]);
        int npairs = (argc - 3) / 2;
        static unsigned char recs[128 * INVEN_RECORD_STRIDE];
        int i;

        if (count > 128 || npairs * 2 != argc - 3)
            return 2;
        memset(recs, 0, sizeof(recs));
        for (i = 0; i < npairs; i++) {
            int id = atoi(argv[3 + i * 2]);
            int cnt = atoi(argv[4 + i * 2]);

            recs[i * INVEN_RECORD_STRIDE] = (unsigned char)(id & 0xFF);
            recs[i * INVEN_RECORD_STRIDE + 1] =
                (unsigned char)((id >> 8) & 0xFF);
            recs[i * INVEN_RECORD_STRIDE + 2] = (unsigned char)(cnt & 0xFF);
            recs[i * INVEN_RECORD_STRIDE + 3] =
                (unsigned char)((cnt >> 8) & 0xFF);
        }
        gather_loglen = 0;
        gather_log[0] = 0;
        gather_env.remove_item_from_inven_use_idx = g_remove;
        gather_env.put_item_to_inven = g_put;
        inven_gather_overlap_item(recs, count, &gather_env);
        printf("%s ", gather_log);
        for (i = 0; i < count * INVEN_RECORD_STRIDE; i++)
            printf("%02X", recs[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "sitem") && argc >= 4) {
        int kind = atoi(argv[2]);
        int maxn = atoi(argv[3]);
        int npairs = (argc - 4) / 2;
        unsigned char *arr;
        unsigned char *curp;
        int i;

        if (npairs * 2 != argc - 4 || npairs > 128)
            return 2;
        if (kind <= 3) {
            static unsigned char *curs[4];

            curs[0] = &inven_main_cur_size;
            curs[1] = &inven_stuff_cur_size;
            curs[2] = &inven_card_cur_size;
            curs[3] = &inven_stash_cur_size;
            arr = arr_of(kind);
            curp = curs[kind];
        } else {
            arr = arr_of(0);
            curp = &inven_main_cur_size;
        }
        memset(arr, 0, (size_t)128 * INVEN_RECORD_STRIDE);
        for (i = 0; i < npairs; i++) {
            int id = atoi(argv[4 + i * 2]);
            int cnt = atoi(argv[5 + i * 2]);

            arr[i * INVEN_RECORD_STRIDE] = (unsigned char)(id & 0xFF);
            arr[i * INVEN_RECORD_STRIDE + 1] =
                (unsigned char)((id >> 8) & 0xFF);
            arr[i * INVEN_RECORD_STRIDE + 2] = (unsigned char)(cnt & 0xFF);
            arr[i * INVEN_RECORD_STRIDE + 3] =
                (unsigned char)((cnt >> 8) & 0xFF);
        }
        *curp = (unsigned char)npairs;
        gather_loglen = 0;
        gather_log[0] = 0;
        gather_env.remove_item_from_inven_use_idx = g_remove;
        gather_env.put_item_to_inven = g_put;
        inven_sort_item_inven(arr, npairs, maxn, kind, &gather_env);
        printf("%s ", gather_log);
        for (i = 0; i < npairs * INVEN_RECORD_STRIDE; i++)
            printf("%02X", arr[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "sall") && argc == 7) {
        int flag = atoi(argv[2]);
        int ns[4];
        unsigned char *arrs[4];
        int slots[4];
        int i, k;

        ns[0] = atoi(argv[3]); ns[1] = atoi(argv[4]);
        ns[2] = atoi(argv[5]); ns[3] = atoi(argv[6]);
        arrs[0] = &inven_main[0][0]; slots[0] = INVEN_MAIN_SLOTS;
        arrs[1] = &inven_stuff[0][0]; slots[1] = INVEN_STUFF_SLOTS;
        arrs[2] = &inven_card[0][0]; slots[2] = INVEN_CARD_SLOTS;
        arrs[3] = &inven_stash[0][0]; slots[3] = 64;
        grpid_seed = 1u;
        for (k = 0; k < 4; k++) {
            memset(arrs[k], 0, (size_t)slots[k] * INVEN_RECORD_STRIDE);
            for (i = 0; i < ns[k]; i++) {
                int id = test_rng(868);
                int cnt = test_rng(10) + 1;

                arrs[k][i * INVEN_RECORD_STRIDE] = (unsigned char)(id & 0xFF);
                arrs[k][i * INVEN_RECORD_STRIDE + 1] =
                    (unsigned char)((id >> 8) & 0xFF);
                arrs[k][i * INVEN_RECORD_STRIDE + 2] =
                    (unsigned char)(cnt & 0xFF);
                arrs[k][i * INVEN_RECORD_STRIDE + 3] =
                    (unsigned char)((cnt >> 8) & 0xFF);
            }
        }
        inven_main_cur_size = (unsigned char)ns[0];
        inven_stuff_cur_size = (unsigned char)ns[1];
        inven_card_cur_size = (unsigned char)ns[2];
        inven_stash_cur_size = (unsigned char)ns[3];
        gather_loglen = 0;
        gather_log[0] = 0;
        gather_env.remove_item_from_inven_use_idx = g_remove;
        gather_env.put_item_to_inven = g_put;
        inven_sort_all_item_inven(flag, &gather_env);
        printf("%s", gather_log);
        for (k = 0; k < 4; k++) {
            printf(" |");
            for (i = 0; i < ns[k] * INVEN_RECORD_STRIDE; i++)
                printf("%02X", arrs[k][i]);
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "aloot") && argc == 3) {
        inven_set_auto_loot_state(atoi(argv[2]));
        printf("%d\n", inven_autoloot_state);
        return 0;
    }
    if (!strcmp(argv[1], "rmi") && argc >= 10) {
        int cat = atoi(argv[2]);
        int id = atoi(argv[3]);
        int n = atoi(argv[4]);
        int idx = atoi(argv[5]);
        int asf = atoi(argv[6]);
        int npairs = atoi(argv[7]);
        int base = 8 + npairs * 2;
        int nct, i, k, cur, ret;
        unsigned char *arr = arr_of(cat);

        if (npairs < 0 || npairs > 100)
            return 2;
        if (argc < base + 1)
            return 2;
        nct = atoi(argv[base]);
        if (nct < 0 || nct > 8 || argc != base + 1 + nct * 5)
            return 2;
        memset(arr, 0, (size_t)slots_of(cat) * INVEN_RECORD_STRIDE);
        *max_of(cat) = (unsigned char)(cat == 0 ? 112 : cat == 1 ? 32 : 104);
        *cur_of(cat) = (unsigned char)npairs;
        memset(inven_cooltime, 0, sizeof(inven_cooltime));
        for (i = 0; i < npairs; i++) {
            put_s16(arr + i * INVEN_RECORD_STRIDE, atoi(argv[8 + i * 2]));
            put_s16(arr + i * INVEN_RECORD_STRIDE + 2, atoi(argv[9 + i * 2]));
        }
        for (k = 0; k < nct; k++) {
            int o = base + 1 + k * 5;

            inven_cooltime[k][0] = (unsigned char)(atoi(argv[o]) & 0xFF);
            put_s16(inven_cooltime[k] + 2, atoi(argv[o + 1]));
            put_s16(inven_cooltime[k] + 4, atoi(argv[o + 2]));
            put_s16(inven_cooltime[k] + 6, atoi(argv[o + 3]));
            put_s16(inven_cooltime[k] + 8, atoi(argv[o + 4]));
        }
        inven_main_autosort_flag = (unsigned char)asf;
        inven_autoloot_state = 7;
        ret = inven_remove_item_from_inven_use_idx(id, n, idx);
        printf("R%d A%d S", ret, inven_autoloot_state);
        cur = *cur_of(cat);
        if (cat == 0 && asf != 0) {
            for (i = 0; i < cur && i < 112; i++)
                printf(" %d", inven_sort_main[i]);
        }
        printf(" C");
        for (k = 0; k < 8; k++)
            for (i = 0; i < 0xa; i++)
                printf("%02X", inven_cooltime[k][i]);
        printf(" I");
        for (i = 0; i < cur * INVEN_RECORD_STRIDE; i++)
            printf("%02X", arr[i]);
        printf("\n");
        return 0;
    }
    if ((!strcmp(argv[1], "rss") || !strcmp(argv[1], "rssi")) && argc >= 7) {
        int by_id = !strcmp(argv[1], "rssi");
        int arg0 = atoi(argv[2]);
        int ns[3];
        unsigned char *arrs[3];
        int slots3[3];
        int nct, i, k;

        ns[0] = atoi(argv[3]); ns[1] = atoi(argv[4]);
        ns[2] = atoi(argv[5]);
        nct = atoi(argv[6]);
        if (nct < 0 || nct > 8 || argc != 7 + nct * 5)
            return 2;
        arrs[0] = &inven_main[0][0]; slots3[0] = INVEN_MAIN_SLOTS;
        arrs[1] = &inven_stuff[0][0]; slots3[1] = INVEN_STUFF_SLOTS;
        arrs[2] = &inven_card[0][0]; slots3[2] = INVEN_CARD_SLOTS;
        grpid_seed = 1u;
        for (k = 0; k < 3; k++) {
            memset(arrs[k], 0, (size_t)slots3[k] * INVEN_RECORD_STRIDE);
            for (i = 0; i < ns[k]; i++) {
                int id = test_rng(868);
                int cnt = test_rng(10) + 1;

                arrs[k][i * INVEN_RECORD_STRIDE] = (unsigned char)(id & 0xFF);
                arrs[k][i * INVEN_RECORD_STRIDE + 1] =
                    (unsigned char)((id >> 8) & 0xFF);
                arrs[k][i * INVEN_RECORD_STRIDE + 2] =
                    (unsigned char)(cnt & 0xFF);
                arrs[k][i * INVEN_RECORD_STRIDE + 3] =
                    (unsigned char)((cnt >> 8) & 0xFF);
            }
        }
        inven_main_cur_size = (unsigned char)ns[0];
        inven_stuff_cur_size = (unsigned char)ns[1];
        inven_card_cur_size = (unsigned char)ns[2];
        memset(inven_cooltime, 0, sizeof(inven_cooltime));
        for (k = 0; k < nct; k++) {
            int o = 7 + k * 5;

            inven_cooltime[k][0] = (unsigned char)(atoi(argv[o]) & 0xFF);
            put_s16(inven_cooltime[k] + 2, atoi(argv[o + 1]));
            put_s16(inven_cooltime[k] + 4, atoi(argv[o + 2]));
            put_s16(inven_cooltime[k] + 6, atoi(argv[o + 3]));
            put_s16(inven_cooltime[k] + 8, atoi(argv[o + 4]));
        }
        if (by_id)
            inven_reset_slot_sum_item_id(arg0);
        else
            inven_reset_slot_sum(arg0);
        printf("C");
        for (k = 0; k < 8; k++)
            for (i = 0; i < 0xa; i++)
                printf("%02X", inven_cooltime[k][i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "sidx") && argc >= 4) {
        int count = atoi(argv[2]);
        int npairs = atoi(argv[3]);
        int base = 4 + npairs * 2;
        int nct = 0;
        int id, i;
        unsigned char *arr = &inven_main[0][0];

        (void)nct;
        if (npairs < 0 || npairs > 100 || argc < base + 1)
            return 2;
        id = atoi(argv[base]);
        memset(arr, 0, (size_t)INVEN_MAIN_SLOTS * INVEN_RECORD_STRIDE);
        for (i = 0; i < npairs; i++) {
            put_s16(arr + i * INVEN_RECORD_STRIDE, atoi(argv[4 + i * 2]));
            put_s16(arr + i * INVEN_RECORD_STRIDE + 2, atoi(argv[5 + i * 2]));
        }
        printf("%d\n", inven_search_item_idx(arr, count, id));
        return 0;
    }
    if (!strcmp(argv[1], "rmi2") && argc >= 10) {
        int cat = atoi(argv[2]);
        int id = atoi(argv[3]);
        int n = atoi(argv[4]);
        int asf = atoi(argv[5]);
        int maxv = atoi(argv[6]);
        int curv = atoi(argv[7]);
        int npairs = atoi(argv[8]);
        int base = 9 + npairs * 2;
        int nct, i, k, cur, ret;
        unsigned char *arr = arr_of(cat);

        if (npairs < 0 || npairs > 100 || argc < base + 1)
            return 2;
        nct = atoi(argv[base]);
        if (nct < 0 || nct > 8 || argc != base + 1 + nct * 5)
            return 2;
        memset(arr, 0, (size_t)slots_of(cat) * INVEN_RECORD_STRIDE);
        *max_of(cat) = (unsigned char)maxv;
        *cur_of(cat) = (unsigned char)curv;
        memset(inven_cooltime, 0, sizeof(inven_cooltime));
        for (i = 0; i < npairs; i++) {
            put_s16(arr + i * INVEN_RECORD_STRIDE, atoi(argv[9 + i * 2]));
            put_s16(arr + i * INVEN_RECORD_STRIDE + 2, atoi(argv[10 + i * 2]));
        }
        for (k = 0; k < nct; k++) {
            int o = base + 1 + k * 5;

            inven_cooltime[k][0] = (unsigned char)(atoi(argv[o]) & 0xFF);
            put_s16(inven_cooltime[k] + 2, atoi(argv[o + 1]));
            put_s16(inven_cooltime[k] + 4, atoi(argv[o + 2]));
            put_s16(inven_cooltime[k] + 6, atoi(argv[o + 3]));
            put_s16(inven_cooltime[k] + 8, atoi(argv[o + 4]));
        }
        inven_main_autosort_flag = (unsigned char)asf;
        inven_autoloot_state = 7;
        ret = inven_remove_item_from_inven(id, n);
        printf("R%d A%d S", ret, inven_autoloot_state);
        cur = *cur_of(cat);
        if (cat == 0 && asf != 0) {
            for (i = 0; i < cur && i < 112; i++)
                printf(" %d", inven_sort_main[i]);
        }
        printf(" C");
        for (k = 0; k < 8; k++)
            for (i = 0; i < 0xa; i++)
                printf("%02X", inven_cooltime[k][i]);
        printf(" I");
        for (i = 0; i < cur * INVEN_RECORD_STRIDE; i++)
            printf("%02X", arr[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "gsi") && argc >= 5) {
        int gate = atoi(argv[2]);
        int narr = atoi(argv[3]);
        int base = 4 + narr;
        int nidx, i;

        if (narr < 0 || narr > 112 || argc < base + 1)
            return 2;
        nidx = atoi(argv[base]);
        if (nidx < 0 || argc != base + 1 + nidx)
            return 2;
        for (i = 0; i < 112; i++)
            inven_sort_main[i] = 0;
        for (i = 0; i < narr; i++)
            inven_sort_main[i] = (short)atoi(argv[4 + i]);
        inven_main_autosort_flag = (unsigned char)gate;
        for (i = 0; i < nidx; i++)
            printf(" %d", inven_get_sort_index(atoi(argv[base + 1 + i])));
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "usinit") && argc >= 8) {
        int sel = atoi(argv[2]);
        int nent = atoi(argv[3]);
        int base = 4 + nent * 4;
        int reqs[4], i;
        static short table[16 * 6];
        static short rq[4];

        if (nent < 1 || nent > 16 || argc != base + 4)
            return 2;
        for (i = 0; i < nent * 4; i++)
            table[i] = (short)atoi(argv[4 + i]);
        for (i = 0; i < 4; i++)
            reqs[i] = atoi(argv[base + i]);
        for (i = 0; i < 4; i++)
            rq[i] = (short)reqs[i];
        inven_use_stat_cur = table;
        inven_use_req0 = &rq[0];
        inven_use_req1 = &rq[1];
        inven_use_req2 = &rq[2];
        inven_use_req3 = &rq[3];
        inven_use_stat_sel = (unsigned char)sel;
        printf("%d\n", inven_check_use_stat_init());
        return 0;
    }
    if (!strcmp(argv[1], "food") && argc == 4) {
        int sel = atoi(argv[2]);

        if (sel < 0 || sel >= 278)
            return 2;
        inven_current_field_map = (short)sel;
        grpid_seed = (unsigned)atoi(argv[3]);
        inven_rng = test_rng;
        printf("%d\n", inven_get_food_group_item_id());
        return 0;
    }
    if (!strcmp(argv[1], "csk") && argc >= 3) {
        int nvals = atoi(argv[2]);
        static short vals[32];
        int i;

        if (nvals < 0 || nvals > 32 || argc != 3 + nvals)
            return 2;
        for (i = 0; i < nvals; i++)
            vals[i] = (short)atoi(argv[3 + i]);
        printf("%d\n", inven_get_crystal_socket_count(nvals ? vals : 0));
        return 0;
    }
    if (!strcmp(argv[1], "rcpall") && argc == 32) {
        int i;

        for (i = 0; i < 30; i++)
            inven_recipe_slot_used[i] = (unsigned char)atoi(argv[2 + i]);
        printf("%d\n", inven_is_recipe_all());
        return 0;
    }
    if (!strcmp(argv[1], "cardall") && argc >= 3) {
        int nids = atoi(argv[2]);
        int i;

        if (nids < 0 || nids > 104 || argc != 3 + nids)
            return 2;
        memset(inven_card, 0, (size_t)INVEN_CARD_SLOTS *
               INVEN_RECORD_STRIDE);
        for (i = 0; i < nids; i++)
            put_s16(inven_card[i], atoi(argv[3 + i]));
        printf("%d\n", inven_is_card_all());
        return 0;
    }
    if (!strcmp(argv[1], "icsi") && argc == 4) {
        inven_using_crystal_sel[0] = (short)atoi(argv[2]);
        inven_using_crystal_sel[1] = (short)atoi(argv[3]);
        inven_init_using_crystal_slot_info();
        printf("%d %d\n", inven_using_crystal_sel[0],
               inven_using_crystal_sel[1]);
        return 0;
    }
    if (!strcmp(argv[1], "cardit") && argc == 3) {
        printf("%d\n", inven_check_card_item(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "melt") && argc == 3) {
        printf("%d\n", inven_get_melting_result_item_id(atoi(argv[2])));
        return 0;
    }
    if (!strcmp(argv[1], "itline") && argc == 3) {
        inven_item_info_total_line = atoi(argv[2]);
        printf("%d\n", inven_get_item_info_total_line());
        return 0;
    }
    if (!strcmp(argv[1], "diy") && argc == 3) {
        inven_draw_item_info_start_y = atoi(argv[2]);
        printf("%d\n", inven_get_draw_item_info_start_y());
        return 0;
    }
    if (!strcmp(argv[1], "sitl") && argc == 3) {
        inven_set_item_info_total_line(atoi(argv[2]));
        printf("%d\n", inven_item_info_total_line);
        return 0;
    }
    if (argc < 8 || (!strcmp(argv[1], "check") && argc < 9)) {
        fprintf(stderr, "uso insuficiente\n");
        return 2;
    }
    int cat = atoi(argv[2]);
    int max = atoi(argv[3]);
    int cur = atoi(argv[4]);
    int nfilled = atoi(argv[5]);
    int countper = atoi(argv[6]);
    int id = atoi(argv[7]);
    seed(cat, max, cur, nfilled, countper, id);
    if (!strcmp(argv[1], "check")) {
        printf("%d\n", inven_check_full(id, atoi(argv[8])));
        return 0;
    }
    if (strcmp(argv[1], "search") && strcmp(argv[1], "totals") &&
        strcmp(argv[1], "put")) {
        fprintf(stderr, "modo desconocido: %s\n", argv[1]);
        return 2;
    }
    if (!strcmp(argv[1], "search")) {
        unsigned char *r = inven_search_item_from_inven(id);
        if (!r) {
            printf("-1\n");
        } else {
            printf("%d\n", (int)(r - arr_of(cat)) / INVEN_RECORD_STRIDE);
        }
        return 0;
    }
    if (!strcmp(argv[1], "totals")) {
        unsigned char *arr = arr_of(cat);
        printf("%d %d\n",
               inven_get_item_total_num(arr, max, id),
               inven_get_item_total_count(arr, max, id));
        return 0;
    }
    if (!strcmp(argv[1], "put")) {
        /* put <cat> <max> <cur> <nA> <countA> <nB> <countB> <nEmpty>
         *     <id> <count> <param2>
         * slots: nA x (id, countA), nB x (id+1, countB), nEmpty x (-1, 0),
         * resto 0 (fresh). Imprime: ret cur slots... hook */
        int nA = atoi(argv[5]);
        int countA = atoi(argv[6]);
        int nB = atoi(argv[7]);
        int countB = atoi(argv[8]);
        int nEmpty = atoi(argv[9]);
        int pid = atoi(argv[10]);
        int count = atoi(argv[11]);
        int param2 = atoi(argv[12]);
        unsigned char *arr = arr_of(cat);
        int i, ret;
        seed(cat, max, cur, 0, 0, 0);
        for (i = 0; i < nA; i++) {
            unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
            rec[0] = (unsigned char)(pid & 0xFF);
            rec[1] = (unsigned char)((pid >> 8) & 0xFF);
            rec[2] = (unsigned char)(countA & 0xFF);
            rec[3] = (unsigned char)((countA >> 8) & 0xFF);
        }
        for (i = 0; i < nB; i++) {
            unsigned char *rec = arr + (nA + i) * INVEN_RECORD_STRIDE;
            int id2 = pid + 1;
            rec[0] = (unsigned char)(id2 & 0xFF);
            rec[1] = (unsigned char)((id2 >> 8) & 0xFF);
            rec[2] = (unsigned char)(countB & 0xFF);
            rec[3] = (unsigned char)((countB >> 8) & 0xFF);
        }
        for (i = 0; i < nEmpty; i++) {
            unsigned char *rec = arr + (nA + nB + i) * INVEN_RECORD_STRIDE;
            rec[0] = rec[1] = 0xFF;
            rec[2] = rec[3] = 0;
        }
        ret = inven_put_item(pid, count, param2);
        printf("%d %d", ret, *cur_of(cat));
        for (i = 0; i < max; i++) {
            unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
            printf(" %d:%d", (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8)),
                   (unsigned)rec[2] | ((unsigned)rec[3] << 8));
        }
        printf(" %d\n", inven_hook_byte_1101e1);
        return 0;
    }
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
