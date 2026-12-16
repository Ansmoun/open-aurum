/* Golden de initEventBoss @0x5bd5c + createEventBoss @0x5bf4c (u296).
 * Driver stdin-driven: el test python sembrara el estado y comparara
 * contra un espejo independiente (tests/bossevt_test.py; addNewUnit via
 * el Sim de unitpool_test.py, tablas desde el ASM).
 *
 * Comandos:
 *   sbn <n>            specialBattleNumber[0] = n (byte)
 *   dims <w> <h>       board[0x5155] = w, board[0x5156] = h
 *   obj <x> <y> <v>    objeto (s16) en board[x*0x66 + y*2 + 0x32d8] = v
 *   u0 <v>             unidad 0 (unitIndex[0]) byte [0] = v
 *   init <id>          boss_init_event(id) directo
 *   evt                boss_create_event -> lineas SAUP/CAM/UPD de hooks
 *   dump               "E ..." estado canonico + "A ..." bossArea
 */
#include <stdio.h>
#include <string.h>

#include "boss.h"
#include "unitpool.h"
#include "paperdoll.h"
#include "unitstat.h"

void paperdoll_set_unit_image_number(unsigned char *u)
{
    (void)u;
}

void unit_set_status(UnitStat *u, int status, UnitStatHooks *h,
                     unsigned char *pause_byte)
{
    (void)u;
    (void)status;
    (void)h;
    (void)pause_byte;
}

int move_rotate_direction(int dir, int step)
{
    return (dir + step) & 7;
}

int combat_get_target_direction_u(const unsigned char *a,
                                  const unsigned char *b)
{
    (void)a;
    (void)b;
    return 8;
}

#define GUARD 0x20000u
#define NUNITS 0x28

static unsigned char pool_area[GUARD + NUNITS * 0x1e0];
static unsigned char board[0x5200];
static unsigned char unit_zero[0x1e0]; /* unitIndex[0]: unidad del jugador
                                        * (tipo 0), ajena al pool de tipo 1 */
static unsigned char counts[NUNITS];
static unsigned char indexbuf[2 * NUNITS * 4]; /* slots por tipo 0 y 1 */
static unsigned char *units = pool_area + GUARD;
static unsigned char *uindex[2];
static unsigned char sbn_byte;
static unsigned char last_hit;
static unsigned char guard_flag;
static unsigned char *spawn_unit_out;
static unsigned short spawn_monster_count_out;

/* setMyStat: funcion grande aun no portada (hook del pool); fuera del
 * alcance de este driver. */
static void h_set_my_stat(unsigned char *u, int is_enemy)
{
    (void)u;
    (void)is_enemy;
}

static short boss_area[16];
static unsigned char hit_status[4];
static int boss_area_index;
static int boss_skill_num;

static void h_set_all_unit_position(unsigned char *board)
{
    (void)board;
    printf("SAUP\n");
}

static void h_set_camera(unsigned char *board, int mode, int a, int b)
{
    (void)board;
    printf("CAM %d %d %d\n", mode, a, b);
}

static void h_update_camera(unsigned char *board)
{
    (void)board;
    printf("UPD\n");
}

static void init_all(void)
{
    memset(pool_area, 0, sizeof(pool_area));
    memset(board, 0, sizeof(board));
    board[0x5155] = 32;
    board[0x5156] = 32;
    for (int x = 0; x < 32; x++)
        for (int y = 0; y < 32; y++)
            board[x * 0x33 + y + 0x4728 + 4] = 0xff;
    uindex[0] = unit_zero;
    sbn_byte = 0;
    last_hit = 0x5a;
    guard_flag = 0;
    boss_area_index = 0x7a7a;
    boss_skill_num = 0x7a7a;
    for (int i = 0; i < 16; i++)
        boss_area[i] = (short)(0x7000 + i);
    for (int i = 0; i < 4; i++)
        hit_status[i] = 0x11;
}

static void dump(void)
{
    printf("E mid=%d kind=%d x=%d y=%d a6=%d d8=%d d9=%d lasthit=%d "
           "guard=%d hit=%d,%d,%d,%d aidx=%d skill=%d\n",
           (short)*(short *)(units + 2), (signed char)units[0x12],
           (short)*(short *)(units + 0x92), (short)*(short *)(units + 0x94),
           (short)*(short *)(units + 0xa6), units[0xd8], units[0xd9],
           last_hit, guard_flag, hit_status[0], hit_status[1],
           hit_status[2], hit_status[3], boss_area_index, boss_skill_num);
    printf("A");
    for (int i = 0; i < 16; i++)
        printf(" %d", boss_area[i]);
    printf("\n");
}

int main(void)
{
    static UnitPoolEnv pool;
    static BossEventEnv env;
    char line[512];

    init_all();
    pool.unit_counts = counts;
    pool.unit_index = indexbuf;
    pool.units = units;
    pool.max_enemy_spawn = board;
    pool.field_map = board;
    pool.spawn_unit_out = &spawn_unit_out;
    pool.spawn_monster_count_out = &spawn_monster_count_out;
    pool.set_my_stat = h_set_my_stat;

    env.pool = &pool;
    env.board = board;
    env.special_battle_number = &sbn_byte;
    env.unit_index = uindex;
    env.last_hit_target_number = &last_hit;
    env.guard_flag = &guard_flag;
    env.boss_area = boss_area;
    env.boss_hit_status = hit_status;
    env.boss_area_index = &boss_area_index;
    env.boss_skill_num = &boss_skill_num;
    env.set_all_unit_position = h_set_all_unit_position;
    env.set_camera = h_set_camera;
    env.update_camera = h_update_camera;

    while (fgets(line, sizeof(line), stdin)) {
        int a, b, v;
        if (sscanf(line, "sbn %i", &a) == 1) {
            sbn_byte = (unsigned char)a;
        } else if (sscanf(line, "dims %i %i", &a, &b) == 2) {
            board[0x5155] = (unsigned char)a;
            board[0x5156] = (unsigned char)b;
        } else if (sscanf(line, "obj %i %i %i", &a, &b, &v) == 3) {
            *(short *)(board + a * 0x66 + b * 2 + 0x32d8) = (short)v;
        } else if (sscanf(line, "u0 %i", &a) == 1) {
            unit_zero[0] = (unsigned char)a;
        } else if (sscanf(line, "init %i", &a) == 1) {
            boss_init_event(a, boss_area, hit_status, &boss_area_index,
                            &boss_skill_num);
        } else if (strncmp(line, "evt", 3) == 0) {
            boss_create_event(&env);
        } else if (strncmp(line, "dump", 4) == 0) {
            dump();
        }
    }
    return 0;
}
