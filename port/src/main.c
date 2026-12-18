/* main.c — demo del port: renderiza el paperdoll de un personaje a PPM (P6).
 *
 * Uso: paperdoll <assets_root> <idle|walk|attack|death> <out.ppm> [n_frames] [dir] [charIdx]
 *
 * Replica la composicion de tools/verify_paperdoll.py (celdas de 80 px en fila)
 * para que el golden test pueda comparar pixel a pixel.
 */
#include "paperdoll.h"
#include "map.h"
#include "dialog.h"
#include "camera.h"
#include "bossanim.h"
#include "unitstat.h"
#include "item.h"
#include "mystat.h"
#include "resetstat.h"
#include "unitpool.h"
#include "enemyai.h"
#include "event.h"
#include "cutscene.h"
#include "move.h"
#include "npc.h"
#include "combat.h"
#include "blade.h"
#include "skill.h"
#include "hud.h"
#include "strtable.h"
#include "npcname.h"
#include "minimap.h"
#include "gamedata.h"
#include "boss.h"
#include "objdraw.h"
#include "tables.h"
#include "ingamemenu.h"
#include "shop.h"
#include "inventory.h"
#include "question.h"
#include "boot.h"
#include "grp.h"
#include "popup.h"
#include "popupdraw.h"
#include <stdarg.h>
#include <stdio.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <string.h>

static int write_ppm(const char *path, const Canvas *c, int bg_r, int bg_g, int bg_b);
static const char *argv_state_name(int state);

static int state_of(const char *mode)
{
    if (!strcmp(mode, "idle"))   return STATE_IDLE;
    if (!strcmp(mode, "walk"))   return STATE_WALK;
    if (!strcmp(mode, "attack")) return STATE_ATTACK;
    if (!strcmp(mode, "death"))  return STATE_DEATH;
    return -1;
}

/* Renderiza n_frames en celdas de 80 px (hoja PPM). scaled=1 usa la variante
 * de drawScalingUnit con (mode, escala). Devuelve 0 si ok. */
static int render_sheet(Paperdoll *pd, int state, int dir, int n_frames,
                        const char *out, int scaled, int mode, int scale)
{
    int block_frames = paperdoll_block_frames(pd, state, dir);
    if (block_frames <= 0) { fprintf(stderr, "bloque vacio\n"); return 1; }
    if (n_frames > block_frames) n_frames = block_frames;

    const int CELL = 80, OX = CELL / 2, OY = CELL - 28;
    Canvas *sheet = canvas_new(CELL * n_frames, CELL);
    for (int fi = 0; fi < n_frames; fi++) {
        /* cada frame en su propia celda (como la referencia: un sprite puede
         * sangrar a la celda vecina y se recorta igual que ella) */
        Canvas *cell = canvas_new(CELL, CELL);
        int n = scaled
            ? paperdoll_draw_frame_scaling(pd, state, dir, fi, cell, OX, OY, mode, scale)
            : paperdoll_draw_frame(pd, state, dir, fi, cell, OX, OY);
        if (n < 0) fprintf(stderr, "frame %d: unidad entera sin dibujar\n", fi);
        for (int y = 0; y < CELL; y++)
            memcpy(sheet->px + ((size_t)y * sheet->w + fi * CELL) * 4,
                   cell->px + (size_t)y * CELL * 4, (size_t)CELL * 4);
        canvas_free(cell);
    }

    int rc = write_ppm(out, sheet, 46, 46, 54);
    canvas_free(sheet);
    return rc == 0 ? 0 : 1;
}

static const char *argv_state_name(int state)
{
    switch (state) {
    case STATE_IDLE:   return "idle";
    case STATE_WALK:   return "walk";
    case STATE_ATTACK: return "attack";
    case STATE_DEATH:  return "death";
    }
    return "?";
}

static int write_ppm(const char *path, const Canvas *c, int bg_r, int bg_g, int bg_b)
{
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    fprintf(f, "P6\n%d %d\n255\n", c->w, c->h);
    for (int y = 0; y < c->h; y++) {
        for (int x = 0; x < c->w; x++) {
            const uint8_t *px = c->px + ((size_t)y * c->w + x) * 4;
            double a = px[3] / 255.0;
            uint8_t rgb[3];
            for (int ch = 0; ch < 3; ch++) {
                double bg = (ch == 0) ? bg_r : (ch == 1) ? bg_g : bg_b;
                rgb[ch] = (uint8_t)(px[ch] * a + bg * (1.0 - a) + 0.5);
            }
            fwrite(rgb, 1, 3, f);
        }
    }
    fclose(f);
    return 0;
}

/* --- emisor de ops para el modo objanim --- */
static void objdraw_emit_stdout(const char *line)
{
    printf("%s\n", line);
}

/* --- stubs de audio para el driver CLI (audio.c real es de raylib;
 *      boot.c solo llama play bgm/sfx, sin efecto headless) --- */
void audio_play_bgm(Audio *a, int id) { (void)a; (void)id; }
void audio_play_sfx(Audio *a, int id) { (void)a; (void)id; }

/* --- hooks del modo bossai (deterministas) --- */
static unsigned bossai_lcg_state = 1u;
static int bossai_rng(int n)
{
    bossai_lcg_state = bossai_lcg_state * 1103515245u + 12345u;
    if (n <= 0) return (int)(bossai_lcg_state >> 16);
    return (int)((bossai_lcg_state >> 16) % (unsigned)n);
}
static int bossai_move(BossUnit *b) { (void)b; return 1; }
static void bossai_noop(BossUnit *b) { (void)b; }
static void bossai_noop_skill(BossUnit *b, int s) { (void)b; (void)s; }
static void bossai_noop_dir(BossUnit *b, int d) { (void)b; (void)d; }
static unsigned unitstat_lcg_state = 1u;
/* decideRunByRandomRate @0x6bb80: v = (lcg>>16) % 10000, luego rate logic
 * (una sola llamada; port del hook rng de unitstat.c). */
static int unitstat_rng(int rate)
{
    unitstat_lcg_state = unitstat_lcg_state * 1103515245u + 12345u;
    int v = (int)((unitstat_lcg_state >> 16) % 10000u);
    if (rate <= 0) return 0;
    if (rate > 100) return 1;
    if (100 % rate == 0) return v % (100 / rate) == 0;
    return v % 100 < rate;
}
static int unitstat_is_hero(UnitStat *u) { (void)u; return 1; }
static void unitstat_spawn(void *unit, int ev, int n)
{
    (void)unit;
    printf("SPAWN %d %d\n", ev, n);
}
static UnitStatHooks unitstat_hooks = {
    unitstat_rng, unitstat_is_hero, unitstat_spawn
};

static void hook_noop_u_i(unsigned char *u, int v)
{
    (void)u; (void)v;
}
static int mystat_reset_calls;
static void hook_reset_my_stat(unsigned char *u)
{
    (void)u;
    mystat_reset_calls++;
}

/* Hooks de move.c para el modo move (traza por stderr/salida). */
static unsigned char move_cli_input_buffer = 8;
static unsigned char move_cli_attack_pending = 0;
static void move_cli_put_event(void *ud, int tx, int ty)
{
    (void)ud;
    printf("EV %d %d\n", tx, ty);
}
static void move_cli_set_status(void *ud, unsigned char *u, int st)
{
    (void)ud; (void)u; (void)st;
}
static MystatEnv move_cli_menv;
static void move_cli_set_my_stat(unsigned char *u, int is_enemy)
{
    mystat_set_my_stat(u, is_enemy, &move_cli_menv);
}
static unsigned char move_cli_max_enemy_spawn = 8;

static int resetstat_fun_calls;
static int resetstat_tail_calls;
static int hook_fun_5d95e(unsigned char *u)
{
    (void)u;
    resetstat_fun_calls++;
    return 0x4321;
}
static void hook_resetstat_tail(unsigned char *u)
{
    (void)u;
    resetstat_tail_calls++;
}

static unsigned char unitpool_pause_byte;

/* Hooks del modo attack (LCG determinista compartido con el golden Python). */
static unsigned attack_lcg_state = 1u;
static int attack_rng(int n)
{
    attack_lcg_state = attack_lcg_state * 1103515245u + 12345u;
    if (n <= 0) return (int)(attack_lcg_state >> 16);
    return (int)((attack_lcg_state >> 16) % (unsigned)n);
}
static void attack_print(void *ud, int type, int px, int py, int value)
{
    (void)ud;
    printf("DMG %d %d %d %d\n", type, px, py, value);
}
static void attack_put_event(void *ud, int p1, int p2, int p3, int p4)
{
    (void)ud;
    printf("EVENT %d %d %d %d\n", p1, p2, p3, p4);
}
static void attack_set_status(void *ud, unsigned char *u, int st)
{
    (void)ud;
    unit_set_status((UnitStat *)u, st, &unitstat_hooks, &unitpool_pause_byte);
    printf("STATUS %d %d\n", u[0], st);
    if (st == 4)
        printf("DEAD %d\n", u[0]);
}

/* Hooks de log del CLI spawnmyunit (spawnMyUnit @0x5b898). */
static void smu_dp_log(void *ud, int type, int px, int py, int value)
{
    (void)ud;
    printf("DP %d %d %d %d\n", type, px, py, value);
}
static void smu_st_log(unsigned char *u, int st)
{
    unit_set_status((UnitStat *)u, st, &unitstat_hooks,
                    &unitpool_pause_byte);
    printf("ST %d %d\n", u[0], st);
}
static void smu_pt_log(int px, int py, int a, int type, int flag)
{
    printf("PT %d %d %d %d %d\n", px, py, a, type, flag);
}

/* Hooks del modo skhit (skillHitUnit @0x62818). Los hooks de busqueda
 * usan un pool minimo sobre skh_units (3 records); las listas del
 * unit_index del original: ours @+0, enemigos @+0xa0. */
static unsigned char skh_units[3 * 0x1e0];
static unsigned char skh_pool_counts[2];
static unsigned int skh_pool_index[0xa0 / 4 + 3];
static short skhit_herostat;
static int skhit_missgate;
static unsigned skhit_range2 = 0x3e04; /* *(int*)0x7cd78 estatico */
static unsigned char skhit_spmode, skhit_leader;

static void skhit_game_status(void *ud, int st)
{
    (void)ud;
    printf("GAMESTATUS %d\n", st);
}
static void skhit_reward(void *ud, unsigned char *u)
{
    (void)ud;
    printf("REWARD %d\n", u[0]);
}
static void skhit_play(void *ud, int id)
{
    (void)ud;
    printf("SFX %d\n", id);
}
static int skhit_frame(void *ud, int type)
{
    (void)ud;
    printf("FRAME %d\n", type);
    return 0x10;
}
static void skhit_effect(void *ud, int px, int py, int a, int dir, int type,
                         int f)
{
    (void)ud;
    printf("EFFECT %d %d %d %d %d %d\n", px, py, a, dir, type, f);
}
static int skhit_search_tgt(void *ud, unsigned char *u, int mode,
                            unsigned int range2)
{
    UnitPoolEnv pool;
    EnemyAIEnv eai;
    (void)ud;
    memset(&pool, 0, sizeof pool);
    memset(&eai, 0, sizeof eai);
    skh_pool_counts[0] = 3;
    skh_pool_counts[1] = 3;
    skh_pool_index[0] = 0;
    skh_pool_index[1] = 1;
    skh_pool_index[2] = 2;
    skh_pool_index[0xa0 / 4] = 0;
    skh_pool_index[0xa0 / 4 + 1] = 1;
    skh_pool_index[0xa0 / 4 + 2] = 2;
    pool.unit_counts = skh_pool_counts;
    pool.unit_index = (unsigned char *)skh_pool_index;
    pool.units = skh_units;
    eai.pool = &pool;
    int ret = enemyai_search_target(&eai, u, mode, range2);
    printf("SEARCHTGT %d\n", ret);
    return ret;
}

/* Hooks del modo useskill (useSkill @0x67674). */
static unsigned char usk_leader;
static void usk_set_status(void *ud, unsigned char *u, int st)
{
    (void)ud;
    unit_set_status((UnitStat *)u, st, &unitstat_hooks, &unitpool_pause_byte);
    printf("STATUS %d %d\n", u[0], st);
}
static void usk_make_effect(void *ud, unsigned char *u)
{
    (void)ud;
    printf("SKILLEFFECT %d\n", u[0x98]);
}

/* Hook del modo skilleffect (makeSkillEffect @0x66cd0). */
static void skef_play(void *ud, int id, int v)
{
    (void)ud; (void)v;
    printf("SFX %d\n", id);
}

static void attack_parse_xy(const char *s, int *x, int *y)
{
    const char *c = strchr(s, ':');
    if (c) {
        *x = (int)strtol(s, 0, 0);
        *y = (int)strtol(c + 1, 0, 0);
    }
}

/* set=IDX:OFF:VAL[:2],... — parches crudos de bytes del record (0x1e0 por
 * unidad; :2 escribe 2 bytes LE, necesario para valores > 255). */
static void attack_apply_set(unsigned char *units, const char *spec)
{
    char buf[512];
    snprintf(buf, sizeof buf, "%s", spec);
    for (char *tok = strtok(buf, ","); tok; tok = strtok(NULL, ",")) {
        char *e;
        long idx = strtol(tok, &e, 0);
        long off = 0, val = 0;
        int wide = 1;
        if (*e == ':')
            off = strtol(e + 1, &e, 0);
        if (*e == ':')
            val = strtol(e + 1, &e, 0);
        if (*e == ':')
            wide = (int)strtol(e + 1, &e, 0);
        unsigned char *p = units + (size_t)idx * 0x1e0 + off;
        if (wide == 2)
            *(unsigned short *)p = (unsigned short)val;
        else
            *p = (unsigned char)val;
    }
}

/* Hooks de log para el golden de hitWeaponAttack (M2b unidad 2). */
static void combo_cli_ceo(void *ud, int px, int py, int a, int dir,
                          int type, int f)
{
    (void)ud;
    printf("CEO %d %d %d %d %d %d\n", px, py, a, dir, type, f);
}
static void combo_cli_shake(void *ud, int a, int b)
{
    (void)ud;
    printf("SHAKE %d %d\n", a, b);
}
static void combo_cli_fly(void *ud, unsigned char *a, unsigned char *t,
                          int arg)
{
    (void)ud; (void)a;
    printf("FLY %d %d\n", t ? t[0] : -1, arg);
}
static int combo_cli_grenade(void *ud, unsigned char *t, int arg)
{
    (void)ud;
    printf("GRENADE %d %d\n", t ? t[0] : -1, arg);
    return 1;
}
static void combo_cli_sound(void *ud, int id)
{
    (void)ud;
    printf("SOUND %d\n", id);
}

/* Stubs de hooks para el subcomando ingm (menu in-game M3). */
static int igm_check_dungeon(void);
static const uint8_t *igm_search_item(void);
static unsigned char igm_item_buf_igm[16];
static const uint8_t *igm_item_ptr;
static int igm_dungeon_ret;
static int igm_check_dungeon(void)
{
    return igm_dungeon_ret;
}
static const uint8_t *igm_search_item(void)
{
    return igm_item_ptr;
}

/* Hooks de log para el golden de misiles (M2b unidad 3, skill.c). */
static short sk_ms[SKILL_MISSILE_SLOTS * SKILL_MISSILE_STRIDE];
static unsigned char sk_units[0x1e0 * 4];
static unsigned char sk_counts[4];
static unsigned char sk_index[0x1e0];
static unsigned char sk_dir[16];
static void sk_dmgp(void *ud, int type, int px, int py, int v)
{
    (void)ud;
    printf("DMGP %d %d %d %d\n", type, px, py, v);
}
static void sk_status(unsigned char *u, int st)
{
    printf("ESTATUS %d %d\n", (int)(signed char)u[0], st);
}
static void sk_del(int type, int idx)
{
    printf("DELU %d %d\n", type, idx);
}
static void sk_gs(int v)
{
    printf("GS %d\n", v);
}
static void sk_popup(void *ud, int a, int b, int c, int d, int e, int f)
{
    (void)ud;
    printf("POPUP %d %d %d %d %d %d\n", a, b, c, d, e, f);
}
static void sk_play(void *ud, int id)
{
    (void)ud;
    printf("SOUND %d\n", id);
}
static void sk_def(void *ud)
{
    (void)ud;
    printf("DEFENSE\n");
}
static void sk_part(int px, int py, int a, int type, int flag)
{
    printf("PARTICLE %d %d %d %d %d\n", px, py, a, type, flag);
}
static void wdeff_part(void *ud, int px, int py, int a, int type, int flag)
{
    (void)ud;
    printf("PARTICLE %d %d %d %d %d\n", px, py, a, type, flag);
}
static void sk_fly(unsigned char *a, unsigned char *t, int arg)
{
    (void)a;
    printf("FLY %d %d\n", t ? (int)(signed char)t[0] : -1, arg);
}
static void sk_delpet(int idx)
{
    printf("DELPET %d\n", idx);
}
static int sk_nhit(unsigned char *att, unsigned char *tgt)
{
    (void)att;
    printf("NHIT %d %d\n", (int)(signed char)att[0],
           (int)(signed char)tgt[0]);
    return 1;
}

/* Hooks de log para el golden de blade (M2b unidad 4, blade.c). */
static int bl_boss_val, bl_etype_val, bl_run_val;
static int bl_boss(void *ud, const unsigned char *u)
{
    (void)ud;
    (void)u;
    return bl_boss_val;
}
static int bl_etype(void *ud, const unsigned char *u)
{
    (void)ud;
    (void)u;
    return bl_etype_val;
}
static int bl_run(int rate)
{
    printf("RUN %d\n", rate);
    return bl_run_val;
}
static void bl_status(unsigned char *u, int st)
{
    (void)u;
    printf("BSTATUS %d\n", st);
}
static void bl_bwe(void *ud, unsigned char *u, int eff)
{
    (void)ud;
    (void)u;
    printf("BWE %d\n", eff);
}
static void bl_dmgp(void *ud, int type, int px, int py, int v)
{
    (void)ud;
    printf("DMGP %d %d %d %d\n", type, px, py, v);
}

/* combo <fn>: tablas hex M2b "0a1f.." -> bytes (cap = tamano buffer). */
static int combo_parse_hex(const char *s, unsigned char *out, int cap)
{
    int n = 0;
    while (s[0] && s[1]) {
        char t[3] = { s[0], s[1], 0 };
        char *e;
        long v = strtol(t, &e, 16);
        if (e != t + 2)
            break;
        if (n < cap)
            out[n] = (unsigned char)v;
        n++;
        s += 2;
    }
    return n;
}

/* Hook getRandom @0x6baf4 para el driver skmove (u48): LCG como
 * getRandom del binario (n <= 0 -> 0, @0x6bb50/54; n > 0 -> v % n con
 * v = LCG >> 16, ya sin signo). El espejo Python usa LCG.rand_less
 * solo con n > 0, que es idéntico. */
static int skm48_lcg = 0x1234;
static int skm48_get_random(int n)
{
    unsigned int v;

    skm48_lcg = (int)((unsigned int)skm48_lcg * 1103515245u + 12345u);
    v = (unsigned int)skm48_lcg >> 16;
    return n <= 0 ? 0 : (int)(v % (unsigned int)n);
}

/* Hook setUnitStatus para el EnemyAIEnv del driver combo (u72): silencioso
 * (sin linea STATUS), delega en unit_set_status como eai_set_status de
 * rayapp.c. */
static void cli_eai_set_status(unsigned char *u, int st)
{
    unit_set_status((UnitStat *)u, st, &unitstat_hooks,
                    &unitpool_pause_byte);
}

/* Hooks del EnemyAIEnv para el driver combo (u74, op eupd): imprimen los
 * eventos que updateEnemyUnitCommon dispara. */
static int cli_eua_len_v;
static void cli_eai_reward(unsigned char *u)
{
    printf("REWARD %d\n", u[0]);
}
static void cli_eai_particle(int px, int py, int a, int type, int flag)
{
    printf("PART %d %d %d %d %d\n", px, py, a, type, flag);
}
static void cli_eai_delete_unit(int type, int idx)
{
    printf("DEL %d %d\n", type, idx);
}
static void cli_eai_attack_act(unsigned char *u)
{
    printf("AACT %d\n", u[0]);
}
static int cli_eai_anim_len(unsigned char *u)
{
    (void)u;
    return cli_eua_len_v;
}
static void cli_eai_put_event(int p1, int p2, int p3, int p4)
{
    printf("EVENT %d %d %d %d\n", p1, p2, p3, p4);
}

/* Hooks del dispatcher updateSkill @0x67bc4 para el driver skmove
 * (u49): imprimen los eventos que el dispatcher dispara. Los callees
 * createSkillEffect @0x66b5c, setSkillBuff @0x67b18 y
 * attackEnemyUsingSkill @0x67418 aun no estan portados. */
static void skm49_cse(unsigned char *rec, int cnt)
{
    (void)rec;
    printf("CSE %d\n", cnt);
}

static void skm49_play(void *ud, int id, int v)
{
    (void)ud;
    (void)v;
    printf("PLAY %d\n", id);
}

static void skm49_sbuff(void *ud, unsigned char *unit, int skill)
{
    (void)ud;
    (void)unit;
    printf("SBUFF %d\n", skill);
}

static void skm49_atk(void *ud, unsigned char *rec)
{
    (void)ud;
    (void)rec;
    printf("ATK\n");
}

static void bossai_event(BossUnit *b, int ev)
{
    printf("EV boss %d evento 0x%x\n", b->id, ev);
}

/* Hooks de log para el modo eventsim (runResult con estado a cero). */
static void ev_sim_dialog(EventEnv *e, int scene)
{
    (void)e; printf("DIALOG %d\n", scene);
}
static void ev_sim_ui(EventEnv *e, int c, int f)
{
    (void)e; printf("UI %d %d\n", c, f);
}
static void ev_sim_group(EventEnv *e, int add, int c, int pos_idx)
{
    (void)e; (void)pos_idx; printf("GROUP %d %d\n", add, c);
}
static void ev_sim_teleport(EventEnv *e, int map_id, int tx, int ty)
{
    (void)e; printf("TELEPORT %d %d %d\n", map_id, tx, ty);
}
static void ev_sim_quest(EventEnv *e, int c, int st)
{
    (void)e; printf("QUEST %d %d\n", c, st);
}
static void ev_sim_flag(EventEnv *e, int idx, int op, int val)
{
    (void)e; printf("FLAG %d %d %d\n", idx, op, val);
}
static void ev_sim_item(EventEnv *e, int d, int item, int amount)
{
    (void)e; printf("ITEM %d %d %d\n", d, item, amount);
}
static void ev_sim_reward(EventEnv *e, int d, int c, int amount)
{
    (void)e; printf("REWARD %d %d %d\n", d, c, amount);
}
static void ev_sim_alert(EventEnv *e, int a, int b)
{
    (void)e; printf("ALERT %d %d\n", a, b);
}
static void ev_sim_var(EventEnv *e, int idx, int val)
{
    (void)e; printf("VAR %d %d\n", idx, val);
}
static void ev_sim_log(EventEnv *e, int id, const EventOp *op)
{
    (void)e; printf("LOG %d %d %d\n", id, op->c, op->f);
}

/* --- hooks de grabacion para `cutscene run` (runCutScene @0x352c8) --- */
typedef struct CsRunState {
    int fade_level;   /* nivel de fade @0x89488 */
} CsRunState;

static int cs_find(void *ud, int sel)
{
    (void)ud; return sel == 0 ? 0 : sel;   /* heroe = unidad 0; id = identidad */
}
static int cs_leader(void *ud) { (void)ud; return 0; }
static void cs_status(void *ud, int unit, int st)
{ (void)ud; printf("USTAT %d %d\n", unit, st); }
static void cs_dir(void *ud, int unit, int dir)
{ (void)ud; printf("UDIR %d %d\n", unit, dir); }
static void cs_tile(void *ud, int unit, int *tx, int *ty)
{ (void)ud; (void)unit; (void)tx; (void)ty; }   /* llegada instantanea: no cambia el objetivo */
static void cs_walk(void *ud, int unit)
{ (void)ud; printf("UWALK %d\n", unit); }
static void cs_teleport(void *ud, int unit, int tx, int ty)
{ (void)ud; printf("UTELE %d %d %d\n", unit, tx, ty); }
static void cs_drop(void *ud, int idx, int tx, int ty)
{ (void)ud; printf("UDROP %d %d %d\n", idx, tx, ty); }
static void cs_delete(void *ud, int idx)
{ (void)ud; printf("UDEL %d\n", idx); }
static void cs_camera_tile(void *ud, int tx, int ty, int mode)
{ (void)ud; printf("CAMT %d %d %d\n", tx, ty, mode); }
static void cs_camera_unit(void *ud, int unit)
{ (void)ud; printf("CAMU %d\n", unit); }
static int cs_camera_moved(void *ud) { (void)ud; return 1; }
static int cs_fade(void *ud, int dir, int gate)
{
    (void)ud;
    CsRunState *rs = ud;
    if (gate != 0) {
        rs->fade_level = dir == 0 ? 0 : 0xff;
        return 1;
    }
    if (dir == 0) {   /* OUT @0x356e0: nivel > 15 -> -15 y espera; si no 0 */
        if (rs->fade_level > 15) { rs->fade_level -= 15; return 0; }
        rs->fade_level = 0;
        return 1;
    }
    /* IN @0x35730: nivel < 0xf0 -> +15 y espera; si no 0xff */
    if (rs->fade_level < 0xf0) { rs->fade_level += 15; return 0; }
    rs->fade_level = 0xff;
    return 1;
}
static void cs_dialog(void *ud, int scene)
{ (void)ud; printf("DIALOG %d\n", scene); }
static void cs_image_load(void *ud, int mode)
{ (void)ud; printf("IMG %d\n", mode); }
static void cs_image_free(void *ud)
{ (void)ud; printf("IMGFREE\n"); }
static void cs_on_end(void *ud, int id)
{ (void)ud; printf("END %d\n", id); }
static void cs_log(void *ud, int idx, const short *st)
{
    (void)ud;
    printf("RAW %d %d %d %d %d %d %d\n", idx, st[0], st[1], st[2], st[3], st[4], st[5]);
}

/* --- board + pool compartidos por los modos npcname/minimap --- */
static unsigned char ui_board[0x5200];
static unsigned char ui_units[0x28 * 0x1e0];
static unsigned char ui_counts[4];
static unsigned char ui_index[0x1e0];
static unsigned short ui_spawn_monster_count;
static unsigned char *ui_spawn_unit_out;
static unsigned short ui_party_globals[MYSTAT_N_PARTY_GLOBALS];
static unsigned char ui_hardcore_mode;
static unsigned char ui_dungeon_play[4];
static short ui_current_field_map, ui_next_field_map;
static unsigned char ui_tmp_element;

static void ui_board_fill(const GameMap *m)
{
    memset(ui_board, 0, sizeof ui_board);
    ui_board[0x5155] = (unsigned char)m->w;
    ui_board[0x5156] = (unsigned char)m->h;
    *(unsigned short *)(ui_board + 0x5158) = (unsigned short)(m->w * 0x12);
    *(unsigned short *)(ui_board + 0x515a) = (unsigned short)(m->h * 0x12);
    for (int x = 0; x < m->w; x++)
        for (int y = 0; y < m->h; y++) {
            ui_board[x * 0x33 + y + 0xd] = (m->flags[x * m->h + y] != 0);
            ui_board[x * 0x33 + y + 0x472c] = 0xff;
            *(unsigned short *)(ui_board + 0x32da + x * 0x66 + y * 2) =
                m->capa3[x * m->h + y];
        }
}

static void ui_pool_setup(UnitPoolEnv *pool)
{
    move_cli_menv.reset_my_stat = hook_reset_my_stat;
    for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
        move_cli_menv.party_globals[i] = &ui_party_globals[i];
    move_cli_menv.dungeon_play = ui_dungeon_play;
    move_cli_menv.hardcore_mode = &ui_hardcore_mode;
    move_cli_menv.current_field_map = &ui_current_field_map;
    move_cli_menv.next_field_map = &ui_next_field_map;
    move_cli_menv.tmp_element = &ui_tmp_element;
    memset(pool, 0, sizeof *pool);
    pool->unit_counts = ui_counts;
    pool->unit_index = ui_index;
    pool->units = ui_units;
    pool->max_enemy_spawn = &move_cli_max_enemy_spawn;
    pool->field_map = ui_board;
    pool->spawn_unit_out = &ui_spawn_unit_out;
    pool->spawn_monster_count_out = &ui_spawn_monster_count;
    pool->status_hooks = &unitstat_hooks;
    pool->pause_byte = &unitpool_pause_byte;
    pool->set_my_stat = move_cli_set_my_stat;
    memset(ui_units, 0, sizeof ui_units);
    memset(ui_counts, 0, sizeof ui_counts);
    memset(ui_index, 0, sizeof ui_index);
}

static GameMap *ui_map_load(const char *root, int map_id)
{
    char path[256];
    snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
    GameMap *m = map_load_file(path, root);
    if (!m)
        fprintf(stderr, "no se pudo cargar %s\n", path);
    return m;
}

/* Vuelca las peticiones de texto encoladas por el dibujo (UiTextList). */
static void ui_print_text(const UiTextList *l)
{
    for (int i = 0; i < l->n; i++)
        printf("TEXT %d %d %d %06x %s\n", l->req[i].x, l->req[i].y,
               l->req[i].align, l->req[i].color, l->req[i].text);
}

/* Vuelca los runs de pixeles pintados (golden de HUD, como el modo gage);
 * un run corta tambien cuando cambia el color, y el 4o campo es el color
 * del run (para sondas sobre zonas solapadas, p.ej. la barra compacta
 * dentro de la caja del lider). */
static void ui_print_rows(const Canvas *c)
{
    for (int y = 0; y < c->h; y++) {
        int run = -1;
        uint8_t r0 = 0, g0 = 0, b0 = 0;
        for (int x = 0; x <= c->w; x++) {
            const uint8_t *p = c->px + ((size_t)y * c->w + (x < c->w ? x : 0)) * 4;
            int on = x < c->w && p[3] != 0;
            int cut = run >= 0 && on &&
                      (p[0] != r0 || p[1] != g0 || p[2] != b0);
            if (on && run < 0) {
                run = x;
                r0 = p[0]; g0 = p[1]; b0 = p[2];
            }
            if ((!on || cut) && run >= 0) {
                printf("ROW %d %d %d %02x%02x%02x\n", y, run, x - 1,
                       r0, g0, b0);
                run = -1;
                if (on) {
                    run = x;
                    r0 = p[0]; g0 = p[1]; b0 = p[2];
                }
            }
        }
    }
}

/* hooks scripted del CLI `shop popup` (unidad 3): retornos inyectables
 * para questionPopupKey/getItemSellPrice/removeItemFromInvenUseIdx/
 * checkFullInven/moveItemShopToInven. */
static int shop_popup_qpk_v, shop_popup_price_v, shop_popup_remret_v;
static uint8_t shop_popup_full_v;

static int shop_popup_qpk(void)
{
    return shop_popup_qpk_v;
}

static int cikey_qkr_v, cikey_n;

static int cikey_qpk(void)
{
    cikey_n++;
    return cikey_qkr_v;
}

static int citouch_n;

static void citouch_h(void)
{
    citouch_n++;
}

static int shop_popup_price(const void *rec)
{
    (void)rec;
    return shop_popup_price_v;
}

static int shop_popup_rem(int id, int n, int sort)
{
    (void)id;
    (void)n;
    (void)sort;
    return shop_popup_remret_v;
}

static int shop_popup_gsort_v;

static int shop_popup_gsort(int a)
{
    (void)a;
    return shop_popup_gsort_v;
}

static void shop_popup_sinv(int a)
{
    (void)a;
}

static uint8_t shop_popup_full(int id, int n)
{
    (void)id;
    (void)n;
    return shop_popup_full_v;
}

/* hooks del CLI `shop invdraw` (unidad 4, drawShopInventory): registran
 * cada op GRP en un log global ops_log para el golden. */
static char shop_inv_ops[8192];
static int shop_inv_slen_v, shop_inv_wear_v = 1;

static void inv_log(const char *fmt, ...)
{
    va_list ap;
    char buf[128];
    int n = (int)strlen(shop_inv_ops);

    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n > 0 && n < (int)sizeof shop_inv_ops - 1)
        shop_inv_ops[n++] = ';';
    snprintf(shop_inv_ops + n, sizeof shop_inv_ops - (size_t)n, "%s",
             buf);
}

static void inv_set_color(int c)
{
    inv_log("c%d", c);
}

static void inv_set_alpha(int a)
{
    inv_log("a%d", a);
}

static void inv_set_scale(int v)
{
    inv_log("s%d", v);
}

static void inv_fill_box(int x, int y, int w, int h, int a, int b)
{
    inv_log("f%d,%d,%d,%d,%d,%d", x, y, w, h, a, b);
}

static void inv_draw_image(int id, int x, int y)
{
    inv_log("i%d,%d,%d", id, x, y);
}

static void inv_active_box(int x, int y, int w, int h)
{
    inv_log("b%d,%d,%d,%d", x, y, w, h);
}

static int inv_str_len(const char *s)
{
    (void)s;
    inv_log("l%d", shop_inv_slen_v);
    return shop_inv_slen_v;
}

static int shop_inv_scol_v;

static int inv_item_str_color(int c)
{
    inv_log("g%d", c);
    return shop_inv_scol_v;
}

/* hooks del CLI `shop hforge` (u24, handleForge): drawCancelButton
 * (bl 0x60bdc @0x41e2a) con contador propio. */
static int hf_dcb_n;

static void hf_dcb_h(void)
{
    hf_dcb_n++;
}

/* hook getRandom (bl 0x6baf4) del CLI `shop a2` (u25): secuencia
 * determinista de valores (rnd=), 0 si se agota. */
static int a2_rnd_seq[8];
static int a2_rnd_n, a2_rnd_i;

static int a2_rnd_h(int n)
{
    (void)n;
    return a2_rnd_i < a2_rnd_n ? a2_rnd_seq[a2_rnd_i++] : 0;
}

extern short *inven_main_sel_ptr;   /* weak en shop.c (u26); strong
                                     * en inventory.c de BRAVO (B2) */

/* gem (s16) en offset off del record r del CLI `shop a2` u26. */
#define A2_GEM(r, off) \
    ((int)(int16_t)((r)[off] | ((r)[(off) + 1] << 8)))

/* hooks u26 del CLI `shop a2` (removeItemFromInven 0x6301c,
 * removeCopyItem 0x62d60, resetMyStat 0x5d174): solo registro. */
static int a2_rifn_count, a2_rifn_id, a2_rifn_n;
static int a2_rci_count, a2_rci_id;
static int a2_rms_count;
static const void *a2_rms_unit;

static int a2_rifn_h(int id, int n)
{
    a2_rifn_count++;
    a2_rifn_id = id;
    a2_rifn_n = n;
    return 0;
}

static void a2_rci_h(int id, int idx)
{
    (void)idx;
    a2_rci_count++;
    a2_rci_id = id;
}

static void a2_rms_h(const void *unit)
{
    a2_rms_count++;
    a2_rms_unit = unit;
}

/* hooks u27 del CLI `shop a2`: alloc 0x1acb0 devuelve un buffer estatico
 * de 0x70 (el original es un malloc que nunca falla); popup area y
 * touch estaticos. */
static unsigned char a2_u27_buf[0x70];
static unsigned char a2_u27_bkey;
static unsigned char a2_u27_conf;
static int a2_u27_key;
static int a2_u27_area[0xe];
static int a2_fti_n;
static int a2_gil_n, a2_gil_last;
static int a2_prices[6];
static int a2_money;
static unsigned char a2_ga, a2_gb, a2_g10;
static int a2_sel;
static int a2_a190 = 480;      /* *(int*)0x1ec190 (default) */
static void *a2_u28_unitp = (void *)0x77;   /* *(GOT 0x79318) */
static int a2_ssgpn, a2_ssgpv;
static int a2_cigmn, a2_cigms, a2_cigmi;
static int a2_spsn, a2_spsp;

static void a2_ssgp_h(int v)
{
    a2_ssgpn++;
    a2_ssgpv = v;
}

static void a2_cigm_h(int state, int init)
{
    a2_cigmn++;
    a2_cigms = state;
    a2_cigmi = init;
}

static void a2_sps_h(int a, int b, int c, int d, int e)
{
    (void)b; (void)c; (void)d; (void)e;
    a2_spsn++;
    a2_spsp = a;
}

static void *a2_alloc_h(int size)
{
    (void)size;
    return a2_u27_buf;
}

static const void *a2_u27_area_h(void)
{
    return a2_u27_area;
}

static void a2_fti_h(void)
{
    a2_fti_n++;
}

static void a2_gil_h(int n)
{
    a2_gil_n++;
    a2_gil_last = n;
}

/* u115: trazador de MC_knlMalloc 0x1acb0 / MC_knlFree 0x6bfc4 para el
 * op `shop gild` (ids de buffer secuenciales; gild_free_h registra QUE
 * puntero libera la funcion real, gild_live_h clasifica slots). */
static void *gild_track[16];
static int gild_track_n;
static int gild_freed_ids[16];
static int gild_freed_n;

static void *gild_alloc_h(int size)
{
    void *p = malloc((size_t)size);

    if (p != NULL && gild_track_n < 16)
        gild_track[gild_track_n++] = p;
    return p;
}

static void gild_free_h(void *p)
{
    int k;

    for (k = 0; k < gild_track_n; k++) {
        if (gild_track[k] == p) {
            if (gild_freed_n < 16)
                gild_freed_ids[gild_freed_n++] = k;
            break;
        }
    }
    free(p);
}

static const char *gild_live_h(intptr_t v)
{
    int k;

    if (v == 0)
        return "null";
    for (k = 0; k < gild_freed_n; k++)
        if (v == (intptr_t)gild_track[gild_freed_ids[k]])
            return "dead";
    for (k = 0; k < gild_track_n; k++)
        if (v == (intptr_t)gild_track[k])
            return "live";
    return "raw";
}

/* hooks u28 del CLI `shop a2` mode=gemt: gemShopTouch @0x3fe44.
 * getBoxUIInfo @0x28cf4 / getButtonUIInfo @0x28d64 devuelven structs
 * estaticos; 0x1c8c4 (helper JNI) y 0x58df0 (setUnitStatus directo)
 * son hooks con registro. */
static int a2_u28_box[4];      /* [0],[4],[8],[0xc] */
static int a2_u28_btn[9];      /* struct 0x24: [0],[4],[0xc],[0x10],
                                * [0x1c],[0x20] usados */
static int a2_u28_strs[6];     /* copia tabla 0x7cda0 (0 = default) */
static int a2_u28_goan, a2_u28_goas, a2_u28_goai;
static int a2_u28_gsusn, a2_u28_gsusst;
static void *a2_u28_unit;

static const int32_t *a2_u28_box_h(void)
{
    return a2_u28_box;
}

static const int32_t *a2_u28_btn_h(void)
{
    return a2_u28_btn;
}

static void a2_u28_goa_h(int str_addr, int idx)
{
    a2_u28_goan++;
    a2_u28_goas = str_addr;
    a2_u28_goai = idx;
}

static void a2_u28_gsus_h(void *unit, int st)
{
    a2_u28_gsusn++;
    a2_u28_unit = unit;
    a2_u28_gsusst = st;
}

static void inv_draw_string(const char *s, int x, int y, int f)
{
    (void)s;
    (void)f;
    inv_log("d%d,%d", x, y);
}

static int inv_check_wear(const void *rec, int flag)
{
    (void)rec;
    (void)flag;
    inv_log("w%d", shop_inv_wear_v);
    return shop_inv_wear_v;
}

static void inv_draw_sub(int x, int y, int w, int h, int spr, int row)
{
    (void)x;
    (void)y;
    (void)w;
    (void)h;
    inv_log("p%d,%d", spr, row);
}

static void inv_draw_gold(int x, int y, int val)
{
    inv_log("y%d,%d,%d", x, y, val);
}

/* hooks del CLI `shop draw` (unidad 5, drawShop @ELF 0x36928): mismo
 * buffer ops= que invdraw (gsc/gfb/gds reutilizados); tokens nuevos
 * U/W/n/T/M/X/2/3/C/P en orden de llamada. */
static int shop_draw_gsp_v;   /* retorno scriptado de getItemSellPrice */

static void ds_ui_box_h(int x, int y, int w, int h, int a, int b)
{
    inv_log("U%d,%d,%d,%d,%d,%d", x, y, w, h, a, b);
}

static void ds_ui_width_h(int x, int y, int w, int a, int b)
{
    inv_log("W%d,%d,%d,%d,%d", x, y, w, a, b);
}

static void ds_font_h(int v)
{
    inv_log("n%d", v);
}

static void ds_thick_h(const char *s, int x, int y, int f)
{
    (void)s;
    inv_log("T%d,%d,%d", x, y, f);
}

static void ds_mi_h(void)
{
    inv_log("M");
}

static void ds_si_h(int px, int py)
{
    inv_log("X%d,%d", px, py);
}

static void ds_dis2_h(int off, int x, int y)
{
    inv_log("2%d,%d,%d", off, x, y);
}

static void ds_disi_h(int id, int x, int y, int f)
{
    inv_log("3%d,%d,%d,%d", id, x, y, f);
}

static void ds_cb_h(void)
{
    inv_log("C");
}

static int ds_gsp_h(void)
{
    inv_log("P%d", shop_draw_gsp_v);
    return shop_draw_gsp_v;
}

/* hooks del CLI `shop alchemy` (unidad 6, checkCraftAlchemy): retorno
 * scriptado de getItemInvenType (types= id:ret) y getItemTotalCount
 * (have= id:cnt); tokens t/k en el mismo buffer ops= (evitan colision
 * con n de la font). */
static int ds_al_ntypes;
static int ds_al_types[64][2];
static int ds_al_nhave;
static int ds_al_have[64][2];

static int ds_giit_h(int id)
{
    int ret = 0, j;

    for (j = 0; j < ds_al_ntypes; j++) {
        if (ds_al_types[j][0] == id) {
            ret = ds_al_types[j][1];
            break;
        }
    }
    inv_log("t%d,%d", id, ret);
    return ret;
}

static int ds_gitc_h(const void *inven, int cnt, int id)
{
    int ret = 0, j;

    (void)inven;
    for (j = 0; j < ds_al_nhave; j++) {
        if (ds_al_have[j][0] == id) {
            ret = ds_al_have[j][1];
            break;
        }
    }
    inv_log("k%d,%d,%d", cnt, id, ret);
    return ret;
}

/* hooks del CLI `shop enckey`/`enctouch` (u18, forgeEnchantKey/Touch):
 * setItem/searchEmptyIdx/getItemList/canISave (bl 0x64230/0x627ae/
 * 0x643b4/0x34614). searchEmptyIdx implementado 1:1 desde el asm
 * @0x627ae-0x627d6: escanea idx = 0..(s8)flag-1 con stride 0x6a,
 * devuelve el primer idx con (s16)id < 0 (cmp r2,#0; blt @0x627be-c0);
 * si no hay, -1 (movs r3,#0xff @0x627d0, (s8) @0x627d4-6). */
static int enc_cis_v;
static int enc_gil_n;
static int enc_gil_last;
static int enc_sei_flag;
static int enc_sei_ret;
static int enc_sit_n;
static int enc_sit_id;
static int enc_sit_color;
static char enc_sit_at[0x20];
static uint8_t enc_item_buf[0x6a];
static uint8_t enc_equip_buf[0x10][0x6a];
static uint8_t enc_inv_buf[0x20][0x6a];
static uint8_t *const enc_equip_base = enc_equip_buf[0];
static uint8_t *const enc_inv_base = enc_inv_buf[0];
static uint8_t enc_b49;
static unsigned char enc_tbuf[0x14];

static void enc_sit_h(void *dst, int id, int color)
{
    const uint8_t *d = (const uint8_t *)dst;

    enc_sit_n++;
    enc_sit_id = id;
    enc_sit_color = color;
    if (d >= enc_equip_base &&
        d < enc_equip_base + sizeof enc_equip_buf)
        snprintf(enc_sit_at, sizeof enc_sit_at, "e%ld",
                 (long)(d - enc_equip_base));
    else
        snprintf(enc_sit_at, sizeof enc_sit_at, "i%ld",
                 (long)(d - enc_inv_base));
}

static int enc_sei_h(const uint8_t *base, int flag)
{
    int idx;

    (void)base;
    enc_sei_flag = flag;
    for (idx = 0; idx < (int)(int8_t)(uint8_t)flag; idx++) {
        int id = (int16_t)(enc_inv_base[idx * 0x6a] |
                           (enc_inv_base[idx * 0x6a + 1] << 8));

        if (id < 0) {
            enc_sei_ret = idx;
            return idx;
        }
    }
    enc_sei_ret = -1;
    return -1;
}

static void enc_gil_h(int n)
{
    enc_gil_n++;
    enc_gil_last = n;
}

static int enc_cis_h(void)
{
    return enc_cis_v;
}

/* hooks del CLI `shop ccpop` (unidad 8, drawCraftCrystalPopup):
 * tokens A/4/I/J; getPopupArea devuelve un area estatica con x en
 * +8 e y en +0xc. */
static int ccp_area[4];

static const void *ccp_gpa_h(void)
{
    return ccp_area;
}

static void ccp_dia_h(const char *s, int x, int y, int a, int b,
                      int c, int d, int e)
{
    (void)s;
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    inv_log("A%d,%d", x, y);
}

static void ccp_dic_h(int id, int x, int y)
{
    inv_log("4%d,%d,%d", id, x, y);
}

static void ccp_gdi5_h(int id, int x, int y, int a, int b)
{
    inv_log("I%d,%d,%d,%d,%d", id, x, y, a, b);
}

static void ccp_gsi9_h(int x, int y, int w, int h, int spr, int row,
                       int a, int b, int c)
{
    inv_log("J%d,%d,%d,%d,%d,%d,%d,%d,%d", x, y, w, h, spr, row, a,
            b, c);
}

static void grp_dex_h(int id, int x, int y, int p3, int a, int b)
{
    inv_log("E%d,%d,%d,%d,%d,%d", id, x, y, p3, a, b);
}

/* hook del CLI `shop deldraw` (u101): GL_DrawSubImageEX (bl 0x69668,
 * 10 args). */
static void dd_gsx_h(int x, int y, int w, int h, int img, int srcx,
                     int srcy, int p8, int p9, int p10)
{
    inv_log("X%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", x, y, w, h, img, srcx,
            srcy, p8, p9, p10);
}

/* getLocalizedString @0x1cc74 (u21 dmelting): tabla loc=KEY=VAL del
 * CLI; sin match devuelve la clave (sustitucion documentada). */
static char dm_lockeys[16][32];
static char dm_locvals[16][96];
static int dm_locn;

static const char *dm_loc_h(const char *key)
{
    int i;

    for (i = 0; i < dm_locn; i++)
        if (!strcmp(dm_lockeys[i], key))
            return dm_locvals[i];
    return key;
}

int main(int argc, char **argv)
{
    if (argc < 4 && (argc < 3 || (strcmp(argv[2], "events") != 0 &&
                                  strcmp(argv[2], "bootinit0") != 0))) {
        fprintf(stderr, "uso: %s <assets_root> <idle|walk|attack|death> <out.ppm> [n_frames] [dir] [charIdx] [traje_body] [ocultar_slots]\n"
                        "      %s <assets_root> scaled <idle|walk|attack|death> <out.ppm> [n_frames] [dir] [charIdx] [modo 1|2|9] [escala] (drawScalingUnit @0x554b8)\n"
                        "      %s <assets_root> dialog <lang 0=EN|1=ES|2=JP|3=KO> <escena> [out.txt] (loadDialogBuffer @0x5a77c)\n"
                        "      %s <assets_root> map <mapId> <out.ppm> (suelo compuesto, createFullMap @0x49aa4)\n"
                        "      %s <assets_root> mapfull <mapId> <out.ppm> (suelo + objetos capa3, drawMap @0x33b3c)\n"
                        "      %s <assets_root> camera <mapW> <mapH> <frames> <tx> <ty> [shake] [dir] (setCamera @0x33fe4 / updateCamera @0x34098 / setDrawLimit @0x33e78)\n"
                        "      %s <assets_root> frame <mapId> <out.ppm> <camTileX> <camTileY> [units char@tx:ty,...] (drawMap @0x33b3c end-to-end)\n"
                        "      %s <assets_root> events [mapId] (tabla getStatusValue / volcado loadEvent @0x34584)\n"
                        "      %s <assets_root> eventsim <mapId> (putEvent+runEvent con hooks de log)\n"
                        "      %s <assets_root> move <mapId> <dirstring> (traza unitWarMove @0x64808; chars 0..7, 8 = none)\n"
                        "      %s <assets_root> npc <mapId> (spawn de capa3 via tabla de triples, loadMap @0x35b6c)\n"
                        "      %s <assets_root> melee <mapId> [att=X:Y] [tgt=X:Y] [mid=N] [n=TICKS] [hp=N] [seed=S] [set=IDX:OFF:VAL[:2],...] [find=0|1|2 src=N] [direct=ATT:TGT[:N]] [hit=N] [kill=N] (nucleo melee M2a, normalHitUnit @0x61634)\n"
                        "      %s <assets_root> strtable <n> (getLocalizedString @0x2cc74: tabla KEY_STR del arsc)\n"
                        "      %s <assets_root> npcname <mapId> <liderTx> <liderTy> <dir> (drawNPCName @0x57eb0)\n"
                        "      %s <assets_root> minimap <mapId> [liderTx liderTy] [overlay] (createDetailMiniMap/drawDetailMiniMap @0x494e0/0x4d30c)\n"
                        "      %s <assets_root> warstat <hp> <hpmax> <mp> <mpmax> <t88> <t8c> <lvl> <charIdx> <tick> <status> (drawWarStat @0x5bfd4)\n"
                        "      %s <assets_root> loadstatus <w> <h> <paso> <total> <out.ppm> (drawLoadStatus @0x32a00)\n"
                        "      %s <assets_root> bootrun <loadType> <frames> [confirm_at] (setLoadType @0x32884 + updateLoad @0x32b90)\n"
                        "      %s <assets_root> bootlogo <loadType> <frames> (handleLogo @0x38db4 via drawViolence/drawOddyArtsLogo)\n"
                        "      %s <assets_root> bootpub <frames> (drawPublishLogo @0x2a4e8)\n"
                        "      %s <assets_root> bootinit0 (_INIT_0 @0x22fd4)\n"
                        "      %s <assets_root> bootinit <lang|-> (startGameInit @0x32934 / setLocaleType @0x1cdb8)\n"
                        "      %s <assets_root> ptouch <ready> <tx> <ty> <zx> <zy> <zw> <zh> [flag] [arg] (totalPopupTouch @0x27a78)\n"
                        "      %s <assets_root> combo rdstr rcnt=<n> rbuf=<hex> [rpos=<n>] (readDataString @0x59c60)\n"
                        "      %s <assets_root> combo gadl gbuf=<hex> gcap=<n> (getArrayDataLength @0x55d30)\n"
                        "      %s <assets_root> combo eupd [eurange=<n>] [eualen=<n>] [eumapid=<n>] [eumap=<hex>] (updateEnemyUnitCommon @0x64260)\n"
                        "      %s <assets_root> combo ubidx ukind=<n> usk=<n> [suk=<k0>,...] (getUnitUseBuffIndex @0x66a54)\n"
                        "      %s <assets_root> combo css csize=<n> cscale=<n> (calcScaledSize @0x4fa5c)\n"
                        "      %s <assets_root> combo sud sdir=<n> (setUnitDirection @0x58de8)\n"
                        "      %s <assets_root> combo icpi iinv=<hex> [irec=<idx>:<hex>] imax=<n> iid=<n> (itemCountPlusIdx @0x65144)\n"
                        "      %s <assets_root> combo iws iwsid=<n> (getItemWeaponStyle @0x638c0)\n"
                        "      %s <assets_root> combo gsi gidx=<n> gflag=<n> [gtab=<hex>] (getSortIndex @0x630d4)\n"
                        "      %s <assets_root> combo ipu ipuidx=<n> (isThisPortalUnit @0x5b804)\n"
                        "      %s <assets_root> combo rmm rmmmon=<n> rmmamt=<n> [rmmflg=<n>] (resetMyMoney @0x60e54)\n"
                        "      %s <assets_root> combo sbui uix=<n> uiy=<n> uiw=<n> uih=<n> ubx=<n> ubw=<n> ubh=<n> [uba5=<n>] (setBoxUIInfo/setButtonUIInfoByBoxInfo @0x28cd0/0x28d2c)\n"
                        "      %s <assets_root> combo sbbb uix=<n> uiy=<n> uiw=<n> uih=<n> [uba5=<n>] [uba6=<n>] (setButtonUIBaseInfo @0x28d00)\n"
                        "      %s <assets_root> combo ppt ptlo=<n> pthi=<n> pt0lo=<n> pt0hi=<n> (setProcessTime/getProcessTime @0x61d9c/0x61db4)\n"
                        "      %s <assets_root> combo gsa gsaval=<n> (GL_SetAlpha @0x6cda0)\n"
                        "      %s <assets_root> combo gsct gsctv=<n> (GRP_Set/getScaleType @0x6927c/0x6928c)\n"
                        "      %s <assets_root> combo sni nival=<n> (setNoticeIndex @0x1d4dc)\n"
                        "      %s <assets_root> combo snlc nlcv=<n> (setNoticeTotalLineCount @0x1d4fc)\n"
                        "      %s <assets_root> combo slt sltv=<str> (setLocaleType @0x1cdb8)\n"
                        "      %s <assets_root> combo stp stpv=<n> (setTouchPhone @0x691a4 + isThisTouchPhone @0x691b4)\n"
                        "      %s <assets_root> combo ittp (isThisTouchPhone @0x691b4, global a 0)\n"
                        "      %s <assets_root> combo itss (isTouchScreenSupport @0x691a0)\n"
                        "      %s <assets_root> combo gpv (getPlatformVersion @0x1ce4c)\n"
                        "      %s <assets_root> combo slg slgv=<n> (set/getLogoStatus @0x28d90/0x28da0)\n"
                        "      %s <assets_root> combo ssel sselv=<n> (set/getSelectIndex @0x28d70/0x28d80)\n"
                        "      %s <assets_root> combo sdiy sdiyv=<n> (setDrawItemInfoStartY @0x29e04)\n"
                        "      %s <assets_root> combo sdiy2 sdiy2v=<n> (setDrawItemInfoStartY2 @0x2cba0)\n"
                        "      %s <assets_root> combo gisi gisiv=<n> (getItemSelectIndex @0x28324)\n"
                        "      %s <assets_root> combo sbidx sbidxv=<n> (setButtonInfoIndex @0x29b5c)\n",
                        argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0]);
        return 2;
    }
    const char *root = argv[1];
    if (!strcmp(argv[2], "bguard")) {
        /* bguard <v> — setBossGuardOff @0x5bf3c + getBossStatusGuardOff
         * @0x5c068 sobre el byte de guardia rota (global 0x11c43f). */
        static unsigned char bg_flag;
        boss_set_guard_off(&bg_flag, (argc > 3) ? atoi(argv[3]) : 0);
        printf("BG %d\n", boss_get_status_guard_off(&bg_flag));
        return 0;
    }
    if (!strcmp(argv[2], "bossanim")) {
        /* bossanim <bossId(0x6f..0x74)> <fase 0-2> <patronAtq 0-3> <n_frames>
         * Vuelca la secuencia de anim de motion/ready de un boss
         * (getBossSkillMotionAnimNumber @0x5c184 / Ready @0x5c0bc) + datos
         * por fase (getBossDataValue @0x5becc). Formato por linea:
         *   <frame> <motion_anim> <ready_anim>
         * y la primera linea: data[idx0..18] del boss/fase. */
        if (argc < 7) {
            fprintf(stderr, "bossanim necesita <bossId> <fase> <patronAtq> <n_frames>\n");
            return 2;
        }
        int boss_id = (int)strtol(argv[3], 0, 0);
        int phase = atoi(argv[4]);
        int atk_pat = atoi(argv[5]);
        int n_frames = atoi(argv[6]);
        printf("data");
        for (int i = 0; i < 19; i++)
            printf(" %d", boss_data_value(boss_id, phase, i));
        printf("\n");
        for (int f = 0; f < n_frames; f++)
            printf("%d %d %d\n", f,
                   boss_skill_motion_anim_number(boss_id, phase, atk_pat, f),
                   boss_skill_ready_motion_anim_number(boss_id, phase, atk_pat, f));
        printf("dur pat0=%d pat1=%d pat2=%d pat3=%d ready0=%d ready1=%d\n",
               skill_desc_duration(boss_data_value(boss_id, phase, 7)),
               skill_desc_duration(boss_data_value(boss_id, phase, 10)),
               skill_desc_duration(boss_data_value(boss_id, phase, 13)),
               skill_desc_duration(boss_data_value(boss_id, phase, 16)),
               skill_desc_duration(boss_data_value(boss_id, phase, 8)),
               skill_desc_duration(boss_data_value(boss_id, phase, 11)));
        return 0;
    }
    if (!strcmp(argv[2], "heroskill")) {
        /* heroskill <unit[0x98]> <n_skills> — getHeroSkillMotionAnimNumber */
        if (argc < 5) { fprintf(stderr, "heroskill necesita <unit98> <n_skills>\n"); return 2; }
        int u98 = atoi(argv[3]);
        int n = atoi(argv[4]);
        for (int s = 0; s < n; s++)
            printf("%d %d\n", s, hero_skill_motion_anim_number(u98, s));
        return 0;
    }
    if (!strcmp(argv[2], "bossai")) {
        /* bossai <bossId 0x6f..0x74> <hp> <hpMax> <nTicks> [seed]
         * - updateBossUnit @0x5cd68 end-to-end con RNG determinista (LCG)
         *   inyectado y hooks pasivos (move_to_target=1, resto no-op,
         *   eventos logueados). Opcional: [seed] [estadoInicial] [guardOff].
         *   Por tick: boss_update() y luego frame++
         *   (updateUnitActionCount @0x68ecc: cap 0x752f). */
        if (argc < 7) {
            fprintf(stderr, "bossai necesita <bossId> <hp> <hpMax> <nTicks> [seed]\n");
            return 2;
        }
        static BossUnit bu;
        memset(&bu, 0, sizeof bu);
        bu.id = (int)strtol(argv[3], 0, 0);
        bu.hp = atoi(argv[4]);
        bu.hp_max = atoi(argv[5]);
        int n_ticks = atoi(argv[6]);
        bossai_lcg_state = (argc > 7) ? (unsigned)strtoul(argv[7], 0, 0) : 1u;
        bu.ai_state = (argc > 8) ? atoi(argv[8]) : 0;
        bu.guard_off = (argc > 9) ? atoi(argv[9]) : 0;
        boss_refresh_phase(&bu);
        BossHooks hk;
        hk.rng = bossai_rng;
        hk.move_to_target = bossai_move;
        hk.set_target_area = bossai_noop;
        hk.skill_effect = bossai_noop_skill;
        hk.set_direction = bossai_noop_dir;
        hk.spawn_minions = bossai_noop;
        hk.on_event = bossai_event;
        for (int t = 0; t < n_ticks; t++) {
            boss_update(&bu, &hk);
            printf("T %d st %d fr %d anim %d atk %d mov %d tm %d rep %d f83 %d c9 %d cc %d ph %d\n",
                   t, bu.ai_state, bu.frame, bu.anim_set, bu.atk_pat, bu.move_pat,
                   bu.timer, bu.repeats, bu.flag83, bu.mode_c9, bu.tint_cc, bu.phase);
            bu.frame++;
            if (bu.frame > 29999) bu.frame = 0;
        }
        return 0;
    }
    if (!strcmp(argv[2], "unitstat")) {
        /* unitstat <statuses CSV> <updatesPorStatus> <seed> <a6>
         *         <pauseInit> <modeC9> <tintCC> <flag12> <bossId> <gate71>
         * setUnitStatus @0x68df0 + updateUnitActionCount @0x68ecc +
         * spawnBossMonster @0x6ccb4: traza de estado por operacion. */
        if (argc < 13) {
            fprintf(stderr, "unitstat necesita 10 argumentos\n");
            return 2;
        }
        static UnitStat u;
        memset(&u, 0, sizeof u);
        static unsigned char pause_byte;
        int updates = atoi(argv[4]);
        unitstat_lcg_state = (unsigned)strtoul(argv[5], 0, 0);
        u.s16_a6 = (short)atoi(argv[6]);
        pause_byte = (unsigned char)atoi(argv[7]);
        u.mode_c9 = (unsigned char)atoi(argv[8]);
        u.tint_cc = (int)strtol(argv[9], 0, 0);
        u.flag_12 = (signed char)atoi(argv[10]);
        int boss_id = (int)strtol(argv[11], 0, 0);
        int gate71 = atoi(argv[12]);
        UnitStatHooks hk;
        hk.rng = unitstat_rng;
        hk.is_hero_unit = unitstat_is_hero;
        hk.spawn_monster = unitstat_spawn;
        printf("INIT st=%d fr=%d ae=%d b8=%d c9=%d ca=%d cc=%d d0=%d pause=%d\n",
               u.status_96, u.frame_ac, u.timer_ae, u.timer_b8, u.mode_c9,
               u.mode_ca_backup, u.tint_cc, u.tint_d0_backup, pause_byte);
        char *s = argv[3];
        while (*s) {
            int st = (int)strtol(s, &s, 0);
            unit_set_status(&u, st, &hk, &pause_byte);
            printf("SET st=%d fr=%d c9=%d ca=%d cc=%d d0=%d pause=%d\n",
                   u.status_96, u.frame_ac, u.mode_c9, u.mode_ca_backup,
                   u.tint_cc, u.tint_d0_backup, pause_byte);
            for (int t = 0; t < updates; t++) {
                unit_update_action_count(&u, pause_byte);
                printf("UPD fr=%d ae=%d b8=%d\n", u.frame_ac, u.timer_ae,
                       u.timer_b8);
            }
            if (*s == ',') s++;
        }
        boss_spawn_monster(&u, boss_id, gate71, &hk);
        return 0;
    }
    if (!strcmp(argv[2], "item")) {
        /* item <count> <plus>
         * checkEquipItem @0x63b3c + getItemSellPrice @0x63b4c sobre los
         * 868 ids de ITEM_DATA/ITEM_PRICE_DATA (gamedata.h). */
        if (argc < 5) {
            fprintf(stderr, "item necesita <count> <plus>\n");
            return 2;
        }
        int n_ids = (int)(sizeof ITEM_DATA / 9);
        int count = atoi(argv[3]);
        unsigned char plus = (unsigned char)atoi(argv[4]);
        printf("N %d\n", n_ids);
        for (int id = 0; id < n_ids; id++) {
            unsigned char type = (unsigned char)ITEM_DATA[id * 9];
            ItemRef it;
            memset(&it, 0, sizeof it);
            it.id = (short)id;
            it.count = (short)count;
            it.plus = plus;
            printf("ID %d TYP %d EQUIP %d PRICE %d\n", id, type,
                   item_check_equip(type), item_sell_price(&it));
        }
        return 0;
    }
    if (!strcmp(argv[2], "inven") && argc >= 4 && !strcmp(argv[3], "rmitem")) {
        /* inven rmitem [k=v ...] - removeItemFromInven @ELF 0x6301c
         * (u109). id= n= y estado del inventario real: m0=/m1=/m2= (max
         * por cat 0/1/2) y s0=/s1=/s2= (lista id:cnt,id:cnt de slots;
         * cur_size = nº de slots llenos, como el inventario real del
         * juego: removeCopyItem @0x62d60 (u110) solo es alcanzable con
         * idx < cur). Salida ret= y out0=/out1=/out2= (pares id:cnt de
         * los slots con id >= 0 tras la llamada; la compaction desplaza
         * los slots siguientes y deja el ultimo a 0xffff). */
        int rid = 0, rn = 0;
        int rmax[3] = {0, 0, 0};
        int rfill[3] = {0, 0, 0};
        unsigned char *rarr[3];
        int rc, r_i, r_a;

        rarr[0] = &inven_main[0][0];
        rarr[1] = &inven_stuff[0][0];
        rarr[2] = &inven_card[0][0];
        memset(&inven_main[0][0], 0xff, sizeof inven_main);
        memset(&inven_stuff[0][0], 0xff, sizeof inven_stuff);
        memset(&inven_card[0][0], 0xff, sizeof inven_card);
        inven_main_max_size = 0;
        inven_main_cur_size = 0;
        inven_stuff_max_size = 0;
        inven_stuff_cur_size = 0;
        inven_card_max_size = 0;
        inven_card_cur_size = 0;
        for (r_a = 4; r_a < argc; r_a++) {
            const char *a = argv[r_a];
            if (!strncmp(a, "id=", 3))
                rid = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "n=", 2))
                rn = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "m0=", 3))
                rmax[0] = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "m1=", 3))
                rmax[1] = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "m2=", 3))
                rmax[2] = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "s0=", 3) || !strncmp(a, "s1=", 3) ||
                     !strncmp(a, "s2=", 3)) {
                int cat = a[1] - '0';
                const char *p = a + 3;

                while (*p) {
                    int sid = (int)strtol(p, (char **)&p, 0);
                    int scnt = 1;

                    if (*p == ':') {
                        p++;
                        scnt = (int)strtol(p, (char **)&p, 0);
                    }
                    if (sid >= 0 && rmax[cat] > 0) {
                        if (rfill[cat] < rmax[cat] &&
                            rfill[cat] < 0x100) {
                            unsigned char *rec =
                                rarr[cat] + rfill[cat] * 0x6a;

                            rec[0] = (unsigned char)(sid & 0xff);
                            rec[1] = (unsigned char)((sid >> 8) & 0xff);
                            rec[2] = (unsigned char)(scnt & 0xff);
                            rec[3] = (unsigned char)((scnt >> 8) & 0xff);
                            rfill[cat]++;
                        }
                    }
                    if (*p == ',')
                        p++;
                    else
                        break;
                }
            }
        }
        inven_main_max_size = (unsigned char)rmax[0];
        inven_stuff_max_size = (unsigned char)rmax[1];
        inven_card_max_size = (unsigned char)rmax[2];
        inven_main_cur_size = (unsigned char)rfill[0];
        inven_stuff_cur_size = (unsigned char)rfill[1];
        inven_card_cur_size = (unsigned char)rfill[2];
        rc = inven_remove_item(rid, rn);
        printf("ret=%d\n", rc);
        for (r_i = 0; r_i < 3; r_i++) {
            int s_i, first = 1;

            printf("out%d=", r_i);
            for (s_i = 0; s_i < rmax[r_i]; s_i++) {
                unsigned char *rec = rarr[r_i] + s_i * 0x6a;
                int sid = (short)(rec[0] | (rec[1] << 8));
                int scnt = (unsigned short)(rec[2] | (rec[3] << 8));

                if (sid >= 0) {
                    printf(first ? "%d:%d" : ",%d:%d", sid, scnt);
                    first = 0;
                }
            }
            printf("\n");
        }
        return 0;
    }
    if (!strcmp(argv[2], "inven") && argc >= 4 && !strcmp(argv[3], "rsum")) {
        /* inven rsum [k=v ...] - resetSlotSumItemId @ELF 0x28548 +
         * resetSlotSum @ELF 0x284cc (u113). id= (item buscado en la
         * copy tab @0x10ff9e) y ct= (lista type:val@rec,... para llenar
         * records de la tab: type s8 en +0, val s16 en +2, que el asm
         * compara como (s16)id). Estado del inventario real igual que
         * rmitem: m0/m1/m2= (max) y s0/s1/s2= (id:cnt de slots llenos;
         * cur = n_filled) para que getItemTotalCount @0x65018 calcule
         * la suma. Salida sum= con los 8 valores (s16) de rec[4] tras
         * la llamada. */
        int vid = 0, vid_set = 0;
        int vmax[3] = {0, 0, 0};
        int vfill[3] = {0, 0, 0};
        unsigned char *varr[3];
        int v_i, v_a;

        varr[0] = &inven_main[0][0];
        varr[1] = &inven_stuff[0][0];
        varr[2] = &inven_card[0][0];
        memset(&inven_main[0][0], 0xff, sizeof inven_main);
        memset(&inven_stuff[0][0], 0xff, sizeof inven_stuff);
        memset(&inven_card[0][0], 0xff, sizeof inven_card);
        memset(inven_copy_tab, 0, sizeof inven_copy_tab);
        inven_main_max_size = 0;
        inven_main_cur_size = 0;
        inven_stuff_max_size = 0;
        inven_stuff_cur_size = 0;
        inven_card_max_size = 0;
        inven_card_cur_size = 0;
        for (v_a = 4; v_a < argc; v_a++) {
            const char *a = argv[v_a];
            if (!strncmp(a, "id=", 3)) {
                vid = (int)strtol(a + 3, 0, 0);
                vid_set = 1;
            } else if (!strncmp(a, "m0=", 3))
                vmax[0] = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "m1=", 3))
                vmax[1] = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "m2=", 3))
                vmax[2] = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "ct=", 3)) {
                const char *p = a + 3;

                while (*p) {
                    int rt = (int)strtol(p, (char **)&p, 0);
                    int rv = 0;
                    int rc2 = 0;

                    if (*p == ':') {
                        p++;
                        rv = (int)strtol(p, (char **)&p, 0);
                    }
                    if (*p == '@') {
                        p++;
                        rc2 = (int)strtol(p, (char **)&p, 0);
                    }
                    if (rc2 >= 0 && rc2 < 8) {
                        unsigned char *rec =
                            &inven_copy_tab[rc2 * 0xa];

                        rec[0] = (unsigned char)(rt & 0xff);
                        rec[2] = (unsigned char)(rv & 0xff);
                        rec[3] = (unsigned char)((rv >> 8) & 0xff);
                    }
                    if (*p == ',')
                        p++;
                    else
                        break;
                }
            } else if (!strncmp(a, "s0=", 3) || !strncmp(a, "s1=", 3) ||
                       !strncmp(a, "s2=", 3)) {
                int cat = a[1] - '0';
                const char *p = a + 3;

                while (*p) {
                    int sid = (int)strtol(p, (char **)&p, 0);
                    int scnt = 1;

                    if (*p == ':') {
                        p++;
                        scnt = (int)strtol(p, (char **)&p, 0);
                    }
                    if (sid >= 0 && vmax[cat] > 0) {
                        if (vfill[cat] < vmax[cat] &&
                            vfill[cat] < 0x100) {
                            unsigned char *rec =
                                varr[cat] + vfill[cat] * 0x6a;

                            rec[0] = (unsigned char)(sid & 0xff);
                            rec[1] = (unsigned char)((sid >> 8) & 0xff);
                            rec[2] = (unsigned char)(scnt & 0xff);
                            rec[3] = (unsigned char)((scnt >> 8) & 0xff);
                            vfill[cat]++;
                        }
                    }
                    if (*p == ',')
                        p++;
                    else
                        break;
                }
            }
        }
        inven_main_max_size = (unsigned char)vmax[0];
        inven_stuff_max_size = (unsigned char)vmax[1];
        inven_card_max_size = (unsigned char)vmax[2];
        inven_main_cur_size = (unsigned char)vfill[0];
        inven_stuff_cur_size = (unsigned char)vfill[1];
        inven_card_cur_size = (unsigned char)vfill[2];
        if (!vid_set) {
            fprintf(stderr, "rsum necesita id=\n");
            return 2;
        }
        inven_reset_slot_sum_item_id(vid);
        printf("sum=");
        for (v_i = 0; v_i < 8; v_i++) {
            const unsigned char *rec = &inven_copy_tab[v_i * 0xa];
            int s = (short)((unsigned)rec[4] | ((unsigned)rec[5] << 8));

            printf(v_i ? ",%d" : "%d", s);
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[2], "inven") && argc >= 4 && !strcmp(argv[3], "udata")) {
        /* inven udata <id> - getItemUseDataType @ELF 0x630f8 +
         * getItemUseDataIdx @ELF 0x63124 (u114) sobre la tabla use-item
         * @0xe7ab2 (34 records de 8: id s16, type u8). Salida type= e
         * idx= con -1 cuando el id no esta en la tabla. */
        int uid;

        if (argc < 5) {
            fprintf(stderr, "udata necesita id\n");
            return 2;
        }
        uid = (int)strtol(argv[4], 0, 0);
        printf("type=%d idx=%d\n",
               inven_get_item_use_data_type(uid),
               inven_get_item_use_data_idx(uid));
        return 0;
    }
    if (!strcmp(argv[2], "inven") && argc >= 4 && !strcmp(argv[3], "sort")) {
        /* inven sort [k=v ...] - sortInventory @ELF 0x629d8 (u111).
         * cat= (0..5), cur= (cur_size del inventario del cat) y s=
         * (lista id:cnt,... de los slots). Salida tab= con los primeros
         * cur valores de la tabla de indices u16 del cat (la tabla es
         * lo unico que el sort toca; los records no se mueven). */
        int scat = 0, scur = 0;
        unsigned char *sarr = 0;
        unsigned short *stab = 0;
        int scap = 0, sinv_cap = 0, s_i;
        int first = 1;

        for (s_i = 4; s_i < argc; s_i++) {
            const char *a = argv[s_i];
            if (!strncmp(a, "cat=", 4))
                scat = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "cur=", 4))
                scur = (int)strtol(a + 4, 0, 0);
        }
        switch (scat) {
        case 0:
            sarr = &inven_main[0][0];
            stab = question_sort_tab;       /* 0x11cb62 */
            scap = (int)(sizeof question_sort_tab /
                         sizeof question_sort_tab[0]);
            sinv_cap = INVEN_MAIN_SLOTS;
            break;
        case 1:
            sarr = &inven_stuff[0][0];
            stab = inven_sort_tab_11cb22;   /* 0x11cb22 */
            scap = 32;
            sinv_cap = INVEN_STUFF_SLOTS;
            break;
        case 2:
            sarr = &inven_card[0][0];
            stab = inven_sort_tab_11ca62;   /* 0x11ca62 */
            scap = 96;
            sinv_cap = INVEN_CARD_SLOTS;
            break;
        case 3:
            sarr = &inven_unk_11ebc4[0][0];
            stab = inven_sort_tab_11c9e2;   /* 0x11c9e2 */
            scap = 64;
            sinv_cap = 64;
            break;
        case 5:
            sarr = &inven_unk_11e732[0][0];
            stab = inven_sort_tab_11c9dc;   /* 0x11c9dc */
            scap = 3;
            sinv_cap = 3;
            break;
        default:
            stab = 0;
            break;
        }
        if (sarr) {
            memset(sarr, 0xff, (size_t)sinv_cap * 0x6a);
            if (scat <= 2) {
                if (scat == 0)
                    inven_main_cur_size = (unsigned char)scur;
                else if (scat == 1)
                    inven_stuff_cur_size = (unsigned char)scur;
                else
                    inven_card_cur_size = (unsigned char)scur;
            } else if (scat == 3)
                inven_unk_11ebc3_cur = (unsigned char)scur;
            else if (scat == 5)
                inven_unk_11e731_cur = (unsigned char)scur;
        }
        for (s_i = 4; s_i < argc; s_i++) {
            const char *a = argv[s_i];
            if (!strncmp(a, "s=", 2) && sarr) {
                const char *p = a + 2;

                while (*p) {
                    int sid = (int)strtol(p, (char **)&p, 0);
                    int scnt = 1;
                    int slot = 0;

                    if (*p == ':') {
                        p++;
                        scnt = (int)strtol(p, (char **)&p, 0);
                    }
                    if (*p == '@') {
                        p++;
                        slot = (int)strtol(p, (char **)&p, 0);
                    }
                    if (sid >= 0 && slot < sinv_cap) {
                        unsigned char *rec = sarr + slot * 0x6a;

                        rec[0] = (unsigned char)(sid & 0xff);
                        rec[1] = (unsigned char)((sid >> 8) & 0xff);
                        rec[2] = (unsigned char)(scnt & 0xff);
                        rec[3] = (unsigned char)((scnt >> 8) & 0xff);
                    }
                    if (*p == ',')
                        p++;
                    else
                        break;
                }
            }
        }
        inven_sort_inventory(scat);
        printf("tab=");
        if (stab && sarr) {
            for (s_i = 0; s_i < scur && s_i < scap; s_i++) {
                printf(first ? "%d" : ",%d", (int)stab[s_i]);
                first = 0;
            }
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[2], "inven") && argc >= 4 && !strcmp(argv[3], "cqin")) {
        /* inven cqin [k=v ...] - checkQuestItemNum @ELF 0x63634 (u112).
         * id= (item id), n= (count, r1), tt= (lista qidx:val,... para
         * rellenar inven_quest_type_tab @0x110dae), st= (estado u16
         * 0x10ea54) y fl= (flag u8 0x110af6). El asm llama a la funcion
         * desde inven_put_item con (id, total); aqui se invoca directo.
         * Salida: act= (0x110af8), q= (0x110afc indice del record),
         * cnt= (0x110afa), tim= (0x110afe) y fl= (0x110af6 post-cola;
         * el timer leido como (s16) para ver el 0xffff de cancelacion). */
        int c_id = -1, c_n = 0, c_i;

        for (c_i = 4; c_i < argc; c_i++) {
            const char *a = argv[c_i];
            if (!strncmp(a, "id=", 3))
                c_id = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "n=", 2))
                c_n = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "st=", 3))
                inven_hook_10ea54 =
                    (unsigned short)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "fl=", 3))
                quest_toast_flag_110af6 =
                    (unsigned char)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "tt=", 3)) {
                const char *p = a + 3;

                while (*p) {
                    int qi = (int)strtol(p, (char **)&p, 0);
                    int qv = 0;

                    if (*p == ':') {
                        p++;
                        qv = (int)strtol(p, (char **)&p, 0);
                    }
                    if (qi >= 0 && qi < 0xa7)
                        inven_quest_type_tab[qi] = (short)qv;
                    if (*p == ',')
                        p++;
                    else
                        break;
                }
            }
        }
        if (c_id < 0) {
            fprintf(stderr, "cqin necesita id=\n");
            return 2;
        }
        inven_check_quest_item_num(c_id, c_n);
        printf("act=%d q=%d cnt=%d tim=%d fl=%d\n",
               (int)quest_toast_active_110af8,
               (int)quest_toast_quest_110afc,
               (int)quest_toast_count_110afa,
               (int)(short)quest_toast_timer_110afe,
               (int)quest_toast_flag_110af6);
        return 0;
    }
    if (!strcmp(argv[2], "mystat")) {
        /* mystat <param2> <hardcore> <dpflag> <curmap> <nextmap> <tmpelem>
         *        <u2> <u12> <a6>
         * setMyStat @0x5fda8 sobre una unidad de 0x1e0 bytes pre-llenada
         * con 0xAB (los bytes que el original no toca quedan visibles en
         * el golden). resetMyStat queda como hook contado. */
        if (argc < 12) {
            fprintf(stderr, "mystat necesita 9 argumentos\n");
            return 2;
        }
        static unsigned char unit[0x1e0];
        static unsigned short party_globals[MYSTAT_N_PARTY_GLOBALS];
        static unsigned char hardcore_mode;
        static unsigned char dungeon_play[4];
        static short current_field_map;
        static short next_field_map;
        static unsigned char tmp_element;
        int param2 = atoi(argv[3]);
        hardcore_mode = (unsigned char)atoi(argv[4]);
        dungeon_play[0] = (unsigned char)atoi(argv[5]);
        current_field_map = (short)atoi(argv[6]);
        next_field_map = (short)atoi(argv[7]);
        tmp_element = (unsigned char)atoi(argv[8]);
        memset(unit, 0xab, sizeof unit);
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            party_globals[i] = 0xbeef;
        *(short *)(unit + 2) = (short)atoi(argv[9]);
        unit[0x12] = (unsigned char)atoi(argv[10]);
        *(short *)(unit + 0xa6) = (short)atoi(argv[11]);
        MystatEnv env;
        memset(&env, 0, sizeof env);
        env.reset_my_stat = hook_reset_my_stat;
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            env.party_globals[i] = &party_globals[i];
        env.dungeon_play = dungeon_play;
        env.hardcore_mode = &hardcore_mode;
        env.current_field_map = &current_field_map;
        env.next_field_map = &next_field_map;
        env.tmp_element = &tmp_element;
        mystat_reset_calls = 0;
        mystat_set_my_stat(unit, param2, &env);
        printf("RESETCALLS %d\n", mystat_reset_calls);
        printf("PG");
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            printf(" %d", party_globals[i]);
        printf("\n");
        printf("U ");
        for (int i = 0; i < 0x1e0; i++)
            printf("%02x", unit[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[2], "resetstat")) {
        /* resetstat <a6> <hardcore> <curmap> <nextmap> <b6> <b9>
         *          <party90> <party20> <wave5> <wave6> <u2> <u12> <u82>
         * resetMyStat @0x5d174 fase A sobre una unidad de 0x1e0 bytes
         * pre-llenada con 0xAB. Hooks contados: fun_5d95e devuelve 0x4321
         * (visible en 0x34..0x40 y en los u16 0x70/0x78/0x7a/0x7c) y el
         * tail LAB_0006d91e es noop contado. */
        if (argc < 16) {
            fprintf(stderr, "resetstat necesita 13 argumentos\n");
            return 2;
        }
        static unsigned char unit[0x1e0];
        static unsigned char party_struct[0x100];
        static unsigned char g_11bc09[8];
        static unsigned char blade_dungeon[sizeof BLADE_DUNGEON_DATA + 64];
        int a6 = atoi(argv[3]);
        int hardcore = atoi(argv[4]);
        int curmap = atoi(argv[5]);
        int nextmap = atoi(argv[6]);
        int b6 = atoi(argv[7]);
        int b9 = atoi(argv[8]);
        int party90 = atoi(argv[9]);
        int party20 = atoi(argv[10]);
        int wave5 = atoi(argv[11]);
        int wave6 = atoi(argv[12]);
        int u2 = atoi(argv[13]);
        int u12 = atoi(argv[14]);
        int u82 = atoi(argv[15]);
        memset(unit, 0xab, sizeof unit);
        memset(party_struct, 0, sizeof party_struct);
        memset(g_11bc09, b9 & 0xff, sizeof g_11bc09);
        memcpy(blade_dungeon, BLADE_DUNGEON_DATA, sizeof BLADE_DUNGEON_DATA);
        memset(blade_dungeon + sizeof BLADE_DUNGEON_DATA, 0, 64);
        *(unsigned short *)(party_struct + 0x90) = (unsigned short)party90;
        *(short *)(party_struct + 0x20) = (short)party20;
        *(short *)(unit + 2) = (short)u2;
        *(short *)(unit + 0xa6) = (short)a6;
        unit[0x12] = (unsigned char)u12;
        unit[0x82] = (unsigned char)u82;
        ResetstatEnv env;
        memset(&env, 0, sizeof env);
        env.fun_5d95e = hook_fun_5d95e;
        env.tail_hook = hook_resetstat_tail;
        env.map_data = MAP_DATA;
        env.current_field_map = (short)curmap;
        env.next_field_map = (short)nextmap;
        env.hardcore_mode = (unsigned char)hardcore;
        env.g_11bbf6 = (unsigned char)b6;
        env.g_11bc09 = g_11bc09;
        env.blade_dungeon = blade_dungeon;
        env.party_struct = party_struct;
        env.wave_level_5 = (unsigned short)wave5;
        env.wave_level_6 = (unsigned short)wave6;
        resetstat_fun_calls = 0;
        resetstat_tail_calls = 0;
        resetstat_reset_my_stat(unit, &env);
        printf("FUN5D95E %d\n", resetstat_fun_calls);
        printf("TAILHOOK %d\n", resetstat_tail_calls);
        printf("U ");
        for (int i = 0; i < 0x1e0; i++)
            printf("%02x", unit[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[2], "unitpool")) {
        /* unitpool <W> <H> <seed> <evTileX> <evTileY> <monsterId> <count>
         *          <maxEnemySpawn> <nPre>
         * spawnMonster @0x4926c end-to-end: pool 0x28 unidades (stride
         * 0x1e0), board con capas flag/ocupante, espiral de dropUnit.
         * Setup determinista con LCG (idéntico en tests/unitpool_test.py). */
        if (argc < 12) {
            fprintf(stderr, "unitpool necesita 9 argumentos\n");
            return 2;
        }
        static unsigned char board[0x6000];
        static unsigned char units_guard[0x80 * 0x1e0];
        static unsigned char units[0x28 * 0x1e0];
        static unsigned char unit_counts[4];
        static unsigned char unit_index[0x1e0];
        static unsigned char max_enemy_spawn;
        static unsigned char *spawn_unit_out;
        static unsigned short spawn_monster_count_out;
        static unsigned char event_unit[0x1e0];
        int W = atoi(argv[3]);
        int H = atoi(argv[4]);
        unsigned lcg = (unsigned)strtoul(argv[5], 0, 0);
        int evx = atoi(argv[6]);
        int evy = atoi(argv[7]);
        int monster_id = (int)strtol(argv[8], 0, 0);
        int count = atoi(argv[9]);
        max_enemy_spawn = (unsigned char)atoi(argv[10]);
        int n_pre = atoi(argv[11]);
        memset(board, 0xff, sizeof board);
        memset(units_guard, 0, sizeof units_guard);
        memset(units, 0, sizeof units);
        memset(unit_counts, 0, sizeof unit_counts);
        memset(unit_index, 0, sizeof unit_index);
        memset(event_unit, 0, sizeof event_unit);
        board[0x5155] = (unsigned char)W;
        board[0x5156] = (unsigned char)H;
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++)
                board[x * 0x33 + y + 0xd] = 0;
        for (int x = 0; x < W; x++) {
            for (int y = 0; y < H; y++) {
                lcg = lcg * 1103515245u + 12345u;
                unsigned r = lcg >> 16;
                int cell = 0x4728 + x * 0x33 + y;
                if (r % 7 == 0) board[cell + 4] = 0x7f;
                else if (r % 7 == 1) board[cell + 4] = 0x80 | ((r >> 8) % 0x1f);
                else if (r % 7 == 2) board[x * 0x33 + y + 0xd] = 1;
            }
        }
        for (int i = 0; i < 0x28; i++)
            units[i * 0x1e0] = (unsigned char)i;
        if (n_pre > 0x28) n_pre = 0x28;
        for (int i = 0; i < n_pre; i++) {
            unsigned char *u = units + i * 0x1e0;
            lcg = lcg * 1103515245u + 12345u;
            u[0xd8] = 1;
            *(short *)(u + 0xa6) = 1;
            u[0x12] = (unsigned char)((lcg >> 16) % 11);
            u[0xd9] = (unsigned char)((i % 3) == 0);
            lcg = lcg * 1103515245u + 12345u;
            int tx = (int)((lcg >> 16) % (unsigned)W);
            lcg = lcg * 1103515245u + 12345u;
            int ty = (int)((lcg >> 16) % (unsigned)H);
            *(short *)(u + 0x92) = (short)(tx * 0x12 + 9);
            *(short *)(u + 0x94) = (short)(ty * 0x12 + 9);
            unit_counts[1]++;
            *(unsigned int *)(unit_index + 0xa0 + i * 4) =
                (unsigned)((u - units) / 0x1e0);
            int cell = 0x4728 + tx * 0x33 + ty;
            if (board[cell + 4] == 0xff) board[cell + 4] = (unsigned char)i;
        }
        *(short *)(event_unit + 0x92) = (short)(evx * 0x12 + 9);
        *(short *)(event_unit + 0x94) = (short)(evy * 0x12 + 9);
        UnitPoolEnv env;
        memset(&env, 0, sizeof env);
        env.unit_counts = unit_counts;
        env.unit_index = unit_index;
        env.units = units;
        env.max_enemy_spawn = &max_enemy_spawn;
        env.field_map = board;
        env.spawn_unit_out = &spawn_unit_out;
        env.spawn_monster_count_out = &spawn_monster_count_out;
        env.status_hooks = &unitstat_hooks;
        env.pause_byte = &unitpool_pause_byte;
        env.set_my_stat = hook_noop_u_i;
        unitpool_spawn_monster(&env, event_unit, monster_id, count);
        printf("SPAWNUNIT %d COUNT %d COUNTS %d %d %d\n",
               spawn_unit_out ? (int)(spawn_unit_out - units) / 0x1e0 : -1,
               spawn_monster_count_out, unit_counts[0], unit_counts[1],
               unit_counts[2]);
        for (int i = 0; i < 0x28; i++) {
            unsigned char *u = units + i * 0x1e0;
            printf("UNIT %d used %d a6 %d k12 %d c9 %d cc %d x92 %d y94 %d "
                   "d9 %d\n", i, u[0xd8], *(short *)(u + 0xa6),
                   (signed char)u[0x12], u[0xc9], *(int *)(u + 0xcc),
                   *(short *)(u + 0x92), *(short *)(u + 0x94), u[0xd9]);
        }
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++)
                printf("OCC %d %d %d\n", x, y,
                       board[x * 0x33 + y + 0x4728 + 4]);
        return 0;
    }
    if (!strcmp(argv[2], "unitpool2")) {
        /* unitpool2 <W> <H> <seed> <nPre> [ops...] - mismo setup que
         * unitpool + ops del golden u65 sobre el pool:
         *   del=<type>:<idx>              deleteUnit @0x5911c
         *   delg=<type>:<monsterId>       deleteGroupUnit @0x59088
         *   sp=<evx>:<evy>:<id>:<count>   spawnMonster @0x4926c
         * Dump identico al modo unitpool. */
        if (argc < 7) {
            fprintf(stderr, "unitpool2 necesita <W> <H> <seed> <nPre> [ops]\n");
            return 2;
        }
        static unsigned char up2_board[0x6000];
        static unsigned char up2_units[0x28 * 0x1e0];
        static unsigned char up2_counts[4];
        static unsigned char up2_index[0x1e0];
        static unsigned char up2_max_spawn;
        static unsigned char *up2_spawn_out;
        static unsigned short up2_spawn_count;
        static unsigned char up2_event[0x1e0];
        int W = atoi(argv[3]);
        int H = atoi(argv[4]);
        unsigned lcg = (unsigned)strtoul(argv[5], 0, 0);
        int n_pre = atoi(argv[6]);
        memset(up2_board, 0xff, sizeof up2_board);
        memset(up2_units, 0, sizeof up2_units);
        memset(up2_counts, 0, sizeof up2_counts);
        memset(up2_index, 0, sizeof up2_index);
        memset(up2_event, 0, sizeof up2_event);
        up2_board[0x5155] = (unsigned char)W;
        up2_board[0x5156] = (unsigned char)H;
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++)
                up2_board[x * 0x33 + y + 0xd] = 0;
        for (int x = 0; x < W; x++) {
            for (int y = 0; y < H; y++) {
                lcg = lcg * 1103515245u + 12345u;
                unsigned r = lcg >> 16;
                int cell = 0x4728 + x * 0x33 + y;
                if (r % 7 == 0) up2_board[cell + 4] = 0x7f;
                else if (r % 7 == 1)
                    up2_board[cell + 4] = 0x80 | ((r >> 8) % 0x1f);
                else if (r % 7 == 2) up2_board[x * 0x33 + y + 0xd] = 1;
            }
        }
        for (int i = 0; i < 0x28; i++)
            up2_units[i * 0x1e0] = (unsigned char)i;
        if (n_pre > 0x28) n_pre = 0x28;
        for (int i = 0; i < n_pre; i++) {
            unsigned char *u = up2_units + i * 0x1e0;
            lcg = lcg * 1103515245u + 12345u;
            u[0xd8] = 1;
            *(short *)(u + 0xa6) = 1;
            u[0x12] = (unsigned char)((lcg >> 16) % 11);
            u[0xd9] = (unsigned char)((i % 3) == 0);
            lcg = lcg * 1103515245u + 12345u;
            int tx = (int)((lcg >> 16) % (unsigned)W);
            lcg = lcg * 1103515245u + 12345u;
            int ty = (int)((lcg >> 16) % (unsigned)H);
            *(short *)(u + 0x92) = (short)(tx * 0x12 + 9);
            *(short *)(u + 0x94) = (short)(ty * 0x12 + 9);
            up2_counts[1]++;
            *(unsigned int *)(up2_index + 0xa0 + i * 4) =
                (unsigned)((u - up2_units) / 0x1e0);
            int cell = 0x4728 + tx * 0x33 + ty;
            if (up2_board[cell + 4] == 0xff) up2_board[cell + 4] = (unsigned char)i;
        }
        UnitPoolEnv env;
        memset(&env, 0, sizeof env);
        env.unit_counts = up2_counts;
        env.unit_index = up2_index;
        env.units = up2_units;
        env.max_enemy_spawn = &up2_max_spawn;
        env.field_map = up2_board;
        env.spawn_unit_out = &up2_spawn_out;
        env.spawn_monster_count_out = &up2_spawn_count;
        env.status_hooks = &unitstat_hooks;
        env.pause_byte = &unitpool_pause_byte;
        env.set_my_stat = hook_noop_u_i;
        up2_max_spawn = 0xff;
        for (int ai = 7; ai < argc; ai++) {
            const char *a = argv[ai];
            if (!strncmp(a, "del=", 4)) {
                int type = (int)strtol(a + 4, (char **)&a, 0);
                int idx = 0;
                if (*a == ':') idx = (int)strtol(a + 1, 0, 0);
                unitpool_delete_unit(&env, type, idx);
            } else if (!strncmp(a, "delg=", 5)) {
                int type = (int)strtol(a + 5, (char **)&a, 0);
                int mid = 0;
                if (*a == ':') mid = (int)strtol(a + 1, 0, 0);
                unitpool_delete_group_unit(&env, type, mid);
            } else if (!strncmp(a, "sp=", 3)) {
                int evx = (int)strtol(a + 3, (char **)&a, 0);
                int evy = 0, mid = 0, count = 0;
                if (*a == ':') evy = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':') mid = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':') count = (int)strtol(a + 1, 0, 0);
                *(short *)(up2_event + 0x92) = (short)(evx * 0x12 + 9);
                *(short *)(up2_event + 0x94) = (short)(evy * 0x12 + 9);
                unitpool_spawn_monster(&env, up2_event, mid, count);
            } else if (!strncmp(a, "setet=", 6)) {
                /* setEnemyUnitType @0x596f4. */
                int ui = (int)strtol(a + 6, (char **)&a, 0);
                int mid = 0;
                if (*a == ':') mid = (int)strtol(a + 1, 0, 0);
                if (ui >= 0 && ui < 0x28)
                    unitpool_set_enemy_unit_type(&env, up2_units +
                                                 (size_t)ui * 0x1e0, mid);
            } else if (!strncmp(a, "setnt=", 6)) {
                /* setNpcUnitType @0x69724. */
                int ui = (int)strtol(a + 6, (char **)&a, 0);
                int mid = 0;
                if (*a == ':') mid = (int)strtol(a + 1, 0, 0);
                if (ui >= 0 && ui < 0x28)
                    unitpool_set_npc_unit_type(&env, up2_units +
                                               (size_t)ui * 0x1e0, mid);
            } else if (!strncmp(a, "setot=", 6)) {
                /* setOurUnitType @0x6975c. */
                int ui = (int)strtol(a + 6, (char **)&a, 0);
                int mid = 0;
                if (*a == ':') mid = (int)strtol(a + 1, 0, 0);
                if (ui >= 0 && ui < 0x28)
                    unitpool_set_our_unit_type(&env, up2_units +
                                               (size_t)ui * 0x1e0, mid);
            }
        }
        printf("SPAWNUNIT %d COUNT %d COUNTS %d %d %d\n",
               up2_spawn_out ? (int)(up2_spawn_out - up2_units) / 0x1e0 : -1,
               up2_spawn_count, up2_counts[0], up2_counts[1],
               up2_counts[2]);
        for (int i = 0; i < 0x28; i++) {
            unsigned char *u = up2_units + i * 0x1e0;
            printf("UNIT %d used %d a6 %d k12 %d c9 %d cc %d x92 %d y94 %d "
                   "d9 %d\n", i, u[0xd8], *(short *)(u + 0xa6),
                   (signed char)u[0x12], u[0xc9], *(int *)(u + 0xcc),
                   *(short *)(u + 0x92), *(short *)(u + 0x94), u[0xd9]);
        }
        for (int i = 0; i < 0x28; i++) {
            /* setUnitImageNumber @0x69290: id/arch + 10 trajes. */
            unsigned char *u = up2_units + i * 0x1e0;
            printf("IMG %d id %d arch %d p %d %d %d %d %d %d %d %d %d %d\n",
                   i, *(const short *)(u + 2), *(const short *)(u + 4),
                   u[6], u[7], *(const short *)(u + 8), u[0xa], u[0xb],
                   u[0xc], u[0xd], u[0xe], u[0xf], u[0x10]);
        }
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++)
                printf("OCC %d %d %d\n", x, y,
                       up2_board[x * 0x33 + y + 0x4728 + 4]);
        return 0;
    }
    if (!strcmp(argv[2], "rourstat")) {
        /* rourstat <arg1> <u82> <a6> <seed> - resetOurUnitStat @0x5ad1a
         * sobre una unidad de 0x1e0 bytes pre-llenada con LCG (mismo
         * generador que unitpool). a6 controla el gate (s16)u[0xa6]==0;
         * los clamps 0x5ae94-0x5aea6 corren en ambos paths. */
        if (argc < 7) {
            fprintf(stderr, "rourstat necesita <arg1> <u82> <a6> <seed>\n");
            return 2;
        }
        static unsigned char rou_unit[0x1e0];
        int arg1 = (int)strtol(argv[3], 0, 0);
        int u82 = (int)strtol(argv[4], 0, 0);
        int a6 = (int)strtol(argv[5], 0, 0);
        unsigned lcg = (unsigned)strtoul(argv[6], 0, 0);
        for (int i = 0; i < 0x1e0; i++) {
            lcg = lcg * 1103515245u + 12345u;
            rou_unit[i] = (unsigned char)(lcg >> 16);
        }
        *(short *)(rou_unit + 0xa6) = (short)a6;
        rou_unit[0x82] = (unsigned char)u82;
        unitpool_reset_our_unit_stat(rou_unit, arg1);
        printf("U ");
        for (int i = 0; i < 0x1e0; i++)
            printf("%02x", rou_unit[i]);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[2], "spawnmyunit")) {
        /* spawnmyunit <seed> <sb> <cool> <n_pre> [lv= sl= bn= rt= c4=
         * c6= bt=] - spawnMyUnit @0x5b898 sobre un pool 10x10 con
         * lider = units[0] (ptrs[0]) y n_pre unidades del grupo 0
         * pre-existentes. BladeEnv montado con tablas hex (como el CLI
         * blade); bt= por defecto = BLADE_SUMMON_DATA real del ELF.
         * Hooks: setDamagePrint/setUnitStatus(@0x58df0 real via
         * unit_set_status, status 0)/createParticleObject logueados.
         * Dump: COOL/BUDGET/COUNTS/INDEX/UNITS(hex completo)/OCC. */
        if (argc < 7) {
            fprintf(stderr, "spawnmyunit necesita <seed> <sb> <cool>"
                            " <n_pre> [tablas]\n");
            return 2;
        }
        static unsigned char smu_board[0x6000];
        static unsigned char smu_units[0x28 * 0x1e0];
        static unsigned char smu_counts[4];
        static unsigned int smu_index[0x50];
        static unsigned short smu_cool, smu_cool_total;
        static unsigned char smu_sb;
        static unsigned char smu_lvl[16], smu_slot[48], smu_bonus[48];
        static unsigned char smu_rec[0x14 * 16 * 0x10];
        static unsigned char smu_c4[16], smu_c6[16 * 0x1a];
        static unsigned char smu_btbl[60];
        unsigned lcg = (unsigned)strtoul(argv[3], 0, 0);
        int sb = atoi(argv[4]);
        int cool = atoi(argv[5]);
        int n_pre = atoi(argv[6]);
        memcpy(smu_btbl, BLADE_SUMMON_DATA, sizeof smu_btbl);
        memset(smu_board, 0xff, sizeof smu_board);
        memset(smu_units, 0, sizeof smu_units);
        memset(smu_counts, 0, sizeof smu_counts);
        memset(smu_index, 0, sizeof smu_index);
        memset(smu_lvl, 0, sizeof smu_lvl);
        memset(smu_slot, 0, sizeof smu_slot);
        memset(smu_bonus, 0, sizeof smu_bonus);
        memset(smu_rec, 0, sizeof smu_rec);
        memset(smu_c4, 0, sizeof smu_c4);
        memset(smu_c6, 0, sizeof smu_c6);
        int W = 10, H = 10;
        smu_board[0x5155] = (unsigned char)W;
        smu_board[0x5156] = (unsigned char)H;
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++)
                smu_board[x * 0x33 + y + 0xd] = 0;
        for (int i = 0; i < 0x28; i++)
            smu_units[i * 0x1e0] = (unsigned char)i;
        for (int k = 0; k <= n_pre && k < 0x28; k++) {
            unsigned char *u = smu_units + k * 0x1e0;
            u[0xd8] = 1;
            *(short *)(u + 0xa6) = 0;
            lcg = lcg * 1103515245u + 12345u;
            int tx = (int)((lcg >> 16) % (unsigned)W);
            lcg = lcg * 1103515245u + 12345u;
            int ty = (int)((lcg >> 16) % (unsigned)H);
            *(short *)(u + 0x92) = (short)(tx * 0x12 + 9);
            *(short *)(u + 0x94) = (short)(ty * 0x12 + 9);
            lcg = lcg * 1103515245u + 12345u;
            *(int *)(u + 0x24) = (int)(100u + (lcg >> 16) % 2000u);
            smu_counts[0] = (unsigned char)(k + 1);
            smu_index[k] = (unsigned int)k;
        }
        smu_sb = (unsigned char)sb;
        smu_cool = (unsigned short)cool;
        smu_cool_total = 0;
        for (int ai = 7; ai < argc; ai++) {
            const char *a = argv[ai];
            if (!strncmp(a, "lv=", 3))
                combo_parse_hex(a + 3, smu_lvl, (int)sizeof smu_lvl);
            else if (!strncmp(a, "sl=", 3))
                combo_parse_hex(a + 3, smu_slot, (int)sizeof smu_slot);
            else if (!strncmp(a, "bn=", 3))
                combo_parse_hex(a + 3, smu_bonus, (int)sizeof smu_bonus);
            else if (!strncmp(a, "rt=", 3))
                combo_parse_hex(a + 3, smu_rec, (int)sizeof smu_rec);
            else if (!strncmp(a, "c4=", 3))
                combo_parse_hex(a + 3, smu_c4, (int)sizeof smu_c4);
            else if (!strncmp(a, "c6=", 3))
                combo_parse_hex(a + 3, smu_c6, (int)sizeof smu_c6);
            else if (!strncmp(a, "bt=", 3))
                combo_parse_hex(a + 3, smu_btbl, (int)sizeof smu_btbl);
        }
        BladeEnv benv;
        memset(&benv, 0, sizeof benv);
        benv.blade_tbl = smu_btbl;
        benv.lvl_tbl = smu_lvl;
        benv.slot_tbl = smu_slot;
        benv.bonus_tbl = smu_bonus;
        benv.rec_tbl = smu_rec;
        benv.c4_tbl = smu_c4;
        benv.c6_tbl = smu_c6;
        UnitPoolEnv penv;
        memset(&penv, 0, sizeof penv);
        penv.unit_counts = smu_counts;
        penv.unit_index = (unsigned char *)smu_index;
        penv.units = smu_units;
        penv.field_map = smu_board;
        penv.set_my_stat = hook_noop_u_i;
        static UnitStatHooks smu_hooks;
        memset(&smu_hooks, 0, sizeof smu_hooks);
        SpawnMyUnitEnv senv;
        memset(&senv, 0, sizeof senv);
        senv.pool = &penv;
        senv.select_blade = &smu_sb;
        senv.cool_time = &smu_cool;
        senv.cool_time_total = &smu_cool_total;
        senv.summon_tbl = smu_btbl;
        senv.blade_data_value = blade_get_blade_data_value;
        senv.blade = &benv;
        senv.set_damage_print = smu_dp_log;
        senv.dp_ud = NULL;
        senv.set_unit_status = smu_st_log;
        senv.particle_create = smu_pt_log;
        unitpool_spawn_my_unit(&senv);
        printf("COOL %d %d\n", smu_cool_total, smu_cool);
        printf("BUDGET %d\n", *(int *)(smu_units + 0x24));
        printf("COUNTS %d %d %d\n", smu_counts[0], smu_counts[1],
               smu_counts[2]);
        printf("INDEX");
        for (int i = 0; i < 0x50; i++)
            printf(" %u", smu_index[i]);
        printf("\nUNITS ");
        for (int i = 0; i < 0x28 * 0x1e0; i++)
            printf("%02x", smu_units[i]);
        printf("\n");
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++)
                printf("OCC %d %d %d\n", x, y,
                       smu_board[x * 0x33 + y + 0x4728 + 4]);
        return 0;
    }
    if (!strcmp(argv[2], "objanchor")) {
        /* objanchor <oid> <img_h> - loadImageGameObject @0x55d4c
         * (map_obj_anchor): offset px del objeto id en tileInfo
         * (golden u67). oid valido: 0..144 (tabla de 725 B). */
        if (argc < 5) {
            fprintf(stderr, "objanchor necesita <oid> <img_h>\n");
            return 2;
        }
        int oid = atoi(argv[3]);
        int img_h = atoi(argv[4]);
        int ox = 0, oy = 0;
        int ok = map_obj_anchor(oid, img_h, &ox, &oy);
        printf("ANCH %d %d %d %d\n", ok, oid, ox, oy);
        return 0;
    }
    if (!strcmp(argv[2], "loadstatus")) {
        /* loadstatus <w> <h> <paso> <total> <out.ppm> - drawLoadStatus
         * @0x32a00: pantalla de carga (engranaje base_24 escalado 2x en
         * (-0x3c, h-0x3c) align 3, marco 0xb4x8, barra modo 1 y tip).
         * Golden u68. */
        if (argc < 8) {
            fprintf(stderr, "loadstatus necesita <w> <h> <paso> <total> <out.ppm>\n");
            return 2;
        }
        int lw = atoi(argv[3]);
        int lh = atoi(argv[4]);
        int paso = atoi(argv[5]);
        int total = atoi(argv[6]);
        Canvas *vp = canvas_new(lw, lh);
        UiTextList text;
        uitext_clear(&text);
        if (boot_golden_load_status(root, vp, paso, total, &text) != 0) {
            fprintf(stderr, "loadstatus: base_24 no encontrada en %s\n", root);
            canvas_free(vp);
            return 1;
        }
        for (int i = 0; i < text.n; i++)
            printf("TEXT %d %d %d %u %s\n", text.req[i].x, text.req[i].y,
                   text.req[i].align, text.req[i].color, text.req[i].text);
        write_ppm(argv[7], vp, 0, 0, 0);
        printf("OK loadstatus %dx%d paso %d total %d -> %s\n", lw, lh, paso,
               total, argv[7]);
        canvas_free(vp);
        return 0;
    }
    if (!strcmp(argv[2], "bootrun")) {
        /* bootrun <loadType> <frames> [confirm_at] - secuencia de carga del boot:
         * setLoadType @0x32884 + updateLoad @0x32b90 (tail paso++
         * @0x22cc8) con el reloj virtual 20fps; STATE por frame
         * (golden u69). confirm_at >= 0 (u94): boot_confirm automatico en
         * ese frame (gameTitleKey @0x2a4ac / gameTitleTouch @0x2a4d0). */
        if (argc < 5) {
            fprintf(stderr, "bootrun necesita <loadType> <frames>\n");
            return 2;
        }
        boot_golden_run_load(root, atoi(argv[3]), atoi(argv[4]),
                             (argc > 5) ? atoi(argv[5]) : -1);
        return 0;
    }
    if (!strcmp(argv[2], "bootlogo")) {
        /* bootlogo <loadType> <frames> - golden del logo (u95): handleLogo
         * @0x38db4 via drawViolence @0x3a7f0 (hold 3000) / drawOddyArtsLogo
         * @0x38e3c (hold 2000 + setLoadType(0) al completar); LOGO por
         * frame con los internos logoStatus/logoAlpha. */
        if (argc < 5) {
            fprintf(stderr, "bootlogo necesita <loadType> <frames>\n");
            return 2;
        }
        boot_golden_run_logo(root, atoi(argv[3]), atoi(argv[4]));
        return 0;
    }
    if (!strcmp(argv[2], "bootinit0")) {
        /* bootinit0 - golden de _INIT_0 @0x22fd4 (u-D2, DELTA): index =
         * getRandom(0x42) -> *(u8*)0x1066e8. */
        boot_init_tip_index();
        printf("INIT0 %d\n", boot_get_tip_index());
        return 0;
    }
    if (!strcmp(argv[2], "bootpub")) {
        /* bootpub <frames> - golden de drawPublishLogo @0x2a4e8 (u-D1,
         * DELTA): estado 3 forzado, PUB por frame con checksum del canvas
         * 480x320. */
        if (argc < 4) {
            fprintf(stderr, "bootpub necesita <frames>\n");
            return 2;
        }
        boot_golden_run_publish(root, atoi(argv[3]));
        return 0;
    }
    if (!strcmp(argv[2], "ptouch")) {
        /* ptouch <ready> <tx> <ty> <zx> <zy> <zw> <zh> [flag] [arg]
         * - totalPopupTouch @0x27a78 (u97): readyTouchPress @0x22d60
         *   (record 0x1066d0 byte[0x10]), hit @0x22fac (rect area[0x18/
         *   0x1c/0x30/0x34] inclusivo) y pressTouchKeyEvent @0x22f88
         *   (flag 0x1066b4 / arg 0x10edf1, key -5). */
        if (argc < 9) {
            fprintf(stderr, "ptouch necesita <ready> <tx> <ty> <zx> <zy> <zw> <zh>\n");
            return 2;
        }
        {
            static unsigned char rec[0x11];
            static unsigned char area[0x38];
            static unsigned char flag;
            static int arg;
            PopupDrawEnv env;
            int ready = atoi(argv[3]);
            memset(&env, 0, sizeof env);
            memset(rec, 0, sizeof rec);
            memset(area, 0, sizeof area);
            rec[0x10] = (unsigned char)ready;
            *(int *)(rec) = atoi(argv[4]);
            *((int *)(rec) + 1) = atoi(argv[5]);
            *(int *)(area + 0x18) = atoi(argv[6]);
            *(int *)(area + 0x1c) = atoi(argv[7]);
            *(int *)(area + 0x30) = atoi(argv[8]);
            *(int *)(area + 0x34) = atoi(argv[9]);
            flag = (argc > 10) ? (unsigned char)atoi(argv[10]) : 0;
            arg = (argc > 11) ? atoi(argv[11]) : 0;
            env.area = area;
            env.touch_record = rec;
            env.touch_key_flag = &flag;
            env.touch_key_arg = &arg;
            popupdraw_total_touch(&env);
            printf("PTOUCH flag=%d arg=%d\n", flag, arg);
        }
        return 0;
    }
    if (!strcmp(argv[2], "bootinit")) {
        /* bootinit <lang|-> - golden de startGameInit @0x32934 /
         * setLocaleType @0x1cdb8 (u96): LANG = <lang> (o unset con -),
         * boot_init; linea INIT locale/menu/play/paso/total/tmp con el
         * PNG del estado (open_3.png en estado 1, logo2.png en estado 4). */
        if (argc < 4) {
            fprintf(stderr, "bootinit necesita <lang|->\n");
            return 2;
        }
        boot_golden_run_init(root, strcmp(argv[3], "-") ? argv[3] : NULL);
        return 0;
    }
    if (!strcmp(argv[2], "objanim")) {
        /* objanim <id> <n_ticks> [ca] [cb] [auxA] [auxB] [shadowType] [gate] [imgw] [imgh]
         * - drawMapObject @0x46094: traza de ops GRP por tick (SOMBRAS/ALPHA/
         *   IMG/IMGEX/SUBIMGEX/SUBIMG9/TICK). Handles de overlay inyectables
         *   con valores fijos 1..6 (identificacion de PNG pendiente). */
        if (argc < 5) {
            fprintf(stderr, "objanim necesita <id> <n_ticks> [ca] [cb] [auxA] [auxB] [shadowType] [gate]\n");
            return 2;
        }
        static ObjEnv oe;
        memset(&oe, 0, sizeof oe);
        int id = (int)strtol(argv[3], 0, 0);
        int n_ticks = atoi(argv[4]);
        oe.counter_a = (argc > 5) ? atoi(argv[5]) : 0;
        oe.counter_b = (argc > 6) ? atoi(argv[6]) : 0;
        oe.aux_a = (argc > 7) ? atoi(argv[7]) : 0;
        oe.aux_b = (argc > 8) ? atoi(argv[8]) : 0;
        oe.shadow_type = (argc > 9) ? atoi(argv[9]) : 1;
        oe.gate_30 = (argc > 10) ? atoi(argv[10]) : 1;
        oe.img_d4 = 1; oe.img_d8 = 2; oe.img_dc = 3;
        oe.img_e0 = 4; oe.img_ec = 5; oe.img_a18 = 6; oe.img_smoke = 7;
        oe.img_w = (argc > 11) ? atoi(argv[11]) : 36;
        oe.img_h = (argc > 12) ? atoi(argv[12]) : 36;
        static const int tab85[6] = {0, 1, 2, 1, 0, -1};
        for (int i = 0; i < 6; i++) oe.anim_tab_85[i] = tab85[i];
        for (int t = 0; t < n_ticks; t++) {
            obj_draw_object(&oe, id, 9, 4, -10, 100, 100, objdraw_emit_stdout);
        }
        return 0;
    }
    if (!strcmp(argv[2], "scaled")) {
        /* scaled <state> <out.ppm> [n_frames] [dir] [charIdx] [modo] [escala]
         * — drawScalingUnit @0x554b8. Por defecto modo 9 escala 5
         * (addNewUnit @0x56df8: enemigos tipo 1/4, factor 1.5x). */
        if (argc < 5) { fprintf(stderr, "scaled necesita <estado> <out.ppm>\n"); return 2; }
        int st = state_of(argv[3]);
        if (st < 0) { fprintf(stderr, "estado invalido: %s\n", argv[3]); return 2; }
        const char *outp = argv[4];
        int n_frames = (st == STATE_DEATH) ? 4 : 8;
        if (argc > 5) n_frames = atoi(argv[5]);
        int dir = (argc > 6) ? atoi(argv[6]) : 0;
        int char_idx = (argc > 7) ? atoi(argv[7]) : 0;
        int mode = (argc > 8) ? atoi(argv[8]) : 9;
        int scale = (argc > 9) ? atoi(argv[9]) : 5;
        int parts[NUM_SLOTS];
        paperdoll_resolve_parts(char_idx, parts);
        Paperdoll *pd = paperdoll_load(root, parts, 0);
        if (!pd) { fprintf(stderr, "carga del paperdoll falla\n"); return 1; }
        if (mode != 1 && mode != 2 && mode != 9) {
            fprintf(stderr, "modo invalido %d (drawUnit solo llama con 1/2/9, mascara 0x206)\n", mode);
            paperdoll_free(pd);
            return 2;
        }
        int rc = render_sheet(pd, st, dir, n_frames, outp, 1, mode, scale);
        if (rc == 0)
            printf("OK %d frames (%s dir %d, escalado: modo %d escala %d, factor 1+%d/10) -> %s\n",
                   n_frames, argv_state_name(st), dir, mode, scale, scale, outp);
        paperdoll_free(pd);
        return rc;
    }
    if (!strcmp(argv[2], "blittint")) {
        /* blittint <out.ppm> <cw> <ch> <tr> <tg> <tb> <ta> [dx dy] [sw sh]
         * — golden de canvas_blit_tinted (drawUnitImg @0x60730 modos 4/5/6:
         * GRP_SetColor + draw EX 0x69668 -> 0x6dd00 -> quad 0x6d288 style
         * 1/4/5 @0x6d69e: MODULATE + glBlendFunc(GL_SRC_ALPHA, GL_ONE)).
         * Sprite sintetico determinista de 32x32 centrado en el canvas. */
        if (argc < 9) { fprintf(stderr, "blittint necesita <out.ppm> <cw> <ch> <tr> <tg> <tb> <ta>\n"); return 2; }
        const char *outp = argv[3];
        int cw = atoi(argv[4]), ch = atoi(argv[5]);
        int tr = atoi(argv[6]), tg = atoi(argv[7]), tb = atoi(argv[8]), ta = (argc > 9) ? atoi(argv[9]) : 255;
        int dx = (argc > 10) ? atoi(argv[10]) : 24;
        int dy = (argc > 11) ? atoi(argv[11]) : 18;
        int sw = (argc > 12) ? atoi(argv[12]) : 32;
        int sh = (argc > 13) ? atoi(argv[13]) : 32;
        if (cw <= 0 || ch <= 0 || sw <= 0 || sh <= 0) { fprintf(stderr, "dimensiones invalidas\n"); return 2; }
        uint8_t *sprite = malloc((size_t)sw * sh * 4);
        if (!sprite) return 1;
        for (int y = 0; y < sh; y++) {
            for (int x = 0; x < sw; x++) {
                uint8_t *p = sprite + ((size_t)y * sw + x) * 4;
                p[0] = (uint8_t)((x * 13 + y * 7 + 3) & 0xff);
                p[1] = (uint8_t)((x * 29 + y * 5 + 11) & 0xff);
                p[2] = (uint8_t)((x * 7 + y * 31 + 19) & 0xff);
                p[3] = (x < 4 && y < 4) ? 0 : (uint8_t)((x * 11 + y * 17 + 40) & 0xff);
            }
        }
        Canvas *cv = canvas_new(cw, ch);
        for (int i = 0; i < cw * ch; i++) {
            cv->px[i * 4 + 0] = 46; cv->px[i * 4 + 1] = 46;
            cv->px[i * 4 + 2] = 54; cv->px[i * 4 + 3] = 255;
        }
        canvas_blit_tinted(cv, sprite, sw, sh, dx, dy, tr, tg, tb, ta);
        int rc = write_ppm(outp, cv, 46, 46, 54);
        free(sprite);
        canvas_free(cv);
        if (rc != 0) { fprintf(stderr, "fallo al escribir %s\n", outp); return 1; }
        printf("OK blittint tinte=(%d,%d,%d,%d) blit=(%d,%d) sprite=%dx%d -> %s\n",
               tr, tg, tb, ta, dx, dy, sw, sh, outp);
        return 0;
    }
    if (!strcmp(argv[2], "frametint")) {
        /* frametint <estado> <out.ppm> <mode 4|5|6> <tr> <tg> <tb> <ta>
         * [dir] [charIdx] — drawNormalSizeUnit @0x44d50 con tinte:
         * mode = (s8)u[0xc9], color = u[0xcc] (u-BM5.49) -> los 14 slots
         * se dibujan con canvas_blit_tinted (u-BM5.48). */
        if (argc < 10) { fprintf(stderr, "frametint necesita <estado> <out.ppm> <mode> <tr> <tg> <tb> <ta>\n"); return 2; }
        int st = state_of(argv[3]);
        if (st < 0) { fprintf(stderr, "estado invalido: %s\n", argv[3]); return 2; }
        const char *outp = argv[4];
        int mode = atoi(argv[5]);
        int tint[4] = { atoi(argv[6]), atoi(argv[7]), atoi(argv[8]), atoi(argv[9]) };
        int dir = (argc > 10) ? atoi(argv[10]) : 0;
        int char_idx = (argc > 11) ? atoi(argv[11]) : 0;
        int parts[NUM_SLOTS];
        paperdoll_resolve_parts(char_idx, parts);
        Paperdoll *pd = paperdoll_load(root, parts, 0);
        if (!pd) { fprintf(stderr, "carga del paperdoll falla\n"); return 1; }
        Canvas *cv = canvas_new(240, 200);
        for (int i = 0; i < 240 * 200; i++) {
            cv->px[i * 4 + 0] = 46; cv->px[i * 4 + 1] = 46;
            cv->px[i * 4 + 2] = 54; cv->px[i * 4 + 3] = 255;
        }
        int drawn = paperdoll_draw_frame_tinted(pd, st, dir, 0, cv, 90, 70, mode, tint);
        int rc = (drawn < 0) ? -1 : write_ppm(outp, cv, 46, 46, 54);
        canvas_free(cv);
        paperdoll_free(pd);
        if (rc != 0) { fprintf(stderr, "frametint: drawn=%d\n", drawn); return 1; }
        printf("OK frametint mode=%d tinte=(%d,%d,%d,%d) drawn=%d -> %s\n",
               mode, tint[0], tint[1], tint[2], tint[3], drawn, outp);
        return 0;
    }
    if (!strcmp(argv[2], "camera")) {
        /* camera <mapW> <mapH> <frames> <tx> <ty> [shake 0|1] [shakedir -1|1]
         * — setCamera @0x33fe4 + updateCamera @0x34098 + setDrawLimit @0x33e78.
         * Render 480x320 (initScreenSize @0x2b1f4), paneo modo 1 hacia el tile
         * (tx,ty) (cOtP @0x70d04); la unidad objetivo esta quieta en ese tile. */
        if (argc < 8) { fprintf(stderr, "camera necesita <mapW> <mapH> <frames> <tx> <ty> [shake] [shakedir]\n"); return 2; }
        int map_w = atoi(argv[3]);
        int map_h = atoi(argv[4]);
        int frames = atoi(argv[5]);
        int tx = atoi(argv[6]);
        int ty = atoi(argv[7]);
        int shake = (argc > 8) ? atoi(argv[8]) : 0;
        int shake_dir = (argc > 9) ? atoi(argv[9]) : 1;
        ScreenSize ss;
        screen_size_init(&ss, 480, 320, 0);
        Camera cam;
        camera_init(&cam, map_w, map_h, map_w / 18, map_h / 18);
        uint16_t upx[1], upy[1];
        upx[0] = (uint16_t)camera_ctop(tx);
        upy[0] = (uint16_t)camera_ctop(ty);
        uint8_t shake_byte = 8;
        CameraEnv env = { ss.off_x, ss.off_y, ss.render_w, ss.render_h,
                          shake, shake_dir, &shake_byte };
        camera_set(&cam, 1, tx, ty, upx, upy, 1);
        printf("SS %d %d %d %d %d %d\n", ss.render_w, ss.render_h, ss.view_w, ss.view_h, ss.off_x, ss.off_y);
        for (int f = 0; f < frames; f++) {
            int ret = camera_update(&cam, &env, upx, upy, 1);
            printf("F %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
                   cam.mode, cam.cur_x, cam.cur_y, cam.draw_x, cam.draw_y,
                   cam.right, cam.bottom, cam.flag,
                   cam.tile_col0, cam.tile_col1, cam.tile_row0, cam.tile_row1,
                   cam.draw_col0, cam.draw_col1, cam.draw_row0, cam.draw_row1,
                   cam.px_off_x, cam.px_off_y, cam.px_origin_x, cam.px_origin_y, ret);
        }
        return 0;
    }
    if (!strcmp(argv[2], "frame")) {
        /* frame <mapId> <out.ppm> <camTileX> <camTileY> [units "char@tx:ty,..."]
         * — drawMap @0x33b3c end-to-end: mapa precompuesto (createFullMap),
         * camara (setCamera modo 0 + updateCamera + setDrawLimit implicito),
         * recorte del viewport y unidades paperdoll en
         * (unit[0x92]-camX_draw, unit[0x94]-camY_draw). */
        if (argc < 7) { fprintf(stderr, "frame necesita <mapId> <out.ppm> <camTileX> <camTileY> [units]\n"); return 2; }
        int map_id = atoi(argv[3]);
        const char *outp = argv[4];
        int cam_tx = atoi(argv[5]);
        int cam_ty = atoi(argv[6]);
        const char *unitspec = (argc > 7) ? argv[7] : "";
        char path[256];
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }
        Canvas *floor = map_compose_floor(m, root);
        if (!floor) { fprintf(stderr, "falta atlas resultimage_%d/%d\n", m->vv, m->id2); map_free(m); return 1; }
        map_compose_objects(floor, m, root);

        ScreenSize ss;
        screen_size_init(&ss, 480, 320, 0);
        Camera cam;
        camera_init(&cam, floor->w, floor->h, floor->w / 18, floor->h / 18);
        camera_set(&cam, 0, cam_tx, cam_ty, NULL, NULL, 0);
        CameraEnv env = { ss.off_x, ss.off_y, ss.render_w, ss.render_h, 0, 1, NULL };
        camera_update(&cam, &env, NULL, NULL, 0);

        Canvas *vp = canvas_new(ss.render_w, ss.render_h);
        /* GL_DrawSubImage con recorte manual (drawMap @0x33b3c) */
        int dx = cam.draw_x, dy = cam.draw_y;
        int sx, sy, w, h, ddx, ddy;
        if (dx < 0) { ddx = -dx; sx = 0; w = ss.render_w + dx; }
        else { ddx = 0; sx = dx; w = ss.render_w; if (floor->w < dx + w) w += floor->w - (dx + w); }
        if (dy < 0) { ddy = -dy; sy = 0; h = ss.render_h + dy; }
        else { ddy = 0; sy = dy; h = ss.render_h; if (floor->h < dy + h) h += floor->h - (dy + h); }
        canvas_copy_rect(vp, floor, sx, sy, w, h, ddx, ddy);

        /* Registro en el grid del board (setAllUnitPosition @0x574a0 usa
         * setUnitMapObjPosition con force=1) y bucle de dibujo de drawMap:
         * filas draw_row0..draw_row1 x cols draw_col0..draw_col1,
         * celda = grid[col*0x33 + row], 0x7f/0xff = vacia. */
        char buf[256];
        snprintf(buf, sizeof buf, "%s", unitspec);
        int n_units = 0;
        static uint16_t upx_arr[64], upy_arr[64];
        Paperdoll *pds[64] = {0};
        int n_tiles = cam.map_w_tiles > 0 ? cam.map_w_tiles : 0;
        uint8_t *grid = calloc((size_t)n_tiles * 0x33 + 0x33, 1);
        memset(grid, 0xff, (size_t)n_tiles * 0x33 + 0x33);
        for (char *tok = strtok(buf, ","); tok && n_units < 64; tok = strtok(NULL, ",")) {
            int ch = 0, tx = 0, ty = 0;
            if (sscanf(tok, "%d@%d:%d", &ch, &tx, &ty) != 3) continue;
            int col = board_cpto(camera_ctop(tx));
            int row = board_cpto(camera_ctop(ty));
            board_set_unit_cell(grid, cam.map_w_tiles, cam.map_h_tiles, col, row, n_units, 1);
            upx_arr[n_units] = (uint16_t)camera_ctop(tx);
            upy_arr[n_units] = (uint16_t)camera_ctop(ty);
            int parts[NUM_SLOTS];
            paperdoll_resolve_parts(ch, parts);
            pds[n_units] = paperdoll_load(root, parts, 0);
            n_units++;
        }
        for (int row = cam.draw_row0; row <= cam.draw_row1; row++) {
            if (row < 0 || row >= 0x33) continue;
            for (int col = cam.draw_col0; col <= cam.draw_col1; col++) {
                if (col < 0 || col >= n_tiles) continue;
                int id = grid[col * 0x33 + row];
                if (id == 0x7f || id == 0xff) continue;
                if (id >= n_units || !pds[id]) continue;
                int spx, spy;
                paperdoll_screen_pos(&cam, upx_arr[id], upy_arr[id], &spx, &spy);
                paperdoll_draw_frame(pds[id], STATE_IDLE, 0, 0, vp, spx, spy);
            }
        }
        for (int i = 0; i < n_units; i++)
            if (pds[i]) paperdoll_free(pds[i]);
        free(grid);

        int rc = write_ppm(outp, vp, 0, 0, 0);
        if (rc == 0)
            printf("OK frame mapa %d: cam draw=(%d,%d), viewport %dx%d -> %s\n",
                   map_id, cam.draw_x, cam.draw_y, vp->w, vp->h, outp);
        canvas_free(vp);
        canvas_free(floor);
        map_free(m);
        return rc == 0 ? 0 : 1;
    }
    if (!strcmp(argv[2], "dialog")) {
        /* dialog <lang:0=EN|1=ES|2=JP|3=KO> <escena> [out.txt] — loadDialogBuffer @0x5a77c */
        if (argc < 5) { fprintf(stderr, "dialog necesita <lang> <escena> [out.txt]\n"); return 2; }
        int lang = atoi(argv[3]);
        int scene = atoi(argv[4]);
        char path[256];
        dialog_scene_path(path, sizeof path, root, lang, scene);
        Dialog *dg = dialog_load(path);
        if (!dg) { fprintf(stderr, "no se pudo parsear %s (formato 0x5a77c)\n", path); return 1; }
        FILE *out = stdout;
        if (argc > 5) { out = fopen(argv[5], "wb"); if (!out) { dialog_free(dg); return 1; } }
        for (int e = 0; e < dg->count; e++) {
            fprintf(out, "%d %d %d ", e, dg->entries[e].speaker, dg->entries[e].len);
            const uint8_t *t = dg->entries[e].text;
            for (int k = 0; k < dg->entries[e].len; k++) fprintf(out, "%02x", t[k]);
            fprintf(out, "\n");
        }
        if (out != stdout) fclose(out);
        dialog_free(dg);
        return 0;
    }
    if (!strcmp(argv[2], "map") || !strcmp(argv[2], "mapfull")) {
        int with_objs = !strcmp(argv[2], "mapfull");
        if (argc < 5) { fprintf(stderr, "map necesita <mapId> <out.ppm>\n"); return 2; }
        char path[256];
        int map_id = atoi(argv[3]);
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }
        Canvas *floor = map_compose_floor(m, root);
        if (!floor) { fprintf(stderr, "falta atlas resultimage_%d/%d\n", m->vv, m->id2); return 1; }
        int n_obj = 0;
        if (with_objs)
            n_obj = map_compose_objects(floor, m, root);
        int rc = write_ppm(argv[4], floor, 0, 0, 0);
        if (rc == 0)
            printf("OK mapa %d: %dx%d px, eventos=%d B, objetos=%d -> %s\n",
                   map_id, floor->w, floor->h, m->events_len, n_obj, argv[4]);
        map_free(m);
        canvas_free(floor);
        return rc == 0 ? 0 : 1;
    }
    if (!strcmp(argv[2], "cutscene") && argc >= 4 && !strcmp(argv[3], "run")) {
        /* cutscene run <id> [frames] — setCutScene @0x3516c + runCutScene
         * @0x352c8 por frame con hooks de grabacion. Ritmo real del
         * binario: fade +-15 por ejecucion; imagen con umbral 7/3 sobre
         * pass, avanzado por drawCutScene @0x58154 (img_a @0x894F8++ por
         * frame; con img_a > 0x1e: pass byte++ y img_a = (s16)img_b —
         * incondicional, img_b solo elige la variante de dibujado);
         * llegada de unidad inmediata (unit_tile no cambia el objetivo). */
        if (argc < 5) { fprintf(stderr, "cutscene run necesita <id> [frames]\n"); return 2; }
        static CutScene cs;
        static CsRunState rs;
        static CutSceneEnv env;
        memset(&cs, 0, sizeof cs);   /* bss: passCutScene arranca 0 */
        memset(&rs, 0, sizeof rs);
        if (cutscene_set(&cs, root, atoi(argv[4])) != 0) {
            fprintf(stderr, "cutsceneData_%s.dat no encontrado\n", argv[4]);
            return 1;
        }
        int max_frames = argc > 5 ? atoi(argv[5]) : 400;
        env.ud = &rs;
        env.gate = 0;
        env.unit_find = cs_find;
        env.leader_unit = cs_leader;
        env.unit_status = cs_status;
        env.unit_dir = cs_dir;
        env.unit_tile = cs_tile;
        env.unit_walk = cs_walk;
        env.unit_teleport = cs_teleport;
        env.unit_drop = cs_drop;
        env.unit_delete = cs_delete;
        env.camera_tile = cs_camera_tile;
        env.camera_unit = cs_camera_unit;
        env.camera_moved = cs_camera_moved;
        env.fade = cs_fade;
        env.dialog = cs_dialog;
        env.image_load = cs_image_load;
        env.image_free = cs_image_free;
        env.on_end = cs_on_end;
        env.log = cs_log;
        int f;
        for (f = 0; f < max_frames && cs.init; f++) {
            /* drawCutScene @0x58174..0x58196: img_a++ por frame; con
             * img_a > 0x1e -> pass byte++ y img_a = (s16)img_b. */
            cs.img_a++;
            if (cs.img_a > 0x1e) {
                cs.pass = (signed char)(cs.pass + 1);
                cs.img_a = (short)cs.img_b;
            }
            cutscene_run(&cs, &env);
        }
        printf("FIN count=%d total=%d pass=%d frames=%d\n",
               cs.count, cs.total, cs.pass, f);
        return cs.count >= cs.total ? 0 : 1;
    }
    if (!strcmp(argv[2], "cutscene")) {
        /* cutscene <id> — setCutScene @0x3516c: carga + estado inicial. */
        CutScene cs;
        memset(&cs, 0, sizeof cs);
        if (cutscene_set(&cs, root, atoi(argv[3])) != 0) {
            fprintf(stderr, "cutsceneData_%s.dat no encontrado\n", argv[3]);
            return 1;
        }
        printf("CS %d total %d count %d init %d effect %d pass %d\n",
               cs.id, cs.total, cs.count, cs.init, cs.effect_counter, cs.pass);
        for (int i = 0; i < cs.total; i++)
            printf("S %d %d %d %d %d %d %d\n", i, cs.steps[i][0],
                   cs.steps[i][1], cs.steps[i][2], cs.steps[i][3],
                   cs.steps[i][4], cs.steps[i][5]);
        return 0;
    }
    if (!strcmp(argv[2], "events")) {
        /* events <mapId> — volcado de loadEvent @0x34584 (parseo del bloque
         * de eventos del mapData). Sin <mapId>: tabla getStatusValue. */
        if (argc < 4) {
            for (int i = 0; i <= 0x40; i++)
                printf("SV %d %d\n", i, event_get_status_value(i));
            return 0;
        }
        char path[256];
        int map_id = atoi(argv[3]);
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }
        EventSet set;
        int n = event_set_parse(&set, m->events, m->events_len);
        if (n < 0) { fprintf(stderr, "parse de eventos fallido (%d B crudos)\n", m->events_len); map_free(m); return 1; }
        printf("EV %d %d\n", map_id, n);
        for (int i = 0; i < set.count; i++) {
            const EventRecord *r = &set.rec[i];
            printf("R %d trig %d %d %d %d %d %d ncond %d limit %d\n",
                   i, r->trig[0], r->trig[1], r->trig[2], r->trig[3], r->trig[4],
                   r->trig[5], r->ncond, r->limit);
            for (int j = 0; j < r->ncond; j++) {
                const EventOp *o = &r->cond[j];
                printf("C %d %d %d %d %u %d %d %d %d %d %d\n", i, j,
                       o->type, o->b, (unsigned)o->c, o->op, o->d, o->e,
                       o->a, o->f, o->g);
            }
            for (int j = 0; j < r->limit; j++) {
                const EventOp *o = &r->instr[j];
                printf("I %d %d %d %d %u %d %d %d %d %d %d\n", i, j,
                       o->type, o->b, (unsigned)o->c, o->op, o->d, o->e,
                       o->a, o->f, o->g);
            }
        }
        event_set_free(&set);
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "eventsim")) {
        /* eventsim <mapId> — putEvent de los trig de cada record + runEvent
         * con hooks de log (estado a cero): ejercita ring, matching,
         * checkEvent y el dispatcher runResult. */
        if (argc < 4) { fprintf(stderr, "eventsim necesita <mapId>\n"); return 2; }
        char path[256];
        int map_id = atoi(argv[3]);
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }
        static EventEnv env;
        event_env_init(&env);
        env.hooks.on_dialog = ev_sim_dialog;
        env.hooks.on_ui = ev_sim_ui;
        env.hooks.on_group = ev_sim_group;
        env.hooks.on_teleport = ev_sim_teleport;
        env.hooks.on_quest = ev_sim_quest;
        env.hooks.on_flag = ev_sim_flag;
        env.hooks.on_item = ev_sim_item;
        env.hooks.on_reward = ev_sim_reward;
        env.hooks.on_alert = ev_sim_alert;
        env.hooks.on_var_set = ev_sim_var;
        env.hooks.log = ev_sim_log;
        int n = event_set_parse(&env.set, m->events, m->events_len);
        if (n < 0) { fprintf(stderr, "parse de eventos fallido\n"); map_free(m); return 1; }
        printf("SIM %d %d\n", map_id, n);
        {
            /* eventGateCheck @0x34658 sobre un struct de mapa crudo sintetico. */
            static uint8_t raw[0x20000];
            memset(raw, 0, sizeof raw);
            event_gate_check(&env, raw, 0x8000);
            for (int i = 0; i < 0x8000; i++) {
                uint16_t v = (uint16_t)(raw[2 + i * 2] | (raw[3 + i * 2] << 8));
                if (v != 0) printf("GATEW %d %d\n", i, v);
            }
            for (int i = 0; i < 0x8000; i++)
                if (raw[0x4728 + 4 + i] == 0x7f) printf("GATEG %d\n", i);
        }
        for (int i = 0; i < env.set.count; i++) {
            const EventRecord *r = &env.set.rec[i];
            event_put(&env, r->trig[0],
                      (r->trig[1] & 0xffff) | ((r->trig[2] & 0xffff) << 8),
                      r->trig[3],
                      (r->trig[4] & 0xffff) | ((r->trig[5] & 0xffff) << 8));
            printf("PUT %d -> %d matches\n", i, event_run_one_line(&env, env.tail));
        }
        event_set_free(&env.set);
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "move")) {
        /* move <mapId> <dirstring> — traza del movimiento del lider:
         * unitWarMove @0x64808 + moveMap @0x69cc8 (move.c) sobre el mapa
         * real. Heroe tipo 0 (charIdx 0; velocidad real u[0x83] = 8 via
         * setMyStat) en el tile (10,10); un frame por char de <dirstring>
         * ('0'..'7' = dir del dirvec, '8' = ninguno). Salida: "SPD <v>",
         * "START <px> <py>", "F <frame> <px> <py>" por frame y "EV <tx>
         * <ty>" por cada putEvent(2,0). */
        if (argc < 5) { fprintf(stderr, "move necesita <mapId> <dirstring>\n"); return 2; }
        char path[256];
        int map_id = atoi(argv[3]);
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }

        /* board del motor (resetMapBoard @0x2366c: w/h + pixelW/H). */
        static uint8_t board[0x5200];
        memset(board, 0, sizeof board);
        board[0x5155] = (unsigned char)m->w;
        board[0x5156] = (unsigned char)m->h;
        *(unsigned short *)(board + 0x5158) = (unsigned short)(m->w * 0x12);
        *(unsigned short *)(board + 0x515a) = (unsigned short)(m->h * 0x12);
        for (int x = 0; x < m->w; x++)
            for (int y = 0; y < m->h; y++) {
                board[x * 0x33 + y + 0xd] = (m->flags[x * m->h + y] != 0);
                board[x * 0x33 + y + 0x472c] = 0xff;
            }

        static unsigned char units[0x28 * 0x1e0];
        static unsigned char unit_counts[4];
        static unsigned char unit_index[0x1e0];
        static unsigned short spawn_monster_count;
        static unsigned char *spawn_unit_out;
        static unsigned short party_globals[MYSTAT_N_PARTY_GLOBALS];
        static unsigned char hardcore_mode;
        static unsigned char dungeon_play[4];
        static short current_field_map, next_field_map;
        static unsigned char tmp_element;
        move_cli_menv.reset_my_stat = hook_reset_my_stat;
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            move_cli_menv.party_globals[i] = &party_globals[i];
        move_cli_menv.dungeon_play = dungeon_play;
        move_cli_menv.hardcore_mode = &hardcore_mode;
        move_cli_menv.current_field_map = &current_field_map;
        move_cli_menv.next_field_map = &next_field_map;
        move_cli_menv.tmp_element = &tmp_element;

        UnitPoolEnv pool;
        memset(&pool, 0, sizeof pool);
        pool.unit_counts = unit_counts;
        pool.unit_index = unit_index;
        pool.units = units;
        pool.max_enemy_spawn = &move_cli_max_enemy_spawn;
        pool.field_map = board;
        pool.spawn_unit_out = &spawn_unit_out;
        pool.spawn_monster_count_out = &spawn_monster_count;
        pool.status_hooks = &unitstat_hooks;
        pool.pause_byte = &unitpool_pause_byte;
        pool.set_my_stat = move_cli_set_my_stat;

        memset(units, 0, sizeof units);
        unsigned char *u = unitpool_add_new_unit(&pool, 0, 0);
        if (!u) { fprintf(stderr, "pool agotado\n"); return 1; }
        u[0] = (unsigned char)((u - units) / 0x1e0);
        unitpool_drop_unit(&pool, 10, 10, u[0], 1);
        printf("SPD %d\n", u[0x83]);
        printf("START %d %d\n", *(const short *)(u + 0x92), *(const short *)(u + 0x94));

        MoveEnv mv;
        /* hooks on_* NULL-guardados en move_unit_war_move: sin memset el
         * stack garbage hacia saltar a direcciones invalidas. */
        memset(&mv, 0, sizeof mv);
        mv.pool = &pool;
        mv.put_event = move_cli_put_event;
        mv.set_status = move_cli_set_status;
        mv.ud = NULL;
        mv.status_ud = NULL;
        mv.attack_pending = &move_cli_attack_pending;
        mv.input_buffer = &move_cli_input_buffer;
        for (int f = 0; argv[4][f]; f++) {
            char c = argv[4][f];
            if (c < '0' || c > '8') { fprintf(stderr, "dir invalida '%c'\n", c); return 2; }
            int d = c - '0';
            if (d != 8)
                move_cli_input_buffer = (unsigned char)d;
            move_unit_war_move(&mv, u, d);
            printf("F %d %d %d\n", f, *(const short *)(u + 0x92), *(const short *)(u + 0x94));
        }
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "npc")) {
        /* npc <mapId> — spawn de capa3 (loadMap @0x35b6c): tabla de
         * triples (0x101 records @Ghidra 0xd2f5c) + spawn points 0xb7.
         * Salida: "SPAWNP <n>", "SP <x> <y>" por punto y "NPC <pool_idx>
         * <type a6> <charIdx> <kind u12> <px> <py>" por unidad. */
        char path[256];
        int map_id = atoi(argv[3]);
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }

        static uint8_t board[0x5200];
        memset(board, 0, sizeof board);
        board[0x5155] = (unsigned char)m->w;
        board[0x5156] = (unsigned char)m->h;
        *(unsigned short *)(board + 0x5158) = (unsigned short)(m->w * 0x12);
        *(unsigned short *)(board + 0x515a) = (unsigned short)(m->h * 0x12);
        for (int x = 0; x < m->w; x++)
            for (int y = 0; y < m->h; y++) {
                board[x * 0x33 + y + 0xd] = (m->flags[x * m->h + y] != 0);
                board[x * 0x33 + y + 0x472c] = 0xff;
                *(unsigned short *)(board + 0x32da + x * 0x66 + y * 2) =
                    m->capa3[x * m->h + y];
            }

        static unsigned char units[0x28 * 0x1e0];
        static unsigned char unit_counts[4];
        static unsigned char unit_index[0x1e0];
        static unsigned short spawn_monster_count;
        static unsigned char *spawn_unit_out;
        static unsigned short party_globals[MYSTAT_N_PARTY_GLOBALS];
        static unsigned char hardcore_mode;
        static unsigned char dungeon_play[4];
        static short current_field_map, next_field_map;
        static unsigned char tmp_element;
        move_cli_menv.reset_my_stat = hook_reset_my_stat;
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            move_cli_menv.party_globals[i] = &party_globals[i];
        move_cli_menv.dungeon_play = dungeon_play;
        move_cli_menv.hardcore_mode = &hardcore_mode;
        move_cli_menv.current_field_map = &current_field_map;
        move_cli_menv.next_field_map = &next_field_map;
        move_cli_menv.tmp_element = &tmp_element;

        UnitPoolEnv pool;
        memset(&pool, 0, sizeof pool);
        pool.unit_counts = unit_counts;
        pool.unit_index = unit_index;
        pool.units = units;
        pool.max_enemy_spawn = &move_cli_max_enemy_spawn;
        pool.field_map = board;
        pool.spawn_unit_out = &spawn_unit_out;
        pool.spawn_monster_count_out = &spawn_monster_count;
        pool.status_hooks = &unitstat_hooks;
        pool.pause_byte = &unitpool_pause_byte;
        pool.set_my_stat = move_cli_set_my_stat;

        memset(units, 0, sizeof units);
        NpcLayer3Result res;
        npc_load_layer3((unsigned short *)(board + 0x32da), m->w, m->h, 0x33,
                        &pool, 1, &res);
        npc_register_occ(&pool);

        printf("SPAWNP %d\n", res.n_spawnpoint);
        for (int i = 0; i < res.n_spawnpoint; i++)
            printf("SP %d %d\n", res.spawnpoint_x[i], res.spawnpoint_y[i]);
        for (int i = 0; i < 0x28; i++) {
            const unsigned char *u = units + i * 0x1e0;
            if (u[0xd8] == 0)
                continue;
            printf("NPC %d %d %d %d %d %d\n", i, *(const short *)(u + 0xa6),
                   *(const short *)(u + 2), u[0x12],
                   *(const short *)(u + 0x92), *(const short *)(u + 0x94));
            /* setUnitImageNumber @0x69290: arch + trajes por slot */
            printf("NP %d %d %d %d %d %d %d %d %d %d %d %d\n", i,
                   (signed char)u[6], (signed char)u[7],
                   *(const short *)(u + 8), (signed char)u[0xa],
                   (signed char)u[0xb], (signed char)u[0xc],
                   (signed char)u[0xd], (signed char)u[0xe],
                   (signed char)u[0xf], (signed char)u[0x10],
                   *(const short *)(u + 4));
        }
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "gage")) {
        /* gage <value> <max> <type> — drawHPMPGage @0x37de2 sobre un canvas
         * limpio: imprime "ROW <y> <x0> <x1>" por cada tramo pintado con el
         * fill (slices 2x6 del tile de playing_63). Para el golden. */
        if (argc < 6) { fprintf(stderr, "gage necesita <value> <max> <type>\n"); return 2; }
        int value = atoi(argv[3]), vmax = atoi(argv[4]), type = atoi(argv[5]);
        if (!hud_load(root)) return 1;
        Canvas *gc = canvas_new(140, 12);
        memset(gc->px, 0, (size_t)gc->w * gc->h * 4);
        hud_draw_hpmp_gage(gc, 4, 3, value, vmax, type);
        for (int y = 0; y < gc->h; y++) {
            int run = -1;
            for (int x = 0; x <= gc->w; x++) {
                int on = x < gc->w && gc->px[((size_t)y * gc->w + x) * 4 + 3] != 0;
                if (on && run < 0) run = x;
                if (!on && run >= 0) {
                    printf("ROW %d %d %d\n", y, run, x - 1);
                    run = -1;
                }
            }
        }
        canvas_free(gc);
        hud_free();
        return 0;
    }
    if (!strcmp(argv[2], "weff")) {
        /* weff <v> — set/getWeaponEffectDataIndex @0x66d50/0x66d60. */
        static unsigned int weff_slot;
        combat_set_weapon_effect_data_index(&weff_slot,
                                            (argc > 3) ? atoi(argv[3]) : 0);
        printf("WEFF %d\n",
               combat_get_weapon_effect_data_index(&weff_slot));
        return 0;
    }
    if (!strcmp(argv[2], "buff")) {
        /* buff <fn> [b=OFF:VAL[:2]]... [n=TICKS] — buffs de unidad
         * (skill.c): init/update/updateSkillBuff sobre sk_units[0].
         * Dump: 21 records (11 @0xdc, 6 @0x160, 4 @0x1a8). */
        if (argc < 4) { fprintf(stderr, "buff necesita <fn>\n"); return 2; }
        const char *bfn = argv[3];
        int b_n = 1;
        memset(sk_units, 0, 0x1e0);
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "b=", 2)) {
                int bo = (int)strtol(a + 2, (char **)&a, 0);
                int bv = 0, bw = 1;
                if (*a == ':') bv = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':') bw = (int)strtol(a + 1, (char **)&a, 0);
                (void)a;
                if (bo >= 0 && bo < 0x1e0) {
                    if (bw == 4)
                        *(int *)(sk_units + bo) = bv;
                    else if (bw == 2)
                        *(short *)(sk_units + bo) = (short)bv;
                    else
                        sk_units[bo] = (unsigned char)bv;
                }
            }
            else if (!strncmp(a, "n=", 2))
                b_n = atoi(a + 2);
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        if (!strcmp(bfn, "init")) {
            skill_init_buff(sk_units + 0xdc);
        } else if (!strcmp(bfn, "upd")) {
            for (int t = 0; t < b_n; t++)
                skill_update_buff(sk_units + 0xdc);
        } else if (!strcmp(bfn, "unit")) {
            for (int t = 0; t < b_n; t++)
                skill_update_buffs(sk_units, sk_delpet);
        } else {
            fprintf(stderr, "buff: fn desconocida '%s'\n", bfn);
            return 2;
        }
        for (int g = 0; g < 3; g++) {
            int base = (g == 0) ? 0xdc : (g == 1) ? 0x160 : 0x1a8;
            int cnt = (g == 0) ? 11 : (g == 1) ? 6 : 4;
            for (int i = 0; i < cnt; i++) {
                const unsigned char *b =
                    sk_units + base + (size_t)i * 0xc;
                printf("B %d %d %d %d\n", g * 100 + i, b[0],
                       *(const int *)(b + 4), *(const int *)(b + 8));
            }
        }
        return 0;
    }
    if (!strcmp(argv[2], "helem")) {
        /* helem <a> <b> <c> <d> <elem> — hitElementDamage @0x47664. */
        if (argc < 8) {
            fprintf(stderr, "helem necesita <a> <b> <c> <d> <elem>\n");
            return 2;
        }
        printf("HELEM %d\n", combat_hit_element_damage(
                   atoi(argv[3]), atoi(argv[4]), atoi(argv[5]),
                   atoi(argv[6]), atoi(argv[7])));
        return 0;
    }
    if (!strcmp(argv[2], "wdeff")) {
        /* wdeff <kind> <elem> <stats_hex> <fx_hex> <t1_hex> <t2_hex>
         * - setWeaponDamageEffect @0x58d38 (ELF 0x48d38). stats = record
         * de stats i32 (0x44..0x64), fx = record fx (s16 0x64..0x6c +
         * x/y 0x92/0x94), t1 = tabla u16 weapon->effect (idx 0x9f/0xd4),
         * t2 = tabla u8 effect*9 -> bit de grupo. Salida: SHAKE/PARTICLE
         * por hook, en orden de llamada. */
        static unsigned char wdeff_stats[0x80], wdeff_fx[0x100];
        static unsigned char wdeff_t1b[0x200], wdeff_t2b[0x200];
        CombatEnv wenv;
        int kind, elem;
        if (argc < 9) {
            fprintf(stderr, "wdeff necesita <kind> <elem> <stats_hex> "
                            "<fx_hex> <t1_hex> <t2_hex>\n");
            return 2;
        }
        kind = atoi(argv[3]);
        elem = atoi(argv[4]);
        const unsigned char *wdeff_st = wdeff_stats;
        if (!strcmp(argv[5], "0"))
            wdeff_st = NULL;
        else
            combo_parse_hex(argv[5], wdeff_stats, (int)sizeof wdeff_stats);
        combo_parse_hex(argv[6], wdeff_fx, (int)sizeof wdeff_fx);
        combo_parse_hex(argv[7], wdeff_t1b, (int)sizeof wdeff_t1b);
        combo_parse_hex(argv[8], wdeff_t2b, (int)sizeof wdeff_t2b);
        memset(&wenv, 0, sizeof wenv);
        wenv.set_shake = combo_cli_shake;
        wenv.particle = wdeff_part;
        combat_set_weapon_damage_effect(&wenv, wdeff_st, wdeff_fx,
                                        (const unsigned short *)wdeff_t1b,
                                        wdeff_t2b, kind, elem);
        return 0;
    }
    if (!strcmp(argv[2], "skhit")) {
        /* skhit <skill> <base> [k=v ...] - skillHitUnit @0x62818 (ELF
         * 0x52818). Pool crudo de 3 records (0 = lider/hero, 1 =
         * atacante, 2 = objetivo; a=/t= eligen); setters set= (bytes
         * del record, attack_apply_set), tablas hex (t9= combo=
         * skilluse= bidx= st= ad= pd= my= adl= bt= lv= sl= bn=
         * mapdata=), globals (herostat= missgate= kindbyte= pick=
         * range2= mapid= mtype= spmode= leader=). Salida: DMG/STATUS/
         * DEAD/EVENT/SFX/EFFECT/GAMESTATUS/SEARCHTGT por hook + dump
         * U <i> hp max st a0 b8 be barrier. */
        static unsigned char skh_t9[0x400];
        static unsigned char skh_combo[0x200];
        static unsigned char skh_skilluse[0x62 * 0x1a];
        static unsigned char skh_bidx[8];
        static unsigned char skh_my[98], skh_adl[98];
        static unsigned char skh_st[98 * 0x1a];
        static unsigned char skh_ad[0x3f * 0xe];
        static unsigned char skh_pd[0x23 * 5];
        static unsigned char skh_bt[6 * 10], skh_lv[16], skh_sl[48];
        static unsigned char skh_bn[48];
        static unsigned char skh_mapdata[0x400];
        static unsigned char skh_kindbyte, skh_pick, skh_gate;
        static short skh_mapid;
        static int skh_maxdmg[64];
        CombatEnv senv;
        BladeEnv sbenv;
        int skill, base, att_i = 1, tgt_i = 2;
        const char *set_spec = NULL;
        if (argc < 4) {
            fprintf(stderr, "skhit necesita <skill> <base> [k=v ...]\n");
            return 2;
        }
        skill = (int)strtol(argv[3], 0, 0);
        base = argc > 4 ? (int)strtol(argv[4], 0, 0) : 0;
        memset(skh_units, 0, sizeof skh_units);
        memset(skh_t9, 0, sizeof skh_t9);
        memset(skh_combo, 0, sizeof skh_combo);
        memset(skh_skilluse, 0, sizeof skh_skilluse);
        memset(skh_bidx, 0, sizeof skh_bidx);
        memset(skh_my, 0, sizeof skh_my);
        memset(skh_adl, 0, sizeof skh_adl);
        memset(skh_st, 0, sizeof skh_st);
        memset(skh_ad, 0, sizeof skh_ad);
        memset(skh_pd, 0, sizeof skh_pd);
        memset(skh_bt, 0, sizeof skh_bt);
        memset(skh_lv, 0, sizeof skh_lv);
        memset(skh_sl, 0, sizeof skh_sl);
        memset(skh_bn, 0, sizeof skh_bn);
        memset(skh_mapdata, 0, sizeof skh_mapdata);
        skh_kindbyte = skh_pick = skh_gate = 0;
        skh_mapid = 1;
        memset(skh_maxdmg, 0, sizeof skh_maxdmg);
        skhit_herostat = 0;
        skhit_missgate = 0;
        skhit_range2 = 0x3e04;
        skhit_spmode = 0;
        skhit_leader = 0;
        for (int i = 0; i < 3; i++)
            skh_units[i * 0x1e0] = (unsigned char)i;
        for (int i = 5; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "a=", 2))
                att_i = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "t=", 2))
                tgt_i = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "seed=", 5))
                attack_lcg_state = (unsigned)strtoul(a + 5, 0, 0);
            else if (!strncmp(a, "set=", 4))
                set_spec = a + 4;
            else if (!strncmp(a, "herostat=", 9))
                skhit_herostat = (short)strtol(a + 9, 0, 0);
            else if (!strncmp(a, "missgate=", 9))
                skhit_missgate = (int)strtol(a + 9, 0, 0);
            else if (!strncmp(a, "kindbyte=", 9))
                skh_kindbyte = (unsigned char)strtol(a + 9, 0, 0);
            else if (!strncmp(a, "pick=", 5))
                skh_pick = (unsigned char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "range2=", 7))
                skhit_range2 = (unsigned)strtoul(a + 7, 0, 0);
            else if (!strncmp(a, "mapid=", 6))
                skh_mapid = (short)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "mtype=", 6))
                *(short *)(skh_mapdata + (unsigned)skh_mapid * 0x24) =
                    (short)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "spmode=", 7))
                skhit_spmode = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "leader=", 7))
                skhit_leader = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "t9=", 3))
                combo_parse_hex(a + 3, skh_t9, (int)sizeof skh_t9);
            else if (!strncmp(a, "combo=", 6))
                combo_parse_hex(a + 6, skh_combo, (int)sizeof skh_combo);
            else if (!strncmp(a, "skilluse=", 9))
                combo_parse_hex(a + 9, skh_skilluse,
                                (int)sizeof skh_skilluse);
            else if (!strncmp(a, "bidx=", 5))
                combo_parse_hex(a + 5, skh_bidx, (int)sizeof skh_bidx);
            else if (!strncmp(a, "my=", 3))
                combo_parse_hex(a + 3, skh_my, (int)sizeof skh_my);
            else if (!strncmp(a, "adl=", 4))
                combo_parse_hex(a + 4, skh_adl, (int)sizeof skh_adl);
            else if (!strncmp(a, "st=", 3))
                combo_parse_hex(a + 3, skh_st, (int)sizeof skh_st);
            else if (!strncmp(a, "ad=", 3))
                combo_parse_hex(a + 3, skh_ad, (int)sizeof skh_ad);
            else if (!strncmp(a, "pd=", 3))
                combo_parse_hex(a + 3, skh_pd, (int)sizeof skh_pd);
            else if (!strncmp(a, "bt=", 3))
                combo_parse_hex(a + 3, skh_bt, (int)sizeof skh_bt);
            else if (!strncmp(a, "lv=", 3))
                combo_parse_hex(a + 3, skh_lv, (int)sizeof skh_lv);
            else if (!strncmp(a, "sl=", 3))
                combo_parse_hex(a + 3, skh_sl, (int)sizeof skh_sl);
            else if (!strncmp(a, "bn=", 3))
                combo_parse_hex(a + 3, skh_bn, (int)sizeof skh_bn);
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        if (set_spec)
            attack_apply_set(skh_units, set_spec);

        memset(&senv, 0, sizeof senv);
        senv.leader_idx = skhit_leader;
        senv.combo_unit = skh_combo;
        senv.tbl9 = skh_t9;
        senv.skill_use_tbl = skh_skilluse;
        senv.buff_index_tbl = (const signed char *)skh_bidx;
        senv.cur_map_id_ptr = (const unsigned char *)&skh_mapid;
        senv.map_data_tbl = skh_mapdata;
        senv.skill_party_stat = skhit_herostat;
        senv.skill_miss_gate = skhit_missgate;
        senv.dmg_kind_byte = &skh_kindbyte;
        senv.max_dmg_tbl = skh_maxdmg;
        senv.skill_pick_byte = &skh_pick;
        senv.skill_gate_byte = &skh_gate;
        senv.roster_units = skh_units;
        senv.enemy_target_range2 = skhit_range2;
        senv.stat_pair_mode = skhit_spmode;
        senv.rand_less = attack_rng;
        senv.set_damage_print = attack_print;
        senv.put_event = attack_put_event;
        senv.set_status = attack_set_status;
        senv.set_game_status = skhit_game_status;
        senv.get_reward = skhit_reward;
        senv.play_sound = skhit_play;
        senv.search_enemy_target = skhit_search_tgt;
        senv.effect_total_frame = skhit_frame;
        senv.create_effect_object = skhit_effect;

        memset(&sbenv, 0, sizeof sbenv);
        sbenv.blade_tbl = skh_bt;
        sbenv.skill_type_tbl = skh_st;
        sbenv.active_tbl = skh_ad;
        sbenv.passive_tbl = skh_pd;
        sbenv.slot_tbl = skh_sl;
        sbenv.bonus_tbl = skh_bn;
        sbenv.lvl_tbl = skh_lv;
        sbenv.my_skill_lvl_tbl = skh_my;
        sbenv.add_skill_lvl_tbl = skh_adl;

        combat_skill_hit_unit(&senv, &sbenv, skh_units + att_i * 0x1e0,
                              skill, base, skh_units + tgt_i * 0x1e0);
        for (int i = 0; i < 3; i++) {
            const unsigned char *u = skh_units + i * 0x1e0;
            printf("U %d %d %d %d %d %d %d\n", i,
                   *(const int *)(u + 0x1c), *(const int *)(u + 0x20),
                   u[0x96], *(const unsigned short *)(u + 0xa0),
                   *(const unsigned short *)(u + 0xb8),
                   *(const short *)(u + 0xbe));
        }
        printf("BARR %d\n",
               *(const int *)(skh_units + tgt_i * 0x1e0 + 0x24));
        printf("PICK %d %d\n", skh_pick, skh_gate);
        printf("MAXDMG %d %d %d %d\n", skh_maxdmg[0], skh_maxdmg[4],
               skh_maxdmg[8], skh_maxdmg[12]);
        return 0;
    }
    if (!strcmp(argv[2], "useskill")) {
        /* useskill <skill> [k=v ...] - useSkill @0x67674 (ELF 0x57674,
         * u45). Unidad cruda (record 0x1e0, set=), MP (mp=), tablas
         * hex (skilluse= my= adl= st= ad=), globals (leader= pick=
         * gatea= gateb=). Salida: RC <ret>, STATUS por hook,
         * SKILLEFFECT (hook de makeSkillEffect, u46) y dump MP/U98/
         * PICK/GATES. */
        static unsigned char usk_units[2 * 0x1e0];
        static unsigned char usk_skilluse[0x62 * 0x1a];
        static unsigned char usk_my[98], usk_adl[98];
        static unsigned char usk_st[98 * 0x1a];
        static unsigned char usk_ad[0x3f * 0xe];
        static unsigned char usk_pick, usk_gatea, usk_gateb;
        SkillUseEnv uenv;
        BladeEnv ubenv;
        int skill, unit_i = 0;
        const char *set_spec = NULL;
        if (argc < 3) {
            fprintf(stderr, "useskill necesita <skill>\n");
            return 2;
        }
        skill = (int)strtol(argv[3], 0, 0);
        memset(usk_units, 0, sizeof usk_units);
        memset(usk_skilluse, 0, sizeof usk_skilluse);
        memset(usk_my, 0, sizeof usk_my);
        memset(usk_adl, 0, sizeof usk_adl);
        memset(usk_st, 0, sizeof usk_st);
        memset(usk_ad, 0, sizeof usk_ad);
        usk_units[0] = 0;
        usk_units[0x1e0] = 1;
        usk_leader = 0;
        usk_pick = usk_gatea = usk_gateb = 0;
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "a=", 2))
                unit_i = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "set=", 4))
                set_spec = a + 4;
            else if (!strncmp(a, "leader=", 7))
                usk_leader = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "pick=", 5))
                usk_pick = (unsigned char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "gatea=", 6))
                usk_gatea = (unsigned char)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "gateb=", 6))
                usk_gateb = (unsigned char)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "skilluse=", 9))
                combo_parse_hex(a + 9, usk_skilluse,
                                (int)sizeof usk_skilluse);
            else if (!strncmp(a, "my=", 3))
                combo_parse_hex(a + 3, usk_my, (int)sizeof usk_my);
            else if (!strncmp(a, "adl=", 4))
                combo_parse_hex(a + 4, usk_adl, (int)sizeof usk_adl);
            else if (!strncmp(a, "st=", 3))
                combo_parse_hex(a + 3, usk_st, (int)sizeof usk_st);
            else if (!strncmp(a, "ad=", 3))
                combo_parse_hex(a + 3, usk_ad, (int)sizeof usk_ad);
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        if (set_spec)
            attack_apply_set(usk_units, set_spec);

        memset(&uenv, 0, sizeof uenv);
        uenv.skill_use_tbl = usk_skilluse;
        uenv.leader_idx = usk_leader;
        uenv.pick_byte = &usk_pick;
        uenv.gate_byte_a = &usk_gatea;
        uenv.gate_byte_b = &usk_gateb;
        uenv.set_status = usk_set_status;
        uenv.make_skill_effect = usk_make_effect;

        memset(&ubenv, 0, sizeof ubenv);
        ubenv.skill_type_tbl = usk_st;
        ubenv.active_tbl = usk_ad;
        ubenv.my_skill_lvl_tbl = usk_my;
        ubenv.add_skill_lvl_tbl = usk_adl;

        int rc = skill_use(&uenv, &ubenv, usk_units + unit_i * 0x1e0,
                           skill);
        printf("RC %d\n", rc);
        printf("MP %d\n", *(const int *)(usk_units + unit_i * 0x1e0 + 0x24));
        printf("U98 %d\n",
               (usk_units + unit_i * 0x1e0)[0x98]);
        printf("PICK %d\n", usk_pick);
        printf("GATES %d %d\n", usk_gatea, usk_gateb);
        return 0;
    }
    if (!strcmp(argv[2], "skilleffect")) {
        /* skilleffect <skill> [set=IDX:OFF:VAL[:2],...] [skd=HEX]
         * [mo=HEX] [mv=HEX] [t12=HEX] [bdt=HEX] [busy=N] [cnt=N] -
         * makeSkillEffect @0x66cd0 (ELF 0x56cd0, u46). El skill va en
         * u[0x98] (ldrsb) y el dir base en u[0x97]. Pool de 50 records
         * de 0x5c. Los globals van mapeados en sus direcciones
         * originales (flag 0x1e8a37, contador 0x1e8a38, array
         * 0x1e8a3c, pool 0x1e8b04): con contador >= 50 el array
         * desborda sobre pool[0] y el valor escrito es el puntero del
         * record, que en el binario es fijo y positivo. Salida: SFX
         * por hook, CNT <contador> y REC <i> <hex 4..0x5b> por record
         * con dword 0 >= 0. */
        unsigned char *ske_glob = mmap((void *)0x1e8000, 0x2000,
                                       PROT_READ | PROT_WRITE,
                                       MAP_PRIVATE | MAP_ANONYMOUS |
                                       MAP_FIXED_NOREPLACE, -1, 0);
        unsigned char *ske_flag;
        if (ske_glob == MAP_FAILED) {
            fprintf(stderr, "skilleffect: mmap 0x1e8000 fallo\n");
            return 2;
        }
        memset(ske_glob, 0, 0x2000);
        ske_flag = ske_glob + 0xa37;
        static unsigned char ske_unit[0x1e0];
        static unsigned char ske_skd[0x62 * 0x1a];
        static unsigned char ske_mo[4 * 8];
        static unsigned char ske_mv[0x1a * 5];
        static unsigned char ske_t12[0x62 * 0x12];
        static unsigned char ske_bdt[32];
        static SkillObjEnv ske_sobj_mem;
        SkillFxEnv fenv;
        int skill, busy = 0, cnt = 0;
        int mo_given = 0, mv_given = 0, t12_given = 0, bdt_given = 0;
        const char *set_spec = NULL;
        if (argc < 3) {
            fprintf(stderr, "skilleffect necesita <skill>\n");
            return 2;
        }
        skill = (int)strtol(argv[3], 0, 0);
        memset(ske_unit, 0, sizeof ske_unit);
        memset(ske_skd, 0, sizeof ske_skd);
        memset(ske_mo, 0, sizeof ske_mo);
        memset(ske_mv, 0, sizeof ske_mv);
        memset(ske_t12, 0, sizeof ske_t12);
        memset(ske_bdt, 0, sizeof ske_bdt);
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "set=", 4))
                set_spec = a + 4;
            else if (!strncmp(a, "skd=", 4))
                combo_parse_hex(a + 4, ske_skd, (int)sizeof ske_skd);
            else if (!strncmp(a, "mo=", 3)) {
                combo_parse_hex(a + 3, ske_mo, (int)sizeof ske_mo);
                mo_given = 1;
            } else if (!strncmp(a, "mv=", 3)) {
                combo_parse_hex(a + 3, ske_mv, (int)sizeof ske_mv);
                mv_given = 1;
            } else if (!strncmp(a, "t12=", 4)) {
                combo_parse_hex(a + 4, ske_t12, (int)sizeof ske_t12);
                t12_given = 1;
            } else if (!strncmp(a, "bdt=", 4)) {
                combo_parse_hex(a + 4, ske_bdt, (int)sizeof ske_bdt);
                bdt_given = 1;
            }
            else if (!strncmp(a, "busy=", 5))
                busy = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "cnt=", 4))
                cnt = (int)strtol(a + 4, 0, 0);
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        if (set_spec)
            attack_apply_set(ske_unit, set_spec);

        memset(&ske_sobj_mem, 0, sizeof ske_sobj_mem);
        for (int i = 0; i < SKILL_OBJECT_SLOTS; i++)
            *(int *)(ske_glob + 0xb04 + (size_t)i * SKILL_OBJECT_STRIDE) = -1;
        for (int i = 0; i < busy && i < SKILL_OBJECT_SLOTS; i++)
            *(int *)(ske_glob + 0xb04 + (size_t)i * SKILL_OBJECT_STRIDE) = i;
        *(int *)(ske_glob + 0xa38) = cnt;
        ske_sobj_mem.pool = ske_glob + 0xb04;
        ske_sobj_mem.counts = (unsigned int *)(ske_glob + 0xa3c);
        ske_sobj_mem.active_count = (int *)(ske_glob + 0xa38);
        ske_sobj_mem.flag_byte = ske_flag;
        ske_unit[0x98] = (unsigned char)skill;

        memset(&fenv, 0, sizeof fenv);
        fenv.sobj = &ske_sobj_mem;
        fenv.skill_data = ske_skd;
        if (mo_given) fenv.multiobj_tbl = ske_mo;
        if (mv_given) fenv.moving_tbl = ske_mv;
        if (t12_given) fenv.tbl0x12 = ske_t12;
        if (bdt_given) fenv.boom_dir_tbl = ske_bdt;
        fenv.play = skef_play;
        skill_make_effect(&fenv, ske_unit);
        printf("CNT %d\n", *ske_sobj_mem.active_count);
        for (int i = 0; i < SKILL_OBJECT_SLOTS; i++) {
            unsigned char *rec =
                ske_glob + 0xb04 + (size_t)i * SKILL_OBJECT_STRIDE;
            if (*(int *)rec >= 0) {
                printf("REC %d ", i);
                for (int j = 4; j < SKILL_OBJECT_STRIDE; j++)
                    printf("%02x", rec[j]);
                printf("\n");
            }
        }
        return 0;
    }
    if (!strcmp(argv[2], "skmove")) {
        /* skmove <op> [flags] - movers de objetos de skill (u47):
         * base/sp/rh/boom/met = updateBaseMovingPos @0x66d80,
         * updateStraightPauseMovingPos @0x66ddc,
         * updateRighthandRotationMovingPos @0x66e34,
         * updateBoomerangPos @0x66eb4, updateMeteorPos @0x67170;
         * sin/cos = mathSin/mathCos @0x6bc68/0x6bc40; geteo/freeeo =
         * get/freeEffectObjectUsingIndex @0x66bcc/0x66b68; del =
         * deleteMovingEffectObject @0x67074. Record de 0x5c con
         * defaults 0 salvo [0x2c]=0x64, [0x34]=-1. Tablas: bdt=HEX
         * (pares s8, con 16 B de margen previo con los bytes reales
         * 0x7d8b0..f del binario para indices negativos), cos=/sin=
         * HEX (360 s16), rh=HEX (23 s8), del=HEX (21 s8), eo=HEX
         * (4 records de 0x2c con dword 8 = -1 por defecto). Flags:
         * skill=/dir=/cnt=/lim=/x10=/y14=/x18=/y1c=/p20=/p24=/idx=/
         * speed=/delay=/a=N y set=OFF:VAL[:2],... sobre el record. */
        static unsigned char skm_bdt[16 + 32];
        static unsigned char skm_cos[720], skm_sin[720];
        static unsigned char skm_rh[23], skm_del[21];
        static unsigned char skm_eo[4 * 0x2c];
        /* u48 (movers con pool): 3 unidades de 0x1e0 (u[0] = i),
         * listas 4 B (nuestras +0, enemigas +0xa0), board 0x5600 con
         * w/h = 20 en 0x5155/0x5156 y ocupantes 0xff en
         * x*0x33 + y + 0x472c para x,y < 20. */
        static unsigned char skm_units[3 * 0x1e0];
        static unsigned char skm_ucounts[2];
        static unsigned int skm_uindex[0x50];
        static unsigned char skm_board[0x5600];
        /* u49 (dispatcher updateSkill): tablas reales del binario en
         * HEX: mvh= 0xdd00c (26 filas de 5 B), t12h= 0xd9a66 (filas
         * de 0x12), skdh= 0xe339e (filas de 0x1a). */
        static unsigned char skm_mvh[0x100];
        static unsigned char skm_t12h[0x62 * 0x12];
        static unsigned char skm_skdh[0x62 * 0x1a];
        int mvh_given = 0, t12h_given = 0, skdh_given = 0;
        static int skm_range, skm_range2, skm_leader, skm_repeat;
        UnitPoolEnv skm_uenv;
        static const unsigned char skm_bdt_pre[16] = {
            4, 3, -8, -8, -13, -3, 13, 3, 4, 12, -4, -11, 8, -9, -8, 9
        };
        static const struct { const char *op; unsigned char *tbl;
            int len; } skm_tabs[] = {
            { "bdt=", skm_bdt + 16, 32 },
            { "cos=", skm_cos, 720 }, { "sin=", skm_sin, 720 },
            { "rh=", skm_rh, 23 }, { "del=", skm_del, 21 },
            { "eo=", skm_eo, (int)sizeof skm_eo },
        };
        static const char *skm_ops[] = { "base", "sp", "rh", "boom",
            "met", "sin", "cos", "geteo", "freeeo", "del", "mvenemy",
            "uforward", "chase", "randrot", "golem", "shuriken",
            "updskill" };
        unsigned char skm_rec[0x5c];
        SkillFxEnv fenv;
        const char *op;
        const char *set_spec = NULL;
        int oi, speed = 0, delay = 0, arg = 0, k;
        if (argc < 4) {
            fprintf(stderr, "skmove necesita <op>\n");
            return 2;
        }
        op = argv[3];
        for (oi = 0; oi < (int)(sizeof skm_ops / sizeof skm_ops[0]); oi++)
            if (!strcmp(op, skm_ops[oi]))
                break;
        if (oi == (int)(sizeof skm_ops / sizeof skm_ops[0])) {
            fprintf(stderr, "skmove: op desconocida '%s'\n", op);
            return 2;
        }
        memset(skm_rec, 0, sizeof skm_rec);
        memset(skm_bdt, 0, sizeof skm_bdt);
        memset(skm_cos, 0, sizeof skm_cos);
        memset(skm_sin, 0, sizeof skm_sin);
        memset(skm_rh, 0, sizeof skm_rh);
        memset(skm_del, 0, sizeof skm_del);
        memset(skm_eo, 0, sizeof skm_eo);
        memset(skm_mvh, 0, sizeof skm_mvh);
        memset(skm_t12h, 0, sizeof skm_t12h);
        memset(skm_skdh, 0, sizeof skm_skdh);
        memcpy(skm_bdt, skm_bdt_pre, sizeof skm_bdt_pre);
        *(int *)(skm_rec + 0x2c) = 0x64;
        *(int *)(skm_rec + 0x34) = -1;
        for (int i = 0; i < 4; i++)
            *(int *)(skm_eo + i * 0x2c + 8) = -1;
        for (int i = 0; i < 3; i++)
            skm_units[i * 0x1e0] = (unsigned char)i;
        memset(skm_ucounts, 0, sizeof skm_ucounts);
        memset(skm_uindex, 0, sizeof skm_uindex);
        memset(skm_board, 0, sizeof skm_board);
        skm_board[0x5155] = 20;
        skm_board[0x5156] = 20;
        for (int x = 0; x < 20; x++)
            for (int y = 0; y < 20; y++)
                skm_board[x * 0x33 + y + 0x472c] = 0xff;
        skm_range = 0;
        skm_range2 = 0;
        skm_leader = 0;
        skm_repeat = 1;
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            int hit = 0;
            for (k = 0; k < (int)(sizeof skm_tabs / sizeof skm_tabs[0]);
                 k++) {
                size_t fl = strlen(skm_tabs[k].op);
                if (!strncmp(a, skm_tabs[k].op, fl)) {
                    combo_parse_hex(a + fl, skm_tabs[k].tbl,
                                    skm_tabs[k].len);
                    hit = 1;
                    break;
                }
            }
            if (hit)
                continue;
            if (!strncmp(a, "mvh=", 4)) {
                combo_parse_hex(a + 4, skm_mvh, (int)sizeof skm_mvh);
                mvh_given = 1;
                continue;
            }
            if (!strncmp(a, "t12h=", 5)) {
                combo_parse_hex(a + 5, skm_t12h, (int)sizeof skm_t12h);
                t12h_given = 1;
                continue;
            }
            if (!strncmp(a, "skdh=", 5)) {
                combo_parse_hex(a + 5, skm_skdh, (int)sizeof skm_skdh);
                skdh_given = 1;
                continue;
            }
            if (!strncmp(a, "set=", 4)) {
                set_spec = a + 4;
                continue;
            }
            if (!strncmp(a, "uw=", 3)) {
                /* uw=IDX:OFF:VAL[:W] sobre la unidad IDX del pool. */
                char *e;
                long ui = strtol(a + 3, &e, 0);
                long off = (*e == ':') ? strtol(e + 1, &e, 0) : 0;
                long val = (*e == ':') ? strtol(e + 1, &e, 0) : 0;
                int wide = (*e == ':') ? (int)strtol(e + 1, &e, 0) : 1;
                unsigned char *u = skm_units + ui * 0x1e0 + off;
                if (wide == 4)
                    *(unsigned int *)u = (unsigned int)val;
                else if (wide == 2)
                    *(unsigned short *)u = (unsigned short)val;
                else
                    *u = (unsigned char)val;
                continue;
            }
            if (!strncmp(a, "occ=", 4)) {
                char *e;
                long x = strtol(a + 4, &e, 0);
                long y = (*e == ':') ? strtol(e + 1, &e, 0) : 0;
                long v = (*e == ':') ? strtol(e + 1, 0, 0) : 0;
                skm_board[x * 0x33 + y + 0x472c] = (unsigned char)v;
                continue;
            }
            if (!strncmp(a, "flg=", 4)) {
                char *e;
                long x = strtol(a + 4, &e, 0);
                long y = (*e == ':') ? strtol(e + 1, &e, 0) : 0;
                long v = (*e == ':') ? strtol(e + 1, 0, 0) : 0;
                skm_board[x * 0x33 + y + 0xd] = (unsigned char)v;
                continue;
            }
            if (!strncmp(a, "ucnt=", 5)) {
                char *e;
                long t = strtol(a + 5, &e, 0);
                long n = (*e == ':') ? strtol(e + 1, 0, 0) : 0;
                skm_ucounts[t] = (unsigned char)n;
                continue;
            }
            if (!strncmp(a, "ulst=", 5)) {
                char *e;
                long t = strtol(a + 5, &e, 0);
                int m = 0;
                while (*e == ':') {
                    long v = strtol(e + 1, &e, 0);
                    if (t == 0 || t == 1) {
                        if (m < 0x28)
                            skm_uindex[t * 0x28 + m] = (unsigned int)v;
                    } else if (m < 0x50)
                        skm_uindex[m] = (unsigned int)v;
                    m++;
                }
                continue;
            }
            if (!strncmp(a, "rng2=", 5)) {
                skm_range2 = (int)strtol(a + 5, 0, 0);
                continue;
            }
            if (!strncmp(a, "rng=", 4)) {
                skm_range = (int)strtol(a + 4, 0, 0);
                continue;
            }
            if (!strncmp(a, "ldr=", 4)) {
                skm_leader = (int)strtol(a + 4, 0, 0);
                continue;
            }
            if (!strncmp(a, "n=", 2)) {
                skm_repeat = (int)strtol(a + 2, 0, 0);
                if (skm_repeat < 1)
                    skm_repeat = 1;
                continue;
            }
            if (!strncmp(a, "seed=", 5)) {
                skm48_lcg = (int)strtol(a + 5, 0, 0);
                continue;
            }
            {
                static const char *sflags[] = {
                    "skill=", "dir=", "cnt=", "lim=", "x10=", "y14=",
                    "x18=", "y1c=", "p20=", "p24=", "idx=", "speed=",
                    "delay=", "a=", "unit="
                };
                static const int soffs[] = { 4, -0xc, 0x28, 0x2c, 0x10,
                    0x14, 0x18, 0x1c, 0x20, 0x24, 0x34, 0, 0, 0, 8 };
                int sv, matched = 0;
                for (k = 0; k < (int)(sizeof sflags / sizeof sflags[0]);
                     k++) {
                    size_t fl = strlen(sflags[k]);
                    if (!strncmp(a, sflags[k], fl)) {
                        sv = (int)strtol(a + fl, 0, 0);
                        matched = 1;
                        break;
                    }
                }
                if (!matched) {
                    fprintf(stderr, "flag desconocida '%s'\n", a);
                    return 2;
                }
                if (k <= 10 || k == 14) {
                    if (k == 1)
                        skm_rec[0xc] = (unsigned char)sv;
                    else
                        *(int *)(skm_rec + soffs[k]) = sv;
                } else if (k == 11) {
                    speed = sv;
                } else if (k == 12) {
                    delay = sv;
                } else {
                    arg = sv;
                }
            }
        }
        if (set_spec) {
            char buf[512];
            snprintf(buf, sizeof buf, "%s", set_spec);
            for (char *tok = strtok(buf, ","); tok;
                 tok = strtok(NULL, ",")) {
                char *e;
                long off = strtol(tok, &e, 0);
                long val = 0;
                int wide = 1;
                if (*e == ':')
                    val = strtol(e + 1, &e, 0);
                if (*e == ':')
                    wide = (int)strtol(e + 1, &e, 0);
                if (off >= 0 && off < (long)sizeof skm_rec) {
                    if (wide == 4)
                        *(unsigned int *)(skm_rec + off) =
                            (unsigned int)val;
                    else if (wide == 2)
                        *(unsigned short *)(skm_rec + off) =
                            (unsigned short)val;
                    else
                        skm_rec[off] = (unsigned char)val;
                }
            }
        }
        memset(&fenv, 0, sizeof fenv);
        fenv.boom_dir_tbl = skm_bdt + 16;
        fenv.cos_tbl = skm_cos;
        fenv.sin_tbl = skm_sin;
        fenv.rh_delay_tbl = skm_rh;
        fenv.del_delay_tbl = skm_del;
        fenv.effect_objs = skm_eo;
        if (oi >= 10) {
            memset(&skm_uenv, 0, sizeof skm_uenv);
            skm_uenv.units = skm_units;
            skm_uenv.unit_counts = skm_ucounts;
            skm_uenv.unit_index = (unsigned char *)skm_uindex;
            skm_uenv.field_map = skm_board;
            fenv.pool = &skm_uenv;
            fenv.leader_idx = (unsigned char)skm_leader;
            fenv.range_ptr = &skm_range;
            fenv.range2_ptr = &skm_range2;
            fenv.get_random = skm48_get_random;
        }
        if (oi == 16) {
            /* Tablas reales del binario: MOVING_SKILL_DATA 0xdd00c,
             * tbl0x12 = SKILL_DESC_TABLE 0xd9a66 (filas de 0x12: dur
             * s16 @0, delay s16 @+2, arg u16 @+4) y SKILL_DATA
             * 0xe339e. Los flags mvh=/t12h=/skdh= permiten
             * sobreescribirlas con HEX (el espejo Python lee el ELF
             * o el mismo HEX). */
            fenv.moving_tbl = mvh_given ? skm_mvh : MOVING_SKILL_DATA;
            fenv.tbl0x12 = t12h_given ? skm_t12h : SKILL_DESC_TABLE;
            fenv.skill_data = skdh_given ? skm_skdh : SKILL_DATA;
            fenv.create_skill_effect = skm49_cse;
            fenv.play = skm49_play;
            fenv.set_skill_buff = skm49_sbuff;
            fenv.attack_enemy = skm49_atk;
        }
        for (int rep = 0; rep < skm_repeat; rep++) {
        switch (oi) {
        case 0: skill_update_base_moving_pos(&fenv, skm_rec, speed);
            break;
        case 1:
            skill_update_straight_pause_moving_pos(&fenv, skm_rec,
                                                   delay, speed);
            break;
        case 2:
            skill_update_righthand_rotation_moving_pos(&fenv, skm_rec,
                                                       delay, speed);
            break;
        case 3: skill_update_boomerang_pos(&fenv, skm_rec); break;
        case 4:
            skill_update_meteor_pos(&fenv, skm_rec, delay, speed);
            break;
        case 5: printf("VAL %d\n", skill_math_sin(&fenv, arg)); break;
        case 6: printf("VAL %d\n", skill_math_cos(&fenv, arg)); break;
        case 7: {
            const unsigned char *eo =
                skill_get_effect_object(&fenv, arg);
            printf("EO8 %d\n", eo ? *(const int *)(eo + 8) : -0x400);
            break;
        }
        case 8: skill_free_effect_object(&fenv, arg); break;
        case 9:
            skill_delete_moving_effect_object(&fenv, skm_rec);
            break;
        case 10:
            skill_update_moving_to_enemy_pos(&fenv, skm_rec, delay);
            break;
        case 11:
            skill_update_unit_moving_forward(&fenv, skm_rec, speed);
            break;
        case 12:
            skill_update_chase_enemy_pos(&fenv, skm_rec, speed);
            break;
        case 13:
            skill_update_random_rotation_moving_pos(&fenv, skm_rec,
                                                    delay, speed);
            break;
        case 14:
            skill_update_golem_canon_pos(&fenv, skm_rec, delay);
            break;
        case 15:
            skill_update_shuriken_attak_pos(&fenv, skm_rec, delay,
                                            speed);
            break;
        case 16:
            skill_update_skill(&fenv, skm_rec);
            break;
        }
        if (oi >= 10 && rep + 1 < skm_repeat)
            *(int *)(skm_rec + 0x28) += 1;
        }
        if (oi < 5 || oi >= 8) {
            printf("R dir=%d p10=%d p14=%d p18=%d p1c=%d p20=%d p24=%d "
                   "p28=%d p2c=%d p34=%d\n",
                   skm_rec[0xc], *(int *)(skm_rec + 0x10),
                   *(int *)(skm_rec + 0x14), *(int *)(skm_rec + 0x18),
                   *(int *)(skm_rec + 0x1c), *(int *)(skm_rec + 0x20),
                   *(int *)(skm_rec + 0x24), *(int *)(skm_rec + 0x28),
                   *(int *)(skm_rec + 0x2c), *(int *)(skm_rec + 0x34));
            for (int i = 0; i < 4; i++)
                printf("EO %d w8=%d w24=%d\n", i,
                       *(int *)(skm_eo + i * 0x2c + 8),
                       *(int *)(skm_eo + i * 0x2c + 0x24));
            if (oi == 16)
                for (int i = 0; i < 4; i++)
                    printf("EOS %d c=%d x10=%d x1c=%d x20=%d\n", i,
                           *(int *)(skm_eo + i * 0x2c + 0xc),
                           *(int *)(skm_eo + i * 0x2c + 0x10),
                           *(int *)(skm_eo + i * 0x2c + 0x1c),
                           *(int *)(skm_eo + i * 0x2c + 0x20));
            if (oi >= 10)
                for (int i = 0; i < 3; i++)
                    printf("U %d p92=%d p94=%d\n", i,
                           *(short *)(skm_units + i * 0x1e0 + 0x92),
                           *(short *)(skm_units + i * 0x1e0 + 0x94));
        }
        return 0;
    }
    if (!strcmp(argv[2], "melee")) {
        /* melee <mapId> [att=X:Y] [tgt=X:Y] [mid=N] [n=TICKS] [hp=N]
         * [seed=S] [set=IDX:OFF:VAL[:2],...] [find=0|1|2 src=N]
         * [direct=ATT:TGT[:N]] [hit=N] [kill=N] — normalHitUnit @0x61634
         * end-to-end (nucleo melee M2a). Unidades: pool 0 = heroe lider
         * (charIdx 0, tile 10,10), pool 1 = atacante party (charIdx 6,
         * att), pool 2 = enemigo (mid, tgt, hp override). n = ticks via
         * commonAct (status 2 -> hitSwordAttack); direct llama
         * normalHitUnit a pelo; find busca objetivo como
         * setUnitAttackDirection; hit/kill llaman addHit/addKill. */
        int att_x = 12, att_y = 10, tgt_x = 14, tgt_y = 10;
        int mid = 188, ticks = 1, hp_ov = -1, find = -1;
        int direct_att = -1, direct_tgt = -1, direct_n = 0;
        int hits = 0, kills = 0, src = 1;
        const char *set_spec = NULL;
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "att=", 4))
                attack_parse_xy(a + 4, &att_x, &att_y);
            else if (!strncmp(a, "tgt=", 4))
                attack_parse_xy(a + 4, &tgt_x, &tgt_y);
            else if (!strncmp(a, "mid=", 4))
                mid = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "n=", 2))
                ticks = atoi(a + 2);
            else if (!strncmp(a, "hp=", 3))
                hp_ov = atoi(a + 3);
            else if (!strncmp(a, "seed=", 5))
                attack_lcg_state = (unsigned)strtoul(a + 5, 0, 0);
            else if (!strncmp(a, "set=", 4))
                set_spec = a + 4;
            else if (!strncmp(a, "find=", 5))
                find = atoi(a + 5);
            else if (!strncmp(a, "src=", 4))
                src = atoi(a + 4);
            else if (!strncmp(a, "direct=", 7)) {
                char *e;
                direct_att = (int)strtol(a + 7, &e, 0);
                direct_tgt = -1;
                direct_n = 1;
                if (*e == ':') {
                    direct_tgt = (int)strtol(e + 1, &e, 0);
                    if (*e == ':')
                        direct_n = atoi(e + 1);
                }
            }
            else if (!strncmp(a, "hit=", 4))
                hits = atoi(a + 4);
            else if (!strncmp(a, "kill=", 5))
                kills = atoi(a + 5);
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        char path[256];
        int map_id = atoi(argv[3]);
        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, map_id);
        GameMap *m = map_load_file(path, root);
        if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }

        static uint8_t atk_board[0x5200];
        memset(atk_board, 0, sizeof atk_board);
        atk_board[0x5155] = (unsigned char)m->w;
        atk_board[0x5156] = (unsigned char)m->h;
        *(unsigned short *)(atk_board + 0x5158) = (unsigned short)(m->w * 0x12);
        *(unsigned short *)(atk_board + 0x515a) = (unsigned short)(m->h * 0x12);
        for (int x = 0; x < m->w; x++)
            for (int y = 0; y < m->h; y++) {
                atk_board[x * 0x33 + y + 0xd] = (m->flags[x * m->h + y] != 0);
                atk_board[x * 0x33 + y + 0x472c] = 0xff;
            }

        static unsigned char atk_units[0x28 * 0x1e0];
        static unsigned char atk_counts[4];
        static unsigned char atk_index[0x1e0];
        static unsigned short atk_spawn_monster_count;
        static unsigned char *atk_spawn_unit_out;
        static unsigned short atk_party_globals[MYSTAT_N_PARTY_GLOBALS];
        static unsigned char atk_hardcore_mode;
        static unsigned char atk_dungeon_play[4];
        static short atk_current_field_map, atk_next_field_map;
        static unsigned char atk_tmp_element;
        move_cli_menv.reset_my_stat = hook_reset_my_stat;
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            move_cli_menv.party_globals[i] = &atk_party_globals[i];
        move_cli_menv.dungeon_play = atk_dungeon_play;
        move_cli_menv.hardcore_mode = &atk_hardcore_mode;
        move_cli_menv.current_field_map = &atk_current_field_map;
        move_cli_menv.next_field_map = &atk_next_field_map;
        move_cli_menv.tmp_element = &atk_tmp_element;

        UnitPoolEnv atk_pool;
        memset(&atk_pool, 0, sizeof atk_pool);
        atk_pool.unit_counts = atk_counts;
        atk_pool.unit_index = atk_index;
        atk_pool.units = atk_units;
        atk_pool.max_enemy_spawn = &move_cli_max_enemy_spawn;
        atk_pool.field_map = atk_board;
        atk_pool.spawn_unit_out = &atk_spawn_unit_out;
        atk_pool.spawn_monster_count_out = &atk_spawn_monster_count;
        atk_pool.status_hooks = &unitstat_hooks;
        atk_pool.pause_byte = &unitpool_pause_byte;
        atk_pool.set_my_stat = move_cli_set_my_stat;

        memset(atk_units, 0, sizeof atk_units);
        memset(atk_counts, 0, sizeof atk_counts);
        memset(atk_index, 0, sizeof atk_index);

        unsigned char *uh = unitpool_add_new_unit(&atk_pool, 0, 0);
        if (!uh) { fprintf(stderr, "pool agotado\n"); return 1; }
        uh[0] = (unsigned char)((uh - atk_units) / 0x1e0);
        unitpool_drop_unit(&atk_pool, 10, 10, uh[0], 1);
        unsigned char *att = unitpool_add_new_unit(&atk_pool, 6, 0);
        if (!att) { fprintf(stderr, "pool agotado\n"); return 1; }
        att[0] = (unsigned char)((att - atk_units) / 0x1e0);
        unitpool_drop_unit(&atk_pool, (unsigned)att_x, (unsigned)att_y,
                           att[0], 1);
        unsigned char *tgt = unitpool_add_new_unit(&atk_pool, mid, 1);
        if (!tgt) { fprintf(stderr, "pool agotado\n"); return 1; }
        tgt[0] = (unsigned char)((tgt - atk_units) / 0x1e0);
        unitpool_drop_unit(&atk_pool, (unsigned)tgt_x, (unsigned)tgt_y,
                           tgt[0], 1);
        if (hp_ov >= 0) {
            *(int *)(tgt + 0x1c) = hp_ov;
            *(int *)(tgt + 0x20) = hp_ov;
        }

        CombatEnv cenv;
        memset(&cenv, 0, sizeof cenv);
        cenv.pool = &atk_pool;
        cenv.leader_idx = 0;
        cenv.weapon_combo_short = -1;
        cenv.stat_pair_mode = 0;
        cenv.combo_hero_idx = 0;
        cenv.kill_streak = 1;
        cenv.char_data = CHAR_DATA;
        cenv.rand_less = attack_rng;
        cenv.set_damage_print = attack_print;
        cenv.put_event = attack_put_event;
        cenv.set_status = attack_set_status;

        if (set_spec)
            attack_apply_set(atk_units, set_spec);

        unsigned char *found = NULL;
        if (find == 2) {
            /* searchCloseTarget @0x5bb3c: src= 0 lider, 1 atacante, 2 enemigo. */
            const unsigned char *sunit =
                src == 0 ? uh : (src == 2 ? tgt : att);
            found = combat_search_close_target(&cenv, sunit);
            printf("FOUND %d\n", found ? found[0] : -1);
            ticks = 0;
        } else if (find >= 0) {
            if (find == 0) {
                int x = *(const short *)(att + 0x92);
                int y = *(const short *)(att + 0x94);
                int w = 0x36, h = 0x48;
                combat_set_hit_new_pos(&x, &y, &w, &h, att[0x97]);
                found = combat_search_close_target_inside_range(
                    &cenv, att, x, y, w, h, 0);
            } else {
                int rng = *(const short *)(att + 0x18);
                found = combat_search_close_target_inside_range(
                    &cenv, att, *(const short *)(att + 0x92),
                    *(const short *)(att + 0x94), rng, rng, 1);
            }
            if (found) {
                int fidx = found[0];
                *(unsigned short *)(att + 0xa0) = 1;
                *(unsigned short *)(att + 0xa2) = (unsigned short)fidx;
                printf("FOUND %d\n", fidx);
                if (find == 1)
                    printf("DIR %d\n",
                           combat_get_target_direction_u(att, found));
            } else {
                printf("FOUND -1\n");
            }
        } else {
            *(unsigned short *)(att + 0xa0) = 1;
            *(unsigned short *)(att + 0xa2) = 2;
        }

        if (direct_n <= 0) {
            for (int t = 0; t < ticks; t++) {
                if (tgt[0x96] == 4)
                    break;
                int hp_before = *(const int *)(tgt + 0x1c);
                attack_set_status(NULL, att, 2);
                combat_action_attack_common_act(&cenv, att);
                int hp_now = *(const int *)(tgt + 0x1c);
                if (hp_now != hp_before)
                    printf("HIT %d -> %d hp %d\n", att[0], tgt[0], hp_now);
            }
        } else {
            for (int t = 0; t < direct_n; t++) {
                unsigned char *da = atk_units + (size_t)direct_att * 0x1e0;
                unsigned char *dt = atk_units + (size_t)direct_tgt * 0x1e0;
                int hp_before = *(const int *)(dt + 0x1c);
                combat_normal_hit_unit(&cenv, da, dt);
                int hp_now = *(const int *)(dt + 0x1c);
                if (hp_now != hp_before)
                    printf("HIT %d -> %d hp %d\n", direct_att,
                           direct_tgt, hp_now);
            }
        }

        for (int i = 0; i < hits; i++)
            combat_add_hit(&cenv);
        for (int i = 0; i < kills; i++)
            combat_add_kill(&cenv);

        for (int i = 0; i < 0x28; i++) {
            const unsigned char *u = atk_units + i * 0x1e0;
            if (u[0xd8] == 0)
                continue;
            printf("HP %d %d %d %d\n", i, *(const int *)(u + 0x1c),
                   *(const int *)(u + 0x20), u[0x96]);
        }
        printf("COMBO %d\n", cenv.combo_counter);
        printf("KILLSTREAK %d\n", cenv.kill_streak);
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "combo")) {
        /* combo <fn> [k=v ...] — harness del golden M2b unidad 1 (combo de
         * arma del lider): setCombo @0x5b76c, resetCombo @0x5b980,
         * updateCombo @0x5be14, checkSpecialComboKey @0x5b87c,
         * moveMapSword @0x6a1c0, moveMapP @0x6a12c, checkPositionMoveO
         * @0x33728 y rama lider de ACTION_ATTACK_commonAct @0x64070.
         * Board estatico 32x32 todo transitable (occ 0xff), pool con un
         * lider (charIdx 0, tile 10,10, a6=0). Setters k=v de los campos
         * M2b del CombatEnv; tablas en hex (tblA= tblB= tblC= tblD=
         * herotbl= acttbl= dirtbl=); wall=X:Y pone flag de colision,
         * occ=X:Y:I ocupa la celda con la unidad I. fns: setcombo reset
         * special update commonact movemap movep checkpos. */
        static uint8_t cb_board[0x5200];
        static unsigned char cb_units[0x28 * 0x1e0];
        static unsigned char cb_counts[4];
        static unsigned char cb_index[0x1e0];
        static unsigned short cb_spawn_monster_count;
        static unsigned char *cb_spawn_unit_out;
        static unsigned char cb_tbl_a[0x40], cb_tbl_b[0x200];
        static unsigned char cb_tbl_c[0x20], cb_tbl_d[0x200];
        static unsigned char cb_hero_tbl[8], cb_act_tbl[0x400];
        static unsigned char cb_dir_tbl[0x20];
        static unsigned char cb_hit_tbl[0x400];
        static unsigned char cb_cae_a[0x19 * 0x29], cb_cae_c[0x19 * 0x29];
        static unsigned char cb_cae_b[0x19 * 0x52];
        static unsigned char cb_t12[0x40 * 0x12];
        static unsigned char cb_area0[0x200], cb_area1[0x200];
        static unsigned char cb_area2[0x200], cb_area3[0x200];
        static unsigned char cb_area4[0x200];
        static unsigned short cb_party_globals[MYSTAT_N_PARTY_GLOBALS];
        static unsigned char cb_hardcore_mode;
        static unsigned char cb_dungeon_play[4];
        static short cb_current_field_map, cb_next_field_map;
        static unsigned char cb_tmp_element;
        move_cli_menv.reset_my_stat = hook_reset_my_stat;
        for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
            move_cli_menv.party_globals[i] = &cb_party_globals[i];
        move_cli_menv.dungeon_play = cb_dungeon_play;
        move_cli_menv.hardcore_mode = &cb_hardcore_mode;
        move_cli_menv.current_field_map = &cb_current_field_map;
        move_cli_menv.next_field_map = &cb_next_field_map;
        move_cli_menv.tmp_element = &cb_tmp_element;
        const char *fn = argc > 3 ? argv[3] : "";
        int ticks = 1, mv_dir = 0, mv_step = 0, mv_dx = 0, mv_dy = 0;
        int chk_tx = 0, chk_ty = 0, chk_idx = 0, chk_flag5 = 0;
        int chk_occ = 0;
        int area_x = 0, area_y = 0, area_w = 0, area_h = 0;
        int area_fly = 0, area_skill = -1;
        int area_uidx = 0, area_dir = 0;
        int e_dx = 0, e_dy = 0, e_mode = 0, e_x = 0, e_y = 0, e_dir = 0;
        int e_pw = 0, e_ph = 0, e_chase = 0;
        int cae_row = 0, cae_match = 0;
        int rds_count = 0, rds_pos = 0, rds_buflen = 0;
        unsigned char cb_rds_buf[32];
        int g_cap = 0;
        unsigned char cb_gadl_buf[32];
        int csize = 0, cscale = 0;
        int sdir = 0;
        int i_max = 0, i_id = 0;
        static unsigned char cb_icpi_buf[0x6a * 8];
        static int cb_rmm_money;
        int iws_id = 0;
        int g_idx = 0, g_flag = 0;
        int ipu_idx = 0;
        int rmm_mon = 0, rmm_amt = 0, rmm_flg = 0;
        int ui_x = 0, ui_y = 0, ui_w = 0, ui_h = 0;
        int ub_x = 0, ub_w = 0, ub_h = 0, ub_a5 = 0, ub_a6 = 0;
        int pt_lo = 0, pt_hi = 0, pt0_lo = 0, pt0_hi = 0;
        int gsa_val = 0, gsct_val = 0;
        int ni_val = 0, nlc_val = 0;
        int stp_val = 0;
        const char *slt_val = "";
        int slg_val = 0, ssel_val = 0;
        int sdiy_val = 0, sdiy2_val = 0;
        int gisi_val = 0, sbidx_val = 0;
        static Shop cb_gisi_shop;
        static int cb_sbidx_g;
        static int cb_ni_g, cb_nlc_g;
        static int cb_logo_g, cb_sel_g;
        static int cb_sdiy_g, cb_sdiy2_g;
        static int32_t cb_ppt_rec[2];
        static InGameMenu cb_sbm_menu;
        int ukind = 0, uskill = 0, suk_set = 0;
        static unsigned char cb_sutbl[0x62 * 0x1a];
        int e_range = 0, eua_len = 0;
        short cb_eumapid = 0;
        unsigned char cb_eumap[0x30];
        int cb_eai_boss = -1;
        memset(cb_board, 0, sizeof cb_board);
        memset(cb_units, 0, sizeof cb_units);
        memset(cb_counts, 0, sizeof cb_counts);
        memset(cb_index, 0, sizeof cb_index);
        memset(cb_tbl_a, 0, sizeof cb_tbl_a);
        memset(cb_tbl_b, 0, sizeof cb_tbl_b);
        memset(cb_tbl_c, 0, sizeof cb_tbl_c);
        memset(cb_tbl_d, 0, sizeof cb_tbl_d);
        memset(cb_hero_tbl, 0, sizeof cb_hero_tbl);
        memset(cb_act_tbl, 0, sizeof cb_act_tbl);
        memset(cb_dir_tbl, 0, sizeof cb_dir_tbl);
        memset(cb_hit_tbl, 0, sizeof cb_hit_tbl);
        memset(cb_cae_a, 0, sizeof cb_cae_a);
        memset(cb_cae_b, 0, sizeof cb_cae_b);
        memset(cb_cae_c, 0, sizeof cb_cae_c);
        memset(cb_t12, 0, sizeof cb_t12);
        memset(cb_area0, 0, sizeof cb_area0);
        memset(cb_area1, 0, sizeof cb_area1);
        memset(cb_area2, 0, sizeof cb_area2);
        memset(cb_area3, 0, sizeof cb_area3);
        memset(cb_area4, 0, sizeof cb_area4);
        cb_board[0x5155] = 32;
        cb_board[0x5156] = 32;
        for (int x = 0; x < 32; x++)
            for (int y = 0; y < 32; y++)
                cb_board[x * 0x33 + y + 0x472c] = 0xff;

        UnitPoolEnv cb_pool;
        memset(&cb_pool, 0, sizeof cb_pool);
        cb_pool.unit_counts = cb_counts;
        cb_pool.unit_index = cb_index;
        cb_pool.units = cb_units;
        cb_pool.max_enemy_spawn = &move_cli_max_enemy_spawn;
        cb_pool.field_map = cb_board;
        cb_pool.spawn_unit_out = &cb_spawn_unit_out;
        cb_pool.spawn_monster_count_out = &cb_spawn_monster_count;
        cb_pool.status_hooks = &unitstat_hooks;
        cb_pool.pause_byte = &unitpool_pause_byte;
        cb_pool.set_my_stat = move_cli_set_my_stat;

        unsigned char *leader = unitpool_add_new_unit(&cb_pool, 0, 0);
        if (!leader) { fprintf(stderr, "pool agotado\n"); return 1; }
        leader[0] = (unsigned char)((leader - cb_units) / 0x1e0);
        unitpool_drop_unit(&cb_pool, 10, 10, leader[0], 1);

        CombatEnv cenv;
        memset(&cenv, 0, sizeof cenv);
        cenv.pool = &cb_pool;
        cenv.leader_idx = 0;
        cenv.leader_unit = leader;
        cenv.weapon_combo_short = -1;
        cenv.combo_hero_idx = 0;
        cenv.combo_tbl_a = cb_tbl_a;
        cenv.combo_tbl_b = cb_tbl_b;
        cenv.combo_tbl_c = cb_tbl_c;
        cenv.combo_tbl_d = cb_tbl_d;
        cenv.combo_hero_tbl = cb_hero_tbl;
        cenv.combo_action_tbl = cb_act_tbl;
        cenv.combo_hit_tbl = cb_hit_tbl;
        cenv.attack_effect_tbl = cb_cae_a;
        cenv.attack_effect_id_tbl = cb_cae_b;
        cenv.attack_effect_kind_tbl = cb_cae_c;
        cenv.skill_tbl0x12 = cb_t12;
        cenv.create_effect_object = combo_cli_ceo;
        cenv.combo_area_tbl[0] = cb_area0;
        cenv.combo_area_tbl[1] = cb_area1;
        cenv.combo_area_tbl[2] = cb_area2;
        cenv.combo_area_tbl[3] = cb_area3;
        cenv.combo_area_tbl[4] = cb_area4;
        cenv.dir_tbl = cb_dir_tbl;
        cenv.set_shake = combo_cli_shake;
        cenv.fly_to_the_moon = combo_cli_fly;
        cenv.shoot_grenade = combo_cli_grenade;
        cenv.play_sound = combo_cli_sound;
        cenv.col_map_base = cb_board;
        cenv.char_data = CHAR_DATA;
        cenv.rand_less = attack_rng;
        cenv.set_damage_print = attack_print;
        cenv.put_event = attack_put_event;
        cenv.set_status = attack_set_status;

        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "tblA=", 5))
                combo_parse_hex(a + 5, cb_tbl_a, (int)sizeof cb_tbl_a);
            else if (!strncmp(a, "tblB=", 5))
                combo_parse_hex(a + 5, cb_tbl_b, (int)sizeof cb_tbl_b);
            else if (!strncmp(a, "tblC=", 5))
                combo_parse_hex(a + 5, cb_tbl_c, (int)sizeof cb_tbl_c);
            else if (!strncmp(a, "tblD=", 5))
                combo_parse_hex(a + 5, cb_tbl_d, (int)sizeof cb_tbl_d);
            else if (!strncmp(a, "herotbl=", 8))
                combo_parse_hex(a + 8, cb_hero_tbl, (int)sizeof cb_hero_tbl);
            else if (!strncmp(a, "acttbl=", 7))
                combo_parse_hex(a + 7, cb_act_tbl, (int)sizeof cb_act_tbl);
            else if (!strncmp(a, "dirtbl=", 7))
                combo_parse_hex(a + 7, cb_dir_tbl, (int)sizeof cb_dir_tbl);
            else if (!strncmp(a, "hit=", 4))
                combo_parse_hex(a + 4, cb_hit_tbl, (int)sizeof cb_hit_tbl);
            else if (!strncmp(a, "caeA=", 5))
                combo_parse_hex(a + 5, cb_cae_a, (int)sizeof cb_cae_a);
            else if (!strncmp(a, "caeB=", 5))
                combo_parse_hex(a + 5, cb_cae_b, (int)sizeof cb_cae_b);
            else if (!strncmp(a, "caeC=", 5))
                combo_parse_hex(a + 5, cb_cae_c, (int)sizeof cb_cae_c);
            else if (!strncmp(a, "t12=", 4))
                combo_parse_hex(a + 4, cb_t12, (int)sizeof cb_t12);
            else if (!strncmp(a, "auidx=", 6))
                area_uidx = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "adir=", 5))
                area_dir = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "edx=", 4))
                e_dx = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "edy=", 4))
                e_dy = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "emode=", 6))
                e_mode = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "ex=", 3))
                e_x = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "ey=", 3))
                e_y = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "edir=", 5))
                e_dir = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "epw=", 4))
                e_pw = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "eph=", 4))
                e_ph = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "echase=", 7))
                e_chase = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "rcnt=", 5))
                rds_count = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "rpos=", 5))
                rds_pos = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "rbuf=", 5))
                rds_buflen = combo_parse_hex(a + 5, cb_rds_buf,
                                             (int)sizeof cb_rds_buf);
            else if (!strncmp(a, "gcap=", 5))
                g_cap = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "gbuf=", 5))
                combo_parse_hex(a + 5, cb_gadl_buf,
                                (int)sizeof cb_gadl_buf);
            else if (!strncmp(a, "csize=", 6))
                csize = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "cscale=", 7))
                cscale = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "sdir=", 5))
                sdir = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "iinv=", 5))
                combo_parse_hex(a + 5, cb_icpi_buf,
                                (int)sizeof cb_icpi_buf);
            else if (!strncmp(a, "irec=", 5)) {
                /* irec=<idx>:<hex> - escribe un record de 0x6a en el
                 * slot idx del buffer icpi (hex pad con 0). */
                const char *p = strchr(a + 5, ':');
                if (p) {
                    long ri = strtol(a + 5, 0, 0);
                    if (ri >= 0 &&
                        ri < (long)(sizeof cb_icpi_buf / 0x6a))
                        combo_parse_hex(p + 1,
                                        cb_icpi_buf + ri * 0x6a, 0x6a);
                }
            }
            else if (!strncmp(a, "imax=", 5))
                i_max = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "iid=", 4))
                i_id = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "iwsid=", 6))
                iws_id = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "gidx=", 5))
                g_idx = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "gflag=", 6))
                g_flag = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "gtab=", 5))
                combo_parse_hex(a + 5, (unsigned char *)question_sort_tab,
                                (int)sizeof question_sort_tab);
            else if (!strncmp(a, "ipuidx=", 7))
                ipu_idx = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "rmmmon=", 7))
                rmm_mon = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "rmmamt=", 7))
                rmm_amt = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "rmmflg=", 7))
                rmm_flg = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "uix=", 4))
                ui_x = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "uiy=", 4))
                ui_y = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "uiw=", 4))
                ui_w = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "uih=", 4))
                ui_h = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "ubx=", 4))
                ub_x = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "ubw=", 4))
                ub_w = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "ubh=", 4))
                ub_h = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "uba5=", 5))
                ub_a5 = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "uba6=", 5))
                ub_a6 = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "ptlo=", 5))
                pt_lo = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "pthi=", 5))
                pt_hi = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "pt0lo=", 6))
                pt0_lo = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "pt0hi=", 6))
                pt0_hi = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "gsaval=", 7))
                gsa_val = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "gsctv=", 6))
                gsct_val = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "nival=", 6))
                ni_val = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "nlcv=", 5))
                nlc_val = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "sltv=", 5))
                slt_val = a + 5;
            else if (!strncmp(a, "stpv=", 5))
                stp_val = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "slgv=", 5))
                slg_val = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "sselv=", 6))
                ssel_val = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "sdiy2v=", 7))
                sdiy2_val = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "sdiyv=", 6))
                sdiy_val = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "gisiv=", 6))
                gisi_val = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "sbidxv=", 7))
                sbidx_val = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "ukind=", 6))
                ukind = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "usk=", 4))
                uskill = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "suk=", 4)) {
                /* suk=<k0>,<k1>,... - kinds (short @+4) de skill_use_tbl
                 * (0x62 filas de 0x1a); el resto de cada fila queda a 0. */
                const char *p = a + 4;
                for (int i = 0; i < 0x62 && *p; i++) {
                    *(short *)(cb_sutbl + i * 0x1a + 4) =
                        (short)strtol(p, (char **)&p, 0);
                    if (*p == ',')
                        p++;
                }
                suk_set = 1;
            }
            else if (!strncmp(a, "eurange=", 8))
                e_range = (int)strtol(a + 8, 0, 0);
            else if (!strncmp(a, "eualen=", 7))
                eua_len = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "eumapid=", 8))
                cb_eumapid = (short)strtol(a + 8, 0, 0);
            else if (!strncmp(a, "eumap=", 6))
                combo_parse_hex(a + 6, cb_eumap, (int)sizeof cb_eumap);
            else if (!strncmp(a, "elcg=", 5))
                skm48_lcg = (int)strtoul(a + 5, 0, 0);
            else if (!strncmp(a, "crow=", 5))
                cae_row = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "cmatch=", 7))
                cae_match = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "area0=", 6))
                combo_parse_hex(a + 6, cb_area0, (int)sizeof cb_area0);
            else if (!strncmp(a, "area1=", 6))
                combo_parse_hex(a + 6, cb_area1, (int)sizeof cb_area1);
            else if (!strncmp(a, "area2=", 6))
                combo_parse_hex(a + 6, cb_area2, (int)sizeof cb_area2);
            else if (!strncmp(a, "area3=", 6))
                combo_parse_hex(a + 6, cb_area3, (int)sizeof cb_area3);
            else if (!strncmp(a, "area4=", 6))
                combo_parse_hex(a + 6, cb_area4, (int)sizeof cb_area4);
            else if (!strncmp(a, "wall=", 5) || !strncmp(a, "occ=", 4)) {
                int is_occ = (a[3] == '=');
                const char *p = a + (is_occ ? 4 : 5);
                int wx = (int)strtol(p, (char **)&p, 0);
                int wy = 0, wi = 0;
                if (*p == ':')
                    wy = (int)strtol(p + 1, (char **)&p, 0);
                if (*p == ':')
                    wi = (int)strtol(p + 1, (char **)&p, 0);
                if (wx >= 0 && wx < 32 && wy >= 0 && wy < 32) {
                    if (is_occ) {
                        cb_board[wx * 0x33 + wy + 0x472c] =
                            (unsigned char)wi;
                        chk_occ = wi;
                    }
                    else
                        cb_board[wx * 0x33 + wy + 0xd] = 1;
                }
            }
            else if (!strncmp(a, "n=", 2))
                ticks = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "hero=", 5))
                cenv.combo_hero_idx = (signed char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "cidx=", 5))
                cenv.combo_idx = (unsigned char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "wcs=", 4))
                cenv.weapon_combo_short = (short)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "state=", 6))
                cenv.combo_state_byte = (unsigned char)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "state2=", 7))
                cenv.combo_state2_byte = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "gate6c=", 7))
                cenv.combo_gate_89a6c = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "delay=", 6))
                cenv.combo_delay_byte = (unsigned char)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "next=", 5))
                cenv.combo_next_type_byte =
                    (unsigned char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "flag64=", 7))
                cenv.combo_flag_89a64 = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "flag60=", 7))
                cenv.combo_flag_89a60 = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "special=", 8))
                cenv.combo_special_gate =
                    (unsigned char)strtol(a + 8, 0, 0);
            else if (!strncmp(a, "keygate=", 8))
                cenv.combo_key_gate = (signed char)strtol(a + 8, 0, 0);
            else if (!strncmp(a, "want=", 5))
                cenv.combo_want_dir = (signed char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "hero2=", 6))
                cenv.combo_hero2 = (signed char)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "cursor=", 7))
                cenv.combo_cursor = (unsigned char)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "qbyte=", 6))
                cenv.sword_queue_byte = (unsigned char)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "ac=", 3))
                *(short *)(leader + 0xac) = (short)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "dir=", 4)) {
                leader[0x97] = (unsigned char)strtol(a + 4, 0, 0);
                mv_dir = (int)leader[0x97];
            }
            else if (!strncmp(a, "px=", 3))
                *(short *)(leader + 0x92) = (short)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "py=", 3))
                *(short *)(leader + 0x94) = (short)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "a6=", 3))
                *(short *)(leader + 0xa6) = (short)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "oa6=", 4))
                *(short *)(cb_units + (size_t)chk_occ * 0x1e0 + 0xa6) =
                    (short)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "traceflag=", 10))
                cenv.sword_trace_flag =
                    (unsigned char)strtol(a + 10, 0, 0);
            else if (!strncmp(a, "tracecnt=", 9))
                cenv.sword_trace_cnt = (unsigned char)strtol(a + 9, 0, 0);
            else if (!strncmp(a, "tracedir=", 9))
                cenv.sword_trace_dir = (signed char)strtol(a + 9, 0, 0);
            else if (!strncmp(a, "step=", 5))
                mv_step = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "dx=", 3))
                mv_dx = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "dy=", 3))
                mv_dy = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "tx=", 3))
                chk_tx = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "ty=", 3))
                chk_ty = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "idx=", 4))
                chk_idx = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "flag5=", 6))
                chk_flag5 = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "gate=", 5))
                cenv.attack_dir_gate = (unsigned char)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "uc=", 3))
                sscanf(a + 3, "%hhu:%hhu", &cb_counts[0], &cb_counts[1]);
            else if (!strncmp(a, "ui=", 3)) {
                /* ui=<entry>:<poolidx> - entrada de unitIndex (0..0x27
                 * nuestros, 0x28..0x4f enemigos); como skmove ui=. */
                int ue = (int)strtol(a + 3, (char **)&a, 0);
                int uv = 0;
                if (*a == ':')
                    uv = (int)strtol(a + 1, 0, 0);
                if (ue >= 0 && ue < 0x50)
                    *(unsigned int *)(cb_index + (size_t)ue * 4) =
                        (unsigned)uv;
            }
            else if (!strncmp(a, "ax=", 3))
                area_x = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "ay=", 3))
                area_y = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "aw=", 3))
                area_w = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "ah=", 3))
                area_h = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "afly=", 5))
                area_fly = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "askill=", 7))
                area_skill = (int)strtol(a + 7, 0, 0);
            else if (!strncmp(a, "u=", 2)) {
                /* u=<idx>:<off>:<val>[:w] - escribe en el record 0x1e0
                 * (byte, o word LE con w=2). */
                int uu = (int)strtol(a + 2, (char **)&a, 0);
                int uo = 0, uval = 0, uw = 1;
                if (*a == ':')
                    uo = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':')
                    uval = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':')
                    uw = (int)strtol(a + 1, 0, 0);
                if (uu >= 0 && uu < 0x28 && uo >= 0 && uo < 0x1e0) {
                    unsigned char *up = cb_units + (size_t)uu * 0x1e0;
                    if (uw == 2)
                        *(short *)(up + uo) = (short)uval;
                    else
                        up[uo] = (unsigned char)uval;
                }
            }
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }

        if (!strcmp(fn, "setcombo")) {
            combat_set_combo(&cenv);
        } else if (!strcmp(fn, "reset")) {
            combat_reset_combo(&cenv);
        } else if (!strcmp(fn, "special")) {
            combat_check_special_combo_key(&cenv);
        } else if (!strcmp(fn, "update")) {
            for (int t = 0; t < ticks; t++)
                combat_update_combo(&cenv);
        } else if (!strcmp(fn, "commonact")) {
            combat_action_attack_common_act(&cenv, leader);
        } else if (!strcmp(fn, "movemap")) {
            combat_move_map_sword(&cenv, leader, mv_dir, mv_step);
        } else if (!strcmp(fn, "movep")) {
            printf("MOVED %d\n", combat_move_map_p(&cenv, leader, mv_dx,
                                                   mv_dy,
                                                   (unsigned char)chk_flag5));
        } else if (!strcmp(fn, "checkpos")) {
            printf("CHECKPOS %d\n",
                   combat_check_position_move_o(&cenv, chk_tx, chk_ty,
                                                chk_idx,
                                                (unsigned char)chk_flag5));
        } else if (!strcmp(fn, "hitweapon")) {
            combat_hit_weapon_attack(&cenv);
        } else if (!strcmp(fn, "swa")) {
            /* swa: searchSwordUnitAttack @0x5bef0 (Fase 0, golden u56). */
            combat_search_sword_unit_attack(&cenv, leader);
        } else if (!strcmp(fn, "cae")) {
            /* cae: createAttackEffect @0x32fec (Fase 0, golden u58). */
            combat_create_attack_effect(&cenv, leader, cae_row, cae_match);
        } else if (!strcmp(fn, "aer")) {
            /* aer: attackEnemyInRect @0x632e0 (Fase 0, golden u57). */
            combat_attack_enemy_in_rect(&cenv, NULL, leader, area_x,
                                        area_y, area_w, area_h, area_fly,
                                        area_skill);
        } else if (!strcmp(fn, "aec")) {
            /* aec: attackEnemyInCircle @0x631bc (Fase 0, golden u57). */
            combat_attack_enemy_in_circle(&cenv, NULL, leader, area_x,
                                          area_y, area_w, area_fly,
                                          area_skill);
        } else if (!strcmp(fn, "aeu")) {
            /* aeu: attackEnemyUsingSkill @0x67418 (Fase 0, golden u60).
             * req: +4 skill, +8 idx del pool, +0xc dir, +0x20 px, +0x24 py. */
            unsigned char req[0x28];
            memset(req, 0, sizeof req);
            *(int *)(req + 4) = area_skill;
            *(int *)(req + 8) = area_uidx;
            req[0xc] = (unsigned char)area_dir;
            *(int *)(req + 0x20) = area_x;
            *(int *)(req + 0x24) = area_y;
            combat_attack_enemy_using_skill(&cenv, NULL, req);
        } else if (!strcmp(fn, "etd")) {
            /* etd: getTargetDirection1 @0x70dd2 (golden u64). */
            printf("ETD %d\n", enemyai_get_target_direction1(e_dx, e_dy));
        } else if (!strcmp(fn, "esnt")) {
            /* esnt: setNewTarget @0x6a870 (golden u64). */
            enemyai_set_new_target(leader, e_mode, e_x, e_y, e_dir);
            printf("SNT %d %d %d %d %d\n",
                   *(const short *)(leader + 0xa0),
                   *(const short *)(leader + 0xa2),
                   *(const short *)(leader + 0xa4),
                   leader[0x97], *(const short *)(leader + 0xb4));
        } else if (!strcmp(fn, "ewall")) {
            /* ewall: getWallDirection @0x69a74 (golden u64). */
            EnemyAIEnv eenv;
            memset(&eenv, 0, sizeof eenv);
            eenv.pool = &cb_pool;
            eenv.rand_less = skm48_get_random;
            printf("EW %d\n", enemyai_get_wall_direction(&eenv, leader));
        } else if (!strcmp(fn, "efm")) {
            /* efm: setNewFreeMove @0x59370 (golden u64). */
            EnemyAIEnv eenv;
            memset(&eenv, 0, sizeof eenv);
            eenv.pool = &cb_pool;
            eenv.rand_less = skm48_get_random;
            *(short *)(cb_board + 0x5158) = (short)e_pw;
            *(short *)(cb_board + 0x515a) = (short)e_ph;
            int efm_r = enemyai_set_new_free_move(&eenv, leader);
            printf("EFM %d %d %d\n", efm_r,
                   *(const short *)(leader + 0xa2),
                   *(const short *)(leader + 0xa4));
        } else if (!strcmp(fn, "mft")) {
            /* mft: moveFieldUnitToTarget @0x6a2b4 (golden u70). El estado
             * del lider (modo 0xa0, target 0xa2/0xa4, slide 0xb4..0xb7,
             * dir 0x97, speed 0x83) llega via u=; el target de modo 1 es
             * la unidad uw idx dado. */
            EnemyAIEnv eenv;
            memset(&eenv, 0, sizeof eenv);
            eenv.pool = &cb_pool;
            eenv.rand_less = skm48_get_random;
            enemyai_move_field_unit_to_target(&eenv, leader, e_chase);
            printf("MFT %d %d %d %d %d %d %d\n",
                   *(const short *)(leader + 0x92),
                   *(const short *)(leader + 0x94),
                   leader[0x97],
                   *(const short *)(leader + 0xb4),
                   leader[0xb5], leader[0xb6], leader[0xb7]);
        } else if (!strcmp(fn, "rdstr")) {
            /* rdstr: readDataString @0x59c60 (golden u71). El buffer
             * llega por rbuf= (hex), el cursor por rpos=; dst sintetico
             * de 16 bytes prefijado 0xaa para ver los intactos. */
            unsigned char dst[16];
            memset(dst, 0xaa, sizeof dst);
            (void)rds_buflen;
            dialog_read_data_string(dst, rds_count, cb_rds_buf, &rds_pos);
            printf("RDS ");
            for (int i = 0; i < (int)sizeof dst; i++)
                printf("%02x", dst[i]);
            printf(" %d\n", rds_pos);
        } else if (!strcmp(fn, "rce")) {
            /* rce: resetCardEffect @0x576de (golden u72). Imprime status
             * 0x96, frame 0xac (short), mode 0xc9, card 0xd4/0xd5 y
             * 0xd6 (short) del lider. */
            EnemyAIEnv eenv;
            memset(&eenv, 0, sizeof eenv);
            eenv.pool = &cb_pool;
            eenv.rand_less = skm48_get_random;
            eenv.set_status = cli_eai_set_status;
            enemyai_reset_card_effect(&eenv, leader);
            printf("RCE %d %d %d %d %d %d\n",
                   leader[0x96],
                   *(const short *)(leader + 0xac),
                   leader[0xc9], leader[0xd4], leader[0xd5],
                   *(const short *)(leader + 0xd6));
        } else if (!strcmp(fn, "gadl")) {
            /* gadl: getArrayDataLength @0x55d30 (golden u73). Buffer por
             * gbuf= (hex) y tope gcap=. */
            printf("GADL %d\n",
                   paperdoll_array_data_length(cb_gadl_buf, g_cap));
        } else if (!strcmp(fn, "eupd")) {
            /* eupd: updateEnemyUnitCommon @0x64260 (golden u74). Estado del
             * lider via u=/ac=/dir=/px=/py=/a6=; mapa por eumapid=/eumap=
             * (short tipo en record 0x24); pixelW/H por epw=/eph=. */
            EnemyAIEnv eenv;
            memset(&eenv, 0, sizeof eenv);
            eenv.pool = &cb_pool;
            eenv.rand_less = skm48_get_random;
            eenv.set_status = cli_eai_set_status;
            eenv.set_damage_print = attack_print;
            eenv.put_event = cli_eai_put_event;
            eenv.reward = cli_eai_reward;
            eenv.particle = cli_eai_particle;
            eenv.delete_unit = cli_eai_delete_unit;
            eenv.attack_act = cli_eai_attack_act;
            eenv.attack_anim_len = cli_eai_anim_len;
            eenv.cur_map_id = (const unsigned char *)&cb_eumapid;
            eenv.map_data = cb_eumap;
            eenv.search_range = (unsigned int)e_range;
            eenv.boss_out = &cb_eai_boss;
            *(short *)(cb_board + 0x5158) = (short)e_pw;
            *(short *)(cb_board + 0x515a) = (short)e_ph;
            cli_eua_len_v = eua_len;
            enemyai_update(&eenv, leader);
            printf("EUPD %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
                   leader[0x96],
                   *(const short *)(leader + 0xac),
                   *(const int *)(leader + 0x1c),
                   leader[0x2e],
                   *(const short *)(leader + 0xa0),
                   *(const short *)(leader + 0xa2),
                   leader[0x97],
                   *(const short *)(leader + 0x92),
                   *(const short *)(leader + 0x94),
                   *(const short *)(leader + 0xb4),
                   leader[0xb6],
                   leader[0xc9], leader[0xca],
                   *(const int *)(leader + 0xcc),
                   *(const int *)(leader + 0xd0),
                   leader[0xd4], leader[0xd5],
                   *(const short *)(leader + 0xae));
            printf("BOSSOUT %d\n", cb_eai_boss);
        } else if (!strcmp(fn, "ubidx")) {
            /* ubidx: getUnitUseBuffIndex @0x66a54 (golden u75). Tabla
             * skill_use_tbl via suk= (kinds); sin suk= queda NULL (-1). */
            cenv.skill_use_tbl = suk_set ? cb_sutbl : NULL;
            printf("UBIDX %d\n",
                   combat_get_unit_use_buff_index(&cenv, ukind, uskill));
        } else if (!strcmp(fn, "css")) {
            /* css: calcScaledSize @0x4fa5c (golden u76). Soft-float del
             * binario: (int)(size * (1.0f + scale * 0.1f)) con float32
             * paso a paso (literal 0.1f @0x4fa88). */
            printf("CSS %d\n", paperdoll_calc_scaled_size(csize, cscale));
        } else if (!strcmp(fn, "sud")) {
            /* sud: setUnitDirection @0x58de8 (golden u77). u[0x97] = dir
             * (strb, trunc a byte). */
            combat_set_unit_direction(leader, sdir);
            printf("SUD %d\n", leader[0x97]);
        } else if (!strcmp(fn, "icpi")) {
            /* icpi: itemCountPlusIdx @0x65144 (golden u78). Inventario
             * via iinv= (hex base) + irec=<idx>:<hex> (records de 0x6a),
             * tope imax=, item iid=. */
            printf("ICPI %d\n",
                   inven_item_count_plus_idx(cb_icpi_buf, i_max, i_id));
        } else if (!strcmp(fn, "iws")) {
            /* iws: getItemWeaponStyle @0x638c0 (golden u79). */
            printf("IWS %d\n", item_get_weapon_style(iws_id));
        } else if (!strcmp(fn, "gsi")) {
            /* gsi: getSortIndex @0x630d4 (golden u80). Flag via gflag=,
             * tabla u16 via gtab= (hex LE), indice gidx=. */
            question_sort_flag = (unsigned char)g_flag;
            printf("GSI %d\n", question_get_sort_index(g_idx));
        } else if (!strcmp(fn, "ipu")) {
            /* ipu: isThisPortalUnit @0x5b804 (golden u82). El asm recibe el
             * record y hace ldrsh [r0,#2]: sign-extend de 16 bits. */
            printf("IPU %d\n", minimap_is_portal_unit((short)ipu_idx));
        } else if (!strcmp(fn, "rmm")) {
            /* rmm: resetMyMoney @0x60e54 (golden u83). El asm opera sobre
             * el global del dinero via GOT 0x79380: el driver usa un int
             * estatico como dinero. */
            cb_rmm_money = rmm_mon;
            shop_reset_my_money(&cb_rmm_money, rmm_amt, rmm_flg);
            printf("RMM %d\n", cb_rmm_money);
        } else if (!strcmp(fn, "sbui")) {
            /* sbui: setBoxUIInfo @0x28cd0 + setButtonUIInfoByBoxInfo
             * @0x28d2c (golden u84). Los getters @0x28cf4/0x28d64 del asm
             * devuelven el puntero del record: se imprime via ellos. */
            const int *box, *btn;
            memset(&cb_sbm_menu, 0, sizeof cb_sbm_menu);
            ingamemenu_set_box_ui_info(&cb_sbm_menu, ui_x, ui_y,
                                       ui_w, ui_h);
            box = ingamemenu_get_box_ui_info(&cb_sbm_menu);
            printf("BOX %d %d %d %d %d %d\n",
                   box[0], box[1], box[2], box[3], box[4], box[5]);
            ingamemenu_set_button_ui_info_by_box_info(&cb_sbm_menu,
                                                      ub_x, ub_w, ub_h,
                                                      ub_a5);
            btn = ingamemenu_get_button_ui_info(&cb_sbm_menu);
            printf("BTN %d %d %d %d %d %d %d %d %d\n",
                   btn[0], btn[1], btn[2], btn[3], btn[4], btn[5],
                   btn[6], btn[7], btn[8]);
        } else if (!strcmp(fn, "sbbb")) {
            /* sbbb: setButtonUIBaseInfo @0x28d00 (golden u84). */
            const int *btn;
            memset(&cb_sbm_menu, 0, sizeof cb_sbm_menu);
            ingamemenu_set_button_ui_base_info(&cb_sbm_menu, ui_x, ui_y,
                                               ui_w, ui_h, ub_a5, ub_a6);
            btn = ingamemenu_get_button_ui_info(&cb_sbm_menu);
            printf("BTN %d %d %d %d %d %d %d %d %d\n",
                   btn[0], btn[1], btn[2], btn[3], btn[4], btn[5],
                   btn[6], btn[7], btn[8]);
        } else if (!strcmp(fn, "ppt")) {
            /* ppt: setProcessTime @0x61d9c + getProcessTime @0x61db4
             * (golden u85). El reloj 64-bit (bl 0x6c050) se inyecta como
             * argumentos: rec = (pt0hi:pt0lo), now = (pthi:ptlo). */
            int r;
            boot_set_process_time(cb_ppt_rec, pt0_lo, pt0_hi);
            r = boot_get_process_time(cb_ppt_rec, pt_lo, pt_hi);
            printf("PPT %d %d %d\n", r, cb_ppt_rec[0], cb_ppt_rec[1]);
        } else if (!strcmp(fn, "gsa")) {
            /* gsa: GL_SetAlpha @0x6cda0 (golden u87). */
            printf("GSA %d\n", grp_set_alpha(gsa_val));
        } else if (!strcmp(fn, "gsct")) {
            /* gsct: GRP_SetScaleType @0x6927c + GRP_getScaleType @0x6928c
             * (golden u87). */
            grp_set_scale_type(gsct_val);
            printf("GSCT %d\n", grp_get_scale_type());
        } else if (!strcmp(fn, "sni")) {
            /* sni: setNoticeIndex @0x1d4dc (golden u88). */
            popup_set_notice_index(&cb_ni_g, ni_val);
            printf("SNI %d\n", cb_ni_g);
        } else if (!strcmp(fn, "snlc")) {
            /* snlc: setNoticeTotalLineCount @0x1d4fc (golden u88). */
            popup_set_notice_total_line_count(&cb_nlc_g, nlc_val);
            printf("SNLC %d\n", cb_nlc_g);
        } else if (!strcmp(fn, "slt")) {
            /* slt: setLocaleType @0x1cdb8 (golden u89): strcmp exacto
             * ko_KR/ko->1, ja_JP/ja->2, resto 0. */
            printf("SLT %d\n", boot_set_locale_type(slt_val));
        } else if (!strcmp(fn, "stp")) {
            /* stp: setTouchPhone @0x691a4 (strb cast u8) + lectura via
             * isThisTouchPhone @0x691b4 (ldrb plano) (golden u89). */
            boot_set_touch_phone(stp_val);
            printf("STP %d\n", boot_is_this_touch_phone());
        } else if (!strcmp(fn, "ittp")) {
            /* ittp: isThisTouchPhone @0x691b4 con el global a 0. */
            printf("ITTP %d\n", boot_is_this_touch_phone());
        } else if (!strcmp(fn, "itss")) {
            /* itss: isTouchScreenSupport @0x691a0 (constante 1). */
            printf("ITSS %d\n", boot_is_touch_screen_support());
        } else if (!strcmp(fn, "gpv")) {
            /* gpv: getPlatformVersion @0x1ce4c (golden u90). */
            printf("GPV %s\n", boot_get_platform_version());
        } else if (!strcmp(fn, "slg")) {
            /* slg: setLogoStatus @0x28d90 (strb cast u8) + lectura via
             * getLogoStatus @0x28da0 (ldrb + sign-extension s8) (golden
             * u91). */
            boot_set_logo_status(&cb_logo_g, slg_val);
            printf("SLG %d\n", boot_get_logo_status(&cb_logo_g));
        } else if (!strcmp(fn, "ssel")) {
            /* ssel: setSelectIndex @0x28d70 (str plano) + getSelectIndex
             * @0x28d80 (ldr plano, global 0x10ea98) (golden u91). */
            shop_set_select_index(&cb_sel_g, ssel_val);
            printf("SSEL %d\n", shop_get_select_index(&cb_sel_g));
        } else if (!strcmp(fn, "sdiy")) {
            /* sdiy: setDrawItemInfoStartY @0x29e04 (str plano, global
             * 0x10eaf8) (golden u92). */
            popup_set_draw_item_info_start_y(&cb_sdiy_g, sdiy_val);
            printf("SDIY %d\n", cb_sdiy_g);
        } else if (!strcmp(fn, "sdiy2")) {
            /* sdiy2: setDrawItemInfoStartY2 @0x2cba0 (str plano, global
             * 0x10eaf0) (golden u92). */
            ingamemenu_set_draw_item_info_start_y2(&cb_sdiy2_g, sdiy2_val);
            printf("SDIY2 %d\n", cb_sdiy2_g);
        } else if (!strcmp(fn, "gisi")) {
            /* gisi: getItemSelectIndex @0x28324 (ldrsh s16 del global
             * 0x10eafe, GOT 0x79604) (golden u93); el Shop hace de
             * global (campo g_10eafe). */
            cb_gisi_shop.g_10eafe = (short)gisi_val;
            printf("GISI %d\n", shop_get_item_select_index(&cb_gisi_shop));
        } else if (!strcmp(fn, "sbidx")) {
            /* sbidx: setButtonInfoIndex @0x29b5c (str plano, global
             * 0x10eb04) (golden u93). */
            ingamemenu_set_button_info_index(&cb_sbidx_g, sbidx_val);
            printf("SBIDX %d\n", cb_sbidx_g);
        } else if (!strcmp(fn, "mdir")) {
            /* mdir: getMiniDirectionOld @0x70d20 (golden u67). */
            printf("MDIR %d\n", paperdoll_mini_dir(area_dir));
        } else {
            fprintf(stderr, "combo: fn desconocida '%s'\n", fn);
            return 2;
        }

        printf("WCS %d\n", cenv.weapon_combo_short);
        printf("AC %d\n", *(const short *)(leader + 0xac));
        printf("DELAY %d\n", cenv.combo_delay_byte);
        printf("NEXT %d\n", cenv.combo_next_type_byte);
        printf("CURSOR %d\n", cenv.combo_cursor);
        printf("STATE2 %d\n", cenv.combo_state2_byte);
        printf("FLAG64 %d\n", cenv.combo_flag_89a64);
        printf("FLAG60 %d\n", cenv.combo_flag_89a60);
        printf("QBYTE %d\n", cenv.sword_queue_byte);
        printf("SACT %d\n", cenv.sword_active);
        printf("STATMODE %d\n", cenv.stat_pair_mode);
        int hi = (int)cenv.combo_hero_idx;
        printf("HEROTBL %d\n",
               (hi >= 0 && hi < (int)sizeof cb_hero_tbl)
                   ? cb_hero_tbl[hi] : -1);
        printf("ACTION %d\n", cenv.combo_action_byte);
        printf("TRACE %d %d %d\n", cenv.sword_trace_flag,
               cenv.sword_trace_dir, cenv.sword_trace_cnt);
        for (int t = 0; t < cenv.sword_trace_cnt && t < 10; t++)
            printf("PT %d %d %d\n", t, cenv.sword_trace_x[t],
                   cenv.sword_trace_y[t]);
        printf("PX %d PY %d\n", *(const short *)(leader + 0x92),
               *(const short *)(leader + 0x94));
        printf("DIR %d\n", leader[0x97]);
        return 0;
    }
    if (!strcmp(argv[2], "skill")) {
        /* skill <fn> — misiles M2b unidad 3 (skill.c): put/update/clear/
         * search/gtd sobre 15 slots x 10 shorts. */
        if (argc < 4) { fprintf(stderr, "skill necesita <fn>\n"); return 2; }
        const char *sfn = argv[3];
        int sk_id = -1, sk_p2 = 1, sk_p5 = 0, sk_tgt = -1, sk_src = 0;
        int sk_ticks = 1, sk_seeded = 0, sk_gtd[4] = {0, 0, 0, 0};
        int sk_px = 0, sk_py = 0, sk_r2 = 0, sk_fly_arg = 0;
        int sk_rdir = 0, sk_rdelta = 0;
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "id=", 3))
                sk_id = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "p2=", 3))
                sk_p2 = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "p5=", 3))
                sk_p5 = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "tgt=", 4))
                sk_tgt = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "src=", 4))
                sk_src = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "n=", 2))
                sk_ticks = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "gtd=", 4))
                sscanf(a + 4, "%d,%d,%d,%d", &sk_gtd[0], &sk_gtd[1],
                       &sk_gtd[2], &sk_gtd[3]);
            else if (!strncmp(a, "cu=", 3))
                sk_counts[1] = (unsigned char)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "rd=", 3))
                sk_rdir = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "rn=", 3))
                sk_rdelta = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "px=", 3))
                sk_px = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "py=", 3))
                sk_py = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "r2=", 3))
                sk_r2 = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "fly=", 4))
                sk_fly_arg = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "ui=", 3)) {
                /* ui=<idx>:<poolidx> — entrada de unitIndex. */
                int ii = (int)strtol(a + 3, (char **)&a, 0);
                int iv = 0;
                if (*a == ':') iv = (int)strtol(a + 1, (char **)&a, 0);
                (void)a;
                if (ii >= 0 && ii < 120)
                    *(unsigned int *)(sk_index + (size_t)ii * 4) =
                        (unsigned)iv;
            }
            else if (!strncmp(a, "ms=", 3)) {
                combo_parse_hex(a + 3, (unsigned char *)sk_ms,
                                (int)sizeof sk_ms);
                sk_seeded = 1;
            }
            else if (!strncmp(a, "dt=", 3))
                combo_parse_hex(a + 3, sk_dir, (int)sizeof sk_dir);
            else if (!strncmp(a, "u=", 2)) {
                /* u=<idx>:<off>:<val>[:w] — escribe en el record 0x1e0. */
                int ui = (int)strtol(a + 2, (char **)&a, 0);
                int uo = 0, uv = 0, uw = 1;
                if (*a == ':') uo = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':') uv = (int)strtol(a + 1, (char **)&a, 0);
                if (*a == ':') uw = (int)strtol(a + 1, (char **)&a, 0);
                (void)a;
                if (ui >= 0 && ui < 4 && uo >= 0 && uo < 0x1e0) {
                    unsigned char *up = sk_units + (size_t)ui * 0x1e0 + uo;
                    if (uw == 2)
                        *(unsigned short *)up = (unsigned short)uv;
                    else
                        *up = (unsigned char)uv;
                }
            }
        }
        SkillEnv senv;
        memset(&senv, 0, sizeof senv);
        senv.missiles = (unsigned char *)sk_ms;
        senv.units = sk_units;
        senv.unit_counts = sk_counts;
        senv.unit_index = sk_index;
        senv.dir_tbl = sk_dir;
        senv.set_damage_print = sk_dmgp;
        senv.set_status = sk_status;
        senv.delete_unit = sk_del;
        senv.set_game_status_game_playing = sk_gs;
        senv.set_popup_info = sk_popup;
        senv.play = sk_play;
        senv.check_defense_mode = sk_def;
        senv.create_particle = sk_part;
        senv.fly_to_the_moon = sk_fly;
        senv.normal_hit_unit = sk_nhit;
        if (!sk_seeded)
            skill_clear_missile(&senv);   /* estado inicial: [0] = -100 */

        if (!strcmp(sfn, "put")) {
            const unsigned char *tgt =
                (sk_tgt >= 0 && sk_tgt < 4)
                    ? sk_units + (size_t)sk_tgt * 0x1e0 : NULL;
            skill_put_missile(&senv, sk_id, sk_p2, tgt,
                              sk_units + (size_t)sk_src * 0x1e0, sk_p5);
        } else if (!strcmp(sfn, "update")) {
            for (int t = 0; t < sk_ticks; t++)
                skill_update_missile(&senv);
        } else if (!strcmp(sfn, "clear")) {
            skill_clear_missile(&senv);
        } else if (!strcmp(sfn, "search")) {
            printf("SLOT %d\n", skill_search_missile_slot(&senv));
        } else if (!strcmp(sfn, "gtd")) {
            printf("GTD %d\n",
                   skill_get_target_direction(sk_gtd[0], sk_gtd[1],
                                              sk_gtd[2], sk_gtd[3]));
        } else if (!strcmp(sfn, "htl")) {
            skill_hit_target_by_launcher(&senv, sk_px, sk_py, sk_r2,
                                         sk_fly_arg);
        } else if (!strcmp(sfn, "rdir")) {
            printf("RDIR %d\n",
                   move_rotate_direction(sk_rdir, sk_rdelta));
            return 0;
        } else {
            fprintf(stderr, "skill: fn desconocida '%s'\n", sfn);
            return 2;
        }

        for (int i = 0; i < SKILL_MISSILE_SLOTS; i++) {
            const short *m = (const short *)sk_ms +
                (size_t)i * SKILL_MISSILE_STRIDE;
            printf("MS %d %d %d %d %d %d %d %d %d %d %d\n", i, m[0], m[1],
                   m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9]);
        }
        return 0;
    }
    if (!strcmp(argv[2], "dprint")) {
        /* dprint <fn> [d=I:type:x:y:ttl:v] [c=I:...] [t=X] [x=X] [y=X]
         * [v=X] [n=TICKS] — prints de dano/critico (hud.c, A3): init /
         * dset / dupd / cset / cupd. */
        if (argc < 4) { fprintf(stderr, "dprint necesita <fn>\n"); return 2; }
        const char *dfn = argv[3];
        static unsigned char dp_dmg[HUD_DMGPRINT_SLOTS * HUD_PRINT_STRIDE];
        static unsigned char dp_crit[HUD_CRITPRINT_SLOTS * HUD_PRINT_STRIDE];
        int dp_t = 0, dp_x = 0, dp_y = 0, dp_v = 0, dp_n = 1;
        memset(dp_dmg, 0, sizeof dp_dmg);
        memset(dp_crit, 0, sizeof dp_crit);
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "t=", 2))
                dp_t = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "x=", 2))
                dp_x = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "y=", 2))
                dp_y = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "v=", 2))
                dp_v = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "n=", 2))
                dp_n = atoi(a + 2);
            else if (!strncmp(a, "d=", 2) || !strncmp(a, "c=", 2)) {
                int ri = (int)strtol(a + 2, (char **)&a, 0);
                int f[5] = {0, 0, 0, 0, 0};
                for (int k = 0; k < 5 && *a == ':'; k++)
                    f[k] = (int)strtol(a + 1, (char **)&a, 0);
                (void)a;
                int ns = (argv[i][0] == 'd') ? HUD_DMGPRINT_SLOTS
                                             : HUD_CRITPRINT_SLOTS;
                unsigned char *base = (argv[i][0] == 'd') ? dp_dmg : dp_crit;
                if (ri >= 0 && ri < ns) {
                    unsigned char *r =
                        base + (size_t)ri * HUD_PRINT_STRIDE;
                    r[0] = (unsigned char)f[0];
                    *(short *)(r + 2) = (short)f[1];
                    *(short *)(r + 4) = (short)f[2];
                    r[6] = (unsigned char)f[3];
                    *(unsigned int *)(r + 8) = (unsigned)f[4];
                }
            }
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        HudPrintEnv penv;
        penv.dmg_pool = dp_dmg;
        penv.crit_pool = dp_crit;

        if (!strcmp(dfn, "init")) {
            hud_init_damage_print(&penv);
        } else if (!strcmp(dfn, "dset")) {
            hud_set_damage_print(&penv, dp_t, (short)dp_x, (short)dp_y,
                                 (unsigned)dp_v);
        } else if (!strcmp(dfn, "dupd")) {
            for (int k = 0; k < dp_n; k++)
                hud_update_damage_print(&penv);
        } else if (!strcmp(dfn, "cset")) {
            hud_set_critical_print(&penv, dp_t, (short)dp_x, (short)dp_y,
                                   (unsigned)dp_v);
        } else if (!strcmp(dfn, "cupd")) {
            for (int k = 0; k < dp_n; k++)
                hud_update_critical_print(&penv);
        } else {
            fprintf(stderr, "dprint: fn desconocida '%s'\n", dfn);
            return 2;
        }
        for (int i = 0; i < HUD_DMGPRINT_SLOTS; i++) {
            const unsigned char *r =
                dp_dmg + (size_t)i * HUD_PRINT_STRIDE;
            printf("D %d %d %d %d %d %u\n", i, r[0],
                   *(const short *)(r + 2), *(const short *)(r + 4),
                   r[6], *(const unsigned *)(r + 8));
        }
        for (int i = 0; i < HUD_CRITPRINT_SLOTS; i++) {
            const unsigned char *r =
                dp_crit + (size_t)i * HUD_PRINT_STRIDE;
            printf("C %d %d %d %d %d %u\n", i, r[0],
                   *(const short *)(r + 2), *(const short *)(r + 4),
                   r[6], *(const unsigned *)(r + 8));
        }
        return 0;
    }
    if (!strcmp(argv[2], "skobj")) {
        /* skobj <fn> [f=I:V] [c=I:V] [a=V] [b=V] [cu=V] — familia skill
         * objects (skill.c): init @0x6b838, get @0x6b88c, rel @0x6b928,
         * cnt @0x6b974, pst @0x6b984, cu @0x4f440. */
        if (argc < 4) { fprintf(stderr, "skobj necesita <fn>\n"); return 2; }
        const char *ofn = argv[3];
        static unsigned char so_pool[SKILL_OBJECT_POOL_BYTES];
        static unsigned int so_counts[SKILL_OBJECT_SLOTS];
        static int so_active;
        static unsigned char so_flag, so_canuse;
        memset(so_pool, 0, sizeof so_pool);
        memset(so_counts, 0, sizeof so_counts);
        so_active = 0;
        so_flag = 0;
        so_canuse = 0;
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            int ai, av;
            if (!strncmp(a, "f=", 2) || !strncmp(a, "c=", 2)) {
                char *e;
                ai = (int)strtol(a + 2, &e, 0);
                av = (*e == ':') ? (int)strtol(e + 1, 0, 0) : 0;
                if (ai >= 0 && ai < SKILL_OBJECT_SLOTS) {
                    if (a[0] == 'f')
                        *(int *)(so_pool +
                                 (size_t)ai * SKILL_OBJECT_STRIDE) = av;
                    else
                        so_counts[ai] = (unsigned)av;
                }
            } else if (!strncmp(a, "a=", 2))
                so_active = (int)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "b=", 2))
                so_flag = (unsigned char)strtol(a + 2, 0, 0);
            else if (!strncmp(a, "cu=", 3))
                so_canuse = (unsigned char)strtol(a + 3, 0, 0);
            else { fprintf(stderr, "flag desconocida '%s'\n", a); return 2; }
        }
        SkillObjEnv oenv;
        memset(&oenv, 0, sizeof oenv);
        oenv.pool = so_pool;
        oenv.counts = so_counts;
        oenv.active_count = &so_active;
        oenv.flag_byte = &so_flag;
        oenv.can_use_map_byte = &so_canuse;

        if (!strcmp(ofn, "init")) {
            skill_init_objects(&oenv);
        } else if (!strcmp(ofn, "get")) {
            unsigned char *rec = skill_get_object(&oenv);
            printf("OBJ %d\n", rec ? (int)((rec - so_pool) /
                                          SKILL_OBJECT_STRIDE) : -1);
        } else if (!strcmp(ofn, "rel")) {
            skill_release_all_objects(&oenv);
        } else if (!strcmp(ofn, "cnt")) {
            printf("CNT2 %d\n", skill_current_count(&oenv));
        } else if (!strcmp(ofn, "pst")) {
            printf("PST %d\n", skill_pst_objects(&oenv) != NULL);
        } else if (!strcmp(ofn, "cu")) {
            printf("CANUSE %d\n", skill_check_can_use_map(&oenv));
        } else {
            fprintf(stderr, "skobj: fn desconocida '%s'\n", ofn);
            return 2;
        }
        for (int i = 0; i < SKILL_OBJECT_SLOTS; i++)
            printf("R %d %d %u\n", i,
                   *(int *)(so_pool + (size_t)i * SKILL_OBJECT_STRIDE),
                   so_counts[i]);
        printf("CNT %d\n", so_active);
        printf("FL %d\n", so_flag);
        return 0;
    }
    if (!strcmp(argv[2], "blade")) {
        /* blade <fn> — habilidades de blade M2b unidad 4 (blade.c):
         * bdv/bsv/eff/sdv/gai/gpi/arm/atc/gmi. */
        if (argc < 4) { fprintf(stderr, "blade necesita <fn>\n"); return 2; }
        const char *bfn = argv[3];
        int b_idx = 0, b_base = 0, b_recid = 0, b_which = 2, b_lvl = 0;
        int b_uc = 0;
        static unsigned char bl_btbl[BLADE_TBL_ROWS * BLADE_TBL_STRIDE];
        static unsigned char bl_stbl[98 * BLADE_SKILL_TYPE_STRIDE];
        static unsigned char bl_atbl[BLADE_ACTIVE_ROWS * BLADE_ACTIVE_STRIDE];
        static unsigned char bl_ptbl[BLADE_PASSIVE_ROWS * BLADE_PASSIVE_STRIDE];
        static unsigned char bl_lvl[16], bl_slot[48], bl_bonus[48];
        static unsigned char bl_rec[0x14 * 16 * 0x10];
        static unsigned char bl_c4[16];
        static unsigned char bl_c6[16 * 0x1a];
        static unsigned char bl_mv[130], bl_my[98], bl_adl[98];
        static unsigned char bl_u1[0x10];
        static unsigned char bl_leader[0x98];
        memset(bl_leader, 0, sizeof bl_leader);
        bl_boss_val = 0;
        bl_etype_val = 0;
        bl_run_val = 0;
        for (int i = 4; i < argc; i++) {
            const char *a = argv[i];
            if (!strncmp(a, "idx=", 4))
                b_idx = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "which=", 6))
                b_which = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "base=", 5))
                b_base = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "lvl=", 4))
                b_lvl = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "uc=", 3))
                b_uc = (int)strtol(a + 3, 0, 0);
            else if (!strncmp(a, "recid=", 6))
                b_recid = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "boss=", 5))
                bl_boss_val = (int)strtol(a + 5, 0, 0);
            else if (!strncmp(a, "etype=", 6))
                bl_etype_val = (int)strtol(a + 6, 0, 0);
            else if (!strncmp(a, "run=", 4))
                bl_run_val = (int)strtol(a + 4, 0, 0);
            else if (!strncmp(a, "bt=", 3))
                combo_parse_hex(a + 3, bl_btbl, (int)sizeof bl_btbl);
            else if (!strncmp(a, "st=", 3))
                combo_parse_hex(a + 3, bl_stbl, (int)sizeof bl_stbl);
            else if (!strncmp(a, "ad=", 3))
                combo_parse_hex(a + 3, bl_atbl, (int)sizeof bl_atbl);
            else if (!strncmp(a, "pd=", 3))
                combo_parse_hex(a + 3, bl_ptbl, (int)sizeof bl_ptbl);
            else if (!strncmp(a, "lv=", 3))
                combo_parse_hex(a + 3, bl_lvl, (int)sizeof bl_lvl);
            else if (!strncmp(a, "sl=", 3))
                combo_parse_hex(a + 3, bl_slot, (int)sizeof bl_slot);
            else if (!strncmp(a, "bn=", 3))
                combo_parse_hex(a + 3, bl_bonus, (int)sizeof bl_bonus);
            else if (!strncmp(a, "rt=", 3))
                combo_parse_hex(a + 3, bl_rec, (int)sizeof bl_rec);
            else if (!strncmp(a, "c4=", 3))
                combo_parse_hex(a + 3, bl_c4, (int)sizeof bl_c4);
            else if (!strncmp(a, "c6=", 3))
                combo_parse_hex(a + 3, bl_c6, (int)sizeof bl_c6);
            else if (!strncmp(a, "mv=", 3))
                combo_parse_hex(a + 3, bl_mv, (int)sizeof bl_mv);
            else if (!strncmp(a, "my=", 3))
                combo_parse_hex(a + 3, bl_my, (int)sizeof bl_my);
            else if (!strncmp(a, "adl=", 4))
                combo_parse_hex(a + 4, bl_adl, (int)sizeof bl_adl);
            else if (!strncmp(a, "u1=", 3))
                combo_parse_hex(a + 3, bl_u1, (int)sizeof bl_u1);
            else if (!strncmp(a, "ld=", 3))
                combo_parse_hex(a + 3, bl_leader, (int)sizeof bl_leader);
        }
        BladeEnv benv;
        memset(&benv, 0, sizeof benv);
        benv.blade_tbl = bl_btbl;
        benv.skill_type_tbl = bl_stbl;
        benv.active_tbl = bl_atbl;
        benv.passive_tbl = bl_ptbl;
        benv.lvl_tbl = bl_lvl;
        benv.slot_tbl = bl_slot;
        benv.bonus_tbl = bl_bonus;
        benv.rec_tbl = bl_rec;
        benv.c4_tbl = bl_c4;
        benv.c6_tbl = bl_c6;
        benv.moving_skill_tbl = bl_mv;
        benv.my_skill_lvl_tbl = bl_my;
        benv.add_skill_lvl_tbl = bl_adl;
        benv.unit_count = b_uc;
        benv.unit1 = bl_u1;
        benv.leader = bl_leader;
        benv.is_boss = bl_boss;
        benv.enemy_type = bl_etype;
        benv.decide_run = bl_run;
        benv.set_unit_status = bl_status;
        benv.set_base_weapon_effect = bl_bwe;
        benv.set_damage_print = bl_dmgp;

        if (!strcmp(bfn, "bdv")) {
            printf("BDV %d\n",
                   blade_get_blade_data_value(&benv, b_idx, b_which));
        } else if (!strcmp(bfn, "bsv")) {
            printf("BSV %d\n", blade_get_blade_skill_value(&benv, b_idx));
        } else if (!strcmp(bfn, "eff")) {
            unsigned char rec[4];
            rec[0] = rec[1] = 0;
            rec[2] = (unsigned char)(b_recid & 0xff);
            rec[3] = (unsigned char)((b_recid >> 8) & 0xff);
            blade_set_blade_skill_effect(&benv, rec, bl_leader, 0);
            const unsigned char *l = bl_leader;
            printf("LDR %d %d %d %d\n",
                   (int)(l[0x24] | (l[0x25] << 8) | (l[0x26] << 16) |
                         (l[0x27] << 24)),
                   (int)(l[0x28] | (l[0x29] << 8) | (l[0x2a] << 16) |
                         (l[0x2b] << 24)),
                   (int)(short)(l[0x92] | (l[0x93] << 8)),
                   (int)(unsigned short)(l[0x94] | (l[0x95] << 8)));
        } else if (!strcmp(bfn, "sdv")) {
            printf("SDV %d\n", blade_get_skill_detail_data_value(&benv,
                                                                 b_idx,
                                                                 b_base));
        } else if (!strcmp(bfn, "gai")) {
            printf("GAI %d\n", blade_get_active_skill_detail_index(&benv,
                                                                   b_idx));
        } else if (!strcmp(bfn, "gpi")) {
            printf("GPI %d\n", blade_get_passive_skill_detail_index(&benv,
                                                                    b_idx));
        } else if (!strcmp(bfn, "arm")) {
            printf("ARM %d\n",
                   blade_get_active_skill_require_mp(&benv, b_idx, b_lvl));
        } else if (!strcmp(bfn, "atc")) {
            printf("ATC %d\n",
                   blade_get_active_skill_detail_data_total_counter(&benv,
                                                                    b_idx,
                                                                    b_lvl));
        } else if (!strcmp(bfn, "gmi")) {
            printf("GMI %d\n", blade_get_moving_skill_index(&benv, b_idx));
        } else if (!strcmp(bfn, "bsk")) {
            printf("BSK %d\n", blade_get_blade_skill(&benv, b_idx));
        } else {
            fprintf(stderr, "blade: fn desconocida '%s'\n", bfn);
            return 2;
        }
        return 0;
    }
    if (!strcmp(argv[2], "ingm")) {
        /* ingm <fn> [k=v ...] — menu in-game M3 (ingamemenu.c): change
         * (changeInGameMenu @0x3cbb0), key (inGameMenuCharInfoKey
         * @0x40738) y touch (inGameMenuCharInfoTouch @0x40918). Salida
         * clave=valor identica al driver tests/ingamemenu_golden.c.
         * change: state= init= d0..d9= s1=<hex 0xb0|->; key: bkey= kc=
         * a3e= e98b= tab= c59c..c580= pts= status=; touch: tx= ty= st=
         * sw= pts= status=. Lider simulado (pts en +0xc0). */
        static unsigned char igm_leader[0x100];
        static const void *igm_leader_slot;
        static unsigned char igm_touch[0x20];
        static unsigned char igm_bkey;
        static int igm_keycode;
        static unsigned char igm_hero[0x140], igm_rec[16];
        static unsigned char igm_s1[INGAMEMENU_S1_LEN];
        InGameMenu *m = ingamemenu_init();
        const char *fn = (argc > 3) ? argv[3] : "";
        int i;

        if (!fn[0]) {
            fprintf(stderr, "ingm necesita <change|key|touch>\n");
            return 2;
        }
        memset(igm_leader, 0, sizeof igm_leader);
        memset(igm_touch, 0, sizeof igm_touch);
        memset(igm_hero, 0, sizeof igm_hero);
        memset(igm_rec, 0, sizeof igm_rec);
        memset(igm_s1, 0, sizeof igm_s1);
        memset(igm_item_buf_igm, 0, sizeof igm_item_buf_igm);
        igm_item_ptr = NULL;
        igm_bkey = 0;
        igm_keycode = 0;
        igm_dungeon_ret = 0;
        m->check_free_power_dungeon = igm_check_dungeon;
        m->search_item_from_inven = igm_search_item;
        m->popup_type = -1;
        m->hero = igm_hero;
        m->rec_123b4a = igm_rec;
        m->s1 = igm_s1;
        m->bkey_1066f8 = &igm_bkey;
        m->keycode_1066f4 = &igm_keycode;
        igm_leader_slot = igm_leader;
        m->unit_index_11181c = &igm_leader_slot;
        m->touch_1066d0 = igm_touch;

        if (!strcmp(fn, "change")) {
            int state = 0, init = 0, d[10] = {0};
            const char *s1hex = "-";
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];
                if (!strncmp(a, "state=", 6))
                    state = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "init=", 5))
                    init = (int)strtol(a + 5, 0, 0);
                else if (a[0] == 'd' && a[1] >= '0' && a[1] <= '9' &&
                         a[2] == '=')
                    d[a[1] - '0'] = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "s1=", 3))
                    s1hex = a + 3;
            }
            igm_dungeon_ret = d[0];
            if (d[1] >= 0) {
                igm_item_buf_igm[2] = (unsigned char)(d[1] & 0xff);
                igm_item_buf_igm[3] = (unsigned char)((d[1] >> 8) & 0xff);
                igm_item_ptr = igm_item_buf_igm;
            }
            igm_hero[0x13e] = (unsigned char)(d[2] & 0xff);
            igm_hero[0x13f] = (unsigned char)((d[2] >> 8) & 0xff);
            igm_rec[0] = (unsigned char)(d[3] & 0xff);
            igm_rec[1] = (unsigned char)((d[3] >> 8) & 0xff);
            m->g_10fe24 = d[4];
            m->g_11ebc4 = (int16_t)d[5];
            m->g_11c918 = (uint8_t)d[6];
            m->g_11d9ef = (uint8_t)d[7];
            m->g_11ccad = (uint8_t)d[8];
            m->g_11c941 = (uint8_t)d[9];
            if (strcmp(s1hex, "-") != 0)
                combo_parse_hex(s1hex, igm_s1, (int)sizeof igm_s1);
            ingamemenu_change(m, state, init);
            printf("status=%d pre=%d popup=%d pp=%d pm=%d\n",
                   m->in_game_status, m->in_game_pre_status, m->popup_type,
                   m->pending_play_status, m->pending_game_menu_status);
            printf("a3a=%u a3b=%u a3c=%u a3d=%u a3e=%u\n", m->g_10ea3a,
                   m->g_10ea3b, m->g_10ea3c, m->g_10ea3d, m->g_10ea3e);
            printf("e989=%u e98a=%u e98b=%u e999=%u\n", m->g_10e989,
                   m->g_10e98a, m->g_10e98b, m->g_10e999);
            printf("box=%d,%d,%d,%d,%d,%d\n", m->box[0], m->box[1],
                   m->box[2], m->box[3], m->box[4], m->box[5]);
            printf("sel=%d binfo=%d scroll=%d\n", m->select_index,
                   m->button_info_index, m->scroll_start_y2);
            printf("fdd9=%u c918=%u c941=%u eddc=%d s2=%u\n",
                   m->g_10fdd9, m->g_11c918, m->g_11c941, m->g_10eddc,
                   m->s2_10e988_0);
        } else if (!strcmp(fn, "key")) {
            int st = 7, pts = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];
                if (!strncmp(a, "bkey=", 5))
                    igm_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    igm_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    m->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e98b=", 5))
                    m->g_10e98b = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "tab=", 4))
                    m->g_10ea3f = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "c59c=", 5))
                    m->g_11c59c = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c596=", 5))
                    m->g_11c596 = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c590=", 5))
                    m->g_11c590 = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c58a=", 5))
                    m->g_11c58a = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c586=", 5))
                    m->g_11c586 = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c584=", 5))
                    m->g_11c584 = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c582=", 5))
                    m->g_11c582 = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c580=", 5))
                    m->g_11c580 = (uint16_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "pts=", 4))
                    pts = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "status=", 7))
                    st = (int)strtol(a + 7, 0, 0);
            }
            *(int *)(igm_leader + 0xc0) = pts;
            m->in_game_status = (uint8_t)st;
            ingamemenu_charinfo_key(m);
            printf("a3e=%u e98b=%u tab=%u\n", m->g_10ea3e, m->g_10e98b,
                   m->g_10ea3f);
            printf("c59c=%u c596=%u c590=%u c58a=%u c586=%u c584=%u "
                   "c582=%u c580=%u\n", m->g_11c59c, m->g_11c596,
                   m->g_11c590, m->g_11c58a, m->g_11c586, m->g_11c584,
                   m->g_11c582, m->g_11c580);
            printf("pts=%d\n", *(int *)(igm_leader + 0xc0));
            printf("play=%d,%d,%d reset=%d\n", m->play_count,
                   m->last_play_id, m->last_play_flag, m->reset_stat_count);
            printf("popup=%d,%d,%d,%d,%d,%d,%lu\n", m->popup_info_count,
                   m->popup_info_a, m->popup_info_b, m->popup_info_c,
                   m->popup_info_d, m->popup_info_e,
                   (unsigned long)m->popup_info_str);
            printf("pre=%d status=%d popup_type=%d eddc=%d\n",
                   m->in_game_pre_status, m->in_game_status, m->popup_type,
                   m->g_10eddc);
        } else if (!strcmp(fn, "touch")) {
            int tx = 0, ty = 0, tst = 0, sw = 480, pts = 0, st = 7;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];
                if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "st=", 3))
                    tst = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "sw=", 3))
                    sw = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "pts=", 4))
                    pts = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "status=", 7))
                    st = (int)strtol(a + 7, 0, 0);
            }
            *(int *)(igm_touch + 0) = tx;
            *(int *)(igm_touch + 4) = ty;
            igm_touch[0x10] = (unsigned char)tst;
            *(int *)(igm_leader + 0xc0) = pts;
            m->scrwidth = sw;
            m->in_game_status = (uint8_t)st;
            ingamemenu_charinfo_touch(m);
            printf("play=%d,%d,%d\n", m->play_count, m->last_play_id,
                   m->last_play_flag);
            printf("pre=%d status=%d popup_type=%d eddc=%d a3e=%u\n",
                   m->in_game_pre_status, m->in_game_status, m->popup_type,
                   m->g_10eddc, m->g_10ea3e);
        } else {
            fprintf(stderr, "ingm: fn desconocida '%s'\n", fn);
            ingamemenu_free(m);
            return 2;
        }
        ingamemenu_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "shop")) {
        /* shop <fn> [k=v ...] — tienda (shop.c): key (shopKey @0x36f00).
         * Salida key=valor identica al espejo tests/shop_test.py.
         * key: page= tab= e9d2= a3d= a3e= a4a= a4b= a4f= a51= c918=
         * c938= c941= c944= ccad= ccae= d9ef= d9f0= cnt0= cnt1= cnt2=
         * items0=/items1=/items2= (hex, stride 0x6a, i16[0]=id;
         * buffer con 0x6a*2 de padding a cero delante para idx<0)
         * bkey= kc=. */
        static unsigned char shop_items0[0x6a * 12];
        static unsigned char shop_items1[0x6a * 12];
        static unsigned char shop_items2[0x6a * 12];
        static unsigned char shop_bkey;
        static int shop_keycode;
        Shop *s = shop_init();
        const char *fn = (argc > 3) ? argv[3] : "";
        int i;

        if (!fn[0]) {
            fprintf(stderr, "shop necesita <key>\n");
            return 2;
        }
        memset(shop_items0, 0, sizeof shop_items0);
        memset(shop_items1, 0, sizeof shop_items1);
        memset(shop_items2, 0, sizeof shop_items2);
        shop_bkey = 0;
        shop_keycode = 0;
        s->bkey_1066f8 = &shop_bkey;
        s->keycode_1066f4 = &shop_keycode;

        if (!strcmp(fn, "key")) {
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];
                if (!strncmp(a, "page=", 5))
                    s->g_10ea3a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "tab=", 4))
                    s->g_10ea3b = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d2=", 5))
                    s->g_10e9d2 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4a=", 4))
                    s->g_10ea4a = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4b=", 4))
                    s->g_10ea4b = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4f=", 4))
                    s->g_10ea4f = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a51=", 4))
                    s->g_10ea51 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "eddc=", 5))
                    s->g_10eddc = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "eb04=", 5))
                    s->g_10eb04 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c918=", 5))
                    s->g_11c918 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c938=", 5))
                    s->g_11c938 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c941=", 5))
                    s->g_11c941 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c944=", 5))
                    s->g_11c944 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ccad=", 5))
                    s->g_11ccad = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ccae=", 5))
                    s->g_11ccae = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "d9ef=", 5))
                    s->g_11d9ef = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "d9f0=", 5))
                    s->g_11d9f0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt0=", 5))
                    s->g_123b48 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt1=", 5))
                    s->g_122e06 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt2=", 5))
                    s->g_120644 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "items0=", 7))
                    combo_parse_hex(a + 7, shop_items0 + 0x6a * 2,
                                    0x6a * 10);
                else if (!strncmp(a, "items1=", 7))
                    combo_parse_hex(a + 7, shop_items1 + 0x6a * 2,
                                    0x6a * 10);
                else if (!strncmp(a, "items2=", 7))
                    combo_parse_hex(a + 7, shop_items2 + 0x6a * 2,
                                    0x6a * 10);
                else if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
            }
            s->items_123b4a = shop_items0 + 0x6a * 2;
            s->items_122e08 = shop_items1 + 0x6a * 2;
            s->items_120646 = shop_items2 + 0x6a * 2;
            shop_key(s);
            printf("a3a=%u a3b=%u e9d2=%u\n", s->g_10ea3a, s->g_10ea3b,
                   s->g_10e9d2);
            printf("a3d=%u a3e=%u a4a=%u a4b=%u a4f=%u a51=%u\n",
                   s->g_10ea3d, s->g_10ea3e, s->g_10ea4a, s->g_10ea4b,
                   s->g_10ea4f, s->g_10ea51);
            printf("eddc=%d a58d=%d a58r=%d\n", s->g_10eddc,
                   (int)(s->g_10ea58 -
                         (intptr_t)(s->items_123b4a)),
                   (int)s->g_10ea58);
            printf("eaf8=%d eaf0=%d eb04=%d\n", s->g_10eaf8, s->g_10eaf0,
                   s->g_10eb04);
            printf("c944=%d c941=%u\n", (int)s->g_11c944, s->g_11c941);
            printf("play106758=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("biwk=%d sort=%d,%d ssgp=%d,%d\n",
                   s->button_info_window_key_count,
                   s->sort_all_item_inven_count,
                   s->sort_all_item_inven_param, s->ssgp_count,
                   s->ssgp_last_v);
        } else if (!strcmp(fn, "touch")) {
            /* touch (shopTouch @ELF 0x37510): mismos params de estado que
             * key + tx= ty= tst= (touch[0x10]) + screen_a= screen_b= pad=
             * + a4d= a4e= a50=. Salidas: estado + modo + rects= (log
             * closePointToRect) + biwt2= (buttonInfoWindowTouch2). */
            static unsigned char shop_tbuf[0x14];
            int tx = 0, ty = 0, tst = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];
                if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "page=", 5))
                    s->g_10ea3a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "tab=", 4))
                    s->g_10ea3b = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d2=", 5))
                    s->g_10e9d2 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4a=", 4))
                    s->g_10ea4a = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4b=", 4))
                    s->g_10ea4b = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4d=", 4))
                    s->g_10ea4d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4e=", 4))
                    s->g_10ea4e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4f=", 4))
                    s->g_10ea4f = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a50=", 4))
                    s->g_10ea50 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a51=", 4))
                    s->g_10ea51 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "eddc=", 5))
                    s->g_10eddc = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "eb04=", 5))
                    s->g_10eb04 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c918=", 5))
                    s->g_11c918 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c938=", 5))
                    s->g_11c938 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c941=", 5))
                    s->g_11c941 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "c944=", 5))
                    s->g_11c944 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ccad=", 5))
                    s->g_11ccad = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ccae=", 5))
                    s->g_11ccae = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "d9ef=", 5))
                    s->g_11d9ef = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "d9f0=", 5))
                    s->g_11d9f0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt0=", 5))
                    s->g_123b48 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt1=", 5))
                    s->g_122e06 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt2=", 5))
                    s->g_120644 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "items0=", 7))
                    combo_parse_hex(a + 7, shop_items0 + 0x6a * 2,
                                    0x6a * 10);
                else if (!strncmp(a, "items1=", 7))
                    combo_parse_hex(a + 7, shop_items1 + 0x6a * 2,
                                    0x6a * 10);
                else if (!strncmp(a, "items2=", 7))
                    combo_parse_hex(a + 7, shop_items2 + 0x6a * 2,
                                    0x6a * 10);
                else if (!strncmp(a, "screen_a=", 9))
                    s->screen_a = (int)strtol(a + 9, 0, 0);
                else if (!strncmp(a, "screen_b=", 9))
                    s->screen_b = (int)strtol(a + 9, 0, 0);
                else if (!strncmp(a, "pad=", 4))
                    s->is_pad = (int)strtol(a + 4, 0, 0);
            }
            *(int *)(shop_tbuf + 0) = tx;
            *(int *)(shop_tbuf + 4) = ty;
            shop_tbuf[0x10] = (unsigned char)tst;
            s->items_123b4a = shop_items0 + 0x6a * 2;
            s->items_122e08 = shop_items1 + 0x6a * 2;
            s->items_120646 = shop_items2 + 0x6a * 2;
            s->touch_1066d0 = shop_tbuf;
            shop_touch(s);
            printf("a3a=%u a3b=%u e9d2=%u\n", s->g_10ea3a, s->g_10ea3b,
                   s->g_10e9d2);
            printf("a3d=%u a3e=%u a4a=%u a4b=%u a4d=%u a4e=%u a4f=%u"
                   " a50=%u a51=%u\n",
                   s->g_10ea3d, s->g_10ea3e, s->g_10ea4a, s->g_10ea4b,
                   s->g_10ea4d, s->g_10ea4e, s->g_10ea4f, s->g_10ea50,
                   s->g_10ea51);
            printf("eddc=%d a58d=%d a58r=%d\n", s->g_10eddc,
                   (int)(s->g_10ea58 -
                         (intptr_t)(s->items_123b4a)),
                   (int)s->g_10ea58);
            printf("eaf8=%d eaf0=%d eb04=%d\n", s->g_10eaf8, s->g_10eaf0,
                   s->g_10eb04);
            printf("c944=%d c941=%u\n", (int)s->g_11c944, s->g_11c941);
            printf("play106758=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("sort=%d,%d ssgp=%d,%d\n",
                   s->sort_all_item_inven_count,
                   s->sort_all_item_inven_param, s->ssgp_count,
                   s->ssgp_last_v);
            printf("biwt2=%d", s->biwt2_count);
            if (s->biwt2_count > 0)
                printf(",%d,%d", s->biwt2_last_a, s->biwt2_last_b);
            printf("\n");
            printf("rects=%d", s->rect_count);
            for (i = 0; i < s->rect_count &&
                        i < (int)(sizeof s->rects / sizeof s->rects[0]);
                 i++)
                printf(";%d,%d,%d,%d", s->rects[i][0], s->rects[i][1],
                       s->rects[i][2], s->rects[i][3]);
            printf("\n");
        } else if (!strcmp(fn, "popup")) {
            /* popup (handleShopPopup @ELF 0x37b5c): fn= (param_1: 0/4/
             * 0xe/0xf/otro) + hooks scripted: qpk= (return de
             * questionPopupKey); estado: ede0= flg= kind= sort= money= rec_id=
             * rec_t= rec_cnt= id3= id4= pt= srcv=, mvfail= (inven_main lleno:
             * checkFullInven del moveItemShopToInven REAL u106 devuelve
             * 3 y el rsi del caller no se dispara) y cffail= (inven_main
             * lleno: checkFullInven REAL u107 devuelve 3 -> compra
             * sin_espacio; full=0/1 no existen: checkFullInven @0x65074
             * solo produce 2 o 3). Salidas: br= (rama),
             * contadores de hooks y spif= (0,a,msg,c,-1,1). */
            static uint8_t popup_kind;
            static int8_t popup_id3, popup_id4;
            static int32_t popup_money;
            static uint8_t popup_rec[0x20];
            static void *popup_item_struct[1];
            static int32_t popup_ptbl[0x40 + 0x40];
            static uint16_t popup_src[0x10 + 0x10];
            static intptr_t popup_src_holder;
            static intptr_t popup_dst_holder;
            static uint8_t popup_tab3[0x6a * 0x40];
            static uint8_t popup_tab4[0x6a * 0x40];
            int pfn = 0;
            int npt = 0, nsrc = 0;
            int popup_norec = 0;
            int popup_mvfail = 0;
            int popup_cffail = 0;
            int popup_remok = 0;
            int popup_i;
            s->bkey_1066f8 = &shop_bkey;
            s->keycode_1066f4 = &shop_keycode;
            memset(popup_rec, 0, sizeof popup_rec);
            memset(popup_ptbl, 0, sizeof popup_ptbl);
            memset(popup_src, 0, sizeof popup_src);
            memset(popup_tab3, 0, sizeof popup_tab3);
            memset(popup_tab4, 0, sizeof popup_tab4);
            memset(&inven_main[0][0], 0xff, sizeof inven_main);
            memset(&inven_stuff[0][0], 0xff, sizeof inven_stuff);
            memset(&inven_card[0][0], 0xff, sizeof inven_card);
            inven_main_max_size = INVEN_MAIN_SLOTS;
            inven_main_cur_size = 0;
            inven_stuff_max_size = INVEN_STUFF_SLOTS;
            inven_stuff_cur_size = 0;
            inven_card_max_size = INVEN_CARD_SLOTS;
            inven_card_cur_size = 0;
            popup_kind = 0;
            popup_id3 = 0;
            popup_id4 = 0;
            popup_money = 0;
            shop_popup_qpk_v = 0;
            shop_popup_price_v = 0;
            shop_popup_remret_v = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];
                if (!strncmp(a, "fn=", 3))
                    pfn = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qpk=", 4))
                    shop_popup_qpk_v = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "price=", 6))
                    shop_popup_price_v = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "remok=", 6))
                    popup_remok = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "cffail=", 7))
                    popup_cffail = (int)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "ede0=", 5))
                    s->g_10ede0 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "flg=", 4))
                    s->popup_flag = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "kind=", 5))
                    popup_kind = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "sort=", 5))
                    s->g_10ea51 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "money=", 6))
                    popup_money = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "rec_id=", 7))
                    popup_rec[0] = (uint8_t)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "rec_t=", 6))
                    popup_rec[0x12] = (uint8_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "rec_cnt=", 8)) {
                    int rc = (int)strtol(a + 8, 0, 0);

                    /* u107: +0x10 (count, i16) que lee el
                     * getItemSellPrice REAL @0x63b4c en la venta
                     * (mult del precio) */
                    popup_rec[0x10] = (uint8_t)(rc & 0xff);
                    popup_rec[0x11] = (uint8_t)((rc >> 8) & 0xff);
                }
                else if (!strncmp(a, "id3=", 4))
                    popup_id3 = (int8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "id4=", 4))
                    popup_id4 = (int8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "norec=", 6))
                    popup_norec = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "mvfail=", 7))
                    popup_mvfail = (int)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "pt=", 3)) {
                    const char *p = a + 3;

                    while (*p && npt < 0x40) {
                        popup_ptbl[0x40 + npt++] =
                            (int32_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "srcv=", 5)) {
                    const char *p = a + 5;

                    while (*p && nsrc < 0x10) {
                        popup_src[0x10 + nsrc++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                }
            }
            for (popup_i = 0; popup_i < 0x40; popup_i++) {
                                            /* records del tab con item
                                             * real 700 (ITEM_DATA type
                                             * 0x16, cat 0, b5 = 1 no
                                             * apilable; id no weapon):
                                             * moveItemShopToInven u106
                                             * real necesita un record
                                             * valido en tab[(s8)id3/4] */
                popup_tab3[popup_i * 0x6a] = 700 & 0xff;
                popup_tab3[popup_i * 0x6a + 1] = 700 >> 8;
                popup_tab4[popup_i * 0x6a] = 700 & 0xff;
                popup_tab4[popup_i * 0x6a + 1] = 700 >> 8;
            }
            if (popup_mvfail) {
                int mv_j;

                for (mv_j = 0; mv_j < INVEN_MAIN_SLOTS; mv_j++) {
                    inven_main[mv_j][0] = 1;    /* slots ocupados (id 1
                                                 * >= 0): searchEmptyIdx
                                                 * @0x627ae -> -1 y el
                                                 * move real u106 falla
                                                 * (return 0 @0x6558e).
                                                 * u107: cur NO se toca
                                                 * (queda 0) para que el
                                                 * checkFullInven REAL
                                                 * @0x65074 de la compra
                                                 * siga dando 2 */
                    inven_main[mv_j][1] = 0;
                }
            }
            if (popup_remok && (int8_t)s->g_10ea51 >= 0) {
                /* u108: prepara el slot REAL del inventario para que el
                 * removeItemFromInvenUseIdx REAL @0x62f88 del op popup
                 * tenga exito (rid == id): sin esto el inven esta vacio
                 * (0xffff) y devuelve 0 -> rollback. remret= ya no
                 * existe: el retorno es el de la funcion real. */
                int rk = (int8_t)s->g_10ea51;

                inven_main[rk][0] = popup_rec[0];
                inven_main[rk][1] = popup_rec[1];
                inven_main[rk][2] = popup_rec[0x10];
                inven_main[rk][3] = popup_rec[0x11];
            }
            if (popup_cffail) {
                int cf_j;

                for (cf_j = 0; cf_j < INVEN_MAIN_SLOTS; cf_j++) {
                    inven_main[cf_j][0] = 1;    /* slots ocupados: cur =
                                                 * max -> checkFullInven
                                                 * REAL @0x65074 devuelve
                                                 * 3 (b5 != 0: used+count
                                                 * > cap) y la compra
                                                 * cae en sin_espacio */
                    inven_main[cf_j][1] = 0;
                }
                inven_main_cur_size = inven_main_max_size;
            }
            s->g_11c918 = popup_kind;       /* *(u8*)0x11c918 = kind (el
                                             * mismo byte que kind_ptr:
                                             * GOT 0x79554 -> 0x11c918; lo
                                             * relee moveItemShopToInven
                                             * u106 @0x654ea) */
            s->g_11d9f0 = (intptr_t)popup_tab3;     /* *(GOT 0x79754) */
            s->g_11ccae = (intptr_t)popup_tab4;     /* *(GOT 0x7975c) */
            popup_item_struct[0] = popup_norec ? NULL : popup_rec;
            s->item_ptr = (const void *const *)popup_item_struct;
            s->kind_ptr = &popup_kind;
            s->price_table = popup_ptbl + 0x40;
            popup_src_holder = (intptr_t)(popup_src + 0x10);
            s->src_ptr = &popup_src_holder;
            s->dst_ptr = &popup_dst_holder;
            s->money_ptr = &popup_money;
            s->shop3_ptr = &popup_id3;
            s->shop4_ptr = &popup_id4;
            s->question_popup_key = shop_popup_qpk;
            /* u108: remove_item_from_inven_use_idx ya NO se asigna aqui ->
             * popup_remove_item llama la REAL @0x62f88 (remok= prepara el
             * slot real; idx = (s8)*0x10ea51 < 0 o slot vacio -> 0 ->
             * rollback de la venta). */
            /* u107 PASO C: get_item_sell_price ya NO se asigna aqui ->
             * popup_get_sell_price llama item_sell_price REAL (bl
             * 0x63b4c @0x37ccc); precio sale de ITEM_DATA/ITEM_PRICE_DATA
             * + rec_cnt= (+0x10) y rec_t= (+0x12 = plus, el MISMO byte
             * que lee el mult-tab de compra @0x37bec, como en el juego). */
            shop_popup(s, pfn);
            printf("br=%s\n",
                   pfn == 0 ? "shop" : pfn == 4 ? "question"
                   : pfn == 0xe ? "buymulti" : pfn == 0xf ? "sellmulti"
                   : "base");
            printf("dqp=%d qpt=%d qpk=%d dbp=%d dbmp=%d bmt=%d bmk=%d"
                   " dsmp=%d smt=%d smk=%d\n",
                   s->dqp_count, s->qpt_count, s->qpk_count, s->dbp_count,
                   s->dbmp_count, s->bmt_count, s->bmk_count,
                   s->dsmp_count, s->smt_count, s->smk_count);
            printf("gisp=%d rmm=%d,%d,%d rem=%d,%d,%d cfi=%d,%d\n",
                   s->gisp_count, s->rmm_count, s->rmm_last_price,
                   s->rmm_last_flag, s->rem_count, s->rem_last_id,
                   s->rem_last_sort, s->cfi_count, s->cfi_last_id);
            printf("pit=%d,%d mist=%d,%d rsi=%d,%d\n",
                   s->pit_count, s->pit_last_id, s->mist_count,
                   s->mist_last_id, s->rsi_count, s->rsi_last_id);
            printf("spif=%d,%d,%d,%d,%d,%d\n", s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("dste=%d\n", (int)(popup_dst_holder != 0));
        } else if (!strcmp(fn, "invdraw")) {
            /* invdraw (drawShopInventory @ELF 0x36304): px/py de la
             * ventana + estado inyectable. Salidas: ops= (log de ops
             * GRP en orden), nm= (offset del ultimo strcpy) e idlw=
             * (desplazamiento del holder de idlist tras el run). */
            static uint32_t inv_assets[0x94 / 4];
            static uint8_t inv_recs_a[0x10 * 0x6a];
            static uint8_t inv_recs_b[0x10 * 0x6a];
            static uint8_t inv_cnt_a, inv_cnt_b, inv_cnt_c;
            static uint8_t inv_cur_a, inv_cur_b, inv_cur_c;
            static int32_t inv_flag;
            static char inv_namebuf[0x40];
            static uint8_t inv_itemdb[0x180 + 0x300];
            static int32_t inv_sprtab[0x80 + 0x100];
            static int16_t inv_idl[0x10];
            static intptr_t inv_idl_var, inv_idl_init;
            static int32_t inv_gold_y, inv_gold_val;
            int px = 0, py = 0;
            int itab = 0, img_sel = 0, img_emp = 0;
            int idlv0 = 0, nidb = 0, nidl = 0;
            int k;

            shop_inv_ops[0] = '\0';
            shop_inv_slen_v = 0;
            shop_inv_wear_v = 1;
            memset(inv_assets, 0, sizeof inv_assets);
            memset(inv_recs_a, 0, sizeof inv_recs_a);
            memset(inv_recs_b, 0, sizeof inv_recs_b);
            memset(inv_itemdb, 0, sizeof inv_itemdb);
            memset(inv_sprtab, 0, sizeof inv_sprtab);
            memset(inv_idl, 0, sizeof inv_idl);
            inv_cnt_a = inv_cnt_b = inv_cnt_c = 0;
            inv_cur_a = inv_cur_b = inv_cur_c = 0;
            inv_flag = 0;
            inv_gold_y = 0;
            inv_gold_val = 0;
            inv_namebuf[0] = '\0';
            for (k = 4; k < argc; k++) {
                const char *a = argv[k];
                if (!strncmp(a, "x=", 2))
                    px = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "y=", 2))
                    py = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "itab=", 5))
                    itab = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "img_sel=", 8))
                    img_sel = (int)strtol(a + 8, 0, 0);
                else if (!strncmp(a, "img_emp=", 8))
                    img_emp = (int)strtol(a + 8, 0, 0);
                else if (!strncmp(a, "cnta=", 5))
                    inv_cnt_a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cura=", 5))
                    inv_cur_a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cntb=", 5))
                    inv_cnt_b = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "curb=", 5))
                    inv_cur_b = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cntc=", 5))
                    inv_cnt_c = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "curc=", 5))
                    inv_cur_c = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "flag=", 5))
                    inv_flag = (int32_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "slen=", 5))
                    shop_inv_slen_v = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "wear=", 5))
                    shop_inv_wear_v = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "gy=", 3))
                    inv_gold_y = (int32_t)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "gv=", 3))
                    inv_gold_val = (int32_t)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "idlv0=", 6))
                    idlv0 = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "idb=", 4)) {
                    const char *p = a + 4;

                    while (*p && nidb < 0x40) {
                        long id = strtol(p, (char **)&p, 0);
                        long row = 0, type = 0;

                        if (*p == ':') {
                            row = strtol(p + 1, (char **)&p, 0);
                            if (*p == ':')
                                type = strtol(p + 1, (char **)&p, 0);
                        }
                        if (*p == ',')
                            p++;
                        inv_itemdb[0x180 + id * 9 + 3] = (uint8_t)row;
                        inv_itemdb[0x180 + id * 9 + 8] = (uint8_t)type;
                        nidb++;
                    }
                } else if (!strncmp(a, "spr=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x100) {
                        inv_sprtab[0x80 + ns++] =
                            (int32_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "idl=", 4)) {
                    const char *p = a + 4;

                    while (*p && nidl < 0x10) {
                        inv_idl[nidl++] =
                            (int16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "resa=", 5) ||
                           !strncmp(a, "resb=", 5)) {
                    uint8_t *dst = a[3] == 'a' ? inv_recs_a : inv_recs_b;
                    const char *p = a + 5;
                    int nr = 0;

                    while (*p && nr < 0x10) {
                        long id = strtol(p, (char **)&p, 0);
                        long col = 0;

                        if (*p == ':')
                            col = strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        dst[nr * 0x6a] = (uint8_t)(id & 0xff);
                        dst[nr * 0x6a + 1] = (uint8_t)((id >> 8) & 0xff);
                        dst[nr * 0x6a + 0x12] = (uint8_t)col;
                        nr++;
                    }
                }
            }
            inv_assets[0x8c / 4] = (uint32_t)img_emp;
            inv_assets[0x90 / 4] = (uint32_t)img_sel;
            inv_idl_var = (intptr_t)(inv_idl + idlv0);
            inv_idl_init = (intptr_t)inv_idl;
            s->inv_tab = (const uint8_t *)&itab;
            s->inv_assets = inv_assets;
            s->inv_recs_a = inv_recs_a;
            s->inv_cnt_a = &inv_cnt_a;
            s->inv_cur_a = &inv_cur_a;
            s->inv_recs_b = inv_recs_b;
            s->inv_cnt_b = &inv_cnt_b;
            s->inv_cur_b = &inv_cur_b;
            s->inv_cnt_c = &inv_cnt_c;
            s->inv_cur_c = &inv_cur_c;
            s->inv_flag = &inv_flag;
            s->inv_namebuf = inv_namebuf;
            s->inv_itemdb = inv_itemdb + 0x180;
            s->inv_sprtab = inv_sprtab + 0x80;
            s->inv_idlist_var = &inv_idl_var;
            s->inv_idlist_init = &inv_idl_init;
            s->inv_gold_y = &inv_gold_y;
            s->inv_gold_val = &inv_gold_val;
            s->grp_set_color = inv_set_color;
            s->grp_set_alpha = inv_set_alpha;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image = inv_draw_image;
            s->draw_game_ui_active_box = inv_active_box;
            s->get_image_string_length = inv_str_len;
            s->get_item_str_color = inv_item_str_color;
            s->gl_draw_string = inv_draw_string;
            s->check_wear_item_inven = inv_check_wear;
            s->grp_draw_sub_image = inv_draw_sub;
            s->draw_gold = inv_draw_gold;
            shop_inventory_draw(s, px, py);
            printf("ops=%s\n", shop_inv_ops);
            printf("nm=%d gsc=%d gsa=%d gss=%d gfb=%d gdi=%d gab=%d"
                   " gisl=%d gisc=%d gds=%d cwi=%d gsi=%d dg=%d,%d,%d\n",
                   s->inv_name_last, s->gsc_count, s->gsa_count,
                   s->gss_count, s->gfb_count, s->gdi_count, s->gab_count,
                   s->gisl_count, s->gisc_count, s->gds_count,
                   s->cwi_count, s->gsi_count, s->dg_count,
                   s->dg_last[1], s->dg_last[2]);
            printf("idlw=%d\n",
                   (int)(inv_idl_var - (intptr_t)inv_idl));
        } else if (!strcmp(fn, "draw")) {
            /* draw (drawShop @ELF 0x36928): estado inyectable de la
             * ventana de tienda. Salidas: ops= (log GRP en orden),
             * buf= (namebuf tras el run: precio formateado o nombre),
             * ipw= (offset del write-back *item_ptr en venta), gsp=
             * (retorno de getItemSellPrice) y contadores. */
            static uint8_t ds_page[0x10 * 0x6a];
            static uint8_t ds_recs_a[0x10 * 0x6a];
            static uint8_t ds_recs_b[0x10 * 0x6a];
            static uint8_t ds_cnt_p1, ds_cnt_p2, ds_cnt_p0;
            static uint8_t ds_cnt_a, ds_cnt_b, ds_cnt_c;
            static uint8_t ds_cur_a, ds_cur_b, ds_cur_c;
            static uint8_t ds_tab, ds_kind, ds_sort, ds_itab;
            static int32_t ds_w, ds_h, ds_split, ds_cancel, ds_flag;
            static int32_t ds_ptab[0x80 + 0x100];
            static int16_t ds_idl[0x10];
            static intptr_t ds_idl_var, ds_idl_init;
            static char ds_namebuf[0x40];
            static const void *ds_iptr;
            int mode = 1, gisp = 0, idlv0 = 0;
            int nidl = 0;
            int k;

            shop_inv_ops[0] = '\0';
            memset(ds_page, 0, sizeof ds_page);
            memset(ds_recs_a, 0, sizeof ds_recs_a);
            memset(ds_recs_b, 0, sizeof ds_recs_b);
            memset(ds_ptab, 0, sizeof ds_ptab);
            memset(ds_idl, 0, sizeof ds_idl);
            ds_cnt_p1 = ds_cnt_p2 = ds_cnt_p0 = 0;
            ds_cnt_a = ds_cnt_b = ds_cnt_c = 0;
            ds_cur_a = ds_cur_b = ds_cur_c = 0;
            ds_tab = ds_kind = ds_sort = ds_itab = 0;
            ds_w = ds_h = ds_split = ds_cancel = ds_flag = 0;
            ds_namebuf[0] = '\0';
            shop_draw_gsp_v = 0;
            for (k = 4; k < argc; k++) {
                const char *a = argv[k];

                if (!strncmp(a, "tab=", 4))
                    ds_tab = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "mode=", 5))
                    mode = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kind=", 5))
                    ds_kind = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "sort=", 5))
                    ds_sort = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "itab=", 5))
                    ds_itab = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "w=", 2))
                    ds_w = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "h=", 2))
                    ds_h = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    ds_split = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "cancel=", 7))
                    ds_cancel = (int32_t)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "flag=", 5))
                    ds_flag = (int32_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt1=", 5))
                    ds_cnt_p1 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt2=", 5))
                    ds_cnt_p2 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt0=", 5))
                    ds_cnt_p0 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnta=", 5))
                    ds_cnt_a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cura=", 5))
                    ds_cur_a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cntb=", 5))
                    ds_cnt_b = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "curb=", 5))
                    ds_cur_b = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cntc=", 5))
                    ds_cnt_c = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "curc=", 5))
                    ds_cur_c = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "gisp=", 5)) {
                    gisp = (int)strtol(a + 5, 0, 0);
                    shop_draw_gsp_v = gisp;
                } else if (!strncmp(a, "idlv0=", 6))
                    idlv0 = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "spr=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x100) {
                        ds_ptab[0x80 + ns++] =
                            (int32_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "idl=", 4)) {
                    const char *p = a + 4;

                    while (*p && nidl < 0x10) {
                        ds_idl[nidl++] =
                            (int16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "resa=", 5) ||
                           !strncmp(a, "resb=", 5)) {
                    uint8_t *dst = a[3] == 'a' ? ds_recs_a : ds_recs_b;
                    const char *p = a + 5;
                    int nr = 0;

                    while (*p && nr < 0x10) {
                        long id = strtol(p, (char **)&p, 0);
                        long col = 0;

                        if (*p == ':')
                            col = strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        dst[nr * 0x6a] = (uint8_t)(id & 0xff);
                        dst[nr * 0x6a + 1] = (uint8_t)((id >> 8) & 0xff);
                        dst[nr * 0x6a + 0x12] = (uint8_t)col;
                        nr++;
                    }
                }
            }
            ds_idl_var = (intptr_t)(ds_idl + idlv0);
            ds_idl_init = (intptr_t)ds_idl;
            s->ds_tab_ptr = &ds_tab;
            s->ds_cnt_p1 = &ds_cnt_p1;
            s->ds_cnt_p2 = &ds_cnt_p2;
            s->ds_cnt_p0 = &ds_cnt_p0;
            s->ds_w = &ds_w;
            s->ds_h = &ds_h;
            s->ds_split = &ds_split;
            s->ds_cancel_flag = &ds_cancel;
            s->items_122e08 = ds_page;
            s->items_120646 = ds_page;
            s->items_123b4a = ds_page;
            s->popup_flag = (uint8_t)mode;
            s->g_10ea51 = ds_sort;
            s->kind_ptr = &ds_kind;
            s->inv_tab = (const uint8_t *)&ds_itab;
            s->inv_flag = &ds_flag;
            s->inv_namebuf = ds_namebuf;
            s->inv_recs_a = ds_recs_a;
            s->inv_cnt_a = &ds_cnt_a;
            s->inv_cur_a = &ds_cur_a;
            s->inv_recs_b = ds_recs_b;
            s->inv_cnt_b = &ds_cnt_b;
            s->inv_cur_b = &ds_cur_b;
            s->inv_cnt_c = &ds_cnt_c;
            s->inv_cur_c = &ds_cur_c;
            s->price_table = ds_ptab + 0x80;
            s->inv_idlist_var = &ds_idl_var;
            s->inv_idlist_init = &ds_idl_init;
            s->item_ptr = &ds_iptr;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->gl_set_font_type = ds_font_h;
            s->draw_thick_string = ds_thick_h;
            s->draw_my_inventory_on_menu = ds_mi_h;
            s->grp_draw_shop_inventory = ds_si_h;
            s->draw_item_simple_info2 = ds_dis2_h;
            s->draw_item_simple_info_using_item_id = ds_disi_h;
            s->draw_cancel_button = ds_cb_h;
            s->get_sell_price = ds_gsp_h;
            s->grp_set_color = inv_set_color;
            s->grp_fill_box = inv_fill_box;
            s->gl_draw_string = inv_draw_string;
            shop_draw(s);
            printf("ops=%s\n", shop_inv_ops);
            printf("buf=%s ipw=%d gsp=%d U=%d W=%d n=%d T=%d M=%d"
                   " X=%d I2=%d I3=%d C=%d gsc=%d gfb=%d gds=%d\n",
                   ds_namebuf, s->ds_ipw_last, s->gsp_last,
                   s->dgx_count, s->dgw_count, s->gsft_count,
                   s->dts_count, s->mi_count, s->si_count,
                   s->dis2_count, s->disi_count, s->cb_count,
                   s->gsc_count, s->gfb_count, s->gds_count);
        } else if (!strcmp(fn, "alchemy")) {
            /* shop alchemy [k=v ...] — checkCraftAlchemy @0x283b0 +
             * getCheckCraftAlchemy @0x284bc. rec=: 7 u16 por receta
             * (w0, id0,n0, id1,n1, id2,n2), hasta 0x22 recetas (stride
             * 0xe). gold=: s8 por receta (need_gold[0x22]). money=:
             * *money_ptr. cntstuff=/cntcard=/cntmain=: (s8)*count
             * segun tipo (stuff/card/main). types= id:ret lista de
             * getItemInvenType; have= id:cnt lista de
             * getItemTotalCount. get=: indice para la lectura de
             * getCheckCraftAlchemy. Salida chk= (0x22 valores), ops=
             * (tokens c/t/k) y contadores giit=/gitc=/gsc=. */
            static uint16_t al_rec[0x22 * 7];
            static signed char al_gold[0x22];
            static unsigned char al_chk[0x22];
            static unsigned char al_inv[4];
            static int money_v;
            static unsigned char cnt_stuff, cnt_card, cnt_main;
            int get_idx = -1;

            memset(al_rec, 0, sizeof al_rec);
            memset(al_inv, 0, sizeof al_inv);
            memset(al_gold, 0, sizeof al_gold);
            memset(al_chk, 0, sizeof al_chk);
            money_v = 0;
            cnt_stuff = cnt_card = cnt_main = 0;
            ds_al_ntypes = 0;
            ds_al_nhave = 0;
            shop_inv_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int nr = 0;

                    while (*p && nr < 0x22 * 7) {
                        al_rec[nr++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "gold=", 5)) {
                    const char *p = a + 5;
                    int ng = 0;

                    while (*p && ng < 0x22) {
                        al_gold[ng++] =
                            (signed char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "money=", 6))
                    money_v = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "cntstuff=", 9))
                    cnt_stuff = (uint8_t)strtol(a + 9, 0, 0);
                else if (!strncmp(a, "cntcard=", 8))
                    cnt_card = (uint8_t)strtol(a + 8, 0, 0);
                else if (!strncmp(a, "cntmain=", 8))
                    cnt_main = (uint8_t)strtol(a + 8, 0, 0);
                else if (!strncmp(a, "types=", 6) ||
                         !strncmp(a, "have=", 5)) {
                    int *dst = a[0] == 't' ? ds_al_types[0]
                                           : ds_al_have[0];
                    int *cnt = a[0] == 't' ? &ds_al_ntypes
                                           : &ds_al_nhave;
                    const char *p = a + (a[0] == 't' ? 6 : 5);

                    while (*p && *cnt < 64) {
                        dst[*cnt * 2] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            dst[*cnt * 2 + 1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        (*cnt)++;
                    }
                } else if (!strncmp(a, "get=", 4))
                    get_idx = (int)strtol(a + 4, 0, 0);
            }
            s->al_recipes = (const uint8_t *)al_rec;
            s->al_need_gold = (const uint8_t *)al_gold;
            s->al_check = al_chk;
            s->al_cnt_stuff = &cnt_stuff;
            s->al_cnt_card = &cnt_card;
            s->ds_cnt_p0 = &cnt_main;
            s->money_ptr = &money_v;
            s->items_122e08 = al_inv;
            s->items_120646 = al_inv;
            s->items_123b4a = al_inv;
            s->get_item_inven_type = ds_giit_h;
            s->get_item_total_count = ds_gitc_h;
            s->grp_set_color = inv_set_color;
            shop_check_craft_alchemy(s);
            printf("chk=");
            for (i = 0; i < 0x22; i++)
                printf("%s%d", i ? "," : "", al_chk[i]);
            printf("\nops=%s\n", shop_inv_ops);
            printf("giit=%d gitc=%d gsc=%d\n", s->giit_count,
                   s->gitc_count, s->gsc_count);
            if (get_idx >= 0)
                printf("get=%d\n",
                       shop_get_check_craft_alchemy(s, get_idx));
        } else if (!strcmp(fn, "crystal")) {
            /* shop crystal [k=v ...] — checkCraftCrystal @0x2834c +
             * getCheckCraftCrystal @0x283a0. ids=: u16 por entrada
             * (id en +2 de cada bloque de stride 0xe), hasta 0x30.
             * cnt=: (s8)**(0x794b0). have=: id:cnt lista de
             * getItemTotalCount. get=: indice del getter. Salida
             * chk= (0x30 valores), ops= (tokens k) y gitc=. */
            static uint8_t cr_rec[0x30 * 0xe];
            static uint8_t cr_chk[0x30];
            static uint8_t cr_inv[4];
            static uint8_t cr_cnt;
            int get_idx = -1;

            memset(cr_rec, 0, sizeof cr_rec);
            memset(cr_chk, 0, sizeof cr_chk);
            memset(cr_inv, 0, sizeof cr_inv);
            cr_cnt = 0;
            ds_al_nhave = 0;
            shop_inv_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "ids=", 4)) {
                    const char *p = a + 4;
                    int ni = 0;

                    while (*p && ni < 0x30) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        cr_rec[ni * 0xe + 2] =
                            (uint8_t)(v & 0xff);
                        cr_rec[ni * 0xe + 3] =
                            (uint8_t)((v >> 8) & 0xff);
                        if (*p == ',')
                            p++;
                        ni++;
                    }
                } else if (!strncmp(a, "cnt=", 4))
                    cr_cnt = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "have=", 5)) {
                    const char *p = a + 5;

                    while (*p && ds_al_nhave < 64) {
                        ds_al_have[ds_al_nhave][0] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            ds_al_have[ds_al_nhave][1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        ds_al_nhave++;
                    }
                } else if (!strncmp(a, "get=", 4))
                    get_idx = (int)strtol(a + 4, 0, 0);
            }
            s->cr_recipes = cr_rec;
            s->cr_cnt = &cr_cnt;
            s->cr_check = cr_chk;
            s->items_120646 = cr_inv;
            s->get_item_total_count = ds_gitc_h;
            shop_check_craft_crystal(s);
            printf("chk=");
            for (i = 0; i < 0x30; i++)
                printf("%s%d", i ? "," : "", cr_chk[i]);
            printf("\nops=%s\n", shop_inv_ops);
            printf("gitc=%d\n", s->gitc_count);
            if (get_idx >= 0)
                printf("get=%d\n",
                       shop_get_check_craft_crystal(s, get_idx));
        } else if (!strcmp(fn, "ccpop")) {
            /* shop ccpop [k=v ...] — drawCraftCrystalPopup @0x2f684.
             * ax=/ay=: *(area+8)/+(0xc) de getPopupArea. split= yb=:
             * valores de doble indireccion (slots 0x79210 y 0x79214).
             * idx=: (s8)**(0x796fc). rec=:
             * u16 flat (7 por receta, stride 0xe). cnt=: (s8)*cr_cnt.
             * have=: id:cnt de getItemTotalCount. img=: *(assets
             * 0x792d4+0xc4). typ=/spt=: itemdb[+8] y sprtab[typ].
             * dbr=: itemdb[+3]. Salida ops= (U/W/A/4/c/d/I/J), buf=
             * (sprintf "%d/%d"), have= y contadores gpa=/gia=/dic=/
             * I=/J=/gsc=/gds=/gitc=. */
            static uint16_t ccp_rec[0x30 * 7];
            static unsigned char ccp_db[9 * 64];
            static int ccp_assets[0x32];
            static int ccp_spr[128];
            static char ccp_narea[0x2d * 32768 + 0x2d * 64];
            char *ccp_nbase = ccp_narea + 0x2d * 32768;
            static char ccp_namebuf[0x40];
            static unsigned char ccp_inv[4];
            static unsigned char ccp_cntb;
            static signed char ccp_idxv;
            static int32_t ccp_splitv, ccp_ybv;
            int img = 0, typ = 0, spt = 0, dbr = 0;

            memset(ccp_rec, 0, sizeof ccp_rec);
            memset(ccp_db, 0, sizeof ccp_db);
            memset(ccp_assets, 0, sizeof ccp_assets);
            memset(ccp_spr, 0, sizeof ccp_spr);
            memset(ccp_narea, 0, sizeof ccp_narea);
            memset(ccp_namebuf, 0, sizeof ccp_namebuf);
            memset(ccp_inv, 0, sizeof ccp_inv);
            ccp_cntb = 0;
            ccp_idxv = 0;
            ccp_splitv = 0;
            ccp_ybv = 0;
            ccp_area[0] = ccp_area[1] = 0;
            ccp_area[2] = ccp_area[3] = 0;
            ds_al_nhave = 0;
            shop_inv_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "ax=", 3))
                    ccp_area[2] = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ay=", 3))
                    ccp_area[3] = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    ccp_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "yb=", 3))
                    ccp_ybv = (int32_t)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "idx=", 4))
                    ccp_idxv = (signed char)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int nr = 0;

                    while (*p && nr < 0x30 * 7) {
                        ccp_rec[nr++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "cnt=", 4))
                    ccp_cntb = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "have=", 5)) {
                    const char *p = a + 5;

                    while (*p && ds_al_nhave < 64) {
                        ds_al_have[ds_al_nhave][0] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            ds_al_have[ds_al_nhave][1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        ds_al_nhave++;
                    }
                } else if (!strncmp(a, "img=", 4))
                    img = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "typ=", 4))
                    typ = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "spt=", 4))
                    spt = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "dbr=", 4))
                    dbr = (int)strtol(a + 4, 0, 0);
            }
            {
                int id_cnt = (int16_t)ccp_rec[ccp_idxv * 7 + 1];

                if (id_cnt >= 0 && id_cnt < 64) {
                    ccp_db[id_cnt * 9 + 3] = (uint8_t)dbr;
                    ccp_db[id_cnt * 9 + 8] = (uint8_t)typ;
                }
                if (typ >= 0 && typ < 128)
                    ccp_spr[typ] = spt;
            }
            ccp_assets[0x31] = img;
            s->get_popup_area = ccp_gpa_h;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->draw_image_alphabet = ccp_dia_h;
            s->draw_item_simple_info_using_item_id_for_craft =
                ccp_dic_h;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->cr_recipes = (const uint8_t *)ccp_rec;
            s->ccp_idx_ptr = (const uint8_t *)&ccp_idxv;
            s->ccp_ybase = &ccp_ybv;
            s->ds_split = &ccp_splitv;
            s->cr_cnt = &ccp_cntb;
            s->items_120646 = ccp_inv;
            s->get_item_total_count = ds_gitc_h;
            s->inv_namebuf = ccp_namebuf;
            s->inv_namebase = ccp_nbase;
            s->inv_assets = (const uint32_t *)ccp_assets;
            s->inv_itemdb = ccp_db;
            s->inv_sprtab = (const int32_t *)ccp_spr;
            s->get_item_str_color = inv_item_str_color;
            s->get_image_string_length = inv_str_len;
            s->grp_set_color = inv_set_color;
            s->gl_draw_string = inv_draw_string;
            shop_draw_craft_crystal_popup(s);
            printf("ops=%s\n", shop_inv_ops);
            printf("buf=%s have=%d gpa=%d gia=%d dic=%d I=%d J=%d"
                   " gsc=%d gds=%d gitc=%d gisl=%d gisc=%d\n",
                   ccp_namebuf, s->gitc_last, s->gpa_count,
                   s->gia_count, s->dic_count, s->gdi5_count,
                   s->gsi9_count, s->gsc_count, s->gds_count,
                   s->gitc_count, s->gisl_count, s->gisc_count);
        } else if (!strcmp(fn, "cipop")) {
            /* shop cipop [k=v ...] — drawCraftItemPopup @0x2f864.
             * ax=/ay=/split=/yb=/idx=: como ccpop. rec=: u16 flat (7
             * por receta, tabla de alquimia 0x79618). chk=: byte
             * *(GOT 0x794c0)[idx] (0 = NO craftable). msg=: texto
             * para la tabla de mensajes (stride 0x31, GOT 0x797a0).
             * types=/have=: scripting de getItemInvenType/
             * getItemTotalCount. cntp1=/cntp2=/cntp0=: counts de
             * pagina (0x794ac/0x794b0/0x792e4). Salida ops= (U/W/A/4/
             * t/k/c/d), buf=, giit=/gitc=/gsc=/gds=. */
            static uint16_t cip_rec[0x22 * 7];
            static char cip_msg[0x31 * 4];
            /* guarda delante de nbase: el asm hace strcpy(namebuf,
             * namebase + 0x2d*(s16)id) SIN condicion (@0x2f978), y un
             * id negativo lee antes de la tabla (memoria mapeada en el
             * binario real); la zona guarda (puesta a 0) hace valida
             * esa lectura para cualquier id s16. */
            static uint8_t cip_db[64 * 9];
            static int32_t cip_spr[128];
            static char cip_narea[0x2d * 32768 + 0x2d * 64];
            char *cip_nbase = cip_narea + 0x2d * 32768;
            static char cip_namebuf[0x40];
            static unsigned char cip_inv[4];
            static uint8_t cip_checkv[0x22];
            static uint8_t cip_c1, cip_c2, cip_c0;
            static signed char cip_idxv;
            static int32_t cip_splitv, cip_ybv;
            int chkv = 0;

            memset(cip_rec, 0, sizeof cip_rec);
            memset(cip_msg, 0, sizeof cip_msg);
            memset(cip_db, 0, sizeof cip_db);
            memset(cip_spr, 0, sizeof cip_spr);
            memset(cip_narea, 0, sizeof cip_narea);
            memset(cip_namebuf, 0, sizeof cip_namebuf);
            memset(cip_inv, 0, sizeof cip_inv);
            memset(cip_checkv, 0, sizeof cip_checkv);
            cip_c1 = cip_c2 = cip_c0 = 0;
            cip_idxv = 0;
            cip_splitv = 0;
            cip_ybv = 0;
            ccp_area[0] = ccp_area[1] = 0;
            ccp_area[2] = ccp_area[3] = 0;
            ds_al_ntypes = 0;
            ds_al_nhave = 0;
            shop_inv_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "ax=", 3))
                    ccp_area[2] = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ay=", 3))
                    ccp_area[3] = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    cip_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "yb=", 3))
                    cip_ybv = (int32_t)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "idx=", 4))
                    cip_idxv = (signed char)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int nr = 0;

                    while (*p && nr < 0x22 * 7) {
                        cip_rec[nr++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "chk=", 4))
                    chkv = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "msg=", 4))
                    snprintf(cip_msg + (cip_idxv & 3) * 0x31,
                             0x30, "%s", a + 4);
                else if (!strncmp(a, "types=", 6)) {
                    const char *p = a + 6;

                    while (*p && ds_al_ntypes < 64) {
                        ds_al_types[ds_al_ntypes][0] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            ds_al_types[ds_al_ntypes][1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        ds_al_ntypes++;
                    }
                } else if (!strncmp(a, "have=", 5)) {
                    const char *p = a + 5;

                    while (*p && ds_al_nhave < 64) {
                        ds_al_have[ds_al_nhave][0] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            ds_al_have[ds_al_nhave][1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        ds_al_nhave++;
                    }
                } else if (!strncmp(a, "cntp1=", 6))
                    cip_c1 = (uint8_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "cntp2=", 6))
                    cip_c2 = (uint8_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "cntp0=", 6))
                    cip_c0 = (uint8_t)strtol(a + 6, 0, 0);
            }
            if (cip_idxv >= 0 &&
                cip_idxv < (int)sizeof cip_checkv)
                cip_checkv[cip_idxv] = (uint8_t)chkv;
            s->get_popup_area = ccp_gpa_h;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->draw_image_alphabet = ccp_dia_h;
            s->draw_item_simple_info_using_item_id_for_craft =
                ccp_dic_h;
            s->al_recipes = (const uint8_t *)cip_rec;
            s->ccp_idx_ptr = (const uint8_t *)&cip_idxv;
            s->ccp_ybase = &cip_ybv;
            s->ds_split = &cip_splitv;
            s->cip_check = cip_checkv;
            s->cip_msgtbl = cip_msg;
            s->inv_namebuf = cip_namebuf;
            s->inv_namebase = cip_nbase;
            s->inv_itemdb = cip_db;
            s->inv_sprtab = cip_spr;
            s->get_item_str_color = inv_item_str_color;
            s->get_image_string_length = inv_str_len;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->items_122e08 = cip_inv;
            s->items_120646 = cip_inv;
            s->items_123b4a = cip_inv;
            s->ds_cnt_p1 = &cip_c1;
            s->ds_cnt_p2 = &cip_c2;
            s->ds_cnt_p0 = &cip_c0;
            s->get_item_inven_type = ds_giit_h;
            s->get_item_total_count = ds_gitc_h;
            s->grp_set_color = inv_set_color;
            s->gl_draw_string = inv_draw_string;
            shop_draw_craft_item_popup(s);
            printf("ops=%s\n", shop_inv_ops);
            printf("buf=%s giit=%d gitc=%d gsc=%d gds=%d gisl=%d"
                   " gisc=%d\n", cip_namebuf, s->giit_count,
                   s->gitc_count, s->gsc_count, s->gds_count,
                   s->gisl_count, s->gisc_count);
        } else if (!strcmp(fn, "dicinfo")) {
            /* shop dicinfo [k=v ...] — drawItemSimpleInfoUsingItemId
             * ForCraft @0x2f5bc. id=/y=: args r0/r2 (r1 SIN uso en el
             * asm). split=: *ds_split (GOT 0x79210). slen=: retorno de
             * getImageStringLength (bl 0x61e64). scol=: retorno de
             * getItemStrColor (bl 0x29b40; se ignora si db[9id+1]==0,
             * color default 0x84ff). db=: bytes planos (9 por entrada,
             * itemdb GOT 0x792e0). spt=: sprtab (GOT 0x792dc, con
             * guarda delante para indices s8 negativos). names=:
             * registros de 0x2d separados por '|' (namebase 0x792fc).
             * Salida ops= (g/l/J/c/d), buf= (namebuf tras el strcpy)
             * y contadores gisl=/gisc=/J=/gsc=/gds=. */
            static uint8_t dic_db[64 * 9];
            static int32_t dic_sprarea[32768 + 128];
            int32_t *dic_spr = dic_sprarea + 32768;
            static char dic_narea[0x2d * 32768 + 0x2d * 8];
            char *dic_nbase = dic_narea + 0x2d * 32768;
            static char dic_namebuf[0x40];
            int dic_id = 0, dic_y = 0, dic_split = 0, nodb = 0;
            int nd = 0, ns = 0;

            memset(dic_db, 0, sizeof dic_db);
            memset(dic_sprarea, 0, sizeof dic_sprarea);
            memset(dic_narea, 0, sizeof dic_narea);
            memset(dic_namebuf, 0, sizeof dic_namebuf);
            shop_inv_scol_v = 0;
            shop_inv_slen_v = 0;
            shop_inv_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "id=", 3))
                    dic_id = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "y=", 2))
                    dic_y = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    dic_split = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "slen=", 5))
                    shop_inv_slen_v = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "scol=", 5))
                    shop_inv_scol_v = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "nodb=", 5))
                    nodb = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;

                    while (*p && nd < 64 * 9) {
                        dic_db[nd++] =
                            (uint8_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;

                    while (*p && ns < 128) {
                        dic_spr[ns++] =
                            (int32_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int rec = 0, col = 0;

                    while (*p && rec < 64) {
                        if (*p == '|') {
                            p++;
                            rec++;
                            col = 0;
                        } else if (col < 0x2d) {
                            dic_nbase[rec * 0x2d + col++] = *p++;
                        } else {
                            p++;
                        }
                    }
                }
            }
            if (!nodb)
                s->inv_itemdb = dic_db;
            s->inv_sprtab = dic_spr;
            s->ds_split = &dic_split;
            s->inv_namebase = dic_nbase;
            s->inv_namebuf = dic_namebuf;
            s->get_item_str_color = inv_item_str_color;
            s->get_image_string_length = inv_str_len;
            s->grp_set_color = inv_set_color;
            s->gl_draw_string = inv_draw_string;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            shop_draw_item_simple_info_using_item_id_for_craft(
                s, dic_id, dic_y);
            printf("ops=%s\n", shop_inv_ops);
            printf("buf=%s gisl=%d gisc=%d J=%d gsc=%d gds=%d\n",
                   dic_namebuf, s->gisl_count, s->gisc_count,
                   s->gsi9_count, s->gsc_count, s->gds_count);
        } else if (!strcmp(fn, "cikey")) {
            /* shop cikey [k=v ...] — craftItemPopupKey @0x2b274.
             * qkr=: retorno de questionPopupKey (bl 0x2b1f8, llamada
             * incondicional @0x2b276). confirm=: byte g_10ede0
             * (*(GOT 0x79238), ldrsb con signo @0x2b286). ret= 1 solo
             * si qkr != 0 y confirm == 0 (rsbs/adcs @0x2b288-8a).
             * Salida ret= y qpk= (llamadas al hook). */
            int ret;

            cikey_qkr_v = 0;
            cikey_n = 0;
            s->g_10ede0 = 0;
            s->question_popup_key = cikey_qpk;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "qkr=", 4))
                    cikey_qkr_v = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "confirm=", 8))
                    s->g_10ede0 = (uint8_t)strtol(a + 8, 0, 0);
            }
            ret = shop_craft_item_popup_key(s);
            printf("ret=%d qpk=%d\n", ret, cikey_n);
        } else if (!strcmp(fn, "citouch")) {
            /* shop citouch — craftItemPopupTouch @0x28344: wrapper
             * puro de questionPopupTouch (bl 0x27b84 @0x28346).
             * Salida citouch= (llamadas al hook). */
            citouch_n = 0;
            s->question_popup_touch = citouch_h;
            shop_craft_item_popup_touch(s);
            printf("citouch=%d\n", citouch_n);
        } else if (!strcmp(fn, "fckey")) {
            /* shop fckey [k=v ...] — forgeCrystalCraftKey @ELF 0x38720.
             * bkey= kc= (slots 0x79254/0x79258) + estado forja: a3d=
             * (cursor 0x10ea3d) a3e= (0x10ea3e) e98a= (0x10e98a) e9d1=
             * (0x10e9d1). rec=/gold=/types=/have=: tablas de
             * checkCraftAlchemy (bl 0x283b0 @0x3878c, solo kc 0x33);
             * si alguna se pasa, se cablean y se imprime chk=. Salidas:
             * e98a= e9d1= a3d= a3e= sps= status41= cigm= play= spt=[
             * chk=]. */
            static uint16_t fc_rec[0x22 * 7];
            static signed char fc_gold[0x22];
            static unsigned char fc_chk[0x22];
            static unsigned char fc_inv[4];
            static int fc_money;
            static unsigned char fc_cnt_stuff, fc_cnt_card, fc_cnt_main;
            int fc_wired = 0;

            memset(fc_rec, 0, sizeof fc_rec);
            memset(fc_gold, 0, sizeof fc_gold);
            memset(fc_chk, 0, sizeof fc_chk);
            memset(fc_inv, 0, sizeof fc_inv);
            fc_money = 0;
            fc_cnt_stuff = fc_cnt_card = fc_cnt_main = 0;
            ds_al_ntypes = 0;
            ds_al_nhave = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e98a=", 5))
                    s->g_10e98a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "e9d1=", 5))
                    s->g_10e9d1 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int nr = 0;

                    while (*p && nr < 0x22 * 7) {
                        fc_rec[nr++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                    fc_wired = 1;
                } else if (!strncmp(a, "gold=", 5)) {
                    const char *p = a + 5;
                    int ng = 0;

                    while (*p && ng < 0x22) {
                        fc_gold[ng++] =
                            (signed char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                    fc_wired = 1;
                } else if (!strncmp(a, "types=", 6) ||
                           !strncmp(a, "have=", 5)) {
                    int *dst = a[0] == 't' ? ds_al_types[0]
                                           : ds_al_have[0];
                    int *cnt = a[0] == 't' ? &ds_al_ntypes
                                           : &ds_al_nhave;
                    const char *p = a + (a[0] == 't' ? 6 : 5);

                    while (*p && *cnt < 64) {
                        dst[*cnt * 2] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            dst[*cnt * 2 + 1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        (*cnt)++;
                    }
                    fc_wired = 1;
                }
            }
            if (fc_wired) {
                s->al_recipes = (const uint8_t *)fc_rec;
                s->al_need_gold = (const uint8_t *)fc_gold;
                s->al_check = fc_chk;
                s->al_cnt_stuff = &fc_cnt_stuff;
                s->al_cnt_card = &fc_cnt_card;
                s->ds_cnt_p0 = &fc_cnt_main;
                s->money_ptr = &fc_money;
                s->items_122e08 = fc_inv;
                s->items_120646 = fc_inv;
                s->items_123b4a = fc_inv;
                s->get_item_inven_type = ds_giit_h;
                s->get_item_total_count = ds_gitc_h;
                s->grp_set_color = inv_set_color;
            }
            shop_forge_crystal_craft_key(s);
            printf("e98a=%u e9d1=%u\n", s->g_10e98a, s->g_10e9d1);
            printf("a3d=%u a3e=%u\n", s->g_10ea3d, s->g_10ea3e);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            if (fc_wired) {
                printf("chk=");
                for (i = 0; i < 0x22; i++)
                    printf("%s%d", i ? "," : "", fc_chk[i]);
                printf("\n");
            }
        } else if (!strcmp(fn, "fctouch")) {
            /* shop fctouch [k=v ...] — forgeCrystalCraftTouch @ELF
             * 0x3883c. tx= ty= tst= (touch[0x10]) + a3d= a3e= e98a=
             * e9d1= a18c= a190= (*(int*)0x1ec18c/0x1ec190). Salidas:
             * e98a= e9d1= a3d= a3e= sps= status41= cigm= play= spt= y
             * rects= (log closePointToRect). */
            static unsigned char fc_tbuf[0x14];
            int tx = 0, ty = 0, tst = 0;

            memset(fc_tbuf, 0, sizeof fc_tbuf);
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e98a=", 5))
                    s->g_10e98a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "e9d1=", 5))
                    s->g_10e9d1 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a18c=", 5))
                    s->area_1ec18c = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a190=", 5))
                    s->area_1ec190 = (int)strtol(a + 5, 0, 0);
            }
            *(int *)(fc_tbuf + 0) = tx;
            *(int *)(fc_tbuf + 4) = ty;
            fc_tbuf[0x10] = (unsigned char)tst;
            s->touch_1066d0 = fc_tbuf;
            shop_forge_crystal_craft_touch(s);
            printf("e98a=%u e9d1=%u\n", s->g_10e98a, s->g_10e9d1);
            printf("a3d=%u a3e=%u\n", s->g_10ea3d, s->g_10ea3e);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("rects=%d", s->rect_count);
            for (i = 0; i < s->rect_count &&
                        i < (int)(sizeof s->rects / sizeof s->rects[0]);
                 i++)
                printf(";%d,%d,%d,%d", s->rects[i][0], s->rects[i][1],
                       s->rects[i][2], s->rects[i][3]);
            printf("\n");
        } else if (!strcmp(fn, "fekey")) {
            /* shop fekey [k=v ...] — forgeEquipCraftKey @ELF 0x38e5c.
             * Mismos params que fckey; receta via ids=/cnt=/have= de
             * checkCraftCrystal (bl 0x2834c @0x38ec8, solo kc 0x33) y
             * items= (lista u8 de 0x10e9a5 para el guard de kc -5/0x35,
             * indexada por (s8)cursor). Salidas: como fckey. */
            static uint8_t fe_rec[0x30 * 0xe];
            static unsigned char fe_chk[0x30];
            static unsigned char fe_inv[4];
            static unsigned char fe_cnt;
            static unsigned char fe_items[0x23];
            int fe_wired = 0;

            memset(fe_rec, 0, sizeof fe_rec);
            memset(fe_chk, 0, sizeof fe_chk);
            memset(fe_inv, 0, sizeof fe_inv);
            fe_cnt = 0;
            memset(fe_items, 0, sizeof fe_items);
            ds_al_nhave = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e98a=", 5))
                    s->g_10e98a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "e9d1=", 5))
                    s->g_10e9d1 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ids=", 4)) {
                    const char *p = a + 4;
                    int ni = 0;

                    while (*p && ni < 0x30) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        fe_rec[ni * 0xe + 2] =
                            (uint8_t)(v & 0xff);
                        fe_rec[ni * 0xe + 3] =
                            (uint8_t)((v >> 8) & 0xff);
                        if (*p == ',')
                            p++;
                        ni++;
                    }
                    fe_wired = 1;
                } else if (!strncmp(a, "cnt=", 4)) {
                    fe_cnt = (uint8_t)strtol(a + 4, 0, 0);
                    fe_wired = 1;
                } else if (!strncmp(a, "have=", 5)) {
                    const char *p = a + 5;

                    while (*p && ds_al_nhave < 64) {
                        ds_al_have[ds_al_nhave][0] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ':')
                            ds_al_have[ds_al_nhave][1] =
                                (int)strtol(p + 1, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        ds_al_nhave++;
                    }
                    fe_wired = 1;
                } else if (!strncmp(a, "items=", 6)) {
                    const char *p = a + 6;
                    int ni = 0;

                    while (*p && ni < 0x23) {
                        fe_items[ni++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                    s->itemlist_10e9a5 = fe_items;
                }
            }
            if (fe_wired) {
                s->cr_recipes = fe_rec;
                s->cr_cnt = &fe_cnt;
                s->cr_check = fe_chk;
                s->items_120646 = fe_inv;
                s->get_item_total_count = ds_gitc_h;
            }
            shop_forge_equip_craft_key(s);
            printf("e98a=%u e9d1=%u\n", s->g_10e98a, s->g_10e9d1);
            printf("a3d=%u a3e=%u\n", s->g_10ea3d, s->g_10ea3e);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            if (fe_wired) {
                printf("chk=");
                for (i = 0; i < 0x30; i++)
                    printf("%s%d", i ? "," : "", fe_chk[i]);
                printf("\n");
            }
        } else if (!strcmp(fn, "fetouch")) {
            /* shop fetouch [k=v ...] — forgeEquipCraftTouch @ELF 0x38f90.
             * Mismos params que fctouch + items= (lista u8 de 0x10e9a5
             * para el guard del rect YES, indexada por (s8)cursor).
             * Salidas: como fctouch. */
            static unsigned char fe_tbuf[0x14];
            static unsigned char fe2_items[0x23];
            int tx = 0, ty = 0, tst = 0;

            memset(fe_tbuf, 0, sizeof fe_tbuf);
            memset(fe2_items, 0, sizeof fe2_items);
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e98a=", 5))
                    s->g_10e98a = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "e9d1=", 5))
                    s->g_10e9d1 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a18c=", 5))
                    s->area_1ec18c = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a190=", 5))
                    s->area_1ec190 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "items=", 6)) {
                    const char *p = a + 6;
                    int ni = 0;

                    while (*p && ni < 0x23) {
                        fe2_items[ni++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                    s->itemlist_10e9a5 = fe2_items;
                }
            }
            *(int *)(fe_tbuf + 0) = tx;
            *(int *)(fe_tbuf + 4) = ty;
            fe_tbuf[0x10] = (unsigned char)tst;
            s->touch_1066d0 = fe_tbuf;
            shop_forge_equip_craft_touch(s);
            printf("e98a=%u e9d1=%u\n", s->g_10e98a, s->g_10e9d1);
            printf("a3d=%u a3e=%u\n", s->g_10ea3d, s->g_10ea3e);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("rects=%d", s->rect_count);
            for (i = 0; i < s->rect_count &&
                        i < (int)(sizeof s->rects / sizeof s->rects[0]);
                 i++)
                printf(";%d,%d,%d,%d", s->rects[i][0], s->rects[i][1],
                       s->rects[i][2], s->rects[i][3]);
            printf("\n");
        } else if (!strcmp(fn, "fcdraw")) {
            /* shop fcdraw [k=v ...] - drawForgeCrystalCraft @ELF 0x382ec
             * (u15). a3d=: cursor (s8)*(0x10ea3d). w=/h=: screenW/H
             * (GOT 0x791f8/0x79200). split=: valor de doble indireccion
             * (GOT 0x79210). rec=: u16 flat (7 por receta, stride 0xe,
             * GOT 0x79610). chk=: u8 flat (GOT 0x79514, lee
             * getCheckCraftCrystal bl 0x283a0). db=: bytes flat (9 por
             * item, GOT 0x792e0; +0 tipo*0x1d, +3 fila*0x12, +8
             * sprtab). spt=: int flat (GOT 0x792dc). names=: strings
             * separadas por coma, namebase stride 0x2d (GOT 0x792fc).
             * tstr=: strings de tipo stride 0x1d (GOT 0x79784). desc=:
             * descripciones stride 0x99 (GOT 0x79300). a8c=/ac0=:
             * *(assets+0x8c)/(assets+0xc0) (GOT 0x792d4). g10=/g98=/
             * g9c=: *(grp+0x10)/(grp+0x98)/(grp+0x9c) (GOT 0x792bc).
             * Salida ops= (log forge_ops: B/W/n/T/c/f/r/d/D/I/J) +
             * contadores. */
            static uint16_t fc_rec[0x30 * 7];
            static unsigned char fc_chk[0x30];
            static unsigned char fc_db[9 * 0x300];
            static int fc_spr[128];
            static int fc_assets[0x32];
            static int fc_grp[0x28];
            static char fc_narea[0x2d * 0x300];
            static char fc_tstr[0x1d * 16];
            static char fc_desc[0x99 * 4];
            static char fc_namebuf[0x40];
            static int32_t fc_splitv;
            static char fc_ops[16384];
            int fc_w = 0, fc_h = 0;

            memset(fc_rec, 0, sizeof fc_rec);
            memset(fc_chk, 0, sizeof fc_chk);
            memset(fc_db, 0, sizeof fc_db);
            memset(fc_spr, 0, sizeof fc_spr);
            memset(fc_assets, 0, sizeof fc_assets);
            memset(fc_grp, 0, sizeof fc_grp);
            memset(fc_narea, 0, sizeof fc_narea);
            memset(fc_tstr, 0, sizeof fc_tstr);
            memset(fc_desc, 0, sizeof fc_desc);
            memset(fc_namebuf, 0, sizeof fc_namebuf);
            fc_splitv = 0;
            fc_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "w=", 2))
                    fc_w = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "h=", 2))
                    fc_h = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    fc_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int nr = 0;

                    while (*p && nr < 0x30 * 7) {
                        fc_rec[nr++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "chk=", 4)) {
                    const char *p = a + 4;
                    int nc = 0;

                    while (*p && nc < 0x30) {
                        fc_chk[nc++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int nb = 0;

                    while (*p && nb < 9 * 0x300) {
                        fc_db[nb++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < 9 * 0x300)
                            fc_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 128) {
                        fc_spr[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x30) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(fc_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "tstr=", 5)) {
                    const char *p = a + 5;
                    int nt = 0;

                    while (*p && nt < 16) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x1c)
                            len = 0x1c;
                        memcpy(fc_tstr + nt * 0x1d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nt++;
                    }
                } else if (!strncmp(a, "desc=", 5)) {
                    const char *p = a + 5;
                    int nd = 0;

                    while (*p && nd < 4) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x98)
                            len = 0x98;
                        memcpy(fc_desc + nd * 0x99, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nd++;
                    }
                } else if (!strncmp(a, "a8c=", 4))
                    fc_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "ac0=", 4))
                    fc_assets[0xc0 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "g10=", 4))
                    fc_grp[0x10 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "g98=", 4))
                    fc_grp[0x98 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "g9c=", 4))
                    fc_grp[0x9c / 4] = (int)strtol(a + 4, 0, 0);
            }
            s->area_1ec190 = fc_w;
            s->area_1ec18c = fc_h;
            s->ds_split = &fc_splitv;
            s->cr_recipes = (const uint8_t *)fc_rec;
            s->cr_check = fc_chk;
            s->inv_namebuf = fc_namebuf;
            s->inv_namebase = fc_narea;
            s->inv_itemdb = fc_db;
            s->inv_sprtab = (const int32_t *)fc_spr;
            s->inv_assets = (const uint32_t *)fc_assets;
            s->forge_grp_792bc = fc_grp;
            s->tstr_79784 = fc_tstr;
            s->desc_79300 = fc_desc;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->gl_set_font_type = ds_font_h;
            s->draw_thick_string = ds_thick_h;
            s->grp_set_color = inv_set_color;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->forge_ops = fc_ops;
            s->forge_ops_cap = (int)sizeof fc_ops;
            shop_draw_forge_crystal_craft(s);
            printf("ops=%s\n", fc_ops);
            printf("fds=%d dst=%d gsc=%d gfb=%d dgx=%d dgw=%d"
                   " gsft=%d dts=%d gdi5=%d gsi9=%d\n",
                   s->fds_count, s->dst_count, s->gsc_count,
                   s->gfb_count, s->dgx_count, s->dgw_count,
                   s->gsft_count, s->dts_count, s->gdi5_count,
                   s->gsi9_count);
        } else if (!strcmp(fn, "fedraw")) {
            /* shop fedraw [k=v ...] - drawForgeEquipCraft @ELF 0x389c8
             * (u16). Mismos params que fcdraw, con: rec= -> al_recipes
             * (GOT 0x79618, stride 0xe), chk= -> al_check (GOT 0x79614),
             * il= -> itemlist 0x794c0 (filas bloqueadas), acc= ->
             * *(assets+0xcc), yb= -> **(GOT 0x79214, y detalle locked).
             * Salida como fcdraw. */
            static uint16_t fe_rec[0x22 * 7];
            static unsigned char fe_chk[0x22];
            static unsigned char fe_il[0x23];
            static unsigned char fe2_db[9 * 0x700];
            static int fe2_spr[128];
            static int fe2_assets[0x34];
            static int fe2_grp[0x28];
            static char fe2_narea[0x2d * 0x700];
            static char fe2_tstr[0x1d * 16];
            static char fe2_desc[0x99 * 4];
            static int32_t fe2_splitv, fe2_ybv;
            static char fe2_ops[16384];
            int fe_w = 0, fe_h = 0;

            memset(fe_rec, 0, sizeof fe_rec);
            memset(fe_chk, 0, sizeof fe_chk);
            memset(fe_il, 0, sizeof fe_il);
            memset(fe2_db, 0, sizeof fe2_db);
            memset(fe2_spr, 0, sizeof fe2_spr);
            memset(fe2_assets, 0, sizeof fe2_assets);
            memset(fe2_grp, 0, sizeof fe2_grp);
            memset(fe2_narea, 0, sizeof fe2_narea);
            memset(fe2_tstr, 0, sizeof fe2_tstr);
            memset(fe2_desc, 0, sizeof fe2_desc);
            fe2_splitv = 0;
            fe2_ybv = 0;
            fe2_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "w=", 2))
                    fe_w = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "h=", 2))
                    fe_h = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    fe2_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "yb=", 3))
                    fe2_ybv = (int32_t)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int nr = 0;

                    while (*p && nr < 0x22 * 7) {
                        fe_rec[nr++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "chk=", 4)) {
                    const char *p = a + 4;
                    int nc = 0;

                    while (*p && nc < 0x22) {
                        fe_chk[nc++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "il=", 3)) {
                    const char *p = a + 3;
                    int ni = 0;

                    while (*p && ni < 0x23) {
                        fe_il[ni++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int nb = 0;

                    while (*p && nb < 9 * 0x700) {
                        fe2_db[nb++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < 9 * 0x700)
                            fe2_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 128) {
                        fe2_spr[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x700) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(fe2_narea + nn * 0x2d, p,
                               (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "tstr=", 5)) {
                    const char *p = a + 5;
                    int nt = 0;

                    while (*p && nt < 16) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x1c)
                            len = 0x1c;
                        memcpy(fe2_tstr + nt * 0x1d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nt++;
                    }
                } else if (!strncmp(a, "desc=", 5)) {
                    const char *p = a + 5;
                    int nd = 0;

                    while (*p && nd < 4) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x98)
                            len = 0x98;
                        memcpy(fe2_desc + nd * 0x99, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nd++;
                    }
                } else if (!strncmp(a, "a8c=", 4))
                    fe2_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "ac0=", 4))
                    fe2_assets[0xc0 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "acc=", 4))
                    fe2_assets[0xcc / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "g10=", 4))
                    fe2_grp[0x10 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "g98=", 4))
                    fe2_grp[0x98 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "g9c=", 4))
                    fe2_grp[0x9c / 4] = (int)strtol(a + 4, 0, 0);
            }
            s->area_1ec190 = fe_w;
            s->area_1ec18c = fe_h;
            s->ds_split = &fe2_splitv;
            s->ccp_ybase = &fe2_ybv;
            s->al_recipes = (const uint8_t *)fe_rec;
            s->al_check = fe_chk;
            s->itemlist_10e9a5 = fe_il;
            s->inv_itemdb = fe2_db;
            s->inv_sprtab = (const int32_t *)fe2_spr;
            s->inv_assets = (const uint32_t *)fe2_assets;
            s->inv_namebase = fe2_narea;
            s->forge_grp_792bc = fe2_grp;
            s->tstr_79784 = fe2_tstr;
            s->desc_79300 = fe2_desc;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->gl_set_font_type = ds_font_h;
            s->draw_thick_string = ds_thick_h;
            s->grp_set_color = inv_set_color;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->forge_ops = fe2_ops;
            s->forge_ops_cap = (int)sizeof fe2_ops;
            shop_draw_forge_equip_craft(s);
            printf("ops=%s\n", fe2_ops);
            printf("fds=%d dst=%d gsc=%d gfb=%d dgx=%d dgw=%d"
                   " gsft=%d dts=%d gdi5=%d gsi9=%d\n",
                   s->fds_count, s->dst_count, s->gsc_count,
                   s->gfb_count, s->dgx_count, s->dgw_count,
                   s->gsft_count, s->dts_count, s->gdi5_count,
                   s->gsi9_count);
        } else if (!strcmp(fn, "melrate")) {
            /* shop melrate id= slot= [items= db=] - getMeltingResultRate
             * @ELF 0x65bf8 + getMeltingResutItemId @ELF 0x65d04 (u17).
             * id= (ingrediente, r0), slot= (0x10e9d0), items= u16 flat
             * (4 entradas, stride 0x6a real), db= bytes flat (9/item).
             * Salida: rate= iid=. */
            static uint8_t mel_items[4][0x6a];
            static uint8_t mel_db[0x40];
            int mel_id = 0;

            memset(mel_items, 0, sizeof mel_items);
            memset(mel_db, 0, sizeof mel_db);
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "id=", 3))
                    mel_id = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "slot=", 5))
                    s->g_10e9d0 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "items=", 6)) {
                    const char *p = a + 6;
                    int n = 0;

                    while (*p && n < 4) {
                        uint16_t v = (uint16_t)strtol(p, (char **)&p, 0);

                        mel_items[n][0] = (uint8_t)(v & 0xff);
                        mel_items[n][1] = (uint8_t)(v >> 8);
                        n++;
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int n = 0;

                    while (*p && n < 0x40) {
                        mel_db[n++] =
                            (uint8_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                }
            }
            s->items_123b4a = mel_items[0];
            s->inv_itemdb = mel_db;
            printf("rate=%d iid=%d\n",
                   shop_get_melting_result_rate(s, mel_id),
                   shop_get_melting_result_item_id(mel_id));
        } else if (!strcmp(fn, "enckey")) {
            /* shop enckey [k=v ...] - forgeEnchantKey @ELF 0x37d68 (u18).
             * bkey= kc= a3d= (0x10ea3d) a3e= e9d0= (0x10e9d0) a40=
             * (0x10ea40 estado) a92= (0x10ea92 slot equip) b48=
             * (0x123b48) cis= (retorno canISave, default 1) item=
             * (bytes del struct 0x6a de 0x11cc42) equip=/inv= (listas
             * "id:color" por record 0x6a de 0x11e872 / 0x123b4a).
             * Salidas: estado + gil/sit/sei/cis/spif + ids de equip
             * (eq=) e inventario (iv=) + b49=. */
            int ne, nv;

            memset(enc_item_buf, 0, sizeof enc_item_buf);
            memset(enc_equip_buf, 0, sizeof enc_equip_buf);
            memset(enc_inv_buf, 0, sizeof enc_inv_buf);
            enc_cis_v = 1;
            enc_gil_n = enc_gil_last = 0;
            enc_sei_flag = enc_sei_ret = 0;
            enc_sit_n = enc_sit_id = enc_sit_color = 0;
            enc_sit_at[0] = 0;
            enc_b49 = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    s->g_10e9d0 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a40=", 4))
                    s->g_10ea40 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a92=", 4))
                    s->g_10ea92 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "b48=", 4))
                    s->g_123b48 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "cis=", 4))
                    enc_cis_v = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "item=", 5)) {
                    const char *p = a + 5;
                    int n = 0;

                    while (*p && n < 0x6a) {
                        enc_item_buf[n++] =
                            (uint8_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "equip=", 6) ||
                           !strncmp(a, "inv=", 4)) {
                    const char *p = a + (a[1] == 'q' ? 6 : 4);
                    uint8_t (*dst)[0x6a] =
                        a[1] == 'q' ? enc_equip_buf : enc_inv_buf;
                    int max = a[1] == 'q' ? 0x10 : 0x20;
                    int n = 0;

                    while (*p && n < max) {
                        long id = strtol(p, (char **)&p, 0);
                        long col = 0;

                        if (*p == ':')
                            col = strtol(p + 1, (char **)&p, 0);
                        dst[n][0] = (uint8_t)(id & 0xff);
                        dst[n][1] = (uint8_t)((id >> 8) & 0xff);
                        dst[n][0x12] = (uint8_t)col;
                        if (*p == ',')
                            p++;
                        n++;
                    }
                }
            }
            s->forge_item_11cc42 = enc_item_buf;
            s->equip_inv_11e872 = enc_equip_base;
            s->items_123b4a = enc_inv_base;
            s->ds_cnt_p0 = &enc_b49;
            s->set_item = enc_sit_h;
            s->search_empty_idx = enc_sei_h;
            s->get_item_list = enc_gil_h;
            s->can_i_save = enc_cis_h;
            shop_forge_enchant_key(s);
            printf("a3d=%u a3e=%u\n", s->g_10ea3d, s->g_10ea3e);
            printf("e9d0=%u a40=%u a92=%u\n",
                   s->g_10e9d0, s->g_10ea40, s->g_10ea92);
            printf("e954=%u g754=%u b49=%u\n",
                   s->g_10ea54, s->g_106754, enc_b49);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("spif=%d,%d,%d,%d,%d,%d\n", s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("gil=%d,%d sit=%d,%d,%d@%s sei=%d,%d,%d cis=%d,%d\n",
                   enc_gil_n, enc_gil_last, enc_sit_n, enc_sit_id,
                   enc_sit_color, enc_sit_at, s->sei_count,
                   enc_sei_flag, enc_sei_ret, s->cis_count, enc_cis_v);
            ne = 0x10;
            nv = 0x20;
            printf("eq=");
            for (i = 0; i < ne; i++)
                printf("%s%d", i ? "," : "",
                       (int16_t)(enc_equip_buf[i][0] |
                                 (enc_equip_buf[i][1] << 8)));
            printf("\niv=");
            for (i = 0; i < nv; i++)
                printf("%s%d", i ? "," : "",
                       (int16_t)(enc_inv_buf[i][0] |
                                 (enc_inv_buf[i][1] << 8)));
            printf("\n");
        } else if (!strcmp(fn, "enctouch")) {
            /* shop enctouch [k=v ...] - forgeEnchantTouch @ELF 0x37f40
             * (u18). tx= ty= tst= (touch[0x10]) + split= (ds_split) +
             * ybase= (ccp_ybase) + a18c= (ds_h) + a190= (ds_w) + el
             * mismo estado que enckey. Salidas: las de enckey + rects=. */
            static int enc_split, enc_ybase, enc_w, enc_h;
            int tx = 0, ty = 0, tst = 0;
            int ne, nv;

            memset(enc_item_buf, 0, sizeof enc_item_buf);
            memset(enc_equip_buf, 0, sizeof enc_equip_buf);
            memset(enc_inv_buf, 0, sizeof enc_inv_buf);
            enc_split = enc_ybase = enc_w = enc_h = 0;
            enc_cis_v = 1;
            enc_gil_n = enc_gil_last = 0;
            enc_sei_flag = enc_sei_ret = 0;
            enc_sit_n = enc_sit_id = enc_sit_color = 0;
            enc_sit_at[0] = 0;
            enc_b49 = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    enc_split = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    enc_ybase = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "a18c=", 5))
                    enc_h = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a190=", 5))
                    enc_w = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a3e=", 4))
                    s->g_10ea3e = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    s->g_10e9d0 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a40=", 4))
                    s->g_10ea40 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a92=", 4))
                    s->g_10ea92 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "b48=", 4))
                    s->g_123b48 = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "cis=", 4))
                    enc_cis_v = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "item=", 5)) {
                    const char *p = a + 5;
                    int n = 0;

                    while (*p && n < 0x6a) {
                        enc_item_buf[n++] =
                            (uint8_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "equip=", 6) ||
                           !strncmp(a, "inv=", 4)) {
                    const char *p = a + (a[1] == 'q' ? 6 : 4);
                    uint8_t (*dst)[0x6a] =
                        a[1] == 'q' ? enc_equip_buf : enc_inv_buf;
                    int max = a[1] == 'q' ? 0x10 : 0x20;
                    int n = 0;

                    while (*p && n < max) {
                        long id = strtol(p, (char **)&p, 0);
                        long col = 0;

                        if (*p == ':')
                            col = strtol(p + 1, (char **)&p, 0);
                        dst[n][0] = (uint8_t)(id & 0xff);
                        dst[n][1] = (uint8_t)((id >> 8) & 0xff);
                        dst[n][0x12] = (uint8_t)col;
                        if (*p == ',')
                            p++;
                        n++;
                    }
                }
            }
            *(int *)(enc_tbuf + 0) = tx;
            *(int *)(enc_tbuf + 4) = ty;
            enc_tbuf[0x10] = (unsigned char)tst;
            s->touch_1066d0 = enc_tbuf;
            s->ds_split = &enc_split;
            s->ccp_ybase = &enc_ybase;
            s->ds_w = &enc_w;
            s->ds_h = &enc_h;
            s->forge_item_11cc42 = enc_item_buf;
            s->equip_inv_11e872 = enc_equip_base;
            s->items_123b4a = enc_inv_base;
            s->ds_cnt_p0 = &enc_b49;
            s->set_item = enc_sit_h;
            s->search_empty_idx = enc_sei_h;
            s->get_item_list = enc_gil_h;
            s->can_i_save = enc_cis_h;
            shop_forge_enchant_touch(s);
            printf("a3d=%u a3e=%u\n", s->g_10ea3d, s->g_10ea3e);
            printf("e9d0=%u a40=%u a92=%u\n",
                   s->g_10e9d0, s->g_10ea40, s->g_10ea92);
            printf("e954=%u g754=%u b49=%u\n",
                   s->g_10ea54, s->g_106754, enc_b49);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("spif=%d,%d,%d,%d,%d,%d\n", s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("gil=%d,%d sit=%d,%d,%d@%s sei=%d,%d,%d cis=%d,%d\n",
                   enc_gil_n, enc_gil_last, enc_sit_n, enc_sit_id,
                   enc_sit_color, enc_sit_at, s->sei_count,
                   enc_sei_flag, enc_sei_ret, s->cis_count, enc_cis_v);
            printf("rects=%d", s->rect_count);
            for (i = 0; i < s->rect_count &&
                        i < (int)(sizeof s->rects / sizeof s->rects[0]);
                 i++)
                printf(";%d,%d,%d,%d", s->rects[i][0], s->rects[i][1],
                       s->rects[i][2], s->rects[i][3]);
            printf("\n");
            ne = 0x10;
            nv = 0x20;
            printf("eq=");
            for (i = 0; i < ne; i++)
                printf("%s%d", i ? "," : "",
                       (int16_t)(enc_equip_buf[i][0] |
                                 (enc_equip_buf[i][1] << 8)));
            printf("\niv=");
            for (i = 0; i < nv; i++)
                printf("%s%d", i ? "," : "",
                       (int16_t)(enc_inv_buf[i][0] |
                                 (enc_inv_buf[i][1] << 8)));
            printf("\n");
        } else if (!strcmp(fn, "mkey")) {
            /* shop mkey [k=v ...] - forgeMeltingKey @ELF 0x39130 (u19).
             * bkey= kc= a3d= (0x10ea3d) e9d0= (0x10e9d0). Sin item/
             * equip/inv/searchEmptyIdx/canISave. Salidas: estado +
             * gil + sps/status41 + cigm/play/spt. */
            enc_gil_n = enc_gil_last = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    s->g_10e9d0 = (uint8_t)strtol(a + 5, 0, 0);
            }
            s->get_item_list = enc_gil_h;
            shop_forge_melting_key(s);
            printf("a3d=%u e9d0=%u\n", s->g_10ea3d, s->g_10e9d0);
            printf("e954=%u g754=%u\n", s->g_10ea54, s->g_106754);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("gil=%d,%d\n", enc_gil_n, enc_gil_last);
        } else if (!strcmp(fn, "mtouch")) {
            /* shop mtouch [k=v ...] - forgeMeltingTouch @ELF 0x391fc
             * (u19). tx= ty= tst= (touch[0x10]) + split= (ds_split) +
             * ybase= (ccp_ybase) + a18c= (ds_h) + a190= (ds_w) +
             * e9d0= (guard Rect2). Salidas: estado + gil + rects=. */
            static int enc_split2, enc_ybase2, enc_w2, enc_h2;
            int tx = 0, ty = 0, tst = 0;

            enc_split2 = enc_ybase2 = enc_w2 = enc_h2 = 0;
            enc_gil_n = enc_gil_last = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    enc_split2 = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    enc_ybase2 = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "a18c=", 5))
                    enc_h2 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a190=", 5))
                    enc_w2 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    s->g_10e9d0 = (uint8_t)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
            }
            *(int *)(enc_tbuf + 0) = tx;
            *(int *)(enc_tbuf + 4) = ty;
            enc_tbuf[0x10] = (unsigned char)tst;
            s->touch_1066d0 = enc_tbuf;
            s->ds_split = &enc_split2;
            s->ccp_ybase = &enc_ybase2;
            s->ds_w = &enc_w2;
            s->ds_h = &enc_h2;
            s->get_item_list = enc_gil_h;
            shop_forge_melting_touch(s);
            printf("a3d=%u e9d0=%u\n", s->g_10ea3d, s->g_10e9d0);
            printf("e954=%u g754=%u\n", s->g_10ea54, s->g_106754);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("gil=%d,%d\n", enc_gil_n, enc_gil_last);
            printf("rects=%d", s->rect_count);
            for (i = 0; i < s->rect_count &&
                        i < (int)(sizeof s->rects / sizeof s->rects[0]);
                 i++)
                printf(";%d,%d,%d,%d", s->rects[i][0], s->rects[i][1],
                       s->rects[i][2], s->rects[i][3]);
            printf("\n");
        } else if (!strcmp(fn, "skey") || !strcmp(fn, "stouch")) {
            /* shop skey/stouch [k=v ...] - forgeSokettingKey/Touch
             * @ELF 0x38138/0x381fc (u20). Mismos parametros y salidas
             * que mkey/mtouch (skey: bkey= kc= a3d= e9d0=; stouch:
             * tx= ty= tst= split= ybase= a190= a18c= e9d0= a3d=).
             * Diferencias vs melting: getItemList(0xa), strh 0x83, y
             * kc 0x30/-0x10 sin setGamePlayStatus en la Key. */
            static int sok_split, sok_ybase, sok_w, sok_h;
            int tx = 0, ty = 0, tst = 0;

            sok_split = sok_ybase = sok_w = sok_h = 0;
            enc_gil_n = enc_gil_last = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    sok_split = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    sok_ybase = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "a18c=", 5))
                    sok_h = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a190=", 5))
                    sok_w = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a3d=", 4))
                    s->g_10ea3d = (uint8_t)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    s->g_10e9d0 = (uint8_t)strtol(a + 5, 0, 0);
            }
            *(int *)(enc_tbuf + 0) = tx;
            *(int *)(enc_tbuf + 4) = ty;
            enc_tbuf[0x10] = (unsigned char)tst;
            s->touch_1066d0 = enc_tbuf;
            s->ds_split = &sok_split;
            s->ccp_ybase = &sok_ybase;
            s->ds_w = &sok_w;
            s->ds_h = &sok_h;
            s->get_item_list = enc_gil_h;
            if (!strcmp(fn, "skey"))
                shop_forge_soketting_key(s);
            else
                shop_forge_soketting_touch(s);
            printf("a3d=%u e9d0=%u\n", s->g_10ea3d, s->g_10e9d0);
            printf("e954=%u g754=%u\n", s->g_10ea54, s->g_106754);
            printf("sps=%d status41=%u\n",
                   s->set_play_status_106758, s->status_10ea41);
            printf("cigm=%d,%d,%d\n", s->cigm_count, s->cigm_last_state,
                   s->cigm_last_init);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("gil=%d,%d\n", enc_gil_n, enc_gil_last);
            if (!strcmp(fn, "stouch")) {
                printf("rects=%d", s->rect_count);
                for (i = 0; i < s->rect_count &&
                            i < (int)(sizeof s->rects /
                                      sizeof s->rects[0]);
                     i++)
                    printf(";%d,%d,%d,%d", s->rects[i][0],
                           s->rects[i][1], s->rects[i][2],
                           s->rects[i][3]);
                printf("\n");
            }
        } else if (!strcmp(fn, "bmkey") || !strcmp(fn, "bmtouch")) {
            /* shop bmkey/bmtouch [k=v ...] - buyMultiItemPopupKey/Touch
             * @ELF 0x2c068/0x2c2e8 (u99). bmkey: bkey= kc= qty= a4f=
             * ids= money= ptbl= max= cur= arr= full=. bmtouch: tx= ty=
             * tst= split= ybase= (sin gate). Salidas: qty final + dst
             * sync c944 + cadena de compra (cfi/rmm/pit/spif/spt/play). */
            static int16_t bm_ids[0x20];
            static int32_t bm_ptbl[0x40];
            static unsigned char bm_items[0x6a * 8];
            static int32_t bm_money;
            static const unsigned char *bm_touchrec;
            int bm_qty = 0, bm_a4f = 0, bm_max = 0, bm_cur = 0;
            int bm_moneyv = 0, bm_full = 0, bm_nids = 0, bm_nptbl = 0;
            int bm_narr = 0;
            int tx = 0, ty = 0, tst = 0, bm_split = 0, bm_ybase = 0;

            memset(bm_ids, 0, sizeof bm_ids);
            memset(bm_ptbl, 0, sizeof bm_ptbl);
            memset(bm_items, 0, sizeof bm_items);
            bm_money = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qty=", 4))
                    bm_qty = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4f=", 4))
                    bm_a4f = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "ids=", 4)) {
                    const char *p = a + 4;

                    while (*p && bm_nids < (int)(sizeof bm_ids /
                                                sizeof bm_ids[0])) {
                        bm_ids[bm_nids++] =
                            (int16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "money=", 6)) {
                    bm_moneyv = (int)strtol(a + 6, 0, 0);
                } else if (!strncmp(a, "ptbl=", 5)) {
                    const char *p = a + 5;

                    while (*p && bm_nptbl < (int)(sizeof bm_ptbl /
                                                 sizeof bm_ptbl[0])) {
                        bm_ptbl[bm_nptbl++] =
                            (int32_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "max=", 4))
                    bm_max = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "cur=", 4))
                    bm_cur = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "arr=", 4)) {
                    const char *p = a + 4;

                    while (*p && bm_narr < 8) {
                        long id = strtol(p, (char **)&p, 0);
                        long cnt = 0;

                        if (*p == ',')
                            p++;
                        cnt = strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                        bm_items[bm_narr * 0x6a + 0] =
                            (unsigned char)(id & 0xff);
                        bm_items[bm_narr * 0x6a + 1] =
                            (unsigned char)((id >> 8) & 0xff);
                        bm_items[bm_narr * 0x6a + 2] =
                            (unsigned char)(cnt & 0xff);
                        bm_items[bm_narr * 0x6a + 3] =
                            (unsigned char)((cnt >> 8) & 0xff);
                        bm_narr++;
                    }
                } else if (!strncmp(a, "full=", 5))
                    bm_full = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    bm_split = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    bm_ybase = (int)strtol(a + 6, 0, 0);
            }
            s->g_11c938 = bm_nids ? (intptr_t)bm_ids : 0;
                                            /* *(int*)0x11c938: puntero a
                                             * ids s16 (NULL -> cap 0) */
            s->g_10ea4f = (uint8_t)bm_a4f;
            s->g_10ea52 = (uint16_t)bm_qty;
            s->g_123b48 = (uint8_t)bm_max;
            s->g_123b49 = (uint8_t)bm_cur;
            s->items_123b4a = bm_items;
            bm_money = (int32_t)bm_moneyv;
            s->money_ptr = &bm_money;
            s->price_table = bm_ptbl;
            s->check_full_inven = shop_popup_full;
            shop_popup_full_v = (uint8_t)bm_full;
            if (!strcmp(fn, "bmkey")) {
                shop_buy_multi_key(s);
            } else {
                *(int *)(enc_tbuf + 0) = tx;
                *(int *)(enc_tbuf + 4) = ty;
                enc_tbuf[0x10] = (unsigned char)tst;
                bm_touchrec = enc_tbuf;
                s->touch_1066d0 = bm_touchrec;
                s->ds_split = &bm_split;
                s->ccp_ybase = &bm_ybase;
                shop_buy_multi_touch(s);
            }
            printf("qty=%u\n", s->g_10ea52);
            printf("c938=%d\n", (int)s->g_11c938);
            printf("c944=%d\n", (int)s->g_11c944);
            printf("cfi=%d,%d,%d\n", s->cfi_count, s->cfi_last_id,
                   s->cfi_last_n);
            printf("rmm=%d,%d,%d\n", s->rmm_count, s->rmm_last_price,
                   s->rmm_last_flag);
            printf("pit=%d,%d,%d,%d\n", s->pit_count, s->pit_last_id,
                   s->pit_last_n, s->pit_last_flag);
            printf("spif=%d,%d,%d,%d,%d,%d\n", s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            if (!strcmp(fn, "bmtouch")) {
                printf("rects=%d", s->rect_count);
                for (i = 0; i < s->rect_count &&
                            i < (int)(sizeof s->rects /
                                      sizeof s->rects[0]);
                     i++)
                    printf(";%d,%d,%d,%d", s->rects[i][0],
                           s->rects[i][1], s->rects[i][2],
                           s->rects[i][3]);
                printf("\n");
            }
        } else if (!strcmp(fn, "smkey") || !strcmp(fn, "smtouch")) {
            /* shop smkey/smtouch [k=v ...] - sellMultiItemPopupKey/Touch
             * @ELF 0x2bd24/0x2be84 (u98). smkey: bkey= kc= qty= imax= id=
             * a51= price= rem=. smtouch: tx= ty= tst= split= ybase= qty=
             * imax= id= a51= price= rem=. Salidas: qty final + contadores
             * de la cadena de venta (gisp/rmm/rem/spif/spt/play). */
            static unsigned char sm_rec[4];
            static intptr_t sm_holder;
            static int sm_price, sm_remret;
            static const unsigned char *sm_touchrec;
            int sm_qty = 0, sm_imax = 0, sm_a51 = 0;
            int tx = 0, ty = 0, tst = 0, sm_split = 0, sm_ybase = 0;

            sm_rec[0] = sm_rec[1] = sm_rec[2] = sm_rec[3] = 0;
            sm_price = sm_remret = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qty=", 4))
                    sm_qty = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "imax=", 5))
                    sm_imax = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "id=", 3))
                    sm_rec[0] = (unsigned char)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "idh=", 4))
                    sm_rec[1] = (unsigned char)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a51=", 4))
                    sm_a51 = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "price=", 6))
                    sm_price = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "rem=", 4))
                    sm_remret = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    sm_split = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    sm_ybase = (int)strtol(a + 6, 0, 0);
            }
            sm_rec[2] = (unsigned char)(sm_imax & 0xff);
            sm_rec[3] = (unsigned char)((sm_imax >> 8) & 0xff);
            sm_holder = (intptr_t)sm_rec;
            s->item_ptr = (const void *const *)&sm_holder;
            s->g_10ea51 = (uint8_t)sm_a51;
            s->g_10ea52 = (uint16_t)sm_qty;
            s->get_item_sell_price = shop_popup_price;
            s->remove_item_from_inven_use_idx = shop_popup_rem;
            shop_popup_price_v = sm_price;
            shop_popup_remret_v = sm_remret;
            if (!strcmp(fn, "smkey")) {
                shop_sell_multi_key(s);
            } else {
                *(int *)(enc_tbuf + 0) = tx;
                *(int *)(enc_tbuf + 4) = ty;
                enc_tbuf[0x10] = (unsigned char)tst;
                sm_touchrec = enc_tbuf;
                s->touch_1066d0 = sm_touchrec;
                s->ds_split = &sm_split;
                s->ccp_ybase = &sm_ybase;
                shop_sell_multi_touch(s);
            }
            printf("qty=%u\n", s->g_10ea52);
            printf("gisp=%d\n", s->gisp_count);
            printf("rmm=%d,%d,%d\n", s->rmm_count, s->rmm_last_price,
                   s->rmm_last_flag);
            printf("rem=%d,%d,%d\n", s->rem_count, s->rem_last_id,
                   s->rem_last_sort);
            printf("spif=%d,%d,%d,%d,%d,%d\n", s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            if (!strcmp(fn, "smtouch")) {
                printf("rects=%d", s->rect_count);
                for (i = 0; i < s->rect_count &&
                            i < (int)(sizeof s->rects /
                                      sizeof s->rects[0]);
                     i++)
                    printf(";%d,%d,%d,%d", s->rects[i][0],
                           s->rects[i][1], s->rects[i][2],
                           s->rects[i][3]);
                printf("\n");
            }
        } else if (!strcmp(fn, "delkey") || !strcmp(fn, "deltouch")) {
            /* shop delkey/deltouch [k=v ...] - deleteMultiItemPopupKey/
             * Touch @ELF 0x2c5e0/0x2c770 (u100). delkey: bkey= kc= qty=
             * imax= id= idh= a51= a50= sinv= gsi= rem= norec=. deltouch:
             * tx= ty= tst= split= ybase= qty= imax= id= idh= a51= rem=
             * norec=. Salidas: qty final + git (getItemInvenType real,
             * referencia para el espejo) + cadena de borrado (gsi/sinv/
             * rem/spif/spt/play). */
            static unsigned char dm_rec[4];
            static intptr_t dm_holder;
            static const unsigned char *dm_touchrec;
            int dm_qty = 0, dm_imax = 0, dm_id = 0, dm_a51 = 0;
            int dm_a50 = 0, dm_sinv = 0, dm_gsi = 0, dm_remret = 0;
            int dm_norec = 0;
            int tx = 0, ty = 0, tst = 0, dm_split = 0, dm_ybase = 0;

            dm_rec[0] = dm_rec[1] = dm_rec[2] = dm_rec[3] = 0;
            dm_remret = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "bkey=", 5))
                    shop_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    shop_keycode = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qty=", 4))
                    dm_qty = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "imax=", 5))
                    dm_imax = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "id=", 3))
                    dm_id = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "idh=", 4))
                    dm_id = (dm_id & 0xff) |
                            (((int)strtol(a + 4, 0, 0) & 0xff) << 8);
                else if (!strncmp(a, "a51=", 4))
                    dm_a51 = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a50=", 4))
                    dm_a50 = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "sinv=", 5))
                    dm_sinv = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "gsi=", 4))
                    dm_gsi = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "rem=", 4))
                    dm_remret = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "norec=", 6))
                    dm_norec = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "tx=", 3))
                    tx = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ty=", 3))
                    ty = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tst=", 4))
                    tst = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    dm_split = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    dm_ybase = (int)strtol(a + 6, 0, 0);
            }
            dm_rec[0] = (unsigned char)(dm_id & 0xff);
            dm_rec[1] = (unsigned char)((dm_id >> 8) & 0xff);
            dm_rec[2] = (unsigned char)(dm_imax & 0xff);
            dm_rec[3] = (unsigned char)((dm_imax >> 8) & 0xff);
            dm_holder = (intptr_t)dm_rec;
            s->item_ptr = dm_norec
                              ? NULL : (const void *const *)&dm_holder;
                                            /* *(0x10ea58): rec = [0];
                                             * norec=1 -> rec NULL
                                             * (sustitucion del port:
                                             * max 0 / id 0) */
            s->g_10ea50 = (uint8_t)dm_a50;
            s->g_10ea51 = (uint8_t)dm_a51;
            s->g_10673c = (uint8_t)dm_sinv;
            s->g_10ea52 = (uint16_t)dm_qty;
            s->remove_item_from_inven_use_idx = shop_popup_rem;
            shop_popup_remret_v = dm_remret;
            s->get_sort_index = shop_popup_gsort;
            shop_popup_gsort_v = dm_gsi;
            s->sort_inventory = shop_popup_sinv;
            if (!strcmp(fn, "delkey")) {
                shop_delete_multi_key(s);
            } else {
                *(int *)(enc_tbuf + 0) = tx;
                *(int *)(enc_tbuf + 4) = ty;
                enc_tbuf[0x10] = (unsigned char)tst;
                dm_touchrec = enc_tbuf;
                s->touch_1066d0 = dm_touchrec;
                s->ds_split = &dm_split;
                s->ccp_ybase = &dm_ybase;
                shop_delete_multi_touch(s);
            }
            printf("qty=%u\n", s->g_10ea52);
            printf("git=%d\n",
                   (dm_id >= 0 &&
                    dm_id < (int)(sizeof ITEM_DATA / 9))
                       ? inven_get_item_inven_type(dm_id) : -1);
            printf("gsort=%d,%d,%d\n", s->gsort_count, s->gsort_last_a,
                   s->gsort_ret);
            printf("sinv=%d,%d\n", s->sinv_count, s->sinv_last_a);
            printf("rem=%d,%d,%d\n", s->rem_count, s->rem_last_id,
                   s->rem_last_sort);
            printf("spif=%d,%d,%d,%d,%d,%d\n", s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("spt=%d,%d\n", s->spt_count, s->spt_last_t);
            printf("play=%d,%d,%d\n", s->play_count, s->last_play_id,
                   s->last_play_flag);
            if (!strcmp(fn, "deltouch")) {
                printf("rects=%d", s->rect_count);
                for (i = 0; i < s->rect_count &&
                            i < (int)(sizeof s->rects /
                                      sizeof s->rects[0]);
                     i++)
                    printf(";%d,%d,%d,%d", s->rects[i][0],
                           s->rects[i][1], s->rects[i][2],
                           s->rects[i][3]);
                printf("\n");
            }
        } else if (!strcmp(fn, "deldraw")) {
            /* shop deldraw [k=v ...] - drawDeleteMultiItemPopup @ELF
             * 0x28ad8 (u101). split=/ybase=: *(GOT 0x79210/0x79214).
             * id=: (s16)rec[0] (rec = *(0x10ea58), GOT 0x79624; rec de
             * 4 bytes estaticos). norec=: rec NULL (sustitucion u101:
             * id 0). qty=: *(u16*)0x10ea52 (GOT 0x7962c). a44=: *(grp
             * 0x792bc + 0x44). a8c=/a70=/a74=/a68=/a6c=: *(assets
             * 0x792d4 + off). db=/dbat=: bytes flat (9 por item, GOT
             * 0x792e0). spt=: int flat (GOT 0x792dc). names=/nameat=:
             * strings stride 0x2d (GOT 0x792fc). Salida inv= (log de
             * hooks: O=drawOkPopupBox, c/f/s, d=GL_DrawString,
             * I=GRP_DrawImage, J=GRP_DrawSubImage, X=DrawSubImageEX) +
             * ops= (fop de ds_str con "KEY_STR_1910" @0xb8b5c) +
             * contadores + noff (offset del strcpy, id*0x2d) +
             * namebuf (sprintf "%d" @0x74e30 con qty). */
            static unsigned char dd_db[9 * 0x400];
            static int dd_spt[0x40];
            static int dd_assets[0x40];
            static int dd_grp[0x40];
            static char dd_narea[0x2d * 0x400];
            static char dd_namebuf[0x40];
            static unsigned char dd_rec[4];
            static intptr_t dd_holder;
            static int32_t dd_splitv, dd_ybasev;
            static char dd_ops[4096];
            int dd_id = 0, dd_qty = 0, dd_norec = 0;
            int dd_namen = 0, dd_nnameat = 0;

            memset(dd_db, 0, sizeof dd_db);
            memset(dd_spt, 0, sizeof dd_spt);
            memset(dd_assets, 0, sizeof dd_assets);
            memset(dd_grp, 0, sizeof dd_grp);
            memset(dd_narea, 0, sizeof dd_narea);
            memset(dd_namebuf, 0, sizeof dd_namebuf);
            dd_splitv = dd_ybasev = 0;
            dd_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "split=", 6))
                    dd_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    dd_ybasev = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "id=", 3))
                    dd_id = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qty=", 4))
                    dd_qty = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "norec=", 6))
                    dd_norec = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "a44=", 4))
                    dd_grp[0x44 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a8c=", 4))
                    dd_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a70=", 4))
                    dd_assets[0x70 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a74=", 4))
                    dd_assets[0x74 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a68=", 4))
                    dd_assets[0x68 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a6c=", 4))
                    dd_assets[0x6c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < (int)sizeof dd_db)
                            dd_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x40) {
                        dd_spt[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x40) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dd_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "nameat=", 7) &&
                           dd_nnameat < 16) {
                    const char *p = a + 7;
                    int idx = (int)strtol(p, (char **)&p, 0);

                    if (*p == ':' && idx >= 0 &&
                        idx < 0x400) {
                        const char *q = strchr(p + 1, ',');
                        int len = q ? (int)(q - p - 1)
                                    : (int)strlen(p + 1);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dd_narea + idx * 0x2d, p + 1,
                               (size_t)len);
                        dd_namen = idx + 1 > dd_namen ?
                            idx + 1 : dd_namen;
                        dd_nnameat++;
                    }
                }
            }
            (void)dd_namen;
            dd_rec[0] = (unsigned char)(dd_id & 0xff);
            dd_rec[1] = (unsigned char)((dd_id >> 8) & 0xff);
            dd_holder = (intptr_t)dd_rec;
            s->item_ptr = dd_norec
                              ? NULL : (const void *const *)&dd_holder;
                                            /* *(0x10ea58): rec = [0];
                                             * norec=1 -> rec NULL
                                             * (sustitucion u101:
                                             * id 0) */
            s->g_10ea52 = (uint16_t)dd_qty;
            s->ds_split = &dd_splitv;
            s->ccp_ybase = &dd_ybasev;
            s->inv_namebuf = dd_namebuf;
            s->inv_namebase = dd_narea;
            s->inv_itemdb = dd_db;
            s->inv_sprtab = (const int32_t *)dd_spt;
            s->inv_assets = (const uint32_t *)dd_assets;
            s->forge_grp_792bc = dd_grp;
            s->forge_ops = dd_ops;
            s->forge_ops_cap = (int)sizeof dd_ops;
            s->forge_ops_n = 0;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->grp_set_color = inv_set_color;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->grp_draw_sub_image_ex = dd_gsx_h;
            s->gl_draw_string = inv_draw_string;
            s->draw_image_alphabet = ccp_dia_h;
                                            /* drawOkPopupBox bl
                                             * 0x28580 @0x28af8 es
                                             * llamada 1:1 a
                                             * shop_draw_ok_popup_box
                                             * (u102) */
            shop_draw_delete_multi(s);
            printf("inv=%s\n", shop_inv_ops);
            printf("ops=%s\n", dd_ops);
            printf("gdi5=%d gsi9=%d gsx=%d gsc=%d gfb=%d gss=%d"
                   " fds=%d gds=%d gia=%d dgx=%d dgw=%d noff=%d"
                   " namebuf=%s\n",
                   s->gdi5_count, s->gsi9_count, s->gsx_count,
                   s->gsc_count, s->gfb_count, s->gss_count,
                   s->fds_count, s->gds_count, s->gia_count,
                   s->dgx_count, s->dgw_count, s->inv_name_last,
                   dd_namebuf);
        } else if (!strcmp(fn, "seldraw")) {
            /* shop seldraw [k=v ...] - drawSellMultiItemPopup @ELF
             * 0x285dc (u103). Mismos args que deldraw (split=/ybase=/
             * id=/norec=/qty=/a44=/a8c=/a70=/a74=/a68=/a6c=/db=/dbat=/
             * spt=/names=/nameat=) + price=: retorno scriptado de
             * getItemSellPrice @0x63b4c (bl @0x287dc; el espejo
             * verifica total = price*qty). Salida inv= (log de hooks:
             * U/W/s/A de drawOkPopupBox u102, c/f/s, d=GL_DrawString,
             * I=GRP_DrawImage, J=GRP_DrawSubImage, X=DrawSubImageEX) +
             * ops= (fop de ds_str con "KEY_STR_199" @0xb83dc y
             * "%s: %d" @0x75b1f) + contadores + noff (id*0x2d) +
             * namebuf (ultimo sprintf: "%d" con price*qty). */
            static unsigned char sd_db[9 * 0x400];
            static int sd_spt[0x40];
            static int sd_assets[0x40];
            static int sd_grp[0x40];
            static char sd_narea[0x2d * 0x400];
            static char sd_namebuf[0x40];
            static unsigned char sd_rec[4];
            static intptr_t sd_holder;
            static int32_t sd_splitv, sd_ybasev;
            static char sd_ops[4096];
            int sd_id = 0, sd_qty = 0, sd_norec = 0, sd_price = 0;
            int sd_namen = 0, sd_nnameat = 0;

            memset(sd_db, 0, sizeof sd_db);
            memset(sd_spt, 0, sizeof sd_spt);
            memset(sd_assets, 0, sizeof sd_assets);
            memset(sd_grp, 0, sizeof sd_grp);
            memset(sd_narea, 0, sizeof sd_narea);
            memset(sd_namebuf, 0, sizeof sd_namebuf);
            sd_splitv = sd_ybasev = 0;
            sd_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "split=", 6))
                    sd_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    sd_ybasev = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "id=", 3))
                    sd_id = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qty=", 4))
                    sd_qty = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "norec=", 6))
                    sd_norec = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "price=", 6))
                    sd_price = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "a44=", 4))
                    sd_grp[0x44 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a8c=", 4))
                    sd_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a70=", 4))
                    sd_assets[0x70 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a74=", 4))
                    sd_assets[0x74 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a68=", 4))
                    sd_assets[0x68 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a6c=", 4))
                    sd_assets[0x6c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < (int)sizeof sd_db)
                            sd_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x40) {
                        sd_spt[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x40) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(sd_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "nameat=", 7) &&
                           sd_nnameat < 16) {
                    const char *p = a + 7;
                    int idx = (int)strtol(p, (char **)&p, 0);

                    if (*p == ':' && idx >= 0 &&
                        idx < 0x400) {
                        const char *q = strchr(p + 1, ',');
                        int len = q ? (int)(q - p - 1)
                                    : (int)strlen(p + 1);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(sd_narea + idx * 0x2d, p + 1,
                               (size_t)len);
                        sd_namen = idx + 1 > sd_namen ?
                            idx + 1 : sd_namen;
                        sd_nnameat++;
                    }
                }
            }
            (void)sd_namen;
            sd_rec[0] = (unsigned char)(sd_id & 0xff);
            sd_rec[1] = (unsigned char)((sd_id >> 8) & 0xff);
            sd_holder = (intptr_t)sd_rec;
            s->item_ptr = sd_norec
                              ? NULL : (const void *const *)&sd_holder;
                                            /* *(0x10ea58): rec = [0];
                                             * norec=1 -> rec NULL
                                             * (sustitucion u103: id 0 /
                                             * precio 0) */
            s->g_10ea52 = (uint16_t)sd_qty;
            s->ds_split = &sd_splitv;
            s->ccp_ybase = &sd_ybasev;
            s->inv_namebuf = sd_namebuf;
            s->inv_namebase = sd_narea;
            s->inv_itemdb = sd_db;
            s->inv_sprtab = (const int32_t *)sd_spt;
            s->inv_assets = (const uint32_t *)sd_assets;
            s->forge_grp_792bc = sd_grp;
            s->forge_ops = sd_ops;
            s->forge_ops_cap = (int)sizeof sd_ops;
            s->forge_ops_n = 0;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->grp_set_color = inv_set_color;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->grp_draw_sub_image_ex = dd_gsx_h;
            s->gl_draw_string = inv_draw_string;
            s->draw_image_alphabet = ccp_dia_h;
            s->get_item_sell_price = shop_popup_price;
                                            /* getItemSellPrice bl
                                             * 0x63b4c @0x287dc */
            shop_popup_price_v = sd_price;
            shop_draw_sell_multi(s);
            printf("inv=%s\n", shop_inv_ops);
            printf("ops=%s\n", sd_ops);
            printf("gdi5=%d gsi9=%d gsx=%d gsc=%d gfb=%d gss=%d"
                   " fds=%d gds=%d gia=%d dgx=%d dgw=%d noff=%d"
                   " namebuf=%s\n",
                   s->gdi5_count, s->gsi9_count, s->gsx_count,
                   s->gsc_count, s->gfb_count, s->gss_count,
                   s->fds_count, s->gds_count, s->gia_count,
                   s->dgx_count, s->dgw_count, s->inv_name_last,
                   sd_namebuf);
        } else if (!strcmp(fn, "bmdraw")) {
            /* shop bmdraw [k=v ...] - drawBuyMultiItemPopup @ELF
             * 0x2884c (u104). Args de seldraw pero la fuente del id es
             * el array ids= (s16, *(int*)0x11c938; sync c944 @0x28874-76)
             * con cursor a4f= ((s8)*0x10ea4f @0x2887a-84) en vez de
             * id=/norec=, y el precio sale de ptbl= (price_table *(GOT
             * 0x79640) @0x28a5c-62, patron u99) en vez de price=.
             * Salida inv= (log de hooks: U/W/s/A de drawOkPopupBox
             * u102, c/f/s, d=GL_DrawString, I=GRP_DrawImage, J=
             * GRP_DrawSubImage, X=DrawSubImageEX) + ops= (fop de ds_str
             * con "KEY_STR_197" @0xb841c y "Price" @0x75c1f) +
             * contadores + noff (id*0x2d) + namebuf (ultimo sprintf:
             * "%d" con price*qty) + c938/c944 (sync). */
            static unsigned char bd_db[9 * 0x400];
            static int bd_spt[0x40];
            static int bd_assets[0x40];
            static int bd_grp[0x40];
            static char bd_narea[0x2d * 0x400];
            static char bd_namebuf[0x40];
            static int16_t bd_ids[0x40];
            static int32_t bd_ptbl[0x40];
            static int32_t bd_splitv, bd_ybasev;
            static char bd_ops[4096];
            int bd_qty = 0, bd_a4f = 0, bd_nids = 0, bd_nptbl = 0;
            int bd_namen = 0, bd_nnameat = 0;

            memset(bd_db, 0, sizeof bd_db);
            memset(bd_spt, 0, sizeof bd_spt);
            memset(bd_assets, 0, sizeof bd_assets);
            memset(bd_grp, 0, sizeof bd_grp);
            memset(bd_narea, 0, sizeof bd_narea);
            memset(bd_namebuf, 0, sizeof bd_namebuf);
            memset(bd_ids, 0, sizeof bd_ids);
            memset(bd_ptbl, 0, sizeof bd_ptbl);
            bd_splitv = bd_ybasev = 0;
            bd_ops[0] = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "split=", 6))
                    bd_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    bd_ybasev = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "qty=", 4))
                    bd_qty = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4f=", 4))
                    bd_a4f = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "ids=", 4)) {
                    const char *p = a + 4;

                    while (*p && bd_nids < (int)(sizeof bd_ids /
                                                sizeof bd_ids[0])) {
                        bd_ids[bd_nids++] =
                            (int16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "ptbl=", 5)) {
                    const char *p = a + 5;

                    while (*p && bd_nptbl < (int)(sizeof bd_ptbl /
                                                 sizeof bd_ptbl[0])) {
                        bd_ptbl[bd_nptbl++] =
                            (int32_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "a44=", 4))
                    bd_grp[0x44 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a8c=", 4))
                    bd_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a70=", 4))
                    bd_assets[0x70 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a74=", 4))
                    bd_assets[0x74 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a68=", 4))
                    bd_assets[0x68 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a6c=", 4))
                    bd_assets[0x6c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < (int)sizeof bd_db)
                            bd_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x40) {
                        bd_spt[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x40) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(bd_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "nameat=", 7) &&
                           bd_nnameat < 16) {
                    const char *p = a + 7;
                    int idx = (int)strtol(p, (char **)&p, 0);

                    if (*p == ':' && idx >= 0 &&
                        idx < 0x400) {
                        const char *q = strchr(p + 1, ',');
                        int len = q ? (int)(q - p - 1)
                                    : (int)strlen(p + 1);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(bd_narea + idx * 0x2d, p + 1,
                               (size_t)len);
                        bd_namen = idx + 1 > bd_namen ?
                            idx + 1 : bd_namen;
                        bd_nnameat++;
                    }
                }
            }
            (void)bd_namen;
            s->g_11c938 = bd_nids ? (intptr_t)bd_ids : 0;
                                            /* *(int*)0x11c938: puntero a
                                             * ids s16 (NULL -> id 0,
                                             * sustitucion u104) */
            s->g_10ea4f = (uint8_t)bd_a4f;  /* *(u8*)0x10ea4f @0x2887a-c */
            s->g_10ea52 = (uint16_t)bd_qty; /* *(u16*)0x10ea52 @0x2896c */
            s->price_table = bd_ptbl;       /* *(GOT 0x79640) @0x28a5c */
            s->ds_split = &bd_splitv;
            s->ccp_ybase = &bd_ybasev;
            s->inv_namebuf = bd_namebuf;
            s->inv_namebase = bd_narea;
            s->inv_itemdb = bd_db;
            s->inv_sprtab = (const int32_t *)bd_spt;
            s->inv_assets = (const uint32_t *)bd_assets;
            s->forge_grp_792bc = bd_grp;
            s->forge_ops = bd_ops;
            s->forge_ops_cap = (int)sizeof bd_ops;
            s->forge_ops_n = 0;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->grp_set_color = inv_set_color;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->grp_draw_sub_image_ex = dd_gsx_h;
            s->gl_draw_string = inv_draw_string;
            s->draw_image_alphabet = ccp_dia_h;
            shop_draw_buy_multi(s);
            printf("inv=%s\n", shop_inv_ops);
            printf("ops=%s\n", bd_ops);
            printf("gdi5=%d gsi9=%d gsx=%d gsc=%d gfb=%d gss=%d"
                   " fds=%d gds=%d gia=%d dgx=%d dgw=%d noff=%d"
                   " namebuf=%s\n",
                   s->gdi5_count, s->gsi9_count, s->gsx_count,
                   s->gsc_count, s->gfb_count, s->gss_count,
                   s->fds_count, s->gds_count, s->gia_count,
                   s->dgx_count, s->dgw_count, s->inv_name_last,
                   bd_namebuf);
            printf("c938=%d\n", (int)s->g_11c938);
            printf("c944=%d\n", (int)s->g_11c944);
        } else if (!strcmp(fn, "rmitem")) {
            /* shop rmitem [k=v ...] - removeShopItem @ELF 0x62840 (u105).
             * kind= (g_11c918, selector tab2: 3/4/otro), idx=, cnt3=/
             * cnt4= (bounds g_11d9ef/g_11ccad) e ids3=/ids4= (u16 id de
             * cada record; records base g_11d9f0/g_11ccae, stride 0x6a).
             * Salida ret= (r0: iteraciones), off= (r1: idx*0x6a), cnt3=/
             * cnt4= finales e ids3=/ids4= finales (memmove/strh -1
             * visibles). kind otro -> estado intacto (pop @0x62916). */
            static uint8_t ri_recs3[0x6a * 0x100];
            static uint8_t ri_recs4[0x6a * 0x100];
            int ri_kind = 0, ri_idx = 0, ri_cnt3 = 0, ri_cnt4 = 0;
            int ri_n3 = 0, ri_n4 = 0, ri_ret, ri_i;

            memset(ri_recs3, 0, sizeof ri_recs3);
            memset(ri_recs4, 0, sizeof ri_recs4);
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "kind=", 5))
                    ri_kind = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "idx=", 4))
                    ri_idx = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "cnt3=", 5))
                    ri_cnt3 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "cnt4=", 5))
                    ri_cnt4 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ids3=", 5)) {
                    const char *p = a + 5;

                    while (*p && ri_n3 < 0x100) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        ri_recs3[ri_n3 * 0x6a] =
                            (uint8_t)(v & 0xff);
                        ri_recs3[ri_n3 * 0x6a + 1] =
                            (uint8_t)((v >> 8) & 0xff);
                        ri_n3++;
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "ids4=", 5)) {
                    const char *p = a + 5;

                    while (*p && ri_n4 < 0x100) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        ri_recs4[ri_n4 * 0x6a] =
                            (uint8_t)(v & 0xff);
                        ri_recs4[ri_n4 * 0x6a + 1] =
                            (uint8_t)((v >> 8) & 0xff);
                        ri_n4++;
                        if (*p == ',')
                            p++;
                    }
                }
            }
            s->g_11c918 = (uint8_t)ri_kind;
                                            /* *(u8*)*(GOT 0x79554)
                                             * @0x6284a-c */
            s->g_11d9ef = (uint8_t)ri_cnt3; /* count sel==3 @0x628ac */
            s->g_11d9f0 = (intptr_t)ri_recs3;
                                            /* *(GOT 0x79754) @0x62862-4 */
            s->g_11ccad = (uint8_t)ri_cnt4; /* count sel==4 @0x62908 */
            s->g_11ccae = (intptr_t)ri_recs4;
                                            /* *(GOT 0x7975c) @0x628be-c0 */
            ri_ret = shop_remove_shop_item(s, ri_idx);
            printf("ret=%d off=%d\n", ri_ret,
                   (int)((intptr_t)ri_idx * 0x6a));
            printf("cnt3=%d cnt4=%d\n", s->g_11d9ef, s->g_11ccad);
            printf("ids3=");
            for (ri_i = 0; ri_i < ri_n3; ri_i++)
                printf("%s%d", ri_i ? "," : "",
                       ri_recs3[ri_i * 0x6a] |
                       (ri_recs3[ri_i * 0x6a + 1] << 8));
            printf("\n");
            printf("ids4=");
            for (ri_i = 0; ri_i < ri_n4; ri_i++)
                printf("%s%d", ri_i ? "," : "",
                       ri_recs4[ri_i * 0x6a] |
                       (ri_recs4[ri_i * 0x6a + 1] << 8));
            printf("\n");
        } else if (!strcmp(fn, "mvitem")) {
            /* shop mvitem [k=v ...] - moveItemShopToInven @ELF 0x654dc
             * (u106). kind= (g_11c918), idx= (indice de record del tab),
             * ids3=/ids4= (u16 id de cada record del tab 3/4), subv=
             * (u16 en +2 de cada record; count para checkFullInven),
             * v12= (byte en +0x12; param_3 de setItem), recid=/recsub=/
             * recv12= (record suelto para kind otro: estado previo de
             * 0x10ea58) e imaxN=/icurN=/iidsN= (inventarios reales:
             * 0=main 0x123b48/49/4a, 1=stuff 0x122e06/07/08, 2=card
             * 0x120644/45/46; slots sin id = 0xffff vacio). Salida ret=,
             * rec0= (id de *0x10ea58 final), cnt0=/cnt1=/cnt2= (cur
             * finales) e inv0=/inv1=/inv2= (ids de los maxN primeros
             * slots). */
            static uint8_t mv_tab3[0x6a * 0x100];
            static uint8_t mv_tab4[0x6a * 0x100];
            static uint8_t mv_scratch[0x6a];
            int mv_kind = 0, mv_idx = 0, mv_sub = 0, mv_v12 = 0;
            int mv_recid = 0, mv_recsub = 0, mv_recv12 = 0;
            int mv_ret, mv_i;
            int mv_max[3] = {0, 0, 0}, mv_cur[3] = {0, 0, 0};
            unsigned char *mv_arr[3];
            int mv_n[3] = {0, 0, 0};

            mv_arr[0] = &inven_main[0][0];
            mv_arr[1] = &inven_stuff[0][0];
            mv_arr[2] = &inven_card[0][0];
            memset(mv_tab3, 0, sizeof mv_tab3);
            memset(mv_tab4, 0, sizeof mv_tab4);
            memset(mv_scratch, 0, sizeof mv_scratch);
            memset(mv_arr[0], 0xff, sizeof inven_main);
            memset(mv_arr[1], 0xff, sizeof inven_stuff);
            memset(mv_arr[2], 0xff, sizeof inven_card);
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "kind=", 5))
                    mv_kind = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "idx=", 4))
                    mv_idx = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "subv=", 5))
                    mv_sub = (int)strtol(a + 5, 0, 0) & 0xffff;
                else if (!strncmp(a, "v12=", 4))
                    mv_v12 = (int)strtol(a + 4, 0, 0) & 0xff;
                else if (!strncmp(a, "recid=", 6))
                    mv_recid = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "recsub=", 7))
                    mv_recsub = (int)strtol(a + 7, 0, 0) & 0xffff;
                else if (!strncmp(a, "recv12=", 7))
                    mv_recv12 = (int)strtol(a + 7, 0, 0) & 0xff;
                else if (!strncmp(a, "ids3=", 5) ||
                         !strncmp(a, "ids4=", 5)) {
                    unsigned char *buf = (a[3] == '3') ? mv_tab3
                                                       : mv_tab4;
                    const char *p = a + 5;
                    int n = 0;

                    while (*p && n < 0x100) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        buf[n * 0x6a] = (uint8_t)(v & 0xff);
                        buf[n * 0x6a + 1] =
                            (uint8_t)((v >> 8) & 0xff);
                        buf[n * 0x6a + 2] = (uint8_t)(mv_sub & 0xff);
                        buf[n * 0x6a + 3] =
                            (uint8_t)((mv_sub >> 8) & 0xff);
                        buf[n * 0x6a + 0x12] = (uint8_t)mv_v12;
                        n++;
                        if (*p == ',')
                            p++;
                    }
                } else if (a[0] == 'i' && a[1] == 'm' && a[2] == 'a' &&
                           a[3] == 'x' && a[4] >= '0' && a[4] <= '2') {
                    mv_max[a[4] - '0'] =
                        (int)strtol(a + 6, 0, 0) & 0xff;
                } else if (a[0] == 'i' && a[1] == 'c' && a[2] == 'u' &&
                           a[3] == 'r' && a[4] >= '0' && a[4] <= '2') {
                    mv_cur[a[4] - '0'] =
                        (int)strtol(a + 6, 0, 0) & 0xff;
                } else if (a[0] == 'i' && a[1] == 'i' && a[2] == 'd' &&
                           a[3] == 's' && a[4] >= '0' && a[4] <= '2') {
                    int slot = a[4] - '0';
                    const char *p = a + 6;

                    while (*p && mv_n[slot] < 112) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        mv_arr[slot][mv_n[slot] * 0x6a] =
                            (uint8_t)(v & 0xff);
                        mv_arr[slot][mv_n[slot] * 0x6a + 1] =
                            (uint8_t)((v >> 8) & 0xff);
                        mv_arr[slot][mv_n[slot] * 0x6a + 2] = 0;
                        mv_arr[slot][mv_n[slot] * 0x6a + 3] = 0;
                        mv_n[slot]++;
                        if (*p == ',')
                            p++;
                    }
                }
            }
            inven_main_max_size = (unsigned char)mv_max[0];
            inven_main_cur_size = (unsigned char)mv_cur[0];
            inven_stuff_max_size = (unsigned char)mv_max[1];
            inven_stuff_cur_size = (unsigned char)mv_cur[1];
            inven_card_max_size = (unsigned char)mv_max[2];
            inven_card_cur_size = (unsigned char)mv_cur[2];
            mv_scratch[0] = (uint8_t)(mv_recid & 0xff);
            mv_scratch[1] = (uint8_t)((mv_recid >> 8) & 0xff);
            mv_scratch[2] = (uint8_t)(mv_recsub & 0xff);
            mv_scratch[3] = (uint8_t)((mv_recsub >> 8) & 0xff);
            mv_scratch[0x12] = (uint8_t)mv_recv12;
            s->g_11c918 = (uint8_t)mv_kind;
            s->g_11d9f0 = (intptr_t)mv_tab3;
            s->g_11ccae = (intptr_t)mv_tab4;
            s->g_10ea58 = (intptr_t)mv_scratch;
            mv_ret = shop_move_item_shop_to_inven(s, mv_idx);
            printf("ret=%d rec0=%d\n", mv_ret,
                   *(uint8_t *)(intptr_t)s->g_10ea58 |
                   (*(uint8_t *)((intptr_t)s->g_10ea58 + 1) << 8));
            printf("cnt0=%u cnt1=%u cnt2=%u\n",
                   inven_main_cur_size, inven_stuff_cur_size,
                   inven_card_cur_size);
            for (mv_i = 0; mv_i < 3; mv_i++) {
                int k;

                printf("inv%d=", mv_i);
                for (k = 0; k < mv_max[mv_i]; k++)
                    printf("%s%d", k ? "," : "",
                           mv_arr[mv_i][k * 0x6a] |
                           (mv_arr[mv_i][k * 0x6a + 1] << 8));
                printf("\n");
            }
            printf("q0=%u,%u q1=%u,%u q2=%u,%u\n",
                   mv_arr[0][0x12], mv_arr[0][0x6a + 0x12],
                   mv_arr[1][0x12], mv_arr[1][0x6a + 0x12],
                   mv_arr[2][0x12], mv_arr[2][0x6a + 0x12]);
        } else if (!strcmp(fn, "okdraw")) {
            /* shop okdraw [x= y= split=] - drawOkPopupBox @ELF 0x28580
             * (u102). x=/y=: args del caller. split=: *(int*)0x1ec188
             * (**GOT 0x79210). Salida inv= (U=drawGameUIBox 0x61670,
             * W=drawGameUIWidthBox 0x61964, s=GRP_SetScale 0x69240,
             * A=drawImageAlphabet 0x60998 con "OK" @0x74d76) +
             * contadores. */
            static int32_t ok_splitv;
            int ok_x = 0, ok_y = 0;

            ok_splitv = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "x=", 2))
                    ok_x = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "y=", 2))
                    ok_y = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "split=", 6))
                    ok_splitv = (int32_t)strtol(a + 6, 0, 0);
            }
            s->ds_split = &ok_splitv;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->grp_set_scale = inv_set_scale;
            s->draw_image_alphabet = ccp_dia_h;
            shop_draw_ok_popup_box(s, ok_x, ok_y);
            printf("inv=%s\n", shop_inv_ops);
            printf("dgx=%d dgw=%d gss=%d gia=%d\n", s->dgx_count,
                   s->dgw_count, s->gss_count, s->gia_count);
        } else if (!strcmp(fn, "dmelting")) {
            /* shop dmelting [k=v ...] - drawForgeMelting @ELF
             * 0x411b8 (u21; incluye drawDarkBackground @0x401b4).
             * split=/ybase=: *(GOT 0x79210/0x79214). w=/h=: ds_w/ds_h
             * (GOT 0x791f8/0x79200). is_pad=/dev=: isPad @0x7c090 /
             * getDeviceType @0x7c0b0. e9d0=: *(u8*)0x10e9d0. sel=:
             * *(int*)0x7985c. a8c=: *(assets 0x792d4 + 0x8c). gc4=:
             * *(grp 0x792bc + 0xc4). db=: bytes flat (9 por item,
             * GOT 0x792e0). spt=: int flat (GOT 0x792dc). names=:
             * strings separadas por coma, namebase stride 0x2d (GOT
             * 0x792fc). itid=/icnt=/icol=: id (s16 +0), count (s16
             * +0x10) y color (s8 +0x12) escritos en el slot e9d0 de
             * items_123b4a (GOT 0x792e8). scol=: retorno scriptado de
             * getItemStrColor @0x39b40. loc=KEY=VAL: tabla de
             * getLocalizedString @0x1cc74. Salida ops= (log forge_ops
             * en orden de llamada: E=s97636, U/W/n/T/c/f/a/s/g/d/I/J)
             * + contadores. */
            static unsigned char dm_db[9 * 0x400];
            static int dm_spt[0x40];
            static unsigned char dm_items[0x6a * 0x10];
            static int dm_assets[0x40];
            static int dm_grp[0x40];
            static char dm_narea[0x2d * 0x400];
            static char dm_namebuf[0x40];
            static int32_t dm_splitv, dm_ybasev, dm_w, dm_h;
            static char dm_ops[16384];
            int dm_ispad = 0, dm_dev = 0, dm_e9d0 = 0, dm_sel = 0;
            int dm_scol = 0, dm_namen = 0, dm_nnameat = 0;

            memset(dm_db, 0, sizeof dm_db);
            memset(dm_spt, 0, sizeof dm_spt);
            memset(dm_items, 0, sizeof dm_items);
            memset(dm_assets, 0, sizeof dm_assets);
            memset(dm_grp, 0, sizeof dm_grp);
            memset(dm_narea, 0, sizeof dm_narea);
            memset(dm_namebuf, 0, sizeof dm_namebuf);
            dm_splitv = dm_ybasev = dm_w = dm_h = 0;
            dm_ops[0] = 0;
            dm_locn = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "split=", 6))
                    dm_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    dm_ybasev = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "w=", 2))
                    dm_w = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "h=", 2))
                    dm_h = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "is_pad=", 7))
                    dm_ispad = (int)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "dev=", 4))
                    dm_dev = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    dm_e9d0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "sel=", 4))
                    dm_sel = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a8c=", 4))
                    dm_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "gc4=", 4))
                    dm_grp[0xc4 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "itid=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "itid2=", 6) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 1] =
                        (unsigned char)(strtol(a + 6, 0, 0) & 0xff);
                else if (!strncmp(a, "icnt=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x10] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "icnt2=", 6) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x11] =
                        (unsigned char)(strtol(a + 6, 0, 0) & 0xff);
                else if (!strncmp(a, "icol=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x12] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "scol=", 5))
                    dm_scol = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int nb = 0;

                    while (*p && nb < (int)sizeof dm_db) {
                        dm_db[nb++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < (int)sizeof dm_db)
                            dm_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "nameat=", 7) &&
                           dm_nnameat < 16) {
                    const char *p = a + 7;
                    int idx = (int)strtol(p, (char **)&p, 0);

                    if (*p == ':' && idx >= 0 &&
                        idx < 0x400) {
                        const char *q = strchr(p + 1, ',');
                        int len = q ? (int)(q - p - 1)
                                    : (int)strlen(p + 1);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dm_narea + idx * 0x2d, p + 1,
                               (size_t)len);
                        dm_namen = idx + 1 > dm_namen ?
                            idx + 1 : dm_namen;
                        dm_nnameat++;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x40) {
                        dm_spt[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x40) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dm_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "loc=", 4) && dm_locn < 16) {
                    const char *p = a + 4;
                    const char *eq = strchr(p, '=');
                    int kl = eq ? (int)(eq - p) : (int)strlen(p);

                    if (kl > 0 && kl < 32 && eq && eq[1]) {
                        memcpy(dm_lockeys[dm_locn], p, (size_t)kl);
                        dm_lockeys[dm_locn][kl] = 0;
                        snprintf(dm_locvals[dm_locn],
                                 sizeof dm_locvals[0], "%s", eq + 1);
                        dm_locn++;
                    }
                }
            }
            s->g_10e9d0 = (uint8_t)dm_e9d0;
            s->sel_crystal_7985c = dm_sel;
            s->is_pad = dm_ispad;
            s->device_type = dm_dev;
            s->ds_split = &dm_splitv;
            s->ccp_ybase = &dm_ybasev;
            s->ds_w = &dm_w;
            s->ds_h = &dm_h;
            s->items_123b4a = dm_items;
            s->inv_namebuf = dm_namebuf;
            s->inv_namebase = dm_narea;
            s->inv_itemdb = dm_db;
            s->inv_sprtab = (const int32_t *)dm_spt;
            s->inv_assets = (const uint32_t *)dm_assets;
            s->forge_grp_792bc = dm_grp;
            s->forge_ops = dm_ops;
            s->forge_ops_cap = (int)sizeof dm_ops;
            s->forge_ops_n = 0;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->draw_thick_string = ds_thick_h;
            s->grp_set_color = inv_set_color;
            s->grp_set_alpha = inv_set_alpha;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->grp_draw_image_ex = grp_dex_h;
            s->get_item_str_color = inv_item_str_color;
            shop_inv_scol_v = dm_scol;
            s->get_localized_string = dm_loc_h;
            shop_inv_ops[0] = '\0';
            shop_draw_forge_melting(s);
            printf("inv=%s\n", shop_inv_ops);
            printf("ops=%s\n", dm_ops);
            printf("fds=%d dgx=%d dgw=%d gsc=%d gfb=%d gsa=%d"
                   " gss=%d gdi5=%d gsi9=%d gdx=%d dts=%d"
                   " gisc=%d namebuf=%s\n",
                   s->fds_count, s->dgx_count, s->dgw_count,
                   s->gsc_count, s->gfb_count, s->gsa_count,
                   s->gss_count, s->gdi5_count, s->gsi9_count,
                   s->gdx_count, s->dts_count, s->gisc_count,
                   dm_namebuf);
        } else if (!strcmp(fn, "dsketting")) {
            /* shop dsketting [k=v ...] - drawForgeSoketting @ELF
             * 0x41a2c (u22; incluye drawDarkBackground @0x401b4).
             * split=/ybase=: *(GOT 0x79210/0x79214). w=/h=: ds_w/ds_h
             * (GOT 0x791f8/0x79200). is_pad=/dev=: isPad @0x7c090 /
             * getDeviceType @0x7c0b0. e9d0=: *(u8*)0x10e9d0. sel=:
             * *(int*)0x7985c. a8c=: *(assets 0x792d4 + 0x8c). gc4=:
             * *(grp 0x792bc + 0xc4). db=: bytes flat (9 por item,
             * GOT 0x792e0). spt=: int flat (GOT 0x792dc). names=:
             * strings separadas por coma, namebase stride 0x2d (GOT
             * 0x792fc). itid=/icnt=/icol=: id (s16 +0), count (s16
             * +0x10) y color (s8 +0x12) escritos en el slot e9d0 de
             * items_123b4a (GOT 0x792e8). scol=: retorno scriptado de
             * getItemStrColor @0x39b40. loc=KEY=VAL: tabla de
             * getLocalizedString @0x1cc74. rectype=/recname=: crystal
             * rec via item_ptr[0] (GOT 0x79624): type (s16 +0) y nombre
             * (+0x2a). cnt4=: byte items[e9d0*0x6a+4] del sprintf
             * "%s : %d". Salida ops= (log forge_ops en orden de
             * llamada: E=0x79736, U/W/n/T/c/f/a/s/g/d/I/J) +
             * contadores. */
            static unsigned char dm_db[9 * 0x400];
            static int dm_spt[0x40];
            static unsigned char dm_items[0x6a * 0x10];
            static int dm_assets[0x40];
            static int dm_grp[0x40];
            static char dm_narea[0x2d * 0x400];
            static char dm_namebuf[0x40];
            static char dm_rec[0x40];
            static const void *dm_recp;
            static int32_t dm_splitv, dm_ybasev, dm_w, dm_h;
            static char dm_ops[16384];
            int dm_ispad = 0, dm_dev = 0, dm_e9d0 = 0;
            int dm_scol = 0, dm_namen = 0, dm_nnameat = 0;

            memset(dm_db, 0, sizeof dm_db);
            memset(dm_spt, 0, sizeof dm_spt);
            memset(dm_items, 0, sizeof dm_items);
            memset(dm_assets, 0, sizeof dm_assets);
            memset(dm_grp, 0, sizeof dm_grp);
            memset(dm_narea, 0, sizeof dm_narea);
            memset(dm_namebuf, 0, sizeof dm_namebuf);
            memset(dm_rec, 0, sizeof dm_rec);
            dm_splitv = dm_ybasev = dm_w = dm_h = 0;
            dm_ops[0] = 0;
            dm_locn = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "split=", 6))
                    dm_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    dm_ybasev = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "w=", 2))
                    dm_w = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "h=", 2))
                    dm_h = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "is_pad=", 7))
                    dm_ispad = (int)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "dev=", 4))
                    dm_dev = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    dm_e9d0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a8c=", 4))
                    dm_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "gc4=", 4))
                    dm_grp[0xc4 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "itid=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "itid2=", 6) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 1] =
                        (unsigned char)(strtol(a + 6, 0, 0) & 0xff);
                else if (!strncmp(a, "icnt=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x10] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "icnt2=", 6) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x11] =
                        (unsigned char)(strtol(a + 6, 0, 0) & 0xff);
                else if (!strncmp(a, "icol=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x12] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "cnt4=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 4] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "rectype=", 8)) {
                    int v = (int)strtol(a + 8, 0, 0);

                    dm_rec[0] = (char)(v & 0xff);
                    dm_rec[1] = (char)((v >> 8) & 0xff);
                } else if (!strncmp(a, "recname=", 8)) {
                    int len = (int)strlen(a + 8);

                    if (len > 0x14)
                        len = 0x14;
                    memcpy(dm_rec + 0x2a, a + 8, (size_t)len);
                }
                else if (!strncmp(a, "scol=", 5))
                    dm_scol = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int nb = 0;

                    while (*p && nb < (int)sizeof dm_db) {
                        dm_db[nb++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < (int)sizeof dm_db)
                            dm_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "nameat=", 7) &&
                           dm_nnameat < 16) {
                    const char *p = a + 7;
                    int idx = (int)strtol(p, (char **)&p, 0);

                    if (*p == ':' && idx >= 0 &&
                        idx < 0x400) {
                        const char *q = strchr(p + 1, ',');
                        int len = q ? (int)(q - p - 1)
                                    : (int)strlen(p + 1);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dm_narea + idx * 0x2d, p + 1,
                               (size_t)len);
                        dm_namen = idx + 1 > dm_namen ?
                            idx + 1 : dm_namen;
                        dm_nnameat++;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x40) {
                        dm_spt[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x40) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dm_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "loc=", 4) && dm_locn < 16) {
                    const char *p = a + 4;
                    const char *eq = strchr(p, '=');
                    int kl = eq ? (int)(eq - p) : (int)strlen(p);

                    if (kl > 0 && kl < 32 && eq && eq[1]) {
                        memcpy(dm_lockeys[dm_locn], p, (size_t)kl);
                        dm_lockeys[dm_locn][kl] = 0;
                        snprintf(dm_locvals[dm_locn],
                                 sizeof dm_locvals[0], "%s", eq + 1);
                        dm_locn++;
                    }
                }
            }
            s->g_10e9d0 = (uint8_t)dm_e9d0;
            s->is_pad = dm_ispad;
            s->device_type = dm_dev;
            s->ds_split = &dm_splitv;
            s->ccp_ybase = &dm_ybasev;
            s->ds_w = &dm_w;
            s->ds_h = &dm_h;
            s->items_123b4a = dm_items;
            s->inv_namebuf = dm_namebuf;
            s->inv_namebase = dm_narea;
            s->inv_itemdb = dm_db;
            s->inv_sprtab = (const int32_t *)dm_spt;
            s->inv_assets = (const uint32_t *)dm_assets;
            s->forge_grp_792bc = dm_grp;
            s->forge_ops = dm_ops;
            s->forge_ops_cap = (int)sizeof dm_ops;
            s->forge_ops_n = 0;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->draw_thick_string = ds_thick_h;
            s->grp_set_color = inv_set_color;
            s->grp_set_alpha = inv_set_alpha;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->grp_draw_image_ex = grp_dex_h;
            s->gl_set_font_type = ds_font_h;
            s->item_ptr = &dm_recp;
            dm_recp = dm_rec;
            s->get_item_str_color = inv_item_str_color;
            shop_inv_scol_v = dm_scol;
            s->get_localized_string = dm_loc_h;
            shop_inv_ops[0] = '\0';
            shop_draw_forge_soketting(s);
            printf("inv=%s\n", shop_inv_ops);
            printf("ops=%s\n", dm_ops);
            printf("fds=%d dgx=%d dgw=%d gsc=%d gfb=%d gsa=%d"
                   " gss=%d gdi5=%d gsi9=%d gdx=%d dts=%d"
                   " gisc=%d namebuf=%s\n",
                   s->fds_count, s->dgx_count, s->dgw_count,
                   s->gsc_count, s->gfb_count, s->gsa_count,
                   s->gss_count, s->gdi5_count, s->gsi9_count,
                   s->gdx_count, s->dts_count, s->gisc_count,
                   dm_namebuf);
        } else if (!strcmp(fn, "dinchant")) {
            /* shop dinchant [k=v ...] - drawForgeInchant @ELF 0x41504
             * (u23; incluye drawDarkBackground @0x401b4). split=/ybase=:
             * *(GOT 0x79210/0x79214). w=/h=: ds_w/ds_h. is_pad=/dev=:
             * isPad @0x7c090 / getDeviceType @0x7c0b0. e9d0=:
             * *(u8*)0x10e9d0. a8c=: *(assets 0x792d4 + 0x8c). gc4=:
             * *(grp 0x792bc + 0xc4). db=: bytes flat (9 por item, GOT
             * 0x792e0). spt=: int flat (GOT 0x792dc). names=: strings
             * separadas por coma, namebase stride 0x2d (GOT 0x792fc).
             * itid=/itid2=/icol=: id (s16 +0) y color (s8 +0x12) del
             * slot e9d0 de items_123b4a (GOT 0x792e8). scol=: retorno
             * scriptado de getItemStrColor @0x39b40. loc=KEY=VAL: tabla
             * de getLocalizedString @0x1cc74. Crystal rec P via
             * forge_item_11cc42 (GOT 0x79834 -> 0x11cc42, struct 0x6a):
             * rectype= (s16 +0, sel), reclvl= (s8 +0xc), reccol= (s8
             * +0x12), rev14=/rev16= (s16 +0x14/+0x16) y recname=
             * (+0x2a, strcpy al namebuf tras el sprintf). Salida ops=
             * (log forge_ops en orden de llamada: U/W/n/T/c/f/a/s/g/I/J
             * + d:) + contadores. */
            static unsigned char dm_db[9 * 0x400];
            static int dm_spt[0x40];
            static unsigned char dm_items[0x6a * 0x10];
            static int dm_assets[0x40];
            static int dm_grp[0x40];
            static char dm_narea[0x2d * 0x400];
            static char dm_namebuf[0x40];
            static unsigned char dm_rec[0x40];
            static int32_t dm_splitv, dm_ybasev, dm_w, dm_h;
            static char dm_ops[16384];
            int dm_ispad = 0, dm_dev = 0, dm_e9d0 = 0;
            int dm_scol = 0, dm_namen = 0, dm_nnameat = 0;

            memset(dm_db, 0, sizeof dm_db);
            memset(dm_spt, 0, sizeof dm_spt);
            memset(dm_items, 0, sizeof dm_items);
            memset(dm_assets, 0, sizeof dm_assets);
            memset(dm_grp, 0, sizeof dm_grp);
            memset(dm_narea, 0, sizeof dm_narea);
            memset(dm_namebuf, 0, sizeof dm_namebuf);
            memset(dm_rec, 0, sizeof dm_rec);
            dm_splitv = dm_ybasev = dm_w = dm_h = 0;
            dm_ops[0] = 0;
            dm_locn = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "split=", 6))
                    dm_splitv = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "ybase=", 6))
                    dm_ybasev = (int32_t)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "w=", 2))
                    dm_w = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "h=", 2))
                    dm_h = (int32_t)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "is_pad=", 7))
                    dm_ispad = (int)strtol(a + 7, 0, 0);
                else if (!strncmp(a, "dev=", 4))
                    dm_dev = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    dm_e9d0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "a8c=", 4))
                    dm_assets[0x8c / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "gc4=", 4))
                    dm_grp[0xc4 / 4] = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "itid=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "itid2=", 6) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 1] =
                        (unsigned char)(strtol(a + 6, 0, 0) & 0xff);
                else if (!strncmp(a, "icol=", 5) && dm_e9d0 < 0x10)
                    dm_items[dm_e9d0 * 0x6a + 0x12] =
                        (unsigned char)(strtol(a + 5, 0, 0) & 0xff);
                else if (!strncmp(a, "rectype=", 8)) {
                    int v = (int)strtol(a + 8, 0, 0);

                    dm_rec[0] = (unsigned char)(v & 0xff);
                    dm_rec[1] = (unsigned char)((v >> 8) & 0xff);
                } else if (!strncmp(a, "reclvl=", 7))
                    dm_rec[0xc] =
                        (unsigned char)(strtol(a + 7, 0, 0) & 0xff);
                else if (!strncmp(a, "reccol=", 7))
                    dm_rec[0x12] =
                        (unsigned char)(strtol(a + 7, 0, 0) & 0xff);
                else if (!strncmp(a, "rev14=", 6)) {
                    int v = (int)strtol(a + 6, 0, 0);

                    dm_rec[0x14] = (unsigned char)(v & 0xff);
                    dm_rec[0x15] = (unsigned char)((v >> 8) & 0xff);
                } else if (!strncmp(a, "rev16=", 6)) {
                    int v = (int)strtol(a + 6, 0, 0);

                    dm_rec[0x16] = (unsigned char)(v & 0xff);
                    dm_rec[0x17] = (unsigned char)((v >> 8) & 0xff);
                } else if (!strncmp(a, "recname=", 8)) {
                    int len = (int)strlen(a + 8);

                    if (len > 0x14)
                        len = 0x14;
                    memcpy(dm_rec + 0x2a, a + 8, (size_t)len);
                }
                else if (!strncmp(a, "scol=", 5))
                    dm_scol = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int nb = 0;

                    while (*p && nb < (int)sizeof dm_db) {
                        dm_db[nb++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "dbat=", 5)) {
                    const char *p = a + 5;

                    while (*p) {
                        int idx = (int)strtol(p, (char **)&p, 0);
                        int val = 0;

                        if (*p == ':')
                            val = (int)strtol(p + 1, (char **)&p, 0);
                        if (idx >= 0 && idx < (int)sizeof dm_db)
                            dm_db[idx] = (unsigned char)val;
                        if (*p == ',')
                            p++;
                        else
                            break;
                    }
                } else if (!strncmp(a, "nameat=", 7) &&
                           dm_nnameat < 16) {
                    const char *p = a + 7;
                    int idx = (int)strtol(p, (char **)&p, 0);

                    if (*p == ':' && idx >= 0 &&
                        idx < 0x400) {
                        const char *q = strchr(p + 1, ',');
                        int len = q ? (int)(q - p - 1)
                                    : (int)strlen(p + 1);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dm_narea + idx * 0x2d, p + 1,
                               (size_t)len);
                        dm_namen = idx + 1 > dm_namen ?
                            idx + 1 : dm_namen;
                        dm_nnameat++;
                    }
                } else if (!strncmp(a, "spt=", 4)) {
                    const char *p = a + 4;
                    int ns = 0;

                    while (*p && ns < 0x40) {
                        dm_spt[ns++] = (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "names=", 6)) {
                    const char *p = a + 6;
                    int nn = 0;

                    while (*p && nn < 0x40) {
                        const char *q = strchr(p, ',');
                        int len = q ? (int)(q - p) : (int)strlen(p);

                        if (len > 0x2c)
                            len = 0x2c;
                        memcpy(dm_narea + nn * 0x2d, p, (size_t)len);
                        p += len;
                        if (*p == ',')
                            p++;
                        nn++;
                    }
                } else if (!strncmp(a, "loc=", 4) && dm_locn < 16) {
                    const char *p = a + 4;
                    const char *eq = strchr(p, '=');
                    int kl = eq ? (int)(eq - p) : (int)strlen(p);

                    if (kl > 0 && kl < 32 && eq && eq[1]) {
                        memcpy(dm_lockeys[dm_locn], p, (size_t)kl);
                        dm_lockeys[dm_locn][kl] = 0;
                        snprintf(dm_locvals[dm_locn],
                                 sizeof dm_locvals[0], "%s", eq + 1);
                        dm_locn++;
                    }
                }
            }
            s->g_10e9d0 = (uint8_t)dm_e9d0;
            s->is_pad = dm_ispad;
            s->device_type = dm_dev;
            s->ds_split = &dm_splitv;
            s->ccp_ybase = &dm_ybasev;
            s->ds_w = &dm_w;
            s->ds_h = &dm_h;
            s->items_123b4a = dm_items;
            s->inv_namebuf = dm_namebuf;
            s->inv_namebase = dm_narea;
            s->inv_itemdb = dm_db;
            s->inv_sprtab = (const int32_t *)dm_spt;
            s->inv_assets = (const uint32_t *)dm_assets;
            s->forge_grp_792bc = dm_grp;
            s->forge_ops = dm_ops;
            s->forge_ops_cap = (int)sizeof dm_ops;
            s->forge_ops_n = 0;
            s->draw_game_ui_box = ds_ui_box_h;
            s->draw_game_ui_width_box = ds_ui_width_h;
            s->draw_thick_string = ds_thick_h;
            s->grp_set_color = inv_set_color;
            s->grp_set_alpha = inv_set_alpha;
            s->grp_set_scale = inv_set_scale;
            s->grp_fill_box = inv_fill_box;
            s->grp_draw_image_full = ccp_gdi5_h;
            s->grp_draw_sub_image_full = ccp_gsi9_h;
            s->grp_draw_image_ex = grp_dex_h;
            s->gl_set_font_type = ds_font_h;
            s->forge_item_11cc42 = dm_rec;
            s->get_item_str_color = inv_item_str_color;
            shop_inv_scol_v = dm_scol;
            s->get_localized_string = dm_loc_h;
            shop_inv_ops[0] = '\0';
            shop_draw_forge_inchant(s);
            printf("inv=%s\n", shop_inv_ops);
            printf("ops=%s\n", dm_ops);
            printf("fds=%d dgx=%d dgw=%d gsc=%d gfb=%d gsa=%d"
                   " gss=%d gdi5=%d gsi9=%d gdx=%d dts=%d"
                   " gisc=%d namebuf=%s\n",
                   s->fds_count, s->dgx_count, s->dgw_count,
                   s->gsc_count, s->gfb_count, s->gsa_count,
                   s->gss_count, s->gdi5_count, s->gsi9_count,
                   s->gdx_count, s->dts_count, s->gisc_count,
                   dm_namebuf);
        } else if (!strcmp(fn, "hforge")) {
            /* shop hforge [k=v ...] - handleForge @ELF 0x41d30 (u24).
             * type= (param_1 del dispatcher), state= (0x10e9d1), pid=
             * (0x10ea54), cur= (0x10ea3d), a4f= (0x10ea4f), e9d0=
             * (0x10e9d0), ispi= (0x10eafe, retorno getItemSelectIndex),
             * ede0= (0x10ede0), sa=/sb= (screen_a/b 0x1ec188/0x1ec184),
             * qkey= (questionPopupKey scriptado), full= (checkFullInven
             * scriptado), bkey=/kc= (0x1066f8/0x1066f4, inertes a 0),
             * tab= (bytes de *(int*)0x11c948), chk= (cr_check u8),
             * ilist= (itemlist 0x10e9a5 u8), recs= (al_recipes u16).
             * Los draws y touch/key de cada estado corren con hooks sin
             * cablear (inertes); el golden compara solo observables del
             * dispatcher. Salidas: ret= + estado + spt/spif/play/dbp +
             * disp/dispt/dispk/fti/dpro + dcb=. */
            static unsigned char hf_db[9 * 0x400];
            static int hf_spt[0x40];
            static unsigned char hf_items[0x6a * 0x10];
            static int hf_assets[0x40];
            static int hf_grp[0x40];
            static char hf_narea[0x2d * 0x400];
            static char hf_nbuf[0x40];
            static unsigned char hf_tab[0x100];
            static unsigned char hf_chk[0x40];
            static unsigned char hf_ilist[0x40];
            static uint16_t hf_recs[0x40];
            static unsigned char hf_bkey;
            static int hf_kc;
            static int hf_split, hf_ybase;
            int hf_type = 0, hf_state = 0, hf_pid = 0, hf_cur = 0;
            int hf_a4f = 0, hf_e9d0 = 0, hf_ispi = 0, hf_ede0 = 0;
            int hf_sa = 0, hf_sb = 0, hf_qkey = 0, hf_full = 0;
            int hf_have_tab = 0, hf_have_chk = 0, hf_have_ilist = 0;
            int hf_have_recs = 0;

            memset(hf_db, 0, sizeof hf_db);
            memset(hf_spt, 0, sizeof hf_spt);
            memset(hf_items, 0, sizeof hf_items);
            memset(hf_assets, 0, sizeof hf_assets);
            memset(hf_grp, 0, sizeof hf_grp);
            memset(hf_narea, 0, sizeof hf_narea);
            memset(hf_nbuf, 0, sizeof hf_nbuf);
            memset(hf_tab, 0, sizeof hf_tab);
            memset(hf_chk, 0, sizeof hf_chk);
            memset(hf_ilist, 0, sizeof hf_ilist);
            memset(hf_recs, 0, sizeof hf_recs);
            hf_bkey = 0;
            hf_kc = 0;
            hf_split = hf_ybase = 0;
            hf_dcb_n = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "type=", 5))
                    hf_type = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "state=", 6))
                    hf_state = (int)strtol(a + 6, 0, 0);
                else if (!strncmp(a, "pid=", 4))
                    hf_pid = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "cur=", 4))
                    hf_cur = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "a4f=", 4))
                    hf_a4f = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "e9d0=", 5))
                    hf_e9d0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ispi=", 5))
                    hf_ispi = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "ede0=", 5))
                    hf_ede0 = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "sa=", 3))
                    hf_sa = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "sb=", 3))
                    hf_sb = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "qkey=", 5))
                    hf_qkey = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "full=", 5))
                    hf_full = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "bkey=", 5))
                    hf_bkey = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "kc=", 3))
                    hf_kc = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tab=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    hf_have_tab = 1;
                    while (*p && n < 0x100) {
                        hf_tab[n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "chk=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    hf_have_chk = 1;
                    while (*p && n < 0x40) {
                        hf_chk[n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "ilist=", 6)) {
                    const char *p = a + 6;
                    int n = 0;

                    hf_have_ilist = 1;
                    while (*p && n < 0x40) {
                        hf_ilist[n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "recs=", 5)) {
                    const char *p = a + 5;
                    int n = 0;

                    hf_have_recs = 1;
                    while (*p && n < 0x40) {
                        hf_recs[n++] =
                            (uint16_t)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                }
            }
            s->g_10e9d1 = (uint8_t)hf_state;
            s->g_10ea54 = (uint16_t)hf_pid;
            s->g_10ea3d = (uint8_t)hf_cur;
            s->g_10ea4f = (uint8_t)hf_a4f;
            s->g_10e9d0 = (uint8_t)hf_e9d0;
            s->g_10eafe = (int16_t)hf_ispi;
            s->g_10ede0 = (uint8_t)hf_ede0;
            s->screen_a = hf_sa;
            s->screen_b = hf_sb;
            s->items_123b4a = hf_items;
            s->inv_namebuf = hf_nbuf;
            s->inv_namebase = hf_narea;
            s->inv_itemdb = hf_db;
            s->inv_sprtab = (const int32_t *)hf_spt;
            s->inv_assets = (const uint32_t *)hf_assets;
            s->forge_grp_792bc = hf_grp;
            s->tab_11c948 = hf_have_tab ? hf_tab : NULL;
            s->cr_check = hf_have_chk ? hf_chk : NULL;
            s->itemlist_10e9a5 = hf_have_ilist ? hf_ilist : NULL;
            s->al_recipes = hf_have_recs ?
                (const uint8_t *)hf_recs : NULL;
            s->bkey_1066f8 = &hf_bkey;
            s->keycode_1066f4 = &hf_kc;
            s->ds_split = &hf_split;
            s->ccp_ybase = &hf_ybase;
            s->question_popup_key = shop_popup_qpk;
            shop_popup_qpk_v = hf_qkey;
            s->check_full_inven = shop_popup_full;
            shop_popup_full_v = (uint8_t)hf_full;
            s->draw_cancel_button = hf_dcb_h;
            printf("ret=%d\n", shop_handle_forge(s, hf_type));
            printf("state=%u pid=%u cur=%u e9d0=%u c754=%u\n",
                   s->g_10e9d1, s->g_10ea54, s->g_10ea3d, s->g_10e9d0,
                   s->g_106754);
            printf("spt=%d,%d spif=%d,%d,%d,%d,%d,%d\n",
                   s->spt_count, s->spt_last_t, s->spif_count,
                   s->spif_last_a, s->spif_last_msg, s->spif_last_c,
                   s->spif_last_d, s->spif_last_e);
            printf("play=%d,%d,%d dbp=%d\n", s->play_count,
                   s->last_play_id, s->last_play_flag, s->dbp_count);
            printf("disp=%d dispt=%d dispk=%d fti=%d dpro=%d,%d,%d"
                   " dcb=%d\n",
                   s->disp_count, s->dispt_count, s->dispk_count,
                   s->fti_count, s->dpro_count, s->dpro_last_x,
                   s->dpro_last_y, hf_dcb_n);
        } else if (!strcmp(fn, "gild")) {
            /* shop gild [id=N] [p38=SZ] [p3c=SZ] [p44=SZ] [p48=SZ]
             * [ftiv=1] - driver u115 de getItemListFromData @0x6392c y
             * freeTmpItemInven @0x638dc.
             * Sin ftiv=1: shop_get_item_list_from_data(s, id), que
             * primero corre freeTmpItemInven (los buffers pNN pre-set
             * se liberan antes del build).
             * ftiv=1: SOLO shop_free_tmp_item_inven con los slots.
             * pNN=SZ (SZ > 0): pre-alloc buffer trazado de SZ bytes en
             * la var (0x11c938/0x11c93c/0x11c944/0x11c948); ids de
             * buffer secuenciales en orden p38,p3c,p44,p48 y luego el
             * malloc 0xc0 del build (via alloc_1acb0/gil_free).
             * Salidas: freed= (ids liberados, "," o "-"), s38=/s3c=/
             * s44=/s48= (null|live|dead|raw), a4f= cnt= size= ids=
             * (lista s16 hasta cnt, con -1 de relleno). */
            int gild_id = 0, gild_ftiv = 0;
            int gild_p38 = 0, gild_p3c = 0, gild_p44 = 0, gild_p48 = 0;
            int16_t *garr;

            gild_track_n = 0;
            gild_freed_n = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "id=", 3))
                    gild_id = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "ftiv=", 5))
                    gild_ftiv = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "p38=", 4))
                    gild_p38 = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "p3c=", 4))
                    gild_p3c = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "p44=", 4))
                    gild_p44 = (int)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "p48=", 4))
                    gild_p48 = (int)strtol(a + 4, 0, 0);
            }
            s->alloc_1acb0 = gild_alloc_h;
            s->gil_free = gild_free_h;
            if (gild_p38 > 0)
                s->g_11c938 = (intptr_t)gild_alloc_h(gild_p38);
            if (gild_p3c > 0)
                s->ceq_buf_11c93c = gild_alloc_h(gild_p3c);
            if (gild_p44 > 0)
                s->g_11c944 = (intptr_t)gild_alloc_h(gild_p44);
            if (gild_p48 > 0) {
                s->ceq_buf_11c948 = gild_alloc_h(gild_p48);
                s->tab_11c948 = s->ceq_buf_11c948;
            }
            if (gild_ftiv)
                shop_free_tmp_item_inven(s);
            else
                shop_get_item_list_from_data(s, gild_id);
            printf("freed=");
            if (gild_freed_n == 0)
                printf("-");
            for (i = 0; i < gild_freed_n; i++)
                printf("%s%d", i ? "," : "", gild_freed_ids[i]);
            printf("\n");
            printf("s38=%s s3c=%s s44=%s s48=%s\n",
                   gild_live_h(s->g_11c938),
                   gild_live_h((intptr_t)s->ceq_buf_11c93c),
                   gild_live_h(s->g_11c944),
                   gild_live_h((intptr_t)s->ceq_buf_11c948));
            printf("a4f=%u cnt=%u size=%u\n",
                   (unsigned)s->g_10ea4f,
                   (unsigned)s->g_11c941,
                   (unsigned)s->ceq_size_11c940);
            printf("ids=");
            garr = (int16_t *)(intptr_t)s->g_11c938;
            if (garr == NULL || s->g_11c941 == 0)
                printf("-");
            for (i = 0; garr != NULL && i < (int)s->g_11c941; i++)
                printf("%s%d", i ? "," : "", (int)garr[i]);
            printf("\n");
        } else if (!strcmp(fn, "gil")) {
            /* shop gil n=CASE [cnt=V] [card=V] [flag=V] [sk42=V]
             * [sk44=V] [rec=id,sock,xc,g0,...;...] [db=b,...] - driver
             * u141 de getItemList @0x643b4 (1:1 en shop.c).
             * n=: selector del switch (0..14; >0xe unsigned retorna
             * tras el prologo). cnt=: count byte main-inven
             * (ds_cnt_p0 -> 0x123b49). card=: count byte del caso 9
             * (ds_cnt_p2 -> 0x120645). flag=: byte 0x11c5a1 (casos 3
             * y 4; s8 en caso 3, u8 en caso 4). sk42=/sk44=: bytes de
             * mySkillLevel 0x11c37f leidos por el caso 4. rec=:
             * records main-inven 0x6a separados por ';' con campos
             * id (s16 +0), sock (s8 +4), xc (s8 +0xc) y gems (s16
             * +6..), max 8; db=: bytes flat 9/entry de inv_itemdb
             * (GOT 0x792e0); sin db= usa la tabla real ITEM_DATA
             * (gamedata.h), igual que los helpers 0x642d0/0x64320.
             * Salidas: a4f= cnt= size= y list= (los 0x70 bytes del
             * buffer ceq_buf_11c93c tras el fill 0xff y el caso). */
            static unsigned char gil_recs[8][0x6a];
            static unsigned char gil_db[868 * 9];
            static unsigned char gil_skill[98];
            static unsigned char gil_cnt_b, gil_card_b, gil_flag_b;
            int gil_n = 0, gil_nrec = 0, gil_have_db = 0;

            memset(gil_recs, 0, sizeof gil_recs);
            memset(gil_db, 0, sizeof gil_db);
            memset(gil_skill, 0, sizeof gil_skill);
            gil_cnt_b = 0;
            gil_card_b = 0;
            gil_flag_b = 0;
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "n=", 2))
                    gil_n = (int)strtol(a + 2, 0, 0);
                else if (!strncmp(a, "cnt=", 4))
                    gil_cnt_b = (unsigned char)strtol(a + 4, 0, 0);
                else if (!strncmp(a, "card=", 5))
                    gil_card_b = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "flag=", 5))
                    gil_flag_b = (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "sk42=", 5))
                    gil_skill[0x42] =
                        (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "sk44=", 5))
                    gil_skill[0x44] =
                        (unsigned char)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;

                    while (*p && gil_nrec < 8) {
                        unsigned char *r = gil_recs[gil_nrec];
                        int f = 0;

                        while (*p && *p != ';') {
                            int v = (int)strtol(p, (char **)&p, 0);

                            if (f == 0) {
                                r[0] = (unsigned char)(v & 0xff);
                                r[1] = (unsigned char)
                                    ((v >> 8) & 0xff);
                            } else if (f == 1) {
                                r[4] = (unsigned char)v;
                            } else if (f == 2) {
                                r[0xc] = (unsigned char)v;
                            } else if (f - 3 < 0x1a) {
                                r[6 + 2 * (f - 3)] =
                                    (unsigned char)(v & 0xff);
                                r[7 + 2 * (f - 3)] =
                                    (unsigned char)
                                    ((v >> 8) & 0xff);
                            }
                            f++;
                            if (*p == ',')
                                p++;
                        }
                        if (*p == ';')
                            p++;
                        gil_nrec++;
                    }
                } else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int n = 0;

                    gil_have_db = 1;
                    while (*p && n < 868 * 9) {
                        gil_db[n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                }
            }
            s->ds_cnt_p0 = &gil_cnt_b;
            s->items_123b4a = gil_recs[0];
            s->inv_itemdb = gil_have_db ? gil_db : ITEM_DATA;
            s->ds_cnt_p2 = &gil_card_b;
            s->gil_flag_11c5a1 = &gil_flag_b;
            s->gil_skill_11c37f = gil_skill;
            s->ceq_buf_11c948 = NULL;
            s->g_11c944 = 0;
            shop_get_item_list(s, gil_n);
            printf("a4f=%u cnt=%u size=%u\n",
                   (unsigned)s->g_10ea4f,
                   (unsigned)s->g_11c941,
                   (unsigned)s->ceq_size_11c940);
            printf("list=");
            for (i = 0; i < 0x70; i++)
                printf("%s%d", i ? "," : "",
                       s->ceq_buf_11c93c ?
                       (int)s->ceq_buf_11c93c[i] : 0);
            printf("\n");
        } else if (!strcmp(fn, "a2")) {
            /* shop a2 mode=... - utilidades A2 (u25).
             * mode=ira:  isRecipeAll @0x64fc0; tab= 0x1e bytes. -> r=
             * mode=icsi: initUsingCrystalSlotInfo @0x65004. -> s0= s1=
             * mode=gcsc: getCrystalSocketCount @0x6436c; item= id,sockets,
             *            gem0,gem1,... ; db= bytes (byte db[id*9]). -> n=
             * mode=sir:  shopItemReset @0x65f00; na= nb= ra= rb= (ids u16
             *            iniciales, 8 records max). -> ca= cb= ra= rb=
             * mode=giis: getItemIdInShop @0x65dd0; p0= p1= base= (id en
             *            +0x90), db= flat 9 bytes/entry, y= valores s16
             *            escritos en Y[i*0x1a+6], rnd= secuencia del hook
             *            getRandom (0 si se agota). -> id=
             * mode=cext: crystalExtractSelect @0x2b754; rec= id,n,gem0..
             *            (record 0x6a de items_123b4a), idx= (s16 de
             *            inven_main_sel_ptr 0x10eafc, weak). -> pit=,
             *            rifn=, spif=, play=, gem=
             * mode=ceps: crystalEquipPopupSelect @0x2b7d0; epsel= (s8
             *            0x10ea92), c= (s8 0x10ea4e), ctab= ids u16
             *            (records de items_120646), rec= id,n,gem0.. del
             *            buffer elegido. -> rci=, rms=, spif=, play=,
             *            gem=
             * mode=ceqt: crystalEqupInvenQuestionPopupTouch @0x2ad0c;
             *            tx= ty= press= area= (9 ints: a2,a3,a4,a8,a9,
             *            aa,ab,ac,ad del area) erecs= flat 8 records
             *            0x6a, db= itemdb. -> spt= state= cnt= size=
             *            bufa= bufb= list= fti= gil= pt= rect= play=
             *            ea4f=
             * mode=ceqk: crystalEqupInvenQuestionPopupKey @0x2ae4c;
             *            bkey= key= erecs= db=. -> mismos observables
             *            + conf= (0x10ede0) */
            static unsigned char a2_tab[0x1e];
            static unsigned char a2_slot[4];
            static unsigned char a2_item[0x30];
            static unsigned char a2_struct[0x100];
            static unsigned char a2_db[868 * 9];
            static unsigned char a2_y[868 * 0x1a];
            static unsigned char a2_ra[8][0x6a];
            static unsigned char a2_rb[8][0x6a];
            static unsigned char a2_ca, a2_cb, a2_na, a2_nb;
            static uint8_t *a2_rap = a2_ra[0];
            static uint8_t *a2_rbp = a2_rb[0];
            static uint8_t *a2_stp = a2_struct;
            static unsigned char a2_rec[0x6a];
            static unsigned char a2_ctab[8][0x6a];
            static unsigned char a2_eirecs[8][0x6a];
            static unsigned char a2_u27t[0x14];
            static short a2_mis;
            const char *mode = "";
            int a2_p0 = 0, a2_p1 = 0, a2_base = 0;
            int a2_have_tab = 0, a2_have_db = 0, a2_have_y = 0;
            int a2_nra = 0, a2_nrb = 0, a2_nitem = 0;
            int a2_nctab = 0;
            int a2_iptr = 0;
            static void *a2_iptr_var;

            memset(a2_tab, 0, sizeof a2_tab);
            memset(a2_slot, 0, sizeof a2_slot);
            memset(a2_item, 0, sizeof a2_item);
            memset(a2_struct, 0, sizeof a2_struct);
            memset(a2_db, 0, sizeof a2_db);
            memset(a2_y, 0, sizeof a2_y);
            memset(a2_ra, 0, sizeof a2_ra);
            memset(a2_rb, 0, sizeof a2_rb);
            memset(a2_rec, 0, sizeof a2_rec);
            memset(a2_ctab, 0, sizeof a2_ctab);
            a2_ca = 0;
            a2_cb = 0;
            a2_na = 0;
            a2_nb = 0;
            a2_rnd_n = 0;
            a2_rnd_i = 0;
            a2_mis = 0;
            a2_rifn_count = 0;
            a2_rifn_id = 0;
            a2_rifn_n = 0;
            a2_rci_count = 0;
            a2_rci_id = 0;
            a2_rms_count = 0;
            a2_rms_unit = NULL;
            memset(a2_eirecs, 0, sizeof a2_eirecs);
            memset(a2_u27_area, 0, sizeof a2_u27_area);
            memset(a2_u27_buf, 0, sizeof a2_u27_buf);
            a2_fti_n = 0;
            a2_gil_n = 0;
            a2_gil_last = 0;
            memset(a2_u27t, 0, sizeof a2_u27t);
            for (i = 4; i < argc; i++) {
                const char *a = argv[i];

                if (!strncmp(a, "mode=", 5))
                    mode = a + 5;
                else if (!strncmp(a, "p0=", 3))
                    a2_p0 = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "p1=", 3))
                    a2_p1 = (int)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "base=", 5))
                    a2_base = (int)strtol(a + 5, 0, 0);
                else if (!strncmp(a, "na=", 3))
                    a2_na = (unsigned char)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "nb=", 3))
                    a2_nb = (unsigned char)strtol(a + 3, 0, 0);
                else if (!strncmp(a, "tab=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    a2_have_tab = 1;
                    while (*p && n < 0x1e) {
                        a2_tab[n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "item=", 5)) {
                    const char *p = a + 5;
                    int n = 0;

                    while (*p && n < 0x30) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        if (n == 0) {
                            a2_item[0] = (unsigned char)(v & 0xff);
                            a2_item[1] = (unsigned char)(v >> 8);
                            n = 2;
                        } else if (n == 2) {
                            a2_item[4] = (unsigned char)v;
                            n = 3;
                        } else {
                            a2_item[6 + 2 * (n - 3)] =
                                (unsigned char)(v & 0xff);
                            a2_item[7 + 2 * (n - 3)] =
                                (unsigned char)(v >> 8);
                            n++;
                        }
                        if (*p == ',')
                            p++;
                    }
                    a2_nitem = 1;
                } else if (!strncmp(a, "db=", 3)) {
                    const char *p = a + 3;
                    int n = 0;

                    a2_have_db = 1;
                    while (*p && n < 868 * 9) {
                        a2_db[n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "y=", 2)) {
                    const char *p = a + 2;
                    int n = 0;

                    a2_have_y = 1;
                    while (*p && n < 868) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        a2_y[n * 0x1a + 6] = (unsigned char)(v & 0xff);
                        a2_y[n * 0x1a + 7] = (unsigned char)(v >> 8);
                        n++;
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "ra=", 3)) {
                    const char *p = a + 3;
                    int n = 0;

                    while (*p && n < 8) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        a2_ra[n][0] = (unsigned char)(v & 0xff);
                        a2_ra[n][1] = (unsigned char)(v >> 8);
                        n++;
                        if (*p == ',')
                            p++;
                    }
                    a2_nra = n;
                } else if (!strncmp(a, "rb=", 3)) {
                    const char *p = a + 3;
                    int n = 0;

                    while (*p && n < 8) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        a2_rb[n][0] = (unsigned char)(v & 0xff);
                        a2_rb[n][1] = (unsigned char)(v >> 8);
                        n++;
                        if (*p == ',')
                            p++;
                    }
                    a2_nrb = n;
                } else if (!strncmp(a, "idx=", 4)) {
                    a2_mis = (short)strtol(a + 4, 0, 0);
                } else if (!strncmp(a, "epsel=", 6)) {
                    s->g_10ea92 = (unsigned char)strtol(a + 6, 0, 0);
                } else if (!strncmp(a, "c=", 2)) {
                    s->g_10ea4e = (unsigned char)strtol(a + 2, 0, 0);
                } else if (!strncmp(a, "iptr=", 5)) {
                    a2_iptr = (int)strtol(a + 5, 0, 0);
                } else if (!strncmp(a, "rec=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    while (*p && n < 0x2a) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        if (n == 0) {
                            a2_rec[0] = (unsigned char)(v & 0xff);
                            a2_rec[1] = (unsigned char)(v >> 8);
                            n = 2;
                        } else if (n == 2) {
                            a2_rec[4] = (unsigned char)v;
                            n = 3;
                        } else {
                            a2_rec[6 + 2 * (n - 3)] =
                                (unsigned char)(v & 0xff);
                            a2_rec[7 + 2 * (n - 3)] =
                                (unsigned char)(v >> 8);
                            n++;
                        }
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "ctab=", 5)) {
                    const char *p = a + 5;
                    int n = 0;

                    while (*p && n < 8) {
                        int v = (int)strtol(p, (char **)&p, 0);

                        a2_ctab[n][0] = (unsigned char)(v & 0xff);
                        a2_ctab[n][1] = (unsigned char)(v >> 8);
                        n++;
                        if (*p == ',')
                            p++;
                    }
                    a2_nctab = n;
                } else if (!strncmp(a, "tx=", 3)) {
                    *(int *)&a2_u27t[0] = (int)strtol(a + 3, 0, 0);
                } else if (!strncmp(a, "ty=", 3)) {
                    *(int *)&a2_u27t[4] = (int)strtol(a + 3, 0, 0);
                } else if (!strncmp(a, "press=", 6)) {
                    a2_u27t[0x10] =
                        (unsigned char)strtol(a + 6, 0, 0);
                } else if (!strncmp(a, "bkey=", 5)) {
                    a2_u27_bkey = (unsigned char)strtol(a + 5, 0, 0);
                } else if (!strncmp(a, "conf=", 5)) {
                    a2_u27_conf = (unsigned char)strtol(a + 5, 0, 0);
                } else if (!strncmp(a, "key=", 4)) {
                    a2_u27_key = (int)strtol(a + 4, 0, 0);
                } else if (!strncmp(a, "area=", 5)) {
                    const char *p = a + 5;
                    static const int idx[9] = { 2, 3, 4, 8, 9, 10,
                                                11, 12, 13 };
                    int n = 0;

                    while (*p && n < 9) {
                        a2_u27_area[idx[n++]] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "box=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    while (*p && n < 4) {
                        a2_u28_box[n++] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "btn=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    while (*p && n < 9) {
                        a2_u28_btn[n++] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "strs=", 5)) {
                    const char *p = a + 5;
                    int n = 0;

                    while (*p && n < 6) {
                        a2_u28_strs[n++] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "prices=", 7)) {
                    const char *p = a + 7;
                    int n = 0;

                    while (*p && n < 6) {
                        a2_prices[n++] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "money=", 6)) {
                    a2_money = (int)strtol(a + 6, 0, 0);
                } else if (!strncmp(a, "ga=", 3)) {
                    a2_ga = (unsigned char)strtol(a + 3, 0, 0);
                } else if (!strncmp(a, "gb=", 3)) {
                    a2_gb = (unsigned char)strtol(a + 3, 0, 0);
                } else if (!strncmp(a, "g10=", 4)) {
                    a2_g10 = (unsigned char)strtol(a + 4, 0, 0);
                } else if (!strncmp(a, "sel=", 4)) {
                    a2_sel = (int)strtol(a + 4, 0, 0);
                } else if (!strncmp(a, "a190=", 5)) {
                    a2_a190 = (int)strtol(a + 5, 0, 0);
                } else if (!strncmp(a, "erecs=", 6)) {
                    const char *p = a + 6;
                    int n = 0;

                    while (*p && n < 8 * 0x6a) {
                        a2_eirecs[0][n++] =
                            (unsigned char)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                } else if (!strncmp(a, "rnd=", 4)) {
                    const char *p = a + 4;
                    int n = 0;

                    while (*p && n < 8) {
                        a2_rnd_seq[n++] =
                            (int)strtol(p, (char **)&p, 0);
                        if (*p == ',')
                            p++;
                    }
                    a2_rnd_n = n;
                }
            }
            if (!strcmp(mode, "ira")) {
                s->recipe_all_110c50 = a2_have_tab ? a2_tab : NULL;
                printf("r=%d\n", shop_is_recipe_all(s));
            } else if (!strcmp(mode, "icsi")) {
                s->crystal_slot_11c914 = (int16_t *)a2_slot;
                shop_init_using_crystal_slot_info(s);
                printf("s0=%d s1=%d\n",
                       (int)(int16_t) * (int16_t *)a2_slot,
                       (int)(int16_t) * ((int16_t *)a2_slot + 1));
            } else if (!strcmp(mode, "gcsc")) {
                s->inv_itemdb = a2_have_db ? a2_db : NULL;
                printf("n=%d\n",
                       shop_get_crystal_socket_count(s,
                           a2_nitem ? a2_item : NULL));
            } else if (!strcmp(mode, "sir")) {
                s->reset_cnt_a = &a2_ca;
                s->reset_cnt_b = &a2_cb;
                s->reset_n_a = &a2_na;
                s->reset_n_b = &a2_nb;
                s->reset_recs_a = a2_rap;
                s->reset_recs_b = a2_rbp;
                shop_item_reset(s);
                printf("ca=%u cb=%u ra=%d,%d,%d,%d,%d,%d,%d,%d "
                       "rb=%d,%d,%d,%d,%d,%d,%d,%d\n",
                       a2_ca, a2_cb,
                       a2_nra > 0 ? (int)(int16_t) * (int16_t *)a2_ra[0] : 0,
                       a2_nra > 1 ? (int)(int16_t) * (int16_t *)a2_ra[1] : 0,
                       a2_nra > 2 ? (int)(int16_t) * (int16_t *)a2_ra[2] : 0,
                       a2_nra > 3 ? (int)(int16_t) * (int16_t *)a2_ra[3] : 0,
                       a2_nra > 4 ? (int)(int16_t) * (int16_t *)a2_ra[4] : 0,
                       a2_nra > 5 ? (int)(int16_t) * (int16_t *)a2_ra[5] : 0,
                       a2_nra > 6 ? (int)(int16_t) * (int16_t *)a2_ra[6] : 0,
                       a2_nra > 7 ? (int)(int16_t) * (int16_t *)a2_ra[7] : 0,
                       a2_nrb > 0 ? (int)(int16_t) * (int16_t *)a2_rb[0] : 0,
                       a2_nrb > 1 ? (int)(int16_t) * (int16_t *)a2_rb[1] : 0,
                       a2_nrb > 2 ? (int)(int16_t) * (int16_t *)a2_rb[2] : 0,
                       a2_nrb > 3 ? (int)(int16_t) * (int16_t *)a2_rb[3] : 0,
                       a2_nrb > 4 ? (int)(int16_t) * (int16_t *)a2_rb[4] : 0,
                       a2_nrb > 5 ? (int)(int16_t) * (int16_t *)a2_rb[5] : 0,
                       a2_nrb > 6 ? (int)(int16_t) * (int16_t *)a2_rb[6] : 0,
                       a2_nrb > 7 ? (int)(int16_t) * (int16_t *)a2_rb[7] : 0);
            } else if (!strcmp(mode, "giis")) {
                a2_struct[0x90] = (unsigned char)(a2_base & 0xff);
                a2_struct[0x91] = (unsigned char)((a2_base >> 8) & 0xff);
                s->gis_79318 = &a2_stp;
                s->gis_y_795f0 = a2_have_y ? a2_y : NULL;
                s->inv_itemdb = a2_have_db ? a2_db : NULL;
                s->get_random = a2_rnd_h;
                printf("id=%d\n", shop_get_item_id_in_shop(s, a2_p0,
                                                           a2_p1));
            } else if (!strcmp(mode, "cext") ||
                       !strcmp(mode, "ceps")) {
                static unsigned char a2_recs8[8][0x6a];

                inven_main_sel_ptr = &a2_mis;
                if (a2_mis < 0 || a2_mis > 7) {
                    fprintf(stderr, "shop a2: idx fuera de rango\n");
                    shop_free(s);
                    return 2;
                }
                memcpy(a2_recs8[a2_mis & 7], a2_rec, 0x6a);
                s->remove_item_from_inven = a2_rifn_h;
                s->remove_copy_item = a2_rci_h;
                s->reset_my_stat = a2_rms_h;
                if (!strcmp(mode, "cext")) {
                    s->items_123b4a = a2_recs8[0];
                    /* 1:1: el asm lee el (s16) BAJO de la variable
                     * 0x10ea58 (item_ptr), no *(item_ptr[0]). El CLI
                     * apunta item_ptr a una variable cuyo low half es
                     * el id. */
                    a2_iptr_var = (void *)(size_t)a2_iptr;
                    s->item_ptr =
                        (const void *const *)&a2_iptr_var;
                    shop_crystal_extract_select(s);
                } else {
                    if (s->g_10ea92 == 1)
                        s->equip_inv_11e872 = a2_recs8[0];
                    else
                        s->items_123b4a = a2_recs8[0];
                    s->items_120646 =
                        a2_nctab ? (const uint8_t *)a2_ctab : NULL;
                    s->gis_79318 = &a2_stp;
                    shop_crystal_equip_popup_select(s);
                }
                printf("pit=%d,%d rifn=%d,%d,%d rci=%d,%d rms=%d,%lu "
                       "spif=%d,%d,%d,%d,%d play=%d "
                       "gem=%d,%d,%d,%d,%d,%d,%d,%d\n",
                       s->pit_count, s->pit_last_id,
                       a2_rifn_count, a2_rifn_id, a2_rifn_n,
                       a2_rci_count, a2_rci_id,
                       a2_rms_count,
                       (unsigned long)(size_t)a2_rms_unit,
                       s->spif_count, s->spif_last_a,
                       s->spif_last_msg, s->spif_last_c,
                       s->spif_last_e,
                       s->last_play_id,
                       A2_GEM(a2_recs8[a2_mis & 7], 6),
                       A2_GEM(a2_recs8[a2_mis & 7], 8),
                       A2_GEM(a2_recs8[a2_mis & 7], 10),
                       A2_GEM(a2_recs8[a2_mis & 7], 12),
                       A2_GEM(a2_recs8[a2_mis & 7], 14),
                       A2_GEM(a2_recs8[a2_mis & 7], 16),
                       A2_GEM(a2_recs8[a2_mis & 7], 18),
                       A2_GEM(a2_recs8[a2_mis & 7], 20));
            } else if (!strcmp(mode, "ceqt") ||
                       !strcmp(mode, "ceqk")) {
                static int *a2_u27keyp = &a2_u27_key;

                s->bkey_1066f8 = &a2_u27_bkey;
                s->g_10ede0 = a2_u27_conf;
                s->keycode_1066f4 = a2_u27keyp;
                s->touch_1066d0 = a2_u27t;
                s->get_popup_area = a2_u27_area_h;
                s->alloc_1acb0 = a2_alloc_h;
                s->free_tmp_item_inven = a2_fti_h;
                s->get_item_list = a2_gil_h;
                s->equip_inv_11e872 = a2_eirecs[0];
                s->inv_itemdb = a2_have_db ? a2_db : NULL;
                if (!strcmp(mode, "ceqt")) {
                    shop_crystal_equip_inven_question_popup_touch(s);
                } else {
                    shop_crystal_equip_inven_question_popup_key(s);
                }
                printf("spt=%d,%d state=%u cnt=%u size=%u bufa=%d "
                       "bufb=%d list=%d,%d,%d,%d,%d,%d,%d,%d conf=%u "
                       "fti=%d gil=%d,%d pt=%d rect=%d play=%d "
                       "ea4f=%u\n",
                       s->spt_count, s->spt_last_t, s->g_10ea92,
                       s->ceq_cnt_11c941, s->ceq_size_11c940,
                       s->ceq_buf_11c93c != NULL,
                       s->ceq_buf_11c948 != NULL,
                       a2_u27_buf[0], a2_u27_buf[1],
                       a2_u27_buf[2], a2_u27_buf[3],
                       a2_u27_buf[4], a2_u27_buf[5],
                       a2_u27_buf[6], a2_u27_buf[7],
                       s->g_10ede0,
                       a2_fti_n, a2_gil_n, a2_gil_last,
                       s->ceq_pt_count, s->rect_count,
                       s->last_play_id, s->g_10ea4f);
            } else if (!strcmp(mode, "gemt")) {
                /* mode=gemt: gemShopTouch @0x3fe44. tx/ty/press sobre
                 * el touch estatico de a2_u27t (mismo layout 0x14). */
                int i;

                s->touch_1066d0 = a2_u27t;
                s->get_box_ui_info = a2_u28_box_h;
                s->get_button_ui_info = a2_u28_btn_h;
                s->gem_open_activity = a2_u28_goa_h;
                s->gem_set_unit_status = a2_u28_gsus_h;
                s->set_game_status_game_playing = a2_ssgp_h;
                s->change_in_game_menu = a2_cigm_h;
                s->set_unit_status = a2_sps_h;
                s->area_1ec190 = a2_a190;
                s->gem_money_110ae8 = a2_money;
                for (i = 0; i < 6; i++) {
                    s->gem_prices_1066eb[i] = a2_prices[i];
                    if (a2_u28_strs[i])
                        s->gem_strs_7cda0[i] = a2_u28_strs[i];
                }
                s->gem_req_a_7cdb9 = a2_ga;
                s->gem_req_b_7cdb8 = a2_gb;
                s->s2_10e988_0 = a2_g10;
                s->select_index_10ea98 = a2_sel;
                s->gis_79318 = (const void *)&a2_u28_unitp;
                shop_gem_shop_touch(s);
                printf("sel=%d rect=%d goa=%d,%d,%d gsus=%d,%lu,%d "
                       "sgps=%d,%d sps=%d,%d,%u cigm=%d,%d,%d "
                       "spif=%d,%d ga=%d gb=%d\n",
                       s->select_index_10ea98, s->rect_count,
                       a2_u28_goan, a2_u28_goas, a2_u28_goai,
                       a2_u28_gsusn,
                       (unsigned long)(size_t)a2_u28_unit,
                       a2_u28_gsusst,
                       a2_ssgpn, a2_ssgpv,
                       s->set_play_status_count,
                       s->set_play_status_106758,
                       s->status_10ea41,
                       a2_cigmn, a2_cigms, a2_cigmi,
                       s->spif_count, s->spif_last_msg,
                       s->gem_req_a_7cdb9, s->gem_req_b_7cdb8);
            } else {
                fprintf(stderr, "shop a2: modo desconocido '%s'\n",
                        mode);
                shop_free(s);
                return 2;
            }
        } else {
            fprintf(stderr, "shop: fn desconocida '%s'\n", fn);
            shop_free(s);
            return 2;
        }
        shop_free(s);
        return 0;
    }
    if (!strcmp(argv[2], "strtable")) {
        /* strtable <n> — getLocalizedString @0x2cc74 (tabla KEY_STR del
         * arsc ofuscado; ver tools/extract_strings.py). */
        if (argc < 4) { fprintf(stderr, "strtable necesita <n>\n"); return 2; }
        int n = (int)strtol(argv[3], 0, 0);
        const char *s = strtable_get(n);
        if (!s) { printf("MISS %d\n", n); return 1; }
        printf("STR %d %s\n", n, s);
        return 0;
    }
    if (!strcmp(argv[2], "npcname")) {
        /* npcname <mapId> <liderTx> <liderTy> <dir> — drawNPCName @0x57eb0
         * sobre el spawn real de capa3 del mapa. PLATE por NPC elegible:
         *   <pool_idx> <show> <focused> <cx> <y> <text_w> <nombre>. */
        if (argc < 7) { fprintf(stderr, "npcname necesita <mapId> <liderTx> <liderTy> <dir>\n"); return 2; }
        int map_id = atoi(argv[3]);
        int ltx = atoi(argv[4]), lty = atoi(argv[5]);
        int ldir = atoi(argv[6]);
        GameMap *m = ui_map_load(root, map_id);
        if (!m) return 1;
        ui_board_fill(m);
        UnitPoolEnv pool;
        ui_pool_setup(&pool);
        static NpcLayer3Result res;
        npc_load_layer3((unsigned short *)(ui_board + 0x32da), m->w, m->h,
                        0x33, &pool, 1, &res);
        npc_register_occ(&pool);
        unsigned char *leader = unitpool_add_new_unit(&pool, 0, 0);
        if (!leader) { fprintf(stderr, "pool agotado\n"); return 1; }
        leader[0] = (unsigned char)((leader - ui_units) / 0x1e0);
        unitpool_drop_unit(&pool, (unsigned)ltx, (unsigned)lty, leader[0], 1);
        leader[0x97] = (unsigned char)ldir;
        for (int i = 0; i < 0x28; i++) {
            const unsigned char *u = ui_units + (size_t)i * 0x1e0;
            if (!u[0xd8] || u == leader)
                continue;
            NpcNamePlate plate;
            npc_name_plate(u, leader, ui_board, 0x33, 0, 0, &plate);
            printf("PLATE %d %d %d %d %d %d %s\n", i, plate.show,
                   plate.focused, plate.cx, plate.y, plate.text_w, plate.name);
        }
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "minimap")) {
        /* minimap <mapId> [liderTx liderTy] [overlay] — createDetailMiniMap(0)
         * @0x494e0 + drawDetailMiniMap @0x4d30c (y drawMiniMap/drawDetailMini-
         * Map2 con overlay=1). Vuelca ROW runs + TEXT para el golden. */
        if (argc < 4) { fprintf(stderr, "minimap necesita <mapId>\n"); return 2; }
        int map_id = atoi(argv[3]);
        int ltx = (argc > 5) ? atoi(argv[4]) : 10;
        int lty = (argc > 5) ? atoi(argv[5]) : 10;
        int overlay = (argc > 6) ? atoi(argv[6]) : 0;
        GameMap *m = ui_map_load(root, map_id);
        if (!m) return 1;
        ui_board_fill(m);
        UnitPoolEnv pool;
        ui_pool_setup(&pool);
        static NpcLayer3Result res;
        npc_load_layer3((unsigned short *)(ui_board + 0x32da), m->w, m->h,
                        0x33, &pool, 1, &res);
        npc_register_occ(&pool);
        MiniMapTex mm;
        if (!minimap_build(&mm, ui_board, 0x33, m->w, m->h, ui_units, 0x28)) {
            fprintf(stderr, "minimap_build fallo\n"); return 1;
        }
        Canvas *vp = canvas_new(480, 320);
        memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
        UiTextList text;
        uitext_clear(&text);
        printf("TEX %d %d\n", mm.tex_w, mm.tex_h);
        minimap_draw_hud(vp, &mm, 480 - 0x30, 3,
                         ltx * 18, lty * 18, m->w * 0x12, m->h * 0x12);
        if (overlay) {
            char name[64];
            const char *mn = strtable_get_map_name(map_id, name, sizeof name);
            minimap_draw_overlay(vp, &mm, 240, 160, map_id,
                                 ltx * 18, lty * 18, 0, 7,
                                 m->w * 0x12, m->h * 0x12, mn, &text);
        }
        ui_print_text(&text);
        ui_print_rows(vp);
        canvas_free(vp);
        minimap_free(&mm);
        map_free(m);
        return 0;
    }
    if (!strcmp(argv[2], "warstat")) {
        /* warstat <hp> <hpmax> <mp> <mpmax> <t88> <t8c> <lvl> <charIdx>
         * <tick> <status> — drawWarStat @0x5bfd4 sobre un record sintetico
         * del lider (0x1e0). ROW runs + TEXT para el golden. */
        if (argc < 13) { fprintf(stderr, "warstat necesita 10 argumentos\n"); return 2; }
        if (!hud_load(root)) return 1;
        static unsigned char leader[0x1e0];
        memset(leader, 0, sizeof leader);
        *(int *)(leader + 0x1c) = atoi(argv[3]);
        *(int *)(leader + 0x20) = atoi(argv[4]);
        *(int *)(leader + 0x24) = atoi(argv[5]);
        *(int *)(leader + 0x28) = atoi(argv[6]);
        *(int *)(leader + 0x88) = atoi(argv[7]);
        *(int *)(leader + 0x8c) = atoi(argv[8]);
        *(short *)(leader + 0x90) = (short)atoi(argv[9]);
        *(short *)(leader + 2) = (short)strtol(argv[10], 0, 0);
        int tick = atoi(argv[11]);
        leader[0x96] = (unsigned char)atoi(argv[12]);
        Canvas *vp = canvas_new(480, 320);
        memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
        UiTextList text;
        uitext_clear(&text);
        hud_draw_war_stat(vp, leader, &text, tick);
        ui_print_text(&text);
        ui_print_rows(vp);
        canvas_free(vp);
        hud_free();
        return 0;
    }

    int state = state_of(argv[2]);
    const char *out = argv[3];
    int dir = 0;
    int n_frames = (state == STATE_DEATH) ? 4 : 8;
    if (argc > 4) n_frames = atoi(argv[4]);
    if (argc > 5) dir = atoi(argv[5]);
    int char_idx = 0;
    if (argc > 6) char_idx = atoi(argv[6]);
    if (state < 0) { fprintf(stderr, "estado invalido: %s\n", argv[2]); return 2; }

    /* setUnitImageNumber @0x69290 (cadena completa: charImageDefine ->
     * setPartyDefine -> tabla de pares del slot). */
    int arch = charImageDefine_bytes[char_idx * 22] | (charImageDefine_bytes[char_idx * 22 + 1] << 8);
    int parts[NUM_SLOTS];
    paperdoll_resolve_parts(char_idx, parts);
    if (argc > 7) parts[SLOT_BODY] = atoi(argv[7]);   /* override: probar variantes de traje */
    if (argc > 8) {                                   /* "helmet,head,..." = forzar -1 (ocultar) */
        char buf[128];
        snprintf(buf, sizeof buf, "%s", argv[8]);
        for (char *tok = strtok(buf, ","); tok; tok = strtok(NULL, ",")) {
            for (int s = 0; s < NUM_SLOTS; s++)
                if (!strcmp(tok, paperdoll_slot_name(s))) { parts[s] = -1; break; }
        }
    }
    Paperdoll *pd = paperdoll_load(root, parts, 0);
    if (!pd) { fprintf(stderr, "carga del paperdoll falla\n"); return 1; }

    if (render_sheet(pd, state, dir, n_frames, out, 0, 0, 0) != 0) {
        fprintf(stderr, "no se pudo escribir %s\n", out);
        return 1;
    }
    printf("OK %d frames (%s dir %d, charIdx %d arquetipo %d) -> %s\n", n_frames, argv[2], dir, char_idx, arch, out);
    paperdoll_free(pd);
    return 0;
}
