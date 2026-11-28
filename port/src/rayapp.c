/* rayapp.c — front-end raylib minimo del port de AurumBladeEX.
 *
 * Integra TODOS los subsistemas ya porteados y verificados (README_HECHO):
 *   map.c        createFullMap @0x49aa4 + objetos capa3 (drawMapObject def)
 *   objdraw.c    drawMapObject @0x46094 casos especiales (ops en vivo)
 *   camera.c     initScreenSize/setCamera/updateCamera/setDrawLimit @0x33e78..
 *   paperdoll.c  drawUnit @0x6c83c (3 heroes, 8 dirs, idle/walk/attack/death)
 *   unitstat.c   setUnitStatus @0x68df0 + updateUnitActionCount @0x68ecc
 *   unitpool.c   pool 0x1e0 x 0x28 + board de ocupantes + dropUnit @0x238cc
 *   mystat.c     setMyStat @0x5fda8 (encadena resetMyStat al terminar)
 *   resetstat.c  resetMyStat @0x5d174 fase A
 *   item.c       checkEquipItem @0x63b3c + getItemSellPrice @0x63b4c
 *   boss.c       updateBossUnit @0x5cd68 (AI real, hooks inyectables)
 *   bossanim.c   fase de HP, datos por fase, patrones
 *   dialog.c     loadDialogBuffer @0x5a77c (EDIADATA, ingles)
 *   gamedata.h   tablas reales del ELF (ITEM_DATA, MAP_DATA, BLADE_DUNGEON..)
 *
 * Render fiel al motor: drawMap @0x33b3c = imagen precompuesta + viewport
 * (copy rect) + unidades por el grid del board (fila por fila, z-order por Y)
 * en unit[0x92]-camX_draw / unit[0x94]-camY_draw.
 *
 * Build: make rayapp  (requiere RAYLIB_HOME; ver Makefile)
 * Uso:   build/rayapp <assets_root> [--shot out.png N]
 *   assets_root = extracted/assets/res
 *   --shot: captura N frames y sale (smoke test headless con Xvfb)
 *
 * Controles: flechas/WASD mover (8 dirs) | ESPACIO atacar | E dialogo
 *   I items | R resetMyStat fase A | Q golpear boss | K matar/revivir
 *   H shake | F1 debug grid | ESC salir
 */
#define Camera RaylibCamera
#include "raylib.h"
#undef Camera

#include "paperdoll.h"
#include "map.h"
#include "camera.h"
#include "dialog.h"
#include "bossanim.h"
#include "boss.h"
#include "objdraw.h"
#include "unitstat.h"
#include "unitpool.h"
#include "mystat.h"
#include "resetstat.h"
#include "item.h"
#include "gamedata.h"
#include "tables.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIEW_W 480
#define VIEW_H 320
#define WIN_W  (VIEW_W * 2)
#define WIN_H  (VIEW_H * 2)
#define N_HEROES 3
#define MAX_UNITS 64

static const char *g_assets_root;

/* ------------------------------------------------------------------ */
/* Estado global que los hooks del motor esperan via globals           */

static unsigned char g_pause_byte = 0;
static unsigned char g_shake_byte = 0;
static unsigned char g_dungeon_play = 0;
static unsigned char g_hardcore = 0;
static unsigned char g_tmp_element = 0;
static short g_cur_map = 0, g_next_map = 0;
static unsigned short g_party_globals[MYSTAT_N_PARTY_GLOBALS];
static unsigned short g_wave5 = 0, g_wave6 = 0;
static unsigned char g_class_by_group[16] = {0,1,2,3,4,5,6,7,8,9,10,0,0,0,0,0};
static unsigned char g_party_struct[0x100];

static ResetstatEnv g_renv;

static void hook_reset_my_stat(unsigned char *u)
{
    resetstat_reset_my_stat(u, &g_renv);
}

static MystatEnv g_menv;

/* UnitPoolEnv.set_my_stat(u, is_enemy) -> setMyStat: enemigo -> rama de
 * enemigo (is_hero_new_game=0); nuestro -> nueva partida (rama hp=0x95). */
static void pool_set_my_stat(unsigned char *u, int is_enemy)
{
    mystat_set_my_stat(u, is_enemy ? 0 : 1, &g_menv);
}

static void pool_set_our_unit_type(unsigned char *u, int type_id)
{
    *(short *)(u + 2) = (short)type_id;
}

static void pool_noop_unit_image(unsigned char *u) { (void)u; }
static void pool_noop_npc_type(unsigned char *u, int t) { (void)u; (void)t; }

static int app_rng(int n) { return n > 0 ? rand() % n : 0; }

static int hook_is_hero_unit(UnitStat *u)
{
    unsigned char *b = (unsigned char *)u;
    return b[2] < N_HEROES && b[0xd9] == 0;
}

static void hook_spawn_monster(void *unit, int event, int count);

static UnitStatHooks g_uhooks = { app_rng, hook_is_hero_unit, hook_spawn_monster };

static UnitPoolEnv g_pool;
static unsigned char g_unit_counts[2];
static unsigned char g_unit_index[0x140];
static unsigned char g_units[0x28 * 0x1e0];
static unsigned char g_max_enemy_spawn = 8;
static unsigned short g_spawn_monster_count;
static unsigned char *g_spawn_unit_out;
static unsigned char *g_board;

/* ------------------------------------------------------------------ */
/* Boss                                                                */

static int g_boss_px, g_boss_py;
static int g_boss_tx, g_boss_ty;

static int bh_rng(int n) { return app_rng(n); }

static int bh_move_to_target(BossUnit *b)
{
    (void)b;
    int dx = g_boss_tx - g_boss_px, dy = g_boss_ty - g_boss_py;
    if (abs(dx) <= 12 && abs(dy) <= 12) return 1;
    g_boss_px += (dx > 0) - (dx < 0);
    g_boss_py += (dy > 0) - (dy < 0);
    return 0;
}

static void bh_set_target_area(BossUnit *b)
{
    (void)b;
    g_boss_tx = g_boss_px + app_rng(160) - 80;
    g_boss_ty = g_boss_py + app_rng(120) - 60;
}

static void bh_skill_effect(BossUnit *b, int skill_set)
{
    (void)skill_set;
    b->mode_c9 = 4;
    b->tint_cc = 0x87d2ee;
}

static void bh_set_direction(BossUnit *b, int dir) { (void)b; (void)dir; }
static void bh_on_event(BossUnit *b, int ev) { (void)b; (void)ev; }

static void bh_spawn_minions(BossUnit *b)
{
    (void)b;
    if (g_spawn_unit_out)
        unitpool_spawn_monster(&g_pool, g_spawn_unit_out, 3, 2);
}

static ObjEnv g_oenv;

/* Demo scriptado para smoke test sin teclado (--shot): eventos por frame. */
typedef struct { int f; int k; } DemoKey;
static const DemoKey g_demo[] = {
    {15, KEY_RIGHT}, {35, KEY_RIGHT}, {45, KEY_DOWN},
    {60, KEY_SPACE}, {80, KEY_E}, {90, KEY_E}, {100, KEY_E}, {110, KEY_E},
    {120, KEY_I}, {135, KEY_R}, {150, KEY_Q}, {165, KEY_K}, {180, KEY_H},
};
/* El demo scriptado SOLO corre en modo --shot; en juego normal no toca
 * el input del jugador. */
static int g_demo_active;
static int demo_hit(int frame, int k)
{
    if (!g_demo_active) return 0;
    for (size_t i = 0; i < sizeof g_demo / sizeof g_demo[0]; i++)
        if (g_demo[i].f == frame && g_demo[i].k == k) return 1;
    return 0;
}
static int demo_down(int frame, int k)
{
    if (!g_demo_active) return 0;
    for (size_t i = 0; i < sizeof g_demo / sizeof g_demo[0]; i++)
        if (g_demo[i].k == k && frame >= g_demo[i].f && frame < g_demo[i].f + 12)
            return 1;
    return 0;
}

/* ------------------------------------------------------------------ */
/* Heroes                                                              */

typedef struct {
    int pool_idx;
    int state;
    int dir;
    int attack_done;
    Paperdoll *pd;
} Hero;

static Hero g_hero[N_HEROES];
static unsigned short g_upx[MAX_UNITS], g_upy[MAX_UNITS];

static void spawn_hero(int hero, int charIdx, int tx, int ty)
{
    unsigned char *u = unitpool_add_new_unit(&g_pool, charIdx, 0);
    if (!u) { fprintf(stderr, "pool agotado\n"); exit(1); }
    g_hero[hero].pool_idx = u[0];
    g_hero[hero].state = STATE_IDLE;
    g_hero[hero].dir = 0;
    g_hero[hero].attack_done = 0;
    unitpool_drop_unit(&g_pool, (unsigned)tx, (unsigned)ty, u[0], 1);
    u[0xd9] = 0;

    int parts[NUM_SLOTS];
    paperdoll_resolve_parts(charIdx, parts);
    g_hero[hero].pd = paperdoll_load(g_assets_root, parts, 0);
    if (!g_hero[hero].pd) {
        fprintf(stderr, "paperdoll del heroe %d no cargo\n", charIdx);
        exit(1);
    }
}

static void refresh_unit_arrays(void)
{
    for (int i = 0; i < MAX_UNITS; i++) {
        const unsigned char *u = g_units + (size_t)i * 0x1e0;
        g_upx[i] = *(const unsigned short *)(u + 0x92);
        g_upy[i] = *(const unsigned short *)(u + 0x94);
    }
}

/* Colision: flags del mapa (loadTile @0x33358: 0 = transitable) + celda
 * del board libre (occupant 0xff/-1 o la propia unidad). */
static int can_walk(int px, int py, int unit_idx, const GameMap *m)
{
    int tx = board_cpto(px), ty = board_cpto(py);
    if (tx < 0 || ty < 0 || tx >= m->w || ty >= m->h) return 0;
    if (m->flags[tx * m->h + ty] != 0) return 0;
    int w = (signed char)g_board[0x5155];
    int h = (signed char)g_board[0x5156];
    if (tx >= w || ty >= h) return 0;
    signed char occ = (signed char)g_board[tx * 0x33 + ty + 0x472c];
    if (occ == -1 || occ == (signed char)unit_idx) return 1;
    if (occ == 0x7f || (occ & 0x80)) return 0;
    return 1;
}

static void occupy(int old_tx, int old_ty, int new_tx, int new_ty, int idx)
{
    if (old_tx >= 0)
        board_remove_unit_cell(g_board, (signed char)g_board[0x5155],
                               (signed char)g_board[0x5156], old_tx, old_ty,
                               (unsigned char)idx);
    board_set_unit_cell(g_board, (signed char)g_board[0x5155],
                        (signed char)g_board[0x5156], new_tx, new_ty,
                        (unsigned char)idx, 1);
}

static void step_hero(Hero *h, int mdx, int mdy, const GameMap *m)
{
    unsigned char *u = g_units + (size_t)h->pool_idx * 0x1e0;
    int px = *(short *)(u + 0x92), py = *(short *)(u + 0x94);
    int ntx = board_cpto(px), nty = board_cpto(py);
    int npx = px + mdx, npy = py + mdy;

    if (!can_walk(npx, npy, h->pool_idx, m)) {
        /* deslizar por el eje libre (como el motor al rozar paredes) */
        if (mdx && can_walk(px + mdx, py, h->pool_idx, m)) npy = py;
        else if (mdy && can_walk(px, py + mdy, h->pool_idx, m)) { npx = px; }
        else { npx = px; npy = py; }
    }
    if (npx == px && npy == py) return;

    *(short *)(u + 0x92) = (short)npx;
    *(short *)(u + 0x94) = (short)npy;
    int tx = board_cpto(npx), ty = board_cpto(npy);
    if (tx != ntx || ty != nty) occupy(ntx, nty, tx, ty, h->pool_idx);
}

static void follow_leader(Hero *h, const GameMap *m)
{
    unsigned char *me = g_units + (size_t)h->pool_idx * 0x1e0;
    unsigned char *ld = g_units + (size_t)g_hero[0].pool_idx * 0x1e0;
    int dx = (int)*(short *)(ld + 0x92) - (int)*(short *)(me + 0x92);
    int dy = (int)*(short *)(ld + 0x94) - (int)*(short *)(me + 0x94);
    if (abs(dx) < 20 && abs(dy) < 20) {
        h->state = STATE_IDLE;
        return;
    }
    h->state = STATE_WALK;
    h->dir = (abs(dx) > abs(dy))
        ? (dx > 0 ? 6 : 2) : (dy > 0 ? 0 : 4);
    int mdx = (dx > 0) - (dx < 0), mdy = (dy > 0) - (dy < 0);
    step_hero(h, mdx, mdy, m);
}

/* ------------------------------------------------------------------ */
/* objdraw (casos especiales en vivo) + dialog                         */

static int g_obj_ops;

static void emit_count(const char *line) { (void)line; g_obj_ops++; }

static Dialog *g_dialog;
static int g_dlg_entry;
static int g_dlg_open;
static char g_dlg_wrapped[8][96];
static int g_dlg_lines;

static int filter_ascii(unsigned char c)
{
    if (c >= 32 && c < 127) return c;
    if (c == 0x92 || c == 0xa1) return '\'';   /* comilla curva cp1252 */
    if (c == 0x93 || c == 0x94) return '"';
    return '?';
}

static void wrap_dialog_text(const unsigned char *text, int len)
{
    g_dlg_lines = 0;
    char flat[512];
    int n = 0;
    for (int k = 0; k < len && n < 500; k++)
        flat[n++] = (char)filter_ascii(text[k]);
    flat[n] = 0;
    int pos = 0;
    while (pos < n && g_dlg_lines < 8) {
        int take = 60;
        if (pos + take >= n) take = n - pos;
        else {
            int cut = pos + take;
            while (cut > pos && flat[cut] != ' ') cut--;
            if (cut > pos) take = cut - pos + 1;
        }
        memcpy(g_dlg_wrapped[g_dlg_lines], flat + pos, (size_t)take);
        g_dlg_wrapped[g_dlg_lines][take] = 0;
        g_dlg_lines++;
        pos += take;
    }
}

/* ------------------------------------------------------------------ */

static const char *g_assets_root;

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "uso: rayapp <assets_root> [--shot out.png N]\n");
        return 2;
    }
    g_assets_root = argv[1];
    const char *shot_path = NULL;
    int shot_frames = 0;
    for (int i = 2; i + 2 < argc; i++) {
        if (!strcmp(argv[i], "--shot")) {
            shot_path = argv[i + 1];
            shot_frames = atoi(argv[i + 2]);
        }
    }
    g_demo_active = (shot_path != NULL);

    /* --- entorno de stats (globals sinteticos + tablas reales del ELF) --- */
    g_menv.reset_my_stat = hook_reset_my_stat;
    for (int i = 0; i < MYSTAT_N_PARTY_GLOBALS; i++)
        g_menv.party_globals[i] = &g_party_globals[i];
    g_menv.dungeon_play = &g_dungeon_play;
    g_menv.hardcore_mode = &g_hardcore;
    g_menv.current_field_map = &g_cur_map;
    g_menv.next_field_map = &g_next_map;
    g_menv.tmp_element = &g_tmp_element;

    memset(g_party_struct, 0, sizeof g_party_struct);
    *(unsigned short *)(g_party_struct + 0x90) = 30;   /* party_lvl */
    g_renv.fun_5d95e = NULL;
    g_renv.tail_hook = NULL;
    g_renv.map_data = MAP_DATA;
    g_renv.current_field_map = 0;
    g_renv.next_field_map = 0;
    g_renv.hardcore_mode = 0;
    g_renv.g_11bbf6 = 0;
    g_renv.g_11bc09 = g_class_by_group;
    g_renv.blade_dungeon = BLADE_DUNGEON_DATA;
    g_renv.party_struct = g_party_struct;
    g_renv.wave_level_5 = g_wave5;
    g_renv.wave_level_6 = g_wave6;

    /* --- mapa --- */
    char path[512];
    snprintf(path, sizeof path, "%s/mapData/mapData_0.dat", g_assets_root);
    GameMap *m = map_load_file(path);
    if (!m) { fprintf(stderr, "no se pudo cargar %s\n", path); return 1; }
    Canvas *floor = map_compose_floor(m, g_assets_root);
    if (!floor) { fprintf(stderr, "faltan atlas resultimage_%d/%d\n", m->vv, m->id2); return 1; }
    map_compose_objects(floor, m, g_assets_root);

    /* --- board (struct de mapa del motor) --- */
    g_board = calloc(0x5200, 1);
    g_board[0x5155] = (unsigned char)m->w;
    g_board[0x5156] = (unsigned char)m->h;
    for (int x = 0; x < m->w; x++)
        for (int y = 0; y < m->h; y++) {
            g_board[x * 0x33 + y + 0xd] = (m->flags[x * m->h + y] != 0);
            g_board[x * 0x33 + y + 0x472c] = 0xff;
        }

    /* --- unitpool --- */
    g_pool.unit_counts = g_unit_counts;
    g_pool.unit_index = g_unit_index;
    g_pool.units = g_units;
    g_pool.max_enemy_spawn = &g_max_enemy_spawn;
    g_pool.field_map = g_board;
    g_pool.spawn_unit_out = &g_spawn_unit_out;
    g_pool.spawn_monster_count_out = &g_spawn_monster_count;
    g_pool.status_hooks = &g_uhooks;
    g_pool.pause_byte = &g_pause_byte;
    g_pool.set_my_stat = pool_set_my_stat;
    g_pool.set_unit_image_number = pool_noop_unit_image;
    g_pool.set_npc_unit_type = pool_noop_npc_type;
    g_pool.set_our_unit_type = pool_set_our_unit_type;

    memset(g_units, 0, sizeof g_units);   /* byte 0xd8 (used) a 0 */

    /* 3 heroes (setMyStat nueva partida encadena resetMyStat fase A) */
    spawn_hero(0, 0, 10, 10);
    spawn_hero(1, 1, 12, 10);
    spawn_hero(2, 2, 10, 12);
    /* enemigos (setMyStat rama enemigo + CHAR_DATA real) */
    for (int i = 0; i < 3; i++) {
        unsigned char *u = unitpool_add_new_unit(&g_pool, 1 + i, 1);
        u[0xd9] = 1;
        unitpool_drop_unit(&g_pool, (unsigned)(14 + i * 2), (unsigned)(9 + i), u[0], 1);
    }

    /* --- boss (Marduk id 0x6f) --- */
    BossUnit boss = {0};
    boss.id = 0x6f;
    boss.hp = boss.hp_max = 1000;
    g_boss_px = g_boss_tx = 20 * 18;
    g_boss_py = g_boss_ty = 6 * 18;
    BossHooks bhooks = { bh_rng, bh_move_to_target, bh_set_target_area,
                         bh_skill_effect, bh_set_direction, bh_spawn_minions,
                         bh_on_event };
    boss_refresh_phase(&boss);

    /* --- camara (setCamera modo 2: seguir unidad 0) --- */
    refresh_unit_arrays();
    ScreenSize ss;
    screen_size_init(&ss, VIEW_W, VIEW_H, 0);
    Camera cam;
    camera_init(&cam, floor->w, floor->h, floor->w / 18, floor->h / 18);
    camera_set(&cam, 2, g_upx[0], 0, g_upx, g_upy, N_HEROES + 3);
    CameraEnv cenv = { ss.off_x, ss.off_y, ss.render_w, ss.render_h,
                       0, 1, &g_shake_byte };

    /* --- dialogo (escena 3, ingles) --- */
    dialog_scene_path(path, sizeof path, g_assets_root, 0, 3);
    g_dialog = dialog_load(path);

    /* --- items demo --- */
    static const int demo_items[] = {0, 10, 50, 120, 300, 500};
    int demo_idx = 0;
    char item_msg[128] = "I: muestra items";

    /* --- raylib --- */
    SetTraceLogLevel(LOG_ERROR);
    InitWindow(WIN_W, WIN_H, "AurumBladeEX - port minimo (raylib)");
    SetTargetFPS(30);

    Canvas *vp = canvas_new(VIEW_W, VIEW_H);
    Image img = { .data = vp->px, .width = VIEW_W, .height = VIEW_H,
                  .mipmaps = 1, .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
    Texture2D screen_tex = LoadTextureFromImage(img);

    int debug = 0;
    int frame_no = 0;

    while (!WindowShouldClose()) {
        /* ---------- input ---------- */
        int mdx = 0, mdy = 0;
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) || demo_down(frame_no, KEY_RIGHT)) mdx += 1;
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A) || demo_down(frame_no, KEY_LEFT)) mdx -= 1;
        if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S) || demo_down(frame_no, KEY_DOWN)) mdy += 1;
        if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W) || demo_down(frame_no, KEY_UP)) mdy -= 1;

        Hero *h0 = &g_hero[0];
        unsigned char *u0 = g_units + (size_t)h0->pool_idx * 0x1e0;
        int dying = ((UnitStat *)u0)->status_96 == 4;

        if (mdx || mdy) {
            h0->dir = (mdx > 0) ? ((mdy > 0) ? 7 : (mdy < 0 ? 5 : 6))
                    : (mdx < 0) ? ((mdy > 0) ? 1 : (mdy < 0 ? 3 : 2))
                    : (mdy > 0) ? 0 : 4;
        }
        if ((IsKeyPressed(KEY_SPACE) || demo_hit(frame_no, KEY_SPACE)) && !dying
            && h0->state != STATE_ATTACK) {
            h0->state = STATE_ATTACK;
            h0->attack_done = 0;
            unit_set_status((UnitStat *)u0, 2, &g_uhooks, &g_pause_byte);
        }
        if (h0->state == STATE_ATTACK) {
            int nf = paperdoll_block_frames(h0->pd, STATE_ATTACK,
                                            paperdoll_mini_dir(h0->dir));
            if (((UnitStat *)u0)->frame_ac / 6 >= nf) {
                h0->state = STATE_IDLE;
                unit_set_status((UnitStat *)u0, 0, &g_uhooks, &g_pause_byte);
            }
        } else if (!dying) {
            h0->state = (mdx || mdy) ? STATE_WALK : STATE_IDLE;
        }
        if ((mdx || mdy) && !dying && h0->state != STATE_ATTACK)
            step_hero(h0, mdx, mdy, m);
        for (int i = 1; i < N_HEROES; i++)
            if (((UnitStat *)(g_units + (size_t)g_hero[i].pool_idx * 0x1e0))->status_96 != 4)
                follow_leader(&g_hero[i], m);

        if (IsKeyPressed(KEY_K) || demo_hit(frame_no, KEY_K)) {
            if (dying) {
                unit_set_status((UnitStat *)u0, 0, &g_uhooks, &g_pause_byte);
                h0->state = STATE_IDLE;
            } else {
                unit_set_status((UnitStat *)u0, 4, &g_uhooks, &g_pause_byte);
                h0->state = STATE_DEATH;
            }
        }
        if (IsKeyPressed(KEY_H) || demo_hit(frame_no, KEY_H)) {
            cenv.shake_flag = 1; g_shake_byte = 2;
        }
        if (IsKeyPressed(KEY_Q) || demo_hit(frame_no, KEY_Q)) {
            boss.hp -= 100;
            if (boss.hp < 0) boss.hp = 0;
            boss_refresh_phase(&boss);
        }
        if (IsKeyPressed(KEY_I) || demo_hit(frame_no, KEY_I)) {
            int id = demo_items[demo_idx % 6];
            demo_idx++;
            ItemRef it = { (short)id, {0}, 1, 0 };
            snprintf(item_msg, sizeof item_msg,
                     "item %d: tipo=%d equip=%d precio=%d",
                     id, ITEM_DATA[id * 9], item_check_equip(ITEM_DATA[id * 9]),
                     item_sell_price(&it));
        }
        if (IsKeyPressed(KEY_R) || demo_hit(frame_no, KEY_R)) {
            resetstat_reset_my_stat(u0, &g_renv);
            int lv = *(unsigned char *)(u0 + 0x34);
            snprintf(item_msg, sizeof item_msg,
                     "resetMyStat fase A: u[0x34]=%d", lv);
        }
        if (IsKeyPressed(KEY_F1)) debug = !debug;
        if ((IsKeyPressed(KEY_E) || demo_hit(frame_no, KEY_E)) && g_dialog) {
            if (!g_dlg_open) {
                g_dlg_open = 1;
                g_dlg_entry = 0;
            } else {
                g_dlg_entry++;
                if (g_dlg_entry >= g_dialog->count) g_dlg_open = 0;
            }
            if (g_dlg_open) {
                const DialogEntry *e = &g_dialog->entries[g_dlg_entry];
                wrap_dialog_text(e->text, e->len);
            }
        }

        /* ---------- simulacion ---------- */
        unit_update_action_count((UnitStat *)u0, g_pause_byte);
        for (int i = 1; i < N_HEROES; i++)
            unit_update_action_count(
                (UnitStat *)(g_units + (size_t)g_hero[i].pool_idx * 0x1e0),
                g_pause_byte);

        boss.frame++;
        boss_update(&boss, &bhooks);
        if (boss.mode_c9 == 4 && boss.frame % 30 == 0) {
            boss.mode_c9 = 0;
            boss.tint_cc = 0;
        }

        g_obj_ops = 0;
        g_oenv.counter_b++;  /* tick del global 0x10fdb0 por frame */

        refresh_unit_arrays();
        camera_update(&cam, &cenv, g_upx, g_upy, MAX_UNITS);
        camera_draw_limits(&cam);
        if (cenv.shake_flag && g_shake_byte == 0) cenv.shake_flag = 0;
        if (g_shake_byte > 0 && frame_no % 10 == 0) g_shake_byte--;

        /* ---------- render (drawMap @0x33b3c) ---------- */
        memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
        int dx = cam.draw_x, dy = cam.draw_y;
        int sx, sy, w, h, ddx, ddy;
        if (dx < 0) { ddx = -dx; sx = 0; w = ss.render_w + dx; }
        else { ddx = 0; sx = dx; w = ss.render_w; if (floor->w < dx + w) w += floor->w - (dx + w); }
        if (dy < 0) { ddy = -dy; sy = 0; h = ss.render_h + dy; }
        else { ddy = 0; sy = dy; h = ss.render_h; if (floor->h < dy + h) h += floor->h - (dy + h); }
        if (w > 0 && h > 0)
            canvas_copy_rect(vp, floor, sx, sy, w, h, ddx, ddy);

        int n_tiles = cam.map_w_tiles > 0 ? cam.map_w_tiles : 0;
        for (int row = cam.draw_row0; row <= cam.draw_row1; row++) {
            if (row < 0 || row >= 0x33) continue;
            for (int col = cam.draw_col0; col <= cam.draw_col1; col++) {
                if (col < 0 || col >= n_tiles) continue;
                int ty = row, tx = col;
                if (tx >= m->w || ty >= m->h) continue;

                /* objetos especiales capa3 (>=0x91): ops de drawMapObject */
                int oid = m->capa3[tx * m->h + ty];
                if (oid != 0xffff && oid >= 0x91) {
                    int osx = tx * 18 - cam.draw_x, osy = ty * 18 - cam.draw_y;
                    obj_draw_object(&g_oenv, oid, 0, 0, 0, osx, osy, emit_count);
                }

                int id = g_board[col * 0x33 + row + 0x472c];
                if (id == 0x7f || id == (unsigned char)0xff || (id & 0x80)) continue;
                int hero_i = -1;
                for (int i = 0; i < N_HEROES; i++)
                    if (g_hero[i].pool_idx == id) { hero_i = i; break; }

                int spx, spy;
                paperdoll_screen_pos(&cam, g_upx[id], g_upy[id], &spx, &spy);
                if (hero_i >= 0 && g_hero[hero_i].pd) {
                    Hero *hh = &g_hero[hero_i];
                    int mini = paperdoll_mini_dir(hh->dir);
                    int nf = paperdoll_block_frames(hh->pd, hh->state, mini);
                    if (nf > 0) {
                        int fi = (((UnitStat *)(g_units + (size_t)id * 0x1e0))->frame_ac / 6) % nf;
                        paperdoll_draw_frame(hh->pd, hh->state, mini, fi, vp, spx, spy);
                    }
                } else {
                    /* placeholder de enemigo (rombo): setUnitImageNumber
                     * (visual de monstruos) sigue siendo hook no-op */
                    for (int r = -4; r <= 4; r++) {
                        int yy = spy + r;
                        if (yy < 0 || yy >= vp->h) continue;
                        int half = 4 - abs(r);
                        for (int c = -half; c <= half; c++) {
                            int xx = spx + c;
                            if (xx < 0 || xx >= vp->w) continue;
                            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
                            p[0] = 0xc0; p[1] = 0x20; p[2] = 0x20; p[3] = 0xff;
                        }
                    }
                }
            }
        }

        /* boss marker (rombo azul; el visual de boss usa anims de skill aun sin port de sprites) */
        {
            int bpx = g_boss_px - cam.draw_x, bpy = g_boss_py - cam.draw_y;
            for (int r = -5; r <= 5; r++) {
                int yy = bpy + r;
                if (yy < 0 || yy >= vp->h) continue;
                int half = 5 - abs(r);
                for (int c = -half; c <= half; c++) {
                    int xx = bpx + c;
                    if (xx < 0 || xx >= vp->w) continue;
                    uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
                    p[0] = 0x20; p[1] = 0x40; p[2] = 0xe0; p[3] = 0xff;
                }
            }
            if (boss.mode_c9 == 4) {
                for (int r = -8; r <= 8; r++) {
                    int yy = bpy + r;
                    if (yy < 0 || yy >= vp->h) continue;
                    int half = 8 - abs(r);
                    for (int c = -half; c <= half; c++) {
                        int xx = bpx + c;
                        if (xx < 0 || xx >= vp->w) continue;
                        uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
                        p[0] = (uint8_t)(p[0] / 2); p[1] = (uint8_t)(p[1] / 2);
                        p[2] = (uint8_t)((p[2] + 0xd2) / 2); p[3] = 0xff;
                    }
                }
            }
        }

        if (debug) {
            for (int ty2 = cam.draw_row0; ty2 <= cam.draw_row1; ty2++) {
                for (int tx2 = cam.draw_col0; tx2 <= cam.draw_col1; tx2++) {
                    if (tx2 < 0 || ty2 < 0 || tx2 >= m->w || ty2 >= m->h) continue;
                    int px0 = tx2 * 18 - cam.draw_x, py0 = ty2 * 18 - cam.draw_y;
                    if (px0 < 0 || py0 < 0 || px0 + 18 > vp->w || py0 + 18 > vp->h) continue;
                    uint8_t *p = vp->px + ((size_t)(py0 + 17) * vp->w + px0 + 17) * 4;
                    if (m->flags[tx2 * m->h + ty2] != 0) { p[0]=0xff; p[1]=0x60; p[2]=0x20; p[3]=0xff; }
                    else if (g_board[tx2 * 0x33 + ty2 + 0x472c] != 0xff) { p[0]=0x40; p[1]=0xff; p[2]=0x40; p[3]=0xff; }
                    else { p[0]=0x80; p[1]=0x80; p[2]=0x80; p[3]=0xff; }
                }
            }
        }

        UpdateTexture(screen_tex, vp->px);

        BeginDrawing();
        ClearBackground((Color){24, 24, 28, 255});
        DrawTexturePro(screen_tex,
                       (Rectangle){0, 0, VIEW_W, VIEW_H},
                       (Rectangle){0, 0, WIN_W, WIN_H},
                       (Vector2){0, 0}, 0.0f, WHITE);

        DrawFPS(8, 6);
        char hud[160];
        (void)g_obj_ops;
        (void)demo_items;
        snprintf(hud, sizeof hud,
                 "mapa 0  cam=(%d,%d)  fase boss=%d hp=%d/%d  pool: %d enemigos",
                 cam.draw_x, cam.draw_y, boss_phase_of(boss.hp, boss.hp_max),
                 boss.hp, boss.hp_max, (signed char)g_unit_counts[1]);
        DrawText(hud, 8, WIN_H - 66, 18, (Color){255, 230, 120, 255});
        DrawText(item_msg, 8, WIN_H - 44, 18, (Color){140, 220, 255, 255});
        DrawText(TextFormat("objdraw ops: %d  frame %d", g_obj_ops, frame_no),
                 8, 26, 15, (Color){170, 170, 170, 255});
        DrawText("WASD mover | ESPACIO atacar | E dialogo | I items | R resetstat | Q boss | K muerte | H shake | F1 debug | ESC salir",
                 8, WIN_H - 22, 15, (Color){170, 170, 170, 255});

        if (g_dlg_open) {
            DrawRectangle(8, WIN_H - 190, WIN_W - 16, 110, (Color){10, 10, 40, 220});
            DrawRectangleLinesEx((Rectangle){8, WIN_H - 190, WIN_W - 16, 110}, 2,
                                 (Color){120, 160, 255, 255});
            if (g_dlg_entry < g_dialog->count) {
                char sp[64];
                snprintf(sp, sizeof sp, "escena 3, entrada %d/%d",
                         g_dlg_entry + 1, g_dialog->count);
                DrawText(sp, 18, WIN_H - 184, 15, (Color){255, 200, 100, 255});
                for (int l = 0; l < g_dlg_lines; l++)
                    DrawText(g_dlg_wrapped[l], 18, WIN_H - 160 + l * 22, 18, WHITE);
            }
        }
        EndDrawing();

        frame_no++;
        if (shot_path && frame_no >= shot_frames) {
            TakeScreenshot(shot_path);
            break;
        }
    }

    for (int i = 0; i < N_HEROES; i++)
        if (g_hero[i].pd) paperdoll_free(g_hero[i].pd);
    if (g_dialog) dialog_free(g_dialog);
    canvas_free(vp);
    UnloadTexture(screen_tex);
    CloseWindow();
    free(g_board);
    map_free(m);
    canvas_free(floor);
    return 0;
}

static void hook_spawn_monster(void *unit, int event, int count)
{
    unitpool_spawn_monster(&g_pool, unit, event, count);
}
