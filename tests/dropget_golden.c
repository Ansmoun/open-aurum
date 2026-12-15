/* Golden de getDropItem 0x4e7f8 (u291). Compila tests/dropget_golden.c
 * + drop.c con STUBS de inven_put_item / item_get_weapon_type /
 * item_check_equip (escenificados; el asm llama 0x65178/0x63894 y este
 * golden prueba la logica propia de getDropItem). Uso:
 * dropget_golden <escenario>. Dump:
 * ret|id|particle|my|blade|gem|buf|displays|putargs|sil|dst(0x6a hex).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "drop.h"
#include "inventory.h"

static DropGetEnv env;
static char buf[0x100];
static unsigned char page0[8 * 0x6a];
static unsigned char cnt_p0;
static short map_id;
static unsigned char map_data[0x24 * 4];

static int put_ret_seq[8];
static int put_ret_n;
static int put_i;
static int put_log_n;
static int put_log[16];
static int wt_seq[8];
static int wt_n;
static int wt_i;
static int sil_n;
static int sil_log[16];
static int disp_n;
static char disp_txt[8][0x40];
static int disp_col[8];
static int ssi_n;
static int save_n;
static int free_n;
static int free_log[8];

int stub_put(int id, int count, int param_2)
{
    if (put_log_n < 16) {
        put_log[put_log_n * 3] = id;
        put_log[put_log_n * 3 + 1] = count;
        put_log[put_log_n * 3 + 2] = param_2;
    }
    put_log_n++;
    return put_ret_seq[put_i < put_ret_n ? put_i++ : put_ret_n - 1];
}

int stub_wt(int id)
{
    (void)id;
    return wt_seq[wt_i < wt_n ? wt_i++ : wt_n - 1];
}

int stub_check_equip(unsigned char t)
{
    (void)t;
    return 0;
}

static const char *stub_fmt(void) { return "%d:%s"; }
static const char *stub_loc(const char *k) { (void)k; return "L"; }
static void stub_disp(const char *t, int c)
{
    if (disp_n < 8) {
        snprintf(disp_txt[disp_n], 0x40, "%s", t ? t : "(null)");
        disp_col[disp_n] = c;
    }
    disp_n++;
}
static void stub_ssi(const char *m) { (void)m; ssi_n++; }
static void stub_save(void) { save_n++; }
static int stub_color(int c) { return c; }
static void stub_sil(unsigned char *dst, int id, int sub, int opt)
{
    (void)dst;
    if (sil_n < 16) {
        sil_log[sil_n * 4] = id;
        sil_log[sil_n * 4 + 1] = sub;
        sil_log[sil_n * 4 + 2] = opt;
        sil_log[sil_n * 4 + 3] = 0;
    }
    sil_n++;
}
static void stub_free(int idx)
{
    if (free_n < 8)
        free_log[free_n] = idx;
    free_n++;
}

static void dump(int ret, DropRecord *rec)
{
    int i;

    printf("%d|%d|%d|%d|%d|%d|%s|%d|", ret, rec->id, rec->particle,
           env.my_money, env.blade_money, env.my_gem, buf, disp_n);
    for (i = 0; i < disp_n && i < 8; i++)
        printf(i ? ",%s/%06x" : "%s/%06x", disp_txt[i], disp_col[i]);
    printf("|%d|", put_log_n);
    for (i = 0; i < put_log_n && i < 16; i += 3)
        printf(i ? ",%d/%d/%d" : "%d/%d/%d", put_log[i], put_log[i + 1],
               put_log[i + 2]);
    printf("|%d,%d,%d,%d|", sil_n, sil_log[0], sil_log[1], sil_log[2]);
    printf("%d|", free_n);
    for (i = 0; i < free_n && i < 8; i++)
        printf(i ? ",%d" : "%d", free_log[i]);
    printf("|");
    for (i = 0; i < 0x6a; i++)
        printf("%02x", page0[i]);
    printf("|%d\n", cnt_p0);
}

int main(int argc, char **argv)
{
    DropRecord rec;
    int scen, ret;

    if (argc != 2)
        return 2;
    scen = (int)strtol(argv[1], 0, 0);
    memset(&env, 0, sizeof env);
    memset(&rec, 0, sizeof rec);
    memset(page0, 0, sizeof page0);
    memset(map_data, 0, sizeof map_data);
    memset(buf, 0, sizeof buf);
    cnt_p0 = 1;
    map_id = 2;
    env.my_money = 100;
    env.blade_money = 200;
    env.my_gem = 5;
    env.cur_map_id = &map_id;
    env.map_data = map_data;
    env.name_buf = buf;
    env.key_str_1958 = "K1958";
    env.key_str_2044 = "K2044";
    env.sysmsg_full = "MSG_FULL";
    env.sysmsg_error = "MSG_ERR";
    env.inven_cnt_p0 = &cnt_p0;
    env.inven_page0 = page0;
    env.money_fmt = stub_fmt;
    env.loc_str = stub_loc;
    env.display_txt = stub_disp;
    env.set_simple_info = stub_ssi;
    env.save_gem_data = stub_save;
    env.get_item_str_color = stub_color;
    env.set_item_level = stub_sil;
    env.free_particle = stub_free;
    env.my_money = 100;
    env.blade_money = 200;
    env.my_gem = 5;

    switch (scen) {
    case 0:
        ret = drop_get_item(NULL, 0, &env);
        dump(ret, &rec);
        return 0;
    case 1:
        rec.id = -1;
        break;
    case 2:
        rec.id = -2;
        rec.count = 250;
        rec.particle = 7;
        map_data[2 * 0x24] = 1;
        break;
    case 3:
        rec.id = -2;
        rec.count = 250;
        rec.particle = 7;
        break;
    case 4:
        rec.id = 0x311;
        rec.particle = 7;
        break;
    case 5:
        rec.id = 0x311;
        rec.particle = 7;
        env.my_gem = 1000;
        break;
    case 6:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0x19;
        rec.f20 = 0x1234;
        rec.particle = 7;
        memcpy(rec.name, "Espada", 7);
        put_ret_seq[0] = 0;
        put_ret_n = 1;
        wt_seq[0] = -1;
        wt_n = 1;
        break;
    case 7:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0x19;
        rec.f20 = 0x1234;
        rec.particle = 7;
        memcpy(rec.name, "Espada", 7);
        cnt_p0 = 2;
        page0[0x6a + 0x2a] = 0xee;
        put_ret_seq[0] = 0;
        put_ret_n = 1;
        wt_seq[0] = 1;
        wt_n = 1;
        break;
    case 8:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0x19;
        rec.f20 = 0x1234;
        rec.particle = 7;
        memcpy(rec.name, "Espada", 7);
        put_ret_seq[0] = 3;
        put_ret_n = 1;
        break;
    case 9:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0xdc;
        rec.f20 = 0x1234;
        rec.particle = 7;
        memcpy(rec.name, "Espada", 7);
        put_ret_seq[0] = 3;
        put_ret_n = 1;
        break;
    case 10:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0x19;
        rec.f20 = 0x1234;
        rec.particle = 7;
        memcpy(rec.name, "Espada", 7);
        put_ret_seq[0] = 3;
        put_ret_n = 1;
        break;
    case 11:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0xdc;
        rec.f20 = 0x1234;
        rec.particle = 7;
        memcpy(rec.name, "Espada", 7);
        put_ret_seq[0] = 4;
        put_ret_n = 1;
        break;
    case 12:
        rec.id = 20;
        rec.f10 = 3;
        rec.f18 = 0x19;
        rec.f20 = 0x1234;
        rec.particle = -1;
        memcpy(rec.name, "Espada", 7);
        env.get_item_str_color = 0;
        wt_seq[0] = -1;
        wt_n = 1;
        break;
    default:
        return 2;
    }
    ret = drop_get_item(&rec, scen == 8 ? 0 : 1, &env);
    dump(ret, &rec);
    return 0;
}
