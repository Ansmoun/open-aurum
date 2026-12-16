/* rayapp.c — front-end raylib minimo del port de AurumBladeEX.
 *
 * Integra TODOS los subsistemas ya porteados y verificados (README_HECHO):
 *   map.c        createFullMap @0x49aa4 + objetos capa3 (drawMapObject def)
 *   objdraw.c    drawMapObject @0x46094 casos especiales (ops en vivo)
 *   camera.c     initScreenSize/setCamera/updateCamera/setDrawLimit @0x33e78..
 *   paperdoll.c  drawUnit @0x6c83c (3 heroes, 8 dirs, idle/walk/attack/death)
 *   unitstat.c   setUnitStatus @0x68df0 + updateUnitActionCount @0x68ecc
 *   unitpool.c   pool 0x1e0 x 0x28 + board de ocupantes + dropUnit @0x238cc
 *   move.c       unitWarMove @0x64808 + moveMap @0x69cc8 (velocidad real
 *                u[0x83]: heroes = 8 via setMyStat, enemigos CHAR_DATA)
 *   mystat.c     setMyStat @0x5fda8 (encadena resetMyStat al terminar)
 *   resetstat.c  resetMyStat @0x5d174 fase A
 *   item.c       checkEquipItem @0x63b3c + getItemSellPrice @0x63b4c
 *   boss.c       updateBossUnit @0x5cd68 (AI real, hooks inyectables)
 *   bossanim.c   fase de HP, datos por fase, patrones
 *   dialog.c     loadDialogBuffer @0x5a77c (EDIADATA, ingles)
 *   gamedata.h   tablas reales del ELF (ITEM_DATA, MAP_DATA, BLADE_DUNGEON..)
 *
 * Render fiel al motor: drawMap @0x33b3c = imagen precompuesta + viewport
 * (copy rect) + unidades fila por fila (z-order por Y) leidas del POOL activo
 * (byte 0xd8), como drawUnit original via las listas unit_index/unit_counts;
 * el grid del board queda solo para colision/intercambio (unitWarMove).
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
#include "enemyai.h"
#include "skill.h"
#include "blade.h"
#include "map.h"
#include "camera.h"
#include "dialog.h"
#include "bossanim.h"
#include "boss.h"
#include "objdraw.h"
#include "unitstat.h"
#include "unitpool.h"
#include "drop.h"
#include "mystat.h"
#include "resetstat.h"
#include "item.h"
#include "event.h"
#include "cutscene.h"
#include "unitstatus.h"
#include "npc.h"
#include "move.h"
#include "combat.h"
#include "hud.h"
#include "strtable.h"
#include "npcname.h"
#include "minimap.h"
#include "uitext.h"
#include "audio.h"
#include "boot.h"
#include "mainmenu.h"
#include "optionsmenu.h"
#include "selecthero.h"
#include "settings.h"
#include "rng.h"
#include "zone.h"
#include "eventtime.h"
#include "questemoti.h"
#include "gamedata.h"
#include "atlas.h"
#include "tables.h"
#include "atlas.h"
#include "grp.h"
#include "screenfx.h"
#include "effectstate.h"
#include "touchevent.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIEW_W 480
#define VIEW_H 320
#define WIN_W  (VIEW_W * 2)
#define WIN_H  (VIEW_H * 2)   /* default: settings.win_scale = 2 */
#define N_HEROES 3
#define MAX_UNITS 0x28   /* pool de unidades: 40 slots (unitpool.c, getUnitFromPool) */

static const char *g_assets_root;

/* ------------------------------------------------------------------ */
/* Estado global que los hooks del motor esperan via globals           */

static unsigned char g_pause_byte = 0;
static unsigned char g_shake_byte = 0;
static unsigned char g_dungeon_play = 0;
static unsigned char g_hardcore = 0;
static unsigned char g_tmp_element = 0;
static short g_cur_map = 0, g_next_map = 0;

/* --- Zonas (zone.h): estado de la maquina de recarga del motor. Cada
 * campo replica un global del ELF (addrs y slots GOT en zone.h y
 * docs/globals.md); los targets aun sin dueno en el port son bytes
 * privados con el nombre de su addr. --- */
static ZoneEnv g_zenv;
static unsigned char g_zone_mode;          /* 0x110f01 (0=loader 1=playing) */
static unsigned char g_zone_paso;          /* 0x10674c */
static unsigned char g_zone_status_aux;    /* 0x110f00 */
static int g_zone_tick;                    /* 0x10670c */
static signed char g_zone_load_arg;        /* 0x10edf1 */
static unsigned char g_z_b74b;             /* 0x10674b (case 0: 8) */
static unsigned char g_z_b74a;             /* 0x10674a (case 1: 0) */
static unsigned char g_z_b11f05;           /* 0x110f05 (case 1: 8) */
static int g_z_w11c3fc;                    /* 0x11c3fc (case 0: -1) */
static unsigned char g_z_b10fb20;          /* 0x10fb20 (case 0: getRandom(0x42)) */
static int g_z_w11c41c;                    /* 0x11c41c (case 1/paso 7: 1) */
static unsigned char g_z_b10fddc;          /* 0x10fddc (case 1/paso 7: 0) */
static int g_z_p10fdc8;                    /* 0x10fdc8 (case 0xa) */
static int g_z_p110a34;                    /* 0x110a34 (case 5: 0x1e) */
static int g_z_case_b;                     /* *(0x79a50) -> 0xc4d9e */
static unsigned char g_z_case_c;           /* *(0x79a4c) -> 0xc42a9 */
static unsigned char g_z_b10fdcc;          /* 0x10fdcc (case 0xc: 0; DISTINTO de 0x10fddc) */
static short g_z_s10698c;                  /* 0x10698c (paso 7: -1) */
static unsigned char g_z_b10fee0;          /* 0x10fee0 (paso 7: 0xff) */
static unsigned char g_z_b106731;          /* 0x106731 (paso 7: 0xff) */
static unsigned int g_z_frame_budget;      /* 0x7d01c (paso 8: 0x3840/0x4650) */
static unsigned char g_z_budget_alt;       /* 0x1062e8 */
static short g_z_p110a1c;                  /* 0x110a1c (== cur) */
static unsigned char g_z_p110a12;          /* 0x110a12 (== 0) */
static short g_z_p110a1a;                  /* 0x110a1a (tx del spawn) */
static short g_z_p110a18;                  /* 0x110a18 (ty del spawn) */
static unsigned char g_z_p106739;          /* 0x106739 (gate 1) */
static unsigned char g_z_p106738;          /* 0x106738 (gate 2, 0 al final) */
static int g_z_p110f03;                    /* 0x110f03 (diff A) */
static int g_z_p106734;                    /* 0x106734 (diff B + copia) */
static unsigned char g_z_warp_gate;        /* 0x106980 */
static short g_z_warp_map;                 /* 0x106986 */
static short g_z_warp_px;                  /* 0x106984 */
static short g_z_warp_py;                  /* 0x106982 */
static void *g_zone_leader;                /* *(0x79318) = 0x11181c -> lider */
static unsigned char g_z_cash_byte;        /* byte 0 del struct de fn_50d90/0x50d90 */
static unsigned short g_z_110a16;          /* *(GOT 0x7953c) = 0x110a16 */
static unsigned char g_z_poolmgr[0x10];    /* 0x111818 (questEmoticonCheck) */
static unsigned char *g_z_unit_ptrs[0x50]; /* 0x11195c array de unit* */
static short g_quest_type_table[0x100];    /* 0x110dae questTypeTable (.bss) */
static unsigned char g_z_timest[0x20];     /* 0x10e940 struct de eventtime */
static unsigned char g_game_play_status;   /* target de setGamePlayStatus @0x22850 */
static const signed char ZONE_B875C = 0x75; /* .rodata @0xb875c (arg de fn_4cfb8) */
static unsigned short g_party_globals[MYSTAT_N_PARTY_GLOBALS];
static unsigned short g_wave5 = 0, g_wave6 = 0;
static unsigned char g_class_by_group[16] = {0,1,2,3,4,5,6,7,8,9,10,0,0,0,0,0};
static unsigned char g_party_struct[0x100];

static ResetstatEnv g_renv;

/* play2 @0x68b64: contador de ticks del productor del BGM del area.
 * setGameStatusGamePlaying caso 1 @0x5a8c4 lo pone a 1 al entrar a jugar;
 * play2 lo incrementa por frame y al superar 0x14 resuelve el BGM del mapa. */
static int s_bgm_tick = 0;

static void hook_reset_my_stat(unsigned char *u)
{
    resetstat_reset_my_stat(u, &g_renv);
}

static MystatEnv g_menv;

/* UnitPoolEnv.set_my_stat(u, param_2) -> setMyStat @0x5fda8: addNewUnit
 * @0x56df8 pasa el type sin transformar (0 = nuestro -> rama heroe,
 * u[0x83] = 8; 1 = enemigo -> rama enemigo, CHAR_DATA[charIdx*0x1a+6]). */
static void pool_set_my_stat(unsigned char *u, int is_enemy)
{
    mystat_set_my_stat(u, is_enemy, &g_menv);
}

/* getRandom @0x6baf4 real (xorshift 0xb777c + srand48(time+estado)); el
 * placeholder rand() % n se retiró al portar rng.c. */
static int app_rng(int n) { return rng_get(n); }

static int hook_is_hero_unit(UnitStat *u)
{
    unsigned char *b = (unsigned char *)u;
    return b[2] < N_HEROES && b[0xd9] == 0;
}

static void hook_spawn_monster(void *unit, int event, int count);

static UnitStatHooks g_uhooks = { app_rng, hook_is_hero_unit, hook_spawn_monster };

static UnitPoolEnv g_pool;
static unsigned char g_unit_counts[4];   /* 1 byte por tipo (0-2, NPC incluido) */
static unsigned char g_unit_index[0x1e0];   /* 0x28 slots x 3 tipos x 4 B */
static unsigned char g_units[0x28 * 0x1e0];
static unsigned char g_max_enemy_spawn = 8;
static unsigned short g_spawn_monster_count;
static unsigned char *g_spawn_unit_out;
static unsigned char *g_board;

/* ---- eventos (event.c: loadEvent/putEvent/runEvent/checkEvent/runResult) ---- */
static EventEnv g_eenv;
static unsigned short g_event_globals[1024];  /* globals s16 (tipo 3 / handler 1) */
static unsigned char g_flagbytes[1024];       /* flagbytes (0x16/0x19, handlers 19/22) */
static int g_dialog_scene;                   /* escena abierta (dialogKeyPressed) */

/* ---- IA de enemigos (enemyai.c: updateEnemyUnitCommon @0x64260) ---- */
static EnemyAIEnv g_eaienv;
static NpcLayer3Result g_npc_layer3;   /* spawnX/spawnY = puntos 0xb7 de capa3 */

/* ---- cutscene de la apertura (setCutScene @0x3516c / runCutScene
 * @0x352c8; status 6 del motor @0x65d9e). g_cs se pone a cero UNA vez en
 * world_setup (equivale al bss inicial: passCutScene se hereda entre
 * cutscenes encadenadas, setCutScene NO la toca). ---- */
static CutScene g_cs;
static CutSceneEnv g_csenv;
static int g_cs_active;         /* status 6: cutscene en marcha */
static int g_fade_level;        /* nivel @0x89488: alfa del overlay, 0=visible..0xff=negro */
static int g_fade_flag;         /* flag @0x89480: overlay activo */
static int g_cs_walk_tx, g_cs_walk_ty; /* objetivo del op 0 sub 2 en curso */
static int g_map_entry_pending; /* putEvent(2,4,0,0) del primer frame @0x65886 */
static char g_item_msg[128] = "I: muestra items";

/* ---- movimiento (move.c: unitWarMove/moveMap) ---- */
static MoveEnv g_moveenv;
static unsigned char g_input_buffer = 8;      /* dir bufferizada de respaldo */
static unsigned char g_attack_pending = 0;    /* byte global de ataque pendiente */
/* cola de encadenado del combo (warKeyFire @0x5796c pone el queue byte a 1
 * aunque el lider este en status 2; updateCombo @0x5be14 lo consume al
 * terminar el swing para lanzar el siguiente golpe). */
static unsigned char g_attack_chain = 0;

/* ---- combate (combat.c: normalHitUnit @0x61634 y órbita, M2a) ---- */
static CombatEnv g_cenv;
static char g_combat_msg[128] = "ESPACIO atacar (nucleo melee M2a)";

/* pools de prints de dano/critico (setDamagePrint @0x566c0, hud.c u37;
 * originales en .bss 0x11009c / 0x110024) */
static unsigned char g_dmg_pool[HUD_DMGPRINT_SLOTS * HUD_PRINT_STRIDE];
static unsigned char g_crit_pool[HUD_CRITPRINT_SLOTS * HUD_PRINT_STRIDE];
static HudPrintEnv g_printenv = { g_dmg_pool, g_crit_pool };
/* stats del lider para el texto del HUD (drawHPMPGage @0x37de2) */
static int g_hud_hp, g_hud_hpmax, g_hud_mp, g_hud_mpmax, g_hud_lvl;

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
/* Script de la pantalla de opciones (--png --screen options): toggles,
 * ajustes (resolucion/filtro/volumenes) y pagina KEY BINDINGS. Solo
 * verificacion. */
static const DemoKey g_demo_options[] = {
    {20, KEY_DOWN}, {40, KEY_DOWN}, {60, KEY_DOWN},
    {80, KEY_ENTER}, {100, KEY_ENTER},
    {120, KEY_DOWN}, {140, KEY_ENTER},
    {160, KEY_RIGHT},
    {180, KEY_DOWN}, {200, KEY_DOWN},
    {220, KEY_RIGHT}, {240, KEY_LEFT},
    {260, KEY_DOWN}, {280, KEY_RIGHT}, {300, KEY_LEFT},
    {320, KEY_DOWN}, {340, KEY_RIGHT}, {360, KEY_LEFT},
    {380, KEY_DOWN}, {400, KEY_RIGHT},
    {420, KEY_DOWN}, {440, KEY_ENTER},
    {460, KEY_DOWN}, {480, KEY_ENTER},
    {500, KEY_DOWN},
};
/* Script del flujo titulo -> SETTINGS -> opciones -> back (handover). */
static const DemoKey g_demo_title[] = {
    {15, KEY_DOWN}, {35, KEY_DOWN}, {55, KEY_ENTER}, {100, KEY_ESCAPE},
};
static const DemoKey *g_demo_cur = g_demo;
static size_t g_demo_n = sizeof g_demo / sizeof g_demo[0];
/* El demo scriptado SOLO corre en modo --shot; en juego normal no toca
 * el input del jugador. */
static int g_demo_active;
static int demo_hit(int frame, int k)
{
    if (!g_demo_active) return 0;
    for (size_t i = 0; i < g_demo_n; i++)
        if (g_demo_cur[i].f == frame && g_demo_cur[i].k == k) return 1;
    return 0;
}
static int demo_down(int frame, int k)
{
    if (!g_demo_active) return 0;
    for (size_t i = 0; i < g_demo_n; i++)
        if (g_demo_cur[i].k == k && frame >= g_demo_cur[i].f &&
            frame < g_demo_cur[i].f + 12)
            return 1;
    return 0;
}

/* --- capa de input mapeable (settings: keys por accion SA_*; opciones ->
 * KEY BINDINGS). Los scripts de demo/replay siguen usando las teclas
 * DEFAULT (documentado: demo_hit/demo_down entran SIEMPRE). --- */
static const int SA_DEFAULT_KEY[SA_COUNT] = {
    KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_ENTER, KEY_ESCAPE,
    KEY_SPACE, KEY_M, KEY_E
};

int sa_pressed(int act, int frame)
{
    int k = settings_get()->keys[act];
    if (k > 0 && IsKeyPressed(k)) return 1;
    return demo_hit(frame, SA_DEFAULT_KEY[act]);
}

int sa_down(int act, int frame)
{
    int k = settings_get()->keys[act];
    if (k > 0 && IsKeyDown(k)) return 1;
    return demo_down(frame, SA_DEFAULT_KEY[act]);
}

const char *sa_key_name(int key)
{
    switch (key) {
    case KEY_ESCAPE: return "ESC";
    case KEY_ENTER: return "ENTER";
    case KEY_KP_ENTER: return "ENTER";
    case KEY_SPACE: return "SPACE";
    case KEY_TAB: return "TAB";
    case KEY_BACKSPACE: return "BKSP";
    case KEY_UP: return "UP";
    case KEY_DOWN: return "DOWN";
    case KEY_LEFT: return "LEFT";
    case KEY_RIGHT: return "RIGHT";
    case KEY_LEFT_SHIFT: return "LSHIFT";
    case KEY_LEFT_CONTROL: return "LCTRL";
    case KEY_LEFT_ALT: return "LALT";
    default: break;
    }
    static char buf[8];
    if (key >= 32 && key < 127) {
        buf[0] = (char)key; buf[1] = 0;
        return buf;
    }
    snprintf(buf, sizeof buf, "K%d", key);
    return buf;
}

/* ------------------------------------------------------------------ */
/* Heroes                                                              */

typedef struct {
    int pool_idx;
    int state;
    int dir;
    int attack_done;
    int combo;       /* golpe actual de la cadena (updateCombo @0x5be14) */
    int wall_dir;    /* u[0x97] en modo rozar-pared (0xb4) */
    int wall_sign;   /* u[0xb6]: sentido de rotacion contra paredes */
    Paperdoll *pd;
} Hero;

static Hero g_hero[N_HEROES];
static unsigned short g_upx[MAX_UNITS], g_upy[MAX_UNITS];

/* addNewUnit @0x2a0b8 case 0x17 (seleccion de personaje): crea la unidad
 * nuestra SIN dropUnit -> existe en el pool (slot 0 reservado, u[0xd8]=1,
 * px/py=0) pero fuera del mapa. El init de partida nueva @0x5253c solo la
 * POSICIONA despues de la intro. */
static void spawn_hero_nodrop(int hero, int charIdx)
{
    unsigned char *u = unitpool_add_new_unit(&g_pool, charIdx, 0);
    if (!u) { fprintf(stderr, "pool agotado\n"); exit(1); }
    u[0] = (unsigned char)((u - g_units) / 0x1e0);   /* byte 0 = indice de pool */
    g_hero[hero].pool_idx = u[0];
    g_hero[hero].state = STATE_IDLE;
    g_hero[hero].dir = 0;
    g_hero[hero].attack_done = 0;
    u[0xd9] = 0;

    int parts[NUM_SLOTS];
    paperdoll_resolve_parts(charIdx, parts);
    g_hero[hero].pd = paperdoll_load(g_assets_root, parts, paperdoll_arch(charIdx));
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

/* Visual de unidades no-heroe: paperdoll cacheado por slot de pool sobre
 * el snapshot de u[4..0x10] (setUnitImageNumber @0x69290 real, llamado por
 * addNewUnit). Si el pool recicla el slot, el snapshot cambia -> recarga.
 * arch == -1 -> sin imagen (el original salta loadMyAnim); NULL tambien si
 * los assets no cargan (fallback de render: rombo). */
typedef struct {
    Paperdoll *pd;
    int tried;
    int arch;
    int snap[NUM_SLOTS];
} UnitVis;
static UnitVis g_uvis[MAX_UNITS];

static Paperdoll *unit_vis_paperdoll(int id)
{
    const unsigned char *u = g_units + (size_t)id * 0x1e0;
    int arch = *(const short *)(u + 4);
    int snap[NUM_SLOTS] = {
        [SLOT_HELMET]    = (signed char)u[6],
        [SLOT_HEAD]      = (signed char)u[7],
        [SLOT_BODY]      = *(const short *)(u + 8),
        [SLOT_SWORD]     = (signed char)u[0xa],
        [SLOT_SHIELD]    = (signed char)u[0xb],
        [SLOT_ARMOR]     = (signed char)u[0xc],
        [SLOT_RIGHTHAND] = (signed char)u[0xd],
        [SLOT_LEFTHAND]  = (signed char)u[0xe],
        [SLOT_BOOTS]     = (signed char)u[0xf],
        [SLOT_ETCLAYER]  = (signed char)u[0x10],
    };
    UnitVis *v = &g_uvis[id];
    if (v->tried && v->arch == arch &&
        memcmp(v->snap, snap, sizeof snap) == 0)
        return v->pd;
    if (v->pd) { paperdoll_free(v->pd); v->pd = NULL; }
    v->tried = 1;
    v->arch = arch;
    memcpy(v->snap, snap, sizeof snap);
    if (arch < 0)
        return NULL;
    v->pd = paperdoll_load(g_assets_root, snap, arch);
    if (!v->pd)
        fprintf(stderr, "paperdoll de unidad %d (char %d) no cargo\n",
                id, *(const short *)(u + 2));
    return v->pd;
}

/* Estela del arma (loadMySword @0x69074 -> checkAndCreateSword @0x53b78):
 * atlas swordData/swordData_%d.dat + swordImage/swordImage_%d.png con el
 * file id de la espada equipada (SLOT_SWORD via pairs del ELF). El dat
 * verifica el formato atlas del port: [hp u32 BE=4][n][fw][fh] + n x (w,h)
 * (swordData_0: n=12, fw=28, fh=26, 58 bytes EOF exacto; imagen 140x78 =
 * grid 5x3). Variant -1: el dat de espada no lleva tabla de paleta en el
 * offset 4 (createChangePaletteImage solo recolora con variant >= 0).
 * El barrido 1:1 (struct 0x1fc del objeto espada, moveMapSword @0x6a1c0,
 * hitWeaponAttack @0x6340c con createAttackEffect) sigue siendo deuda M2b:
 * aqui la estela avanza sus frames con la animacion de ataque, anclada
 * frente al lider. */
static int s_estela_fid = -1;
static Atlas *s_estela;

static Atlas *estela_get(int sword_slot_id)
{
    int fid = paperdoll_sword_file_id(sword_slot_id);
    if (fid == s_estela_fid && s_estela)
        return s_estela;
    if (s_estela) { atlas_free(s_estela); s_estela = NULL; }
    s_estela_fid = fid;
    if (fid < 0)
        return NULL;
    char dat[256], png[256];
    snprintf(dat, sizeof dat, "%s/swordData/swordData_%d.dat", g_assets_root, fid);
    snprintf(png, sizeof png, "%s/swordImage/swordImage_%d.png", g_assets_root, fid);
    s_estela = atlas_load_variant(dat, png, -1);
    return s_estela;
}

/* Colision REAL: checkPositionMoveO @0x23728 (portada en unitpool.c).
 * Celda ocupada por OTRA unidad = bloqueada; el original jamas intercala. */
static int can_walk_tile(int tx, int ty, int unit_idx)
{
    return unitpool_check_position_move_o(&g_pool, tx, ty, unit_idx, 0);
}

static void occupy(int old_tx, int old_ty, int new_tx, int new_ty, int idx)
{
    /* board_set/remove_unit_cell operan sobre board+0x472c (ver camera.h):
     * sin el base escriben en la zona de flags y la unidad queda sin
     * registrar (desaparecia al salir su tile de spawn del viewport). */
    if (old_tx >= 0)
        board_remove_unit_cell(g_board + 0x472c, (signed char)g_board[0x5155],
                               (signed char)g_board[0x5156], old_tx, old_ty,
                               (unsigned char)idx);
    board_set_unit_cell(g_board + 0x472c, (signed char)g_board[0x5155],
                        (signed char)g_board[0x5156], new_tx, new_ty,
                        (unsigned char)idx, 1);
}

/* ---- dirvec del motor ----
 * dirvec @ELF 0x7d8c0 (tabla de 8 dirs x (dx,dy) i8); 0=abajo, antihorario.
 * El MOVIMIENTO del lider es move.c (unitWarMove @0x64808 + moveMap
 * @0x69cc8, velocidad real u[0x83]); aqui queda la tabla para el interact
 * (checkAndDo) y los seguidores.
 * updateOurUnit @0x6bacc: el seguidor copia u[0x83] del lider y sigue con
 * radio^2 = 2916 = 54^2 (literal ELF 0x5bd04). */
static const signed char DIRVEC[8][2] = {
    { 0, 1}, {-1, 1}, {-1, 0}, {-1,-1}, { 0,-1}, { 1,-1}, { 1, 0}, { 1, 1}
};
#define FOLLOW_RADIUS2 2916

static int get_target_direction1(int dx, int dy)
{
    if (dx == 0) return (dy < 0) ? 4 : 0;
    if (dx < 0)  return (dy > 0) ? 1 : (dy == 0 ? 2 : 3);
    return (dy > 0) ? 7 : (dy == 0 ? 6 : 5);
}

static int rotate_dir(int dir, int step)
{
    dir += step;
    while (dir > 7) dir -= 8;
    while (dir < 0) dir += 8;
    return dir;
}

static void apply_step(unsigned char *u, int idx, int px, int py, int sx, int sy)
{
    int otx = board_cpto(px), oty = board_cpto(py);
    int npx = px + sx, npy = py + sy;
    int ntx = board_cpto(npx), nty = board_cpto(npy);
    if (ntx != otx || nty != oty)
        occupy(otx, oty, ntx, nty, idx);
    *(short *)(u + 0x92) = (short)npx;
    *(short *)(u + 0x94) = (short)npy;
}

/* ---- hooks de move.c (unitWarMove/moveMap) ---- */

/* putEvent(2,0,tx,ty) + runEvent: el original encola por frame con
 * movimiento real (no solo al cambiar de tile). */
static void mv_put_event(void *ud, int tx, int ty)
{
    (void)ud;
    event_put(&g_eenv, 2, 0, tx, ty);
    event_run(&g_eenv);
}

/* setUnitStatus @0x68df0 del lider (0 idle / 1 walk); el estado del paperdoll
 * se mantiene en sintonia. */
static void mv_set_status(void *ud, unsigned char *u, int st)
{
    unit_set_status((UnitStat *)u, st, &g_uhooks, &g_pause_byte);
    if (ud)
        ((Hero *)ud)->state = st;
}

/* ---- hooks de combat.c (normalHitUnit/hitSwordAttack/commonAct) ---- */
static int cenv_rand(int n) { return app_rng(n); }

static void cenv_print(void *ud, int type, int px, int py, int value)
{
    (void)ud;
    /* setDamagePrint @0x566c0 (pool 0x8996c, PORTADO en hud.c u37). */
    hud_set_damage_print(&g_printenv, type, (short)px, (short)py,
                         (unsigned)value);
    snprintf(g_combat_msg, sizeof g_combat_msg, "DMG %d %d %d %d",
             type, px, py, value);
}

static void cenv_put_event(void *ud, int p1, int p2, int p3, int p4)
{
    (void)ud;
    event_put(&g_eenv, p1, p2, p3, p4);
    event_run(&g_eenv);
}

static void cenv_set_status(void *ud, unsigned char *u, int st)
{
    (void)ud;
    unit_set_status((UnitStat *)u, st, &g_uhooks, &g_pause_byte);
    if ((int)((u - g_units) / 0x1e0) == g_hero[0].pool_idx) {
        /* sync del paperdoll del lider: 4 = death, 0/5 = idle (el flinch
         * 5 no tiene anim propia aun) */
        g_hero[0].state = (st == 4) ? STATE_DEATH : (st == 0 ? STATE_IDLE
                                                             : g_hero[0].state);
    }
}

static void mv_on_attack_action(void *ud, unsigned char *u)
{
    (void)ud;
    combat_action_attack_common_act(&g_cenv, u);
}

static void mv_on_sword_attack(void *ud, unsigned char *u)
{
    (void)ud;
    combat_search_sword_unit_attack(&g_cenv, u);
}

/* ---- hooks de enemyai.c (updateEnemyUnitCommon) ---- */
static void eai_set_status(unsigned char *u, int st)
{
    unit_set_status((UnitStat *)u, st, &g_uhooks, &g_pause_byte);
}

static void eai_delete_unit(int type, int idx)
{
    unitpool_delete_unit(&g_pool, type, idx);
}

static void eai_attack_act(unsigned char *u)
{
    combat_action_attack_common_act(&g_cenv, u);
}

/* ---- misiles (skill.c, M2b unidad 3) ---- */
static short g_missiles[SKILL_MISSILE_SLOTS * SKILL_MISSILE_STRIDE];
static SkillEnv g_skenv;
static void sk_set_status(unsigned char *u, int st)
{
    unit_set_status((UnitStat *)u, st, &g_uhooks, &g_pause_byte);
}
static int sk_normal_hit(unsigned char *att, unsigned char *tgt)
{
    return combat_normal_hit_unit(&g_cenv, att, tgt);
}

/* ---- blade (blade.c, M2b unidad 4) ---- */
static BladeEnv g_blenv;
static int bl_is_boss(void *ud, const unsigned char *u)
{
    (void)ud;
    return combat_is_boss(u);
}
static int bl_enemy_type(void *ud, const unsigned char *u)
{
    (void)ud;
    return unitpool_get_enemy_type((unsigned char *)u);
}
static void bl_set_status(unsigned char *u, int st)
{
    unit_set_status((UnitStat *)u, st, &g_uhooks, &g_pause_byte);
}
static void bl_bwe(void *ud, unsigned char *u, int eff)
{
    (void)ud;
    /* setBaseWeaponEffect @0x57712 (port fuerte en unitstatus.c); el
     * setUnitStatus interno (0x2d) no usa env. */
    unitstatus_set_base_weapon_effect(u, eff, NULL);
}
static void bl_effect(void *ud, unsigned char *attacker,
                      unsigned char *target, int dmg)
{
    (void)ud;
    blade_set_blade_skill_effect(&g_blenv, attacker, target, dmg);
}

/* largo del bloque de ataque del paperdoll de la unidad (estado 2):
 * equivalente de getArrayDataLength sobre la tabla de anims que lee el
 * original en el case 2 de updateEnemyUnitCommon. */
static int eai_attack_anim_len(unsigned char *u)
{
    int id = (int)((u - g_units) / 0x1e0);
    Paperdoll *pd = unit_vis_paperdoll(id);
    if (!pd)
        return 0;
    return paperdoll_block_frames(pd, STATE_ATTACK,
                                  paperdoll_mini_dir(u[0x97]));
}

static void eai_put_event(int p1, int p2, int p3, int p4)
{
    event_put(&g_eenv, p1, p2, p3, p4);
    event_run(&g_eenv);
}

/* MEJORA pedida (desviacion consciente): el original solo soporta 1 seguidor
 * (updateOurUnit @0x6bacc sigue SIEMPRE al lider de la entrada [0]); aqui el
 * seguidor i sigue a g_hero[i-1] para poder llevar una cadena. La mecanica
 * (radio 54px, copia de u[0x83], slide por ejes, rotacion contra pared) es la
 * del original. */
static void follow_leader(Hero *h, int target_idx, const GameMap *m)
{
    (void)m;
    unsigned char *me = g_units + (size_t)h->pool_idx * 0x1e0;
    unsigned char *ld = g_units + (size_t)target_idx * 0x1e0;
    /* updateOurUnit @0x6bacc: el seguidor copia la velocidad del objetivo
     * (u[0x83]; setMyStat da 8 a los heroes, sin fallback inventado) */
    me[0x83] = ld[0x83];
    int dx = (int)*(short *)(ld + 0x92) - (int)*(short *)(me + 0x92);
    int dy = (int)*(short *)(ld + 0x94) - (int)*(short *)(me + 0x94);
    /* closeUnitBetweenP @0x57ae8 con radio^2 = 2916 (54 px = 3 tiles) */
    if (dx * dx + dy * dy <= FOLLOW_RADIUS2) {
        h->state = STATE_IDLE;
        h->wall_dir = -1;
        return;
    }
    h->state = STATE_WALK;
    int dir = get_target_direction1(dx, dy);
    int dist = me[0x83];
    int sx = DIRVEC[dir][0] * dist, sy = DIRVEC[dir][1] * dist;
    if (dir & 1) { sx = sx * 7 / 10; sy = sy * 7 / 10; }
    /* clamp al delta restante (por componente, valor absoluto) */
    if (sx && abs(sx) > abs(dx)) sx = dx;
    if (sy && abs(sy) > abs(dy)) sy = dy;

    int px = *(short *)(me + 0x92), py = *(short *)(me + 0x94);
    int otx = board_cpto(px), oty = board_cpto(py);
    int ntx = board_cpto(px + sx), nty = board_cpto(py + sy);
    if ((ntx == otx && nty == oty) || can_walk_tile(ntx, nty, h->pool_idx)) {
        apply_step(me, h->pool_idx, px, py, sx, sy);
        h->dir = dir;
        h->wall_dir = -1;
        return;
    }
    /* slide por ejes: (0,sy) luego (sx,0) */
    if (sy && ((board_cpto(py + sy) == oty) ||
               can_walk_tile(otx, board_cpto(py + sy), h->pool_idx))) {
        apply_step(me, h->pool_idx, px, py, 0, sy);
        h->dir = dir;
        h->wall_dir = -1;
        return;
    }
    if (sx && ((board_cpto(px + sx) == otx) ||
               can_walk_tile(board_cpto(px + sx), oty, h->pool_idx))) {
        apply_step(me, h->pool_idx, px, py, sx, 0);
        h->dir = dir;
        h->wall_dir = -1;
        return;
    }
    /* bloqueado: rotacion de direccion (getRotateDirection, hasta 8) */
    if (h->wall_dir < 0) {
        h->wall_dir = dir;
        h->wall_sign = 1;
    }
    for (int k = 0; k < 8; k++) {
        h->wall_dir = rotate_dir(h->wall_dir, h->wall_sign);
        int wx = DIRVEC[h->wall_dir][0] * dist, wy = DIRVEC[h->wall_dir][1] * dist;
        if (h->wall_dir & 1) { wx = wx * 7 / 10; wy = wy * 7 / 10; }
        int wtx = board_cpto(px + wx), wty = board_cpto(py + wy);
        if ((wtx == otx && wty == oty) || can_walk_tile(wtx, wty, h->pool_idx)) {
            apply_step(me, h->pool_idx, px, py, wx, wy);
            return;
        }
    }
    h->wall_dir = -1;
}

/* ------------------------------------------------------------------ */
/* objdraw (ids animados capa3 en vivo) + dialog                       */

static int g_obj_ops;

/* Los ids animados capa3 (map_obj_id_animated) NO van precompuestos en el
 * suelo: drawMapObject @0x46094 emite ops GRP por frame (SUBIMGEX de UN
 * frame del atlas) y este rasterizador las aplica sobre el viewport. */
#define OBJ_MAX_OPS 48
static char g_ops[OBJ_MAX_OPS][72];
static int g_opn;

static void op_capture(const char *line)
{
    if (g_opn < OBJ_MAX_OPS)
        snprintf(g_ops[g_opn], sizeof g_ops[0], "%s", line);
    g_opn++;
    g_obj_ops++;
}

static uint8_t *g_objimg[0x91];
static int g_objimg_w[0x91], g_objimg_h[0x91], g_objimg_ok[0x91];

static uint8_t *obj_img_get(int id)
{
    if (id < 0 || id >= 0x91) return NULL;
    if (!g_objimg_ok[id]) {
        char p[256];
        snprintf(p, sizeof p, "%s/objImage/objImage_%d.png", g_assets_root, id);
        g_objimg[id] = image_load_png(p, &g_objimg_w[id], &g_objimg_h[id]);
        g_objimg_ok[id] = 1;
    }
    return g_objimg[id];
}

/* overlays de objdraw (FILE name): res/img/playing y res/img/effects */
static uint8_t *overlay_img_get(const char *name, int *w, int *h)
{
    static uint8_t *im[8];
    static int iw[8], ih[8];
    static char in[8][32];
    static int n;
    for (int i = 0; i < n; i++)
        if (strcmp(in[i], name) == 0) { *w = iw[i]; *h = ih[i]; return im[i]; }
    if (n >= 8) return NULL;
    char p[256];
    if (strncmp(name, "effects_", 8) == 0)
        snprintf(p, sizeof p, "%s/img/effects/%s", g_assets_root, name);
    else
        snprintf(p, sizeof p, "%s/img/playing/%s", g_assets_root, name);
    uint8_t *r = image_load_png(p, &iw[n], &ih[n]);
    if (!r) return NULL;
    snprintf(in[n], sizeof in[0], "%s", name);
    im[n] = r;
    *w = iw[n];
    *h = ih[n];
    return r;
}

#define DIV255(a) ((((a) >> 8) + (a)) >> 8)

static void blit_obj(Canvas *dst, const uint8_t *src, int stride,
                     int sx0, int sy0, int sw, int sh,
                     int x, int y, int amul, int shadow);

/* blit con escala (GRP_SetScale: factor s/10, anclado arriba-izq). */
static void blit_obj_scaled(Canvas *dst, const uint8_t *src, int stride,
                            int sx0, int sy0, int sw, int sh,
                            int x, int y, int amul, int shadow, int scale)
{
    if (scale == 10) {
        blit_obj(dst, src, stride, sx0, sy0, sw, sh, x, y, amul, shadow);
        return;
    }
    int dw = sw * scale / 10, dh = sh * scale / 10;
    if (dw < 1) dw = 1;
    if (dh < 1) dh = 1;
    for (int dy2 = 0; dy2 < dh; dy2++) {
        int ddy = y + dy2;
        if (ddy < 0 || ddy >= dst->h) continue;
        int sy = dy2 * 10 / scale;
        for (int dx2 = 0; dx2 < dw; dx2++) {
            int ddx = x + dx2;
            if (ddx < 0 || ddx >= dst->w) continue;
            int sxx = dx2 * 10 / scale;
            const uint8_t *s = src + ((size_t)(sy0 + sy) * stride + sx0 + sxx) * 4;
            if (s[3] == 0) continue;
            int ea = (s[3] * amul) / 255;
            if (ea <= 0) continue;
            uint8_t *dp = dst->px + ((size_t)ddy * dst->w + ddx) * 4;
            unsigned blend = (unsigned)dp[3] * (255 - ea);
            unsigned outa = (unsigned)ea * 255 + blend;
            unsigned coef1 = (unsigned)ea * 255 * 255 * 128 / outa;
            unsigned coef2 = 255 * 128 - coef1;
            for (int ch = 0; ch < 3; ch++) {
                unsigned t = (shadow ? 0u : (unsigned)s[ch]) * coef1 +
                             (unsigned)dp[ch] * coef2;
                dp[ch] = (uint8_t)(DIV255(t + (0x80 << 7)) >> 7);
            }
            dp[3] = (uint8_t)DIV255(outa + 0x80);
        }
    }
}

/* mezcla "over" con alpha global del motor (GRP_SetAlpha); shadow=1 dibuja
 * la silueta oscura (GL_DrawShadowImage a alpha 0x7d). src es la imagen
 * COMPLETA (ancho de fila `stride`); el sub-rect a blitear es
 * (sx0,sy0)-(sw,sh). */
static void blit_obj(Canvas *dst, const uint8_t *src, int stride,
                     int sx0, int sy0, int sw, int sh,
                     int x, int y, int amul, int shadow)
{
    for (int sy = 0; sy < sh; sy++) {
        int dy = y + sy;
        if (dy < 0 || dy >= dst->h) continue;
        for (int sx = 0; sx < sw; sx++) {
            int dx = x + sx;
            if (dx < 0 || dx >= dst->w) continue;
            const uint8_t *s = src + ((size_t)(sy0 + sy) * stride + sx0 + sx) * 4;
            if (s[3] == 0) continue;
            int ea = (s[3] * amul) / 255;
            if (ea <= 0) continue;
            uint8_t *dp = dst->px + ((size_t)dy * dst->w + dx) * 4;
            unsigned blend = (unsigned)dp[3] * (255 - ea);
            unsigned outa = (unsigned)ea * 255 + blend;
            unsigned coef1 = (unsigned)ea * 255 * 255 * 128 / outa;
            unsigned coef2 = 255 * 128 - coef1;
            for (int ch = 0; ch < 3; ch++) {
                unsigned t = (shadow ? 0u : (unsigned)s[ch]) * coef1 +
                             (unsigned)dp[ch] * coef2;
                dp[ch] = (uint8_t)(DIV255(t + (0x80 << 7)) >> 7);
            }
            dp[3] = (uint8_t)DIV255(outa + 0x80);
        }
    }
}

/* handles CLI 1..7 de objdraw (playing_53.., effects_6) cargados por FILE */
static uint8_t *handle_img[8];
static int handle_w[8], handle_h[8];

static uint8_t *op_img(int v, int *w, int *h)
{
    if (v >= 1 && v <= 7 && handle_img[v - 1]) {
        *w = handle_w[v - 1];
        *h = handle_h[v - 1];
        return handle_img[v - 1];
    }
    if (v < 0 || v >= 0x91) return NULL;
    obj_img_get(v);
    *w = g_objimg_w[v];
    *h = g_objimg_h[v];
    return g_objimg[v];
}

static void rasterize_ops(Canvas *vp)
{
    int alpha = 255;
    int scale = 10;   /* GRP_SetScale: factor (10+s)/10 (convencion /10 del motor) */
    for (int i = 0; i < g_opn; i++) {
        const char *l = g_ops[i];
        int x, y, w, h, img, srcx, srcy, iw = 0, ih = 0;
        char name[32];
        uint8_t *im;
        if (sscanf(l, "ALPHA %d", &x) == 1) { alpha = x; continue; }
        if (sscanf(l, "SCALE %d", &x) == 1) {
            scale = 10 + x;
            if (scale < 1) scale = 1;
            if (scale > 20) scale = 20;
            continue;
        }
        if (sscanf(l, "FILE %31s", name) == 1) {
            int hidx = -1;
            if (!strcmp(name, "playing_53.png")) hidx = 1;
            else if (!strcmp(name, "playing_54.png")) hidx = 2;
            else if (!strcmp(name, "playing_55.png")) hidx = 3;
            else if (!strcmp(name, "playing_56.png")) hidx = 4;
            else if (!strcmp(name, "playing_59.png")) hidx = 5;
            else if (!strcmp(name, "effects_6.png")) hidx = 6;
            else if (!strcmp(name, "playing_52.png")) hidx = 7;
            im = overlay_img_get(name, &w, &h);
            if (hidx > 0 && im) {
                handle_img[hidx - 1] = im;
                handle_w[hidx - 1] = w;
                handle_h[hidx - 1] = h;
            }
            continue;
        }
        if (sscanf(l, "SHADOWIMG %d %d %d %d %d",
                   &x, &y, &w, &h, &img) == 5) {
            im = op_img(img, &iw, &ih);
            if (im) blit_obj(vp, im, iw, 0, 0, iw, ih, x, y, 0x7d, 1);
            continue;
        }
        if (sscanf(l, "SUBIMGEX %d %d %d %d %d %d %d",
                   &x, &y, &w, &h, &img, &srcx, &srcy) == 7 ||
            sscanf(l, "SUBIMG9 %d %d %d %d %d %d %d",
                   &x, &y, &w, &h, &img, &srcx, &srcy) == 7) {
            im = op_img(img, &iw, &ih);
            if (im && srcx >= 0 && srcy >= 0 &&
                srcx + w <= iw && srcy + h <= ih)
                blit_obj_scaled(vp, im, iw, srcx, srcy, w, h, x, y, alpha, 0, scale);
            continue;
        }
        if (sscanf(l, "IMGEX %d %d %d", &img, &x, &y) == 3 ||
            sscanf(l, "IMG %d %d %d", &img, &x, &y) == 3) {
            im = op_img(img, &iw, &ih);
            if (im) blit_obj_scaled(vp, im, iw, 0, 0, iw, ih, x, y, alpha, 0, scale);
            continue;
        }
    }
}

static Dialog *g_dialog;
static int g_dlg_entry;
static int g_dlg_open;
static char g_dlg_wrapped[8][96];
static int g_dlg_lines;
static uint8_t *g_dlg_head;      /* dialogHeadImg (createImage @0x5a0b8) */
static int g_dlg_head_w, g_dlg_head_h;
static int g_dlg_head_idx = -1;
static DialogEnv g_denv;         /* maquina de dialogo (status 2 @0x65cfc) */
static unsigned g_dlg_gen;       /* re-apertura durante el close (encadenado) */
static unsigned g_dlg_close_gen;
/* imagenes de cutscene (loadCutSceneImage @0x570c0): rutas extraidas del
 * ELF (literal pool 0x471a0..0x471d4). modo 0 (op 11 sub 0, 6 imgs):
 * effect_244/278/279/33/208/209; modo 1 (sub 1, 5 imgs):
 * effect_191/290/291/292/294 (res/img/effect/). */
#define CSFX_MAX 6
static uint8_t *g_csfx_img[CSFX_MAX];
static int g_csfx_w[CSFX_MAX], g_csfx_h[CSFX_MAX];
static int g_csfx_n;

/* questState (putQuestReceiveData @0x36462: questState[C] = (s8)F);
 * el port solo trackea las 8 primeras quests de la intro. */
static int8_t g_quest_state[8];
/* productor de guia de quest (drawWarStat @0x5cc16): temporizador del
 * banner de guia (el short de guia del original). */
static int s_guide_tick;
static int g_dlg_img_number;     /* dialogImgNumber (sel de heroe) */

/* Entradas marcador de prueba ('이티' en EUC-KR = C0 CC C6 BC): re-inyectadas
 * byte a byte en SDIADATA para mantener 1:1 con EDIADATA (docs/dialogos.md
 * 9.4: no deben mostrarse jamas). */
static int dlg_entry_is_marker(const DialogEntry *e)
{
    return e->len >= 4 && e->text[0] == 0xc0 && e->text[1] == 0xcc &&
           e->text[2] == 0xc6 && e->text[3] == 0xbc;
}

/* Passthrough UTF-8: los bytes >= 0x80 (lead + continuacion) pasan intactos
 * para que DrawText (fuente latin-1 del default font) renderice acentos.
 * Solo se filtran bytes de control. */
static int filter_utf8(unsigned char c)
{
    if (c >= 0x80) return c;
    if (c >= 32 && c < 127) return c;
    return '?';
}

static void wrap_dialog_text(const unsigned char *text, int len)
{
    g_dlg_lines = 0;
    char flat[512];
    int n = 0;
    for (int k = 0; k < len && n < 500; k++)
        flat[n++] = (char)filter_utf8(text[k]);
    flat[n] = 0;
    int pos = 0;
    while (pos < n && g_dlg_lines < 8) {
        int take = 60;
        if (pos + take >= n) take = n - pos;
        else {
            int cut = pos + take;
            while (cut > pos && flat[cut] != ' ') cut--;
            if (cut > pos) take = cut - pos + 1;
            /* no cortar secuencias multibyte UTF-8: si el primer byte de la
             * linea siguiente es de continuacion (0x80-0xBF), retroceder */
            while (take > 1 && (unsigned char)flat[pos + take] >= 0x80 &&
                   (unsigned char)flat[pos + take] <= 0xBF)
                take--;
        }
        memcpy(g_dlg_wrapped[g_dlg_lines], flat + pos, (size_t)take);
        g_dlg_wrapped[g_dlg_lines][take] = 0;
        g_dlg_lines++;
        pos += take;
    }
}

/* ------------------------------------------------------------------ */
/* eventos: hooks del front-end (EventHooks de event.h)                 */

static int eh_get_global(struct EventEnv *ev, int idx)
{
    (void)ev;
    if (idx < 0 || idx >= 1024) return 0;
    return (int16_t)g_event_globals[idx];
}

static int eh_get_status2(struct EventEnv *ev, int idx) { (void)ev; (void)idx; return 0; }
static int eh_item_count(struct EventEnv *ev, int item) { (void)ev; (void)item; return 0; }
static int eh_get_counter0(struct EventEnv *ev) { (void)ev; return 0; }
static int eh_recipe_all(struct EventEnv *ev) { (void)ev; return 0; }
static int eh_card_all(struct EventEnv *ev) { (void)ev; return 0; }
static int eh_get_playtime(struct EventEnv *ev) { (void)ev; return 0; }
static int eh_get_intvar(struct EventEnv *ev, int idx) { (void)ev; (void)idx; return 0; }
static int eh_get_byte_global(struct EventEnv *ev) { (void)ev; return 0; }

static int eh_get_hero_stat90(struct EventEnv *ev)
{
    (void)ev;
    return *(const short *)(g_units + (size_t)g_hero[0].pool_idx * 0x1e0 + 0x90);
}

static int eh_get_flagbyte(struct EventEnv *ev, int table, int idx)
{
    (void)ev;
    if (table != 0 || idx < 0 || idx >= 1024) return 0;
    return g_flagbytes[idx];
}

static void eh_equip_count(struct EventEnv *ev, int which, int *have, int *used)
{
    (void)ev; (void)which;
    *have = 0; *used = 0;
}

static void eh_log(struct EventEnv *ev, int id, const EventOp *op)
{
    (void)ev;
    snprintf(g_item_msg, sizeof g_item_msg, "EVENT id %d op %d", id, op->op);
}

/* checkDialogHeadAndEmoticon @0x5a100: speaker (short por linea de
 * diaData) -> indice de dialogHead: 0 -> dialogImgNumber (heroe),
 * 0xf->3, 0x11->4, 0x12->5, 0x14->6, 0x15->7, resto 0xff (sin retrato). */
static int dlg_head_of(int speaker)
{
    switch (speaker) {
    case 0:    return g_dlg_img_number;
    case 0xf:  return 3;
    case 0x11: return 4;
    case 0x12: return 5;
    case 0x14: return 6;
    case 0x15: return 7;
    default:   return -1;
    }
}

/* loadDialogHeadImg @0x5a0b8: sprintf "dialogHead/dialogHead_%d.png"
 * + createImage (freeDialogHeadImg antes). */
static void dlg_load_head(int idx)
{
    if (idx == g_dlg_head_idx) return;
    free(g_dlg_head);
    g_dlg_head = NULL;
    g_dlg_head_idx = idx;
    if (idx < 0) return;
    char p[512];
    snprintf(p, sizeof p, "%s/dialogHead/dialogHead_%d.png", g_assets_root, idx);
    g_dlg_head = image_load_png(p, &g_dlg_head_w, &g_dlg_head_h);
}

/* Nombre del hablante: drawDialog @0x5aec2 dibuja nombres[speaker] con
 * stride 0x39 (misma tabla que drawNPCName @0x57eb0); el port la tiene
 * como CHAR_NAME @0x102210 con la clave de strtable en +8. */
static const char *dlg_speaker_name(int speaker)
{
    if (speaker < 0) return NULL;
    size_t off = (size_t)speaker * 0x39 + 8;
    if (off + 1 >= sizeof CHAR_NAME) return NULL;
    const char *key = (const char *)(CHAR_NAME + off);
    if (!key[0]) return NULL;
    return strtable_get_key(key);
}

/* Entrada corriente: texto envuelto + retrato (nextDialogSetting @0x5a6b8
 * llama checkDialogHeadAndEmoticon por linea). */
static void dlg_apply_entry_idx(int idx)
{
    if (!g_dialog || idx < 0 || idx >= g_dialog->count) return;
    const DialogEntry *e = &g_dialog->entries[idx];
    wrap_dialog_text(e->text, e->len);
    dlg_load_head(dlg_head_of(e->speaker));
    /* checkDialogHeadAndEmoticon @0x5a100 fija count/stride/line_idx
     * (0x110868/0x110864/0x11086C). ADAPTACION port: la unidad de pagina
     * es el texto envuelto completo (el render no pagina por ancho
     * todavia), luego stride = count = g_dlg_lines. */
    g_denv.count = g_dlg_lines;
    g_denv.stride = g_dlg_lines;
    g_denv.line_idx = 0;
}

/* checkDialogHeadAndEmoticon @0x5a100 como hook de la maquina: aplica la
 * entry y devuelve 1 si es comando/marcador (se salta), 0 si queda en
 * pantalla. */
static int dhk_check_head(void *ud, int entry)
{
    (void)ud;
    if (!g_dialog || entry < 0 || entry >= g_dialog->count) return 1;
    if (dlg_entry_is_marker(&g_dialog->entries[entry])) return 1;
    dlg_apply_entry_idx(entry);
    g_dlg_entry = entry;
    return 0;
}

/* clearAllDialogEmoticon @0x5a68c (re-trazado u327, 0x4a68c..0x4a6ae):
 * for (i = *currentDialogNum 0x110870; i < (s8)*currentTotalLineNum
 * 0x110868; i++) checkDialogHeadAndEmoticon(i) — 0x110870 es entry_idx
 * y 0x110868 el count del env; re-aplica el check desde la entry actual
 * hasta el count. Los efectos de marcador dentro del check siguen
 * pendientes (u277, c05 §48). */
static void dhk_clear_emo(void *ud)
{
    for (int i = g_denv.entry_idx; i < g_denv.count; i++)
        dhk_check_head(ud, i);
}

/* freeDialogHeadImg @0x5a09c. */
static void dhk_free_head_img(void *ud)
{
    (void)ud;
    free(g_dlg_head);
    g_dlg_head = NULL;
    g_dlg_head_idx = -1;
}

static void dhk_on_close(void *ud, int store)
{
    (void)ud;
    /* dialogKeyPressed @0x5abac: putEvent(board,2,6,9,escena). En
     * cutscene el cierre NO emite el evento (ver comentario del status 6
     * en la rama de cutscene). */
    g_dlg_close_gen = g_dlg_gen;
    if (!g_cs_active) {
        event_put(&g_eenv, 2, 6, 9, store);
        event_run(&g_eenv);
    }
}

/* setGameStatusGamePlaying @0x5a8c4 con el status guardado: cierra el
 * buffer del dialogo. Si el evento del close abrio OTRO dialogo
 * (g_dlg_gen cambio) el close no pisa la nueva escena. */
static void dhk_set_status(void *ud, int st)
{
    (void)ud;
    (void)st;
    if (g_dlg_close_gen == g_dlg_gen)
        g_dlg_open = 0;
}

/* Abre la escena de dialogo F (lang 1 -> SDIADATA); maquinaria comun de
 * eh_on_dialog (handler 7 C==0) y del op 8 de runCutScene (status 2
 * @0x5a8c4). Si la misma escena ya esta abierta no se reabre. */
static void open_dialog_scene(int scene)
{
    if (g_dlg_open && g_dialog_scene == scene)
        return;
    char path[512];
    dialog_scene_path(path, sizeof path, g_assets_root,
                      settings_get()->lang, scene);
    Dialog *d = dialog_load(path);
    if (!d) return;
    if (g_dialog) dialog_free(g_dialog);
    g_dialog = d;
    g_dialog_scene = scene;
    g_dlg_open = 1;
    /* loadDialogBuffer @0x5a77c: clearDialogVariable + clearDialogBuffer +
     * carga de texts/speakers + nextDialogSetting inicial; la maquina de
     * status 2 (@0x65cfc) toma el control de entries/paginacion. */
    g_dlg_gen++;
    dialog_env_init(&g_denv);
    g_denv.dlg = d;
    g_denv.dialog_store = scene;
    g_denv.entries_total = (signed char)d->count;
    g_denv.saved_status = (signed char)(g_cs_active ? 6 : 1);
    g_denv.check_head_emoticon = dhk_check_head;
    g_denv.clear_all_emoticon = dhk_clear_emo;
    g_denv.free_head_img = dhk_free_head_img;
    g_denv.on_close = dhk_on_close;
    g_denv.set_status = dhk_set_status;
    /* loadDialogBuffer @0x5a84c..0x5a86c: speaker de la entry 0
     * 0x6a/0x6b -> flag 0x10EAE4, 0x6e -> flag 0x10EAE8, y close_timer
     * 0x28 (autocierre de la escena; 0x6b no lo fija). Con esos flags
     * dialogKeyPressed @0x5abac solo acepta la tecla 0x23. */
    if (d->count > 0) {
        int spk = d->entries[0].speaker;
        if (spk == 0x6a || spk == 0x6b)
            g_denv.mode3 = 1;
        else if (spk == 0x6e)
            g_denv.mode2 = 1;
        if (spk == 0x6a || spk == 0x6e)
            g_denv.close_timer = 0x28;
    }
    if (dialog_next_setting(&g_denv)) {
        g_dlg_open = 0;
        return;
    }
}

static void eh_on_dialog(struct EventEnv *ev, int scene)
{
    (void)ev;
    open_dialog_scene(scene);
}

/* ------------------------------------------------------------------ */
/* hooks de CutSceneEnv: runCutScene @0x352c8 sobre el mundo real */

static void ensure_leader(void);

static int csh_leader(void *ud)
{
    (void)ud;
    ensure_leader();
    return g_hero[0].pool_idx;      /* lider [0x89318] */
}

/* isHeroUnit @0x68d48: sel 0 = heroe; sel > 0 = unit.id@2 == sel
 * (fallback lider 0x35376 lo resuelve cutscene_run). */
static int csh_unit_find(void *ud, int sel)
{
    (void)ud;
    if (sel == 0) {
        ensure_leader();
        return g_hero[0].pool_idx;
    }
    for (int i = 0; i < MAX_UNITS; i++) {
        const unsigned char *u = g_units + (size_t)i * 0x1e0;
        if (u[0xd8] && *(const short *)(u + 2) == sel)
            return i;
    }
    return -1;
}

static void csh_unit_status(void *ud, int unit, int st)
{
    (void)ud;
    unit_set_status((UnitStat *)(g_units + (size_t)unit * 0x1e0), st,
                    &g_uhooks, &g_pause_byte);   /* setUnitStatus @0x68df0 */
}

static void csh_unit_dir(void *ud, int unit, int dir)
{
    (void)ud;
    combat_set_unit_direction(g_units + (size_t)unit * 0x1e0,
                              dir);   /* setUnitDirection @0x68de8 */
    if (unit == g_hero[0].pool_idx)
        g_hero[0].dir = dir;   /* el draw del heroe usa Hero.dir */
}

/* cPtO de +0x92/+0x94 @0x70d10; ademas recuerda el objetivo (s4,s5) del
 * step de walk en curso para csh_unit_walk (0x35a2c). */
static void csh_unit_tile(void *ud, int unit, int *tx, int *ty)
{
    (void)ud;
    g_cs_walk_tx = *tx;
    g_cs_walk_ty = *ty;
    const unsigned char *u = g_units + (size_t)unit * 0x1e0;
    *tx = board_cpto(*(const short *)(u + 0x92));
    *ty = board_cpto(*(const short *)(u + 0x94));
}

static void csh_unit_walk(void *ud, int unit)
{
    (void)ud;
    unsigned char *u = g_units + (size_t)unit * 0x1e0;
    unit_set_status((UnitStat *)u, 1, &g_uhooks, &g_pause_byte);
    int px = *(const short *)(u + 0x92), py = *(const short *)(u + 0x94);
    int tx = unitpool_c_otp(g_cs_walk_tx), ty = unitpool_c_otp(g_cs_walk_ty);
    if (px == tx && py == ty)
        return;
    /* moveMapP @0x6a12c: 3 px por frame (eje dominante primero) hasta el
     * tile objetivo; la llegada la detecta cutscene_run con unit_tile. */
    int sx = (tx > px) ? 3 : -3, sy = (ty > py) ? 3 : -3;
    if (tx != px && (ty == py || abs(tx - px) >= abs(ty - py)))
        *(short *)(u + 0x92) = (short)(px + ((abs(tx - px) < 3) ? tx - px : sx));
    else if (ty != py)
        *(short *)(u + 0x94) = (short)(py + ((abs(ty - py) < 3) ? ty - py : sy));
    u[0x97] = (unsigned char)((*(const short *)(u + 0x92) != px) ?
                              ((tx > px) ? 6 : 2) : ((ty > py) ? 0 : 4));
    if (unit == g_hero[0].pool_idx)
        g_hero[0].dir = u[0x97];   /* el draw del heroe usa Hero.dir */
}

/* sub4 @0x35476: addNewUnit(s3,2) @0x56df8 + dropUnit(map,s4,s5,ret,1) @0x338cc. */
static void csh_unit_drop(void *ud, int id, int tx, int ty)
{
    (void)ud;
    unsigned char *u = unitpool_add_new_unit(&g_pool, id, 2);
    if (!u)
        return;
    u[0] = (unsigned char)((u - g_units) / 0x1e0);
    unitpool_drop_unit(&g_pool, (unsigned)tx, (unsigned)ty, u[0], 1);
}

static void csh_unit_delete(void *ud, int idx)
{
    (void)ud;
    snprintf(g_item_msg, sizeof g_item_msg, "CS delete %d", idx);
}

static Camera g_cam;   /* setCamera @0x33fe4; la usan csh_camera_* y el bucle */

static void csh_camera_tile(void *ud, int tx, int ty, int mode)
{
    (void)ud;
    camera_set(&g_cam, mode, tx, ty, g_upx, g_upy, MAX_UNITS);
}

static void csh_camera_unit(void *ud, int unit)
{
    (void)ud;
    camera_set(&g_cam, 2, -1, unit, g_upx, g_upy, MAX_UNITS);
}

/* updateCamera @0x34098 != 0; en el port la camara avanza por el
 * camera_update por frame del status 6, no en el hook (adaptacion
 * documentada: llegada inmediata, como el CLI). */
static int csh_camera_moved(void *ud)
{
    (void)ud;
    return 1;
}

/* Drop perezoso del lider reservado: primer consumo de sel 0 en cutscene
 * (cs4 S4, camera_unit). Spawn en (16,23): 3 tiles debajo del objetivo del
 * walk op0 sub2 (16,20) = 54 px, ~los 59 px de marcha medidos en el video
 * (refs); dir 4 (arriba) consistente con setUnitDirection(leader,4)
 * @0x52670. Aproximacion F2 documentada en docs/FALLOS.md: el estado
 * exacto del lider entre la seleccion y cs4 no esta en .text. Idempotente:
 * el slot 0 ya existe desde world_setup (spawn_hero_nodrop). */
static int g_leader_dropped;
static void ensure_leader(void)
{
    if (g_leader_dropped || g_hero[0].pool_idx < 0)
        return;
    g_leader_dropped = 1;
    unitpool_drop_unit(&g_pool, 16, 23, g_hero[0].pool_idx, 1);
    combat_set_unit_direction(g_units + (size_t)g_hero[0].pool_idx * 0x1e0, 4);
    g_hero[0].dir = 4;
    refresh_unit_arrays();
    g_cenv.leader_idx = (unsigned char)g_hero[0].pool_idx;
    g_eaienv.leader_idx = (unsigned char)g_hero[0].pool_idx;
    camera_set(&g_cam, 2, g_upx[g_hero[0].pool_idx], g_hero[0].pool_idx,
               g_upx, g_upy, MAX_UNITS);
}

/* op 6 @0x356cc: el overlay lo pinta el JNI @0x33dd6 (setColor latch
 * @0x89484 = 0 negro via 0x7ce00, setAlpha nivel/255 via 0x7cda0, rect
 * 0x79370): alfa = nivel @0x89488 (0=visible, 0xff=negro). sub0 (dir 0)
 * = revelar: nivel -= 15 hasta <=15 -> nivel=0 y flag=0 @0x3570c-0x35734.
 * sub1 (dir 1) = a negro: 1a ejecucion con req @0x894D8 != 0 (setCutScene
 * @0x35210) -> req=0, flag=1 @0x3574a, latch=0 @0x35750; luego nivel += 15
 * hasta 0xff y completa con el flag en 1 (@0x35752-0x35784). */
static int csh_fade(void *ud, int dir, int gate)
{
    (void)ud;
    if (gate != 0) {
        if (dir == 0) { g_fade_level = 0; g_fade_flag = 0; }
        else          { g_fade_level = 0xff; }
        return 1;
    }
    if (dir == 0) {
        if (g_fade_level > 15) { g_fade_level -= 15; return 0; }
        g_fade_level = 0;
        g_fade_flag = 0;   /* sub0 completa: quita el overlay @0x359f6 */
        return 1;
    }
    g_fade_flag = 1;   /* 1a ejecucion del sub1: req de setCutScene @0x35210 */
    if (g_fade_level < 0xf0) { g_fade_level += 15; return 0; }
    g_fade_level = 0xff;
    return 1;
}

static void csh_dialog(void *ud, int scene)
{
    (void)ud;
    open_dialog_scene(scene);   /* dialogStore @0x893A4 + status 2 @0x5a8c4 */
}

/* loadCutSceneImage @0x570c0 (port): carga las imagenes del efecto segun
 * el modo (sub del op 11). */
static const int CSFX_MODE0[] = { 244, 278, 279, 33, 208, 209 };
static const int CSFX_MODE1[] = { 191, 290, 291, 292, 294 };
static void csh_image_free(void *ud);
static void csh_image_load(void *ud, int mode)
{
    (void)ud;
    csh_image_free(NULL);
    const int *ids = (mode == 0) ? CSFX_MODE0 : CSFX_MODE1;
    g_csfx_n = (mode == 0) ? (int)(sizeof CSFX_MODE0 / sizeof CSFX_MODE0[0])
                           : (int)(sizeof CSFX_MODE1 / sizeof CSFX_MODE1[0]);
    for (int i = 0; i < g_csfx_n; i++) {
        char p[256];
        snprintf(p, sizeof p, "%s/img/effect/effect_%d.png", g_assets_root, ids[i]);
        g_csfx_img[i] = image_load_png(p, &g_csfx_w[i], &g_csfx_h[i]);
        if (!g_csfx_img[i])
            fprintf(stderr, "cutscene image %d: no se pudo cargar %s\n", mode, p);
    }
}

static void csh_image_free(void *ud)
{
    (void)ud;
    for (int i = 0; i < CSFX_MAX; i++) {
        free(g_csfx_img[i]);
        g_csfx_img[i] = NULL;
    }
    g_csfx_n = 0;
}

/* checkRunCutScene @0x35274: setGameStatusGamePlaying(1) +
 * putEvent(2,7,0x13,id); los records de trigger [2,7,0,19,id] del mapa
 * toman el relevo (cadena 3->4->5). El BGM (play2 @0x68b64) se rearma
 * con el contador a 1 (setGameStatusGamePlaying caso 1). */
static void csh_on_end(void *ud, int id)
{
    (void)ud;
    fprintf(stderr, "cutscene %d END (putEvent(2,7,0x13,%d))\n", id, id);
    g_cs_active = 0;   /* un encadenado (rec -> C==11) lo reactiva */
    event_put(&g_eenv, 2, 7, 0x13, id);
    event_run(&g_eenv);
    s_bgm_tick = 1;
}

static void csh_log(void *ud, int idx, const short *st)
{
    (void)ud;
    fprintf(stderr, "cutscene step %d: %d %d %d %d %d %d\n",
            idx, st[0], st[1], st[2], st[3], st[4], st[5]);
}

/* handler 7 C==11 @0x36a80: setUnitStatus(leader,0) @0x36a88 +
 * setCutScene(F&0xff) @0x36a92 (0x3516c NO re-memset: pass heredado). */
static void eh_on_cutscene(struct EventEnv *ev, int scene)
{
    (void)ev;
    unsigned char *u = g_units + (size_t)g_hero[0].pool_idx * 0x1e0;
    unit_set_status((UnitStat *)u, 0, &g_uhooks, &g_pause_byte);
    if (cutscene_set(&g_cs, g_assets_root, scene) != 0) {
        fprintf(stderr, "cutscene %d: sin fichero\n", scene);
        return;
    }
    g_cs_active = 1;
    fprintf(stderr, "cutscene %d START (setCutScene @0x3516c)\n", scene);
}

static void eh_on_ui(struct EventEnv *ev, int c, int f)
{
    (void)ev;
    snprintf(g_item_msg, sizeof g_item_msg, "UI %d %d", c, f);
}

static void eh_on_group(struct EventEnv *ev, int add, int c, int pos_idx)
{
    (void)ev;
    /* handler 8 @0x3714a: la tabla de grupos es la de triples de spawn
     * (0x101 records @ELF 0xc2f5c via slot GOT 0x7951c; C indexa directo
     * con validacion < 0x101, el fallback del original es no-op).
     * add: addNewUnit(entry[2], entry[4]) + dropUnit(spawnX[F], spawnY[F])
     * + createParticleObject; delete: deleteGroupUnit(entry[4], entry[2]).
     * spawnX/spawnY = los puntos 0xb7 de capa3 (cap 20, loadMap @0x35b6c). */
    if (c < 0 || c >= NPC_SPAWN_TABLE_COUNT)
        return;
    const NpcSpawnRec *r = &npc_spawn_table()[c];
    if (!add) {
        unitpool_delete_group_unit(&g_pool, r->type, r->char_idx);
        snprintf(g_item_msg, sizeof g_item_msg, "GROUP delete %d", c);
        return;
    }
    if (r->char_idx < 0)
        return;
    unsigned char *u = unitpool_add_new_unit(&g_pool, r->char_idx, r->type);
    if (!u)
        return;
    if (r->type == 1)
        u[0xd9] = 1;
    int px = 0, py = 0;
    if (pos_idx >= 0 && pos_idx < g_npc_layer3.n_spawnpoint) {
        px = g_npc_layer3.spawnpoint_x[pos_idx];
        py = g_npc_layer3.spawnpoint_y[pos_idx];
    }
    unitpool_drop_unit(&g_pool, (unsigned)px, (unsigned)py, u[0], 1);
    /* createParticleObject(cOtP(x), cOtP(y) - 0xa, 1, 5, 2) @0x372a8:
     * el id de particula iria a u[0x1dc]; el pool de particulas es deuda
     * del render (objdraw). */
    snprintf(g_item_msg, sizeof g_item_msg, "GROUP spawn %d (char %d)",
             c, r->char_idx);
}

/* handler 11: teleport @0x2639a..0x26462 (1:1 en zone.c, zone_teleport):
 * nextFieldMap = op; removeUnitPosition(board, cPtO(px), cPtO(py), lider);
 * lider.px/py = cOtP(D)/cOtP(A); mismo mapa -> dropUnit + status(1),
 * otro -> status(0) = maquina de recarga. */
static void eh_on_teleport(struct EventEnv *ev, int map_id, int tx, int ty)
{
    (void)ev;
    zone_teleport(&g_zenv, map_id, tx, ty);
    snprintf(g_item_msg, sizeof g_item_msg, "TELEPORT map=%d (%d,%d)",
             map_id, tx, ty);
}

static void eh_on_quest(struct EventEnv *ev, int c, int state)
{
    (void)ev;
    if (c >= 0 && c < (int)(sizeof g_quest_state / sizeof g_quest_state[0]))
        g_quest_state[c] = (int8_t)state;
    snprintf(g_item_msg, sizeof g_item_msg, "QUEST %d estado %d", c, state);
}

/* handler 1 (op 0/1/2 sobre globals s16) y handlers 19/22 (op 3: flag byte). */
static void eh_on_flag(struct EventEnv *ev, int idx, int op, int val)
{
    (void)ev;
    if (idx < 0 || idx >= 1024) return;
    if (op == 3) {
        g_flagbytes[idx] = 1;
        return;
    }
    int cur = (int16_t)g_event_globals[idx];
    int nv = (op == 0) ? val : (op == 1) ? cur + val : cur - val;
    g_event_globals[idx] = (unsigned short)nv;
}

static void eh_on_item(struct EventEnv *ev, int d, int item, int amount)
{
    (void)ev;
    snprintf(g_item_msg, sizeof g_item_msg, "ITEM %s %d x%d",
             d == 1 ? "dar" : d == 2 ? "quitar" : "tirar", item, amount);
}

static void eh_on_reward(struct EventEnv *ev, int d, int c, int amount)
{
    (void)ev;
    snprintf(g_item_msg, sizeof g_item_msg, "REWARD %s %d x%d",
             d == 1 ? "dar" : d == 2 ? "quitar" : "tirar", c, amount);
}

static void eh_on_alert(struct EventEnv *ev, int a, int b)
{
    (void)ev;
    snprintf(g_item_msg, sizeof g_item_msg, "ALERT %d %d", a, b);
}

static void eh_on_var_set(struct EventEnv *ev, int idx, int value)
{
    (void)ev;
    snprintf(g_item_msg, sizeof g_item_msg, "VAR %d = %d", idx, value);
}

/* ------------------------------------------------------------------ */

static const char *g_assets_root;

/* Estados de la app (gameStatus del motor): boot -> titulo -> seleccion ->
 * juego. APP_BOOT reproduce el arranque original 1:1 (boot.c: logos +
 * carga + titulo) y hace handover a APP_TITLE en setGameStatusGameMenu(7). */
#define APP_TITLE 0
#define APP_SELECT_HERO 1
#define APP_PLAYING 2
#define APP_BOOT 3
#define APP_OPTIONS 4    /* estado 10 del motor: drawMainMenuOption @0x3d8bc */
static int g_app_state = APP_BOOT;
static Boot *g_boot;
static MainMenu *g_menu;
static OptionsMenu *g_options;
static SelectHero *g_select;

/* Mundo (instalado por world_setup una sola vez, tras la seleccion). */
static GameMap *g_m;
static Canvas *g_floor;
static ScreenSize g_ss;
static CameraEnv g_camenv;
static BossUnit g_boss;
static BossHooks g_bhooks;
static int g_demo_idx;
static const int g_demo_items[] = {0, 10, 50, 120, 300, 500};

/* Modulos B2 BRAVO cableados ([B01]): call sites vivos hoy.
 * screenfx: updateScreenEffect @0x67930 (updateGame2), drawBack @0x679ac
 * (drawBackAllEffect), drawFront @0x67a04 (paintGame2), updateShake
 * @0x48fa8 (updateDrawWar/runCutScene). effectstate: resetCutSceneAlpha
 * @0x466a4 (updateGamePlaying). touchevent: initTouchEvent @0x22e50 y
 * press/release/dragGameTouchEvent (callbacks de touch del original).
 * uibox/questionpopup/questbookui/purchase quedan en ambos binarios: sus
 * call sites viven en subsistemas aun no integrados en rayapp. */
static ScreenFx g_sfx;
static EffectState g_estate;
static TouchEvent *g_tev;
static Canvas *g_frame_vp;
static unsigned short g_grp_c16;    /* GRP 16bit color @*(0x79de6) */
static int g_scrw = VIEW_W;         /* SCRWIDTH  @0x1ec190 */
static int g_scrh = VIEW_H;         /* SCRHEIGHT @0x1ec18c */
static uint8_t g_touch_buf[0x20];   /* struct touch @0x1066d0 */
static int g_tev_last_x = -1, g_tev_last_y = -1;

static int sfx_get16(void) { return g_grp_c16; }
static void sfx_set16(int c) { g_grp_c16 = (unsigned short)c; }
static void sfx_set_alpha(int a) { grp_set_alpha(a); }
static void sfx_fill_box(int x, int y, int w, int h, int align, int mode)
{
    grp_fill_box(g_frame_vp, x, y, w, h, align, mode);
}

static void bravo_modules_init(void)
{
    memset(&g_sfx, 0, sizeof g_sfx);
    g_sfx.g_screen_w = &g_scrw;
    g_sfx.g_screen_h = &g_scrh;
    g_sfx.grp_get16bitcolor = sfx_get16;
    g_sfx.grp_set16bitcolor = sfx_set16;
    g_sfx.grp_set_color = grp_set_color;
    g_sfx.grp_set_alpha = sfx_set_alpha;
    g_sfx.grp_fill_box = sfx_fill_box;
    if (!g_tev) {
        g_tev = touchevent_init();
        g_tev->touch = g_touch_buf;
        g_tev->screen_w_mirror = &g_scrh;
    }
}

/* UI nueva (a48d2593): strtable + placas NPC + minimapa + audio + texto. */
static UiTextList g_text;
static MiniMapTex g_mm;
static int g_mm_ready;
static int g_mm_hud_on = 1;
static int g_mm_overlay_on;   /* RAYAPP_MM_OVERLAY=1: hook de verificacion
                               * (equivalente a pulsar M; solo pruebas) */
static Audio *g_audio;

static void cenv_play_sound(void *ud, int id)
{
    (void)ud;
    audio_play_sfx(g_audio, id);
}

static int g_world_ready;

/* ---- Zonas (zone.h): hooks del demo + cargador de mundo ----
 * El motor original resuelve estos bl con funciones propias del runtime;
 * aqui cada hook delega en el subsistema port correspondiente. Un hook
 * NULL = el camino del binario con el motor a cero (no-op). */

/* adapters para el env de eventtime (startEventPlayTime @0x261a8). */
static void zt_put_event_fwd(int p1, int p2, int p3, int p4)
{
    event_put(&g_eenv, p1, p2, p3, p4);
}

static unsigned char *zt_get_cash(void)
{
    return &g_z_cash_byte;   /* getCashDungeonPlayStruct @0x50d90 */
}

static const EventTimeEnv g_ztenv = {
    g_z_timest, eventtime_current_ms, zt_put_event_fwd, zt_get_cash,
    &g_z_110a16,
};

/* Asignacion de los ~24 hooks del interprete de eventos (extraida de
 * world_setup: event_env_init limpia el env, asi que la recarga de mapa
 * debe re-asignarlos antes de re-parsear). */
static void event_env_wire(void)
{
    event_env_init(&g_eenv);
    g_eenv.hooks.get_global = eh_get_global;
    g_eenv.hooks.get_status2 = eh_get_status2;
    g_eenv.hooks.item_count = eh_item_count;
    g_eenv.hooks.get_counter0 = eh_get_counter0;
    g_eenv.hooks.get_hero_stat90 = eh_get_hero_stat90;
    g_eenv.hooks.recipe_all = eh_recipe_all;
    g_eenv.hooks.card_all = eh_card_all;
    g_eenv.hooks.get_playtime = eh_get_playtime;
    g_eenv.hooks.get_intvar = eh_get_intvar;
    g_eenv.hooks.get_flagbyte = eh_get_flagbyte;
    g_eenv.hooks.get_byte_global = eh_get_byte_global;
    g_eenv.hooks.equip_count = eh_equip_count;
    g_eenv.hooks.on_dialog = eh_on_dialog;
    g_eenv.hooks.on_cutscene = eh_on_cutscene;
    g_eenv.hooks.on_ui = eh_on_ui;
    g_eenv.hooks.on_group = eh_on_group;
    g_eenv.hooks.on_teleport = eh_on_teleport;
    g_eenv.hooks.on_quest = eh_on_quest;
    g_eenv.hooks.on_flag = eh_on_flag;
    g_eenv.hooks.on_item = eh_on_item;
    g_eenv.hooks.on_reward = eh_on_reward;
    g_eenv.hooks.on_alert = eh_on_alert;
    g_eenv.hooks.on_var_set = eh_on_var_set;
    g_eenv.hooks.log = eh_log;
    g_eenv.hooks.ud = NULL;
}

/* loadMap @0x35b6c, factorizado de world_setup: carga el mapData_N,
 * reconstruye el board in situ (el calloc es unico: los envs guardan el
 * puntero), limpia las unidades de campo, respawnea la capa3, re-parsea
 * los eventos y re-ata camara + minimapa. Lo invoca world_setup (mapa 1)
 * y el hook load_map de la maquina de recarga (paso 2, bl 0x25b6c
 * @0x557c2 con nextFieldMap). */
static int load_map_world(int map_id)
{
    char path[512];

    snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", g_assets_root,
             map_id);
    if (g_m)
        map_free(g_m);
    if (g_floor)
        canvas_free(g_floor);
    g_m = map_load_file(path, g_assets_root);
    if (!g_m) { fprintf(stderr, "no se pudo cargar %s\n", path); return -1; }
    g_floor = map_compose_floor(g_m, g_assets_root);
    if (!g_floor) { fprintf(stderr, "faltan atlas resultimage_%d/%d\n", g_m->vv, g_m->id2); return -1; }
    map_compose_objects(g_floor, g_m, g_assets_root);

    /* --- board (struct de mapa del motor), reconstruido sobre el mismo
     * bloque (los envs del pool/movimiento guardan el puntero) --- */
    if (!g_board)
        g_board = calloc(0x5200, 1);
    g_board[0x5155] = (unsigned char)g_m->w;
    g_board[0x5156] = (unsigned char)g_m->h;
    /* resetMapBoard @0x2366c: pixelW/pixelH = w*0x12 / h*0x12 (los usa
     * unitWarMove en la cota de la rama bloqueada). */
    *(unsigned short *)(g_board + 0x5158) = (unsigned short)(g_m->w * 0x12);
    *(unsigned short *)(g_board + 0x515a) = (unsigned short)(g_m->h * 0x12);
    for (int x = 0; x < g_m->w; x++)
        for (int y = 0; y < g_m->h; y++) {
            g_board[x * 0x33 + y + 0xd] = (g_m->flags[x * g_m->h + y] != 0);
            g_board[x * 0x33 + y + 0x472c] = 0xff;
            /* capa3 en el struct del motor: u16 en +0x32DA + x*0x66 + y*2
             * (contract_map.md §3); eventGateCheck escribe 200 en las
             * celdas warp y checkAndDo compara != 0xFFFF. */
            *(unsigned short *)(g_board + 0x32da + x * 0x66 + y * 2) =
                g_m->capa3[x * g_m->h + y];
        }
    /* grid ALTERNATIVO 0x472b (sub 2 de questEmoticonCheck): mismo
     * vaciado 0xff que el grid 0x472c (aproximacion del reinicio de
     * grids del loader; clearMapTile @0x23300 sin decodificar completo). */
    memset(g_board + 0x472b, 0xff, (size_t)g_m->w * g_m->h);

    /* clearFieldAllUnit @0x47a54 (paso 1 de la maquina): en el port solo
     * hay que desactivar las unidades de campo (no-heroes); el lider
     * (pool idx 0) sobrevive a la recarga. */
    for (int i = 1; i < MAX_UNITS; i++)
        g_units[(size_t)i * 0x1e0 + 0xd8] = 0;

    /* --- NPCs/enemigos de capa3 (loop de loadMap @0x35b6c sobre la copia
     * del board, stride 0x33 columnas; ANTES de eventGateCheck, que escribe
     * 200 en celdas de trigger que la tabla podria consumir) --- */
    g_npc_layer3.n_spawnpoint = 0;
    int n_npc = npc_load_layer3((unsigned short *)(g_board + 0x32da), g_m->w,
                                g_m->h, 0x33, &g_pool, 1, &g_npc_layer3);
    npc_register_occ(&g_pool);
    fprintf(stderr, "capa3: %d unidades spawneadas, %d spawn points\n",
            n_npc, g_npc_layer3.n_spawnpoint);

    /* --- eventos (eventGateCheck @0x34658 al cargar el mapa) --- */
    event_env_wire();
    if (event_set_parse(&g_eenv.set, g_m->events, g_m->events_len) < 0)
        fprintf(stderr, "loadEvent: eventos del mapa %d no parseables\n", g_m->id);
    else
        event_gate_check(&g_eenv, g_board, g_m->w * 0x33);

    /* --- camara (setCamera @0x33fe4 modo 2: seguir unidad 0) --- */
    refresh_unit_arrays();
    camera_init(&g_cam, g_floor->w, g_floor->h, g_floor->w / 18, g_floor->h / 18);
    /* setCamera @0x33fe4 modo 2: target_y = INDICE de unidad seguida;
     * runCutScene case 1 (entrada de mapa) usa el idx del LIDER. Los NPCs
     * de capa3 spawnean antes que los heroes: el idx 0 del pool NO es el
     * lider (la demo seguia a un NPC y la camara quedaba clavada). */
    camera_set(&g_cam, 2, g_upx[g_hero[0].pool_idx], g_hero[0].pool_idx,
               g_upx, g_upy, MAX_UNITS);
    g_camenv = (CameraEnv){ g_ss.off_x, g_ss.off_y, g_ss.render_w, g_ss.render_h,
                            0, 1, &g_shake_byte };

    /* --- minimapa: createDetailMiniMap(0) @0x494e0 sobre el board ya
     * spawneado (flags + ocupantes + capa3 de warps). --- */
    g_mm_ready = minimap_build(&g_mm, g_board, 0x33, g_m->w, g_m->h,
                               g_units, MAX_UNITS);
    if (!g_mm_ready)
        fprintf(stderr, "minimap_build fallo (sin minimapa)\n");

    /* entrada al mapa: overlay en negro (flag=1, nivel=0xff @0x5d948;
     * el paso 7 de la maquina dispara el putEvent(2,4,0,0) de entrada
     * @0x55886, asi que el latch del port se consume aqui). */
    g_fade_level = 0xff;
    g_fade_flag = 1;
    g_map_entry_pending = 0;
    return 0;
}

/* --- hooks de ZoneEnv para el demo --- */

static void zh_load_map(ZoneEnv *z, void *board, int map_id, int flag)
{
    (void)z; (void)board; (void)flag;
    load_map_world(map_id);          /* bl 0x25b6c(board, next, 1) @0x557c2 */
}

static void zh_set_camera(ZoneEnv *z, void *board, int a, int b, int c, int side)
{
    (void)z; (void)board; (void)a; (void)b; (void)c; (void)side;
    /* setCamera @0x33fe4 (2, -1, 3, (s8)*lider): re-ata la camara a las
     * dims del mapa nuevo; el port usa el modo 2 con el idx del lider. */
    refresh_unit_arrays();
    camera_init(&g_cam, g_floor->w, g_floor->h, g_floor->w / 18, g_floor->h / 18);
    camera_set(&g_cam, 2, g_upx[g_hero[0].pool_idx], g_hero[0].pool_idx,
               g_upx, g_upy, MAX_UNITS);
}

static void zh_update_camera(ZoneEnv *z, void *board)
{
    (void)z; (void)board;
    refresh_unit_arrays();
    camera_update(&g_cam, &g_camenv, g_upx, g_upy, MAX_UNITS); /* bl 0x24098 */
}

/* checkGatePos @0x47364 (contract_map §7.8, caller único setAllUnitPosition
 * @0x4754e): si el héroe está sobre un tile de portal (capa3 == 0xC8) o en
 * celda no transitable, lo empuja a la celda adyacente libre no-portal
 * según los gate-ids {2,3,1} @0x7785c → pares (s8 dx,dy) @0x7d8d2:
 * (0,-1)/(1,0)/(-1,0) en ese orden; unit[+0x92/94] = cOtP(nx/ny) +
 * setUnitDirection(unit, getMiniDirectionOld(gateId)) ((s8)((id<<25)>>25),
 * u197 = identidad para 1..3). */
static void zh_check_gate_pos(unsigned char *u)
{
    static const unsigned char k_gate_ids[3] = { 2, 3, 1 };
    static const signed char k_gate_dir[3][2] = {
        { 0, -1 }, { 1, 0 }, { -1, 0 }
    };
    int tx = board_cpto(*(const short *)(u + 0x92));
    int ty = board_cpto(*(const short *)(u + 0x94));
    int type = (signed char)u[0];
    int i;

    if (unitpool_check_position_move_o(&g_pool, tx, ty, type, 1)) {
        unsigned short c3 = *(const unsigned short *)(g_board + 0x32da +
                                                      tx * 0x66 + ty * 2);
        if (c3 != 0xc8)
            return;
    }
    for (i = 0; i < 3; i++) {
        int nx = tx + k_gate_dir[i][0];
        int ny = ty + k_gate_dir[i][1];
        unsigned short c3;

        if (ny < 0 || nx < 0 || nx >= (signed char)g_board[0x5155] ||
            ny >= (signed char)g_board[0x5156])
            continue;
        if (!unitpool_check_position_move_o(&g_pool, nx, ny, type, 1))
            continue;
        c3 = *(const unsigned short *)(g_board + 0x32da + nx * 0x66 + ny * 2);
        if (c3 == 0xc8)
            continue;
        *(short *)(u + 0x92) = unitpool_c_otp(nx);
        *(short *)(u + 0x94) = unitpool_c_otp(ny);
        combat_set_unit_direction(u, (signed char)((k_gate_ids[i] << 25) >> 25));
        return;
    }
}

static void zh_set_all_unit_position(ZoneEnv *z, void *board)
{
    /* setAllUnitPosition @0x474a0 (re-trazado insn-a-insn u275, docs/
     * c05_fase2_retrazado.md §2): (1) bucles de grupos 2 (@unitIndex+0x140,
     * count[2]) y 1 (@+0xa0, count[1]) con setUnitMapObjPosition(...,1) —
     * el port los ejecuta al cargar el board en load_map_world
     * (npc_register_occ), sobre el MISMO grid de ocupantes que ningún paso
     * intermedio toca: estado final idéntico (u275, desviación justificada);
     * (2) checkGatePos(unitIndex[0]); (3) héroe: si (s16)[+0x92] >= 0 →
     * x/y = cPtO(+0x92/94), si no → (s8)board[0x5155]>>1 / [0x5156]>>1;
     * dropUnit(board,x,y,(s8)hero[0],1); (4) putEvent(2,0,x,y) con la
     * posición RE-leída tras el drop (0x475a2..0x475c6). */
    unsigned char *hero = g_units + (size_t)g_hero[0].pool_idx * 0x1e0;
    int x, y;

    (void)z; (void)board;
    zh_check_gate_pos(hero);
    if (*(const short *)(hero + 0x92) >= 0) {
        x = board_cpto(*(const short *)(hero + 0x92));
        y = board_cpto(*(const short *)(hero + 0x94));
    } else {
        x = (signed char)g_board[0x5155] >> 1;
        y = (signed char)g_board[0x5156] >> 1;
    }
    unitpool_drop_unit(&g_pool, (unsigned)x, (unsigned)y,
                       (signed char)hero[0], 1);       /* dropUnit @0x238cc */
    x = board_cpto(*(const short *)(hero + 0x92));
    y = board_cpto(*(const short *)(hero + 0x94));
    event_put(&g_eenv, 2, 0, x, y);                    /* putEvent @0x245dc */
}

static int zh_get_random(ZoneEnv *z, int n)
{
    (void)z;
    return rng_get(n);               /* getRandom @0x7baf4 */
}

static void zh_put_event(ZoneEnv *z, int p1, int p2, int p3, int p4)
{
    (void)z;
    event_put(&g_eenv, p1, p2, p3, p4);   /* putEvent @0x245dc */
}

static int zh_check_have_event(ZoneEnv *z)
{
    (void)z;
    return event_have(&g_eenv);           /* checkHaveEvent @0x24640 */
}

static void zh_run_event(ZoneEnv *z)
{
    (void)z;
    event_run(&g_eenv);                   /* runEvent @0x276e0 */
}

static void zh_quest_emoticon(ZoneEnv *z, void *ctx)
{
    QuestEmoticonEnv qe;
    (void)z; (void)ctx;
    /* questEmoticonCheck @0x24e74: pool @0x111818 con (s8)[2] = count de
     * unit*; en el port la party es solo el lider (companeros sin portear). */
    g_z_unit_ptrs[0] = g_units + (size_t)g_hero[0].pool_idx * 0x1e0;
    g_z_poolmgr[2] = 1;
    qe.poolmgr = g_z_poolmgr;
    qe.unit_ptrs = (unsigned char *const *)g_z_unit_ptrs;
    qe.board = g_board;
    qe.units = g_units;
    qe.quest_type = (const unsigned char *)g_quest_type_table;
    event_quest_emoticon(&g_eenv, &qe);
}

static void zh_minimap(ZoneEnv *z, int flag)
{
    (void)z; (void)flag;
    /* createDetailMiniMap @0x394e0 (1 y 0): el port construye un unico
     * nivel de detalle. */
    g_mm_ready = minimap_build(&g_mm, g_board, 0x33, g_m->w, g_m->h,
                               g_units, MAX_UNITS);
}

static void zh_set_game_play_status(ZoneEnv *z, int v)
{
    (void)z;
    g_game_play_status = (unsigned char)v;  /* setGamePlayStatus @0x22850 */
}

static void zh_start_event_play_time(ZoneEnv *z, int t)
{
    (void)z;
    eventtime_start(&g_ztenv, t);     /* startEventPlayTime @0x261a8 */
}

static void zh_bgm_stop(ZoneEnv *z)
{
    (void)z;
    if (g_audio)
        audio_stop_bgm(g_audio);      /* BGM_StopMusic @0x7c124 */
}

static void zh_stop(ZoneEnv *z)
{
    (void)z;
    if (g_audio)
        audio_stop_bgm(g_audio);      /* stop @0x68b48 */
}

static void zh_clear_drop_item(ZoneEnv *z)
{
    (void)z;
    drop_clear_all();                 /* clearDropItem @0x4e038 */
}

/* loadFieldEnemy @0x47ab8 (contract_unidades §3): pone a 0 treinta
 * halfwords en board+0x523e con stride 0xa (los contadores PATH B del
 * sistema de spawn de campo 0x5238..0x5242, contract_map; el sistema
 * consumidor aun no esta portado — el reset es 1:1). */
static void zh_load_field_enemy(ZoneEnv *z, void *board)
{
    unsigned char *b = board;
    int i;

    (void)z;
    for (i = 0; i < 30; i++)
        *(short *)(b + 0x523e + i * 0xa) = 0;
}

static void zh_remove_unit_position(ZoneEnv *z, void *board, int tx, int ty,
                                    int uid)
{
    (void)z;
    board_remove_unit_cell((unsigned char *)board + 0x472c,
                           (signed char)g_board[0x5155],
                           (signed char)g_board[0x5156], tx, ty,
                           (unsigned char)uid);   /* removeUnitPosition @0x23598 */
}

static void zh_drop_unit(ZoneEnv *z, void *board, int tx, int ty, int uid,
                         int flag)
{
    (void)board;
    unitpool_drop_unit(&g_pool, (unsigned)tx, (unsigned)ty, uid,
                       flag);        /* dropUnit @0x238cc */
    (void)z;
}

static int zh_unit_id(void *unit)
{
    return *(unsigned char *)unit;    /* ldrb [unit]: byte 0 = id del pool */
}

static void zh_unit_get_pos(void *unit, int *px, int *py)
{
    const unsigned char *u = unit;
    *px = *(const short *)(u + 0x92);
    *py = *(const short *)(u + 0x94);
}

static void zh_unit_set_pos(void *unit, int px, int py)
{
    unsigned char *u = unit;
    *(short *)(u + 0x92) = (short)px;
    *(short *)(u + 0x94) = (short)py;
}

static unsigned char *zh_fn_50d90(ZoneEnv *z)
{
    (void)z;
    return &g_z_cash_byte;            /* getCashDungeonPlayStruct @0x50d90 */
}

/* Cableado de ZoneEnv (zone.h): punteros al estado replicado y hooks.
 * Se llama UNA vez en world_setup; los punteros a statics no cambian y
 * load_map_world rellena el mismo board. */
static void zone_env_wire(void)
{
    ZoneEnv *z = &g_zenv;

    memset(z, 0, sizeof *z);
    z->cur = &g_cur_map;                  /* 0x110efe */
    z->next = &g_next_map;                /* 0x110efc */
    z->paso = &g_zone_paso;               /* 0x10674c */
    z->mode = &g_zone_mode;               /* 0x110f01 */
    z->tick = &g_zone_tick;               /* 0x10670c */
    z->tmp_element = &g_tmp_element;      /* 0x10fdcd */
    z->map_data = (const short *)MAP_DATA; /* 0xbe2d6 */
    z->board = g_board;                   /* 0x116508 (bloque unico) */
    g_zone_leader = g_units + (size_t)g_hero[0].pool_idx * 0x1e0;
    z->leader_ref = &g_zone_leader;       /* 0x79318 */
    z->cam_side = (const signed char *)g_zone_leader;
    z->load_data_arg = &g_zone_load_arg;  /* 0x10edf1 */
    z->status_aux = &g_zone_status_aux;   /* 0x110f00 */
    z->b_74b = &g_z_b74b;                 /* 0x10674b */
    z->b_74a = &g_z_b74a;                 /* 0x10674a */
    z->b_11f05 = &g_z_b11f05;             /* 0x110f05 */
    z->w_11c3fc = &g_z_w11c3fc;           /* 0x11c3fc */
    z->b_10fb20 = &g_z_b10fb20;           /* 0x10fb20 */
    z->w_11c41c = &g_z_w11c41c;           /* 0x11c41c */
    z->b_10fddc = &g_z_b10fddc;           /* 0x10fddc */
    z->p_10fdc8 = &g_z_p10fdc8;           /* 0x10fdc8 */
    z->p_110a34 = &g_z_p110a34;           /* 0x110a34 */
    z->p_case_b = &g_z_case_b;            /* 0x79a50 */
    z->p_case_c = &g_z_case_c;            /* 0x79a4c */
    z->b_10fdcc = &g_z_b10fdcc;           /* 0x10fdcc */
    z->s_10698c = &g_z_s10698c;           /* 0x10698c */
    z->b_10fee0 = &g_z_b10fee0;           /* 0x10fee0 */
    z->b_106731 = &g_z_b106731;           /* 0x106731 */
    z->frame_budget = &g_z_frame_budget;  /* 0x7d01c */
    z->budget_alt = &g_z_budget_alt;      /* 0x1062e8 */
    z->p_110a16 = (short *)&g_z_110a16;   /* REWIRE u264: el binario resuelve este par via GOT 0x7953c -> 0x110a16 (pigMapStatus, dynsym), NO 0x106744 = gameSleepTime (evidencia: ldr @0x55a3e -> pool 0x55c98 = 0xfffff688 -> slot 0x7953c; contract_loop §1) */
    z->p_110a1c = &g_z_p110a1c;           /* 0x110a1c */
    z->p_110a12 = &g_z_p110a12;           /* 0x110a12 */
    z->p_110a1a = &g_z_p110a1a;           /* 0x110a1a */
    z->p_110a18 = &g_z_p110a18;           /* 0x110a18 */
    z->p_106739 = &g_z_p106739;           /* 0x106739 */
    z->p_106738 = &g_z_p106738;           /* 0x106738 */
    z->p_110f03 = &g_z_p110f03;           /* 0x110f03 */
    z->p_106734 = &g_z_p106734;           /* 0x106734 */
    z->p_b875c = &ZONE_B875C;             /* 0xb875c */
    z->warp_gate = &g_z_warp_gate;        /* 0x106980 */
    z->warp_map = &g_z_warp_map;          /* 0x106986 */
    z->warp_px = &g_z_warp_px;            /* 0x106984 */
    z->warp_py = &g_z_warp_py;            /* 0x106982 */

    z->hooks.load_map = zh_load_map;                      /* 0x25b6c */
    z->hooks.set_camera = zh_set_camera;                  /* 0x23fe4 */
    z->hooks.update_camera = zh_update_camera;            /* 0x24098 */
    z->hooks.set_all_unit_position = zh_set_all_unit_position; /* 0x474a0 */
    z->hooks.get_random = zh_get_random;                  /* 0x6baf4 */
    z->hooks.put_event = zh_put_event;                    /* 0x245dc */
    z->hooks.check_have_event = zh_check_have_event;      /* 0x24640 */
    z->hooks.run_event = zh_run_event;                    /* 0x276e0 */
    z->hooks.quest_emoticon_check = zh_quest_emoticon;    /* 0x24e74 */
    z->hooks.create_detail_mini_map = zh_minimap;         /* 0x394e0 */
    z->hooks.set_game_play_status = zh_set_game_play_status; /* 0x22850 */
    z->hooks.start_event_play_time = zh_start_event_play_time; /* 0x261a8 */
    z->hooks.bgm_stop_music = zh_bgm_stop;                /* 0x6c124 */
    z->hooks.stop = zh_stop;                              /* 0x68b48 */
    z->hooks.remove_unit_position = zh_remove_unit_position; /* 0x23598 */
    z->hooks.drop_unit = zh_drop_unit;                    /* 0x238cc */
    z->hooks.unit_id = zh_unit_id;
    z->hooks.unit_get_pos = zh_unit_get_pos;
    z->hooks.unit_set_pos = zh_unit_set_pos;
    z->hooks.fn_50d90 = zh_fn_50d90;                      /* 0x50d90 */
    z->hooks.clear_drop_item = zh_clear_drop_item;        /* 0x4e038 */
    z->hooks.load_field_enemy = zh_load_field_enemy;      /* 0x47ab8 */
    /* NULL: clear_all_ui_effects, get_game_ready_status, set_new_unit_and_item,
     * load_data, free_object, clear_field_all_unit,
     * clear_map_tile (load_map_world reconstruye el board entero),
     * load_tile, load_game_playing_imgs, load_object, event_gate_check,
     * load_field_enemy, set_can_use_skill_map, on_cur_zero, dialog_table_init,
     * fn_6aeb4, reset_grenade, check_more_field_spawn, case7_party,
     * check_auto_loot_item, fn_49f5c, put_new_alert, set_game_ready_status,
     * fn_70280, on_status_default, on_mode, fn_46df8, fn_1ad7c, fn_58df0,
     * fn_34614, fn_4cfb8, fn_494b4, fn_58a20, fn_48ff8, bgm helpers ya
     * cubiertos, gl_set_font_type, fn_4a77c. */
}

/* world_setup: instala el mundo completo (mapa 1 + pool + eventos +
 * movimiento + combate + boss + camara). Se llama UNA vez, al confirmar
 * la seleccion de heroe (o al arrancar con --shot: lider = char 0).
 * selectHeroTouch @0x4a7b0: charIdx = seleccion * 6. */
static int world_setup(int leader_char)
{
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
    g_renv.current_field_map = 1;
    g_renv.next_field_map = 1;
    g_renv.hardcore_mode = 0;
    g_renv.g_11bbf6 = 0;
    g_renv.g_11bc09 = g_class_by_group;
    g_renv.blade_dungeon = BLADE_DUNGEON_DATA;
    g_renv.party_struct = g_party_struct;
    g_renv.wave_level_5 = g_wave5;
    g_renv.wave_level_6 = g_wave6;

    /* --- mapa 1: la cadena de intro vive aqui (rec 0 con trig
     * [2,4,0,0,0,0] + cond globals[0]==getStatusValue(0)==0 ->
     * setCutScene(3); initGamePlaying @0x636c8 pone globals a 0). El sitio
     * A (init partida nueva @0x5253c: next_map=3 @0x52674, atribucion
     * abierta) no contradice: mapData_3 es 24x16 y los records de la
     * intro estan en el 1. PREGUNTA ABIERTA en contract_events.md 9. --- */
    g_cur_map = g_next_map = 1;

    /* board ANTES del wiring del pool (field_map captura el puntero; el
     * bloque es unico y load_map_world lo rellena en cada recarga). */
    if (!g_board)
        g_board = calloc(0x5200, 1);

    /* --- unitpool (antes del spawn de capa3; el orden del original es
     * loadMap: spawn de capa3 -> luego heroes via selectHeroTouch) --- */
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

    memset(g_units, 0, sizeof g_units);   /* byte 0xd8 (used) a 0 */

    /* 3 heroes PRIMERO: el lider debe ser el pool idx 0. Evidencia asm:
     * updateOurLeader @0x64f78 lee al lider de la entrada [0] de la lista
     * de punteros; putEvent(2,0,...) usa 0 = lider; y la rama intercambio
     * de unitWarMove @0x64808 (0x5493c: occ != 0x7f && occ > 0, sin filtro
     * self) solo es inocua con lider idx 0 — con idx > 0 el probe frontal
     * cae en la celda propia (cPtO(px+8) == tile propio cuando px%18<=9)
     * y el lider se auto-intercambia + dropUnit detras = -18 px/tick
     * marcha atras (bug del reporte de la demo). */
    /* F2: SIN heroes visibles en la escena inicial (video refs: solo
     * Gordon/Simon/Kirie, cultistas y aldeanos; el lider entra caminando
     * desde abajo en cs4). El original crea al lider en la seleccion de
     * personaje (addNewUnit @0x2a0b8 case 0x17) SIN drop — existe en el
     * pool (slot 0, px/py=0, fuera de camara) y el init @0x5253c solo lo
     * POSICIONA con la entrada a playing tras la intro. Compañeros: no se
     * crean hasta los eventos de reclutamiento (sin portear). */
    spawn_hero_nodrop(0, leader_char);
    for (int i = 1; i < N_HEROES; i++) {
        if (g_hero[i].pd) paperdoll_free(g_hero[i].pd);
        g_hero[i].pool_idx = -1;
        g_hero[i].state = STATE_IDLE;
        g_hero[i].dir = 0;
        g_hero[i].attack_done = 0;
        g_hero[i].pd = NULL;
    }
    g_leader_dropped = 0;

    /* --- carga del mundo via el cargador real (loadMap @0x35b6c,
     * factorizado en load_map_world: mapa + board + capa3 + eventos +
     * camara + minimapa; la maquina de zonas lo re-invoca en cada
     * recarga via el hook load_map del paso 2) --- */
    screen_size_init(&g_ss, VIEW_W, VIEW_H, 0);
    hud_load(g_assets_root);
    hud_init_damage_print(&g_printenv);   /* initDamagePrint @0x56b80 */
    if (load_map_world(1) < 0)
        return -1;

    /* --- Zonas: env cableado UNA vez; el estado de la maquina arranca
     * en playing (0x110f01 = 1); el loader solo corre cuando un teleport
     * entre mapas llama setGameStatusGamePlaying(0). --- */
    zone_env_wire();
    g_zone_mode = 1;

    /* --- movimiento (unitWarMove @0x64808 / moveMap @0x69cc8, move.c):
     * velocidad real u[0x83] (setMyStat heroe = 8). --- */
    g_moveenv.pool = &g_pool;
    g_moveenv.put_event = mv_put_event;
    g_moveenv.set_status = mv_set_status;
    g_moveenv.ud = NULL;
    g_moveenv.status_ud = &g_hero[0];
    g_moveenv.attack_pending = &g_attack_pending;
    g_moveenv.input_buffer = &g_input_buffer;
    g_moveenv.on_attack_action = mv_on_attack_action;
    g_moveenv.on_sword_attack = mv_on_sword_attack;
    g_moveenv.on_reset_combo = NULL;   /* resetCombo: deuda M2b */

    /* --- combate (M2a): env con globals de fichero; la rama lider queda
     * inactiva (weapon_combo_short = -1, combo/arma M2b). leader_idx =
     * pool idx del heroe 0. --- */
    memset(&g_cenv, 0, sizeof g_cenv);
    g_cenv.pool = &g_pool;
    g_cenv.leader_idx = (unsigned char)g_hero[0].pool_idx;
    g_cenv.weapon_combo_short = -1;
    g_cenv.stat_pair_mode = 0;
    g_cenv.char_data = CHAR_DATA;
    g_cenv.rand_less = cenv_rand;
    g_cenv.set_damage_print = cenv_print;
    g_cenv.play_sound = cenv_play_sound;
    /* hitSwordAttack @0x63f04: cur_map_id_ptr (0x89324) = &g_cur_map;
     * map_data_tbl (0x89508) = MAP_DATA. */
    g_cenv.cur_map_id_ptr = (const unsigned char *)&g_cur_map;
    g_cenv.map_data_tbl = MAP_DATA;
    g_cenv.put_event = cenv_put_event;
    g_cenv.set_status = cenv_set_status;
    g_cenv.kill_streak = 1;   /* init del fichero (0x89c38) */

    /* --- IA de enemigos (updateEnemyUnitCommon @0x64260): rango de
     * busqueda *(0x7cd78) = 15876 px^2 (126 px), init del fichero. --- */
    memset(&g_eaienv, 0, sizeof g_eaienv);
    g_eaienv.pool = &g_pool;
    g_eaienv.set_status = eai_set_status;
    g_eaienv.set_damage_print = cenv_print;
    g_eaienv.delete_unit = eai_delete_unit;
    g_eaienv.put_event = eai_put_event;
    g_eaienv.attack_act = eai_attack_act;
    g_eaienv.rand_less = cenv_rand;
    g_eaienv.attack_anim_len = eai_attack_anim_len;
    g_eaienv.cur_map_id = (const unsigned char *)&g_cur_map;
    g_eaienv.map_data = MAP_DATA;
    g_eaienv.search_range = 15876;
    g_eaienv.leader_idx = (unsigned char)g_hero[0].pool_idx;

    /* --- misiles (skill.c: putMissile @0x5b4f8 / updateMissile @0x63bb8,
     * M2b unidad 3): array 15x10 shorts en *(0x89a38); dir_tbl 0x89490
     * queda NULL (escritor no resuelto, deuda M2b). updateMissile no se
     * cablea al loop: llamador no resuelto en el binario (probable
     * puntero de funcion). --- */
    memset(&g_skenv, 0, sizeof g_skenv);
    g_skenv.missiles = (unsigned char *)g_missiles;
    g_skenv.units = g_units;
    g_skenv.dir_tbl = NULL;
    g_skenv.pause_byte = &g_pause_byte;
    g_skenv.cur_map_id = (const unsigned char *)&g_cur_map;
    g_skenv.map_data = MAP_DATA;
    g_skenv.set_damage_print = cenv_print;
    g_skenv.set_status = sk_set_status;
    g_skenv.delete_unit = eai_delete_unit;
    g_skenv.play = cenv_play_sound;
    g_skenv.decide_run = rng_decide_rate;
    g_skenv.fly_to_the_moon = NULL;   /* flyMeToTheMoon: deuda M2b (knockback) */
    g_skenv.normal_hit_unit = sk_normal_hit;
    g_cenv.skill = &g_skenv;

    /* --- blade (setBladeSkillEffect @0x68518, M2b unidad 4): los
     * punteros *(0x895bc)/(*(0x897f0)/(*(0x897f8) etc. NO son .bss: valen
     * desde el fichero y apuntan a datos estaticos del ELF (BLADE_SUMMON_DATA,
     * SKILL_DATA, ACTIVE/PASSIVE_SKILL_DETAIL_DATA, BLADE_DATA,
     * BLADE_DUNGEON_DATA, selectBlade, CHAR_DATA; ver docs/globals.md).
     * Solo lvl (*(0x89550) -> bladeLevel) y bonus (*(0x89590) -> bladePoints)
     * viven en .bss (runtime): NULL = mejoras de skill al estado inicial. --- */
    memset(&g_blenv, 0, sizeof g_blenv);
    g_blenv.blade_tbl = BLADE_SUMMON_DATA;
    g_blenv.skill_type_tbl = SKILL_DATA;
    g_blenv.active_tbl = ACTIVE_SKILL_DETAIL_DATA;
    g_blenv.passive_tbl = PASSIVE_SKILL_DETAIL_DATA;
    g_blenv.lvl_tbl = NULL;
    g_blenv.slot_tbl = BLADE_DATA;
    g_blenv.bonus_tbl = NULL;
    g_blenv.rec_tbl = BLADE_DUNGEON_DATA;
    g_blenv.c4_tbl = selectBlade;
    g_blenv.c6_tbl = CHAR_DATA;
    g_blenv.leader = g_units + (size_t)g_hero[0].pool_idx * 0x1e0;
    g_blenv.is_boss = bl_is_boss;
    g_blenv.enemy_type = bl_enemy_type;
    g_blenv.decide_run = rng_decide_rate;
    g_blenv.set_unit_status = bl_set_status;
    g_blenv.set_base_weapon_effect = bl_bwe;
    g_blenv.set_damage_print = cenv_print;
    g_cenv.set_blade_skill_effect = bl_effect;

    /* --- boss (Marduk id 0x6f) --- */
    memset(&g_boss, 0, sizeof g_boss);
    g_boss.id = 0x6f;
    g_boss.hp = g_boss.hp_max = 1000;
    g_boss_px = g_boss_tx = 20 * 18;
    g_boss_py = g_boss_ty = 6 * 18;
    g_bhooks = (BossHooks){ bh_rng, bh_move_to_target, bh_set_target_area,
                            bh_skill_effect, bh_set_direction, bh_spawn_minions,
                            bh_on_event };
    boss_refresh_phase(&g_boss);

    /* --- cutscene (setCutScene @0x3516c): estado a cero UNA vez
     * (equivale al bss inicial; passCutScene se hereda entre
     * cutscenes encadenadas). El disparo real es el record 0 del
     * mapa via putEvent(2,4,0,0) @0x65886 en el primer frame. --- */
    memset(&g_cs, 0, sizeof g_cs);
    memset(&g_csenv, 0, sizeof g_csenv);
    g_cs_active = 0;
    /* nueva partida/entrada al mapa: overlay en negro (flag=1, latch=0,
     * nivel=0xff @0x52696-0x526aa y @0x5d948-0x5d95e); la cutscene de
     * entrada lo revela con su op6 sub0 (cs3 S9). */
    g_fade_level = 0xff;
    g_fade_flag = 1;
    g_map_entry_pending = 1;
    g_csenv.ud = NULL;
    g_csenv.gate = 0;                     /* byte 0x894E8, siempre 0 */
    g_csenv.unit_find = csh_unit_find;
    g_csenv.leader_unit = csh_leader;
    g_csenv.unit_status = csh_unit_status;
    g_csenv.unit_dir = csh_unit_dir;
    g_csenv.unit_tile = csh_unit_tile;
    g_csenv.unit_walk = csh_unit_walk;
    g_csenv.unit_teleport = NULL;         /* solo gate != 0 */
    g_csenv.unit_drop = csh_unit_drop;
    g_csenv.unit_delete = csh_unit_delete;
    g_csenv.camera_tile = csh_camera_tile;
    g_csenv.camera_unit = csh_camera_unit;
    g_csenv.camera_moved = csh_camera_moved;
    g_csenv.fade = csh_fade;
    g_csenv.dialog = csh_dialog;
    g_csenv.image_load = csh_image_load;
    g_csenv.image_free = csh_image_free;
    g_csenv.on_end = csh_on_end;
    g_csenv.log = csh_log;

    /* --- items demo --- */
    g_demo_idx = 0;


    /* handles/estado de drawMapObject (convencion CLI 1..7, objdraw.h):
     * playing 53/54/55/56/59 = d4/d8/dc/e0/ec, effects 6 = a18, humo 52. */
    g_oenv.shadow_type = 1;
    g_oenv.gate_30 = 1;
    g_oenv.img_d4 = 1;
    g_oenv.img_d8 = 2;
    g_oenv.img_dc = 3;
    g_oenv.img_e0 = 4;
    g_oenv.img_ec = 5;
    g_oenv.img_a18 = 6;
    g_oenv.img_smoke = 7;

    g_world_ready = 1;
    return 0;
    return 0;
}


/* --- helpers de UI del front-end (placas/paneles sobre el canvas) --- */
static void fe_fill_rect(Canvas *vp, int x, int y, int w, int h,
                         uint32_t c, int alpha)
{
    if (w <= 0 || h <= 0)
        return;
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            int xx = x + i, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = (uint8_t)((p[0] * (255 - alpha) + ((c >> 16) & 0xff) * alpha) / 255);
            p[1] = (uint8_t)((p[1] * (255 - alpha) + ((c >> 8) & 0xff) * alpha) / 255);
            p[2] = (uint8_t)((p[2] * (255 - alpha) + (c & 0xff) * alpha) / 255);
            p[3] = 0xff;
        }
}

static void fe_draw_box(Canvas *vp, int x, int y, int w, int h, uint32_t c)
{
    fe_fill_rect(vp, x, y, w, 1, c, 255);
    fe_fill_rect(vp, x, y + h - 1, w, 1, c, 255);
    fe_fill_rect(vp, x, y, 1, h, c, 255);
    fe_fill_rect(vp, x + w - 1, y, 1, h, c, 255);
}

/* Texto del UiTextList tras UpdateTexture: coords del canvas escaladas al
 * tamano real de la ventana (x2 en 960x640, ratio real con canvas dinamico).
 * Fuente 6 px de canvas (bitmap del motor ~6 px/char) => 12 px a escala x2
 * (regresion corregida: antes 12*sy la doblaba y desbordaba botones). */
static void fe_draw_uitext(const UiTextList *l, const Canvas *vp)
{
    float sx = (float)GetScreenWidth() / vp->w;
    float sy = (float)GetScreenHeight() / vp->h;
    int fs = (int)(6 * sy + 0.5f);
    if (fs < 6)
        fs = 6;
    for (int i = 0; i < l->n; i++) {
        const UiTextReq *r = &l->req[i];
        int w = MeasureText(r->text, fs);
        int x = (int)(r->x * sx), y = (int)(r->y * sy);
        /* Align del motor (GRP_SetAlign @0x7ccaa, mismo convenio en
         * GL_DrawString via GL_DrawSubImage): 1/2 = centro-x, 3 = centro-y,
         * 4/5 = centro-x+y, 6/7/8 = fondo-y (bottom). */
        if (r->align == 1 || r->align == 2 || r->align == 4 ||
            r->align == 5 || r->align == 7 || r->align == 8)
            x -= w / 2;
        if (r->align == 3 || r->align == 4 || r->align == 5)
            y -= fs / 2;
        if (r->align >= 6)
            y -= fs;
        DrawText(r->text, x, y, fs,
                 (Color){(unsigned char)(r->color >> 16),
                         (unsigned char)(r->color >> 8),
                         (unsigned char)r->color, 255});
    }
}

/* UI dinamica (mejora autorizada): en pantallas de menu el canvas sigue el
 * aspecto de la ventana (alto 320 fijo, ancho = 320*aspecto con clamp
 * [440,800]) para que no haya distorsion en 4:3 ni 16:9. El GAMEPLAY queda
 * 480x320 1:1: drawWar/objdraw/minimap asumen la resolucion virtual del
 * original (excepcion documentada). Headless: RAYAPP_ASPECT (default 1.5). */
static int menu_view_w(int headless)
{
    float asp = 1.5f;
    if (headless) {
        if (getenv("RAYAPP_ASPECT"))
            asp = (float)atof(getenv("RAYAPP_ASPECT"));
    } else if (GetScreenHeight() > 0) {
        asp = (float)GetScreenWidth() / GetScreenHeight();
    }
    int w = (int)(VIEW_H * asp + 0.5f);
    if (w < 440)
        w = 440;
    if (w > 800)
        w = 800;
    return w;
}

/* Recrea canvas (+ textura en modo ventana) cuando cambia el tamano virtual. */
static Canvas *app_ensure_canvas(Canvas *vp, Texture2D *tex, int headless,
                                 int want_w, int want_h)
{
    if (want_w == vp->w && want_h == vp->h)
        return vp;
    canvas_free(vp);
    vp = canvas_new(want_w, want_h);
    if (!headless) {
        UnloadTexture(*tex);
        Image img = { .data = vp->px, .width = vp->w, .height = vp->h,
                      .mipmaps = 1,
                      .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        *tex = LoadTextureFromImage(img);
        SetTextureFilter(*tex, settings_get()->filter
                                   ? TEXTURE_FILTER_BILINEAR
                                   : TEXTURE_FILTER_POINT);
    }
    return vp;
}


int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "uso: rayapp <assets_root> [--shot out.png N]\n");
        return 2;
    }
    g_assets_root = argv[1];
    const char *shot_path = NULL;
    int shot_frames = 0;
    const char *png_path = NULL;
    int png_frames = 0;
    int png_screen = APP_PLAYING;
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--shot") && i + 2 < argc) {
            shot_path = argv[i + 1];
            shot_frames = atoi(argv[i + 2]);
        }
        if (!strcmp(argv[i], "--png") && i + 2 < argc) {
            png_path = argv[i + 1];
            png_frames = atoi(argv[i + 2]);
        }
        if (!strcmp(argv[i], "--screen") && i + 1 < argc) {
            if (!strcmp(argv[i + 1], "title")) png_screen = APP_TITLE;
            if (!strcmp(argv[i + 1], "select")) png_screen = APP_SELECT_HERO;
            if (!strcmp(argv[i + 1], "play")) png_screen = APP_PLAYING;
            if (!strcmp(argv[i + 1], "boot")) png_screen = APP_BOOT;
            if (!strcmp(argv[i + 1], "options")) png_screen = APP_OPTIONS;
        }
    }
    /* --png: captura 100% headless (sin ventana ni GL): el canvas por
     * software del port se escribe directo a PNG. Modo de verificacion
     * (entornos sin GLX); --shot sigue siendo el capturador con ventana. */
    int headless = (png_path != NULL);
    g_demo_active = (shot_path != NULL) || headless;
    if (getenv("RAYAPP_MM_OVERLAY")) g_mm_overlay_on = 1;

    /* --- settings (antes de la ventana: vsync y tamaño inicial) --- */
    settings_load();
    strtable_set_lang(settings_get()->lang);   /* menus en el idioma elegido */
    const Settings *s0 = settings_get();

    /* --- raylib --- */
    SetTraceLogLevel(LOG_ERROR);
    if (!headless) {
        if (s0->vsync)
            SetConfigFlags(FLAG_VSYNC_HINT);
        InitWindow(VIEW_W * s0->win_scale, VIEW_H * s0->win_scale,
                   "AurumBladeEX - port minimo (raylib)");
        /* ESC es CANCEL/back en los menus del original (optionDataKey
         * @0x3d660 back = -0x10); el exit-key por defecto de raylib cerraria
         * la ventana antes de que el port la vea.
         * BUG RGFW (rcore_desktop_rgfw.c:738): con exitKey=0 (KEY_NULL) el
         * check currentKeyState[0] se dispara con cualquier tecla no mapeada
         * en RGFW_KEYMAP (entradas implicitas a 0) y cierra la ventana con
         * flag sticky. KEY_MENU (5, boton Android) no lo genera ningun
         * teclado fisico (RGFW_keyMenu -> KEY_KB_MENU=348, raylib.h:680/701)
         * y mantiene el exit-key desactivado; el boton X de la ventana
         * sigue funcionando por RGFW_window_shouldClose (linea 762). */
        SetExitKey(KEY_MENU);
        if (s0->fullscreen)
            ToggleFullscreen();
        /* Tick = 20Hz: el onDrawFrame del GLSurfaceView (classes.dex, clase w)
         * mide el dt de ndkOpenGLDraw y hace Thread.sleep(50 - dt) -> frame
         * minimo 50ms. El updateGame (unitWarMove 8px) corre 1 vez por frame. */
        SetTargetFPS(20);
    }

    g_audio = audio_init(g_assets_root);
    bravo_modules_init();

    /* --shot/--png: smoke test headless, sin pantallas de titulo (lider =
     * char 0, como la demo anterior); --png --screen boot|title|select
     * captura las pantallas de arranque/menu. */
    if (g_demo_active) {
        if (png_screen == APP_SELECT_HERO) {
            g_app_state = APP_SELECT_HERO;
        } else if (png_screen == APP_TITLE) {
            g_app_state = APP_TITLE;
        } else if (png_screen == APP_BOOT) {
            g_app_state = APP_BOOT;
        } else if (png_screen == APP_OPTIONS) {
            g_app_state = APP_OPTIONS;
        } else {
            if (world_setup(0) != 0) return 1;
            g_app_state = APP_PLAYING;
            s_bgm_tick = 1;   /* setGameStatusGamePlaying caso 1 @0x5a8c4 */
        }
    }

    Canvas *vp = canvas_new(VIEW_W, VIEW_H);
    Texture2D screen_tex = { 0 };
    if (!headless) {
        Image img = { .data = vp->px, .width = VIEW_W, .height = VIEW_H,
                      .mipmaps = 1, .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        screen_tex = LoadTextureFromImage(img);
        /* Escalado puro (nearest) por defecto: el original renderiza a la
         * resolucion virtual y el GLSurface la escala sin filtrar. La opcion
         * TEXTURE FILTER (settings.filter) puede activar bilinear. */
        SetTextureFilter(screen_tex, s0->filter ? TEXTURE_FILTER_BILINEAR
                                                : TEXTURE_FILTER_POINT);
    }

    int debug = settings_get()->debug_overlay;   /* telemetria (opciones) */
    int frame_no = 0;
    /* RAYAPP_TRACE=1: traza por frame del lider/camara/seguidores (stderr). */
    int g_trace = getenv("RAYAPP_TRACE") != NULL;
    /* RAYAPP_AUTOPLAY=1: hook SOLO de verificacion (patron RAYAPP_MM_OVERLAY):
     * avanza el dialogo de cutscene cada 45 frames para que una sola
     * corrida headless recorra la cadena completa de intro. */
    int g_autoplay = getenv("RAYAPP_AUTOPLAY") != NULL;

    if (g_trace) {
        for (int i = 0; i < MAX_UNITS; i++) {
            const unsigned char *u = g_units + (size_t)i * 0x1e0;
            if (*(const short *)(u + 2) < 0) continue;
            fprintf(stderr,
                    "U %d: char=%d tipo(a6)=%d pos=(%d,%d) celda=(%d,%d) "
                    "occ=%d spd=%d st=%d d8=%d d9=%d\n",
                    i, *(const short *)(u + 2), *(const short *)(u + 0xa6),
                    *(const short *)(u + 0x92), *(const short *)(u + 0x94),
                    board_cpto(*(const short *)(u + 0x92)),
                    board_cpto(*(const short *)(u + 0x94)),
                    g_board[board_cpto(*(const short *)(u + 0x92)) * 0x33 +
                            board_cpto(*(const short *)(u + 0x94)) + 0x472c],
                    u[0x83], ((const UnitStat *)u)->status_96, u[0xd8], u[0xd9]);
        }
        fprintf(stderr, "mapa %dx%d tiles, %dx%d px\n", g_m->w, g_m->h,
                g_floor->w, g_floor->h);
    }

    /* seleccion de heroe: preview paperdoll cacheado (sel*6 = 0/6/12). */
    int sel_hero = 0;
    Paperdoll *sel_pd[3] = {0, 0, 0};

    /* RAYAPP_TEXT_CANVAS=1 (solo --png): rasteriza la UiTextList sobre el
     * canvas CPU con fuente 5x7 (verificacion headless de menus/textos). */
    int text_canvas = getenv("RAYAPP_TEXT_CANVAS") != NULL;
    if (png_screen == APP_OPTIONS) {   /* script propio de la pantalla */
        g_demo_cur = g_demo_options;
        g_demo_n = sizeof g_demo_options / sizeof g_demo_options[0];
    } else if (png_screen == APP_TITLE) {
        g_demo_cur = g_demo_title;
        g_demo_n = sizeof g_demo_title / sizeof g_demo_title[0];
    } else if (png_screen == APP_SELECT_HERO) {
        /* sin script: el demo de gameplay ({15,KEY_RIGHT},...) hacia avanzar
         * la seleccion de heroe en las capturas --png (artefacto de
         * verificacion, no de juego). */
        static const DemoKey g_demo_none[1];
        g_demo_cur = g_demo_none;
        g_demo_n = 0;
    }

    while (1) {
        if (headless) {
            if (frame_no >= png_frames) {
                if (text_canvas)
                    uitext_draw_canvas(&g_text, vp);
                if (stbi_write_png(png_path, vp->w, vp->h, 4, vp->px,
                                   (int)vp->w * 4) == 0) {
                    fprintf(stderr, "no se pudo escribir %s\n", png_path);
                    return 1;
                }
                break;
            }
        } else if (WindowShouldClose()) {
            break;
        }
        /* el contador avanza en TODAS las ramas (las de menu hacen
         * continue); sin esto, --png --screen title|select no termina. */
        frame_no++;
        /* ---------- pantallas de menu (drawMainMenu @0x39338 /
         * drawSelectHero @0x50adc adaptadas) ---------- */
        if (g_app_state != APP_PLAYING) {
            uitext_clear(&g_text);
            vp = app_ensure_canvas(vp, &screen_tex, headless, menu_view_w(headless),
                                   VIEW_H);
            if (g_app_state == APP_BOOT) {
                /* arranque 1:1 (boot.c): logos + carga + titulo; handover
                 * al menu en setGameStatusGameMenu(7). */
                if (!g_boot)
                    g_boot = boot_init(g_assets_root, g_audio);
                /* gameTitleTouch @0x3a4d0 / gameTitleKey @0x3a4ac (solo
                 * actua en estado 6 con counter > 0x2d). */
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
                    IsKeyPressed(KEY_SPACE) ||
                    IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                    boot_confirm(g_boot);
                boot_frame(g_boot, vp, &g_text);
                if (boot_finished(g_boot)) {
                    /* el Boot persiste (como los globals del original): se
                     * reusa en boot_reenter_title al volver atras. */
                    g_app_state = APP_TITLE;   /* menu 1:1 (mainmenu.c) */
                }
            } else if (g_app_state == APP_TITLE) {
                /* estado 7 de gameMenuStatus: drawMainMenuBG @0x392b4 +
                 * drawMainMenu @0x39338 + mainMenuTouch/Key @0x3a3d0/0x3a324
                 * (port 1:1 en mainmenu.c). */
                int key = 0;
                if (!g_menu)
                    g_menu = mainmenu_init(g_assets_root);
                mainmenu_paint(g_menu, vp, &g_text);
                /* codigos de tecla del motor: -1 arriba, -2 abajo, -5
                 * confirmar, -0x10 back (mainMenuKey @0x3a324). */
                if (sa_pressed(SA_UP, frame_no)) key = -1;
                if (sa_pressed(SA_DOWN, frame_no)) key = -2;
                if (sa_pressed(SA_CONFIRM, frame_no)) key = -5;
                if (sa_pressed(SA_CANCEL, frame_no)) key = -0x10;
                if (key)
                    mainmenu_key(g_menu, g_audio, key);
                if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                    Vector2 mp = GetMousePosition();
                    mainmenu_touch(g_menu, g_audio,
                                   (int)(mp.x * vp->w / GetScreenWidth()),
                                   (int)(mp.y * vp->h / GetScreenHeight()));
                }
                if (mainmenu_pending(g_menu)) {
                    int dest = mainmenu_pending(g_menu);
                    mainmenu_clear_pending(g_menu);
                    if (dest == 6) {
                        if (g_boot) {
                            boot_reenter_title(g_boot); /* re-anima el titulo */
                            g_app_state = APP_BOOT;
                        } else {
                            g_app_state = APP_TITLE;  /* --png sin boot */
                        }
                    } else if (dest == 8) {
                        /* NEW GAME: estado 8 del motor = seleccion de slot
                         * (drawNewGame @0x4af70, sin port: fallo #10);
                         * puente directo al estado 0x17. */
                        if (!g_select)
                            g_select = selecthero_init(g_assets_root);
                        selecthero_enter(g_select, &sel_hero);
                        g_app_state = APP_SELECT_HERO;
                    } else if (dest == 10) {
                        /* SETTINGS: estado 10 del motor (drawMainMenuOption
                         * @0x3d8bc); port en optionsmenu.c. */
                        if (!g_options)
                            g_options = optionsmenu_init(g_assets_root);
                        g_app_state = APP_OPTIONS;
                    }
                    /* 9/11/12: sin port todavia (fallo #11). */
                }
            } else if (g_app_state == APP_OPTIONS) {
                if (!g_options)
                    g_options = optionsmenu_init(g_assets_root);
                optionsmenu_paint(g_options, vp, &g_text, g_audio);
                if (optionsmenu_capture_active(g_options)) {
                    int k = GetKeyPressed();
                    if (k)
                        optionsmenu_capture(g_options, k, g_audio);
                } else {
                    int okey = 0;
                    if (sa_pressed(SA_UP, frame_no)) okey = -1;
                    if (sa_pressed(SA_DOWN, frame_no)) okey = -2;
                    if (sa_pressed(SA_LEFT, frame_no)) okey = OPT_KEY_LEFT;
                    if (sa_pressed(SA_RIGHT, frame_no)) okey = OPT_KEY_RIGHT;
                    if (sa_pressed(SA_CONFIRM, frame_no)) okey = -5;
                    if (sa_pressed(SA_CANCEL, frame_no)) okey = -0x10;
                    if (okey)
                        optionsmenu_key(g_options, okey, g_audio);
                }
                int oapply = optionsmenu_take_apply(g_options);
                if (oapply & OPT_APPLY_AUDIO)
                    audio_apply_volumes(g_audio);
                if (!headless) {
                    if (oapply & OPT_APPLY_FILTER)
                        SetTextureFilter(screen_tex,
                                         settings_get()->filter
                                             ? TEXTURE_FILTER_BILINEAR
                                             : TEXTURE_FILTER_POINT);
                    if (oapply & OPT_APPLY_VSYNC) {
                        if (settings_get()->vsync)
                            SetWindowState(FLAG_VSYNC_HINT);
                        else
                            ClearWindowState(FLAG_VSYNC_HINT);
                    }
                    if (oapply & OPT_APPLY_FULLSCREEN) {
                        if (settings_get()->fullscreen &&
                            !IsWindowFullscreen())
                            ToggleFullscreen();
                        else if (!settings_get()->fullscreen &&
                                 IsWindowFullscreen())
                            ToggleFullscreen();
                    }
                    if (oapply & OPT_APPLY_WINDOW)
                        SetWindowSize(VIEW_W * settings_get()->win_scale,
                                      VIEW_H * settings_get()->win_scale);
                }
                if (optionsmenu_pending(g_options)) {
                    optionsmenu_clear_pending(g_options);
                    /* status 7: menu principal (optionDataKey @0x3d778). */
                    if (g_boot) {
                        boot_reenter_title(g_boot);
                        g_app_state = APP_BOOT;
                    } else {
                        g_app_state = APP_TITLE;
                    }
                }
            } else if (g_app_state == APP_SELECT_HERO) {
                /* estado 0x17 del motor (jumptable de openPaint @0x40fd8);
                 * entrada 1:1 en selecthero_enter (setGameStatusGameMenu
                 * case 0x17 @0x2a0b8). */
                if (!g_select) {
                    g_select = selecthero_init(g_assets_root);
                    /* entrada 1:1 (case 0x17 @0x2a0b8); en el camino normal
                     * ya la hizo el dest==8 del menu. */
                    selecthero_enter(g_select, &sel_hero);
                }
                if (!sel_pd[sel_hero]) {
                    int parts[NUM_SLOTS];
                    paperdoll_resolve_parts(sel_hero * 6, parts);
                    sel_pd[sel_hero] = paperdoll_load(g_assets_root, parts,
                                                      paperdoll_arch(sel_hero * 6));
                }
                selecthero_paint(g_select, vp, &g_text, sel_hero,
                                 sel_pd[sel_hero]);
                int skey = 0;
                if (sa_pressed(SA_LEFT, frame_no)) skey = -3;
                if (sa_pressed(SA_RIGHT, frame_no)) skey = -4;
                if (sa_pressed(SA_CONFIRM, frame_no)) skey = -5;
                if (sa_pressed(SA_CANCEL, frame_no)) skey = -0x10;
                int sres = skey ? selecthero_key(g_select, g_audio, skey,
                                                 &sel_hero)
                                : SELH_NONE;
                if (sres == SELH_NONE &&
                    IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                    Vector2 mp = GetMousePosition();
                    sres = selecthero_touch(g_select, g_audio,
                                            (int)(mp.x * vp->w /
                                                  GetScreenWidth()),
                                            (int)(mp.y * vp->h /
                                                  GetScreenHeight()),
                                            &sel_hero);
                }
                if (sres == SELH_CONFIRM) {
                    /* setLoadType(1) -> carga del area; puente provisional
                     * a world_setup hasta portar la carga (fallo #10). */
                    if (world_setup(sel_hero * 6) == 0) {
                        g_app_state = APP_PLAYING;
                        /* setGameStatusGamePlaying caso 1 @0x5a8c4: contador
                         * del productor del BGM del area a 1 (el BGM real lo
                         * arranca play2 @0x68b64 tras 0x14 ticks). */
                        s_bgm_tick = 1;
                    }
                } else if (sres == SELH_CANCEL) {
                    /* setGameStatusGameMenu(8): seleccion de slot
                     * (drawNewGame @0x4af70, sin port: fallo #10) -> de
                     * momento menu principal. */
                    if (g_boot) {
                        boot_reenter_title(g_boot);
                        g_app_state = APP_BOOT;
                    } else {
                        g_app_state = APP_TITLE;
                    }
                }
            }
            /* El BGM de los menus (boot case 6: audio_play_bgm(b->audio, 0)
             * @0x3a1ec) necesita UpdateMusicStream cada frame; sin esto el
             * stream no avanza y BGM 0 calla en los menus. */
            audio_update(g_audio);
            if (!headless) {
                if (getenv("RAYAPP_DUMP_CANVAS"))
                    stbi_write_png("/tmp/canvas_win.png", vp->w, vp->h, 4,
                                   vp->px, (int)vp->w * 4);
                UpdateTexture(screen_tex, vp->px);
                BeginDrawing();
                ClearBackground((Color){24, 24, 28, 255});
                DrawTexturePro(screen_tex,
                               (Rectangle){0, 0, vp->w, vp->h},
                               (Rectangle){0, 0, GetScreenWidth(),
                                           GetScreenHeight()},
                               (Vector2){0, 0}, 0.0f, WHITE);
                fe_draw_uitext(&g_text, vp);
                EndDrawing();
            }
            /* --shot tambien debe poder salir desde las pantallas de
             * menu (el corte general esta al final del bucle, detras del
             * continue de la rama APP_PLAYING). */
            if (!headless && shot_path && frame_no >= shot_frames) {
                TakeScreenshot(shot_path);
                break;
            }
            continue;
        }
        if (!g_world_ready) {
            if (!headless) {
                BeginDrawing();
                ClearBackground((Color){24, 24, 28, 255});
                EndDrawing();
            }
            continue;
        }

        /* el gameplay vuelve al canvas 480x320 1:1 (excepcion documentada). */
        vp = app_ensure_canvas(vp, &screen_tex, headless, VIEW_W, VIEW_H);

        /* entrada al mapa: putEvent(2,4,0,0) @0x65886 (updateGamePlaying,
         * estado 8, al completar la carga) en el primer frame de juego;
         * los records de trig [2,4,...] del mapData toman el relevo
         * (mapa 1: rec 0 -> setCutScene(3), rec 5 -> globals[143]=4). */
        if (g_map_entry_pending) {
            g_map_entry_pending = 0;
            event_put(&g_eenv, 2, 4, 0, 0);
            event_run(&g_eenv);
        }

        /* revelado al volver a playing con el overlay en negro (fin de
         * cutscene que acaba en op6 sub1, p.ej. cs5 -> teleport rec 3):
         * el escritor de ese revelado no esta identificado en .text (los
         * unicos writers de flag/nivel son 0x52696/0x5d948 y el op6); el
         * video (refs s93-95) muestra un revelado gradual del mismo ritmo
         * que el sub0 (~17 frames). Aproximacion M2x: tick sub0 cuando no
         * hay cutscene activa. */
        if (!g_cs_active && g_fade_flag && g_fade_level > 0) {
            if (g_fade_level > 15)
                g_fade_level -= 15;
            else {
                g_fade_level = 0;
                g_fade_flag = 0;
            }
        }

        g_dlg_img_number = sel_hero;   /* dialogImgNumber */

        /* updateScreenEffect @0x67930 (updateGame2) + updateShake @0x48fa8
         * (updateDrawWar/runCutScene) + resetCutSceneAlphaEffect @0x466a4
         * (updateGamePlaying): un tick por frame de juego. */
        screenfx_update(&g_sfx);
        screenfx_update_shake(&g_sfx);
        effectstate_reset_cutscene_alpha(&g_estate);


        if (g_cs_active) {
            /* status 6 @0x65d9e: el sistema de dialogo (op 8 -> status 2
             * @0x5a8c4) sigue tomando input para avanzar; al cerrar,
             * nextDialogSetting @0x5a6b8 restaura la cutscene (sin
             * putEvent(2,6,9): ese es el cierre de dialogKeyPressed
             * @0x5abac en juego). El interprete NO corre con dialogo
             * abierto (el status 2 lo bloquea en el original). */
            if (g_dlg_open && g_denv.dlg) {
                g_denv.visible = 1;         /* gate *(u8*)0x1066F8 */
                if (sa_pressed(SA_DIALOG, frame_no) ||
                    IsMouseButtonReleased(MOUSE_LEFT_BUTTON) ||
                    (g_autoplay && frame_no % 45 == 0))
                    dialog_key_pressed(&g_denv, -5);
                dialog_status2_tick(&g_denv);
                g_dlg_entry = g_denv.entry_idx;
            } else {
                refresh_unit_arrays();
                camera_update(&g_cam, &g_camenv, g_upx, g_upy, MAX_UNITS);
                camera_draw_limits(&g_cam);
                cutscene_run(&g_cs, &g_csenv);
                /* pacing de drawCutScene @0x58174..0x58196: img_a++ por
                 * frame; con img_a > 0x1e -> pass++ e img_a = (s16)img_b.
                 * ADAPTACION port: el original avanza el contador con el
                 * efecto cargado en su fase de dibujo y el tail del
                 * interprete solo resetea pass con (st[0]==0 && pass==0);
                 * aqui el pacing solo corre con efecto activo (img_b 0/1)
                 * para que el op 11 encuentre pass==-1 y dispare su init:
                 * sin esto el pass heredado avanza entre steps y el efecto
                 * se salta entero (verificado headless: cs op11 con pass=0
                 * img_b=-1 x222, sin imagenes). */
                if (g_cs.img_b == 0 || g_cs.img_b == 1) {
                    g_cs.img_a++;
                    if (g_cs.img_a > 0x1e) {
                        g_cs.pass = (signed char)(g_cs.pass + 1);
                        g_cs.img_a = (short)g_cs.img_b;
                    }
                }
            }
        } else if (g_zone_mode == 0) {
        /* updateGamePlaying modo 0 @0x55718: maquina de recarga del mapa,
         * UN paso por frame; el paso 8 restaura modo 1 (playing) via la
         * zone_set_game_status(1) interna @0x559d8. */
        zone_step(&g_zenv);
        } else {
        /* red de seguridad: al jugar el lider debe estar en el mapa (el
         * init @0x5253c lo posiciona tras la intro; en el port el drop lo
         * hace ensure_leader en el primer consumo de sel 0 de cs4). */
        ensure_leader();

        /* rama status 2 de updateGamePlaying @0x65cfc (FALLO #6): con el
         * dialogo abierto SOLO corre la maquina de dialogo (port/src/
         * dialog.c); el input de juego y la simulacion quedan congelados.
         * El render/audio siguen, como gamePlayingPaint en el original. */
        if (g_dlg_open && g_denv.dlg) {
            g_denv.visible = 1;             /* gate *(u8*)0x1066F8 */
            if (sa_pressed(SA_DIALOG, frame_no))
                dialog_key_pressed(&g_denv, -5);
            dialog_status2_tick(&g_denv);
            g_dlg_entry = g_denv.entry_idx;
        }

        Hero *h0 = &g_hero[0];
        unsigned char *u0 = g_units + (size_t)h0->pool_idx * 0x1e0;
        int dying = ((UnitStat *)u0)->status_96 == 4;

        if (!(g_dlg_open && g_denv.dlg)) {
        /* ---------- input ---------- */
        int mdx = 0, mdy = 0;
        if (sa_down(SA_RIGHT, frame_no)) mdx += 1;
        if (sa_down(SA_LEFT, frame_no)) mdx -= 1;
        if (sa_down(SA_DOWN, frame_no)) mdy += 1;
        if (sa_down(SA_UP, frame_no)) mdy -= 1;

        /* pressGameTouchEvent/release/drag @0x22d74/0x22dec/0x22db8: el
         * feed del touch (JNI en el original; raton aqui). Los coords
         * llegan en espacio canvas como en el resto de touch handlers. */
        if (!headless) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mp = GetMousePosition();
                touchevent_press_game(g_tev,
                                      (int)(mp.x * vp->w / GetScreenWidth()),
                                      (int)(mp.y * vp->h / GetScreenHeight()));
                g_tev_last_x = (int)mp.x; g_tev_last_y = (int)mp.y;
            } else if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                Vector2 mp = GetMousePosition();
                touchevent_release_game(g_tev,
                                        (int)(mp.x * vp->w / GetScreenWidth()),
                                        (int)(mp.y * vp->h / GetScreenHeight()));
                g_tev_last_x = -1; g_tev_last_y = -1;
            } else if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                Vector2 mp = GetMousePosition();
                if ((int)mp.x != g_tev_last_x || (int)mp.y != g_tev_last_y) {
                    touchevent_drag_game(g_tev,
                                         (int)(mp.x * vp->w / GetScreenWidth()),
                                         (int)(mp.y * vp->h / GetScreenHeight()));
                    g_tev_last_x = (int)mp.x; g_tev_last_y = (int)mp.y;
                }
            }
        }


        int input_dir = 8;
        /* warKeyFire/unitWarMove: en status 2 el motor ignora el movimiento
         * (case 2 -> ACTION_ATTACK_commonAct + return): sin giro ni avance. */
        if ((mdx || mdy) && ((UnitStat *)u0)->status_96 != 2) {
            h0->dir = (mdx > 0) ? ((mdy > 0) ? 7 : (mdy < 0 ? 5 : 6))
                    : (mdx < 0) ? ((mdy > 0) ? 1 : (mdy < 0 ? 3 : 2))
                    : (mdy > 0) ? 0 : 4;
            input_dir = h0->dir;
            g_input_buffer = (unsigned char)h0->dir;
        }
        /* ataque del lider: byte global de ataque pendiente (unitWarMove
         * @0x64808 lo consume via searchSwordUnitAttack @0x5bef0); el
         * status 2 lo pone searchSwordUnitAttack, no el input. La cadena
         * es del estilo warKeyFire @0x5796c: UN golpe por pulsacion; un
         * press durante el ataque encola el siguiente (updateCombo
         * @0x5be14 lo consume al terminar el swing). */
        if (sa_pressed(SA_ATTACK, frame_no) && !dying) {
            if (((UnitStat *)u0)->status_96 != 2) {
                h0->state = STATE_ATTACK;
                h0->attack_done = 0;
                h0->combo = 0;
                g_attack_chain = 0;
                g_attack_pending = 1;
            } else if (h0->combo < 2) {
                g_attack_chain = 1;
            }
        }
        if (h0->state == STATE_ATTACK) {
            int nf = paperdoll_block_frames(h0->pd, STATE_ATTACK,
                                            paperdoll_mini_dir(h0->dir));
            /* getSetNameDefineIdx case -1: frame = frame_ac % nf, +1 por
             * tick (updateUnitActionCount @0x68ecc); setUnitStatus @0x694ac
             * lo resetea a 0. Golpe del swing a mitad de bloque (aproximacion
             * del barrido de la espada/estela; el 1:1 con moveMapSword
             * @0x6a1c0 + hitWeaponAttack @0x6340c es deuda M2b) + fin de
             * bloque: encadena si el queue byte esta a 1 (hasta 3 golpes,
             * combo del arma base) y si no vuelve a idle. */
            if (nf > 0) {
                if (!h0->attack_done &&
                    ((UnitStat *)u0)->frame_ac >= nf / 2) {
                    h0->attack_done = 1;
                    combat_hit_sword_attack(&g_cenv, u0);
                }
                if (((UnitStat *)u0)->frame_ac >= nf) {
                    if (g_attack_chain) {
                        h0->combo++;
                        h0->attack_done = 0;
                        g_attack_chain = 0;
                        ((UnitStat *)u0)->frame_ac = 0;
                    } else {
                        h0->state = STATE_IDLE;
                        h0->combo = 0;
                        unit_set_status((UnitStat *)u0, 0, &g_uhooks,
                                        &g_pause_byte);
                    }
                }
            }
        }
        /* updateOurLeader @0x64f78: unitWarMove(leader, map) SIEMPRE que no
         * este muerto: el status 2 ejecuta ACTION_ATTACK_commonAct via
         * move.c (el fin visual del ataque por frames queda como
         * aproximacion documentada hasta M2b). */
        if (!dying)
            move_unit_war_move(&g_moveenv, u0, input_dir);
        h0->dir = u0[0x97];   /* setUnitDirection escribe u[0x97] */
        for (int i = 1; i < N_HEROES; i++)
            if (g_hero[i].pool_idx >= 0 &&
                ((UnitStat *)(g_units + (size_t)g_hero[i].pool_idx * 0x1e0))->status_96 != 4)
                follow_leader(&g_hero[i], g_hero[i - 1].pool_idx, g_m);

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
            g_camenv.shake_flag = 1; g_shake_byte = 2;
        }
        if (IsKeyPressed(KEY_Q) || demo_hit(frame_no, KEY_Q)) {
            g_boss.hp -= 100;
            if (g_boss.hp < 0) g_boss.hp = 0;
            boss_refresh_phase(&g_boss);
        }
        if (IsKeyPressed(KEY_I) || demo_hit(frame_no, KEY_I)) {
            int id = g_demo_items[g_demo_idx % 6];
            g_demo_idx++;
            ItemRef it = { (short)id, {0}, 1, 0 };
            snprintf(g_item_msg, sizeof g_item_msg,
                     "item %d: tipo=%d equip=%d precio=%d",
                     id, ITEM_DATA[id * 9], item_check_equip(ITEM_DATA[id * 9]),
                     item_sell_price(&it));
        }
        if (IsKeyPressed(KEY_R) || demo_hit(frame_no, KEY_R)) {
            resetstat_reset_my_stat(u0, &g_renv);
            int lv = *(unsigned char *)(u0 + 0x34);
            snprintf(g_item_msg, sizeof g_item_msg,
                     "resetMyStat fase A: u[0x34]=%d", lv);
        }
        if (IsKeyPressed(KEY_F1)) {
            debug = !debug;
            settings_mut()->debug_overlay = debug;
        }
        if (sa_pressed(SA_MAP, frame_no))
            g_mm_overlay_on = !g_mm_overlay_on;
        if (sa_pressed(SA_DIALOG, frame_no)) {
            /* checkAndDo @0x5ea18: celda frontal del lider.
             * Ocupante con status (u+0xa6) == 2 -> putEvent(2,1)
             * (NPC); si no, capa3 del tile != 0xFFFF -> putEvent(2,2)
             * (evento de celda/puerta) + runEvent.
             * (el dialogo abierto se atiende arriba, rama status 2). */
            int px = *(const short *)(u0 + 0x92);
            int py = *(const short *)(u0 + 0x94);
            int ntx = board_cpto(px) + DIRVEC[h0->dir][0];
            int nty = board_cpto(py) + DIRVEC[h0->dir][1];
            signed char occ =
                (signed char)g_board[ntx * 0x33 + nty + 0x472c];
            int npc = occ >= 0 && occ < 0x28 &&
                      *(const short *)(g_units +
                          (size_t)occ * 0x1e0 + 0xa6) == 2;
            event_put(&g_eenv, 2, npc ? 1 : 2, ntx, nty);
            event_run(&g_eenv);
        }

        /* ---------- simulacion ---------- */
        /* updateUnitActionCount @0x68ecc corre por TODA unidad viva cada
         * frame (updateOurUnit/updateEnemyUnitCommon); los no-heroes
         * avanzan asi su animacion idle (drawUnit: frame = ac % bloque). */
        for (int i = 0; i < MAX_UNITS; i++) {
            unsigned char *uu = g_units + (size_t)i * 0x1e0;
            if (!uu[0xd8] || ((UnitStat *)uu)->status_96 == 4)
                continue;
            unit_update_action_count((UnitStat *)uu, g_pause_byte);
        }

        /* updateEnemyUnitCommon @0x64260: corre por TODA unidad enemiga
         * (a6 == 1) viva o en status 4 (la limpieza de muerte es su case 4;
         * el delete del pool invalida la entrada, no el slot del loop). */
        for (int i = 0; i < MAX_UNITS; i++) {
            unsigned char *uu = g_units + (size_t)i * 0x1e0;
            if (!uu[0xd8] || *(short *)(uu + 0xa6) != 1)
                continue;
            enemyai_update(&g_eaienv, uu);
        }

        /* productor de guia de quest (drawWarStat @0x5cc16), aproximacion
         * funcional: en el original, con el byte de guia a 0x19 y el
         * progreso de la guia al objetivo de su tabla, hace
         * putEvent(2,0xf,3,id) y apaga la guia. Aqui: quest 0 aceptada
         * (state 2 via rec 1, fin de cs4) -> banner 90 frames ->
         * putEvent(2,15,3,0) (rec 2 del mapa 1: quest 0 completada +
         * setCutScene(5)). Pendiente 1:1: tablas de guia del juego. */
        if (!g_cs_active && g_quest_state[0] == 2) {
            if (++s_guide_tick >= 90) {
                s_guide_tick = 0;
                event_put(&g_eenv, 2, 15, 3, 0);
                event_run(&g_eenv);
            }
        }

        /* drawUnitEffect @0x6b464 (rama SFX con param_4 == 0xffffffff y
         * unidad viva u[0x96] != 4): SFX de INICIO de ataque enemigo con
         * latch global unico. Boss (kind u[0x12] == 0xa con rango s32@0x14
         * < 1): play(0x1a) cuando frame_ac (s16@0xac) == 2, latch global
         * 0x12c420, reset en frame_ac == 3. Resto de enemigos (a6 == 1):
         * play(0x19) con el mismo esquema sobre el latch 0x12c320 (el tipo
         * 3 de getEnemyType @0x6b44c comparte latch; su animacion de carga
         * frame_ac 2..5 es deuda visual M2b). Las unidades nuestras
         * (a6 == 0) no suenan: el original no tiene SFX de swing del
         * jugador. En el port los enemigos todavia no atacan (IA M2b);
         * el pass queda armado y dispara en cuanto exista status 2. */
        {
            static int sfx_boss_latch, sfx_enemy_latch;
            for (int i = 0; i < MAX_UNITS; i++) {
                UnitStat *su = (UnitStat *)(g_units + (size_t)i * 0x1e0);
                if (su->s16_a6 != 1 || su->status_96 != 2)
                    continue;   /* SFX solo al INICIO del ataque (status 2);
                                 * el frame_ac ahora avanza en idle tambien */
                if (su->flag_12 == 0xa && su->field_14 < 1) {
                    if (sfx_boss_latch == 0 && su->frame_ac == 2) {
                        sfx_boss_latch = 1;
                        audio_play_sfx(g_audio, 0x1a);
                    }
                    if (su->frame_ac == 3)
                        sfx_boss_latch = 0;
                    continue;
                }
                if (sfx_enemy_latch == 0 && su->frame_ac == 2) {
                    sfx_enemy_latch = 1;
                    audio_play_sfx(g_audio, 0x19);
                }
                if (su->frame_ac == 3)
                    sfx_enemy_latch = 0;
            }
        }

        g_boss.frame++;
        boss_update(&g_boss, &g_bhooks);
        if (g_boss.mode_c9 == 4 && g_boss.frame % 30 == 0) {
            g_boss.mode_c9 = 0;
            g_boss.tint_cc = 0;
        }

        g_obj_ops = 0;
        /* relojes de drawMapObject: counter_a/counter_b = globals
         * 0x1ea100/0x10fdb0 (counter_b +1 por drawMapObject en el tick);
         * aux_a/aux_b son su lectura al empezar el frame. */
        g_oenv.counter_a++;
        /* counter_b NO se toca aqui: el original lo incrementa +1 al final
         * de CADA drawMapObject completado (objdraw.c tick:); sumarlo tambien
         * por frame duplicaba la velocidad de fuente/portal. */
        g_oenv.aux_a = g_oenv.counter_a;
        g_oenv.aux_b = g_oenv.counter_b;
        } /* fin if (!dialogo): input + simulacion congelados con status 2 */

        refresh_unit_arrays();
        camera_update(&g_cam, &g_camenv, g_upx, g_upy, MAX_UNITS);
        camera_draw_limits(&g_cam);
        if (g_trace) {
            fprintf(stderr,
                    "T %d lead(%d,%d) dir=%d st=%d spd=%d ac=%d "
                    "cam=(%d,%d) win=[%d..%d]x[%d..%d]",
                    frame_no, g_upx[g_hero[0].pool_idx], g_upy[g_hero[0].pool_idx],
                    h0->dir, ((UnitStat *)u0)->status_96, u0[0x83],
                    ((UnitStat *)u0)->frame_ac,
                    g_cam.cur_x, g_cam.cur_y, g_cam.draw_col0, g_cam.draw_col1,
                    g_cam.draw_row0, g_cam.draw_row1);
            for (int i = 1; i < N_HEROES; i++) {
                const unsigned char *uu;
                if (g_hero[i].pool_idx < 0) continue;
                uu = g_units + (size_t)g_hero[i].pool_idx * 0x1e0;
                fprintf(stderr, " f%d(%d,%d)", i,
                        *(const short *)(uu + 0x92), *(const short *)(uu + 0x94));
            }
            for (int i = 0; i < MAX_UNITS; i++) {
                const unsigned char *uu = g_units + (size_t)i * 0x1e0;
                if (!uu[0xd8] || *(const short *)(uu + 0xa6) != 1) continue;
                fprintf(stderr, " e%d[%d](%d,%d)st%d",
                        i, *(const short *)(uu + 2),
                        *(const short *)(uu + 0x92), *(const short *)(uu + 0x94),
                        ((const UnitStat *)uu)->status_96);
            }
            fprintf(stderr, "\n");
        }
        if (g_camenv.shake_flag && g_shake_byte == 0) g_camenv.shake_flag = 0;
        if (g_shake_byte > 0 && frame_no % 10 == 0) g_shake_byte--;
        }   /* fin if (!g_cs_active): input + simulacion */

        /* ---------- audio de juego ---------- */
        /* play2 @0x68b64 (llamado por paintGame2 @0x32ec4): si hay audio,
         * con el contador > 0 (setGameStatusGamePlaying caso 1) cuenta ticks
         * y al superar 0x14 resuelve el BGM del area: status 2 y tipo 1/2
         * (el port solo juega mapas de campo, g_dungeon_play = 0 -> tipo 1;
         * la tabla de excepciones de mazmorra del original, ids 0x6a/0x6b/
         * 0x6e, no tiene equivalente todavia). Los gates del tipo 1 son los
         * flags de buffer de dialogo 0x89844/0x89840 (loadDialogBuffer
         * @0x5a77c los pone a 1, clearDialogVariable @0x5a008 y loadMap
         * @0x35b6c los limpian) -> g_dlg_open. Con id != -1 en
         * MAP_DATA[mapa * 0x24 + 0x12] y sin BGM sonando (BGM_GetSoundNumber
         * @0x7c168 < 0) -> play(id, 1) @0x68a20. El byte de peticion
         * pendiente 0x89698 no existe aqui: audio_play_bgm es sincrono. */
        if (g_audio && s_bgm_tick > 0)
            s_bgm_tick++;
        if (g_audio && s_bgm_tick > 0x14 && !g_dlg_open && g_dungeon_play == 0) {
            int bgm = (short)MAP_DATA[(int)g_cur_map * 0x24 + 0x12];
            if (bgm != -1 && audio_get_bgm(g_audio) < 0) {
                audio_play_bgm(g_audio, bgm);
                if (g_trace)
                    fprintf(stderr, "play2: BGM %d del mapa %d (tick %d)\n",
                            bgm, g_cur_map, s_bgm_tick);
            }
        }

        /* ---------- render (drawMap @0x33b3c) ---------- */
        memset(vp->px, 0, (size_t)vp->w * vp->h * 4);
        int dx = g_cam.draw_x, dy = g_cam.draw_y;
        int sx, sy, w, h, ddx, ddy;
        if (dx < 0) { ddx = -dx; sx = 0; w = g_ss.render_w + dx; }
        else { ddx = 0; sx = dx; w = g_ss.render_w; if (g_floor->w < dx + w) w += g_floor->w - (dx + w); }
        if (dy < 0) { ddy = -dy; sy = 0; h = g_ss.render_h + dy; }
        else { ddy = 0; sy = dy; h = g_ss.render_h; if (g_floor->h < dy + h) h += g_floor->h - (dy + h); }
        if (w > 0 && h > 0)
            canvas_copy_rect(vp, g_floor, sx, sy, w, h, ddx, ddy);

        /* drawBackScreenEffect @0x679ac via drawBackAllEffect @0x68ed8:
         * fundido de pantalla capa BACK (inactivo con S[0] < 0). */
        screenfx_draw_back(&g_sfx);

        int n_tiles = g_cam.map_w_tiles > 0 ? g_cam.map_w_tiles : 0;
        for (int row = g_cam.draw_row0; row <= g_cam.draw_row1; row++) {
            if (row < 0 || row >= 0x33) continue;
            for (int col = g_cam.draw_col0; col <= g_cam.draw_col1; col++) {
                if (col < 0 || col >= n_tiles) continue;
                int ty = row, tx = col;
                if (tx >= g_m->w || ty >= g_m->h) continue;

                /* ids animados capa3 (fuente 25, portal 48, ...): ops GRP
                 * por frame; ids >= 0x91 = spawns de unidad, no objetos. */
                int oid = g_m->capa3[tx * g_m->h + ty];
                if (oid != 0xffff && map_obj_id_animated(oid)) {
                    int aox, aoy;
                    if (obj_img_get(oid) &&
                        map_obj_anchor(oid, g_objimg_h[oid], &aox, &aoy)) {
                        int osx = tx * 18 + aox - g_cam.draw_x;
                        int osy = ty * 18 + aoy - g_cam.draw_y;
                        g_opn = 0;
                        obj_draw_object(&g_oenv, oid, oid, 0, 0, osx, osy,
                                        op_capture);
                        rasterize_ops(vp);
                    }
                }

            }

            /* Unidades de la fila: pool activo (byte 0xd8) con cPtO(py)==row,
             * ordenadas por py — z-order por Y de drawUnit @0x31991. El grid
             * del board NO alimenta el render: sus celdas son de
             * colision/intercambio y los triggers legitimos del motor
             * (eventGateCheck sub==2 escribe 0x7f) las limpian, lo que hacia
             * desaparecer NPCs al acercarse. */
            int row_ids[MAX_UNITS], row_pys[MAX_UNITS], rn = 0;
            for (int i = 0; i < MAX_UNITS; i++) {
                const unsigned char *u = g_units + (size_t)i * 0x1e0;
                if (!u[0xd8]) continue;
                int py = *(const short *)(u + 0x94);
                if (board_cpto(py) != row) continue;
                int k = rn;
                while (k > 0 && row_pys[k - 1] > py) {
                    row_ids[k] = row_ids[k - 1];
                    row_pys[k] = row_pys[k - 1];
                    k--;
                }
                row_ids[k] = i;
                row_pys[k] = py;
                rn++;
            }
            for (int k = 0; k < rn; k++) {
                int id = row_ids[k];
                int hero_i = -1;
                for (int i = 0; i < N_HEROES; i++)
                    if (g_hero[i].pool_idx == id) { hero_i = i; break; }

                int spx, spy;
                paperdoll_screen_pos(&g_cam, g_upx[id], g_upy[id], &spx, &spy);
                if (hero_i >= 0 && g_hero[hero_i].pd) {
                    Hero *hh = &g_hero[hero_i];
                    int mini = paperdoll_mini_dir(hh->dir);
                    int nf = paperdoll_block_frames(hh->pd, hh->state, mini);
                    if (nf > 0) {
                        int fi = (((UnitStat *)(g_units + (size_t)id * 0x1e0))->frame_ac) % nf;
                        paperdoll_draw_frame(hh->pd, hh->state, mini, fi, vp, spx, spy);
                        /* estela del arma durante el ataque (swing del
                         * lider); frames del atlas de la espada equipada. */
                        if (hh->state == STATE_ATTACK) {
                            const unsigned char *hu =
                                g_units + (size_t)id * 0x1e0;
                            Atlas *est =
                                estela_get((signed char)hu[0xa]);
                            if (est && est->n > 0) {
                                int efi = ((UnitStat *)hu)->frame_ac *
                                          est->n / nf;
                                if (efi >= est->n) efi = est->n - 1;
                                int sw2, sh2;
                                uint8_t *spr =
                                    atlas_sprite(est, efi, &sw2, &sh2);
                                if (spr) {
                                    int ddx = DIRVEC[hh->dir][0];
                                    int ddy = DIRVEC[hh->dir][1];
                                    int ex = spx + ddx * 14 - sw2 / 2;
                                    int ey = spy - 12 + ddy * 14 - sh2 / 2;
                                    if (ddx < 0)
                                        canvas_blit_flip(vp, spr, sw2, sh2,
                                                         ex, ey);
                                    else
                                        canvas_blit(vp, spr, sw2, sh2,
                                                    ex, ey);
                                    free(spr);
                                }
                            }
                        }
                    }
                } else {
                    /* no-heroe (NPC/enemigo): paperdoll desde u[6..0x10]
                     * (setUnitImageNumber @0x69290 real desde addNewUnit).
                     * arch == -1 -> el original no llama loadMyAnim: nada.
                     * Fallo de carga -> rombo (assets ausentes). */
                    const unsigned char *u = g_units + (size_t)id * 0x1e0;
                    Paperdoll *pd = unit_vis_paperdoll(id);
                    if (*(const short *)(u + 4) >= 0 && pd) {
                        /* estado visual por status de unidad (drawUnit
                         * @0x31991 via getMyAnimNumber): 0/0xa idle,
                         * 1/3 caminar, 2 ataque, 4 muerte (el original
                         * elimina la unidad en frame_ac >= 6). */
                        int st = ((const UnitStat *)u)->status_96;
                        int pst = STATE_IDLE;
                        if (st == 1 || st == 3) pst = STATE_WALK;
                        else if (st == 2) pst = STATE_ATTACK;
                        else if (st == 4) pst = STATE_DEATH;
                        int mini = paperdoll_mini_dir(u[0x97]);
                        int nf = paperdoll_block_frames(pd, pst, mini);
                        if (st == 4 && ((const UnitStat *)u)->frame_ac >= 6) {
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
                        } else if (nf > 0)
                            paperdoll_draw_frame(pd, pst, mini,
                                                 ((UnitStat *)u)->frame_ac % nf,
                                                 vp, spx, spy);
                    } else if (*(const short *)(u + 4) >= 0) {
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
        }

        /* placas de nombre (drawNPCName @0x57eb0): NPC con nombre a <80px
         * del lider; caja negra a 0x99 + borde (focused 0x63d2 / 0x5e5e5e)
         * + texto centrado por UiTextList. */
        {
            const unsigned char *u0l = g_units +
                (size_t)g_hero[0].pool_idx * 0x1e0;
            for (int i = 0; i < MAX_UNITS; i++) {
                const unsigned char *u = g_units + (size_t)i * 0x1e0;
                if (!u[0xd8] || i == g_hero[0].pool_idx)
                    continue;
                NpcNamePlate plate;
                if (!npc_name_plate(u, u0l, g_board, 0x33,
                                    g_cam.draw_x, g_cam.draw_y, &plate))
                    continue;
                int pw = plate.text_w + 10;
                int bx = plate.cx - pw / 2, by = plate.y - 9;
                fe_fill_rect(vp, bx, by, pw, 0x12, 0x000000, 0x99);
                fe_draw_box(vp, bx, by, pw, 0x10,
                            plate.focused ? 0x63d2u : 0x5e5e5eu);
                uitext_push(&g_text, plate.name, plate.cx, plate.y - 1, 4,
                            plate.focused ? 0xd1b0ffu : 0xabababu);
            }
        }

        /* boss marker (rombo azul; el visual de boss usa anims de skill aun sin port de sprites) */
        {
            int bpx = g_boss_px - g_cam.draw_x, bpy = g_boss_py - g_cam.draw_y;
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
            if (g_boss.mode_c9 == 4) {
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

        /* HUD jugando (drawWarStat @0x5bfd4, estado 12 de gamePlayingPaint):
         * caja del lider + retrato + barras HP/MP/3a right-aligned desde
         * playing_65 + buffs; el nivel real vive en u+0x90 (drawWarStat lo
         * confirma; u+0x70 era un campo distinto). El texto sale por
         * UiTextList y lo rasteriza fe_draw_uitext tras UpdateTexture. */
        uitext_clear(&g_text);
        {
            const unsigned char *u0h = g_units +
                (size_t)g_hero[0].pool_idx * 0x1e0;
            int hp = *(const int *)(u0h + 0x1c);
            int hpmax = *(const int *)(u0h + 0x20);
            int mp = *(const int *)(u0h + 0x24);
            int mpmax = *(const int *)(u0h + 0x28);
            if (hp < 0) hp = 0;
            if (hp > hpmax) hp = hpmax;
            if (mp < 0) mp = 0;
            if (mp > mpmax) mp = mpmax;
            g_hud_hp = hp; g_hud_hpmax = hpmax;
            g_hud_mp = mp; g_hud_mpmax = mpmax;
            g_hud_lvl = *(const short *)(u0h + 0x90);
            hud_draw_war_stat(vp, u0h, &g_text, frame_no);
        }

        /* minimapa HUD (drawDetailMiniMap @0x4d30c, clip 45x45) y overlay
         * completo con M (drawMiniMap @0x51098 + drawDetailMiniMap2). */
        if (g_mm_ready && g_mm_hud_on && settings_get()->minimap) {
            const unsigned char *u0h = g_units +
                (size_t)g_hero[0].pool_idx * 0x1e0;
            minimap_draw_hud(vp, &g_mm, VIEW_W - 0x30, 3,
                             *(const short *)(u0h + 0x92),
                             *(const short *)(u0h + 0x94),
                             g_m->w * 0x12, g_m->h * 0x12);
        }
        if (g_mm_ready && g_mm_overlay_on) {
            const unsigned char *u0h = g_units +
                (size_t)g_hero[0].pool_idx * 0x1e0;
            char map_name[64];
            const char *mn = strtable_get_map_name(g_cur_map, map_name,
                                                   sizeof map_name);
            minimap_draw_overlay(vp, &g_mm, VIEW_W / 2, VIEW_H / 2, 0,
                                 *(const short *)(u0h + 0x92),
                                 *(const short *)(u0h + 0x94),
                                 u0h[0x97], frame_no,
                                 g_m->w * 0x12, g_m->h * 0x12, mn, &g_text);
        }

        if (debug) {
            for (int ty2 = g_cam.draw_row0; ty2 <= g_cam.draw_row1; ty2++) {
                for (int tx2 = g_cam.draw_col0; tx2 <= g_cam.draw_col1; tx2++) {
                    if (tx2 < 0 || ty2 < 0 || tx2 >= g_m->w || ty2 >= g_m->h) continue;
                    int px0 = tx2 * 18 - g_cam.draw_x, py0 = ty2 * 18 - g_cam.draw_y;
                    if (px0 < 0 || py0 < 0 || px0 + 18 > vp->w || py0 + 18 > vp->h) continue;
                    uint8_t *p = vp->px + ((size_t)(py0 + 17) * vp->w + px0 + 17) * 4;
                    if (g_m->flags[tx2 * g_m->h + ty2] != 0) { p[0]=0xff; p[1]=0x60; p[2]=0x20; p[3]=0xff; }
                    else if (g_board[tx2 * 0x33 + ty2 + 0x472c] != 0xff) { p[0]=0x40; p[1]=0xff; p[2]=0x40; p[3]=0xff; }
                    else { p[0]=0x80; p[1]=0x80; p[2]=0x80; p[3]=0xff; }
                }
            }
        }

        /* overlay del fade (pintor JNI @0x33dd6 -> rect 0x79370): rect
         * negro (latch @0x89484 = 0) con alfa = nivel @0x89488 mientras el
         * flag @0x89480 este activo; el op6 @0x356cc lo anima. */
        if (g_fade_flag && g_fade_level > 0)
            fe_fill_rect(vp, 0, 0, vp->w, vp->h, 0x000000, g_fade_level);

        /* efecto de cutscene (drawCutScene @0x58154, rama del efecto):
         * mientras el op 11 tiene el efecto activo (img_b = sub 0/1),
         * blit de la imagen del pass actual centrada en pantalla. Aproxi
         * macion: el original elige posicion/alpha por pass con jumptable
         * (FUN_000581ae); aqui imagen por indice de pass, alpha completo. */
        if (g_cs_active && (g_cs.img_b == 0 || g_cs.img_b == 1) &&
            g_csfx_n > 0) {
            static int s_fx_last = -1;
            int fx_key = g_cs.id * 10 + g_cs.img_b;
            if (fx_key != s_fx_last) {
                s_fx_last = fx_key;
                fprintf(stderr, "cutscene FX activo (cs=%d img_b=%d pass=%d) en frame %d\n",
                        g_cs.id, g_cs.img_b, g_cs.pass, frame_no);
            }
            int pi = g_cs.pass;
            if (pi < 0) pi = 0;
            if (pi >= g_csfx_n) pi = g_csfx_n - 1;
            const uint8_t *s = g_csfx_img[pi];
            if (s) {
                int iw = g_csfx_w[pi], ih = g_csfx_h[pi];
                int ox = (vp->w - iw) / 2, oy = (vp->h - ih) / 2;
                for (int j = 0; j < ih; j++) {
                    int yy = oy + j;
                    if (yy < 0 || yy >= vp->h) continue;
                    for (int i = 0; i < iw; i++) {
                        int xx = ox + i;
                        if (xx < 0 || xx >= vp->w) continue;
                        const uint8_t *q =
                            s + ((size_t)j * iw + i) * 4;
                        if (q[3] == 0) continue;
                        uint8_t *p =
                            vp->px + ((size_t)yy * vp->w + xx) * 4;
                        p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; p[3] = 0xff;
                    }
                }
            }
        }

        /* dialogo (drawDialog @0x5ac54 + composicion del original segun la
         * referencia visual acordada): SOLO los que tienen dialogHead
         * (checkDialogHeadAndEmoticon @0x5a100; 0 = heroe). HEROE: derecha y
         * anclado ABAJO (nace del borde inferior; la caja le tapa la base).
         * NPC: izquierda y JUSTO ENCIMA de la caja. El retrato se dibuja
         * ANTES de la caja (drawDialog). Placa de nombre sobre la caja con
         * el nombre centrado (CHAR_NAME[speaker*0x39+8] -> strtable via
         * drawNPCName) y texto dentro (drawTextImage). */
        if (g_dlg_open && g_dialog && g_dlg_entry < g_dialog->count) {
            const DialogEntry *e = &g_dialog->entries[g_dlg_entry];
            int hero_spk = e->speaker == 0;
            int box_y = vp->h - 100;
            if (g_dlg_head && g_dlg_head_idx >= 0) {
                int hx = hero_spk ? vp->w - g_dlg_head_w : 0;
                int hy = hero_spk ? (vp->h - g_dlg_head_h)
                                  : (box_y - g_dlg_head_h);
                for (int j = 0; j < g_dlg_head_h; j++) {
                    int yy = hy + j;
                    if (yy < 0 || yy >= vp->h) continue;
                    for (int i = 0; i < g_dlg_head_w; i++) {
                        int xx = hx + i;
                        if (xx < 0 || xx >= vp->w) continue;
                        const uint8_t *s =
                            g_dlg_head + ((size_t)j * g_dlg_head_w + i) * 4;
                        if (s[3] == 0) continue;
                        uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
                        int ea = s[3];
                        p[0] = (uint8_t)((p[0] * (255 - ea) + s[0] * ea) / 255);
                        p[1] = (uint8_t)((p[1] * (255 - ea) + s[1] * ea) / 255);
                        p[2] = (uint8_t)((p[2] * (255 - ea) + s[2] * ea) / 255);
                        p[3] = 0xff;
                    }
                }
            }
            /* caja (drawGameUIDialogueBox @0x718ac): panel propio funcional
             * mientras no se porte el 9-slice real del original. */
            fe_fill_rect(vp, 0, box_y, vp->w, 100, 0x0c0c1a, 0xe0);
            fe_fill_rect(vp, 0, box_y, vp->w, 2, 0x5a5a9c, 0xff);
            fe_fill_rect(vp, 0, vp->h - 2, vp->w, 2, 0x242448, 0xff);
            fe_draw_box(vp, 0, box_y, vp->w, 100, 0x3a3a6cu);
            const char *nm = dlg_speaker_name(e->speaker);
            if (nm && *nm) {
                int pw = (int)strlen(nm) * 6 + 10;
                int px = hero_spk ? vp->w - pw : 0;
                int py = box_y - 18;
                fe_fill_rect(vp, px, py, pw, 0x12, 0x000000, 0x99);
                fe_draw_box(vp, px, py, pw, 0x10, 0x63d2u);
                uitext_push(&g_text, nm, px + pw / 2, py + 4, 4, 0xd1b0ffu);
            }
            for (int l = 0; l < g_dlg_lines; l++)
                uitext_push(&g_text, g_dlg_wrapped[l], 18,
                            box_y + 14 + l * 22, 0, 0xffffffffu);
        }

        /* drawFrontScreenEffect @0x67a04 via paintGame2 @0x32ec4: fundido
         * de pantalla capa FRONT, ultima pintura del canvas de juego. */
        screenfx_draw_front(&g_sfx);

        if (!headless) UpdateTexture(screen_tex, vp->px);

        /* BGM (streaming) + pausa mientras hay dialogo abierto. */
        audio_update(g_audio);
        audio_set_paused(g_audio, g_dlg_open);

        if (!headless) {
        BeginDrawing();
        ClearBackground((Color){24, 24, 28, 255});
        DrawTexturePro(screen_tex,
                       (Rectangle){0, 0, vp->w, vp->h},
                       (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()},
                       (Vector2){0, 0}, 0.0f, WHITE);

        /* FALLO #3: el texto del HUD (nombre + Lv de drawWarStat @0x5bfd4,
         * placa de NPC, overlay M) vive en la UiTextList; rasterizarlo en la
         * capa de ventana como en las pantallas de menu (sustitucion
         * documentada de la fuente de sistema). */
        fe_draw_uitext(&g_text, vp);

        /* FALLO #2: el original no dibuja nada de esto (HUD real = drawWarStat
         * en canvas + UiTextList). Solo visible con F1 (debug). */
        if (debug) {
        DrawFPS(8, 6);
        DrawText(TextFormat("Lv %d  HP %d/%d  MP %d/%d",
                            g_hud_lvl, g_hud_hp, g_hud_hpmax,
                            g_hud_mp, g_hud_mpmax),
                 16, 12, 16, (Color){255, 255, 255, 255});
        char hud[160];
        (void)g_obj_ops;
        (void)g_demo_items;
        snprintf(hud, sizeof hud,
                 "mapa 0  cam=(%d,%d)  fase boss=%d hp=%d/%d  pool: %d enemigos",
                 g_cam.draw_x, g_cam.draw_y, boss_phase_of(g_boss.hp, g_boss.hp_max),
                 g_boss.hp, g_boss.hp_max, (signed char)g_unit_counts[1]);
        DrawText(hud, 8, GetScreenHeight() - 66, 18, (Color){255, 230, 120, 255});
        DrawText(g_item_msg, 8, GetScreenHeight() - 44, 18, (Color){140, 220, 255, 255});
        DrawText(g_combat_msg, 8, GetScreenHeight() - 44 + 22, 18, (Color){255, 160, 140, 255});
        DrawText(TextFormat("objdraw ops: %d  frame %d", g_obj_ops, frame_no),
                 8, 26, 15, (Color){170, 170, 170, 255});
        DrawText("movimiento = teclas mapeadas | E dialogo | I items | R resetstat | Q boss | K muerte | H shake | M minimapa | F1 debug | ESC salir",
                 8, GetScreenHeight() - 88, 15, (Color){170, 170, 170, 255});
        }

        EndDrawing();
        }

        if (!headless && shot_path && frame_no >= shot_frames) {
            TakeScreenshot(shot_path);
            break;
        }
    }

    for (int i = 0; i < N_HEROES; i++)
        if (g_hero[i].pd) paperdoll_free(g_hero[i].pd);
    hud_free();
    free(g_dlg_head);
    if (g_mm_ready) minimap_free(&g_mm);
    settings_save();   /* saveOption: persistir al salir (tambien al back) */
    if (g_audio) audio_free(g_audio);
    for (int i = 0; i < 3; i++)
        if (sel_pd[i]) paperdoll_free(sel_pd[i]);
    selecthero_free(g_select);
    if (g_dialog) dialog_free(g_dialog);
    for (int i = 0; i < 0x91; i++)
        free(g_objimg[i]);
    canvas_free(vp);
    if (!headless) UnloadTexture(screen_tex);
    if (!headless) CloseWindow();
    free(g_board);
    map_free(g_m);
    canvas_free(g_floor);
    return 0;
}

static void hook_spawn_monster(void *unit, int event, int count)
{
    unitpool_spawn_monster(&g_pool, unit, event, count);
}
