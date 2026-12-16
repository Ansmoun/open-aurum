/* Golden de la maquina de dialogo (status 2): dialogKeyPressed @0x5abac,
 * nextDialogSetting @0x5a6b8, clearDialogVariable @0x5a008,
 * clearDialogBuffer @0x5a71c, rama status 2 @0x65cfc.
 * Binario independiente (main propio) + port/src/dialog.c; el espejo
 * python (dlgkey_test.py) re-deriva las constantes del ELF original. */
#include <stdio.h>
#include "dialog.h"

static char log_calls[64][32];
static int n_calls;

static void mark(const char *s)
{
    snprintf(log_calls[n_calls], sizeof log_calls[0], "%s", s);
    n_calls++;
}

static int rec_check_head(void *ud, int entry)
{
    (void)ud;
    printf("hook.check entry=%d\n", entry);
    return entry == 2;              /* entry 2 = comando: se salta */
}
static void rec_clear_emo(void *ud) { (void)ud; mark("clearAllEmoticon"); }
static void rec_free_head(void *ud) { (void)ud; mark("freeHeadImg"); }
static void rec_on_close(void *ud, int store)
{
    (void)ud;
    printf("hook.close store=%d\n", store);
}
static void rec_set_status(void *ud, int st)
{
    (void)ud;
    printf("hook.status st=%d\n", st);
}

static void reset_hooks(void)
{
    n_calls = 0;
    for (int i = 0; i < 64; i++) log_calls[i][0] = 0;
}

static void dump_env(const DialogEnv *e, const char *tag)
{
    printf("%s entry=%d line=%d count=%d stride=%d total=%d saved=%d head=%d\n",
           tag, e->entry_idx, e->line_idx, e->count, e->stride,
           e->entries_total, e->saved_status, e->head_flag);
}

int main(void)
{
    DialogEnv env;

    /* S1: clearDialogVariable @0x5a008 (orden y valores exactos). */
    dialog_env_init(&env);
    env.entry_idx = 7; env.line_idx = 9; env.count = 9; env.stride = 9;
    env.unk_110860 = 9; env.close_timer2 = 9; env.close_timer = 9;
    env.mode3 = 9; env.mode2 = 9; env.dlg_type = 9;
    env.emo_11c8e0 = 9; env.emo_11c8dc = 9; env.emo_11c8e4 = 9;
    dialog_clear_variable(&env);
    dump_env(&env, "S1");
    printf("S1 misc860=%d ct2=%d ct=%d m3=%d m2=%d type=%d emo=%d,%d,%d\n",
           env.unk_110860, env.close_timer2, env.close_timer, env.mode3,
           env.mode2, env.dlg_type, env.emo_11c8e0, env.emo_11c8dc,
           env.emo_11c8e4);

    /* S2: nextDialogSetting @0x5a6b8, paginacion + salto de comando +
     * agotamiento. entries: 0 y 1 normales (2 paginas y 1), 2 comando. */
    dialog_env_init(&env);
    env.ud = NULL;
    env.check_head_emoticon = rec_check_head;
    env.entries_total = 3;
    env.count = 2; env.stride = 1; env.line_idx = 0; env.entry_idx = 0;
    for (int i = 1; i <= 4; i++) {
        int r = dialog_next_setting(&env);
        printf("S2 next%d line=%d entry=%d ret=%d\n", i, env.line_idx,
               env.entry_idx, r);
    }

    /* S3: dialogKeyPressed @0x5abac, gates y llaves. */
    reset_hooks();
    dialog_env_init(&env);
    env.ud = NULL;
    env.check_head_emoticon = rec_check_head;
    env.clear_all_emoticon = rec_clear_emo;
    env.free_head_img = rec_free_head;
    env.on_close = rec_on_close;
    env.set_status = rec_set_status;
    env.entries_total = 1; env.saved_status = 1; env.dialog_store = 7;
    env.count = 0; env.stride = 0; env.line_idx = 0; env.entry_idx = 0;
    dialog_key_pressed(&env, 0x23);                 /* invisible: nada */
    printf("S3 calls_invisible=%d\n", n_calls);
    env.visible = 1;
    env.close_timer2 = 5;
    dialog_key_pressed(&env, 0x23);                 /* timer2 activo: nada */
    printf("S3 calls_timer2=%d\n", n_calls);
    env.close_timer2 = 0;
    env.mode3 = 1;
    dialog_key_pressed(&env, -5);                   /* mode3 exige 0x23 */
    printf("S3 calls_mode3=%d\n", n_calls);
    dialog_key_pressed(&env, 7);                    /* llave no valida */
    printf("S3 calls_badkey=%d\n", n_calls);
    dialog_key_pressed(&env, 0x23);                 /* borra emoticon + close */
    printf("S3 calls_0x23=%d calls_after=%d\n", n_calls, n_calls);
    for (int i = 0; i < n_calls; i++) printf("S3 call[%d]=%s\n", i, log_calls[i]);
    dump_env(&env, "S3");

    /* S4: 0x23/0x35/0x84 avanzan pagina sin cerrar. */
    reset_hooks();
    dialog_env_init(&env);
    env.ud = NULL;
    env.check_head_emoticon = rec_check_head;
    env.clear_all_emoticon = rec_clear_emo;
    env.free_head_img = rec_free_head;
    env.on_close = rec_on_close;
    env.set_status = rec_set_status;
    env.visible = 1; env.entries_total = 1;
    env.count = 2; env.stride = 1; env.line_idx = 0; env.entry_idx = 0;
    env.saved_status = 3; env.dialog_store = 9;
    dialog_key_pressed(&env, 0x84);
    printf("S4 line=%d calls=%d\n", env.line_idx, n_calls);
    dialog_key_pressed(&env, 0x35);                 /* 1+1=2 !< 2: entry agotada */
    printf("S4 calls_close=%d\n", n_calls);
    for (int i = 0; i < n_calls; i++) printf("S4 call[%d]=%s\n", i, log_calls[i]);

    /* S5: rama status 2 @0x65cfc: dlg_type==2 recarga close_timer=0x14 y
     * cierra al agotarse; el avance de pagina NO cierra. */
    reset_hooks();
    dialog_env_init(&env);
    env.ud = NULL;
    env.check_head_emoticon = rec_check_head;
    env.on_close = rec_on_close;
    env.set_status = rec_set_status;
    env.visible = 1; env.entries_total = 1;
    env.count = 0; env.stride = 0; env.line_idx = 0; env.entry_idx = 0;
    env.dlg_type = 2; env.saved_status = 1; env.dialog_store = 5;
    for (int i = 1; i <= 21; i++) {
        dialog_status2_tick(&env);
        printf("S5 tick%d ct=%d calls=%d\n", i, env.close_timer, n_calls);
    }

    /* S6: timer2 (0x106978) cierra en su propio tick; el cierre no corta
     * la seccion siguiente (secuencia literal de la rama). */
    reset_hooks();
    dialog_env_init(&env);
    env.ud = NULL;
    env.check_head_emoticon = rec_check_head;
    env.on_close = rec_on_close;
    env.set_status = rec_set_status;
    env.visible = 1; env.entries_total = 1;
    env.count = 0; env.stride = 0; env.line_idx = 0; env.entry_idx = 0;
    env.close_timer = 0; env.close_timer2 = 2;
    env.saved_status = 6; env.dialog_store = 11;
    for (int i = 1; i <= 3; i++) {
        dialog_status2_tick(&env);
        printf("S6 tick%d ct2=%d calls=%d\n", i, env.close_timer2, n_calls);
    }

    /* S7: clearDialogBuffer @0x5a71c: head_flag=0xff, total=0, freeHead. */
    reset_hooks();
    dialog_env_init(&env);
    env.ud = NULL;
    env.free_head_img = rec_free_head;
    env.entries_total = 4; env.head_flag = 3;
    dialog_clear_buffer(&env);
    printf("S7 total=%d head=%d calls=%d\n", env.entries_total,
           env.head_flag, n_calls);

    /* S8: clearAllDialogEmoticon @0x4a68c (re-trazado u327): for (i =
     * *currentDialogNum 0x110870; i < (s8)*currentTotalLineNum 0x110868;
     * i++) checkDialogHeadAndEmoticon(i). En el env del port: entry_idx
     * -> count, con el hook de check por entry. */
    reset_hooks();
    dialog_env_init(&env);
    env.ud = NULL;
    env.check_head_emoticon = rec_check_head;
    env.entry_idx = 1; env.count = 3;
    for (int i = env.entry_idx; i < env.count; i++)
        rec_check_head(env.ud, i);
    printf("S8 mid entry=%d count=%d\n", env.entry_idx, env.count);
    reset_hooks();
    env.entry_idx = -1; env.count = 2;
    for (int i = env.entry_idx; i < env.count; i++)
        rec_check_head(env.ud, i);
    printf("S8 neg entry=%d count=%d\n", env.entry_idx, env.count);

    return 0;
}
