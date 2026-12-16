#include "kill.h"
#include "gamedata.h"
#include "grp.h"

#include <string.h>

/* Globals .bss/.data reales (ver kill.h para el mapa completo). */

static unsigned char kill_kind_byte;            /* 0x110a20 */
static int kill_counter_area[128 + 256];        /* pre-zona + 0x10ee48 */
static int *const kill_counters = kill_counter_area + 128;   /* 0x10ee48 */
static int kill_frame_counter;                  /* 0x1ea100 */

/* Cluster de kill streak, layout exacto 0x11c428..0x11c43b. */
static union {
    struct {
        unsigned char flag_f;       /* 0x11c428 (u8), 0xf multi-kill */
        unsigned char t429;         /* 0x11c429 (u8), timer */
        unsigned char streak_a;     /* 0x11c42a (u8), copia racha */
        unsigned char auto_ff;      /* 0x11c42b (u8) */
        unsigned char quirk42c;     /* 0x11c42c (u8) */
        unsigned char ui_timer;     /* 0x11c42d (u8) */
        unsigned short ui_count;    /* 0x11c42e (u16) */
        unsigned short n430;        /* 0x11c430 (u16) */
        unsigned short streak;      /* 0x11c432 (u16) */
        unsigned short pad434[2];   /* 0x11c434..0x11c437 */
        int last_frame;             /* 0x11c438 (int) */
    } s;
    unsigned char raw[0x14];
} kill_cluster;

static unsigned char cash_counts[KILL_CASH_COUNTS_SIZE];   /* 0x10e958 */

static int kill_draw_x;                         /* 0x1ec188 (.data) */
static unsigned char kill_draw_c;               /* 0x11c5ca */
static unsigned int kill_draw_handle;           /* *(u32*)(0x11c670+0xc) */

/* addKill @0x5af28 */
void kill_add(void)
{
    int kind;
    int cur, last;

    kill_cash_update_total();
    kind = (int)(signed char)kill_kind_byte;
    kill_counters[kind] += 1;
    cur = kill_frame_counter;
    last = kill_cluster.s.last_frame;
    if (cur != last) {
        kill_cluster.s.last_frame = cur;
        kill_cluster.s.streak = 1;
    } else {
        unsigned short s = (unsigned short)(kill_cluster.s.streak + 1);
        kill_cluster.s.streak = s;
        if ((short)s > 1) {
            kill_cluster.s.streak_a = (unsigned char)s;
            kill_cluster.s.flag_f = 0xf;
        }
    }
}

/* resetKill @0x5aeb4 */
void kill_reset(void)
{
    kill_cluster.s.last_frame = 0;
    kill_cluster.s.streak = 0;
    kill_cluster.s.streak_a = 0;
    kill_cluster.s.t429 = 0;
    kill_cluster.s.flag_f = 0;
    kill_cluster.s.n430 = 0;
    kill_cluster.s.ui_timer = 0;
    kill_cluster.s.ui_count = 0;
    /* QUIRK 1:1 (0x5aeee strb r1 / 0x5aef6 strb r1): r1 = el puntero
     * cargado de GOT 0x79c34 (0x11c438); el byte escrito es su byte bajo,
     * 0x38, no 0. */
    kill_cluster.s.quirk42c = (unsigned char)(0x11c438 & 0xFF);
    kill_cluster.s.auto_ff = (unsigned char)(0x11c438 & 0xFF);
}

/* updateKill @0x5b078 */
void kill_update(void)
{
    short n = (short)kill_cluster.s.n430;
    if (n > 0) {
        unsigned char t = (unsigned char)(kill_cluster.s.ui_timer - 1);
        kill_cluster.s.ui_timer = t;
        if ((signed char)t <= 0) {
            kill_cluster.s.ui_timer = 0;
            kill_cluster.s.ui_count = (unsigned short)(n - 1);
            kill_cluster.s.n430 = 0;
        }
    }
    if ((short)kill_cluster.s.ui_count <= 0)
        kill_cluster.s.auto_ff = 0xff;

    if ((signed char)kill_cluster.s.t429 > 0)
        kill_cluster.s.t429 -= 1;
    if ((signed char)kill_cluster.s.flag_f > 0)
        kill_cluster.s.flag_f -= 1;
    if ((signed char)kill_cluster.s.quirk42c > 0)
        kill_cluster.s.quirk42c -= 1;
    if ((signed char)kill_cluster.s.auto_ff > 0)
        kill_cluster.s.auto_ff -= 1;
}

/* drawKill @0x5b11c */
void kill_draw(const KillDrawEnv *env)
{
    int y = 0xf;
    int c = (int)(signed char)kill_draw_c;

    if (c > 7 && c < 10) {
        if (env->set_scale)
            env->set_scale(10);
        y = -10 + 0xf;
    }
    if (c > 0) {
        if (env->draw_number)
            env->draw_number((int)(short)kill_cluster.s.ui_count,
                             kill_draw_x - 0x28, y, 2, 0, 0, 6, 0);
        if (env->draw_img)
            env->draw_img(kill_draw_handle, kill_draw_x - 0x1e, 10, 0, 0);
    }
}

void kill_set_kind(int kind)
{
    kill_kind_byte = (unsigned char)kind;
}

int kill_get_kind(void)
{
    return (int)(signed char)kill_kind_byte;
}

int kill_get_counter(int kind)
{
    return kill_counters[kind];
}

/* updateGame2 @0x22d40..0x22d56 */
void kill_frame_tick(void)
{
    kill_frame_counter += 1;
    if (kill_frame_counter > 0xf4240)
        kill_frame_counter = 0;
}

int kill_frame_count(void)
{
    return kill_frame_counter;
}

/* getCashDungeonMapIndex @0x25ad0 */
int kill_cash_map_index(int id)
{
    int i;
    for (i = 0; i < KILL_CASH_TABLE_ENTRIES; i++) {
        short v = (short)((unsigned)CASH_DUNGEON_TABLE[i * 0x18] |
                          ((unsigned)CASH_DUNGEON_TABLE[i * 0x18 + 1] << 8));
        if (v == (short)id)
            return i;
    }
    return -1;
}

/* initCashDungeonMonsterCount @0x25afc */
void kill_cash_init(void)
{
    int i;
    memset(cash_counts, 0, KILL_CASH_COUNTS_SIZE);
    for (i = 0; i < KILL_CASH_TABLE_ENTRIES; i++) {
        unsigned v = (unsigned)CASH_DUNGEON_TABLE[i * 0x18 + 2] |
                     ((unsigned)CASH_DUNGEON_TABLE[i * 0x18 + 3] << 8);
        cash_counts[i + 1] = (unsigned char)v;
    }
}

/* updateCashDungeonMonsterTotalCount @0x25b30 */
void kill_cash_update_total(void)
{
    int kind = (int)(signed char)cash_counts[0];
    unsigned char v = cash_counts[kind + 1];
    if ((signed char)v > 0)
        cash_counts[kind + 1] = (unsigned char)(v - 1);
}

/* getCashDungeonMonsterTotalCount @0x25b50 */
int kill_cash_total(int id)
{
    int idx = kill_cash_map_index(id);
    cash_counts[0] = (unsigned char)idx;
    return (int)(signed char)cash_counts[idx + 1];
}

unsigned char *kill_dbg_state(void)
{
    return kill_cluster.raw;
}

unsigned char *kill_dbg_cash(void)
{
    return cash_counts;
}

void kill_dbg_draw_state(int x, int c, unsigned int handle)
{
    kill_draw_x = x;
    kill_draw_c = (unsigned char)c;
    kill_draw_handle = handle;
}

void kill_dbg_frame(int v)
{
    kill_frame_counter = v;
}

/* Contador de digitos @0x6bc90 (0x7bc90): r5 = (num|(num-1))>>31 = 1 si
 * num <= 0; do-while con division con signo 10 (0x6e9b8). */
static int kill_num_digits(int num)
{
    int r5 = (num <= 0);
    int r4 = 0;
    int r3;

    do {
        r3 = r4 + r5;
        r4++;
        if (num > 0)
            num /= 10;
    } while (num > 0);
    return r3;
}

/* drawImageNumber @0x6084c (ver kill.h para el trazado completo). */
void kill_draw_image_number(Canvas *vp, const unsigned char *const *tbl_a,
                            const unsigned char *const *tbl_b, int num,
                            int x, int y, int a3, int a4, int a5, int style,
                            int spacing, int scale, int alpha)
{
    const unsigned char *const *tbl = tbl_a;
    const unsigned char *img;
    int w, h, off, count, spc, dwe, total, acc = 0, i;

    switch (style) {                    /* jt uqi @0x60888 */
    case 0:
        off = 0x3c; w = 8; h = 9;
        break;
    case 3:
        tbl = tbl_b; off = 4; w = 14; h = 17;
        break;
    case 5:
        tbl = tbl_b; off = 0x30; w = 4; h = 7;
        break;
    case 6:
        tbl = tbl_b; off = 8; w = 21; h = 20;
        break;
    case 7:
        tbl = tbl_b; off = 0x2c; w = 5; h = 7;
        break;
    case 8:
        tbl = tbl_b; off = 0x28; w = 6; h = 7;
        break;
    default:                            /* 1/2/4 y >8: @0x608da */
        img = 0; off = 0; w = 0; h = 0;
        goto draw;
    }
    img = tbl[off >> 2];

draw:
    count = kill_num_digits(num);                       /* 0x6bc90 */
    spc = spacing + spacing * scale / 10;               /* 0x608e0-f0 */
    dwe = w + w * scale / 10;                           /* 0x608f2-00 */
    total = count * (dwe + spc) - spc;                  /* 0x60904-06 */
    grp_set_align(&x, &y, total, h, a3);                /* 0x60916 */
    x += total;                                         /* 0x6091a-1e */

    for (i = 0; i < count; i++) {
        int step = dwe + (i == 0 ? 0 : spc);            /* 0x60932-40 */
        int dx;
        int digit;

        grp_set_alpha(alpha);                           /* 0x60926 */
        grp_set_scale(scale);                           /* 0x6092c */
        acc += step;                                    /* 0x60948 */
        dx = x - acc;                                   /* 0x6094e */
        digit = num % 10;                               /* idivmod 0x6ea94 */
        if (img) {
            grp_draw_subimage_ex(vp, img, a4, a5 & 0xff, dx, y, w, h,
                                 digit * w, 0, 0);      /* 0x60974 */
        } else {
            grp_set_scale(0);                           /* 0x69678 */
            grp_set_alpha(0xff);                        /* 0x6967e */
        }
        num /= 10;                                      /* 0x6097c */
    }
}
