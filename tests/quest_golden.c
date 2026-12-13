/* quest_golden.c — conductor dorado de la capa de quests (unidad 2 BRAVO).
 * Imprime una traza determinista por escenario; el espejo independiente es
 * tests/quest_test.py (lee las tablas 0xd8220/0xd8c90 del ELF). */
#include <stdarg.h>
#include <stdio.h>

#include "quest.h"

static short g_qtt[QUEST_TABLE_LEN];
static short g_recv[QUEST_TABLE_LEN];
static short g_count;
static short g_last_id;
static short g_book_id;
static unsigned char g_toast;
static unsigned char g_hard;
static int g_gold;

static int g_sort_calls;
static char g_alerts[64];
static int g_alert_n;
static int g_exp_calls;
static long long g_exp_total;
static int g_emo_calls;

static void rec(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
}

static void hk_sort(short *a, int n, int mode)
{
    quest_sort_array(a, n, mode);
    g_sort_calls++;
}

static void hk_alert(void *ud, int param, int type)
{
    (void)ud;
    if (g_alert_n < 60)
        g_alerts[g_alert_n++] = (char)type;
    rec("alert(%d,%d,0)", param, type, 0);
}

static void hk_exp(void *ud, void *units, int exp)
{
    (void)ud;
    (void)units;
    g_exp_calls++;
    g_exp_total += exp;
    rec("exp(%d,0,0)", exp, 0, 0);
}

static void hk_emo(void *ud)
{
    (void)ud;
    g_emo_calls++;
}

static void env_init(QuestEnv *q)
{
    q->qtt = g_qtt;
    q->recv_list = g_recv;
    q->recv_count = &g_count;
    q->last_id = &g_last_id;
    q->book_id = &g_book_id;
    q->toast_timer = &g_toast;
    q->hard_flag = &g_hard;
    q->gold = &g_gold;
    q->reward_tbl = quest_reward_table();
    q->kind_tbl = quest_kind_table();
    q->unit_list = (void *)0;
    q->sort_array = hk_sort;
    q->put_new_alert = hk_alert;
    q->get_exp = hk_exp;
    q->quest_emoticon_check = hk_emo;
    q->ud = (void *)0;
}

static void reset(void)
{
    QuestEnv q;

    env_init(&q);
    quest_type_table_init(&q);
    g_sort_calls = 0;
    g_alert_n = 0;
    g_exp_calls = 0;
    g_exp_total = 0;
    g_emo_calls = 0;
    g_book_id = -1;
    g_toast = 0;
    g_hard = 0;
    g_gold = 0;
}

int main(void)
{
    QuestEnv q;

    /* S1: init (initGamePlaying @0x5374a..0x5376e). */
    reset();
    env_init(&q);
    {
        int zeros = 0, ffff = 0;
        for (int i = 0; i < QUEST_TABLE_LEN; i++) {
            if (g_qtt[i] == 0)
                zeros++;
            if (g_recv[i] == -1)
                ffff++;
        }
        rec("S1 count=%d zeros=%d ffff=%d", g_count, zeros, ffff, 0);
    }

    /* S2: put (putQuestReceiveData @0x46c58). */
    reset();
    quest_put_receive(&q, 60);
    quest_put_receive(&q, 50);
    quest_put_receive(&q, 61);
    quest_put_receive(&q, 60);
    rec("S2 count=%d l0=%d l1=%d", g_count, g_recv[0], g_recv[1], 0);
    rec("S2 l2=%d sorts=%d", g_recv[2], g_sort_calls, 0);

    /* S3: remove (removeQuestReceiveData @0x46ca4). */
    quest_remove_receive(&q, 60);
    quest_remove_receive(&q, 99);
    rec("S3 count=%d l0=%d l1=%d", g_count, g_recv[0], g_recv[1], 0);
    rec("S3 l2=%d", g_recv[2], 0, 0);

    /* S4: event F=2 kind1 (id 60, side). */
    reset();
    quest_event_quest(&q, 60, 2);
    rec("S4 qtt=%d last=%d count=%d", g_qtt[60], g_last_id, g_count, 0);
    rec("S4 l0=%d book=%d toast=%d", g_recv[0], g_book_id, g_toast, 0);
    rec("S4 alerts=%d emo=%d", g_alert_n, g_emo_calls, 0);

    /* S5: event F=2 kind2 (id 0, main story). */
    reset();
    quest_event_quest(&q, 0, 2);
    rec("S5 qtt=%d book=%d toast=%d", g_qtt[0], g_book_id, g_toast, 0);
    rec("S5 alerts=%d count=%d", g_alert_n, g_count, 0);

    /* S6: event F=3 normal (id 1: exp 5, oro 0x64; hard 0x1770/0x3e8). */
    reset();
    quest_event_quest(&q, 1, 3);
    rec("S6 qtt=%d last=%d gold=%d", g_qtt[1], g_last_id, g_gold, 0);
    rec("S6 exps=%d exptot=%d alerts=%d", g_exp_calls, (int)g_exp_total,
        g_alert_n, 0);

    /* S7: event F=3 hard (id 7: normal 0x78/0xc8, hard 0x1d4c/0x76c). */
    reset();
    g_hard = 1;
    quest_event_quest(&q, 7, 3);
    rec("S7 qtt=%d gold=%d exptot=%d", g_qtt[7], g_gold, (int)g_exp_total, 0);
    rec("S7 alerts=%d", g_alert_n, 0, 0);

    /* S8: cap del oro (1999999999 -> 2000000000) con id 11 (oro 0x7d0). */
    reset();
    g_gold = 1999999990;
    quest_event_quest(&q, 11, 3);
    rec("S8 gold=%d", g_gold, 0, 0);

    /* S9: event F=0 (abandonar id 60) y F=1 (solo strh). */
    reset();
    quest_put_receive(&q, 60);
    g_alert_n = 0;
    quest_event_quest(&q, 60, 0);
    rec("S9 qtt=%d last=%d count=%d", g_qtt[60], g_last_id, g_count, 0);
    quest_event_quest(&q, 60, 1);
    rec("S9 qtt=%d alerts=%d emo=%d", g_qtt[60], g_alert_n, g_emo_calls, 0);

    /* S10: cutscene sub 0/1 (runCutScene case 2). */
    reset();
    quest_cutscene_quest(&q, 13, 1);
    rec("S10 qtt=%d last=%d count=%d", g_qtt[13], g_last_id, g_count, 0);
    rec("S10 l0=%d alerts=%d", g_recv[0], g_alert_n, 0);
    quest_cutscene_quest(&q, 13, 0);
    rec("S10 qtt=%d count=%d alerts=%d", g_qtt[13], g_count, g_alert_n, 0);

    /* S11: recompensa de quests main story reales (id 60 kind1 normal). */
    reset();
    quest_event_quest(&q, 60, 3);
    rec("S11 qtt=%d gold=%d exptot=%d", g_qtt[60], g_gold, (int)g_exp_total, 0);
    rec("S11 alerts=%d emo=%d", g_alert_n, g_emo_calls, 0);

    /* S12: sortArray @0x6bcd6 (ELF) directo: selection sort s16 con
     * comparaciones firmadas (lsls/asrs #0x10 @0x6bcf6-c); mode 0
     * ascendente (swap si *p > *q, ble @0x6bd00), 1 descendente (swap
     * si *p < *q, bge @0x6bd32); mode fuera de 0/1 = no-op (bne pop
     * @0x6bce0). Extremos: -32768/32767 y duplicados. */
    {
        short a[6];
        a[0] = 3; a[1] = -1; a[2] = 32767; a[3] = -32768; a[4] = 0; a[5] = 3;
        quest_sort_array(a, 6, 0);
        rec("S12 asc=%d %d %d %d %d %d", a[0], a[1], a[2], a[3], a[4], a[5]);
        a[0] = 3; a[1] = -1; a[2] = 32767; a[3] = -32768; a[4] = 0; a[5] = 3;
        quest_sort_array(a, 6, 1);
        rec("S12 desc=%d %d %d %d %d %d", a[0], a[1], a[2], a[3], a[4], a[5]);
        a[0] = 7; a[1] = -2;
        quest_sort_array(a, 1, 0);
        rec("S12 uno=%d", a[0], 0, 0);
        quest_sort_array(a, 0, 1);
        rec("S12 vacio=%d", a[0], 0, 0);
        quest_sort_array(a, 2, 5);
        rec("S12 modo5=%d %d", a[0], a[1], 0);
    }

    return 0;
}
