/* Golden del cluster boss-AI u295a (setBossTargetArea @0x5cb34,
 * moveBoss2Target @0x5cc30, checkPositionMoveBoss @0x23810). Driver
 * stdin-driven: el test python sembrara el estado y compara contra un
 * espejo independiente calculado desde el ELF (tests/bosstgt_test.py).
 *
 * Comandos:
 *   map <w> <h>            dimensiones del board (s8 en +0x5155/+0x5156)
 *   occ <x> <y> <v>        ocupante board[x*0x33+y+0x472c] = v
 *   walk <x> <y> <v>       walkable board[x*0x33+y+0xd] = v
 *   u8 <idx> <off> <v>     units[idx][off] = v (byte)
 *   u16 <idx> <off> <v>    units[idx][off..] = v (s16 LE)
 *   area <s0>..<s15>       bossArea = 16 s16
 *   aidx <n>               bossAreaIndex = n
 *   rngseed <s>            LCG del driver (getRandom @0x6baf4 modelado)
 *   sta                    boss_set_target_area -> "STA <a0> <a2> <a4>"
 *   m2t                    boss_move_2_target -> "M2T <ret>"
 *   cm <x> <y> <idx> <st>  boss_check_position_move_boss -> "CM <ret>"
 *   dump                   "U ..." estado canonico de la unidad 7
 *
 * La unidad boss es units[7] (u[0] = 7 = su indice de pool). El pool
 * tiene zona de guardia a cero delante (las lecturas con occ negativo
 * del binario caen en ceros, como el guard de unitpool.c).
 */
#include <stdio.h>
#include <string.h>

#include "boss.h"
#include "unitpool.h"
#include "paperdoll.h"
#include "unitstat.h"

/* stubs de enlace: este driver no ejercita las rutas de spawn/drop que
 * llaman a setUnitImageNumber/setUnitStatus. */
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

/* stubs de enlace para enemyai.c (rutas fuera de este driver). */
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

#define GUARD 0x20000u  /* cubre occ s8 minimo (-128 * 0x1e0 + 0xa6) */
#define NUNITS 0x28

static unsigned char pool_area[GUARD + NUNITS * 0x1e0];
static unsigned char board[0x5200];
static unsigned char counts[NUNITS];
static unsigned char indexbuf[NUNITS * 4];
static unsigned char *units = pool_area + GUARD;
#define boss (units + 7 * 0x1e0)

static short boss_area[16];
static int boss_area_index;

static unsigned lcg = 0x1234u;

static int hook_rng(int n)
{
    lcg = lcg * 1103515245u + 12345u;
    int v = (int)(lcg >> 16);
    int r = n <= 0 ? v : v % n;
    printf("RNG %d %d\n", n, r);
    return r;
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
    boss[0] = 7;
    lcg = 0x1234u;
    boss_area_index = -1;
    for (int i = 0; i < 16; i++)
        boss_area[i] = (short)(i % 4 == 0   ? 315
                               : i % 4 == 1 ? 0x78
                                            : 0x46);
}

static void dump(void)
{
    printf("U a0=%d a2=%d a4=%d x=%d y=%d ac=%d b4=%d\n",
           (short)*(short *)(boss + 0xa0), (short)*(short *)(boss + 0xa2),
           (short)*(short *)(boss + 0xa4), (short)*(short *)(boss + 0x92),
           (short)*(short *)(boss + 0x94), (short)*(short *)(boss + 0xac),
           (short)*(short *)(boss + 0xb4));
}

int main(void)
{
    static UnitPoolEnv pool;
    static EnemyAIEnv eai;
    char line[512];

    init_all();
    pool.unit_counts = counts;
    pool.unit_index = indexbuf;
    pool.units = units;
    pool.max_enemy_spawn = board;
    pool.field_map = board;
    pool.set_my_stat = 0;
    memset(&eai, 0, sizeof(eai));
    eai.pool = &pool;

    while (fgets(line, sizeof(line), stdin)) {
        int x, y, v, idx, st;
        if (sscanf(line, "map %i %i", &x, &y) == 2) {
            board[0x5155] = (unsigned char)x;
            board[0x5156] = (unsigned char)y;
        } else if (sscanf(line, "occ %i %i %i", &x, &y, &v) == 3) {
            board[x * 0x33 + y + 0x4728 + 4] = (unsigned char)v;
        } else if (sscanf(line, "walk %i %i %i", &x, &y, &v) == 3) {
            board[x * 0x33 + y + 0xd] = (unsigned char)v;
        } else if (sscanf(line, "u8 %i %i %i", &idx, &y, &v) == 3) {
            units[idx * 0x1e0 + y] = (unsigned char)v;
        } else if (sscanf(line, "u16 %i %i %i", &idx, &y, &v) == 3) {
            *(short *)(units + idx * 0x1e0 + y) = (short)v;
        } else if (sscanf(line, "area %hd %hd %hd %hd %hd %hd %hd %hd "
                          "%hd %hd %hd %hd %hd %hd %hd %hd",
                          &boss_area[0], &boss_area[1], &boss_area[2],
                          &boss_area[3], &boss_area[4], &boss_area[5],
                          &boss_area[6], &boss_area[7], &boss_area[8],
                          &boss_area[9], &boss_area[10], &boss_area[11],
                          &boss_area[12], &boss_area[13], &boss_area[14],
                          &boss_area[15]) == 16) {
        } else if (sscanf(line, "aidx %i", &v) == 1) {
            boss_area_index = v;
        } else if (sscanf(line, "rngseed %i", &v) == 1) {
            lcg = (unsigned)v;
        } else if (strncmp(line, "sta", 3) == 0) {
            boss_set_target_area(boss, boss_area, boss_area_index,
                                 hook_rng);
            printf("STA %d %d %d\n", (short)*(short *)(boss + 0xa0),
                   (short)*(short *)(boss + 0xa2),
                   (short)*(short *)(boss + 0xa4));
        } else if (strncmp(line, "m2t", 3) == 0) {
            int r = boss_move_2_target(boss, &eai, hook_rng);
            printf("M2T %d\n", r);
        } else if (sscanf(line, "cm %i %i %i %i", &x, &y, &idx, &st) == 4) {
            printf("CM %d\n",
                   boss_check_position_move_boss(units, board, x, y, idx,
                                                 (unsigned char)st));
        } else if (strncmp(line, "dump", 4) == 0) {
            dump();
        }
    }
    return 0;
}
