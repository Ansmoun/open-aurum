/* Golden de setNewUnitAndItem @0x4d76c (contract_unidades §8, u527).
 *
 * CLI: setnewunit <seed> <cls> [n_used]
 * Monta tablas aleatorias deterministas (LCG 1103515245/12345) y llama
 * unitpool_set_new_unit_and_item con hooks que loguean cada llamada del
 * ASM en orden (P/W/S/R/H/K/G/L/B) y reproducen putItemToInven
 * (insercion en inventario de 8 records de 0x6a) + searchItemIdx.
 * Dump: HEROID/STATS/AVAIL/DETAIL/MAX/INVEN/CUT/NEXTMAP/COUNTS/INDEX/UNITS.
 * Espejo independiente: tests/setnewunitanditem_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unitpool.h"

static unsigned int lcg;

static unsigned int rnd(void)
{
    lcg = lcg * 1103515245u + 12345u;
    return lcg >> 16;
}

static unsigned char snuai_units[0x28 * 0x1e0];
static unsigned char snuai_counts[4];
static unsigned int snuai_index[0x50];
static unsigned char snuai_cbstat[8 * 0xc];
static unsigned char snuai_eqav[0x140];
static unsigned char snuai_eqdt[0x140];
static unsigned char snuai_cbitem[8 * 0xe];
static unsigned char snuai_inv[8 * 0x6a];
static unsigned char snuai_max[1];
static unsigned char snuai_savepos[1];
static short snuai_nextmap = -1;
static unsigned char snuai_select;
static unsigned char snuai_heroid;
static unsigned short snuai_str, snuai_dex, snuai_int, snuai_vit;
static unsigned char snuai_hav[17];
static unsigned char snuai_hdt[2];
static unsigned char snuai_alpha;
static unsigned int snuai_color;
static unsigned short snuai_alphaval;
static int snuai_share_n;

static void noop_u_i(unsigned char *u, int v)
{
    (void)u;
    (void)v;
}

static void hk_put(int id, int count, int a2)
{
    int s;

    printf("P %d %d %d\n", id, count, a2);
    for (s = 0; s < 8; s++) {
        unsigned char *rec = snuai_inv + s * 0x6a;
        int cnt = rec[2] | (rec[3] << 8);

        if (cnt == 0) {
            rec[0] = (unsigned char)(id & 0xff);
            rec[1] = (unsigned char)((id >> 8) & 0xff);
            rec[2] = (unsigned char)(count & 0xff);
            rec[3] = (unsigned char)((count >> 8) & 0xff);
            break;
        }
    }
}

static int hk_search(const unsigned char *arr, int max, int id)
{
    int i;

    for (i = 0; (signed char)i < (signed char)max; i++) {
        const unsigned char *rec = arr + i * 0x6a;
        int rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));

        if (rid == id)
            return i;
    }
    return -1;
}

static void hk_wear(unsigned char *unit, int idx, int slot)
{
    printf("W %d %d %d\n", unit[0], idx, slot);
}

static void hk_shield(unsigned char *unit)
{
    printf("S %d\n", unit[0]);
}

static void hk_reset(unsigned char *u)
{
    printf("R %d\n", u[0]);
}

static void hk_start(const UnitPoolEnv *pool, short *next_field_map)
{
    printf("H\n");
    unitpool_set_hero_start_pos(pool, next_field_map);
}

static void hk_rank(int pos)
{
    printf("K %d\n", pos);
}

static void hk_gems(void)
{
    printf("G\n");
}

static int hk_share(void)
{
    snuai_share_n++;
    printf("L %d\n", (snuai_share_n % 2) ? -1 : 0);
    return (snuai_share_n % 2) ? -1 : 0;
}

static void hk_buff(unsigned char *u)
{
    printf("B %d\n", u[0]);
}

int main(int argc, char **argv)
{
    UnitPoolEnv penv;
    SetNewUnitAndItemEnv env;
    int cls, n_used = 0, i;

    if (argc < 3) {
        fprintf(stderr, "setnewunit <seed> <cls> [n_used]\n");
        return 2;
    }
    lcg = (unsigned)strtoul(argv[1], 0, 0);
    cls = atoi(argv[2]);
    if (argc > 3)
        n_used = atoi(argv[3]);
    snuai_select = (unsigned char)cls;
    for (i = 0; i < (int)sizeof snuai_cbstat; i++)
        snuai_cbstat[i] = (unsigned char)rnd();
    for (i = 0; i < (int)sizeof snuai_eqav; i++) {
        unsigned int r = rnd();

        snuai_eqav[i] = (unsigned char)(r % 4 == 0 ? 0 :
                                        r % 4 == 1 ? 1 : 2 + ((r >> 8) % 2));
    }
    for (i = 0; i < (int)sizeof snuai_eqdt; i++)
        snuai_eqdt[i] = (unsigned char)(rnd() % 3);
    for (i = 0; i < 8 * 7; i++) {
        unsigned int r = rnd();
        unsigned int v = (r % 5 == 0) ? 0x8000u + (r & 0x7f) : (r & 0x3ff);

        snuai_cbitem[i * 2] = (unsigned char)(v & 0xff);
        snuai_cbitem[i * 2 + 1] = (unsigned char)((v >> 8) & 0xff);
    }
    snuai_max[0] = (unsigned char)(1 + rnd() % 8);
    snuai_savepos[0] = (unsigned char)rnd();
    memset(snuai_units, 0, sizeof snuai_units);
    memset(snuai_counts, 0, sizeof snuai_counts);
    memset(snuai_index, 0, sizeof snuai_index);
    memset(snuai_inv, 0, sizeof snuai_inv);
    for (i = 0; i < 0x28; i++)
        snuai_units[i * 0x1e0] = (unsigned char)i;
    for (i = 0; i < n_used && i < 0x28; i++)
        snuai_units[i * 0x1e0 + 0xd8] = 1;
    memset(&penv, 0, sizeof penv);
    penv.unit_counts = snuai_counts;
    penv.unit_index = (unsigned char *)snuai_index;
    penv.units = snuai_units;
    penv.set_my_stat = noop_u_i;
    memset(&env, 0, sizeof env);
    env.pool = &penv;
    env.select_unit_id = &snuai_select;
    env.hero_id = &snuai_heroid;
    env.hero_str1 = &snuai_str;
    env.hero_dex1 = &snuai_dex;
    env.hero_int1 = &snuai_int;
    env.hero_vit1 = &snuai_vit;
    env.class_base_stat = snuai_cbstat;
    env.equip_available = snuai_eqav;
    env.hero_equip_available = snuai_hav;
    env.equip_detail = snuai_eqdt;
    env.hero_equip_detail = snuai_hdt;
    env.class_base_item = snuai_cbitem;
    env.main_item_inven = snuai_inv;
    env.main_inven_max_size = snuai_max;
    env.current_save_pos = snuai_savepos;
    env.next_field_map = &snuai_nextmap;
    env.cut_scene_alpha = &snuai_alpha;
    env.cut_scene_color = &snuai_color;
    env.cut_scene_alpha_value = &snuai_alphaval;
    env.put_item_to_inven = hk_put;
    env.search_item_idx = hk_search;
    env.wear_item = hk_wear;
    env.free_my_shield = hk_shield;
    env.reset_my_stat = hk_reset;
    env.set_hero_start_pos = hk_start;
    env.init_ranking_score = hk_rank;
    env.load_gem_data_from_file = hk_gems;
    env.share_load_data = hk_share;
    env.init_unit_all_buff_info = hk_buff;
    unitpool_set_new_unit_and_item(&env);
    printf("HEROID %d\n", snuai_heroid);
    printf("STATS %d %d %d %d\n", snuai_str, snuai_vit, snuai_int,
           snuai_dex);
    printf("AVAIL");
    for (i = 0; i < 17; i++)
        printf(" %d", snuai_hav[i]);
    printf("\nDETAIL %d %d\n", snuai_hdt[0], snuai_hdt[1]);
    printf("MAX %d\n", snuai_max[0]);
    printf("INVEN");
    for (i = 0; i < 8; i++)
        printf(" %02x%02x%02x%02x", snuai_inv[i * 0x6a],
               snuai_inv[i * 0x6a + 1], snuai_inv[i * 0x6a + 2],
               snuai_inv[i * 0x6a + 3]);
    printf("\nCUT %d %u %d\n", snuai_alpha, snuai_color, snuai_alphaval);
    printf("NEXTMAP %d\n", snuai_nextmap);
    printf("COUNTS %d %d %d\n", snuai_counts[0], snuai_counts[1],
           snuai_counts[2]);
    printf("INDEX");
    for (i = 0; i < 0x50; i++)
        printf(" %u", snuai_index[i]);
    printf("\nUNITS");
    for (i = 0; i < (int)sizeof snuai_units; i++)
        printf("%02x", snuai_units[i]);
    printf("\n");
    return 0;
}
