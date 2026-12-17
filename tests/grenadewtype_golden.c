/* Golden del clúster granada + arma actual (u-BM5.82): updateGrenade
 * @0x525ec (combat.c, combat_update_grenade) y getCurrentWeaponType
 * @0x5b338 (combat.c, combat_get_current_weapon_type). Driver
 * stdin-driven: el test python compara el log de hooks contra un
 * espejo independiente (semantica del asm trazado con capstone).
 *
 * Comandos:
 *   gr <i> <a0> <a1> <a2> <a3> <vx> <vy> <x> <y> <sa> <sc> <he> <h10>
 *                                       record de granada (0x24)
 *   unit <u> <x92> <x94> <st96>        unidad sintetica (0x1e0)
 *   ut2 <i> <u>                        table2[i] = unidad u
 *   count2 <n>                         unitCount[1] = n
 *   tgt18 <i> <u>                      *(rec+0x18) = unidad u (-1 null)
 *   tgt1c <i> <u>                      *(rec+0x1c) = unidad u (-1 null)
 *   dy <idx> <v>                       directionResult[idx] = v
 *   call g                             combat_update_grenade
 *   dump                               vuelca los 2 records
 *   tmp | lbc                          tmpGrenadeX/Y | launcherBullet
 *   eq <off> <v>                       equip s16 (+0x13e/+0x1a8)
 *   it <id> <tipo>                     ITEM_DATA[id*9] = tipo
 *   cur <v> | hero <v>                 currentWeaponType | heroID[0]
 *   st <in> <out>                      style_map[in] = out (hook)
 *   call w                             combat_get_current_weapon_type
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "combat.h"
#include "uitext.h"

static unsigned char gren_buf[0x48];
static unsigned char unit_buf[4][0x1e0];
static unsigned char *unit_ptrs[4];
static unsigned char *table2[8];
static unsigned char count_buf[8];
static short tmp_x;
static short tmp_y;
static int lbc;
static signed char dirs[16];
static unsigned char equip_buf[0x1b0];
static unsigned char item_buf[0x400];
static unsigned char cur_buf;
static unsigned char hero_buf;
static int style_in[32];
static int style_out[32];
static int style_n;

static void h_shake(void *ud, int a, int b)
{
    (void)ud;
    printf("SH %d %d\n", a, b);
}

static int h_etf(void *ud, int t)
{
    (void)ud;
    printf("ETF %d\n", t);
    return 7;
}

static void h_ceo(void *ud, int x, int y, int a, int dir, int type,
                  int frames)
{
    (void)ud;
    printf("CEO %d %d %d %d %d %d\n", x, y, a, dir, type, frames);
}

static void h_htl(void *ud, int x, int y, int arg, void *t)
{
    (void)ud;
    printf("HTL %d %d %d %d\n", x, y, arg, (int)(long)t);
}

static int h_rand(int n)
{
    printf("R %d\n", n);
    return 1;
}

static int h_wstyle(int id)
{
    int i;

    for (i = 0; i < style_n; i++)
        if (style_in[i] == id)
            return style_out[i];
    return -1;
}

static void h_free(void *ud, int wi)
{
    (void)ud;
    printf("F %d\n", wi);
}

static void h_setw(void *ud, int v)
{
    (void)ud;
    printf("S %d\n", v);
}

static void h_load(void *ud)
{
    (void)ud;
    printf("L\n");
}

const unsigned char *openimgs_get(int i, int *w, int *h)
{
    (void)i;
    *w = 0;
    *h = 0;
    return 0;
}

void openimgs_load(const char *assets_root)
{
    (void)assets_root;
}

void audio_play_bgm(void *a, int id)
{
    (void)a;
    (void)id;
}

void audio_play_sfx(void *a, int id)
{
    (void)a;
    (void)id;
}

static void dump(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        const unsigned char *rec = gren_buf + i * 0x24;
        unsigned int s18 = *(const unsigned int *)(rec + 0x18);
        unsigned int s1c = *(const unsigned int *)(rec + 0x1c);

        printf("REC %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
               i, rec[0], rec[1], rec[2], rec[3],
               (signed char)rec[4], (signed char)rec[5],
               *(const short *)(rec + 6), *(const short *)(rec + 8),
               *(const short *)(rec + 0xa), *(const short *)(rec + 0xc),
               *(const short *)(rec + 0xe),
               *(const short *)(rec + 0x10),
               *(const short *)(rec + 0x12),
               *(const short *)(rec + 0x14));
        printf("TGT %d %d %d\n", i, s18, s1c);
    }
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    CombatGrenadeEnv genv;
    CombatWTypeEnv wenv;
    char line[512];

    memset(gren_buf, 0, sizeof(gren_buf));
    unit_ptrs[0] = unit_buf[0];
    unit_ptrs[1] = unit_buf[1];
    unit_ptrs[2] = unit_buf[2];
    unit_ptrs[3] = unit_buf[3];
    memset(unit_buf, 0, sizeof(unit_buf));
    memset(count_buf, 0, sizeof(count_buf));
    memset(dirs, 0, sizeof(dirs));
    memset(equip_buf, 0, sizeof(equip_buf));
    memset(item_buf, 0, sizeof(item_buf));
    genv.grenades = gren_buf;
    genv.unit_table2 = table2;
    genv.unit_count = count_buf;
    genv.tmp_x = &tmp_x;
    genv.tmp_y = &tmp_y;
    genv.launcher_bullet_count = &lbc;
    genv.directions = dirs;
    genv.units = unit_ptrs;
    genv.ud = 0;
    genv.set_shake = h_shake;
    genv.effect_total_frame = h_etf;
    genv.create_effect_object = h_ceo;
    genv.hit_target_by_launcher = h_htl;
    genv.rand = h_rand;
    wenv.equip = equip_buf;
    wenv.item_data = item_buf;
    wenv.current = &cur_buf;
    wenv.hero_id = &hero_buf;
    wenv.weapon_style = h_wstyle;
    wenv.free_attack = h_free;
    wenv.set_weapon_index = h_setw;
    wenv.load_attack = h_load;
    wenv.ud = 0;

    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "gr") == 0) {
            int i = atoi(tok()) * 0x24;
            unsigned char *rec = gren_buf + i;

            rec[0] = (unsigned char)strtol(tok(), 0, 0);
            rec[1] = (unsigned char)strtol(tok(), 0, 0);
            rec[2] = (unsigned char)strtol(tok(), 0, 0);
            rec[3] = (unsigned char)strtol(tok(), 0, 0);
            rec[4] = (unsigned char)strtol(tok(), 0, 0);
            rec[5] = (unsigned char)strtol(tok(), 0, 0);
            *(short *)(rec + 6) = (short)strtol(tok(), 0, 0);
            *(short *)(rec + 8) = (short)strtol(tok(), 0, 0);
            *(short *)(rec + 0xa) = (short)strtol(tok(), 0, 0);
            *(short *)(rec + 0xc) = (short)strtol(tok(), 0, 0);
            *(short *)(rec + 0xe) = (short)strtol(tok(), 0, 0);
            *(short *)(rec + 0x10) = (short)strtol(tok(), 0, 0);
        } else if (strcmp(c, "unit") == 0) {
            int u = atoi(tok());

            *(short *)(unit_buf[u] + 0x92) =
                (short)strtol(tok(), 0, 0);
            *(short *)(unit_buf[u] + 0x94) =
                (short)strtol(tok(), 0, 0);
            unit_buf[u][0x96] = (unsigned char)atoi(tok());
        } else if (strcmp(c, "ut2") == 0) {
            int i = atoi(tok());
            int u = atoi(tok());

            table2[i] = unit_buf[u];
        } else if (strcmp(c, "count2") == 0) {
            count_buf[1] = (unsigned char)atoi(tok());
        } else if (strcmp(c, "tgt18") == 0) {
            int i = atoi(tok());
            int u = atoi(tok());

            *(unsigned int *)(gren_buf + i * 0x24 + 0x18) =
                (unsigned int)(u + 1);
        } else if (strcmp(c, "tgt1c") == 0) {
            int i = atoi(tok());
            int u = atoi(tok());

            *(unsigned int *)(gren_buf + i * 0x24 + 0x1c) =
                (unsigned int)(u + 1);
        } else if (strcmp(c, "dy") == 0) {
            int i = atoi(tok());
            int v = atoi(tok());

            dirs[i] = (signed char)v;
        } else if (strcmp(c, "call") == 0) {
            char w = tok()[0];

            if (w == 'g')
                combat_update_grenade_env(&genv);
            else if (w == 'w')
                printf("WT %d\n",
                       combat_get_current_weapon_type(&wenv));
        } else if (strcmp(c, "dump") == 0) {
            dump();
        } else if (strcmp(c, "tmp") == 0) {
            printf("TX %d\n", tmp_x);
            printf("TY %d\n", tmp_y);
        } else if (strcmp(c, "lbc") == 0) {
            printf("LBC %d\n", lbc);
        } else if (strcmp(c, "eq") == 0) {
            int off = (int)strtol(tok(), 0, 0);
            int v = (int)strtol(tok(), 0, 0);

            *(short *)(equip_buf + off) = (short)v;
        } else if (strcmp(c, "it") == 0) {
            int id = atoi(tok());

            item_buf[id * 9] = (unsigned char)atoi(tok());
        } else if (strcmp(c, "cur") == 0) {
            cur_buf = (unsigned char)strtol(tok(), 0, 0);
        } else if (strcmp(c, "hero") == 0) {
            hero_buf = (unsigned char)strtol(tok(), 0, 0);
        } else if (strcmp(c, "st") == 0) {
            style_in[style_n] = atoi(tok());
            style_out[style_n] = atoi(tok());
            style_n++;
        }
    }
    return 0;
}
