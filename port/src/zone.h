/* zone.h — subsistema de Zonas: transito entre mapas (teleport/warp-gate),
 * setGameStatusGamePlaying y la maquina de recarga del loader.
 *
 * Contrato: docs/contract_map.md §7 (addrs ELF; Ghidra = ELF + 0x10000).
 *   zone_cotp / cPtO      @0x60d04 / 0x60d10  (celda <-> pixel centro)
 *   setGameStatusGamePlaying @0x4a8c4
 *   updateGamePlaying (case modo 0 = loader) @0x55718
 *     - switch de modo: cmp #6 bhi -> epilogo @0x55df4; tabla u16 @0x55734
 *       (base = bl+4): modo 0 -> 0x55742 (maquina de paso), modo 1 -> 0x55b4a
 *       (playing), modo 2 -> 0x55cfc, modos 3/4 -> 0x55df4, modo 5 -> 0x55bec,
 *       modo 6 -> 0x55d9e. Solo el modo 0 vive en este modulo.
 *     - switch de paso: (s8)paso - 1, tabla u16 @0x5575a, casos 1..8:
 *         paso 1 @0x5576a, 2 @0x557ae, 3 @0x557c8, 4 @0x557d8, 5 @0x557e4,
 *         6 @0x557fe, 7 @0x5580e, 8 @0x559cc; cola comun @0x55b40 (paso++ u8,
 *         un paso por frame; con paso-1 > 7 solo incrementa).
 *   teleport (accion 11 de runResult) @0x2639a..0x26462
 *   warp-gate (case 7, C==0x11) @0x26adc..0x26b1e
 *
 * Estado global del motor (targets GOT verificados word a word):
 *   0x110efe currentFieldMap s16 (slot 0x79324)
 *   0x110efc nextFieldMap    s16 (slot 0x79328)
 *   0x10674c paso loader     u8  (slot 0x793d8)
 *   0x110f01 modo de updateGamePlaying u8 (slot 0x79374; 0=loader 1=playing)
 *   0x10670c tick de campo   s32 (slot 0x79458; reset a 0 en los pasos 1..6)
 *   0x10fdcd tmpElement      u8  (slot 0x79520)
 *   0x116508 mega-struct board+eventos (slot 0x79420; en el port, el board)
 *   0x11181c puntero a la unidad lider (slot 0x79318; byte 0 = id del pool,
 *            +0x92/+0x94 px/py)
 *   0xbe2d6  MAP_DATA, records de 0x24 (slot 0x79508)
 *   0x10feec array de granadas (slot 0x799ac; resetGrenade pone +0 y +0x24 a 0)
 *   0x110f02 flag de granada (slot 0x79364; resetGrenade lo pone a 0)
 *   0x11018c byte can-use-skill por mapa (slot 0x79afc; setCanUseSkillMap)
 *
 * Las llamadas al motor son hooks (NULL = no-op, como el binario con el
 * motor a cero); el driver de golden las loguea como letras.
 */
#ifndef ZONE_H
#define ZONE_H

struct ZoneEnv;

typedef struct {
    /* --- maquina de recarga (pasos 1..8) --- */
    void (*clear_all_ui_effects)(struct ZoneEnv *z);            /* bl 0x4b4b4 */
    int (*get_game_ready_status)(struct ZoneEnv *z);            /* bl 0x479f0 */
    void (*set_new_unit_and_item)(struct ZoneEnv *z);           /* bl 0x4d76c */
    void (*load_data)(struct ZoneEnv *z, int arg);              /* bl 0x4d9b0; arg = (s8)*load_data_arg (0x10edf1) */
    void (*free_object)(struct ZoneEnv *z);                     /* bl 0x47330 */
    void (*clear_drop_item)(struct ZoneEnv *z);                 /* bl 0x4e038 */
    void (*clear_field_all_unit)(struct ZoneEnv *z, int flag);  /* bl 0x47a54 */
    void (*clear_map_tile)(struct ZoneEnv *z, void *board);     /* bl 0x23300 */
    void (*load_map)(struct ZoneEnv *z, void *board, int map_id, int flag); /* bl 0x25b6c (next, 1) */
    void (*load_tile)(struct ZoneEnv *z, void *board);          /* bl 0x23358 */
    void (*load_game_playing_imgs)(struct ZoneEnv *z);          /* bl 0x606a0 */
    void (*load_object)(struct ZoneEnv *z, void *board);        /* bl 0x472a4 */
    void (*event_gate_check)(struct ZoneEnv *z, void *board);   /* bl 0x24658 */
    void (*load_field_enemy)(struct ZoneEnv *z, void *board);   /* bl 0x47ab8 */
    void (*set_all_unit_position)(struct ZoneEnv *z, void *board); /* bl 0x474a0 */
    void (*set_camera)(struct ZoneEnv *z, void *board, int a, int b, int c, int side); /* bl 0x23fe4 (2, -1, 3, (s8)**(0x79318)) */
    void (*update_camera)(struct ZoneEnv *z, void *board);      /* bl 0x24098 */
    void (*on_cur_zero)(struct ZoneEnv *z);                     /* bl 0x65f80 con cur==0 (nombre INDEX "shopItemSet", dudoso) */
    int (*get_random)(struct ZoneEnv *z, int n);                /* bl 0x6baf4 */
    void (*put_event)(struct ZoneEnv *z, int p1, int p2, int p3, int p4); /* bl 0x245dc */
    int (*check_have_event)(struct ZoneEnv *z);                 /* bl 0x24640 */
    void (*run_event)(struct ZoneEnv *z);                       /* bl 0x276e0 */
    void (*quest_emoticon_check)(struct ZoneEnv *z, void *ctx); /* bl 0x24e74 (ctx = mega/event env) */
    void (*create_detail_mini_map)(struct ZoneEnv *z, int flag);/* bl 0x394e0 (1 y 0) */
    void (*dialog_table_init)(struct ZoneEnv *z, int off);      /* bl 0x4bf24 (cur*0x31 + *(0x7986c) = 0xbad9f) */
    void (*fn_6aeb4)(struct ZoneEnv *z);                        /* bl 0x5aeb4 */
    void (*check_more_field_spawn)(struct ZoneEnv *z);          /* bl 0x55204 (INDEX 0x65204) */
    void (*case7_party)(struct ZoneEnv *z);                     /* loop 0x558ea..0x55978: recoloca/dropea la party */
    void (*check_auto_loot_item)(struct ZoneEnv *z);            /* bl 0x4f070 (INDEX 0x5f070 checkAutoLootItem) */
    int (*fn_49f5c)(struct ZoneEnv *z);                         /* bl 0x49f5c; !=0 -> putNewAlert(1, 0x15) */
    void (*put_new_alert)(struct ZoneEnv *z, int a, int b);     /* bl 0x4b350 */
    unsigned char *(*fn_50d90)(struct ZoneEnv *z);              /* bl 0x50d90; devuelve byte de intro (se llama 2 veces) */
    void (*set_game_play_status)(struct ZoneEnv *z, int v);     /* bl 0x22850 (setGamePlayStatus) */
    void (*start_event_play_time)(struct ZoneEnv *z, int t);    /* bl 0x261a8 (0x708 / 0x4b0) */
    int (*fn_46df8)(struct ZoneEnv *z, int unit, int flag);     /* bl 0x46df8 (MAP_DATA[cur].+6, 1) */
    void (*fn_1ad7c)(struct ZoneEnv *z, int r1, int r2, int r3);/* blx 0x1ad7c (str 0x771d4, s16 0x110a1a, s16 0x110a18, (s8)ret) */
    void (*drop_unit)(struct ZoneEnv *z, void *board, int tx, int ty, int uid, int flag); /* bl 0x238cc */
    void (*fn_58df0)(struct ZoneEnv *z, int a, int b);          /* bl 0x58df0 (ret_46df8, 0xa) */
    int (*fn_34614)(struct ZoneEnv *z);                         /* bl 0x34614 */
    void (*fn_4cfb8)(struct ZoneEnv *z, int arg);               /* bl 0x4cfb8 ((s8)*p_b875c) */
    void (*fn_494b4)(struct ZoneEnv *z);                        /* bl 0x494b4 */
    void (*fn_58a20)(struct ZoneEnv *z, int a, int b);          /* bl 0x58a20 (0x1b, b_106738) y case 5/0xb */
    void (*fn_48ff8)(struct ZoneEnv *z, int a, int b);          /* bl 0x48ff8 (str 0x7689b, 0xaaaaaa) */

    /* --- setGameStatusGamePlaying @0x4a8c4 --- */
    void (*bgm_stop_music)(struct ZoneEnv *z);                  /* bl 0x6c124 (0x7c124 BGM_StopMusic) */
    void (*stop)(struct ZoneEnv *z);                            /* bl 0x68b48 (INDEX stop) */
    void (*gl_set_font_type)(struct ZoneEnv *z);                /* bl 0x6c278 (0x7c278 GL_SetFontType) */
    void (*fn_4a77c)(struct ZoneEnv *z);                        /* bl 0x4a77c (case 2) */
    void (*set_game_ready_status)(struct ZoneEnv *z, int v);    /* bl 0x479e0 (0x579e0 setGameReadyStatus) */
    void (*fn_70280)(struct ZoneEnv *z, int which, int str_id); /* bl 0x60280 x2 (case 0xb: strs 0x76fcc/0x76fe1) */
    void (*on_status_default)(struct ZoneEnv *z, int p);        /* cases 3/4/6..9: solo stores */

    /* --- despachos no portados --- */
    void (*on_mode)(struct ZoneEnv *z, int mode);               /* modos 1..6 de updateGamePlaying (0x55b4a+) */

    /* --- acceso a la unidad lider (pool crudo, stride 0x1e0) --- */
    int (*unit_id)(void *unit);                                 /* ldrb [unit] (byte 0 = id del pool) */
    void (*unit_get_pos)(void *unit, int *px, int *py);         /* ldrsh +0x92/+0x94 */
    void (*unit_set_pos)(void *unit, int px, int py);           /* strh +0x92/+0x94 */
    void (*remove_unit_position)(struct ZoneEnv *z, void *board, int tx, int ty, int uid); /* bl 0x23598 */
} ZoneHooks;

typedef struct ZoneEnv {
    /* estado (globales del motor) */
    short *cur;                          /* 0x110efe (slot 0x79324) */
    short *next;                         /* 0x110efc (slot 0x79328) */
    unsigned char *paso;                 /* 0x10674c (slot 0x793d8) */
    unsigned char *mode;                 /* 0x110f01 (slot 0x79374; setGameStatusGamePlaying escribe) */
    int *tick;                           /* 0x10670c (slot 0x79458) */
    unsigned char *tmp_element;          /* 0x10fdcd (slot 0x79520) */
    const short *map_data;               /* 0xbe2d6 (slot 0x79508); record = map_data + id*0x24 */
    void *board;                         /* *(0x79420) = 0x116508 (mega-struct del motor) */
    void *const *leader_ref;             /* *(0x79318) = 0x11181c -> unidad lider */
    const signed char *load_data_arg;    /* 0x10edf1 (slot 0x7925c) */
    const signed char *cam_side;         /* *(0x79318) -> byte leido por setCamera (id del lider) */

    /* stores exactos de setGameStatusGamePlaying */
    unsigned char *status_aux;           /* 0x110f00 (slot 0x79378): r3 del pre-switch */
    unsigned char *b_74b;                /* 0x10674b (slot 0x793dc): case 0 escribe 8 */
    unsigned char *b_74a;                /* 0x10674a (slot 0x793e0): case 1 escribe 0 */
    unsigned char *b_11f05;              /* 0x110f05 (slot 0x79368): case 1 escribe 8 */
    int *w_11c3fc;                       /* 0x11c3fc: case 0 escribe -1 */
    unsigned char *b_10fb20;             /* 0x10fb20: case 0 = getRandom(0x42) */
    int *w_11c41c;                       /* 0x11c41c: case 1 y paso 7 escriben 1 */
    unsigned char *b_10fddc;             /* 0x10fddc (slot 0x796d0): case 1 y paso 7 escriben 0 */
    const int *p_10fdc8;                 /* 0x10fdc8 (slot 0x79a0c): case 0xa con ==3 -> status 1 */
    int *p_110a34;                       /* 0x110a34 (slot 0x79394): case 5 escribe 0x1e */
    int *p_case_b;                       /* *(0x79a50): case 0xb/0xc escriben 0 */
    unsigned char *p_case_c;             /* *(0x79a4c): case 0xc escribe 0 */
    unsigned char *b_10fdcc;             /* 0x10fdcc (slot 0x79b0c): case 0xc escribe 0 */

    /* stores exactos del paso 7 */
    short *s_10698c;                     /* 0x10698c (slot 0x79488): -1 */
    unsigned char *b_10fee0;             /* 0x10fee0 (slot 0x7931c): 0xff */
    unsigned char *b_106731;             /* 0x106731 (slot 0x799dc): 0xff */

    /* presupuesto de frames del paso 8 */
    unsigned int *frame_budget;          /* 0x7d01c (slot 0x798c8): 0x3840 / 0x4650 */
    const unsigned char *budget_alt;     /* 0x1062e8 (slot 0x79308): !=0 -> 0x4650 */

    /* bloque de spawn del paso 8 (0x55a3e..0x55ae2) */
    short *p_110a16;                     /* REWIRE u264: 0x110a16 pigMapStatus (GOT 0x7953c): 1 -> 2, ==2 habilita */
    const short *p_110a1c;               /* 0x110a1c (slot 0x798cc): == cur */
    const unsigned char *p_110a12;       /* 0x110a12 (slot 0x798d8): == 0 */
    const short *p_110a1a;               /* 0x110a1a (slot 0x798d0): tx del dropUnit */
    const short *p_110a18;               /* 0x110a18 (slot 0x798d4): ty del dropUnit */

    /* bloque final del paso 8 (0x55ae4..0x55b3e) */
    const unsigned char *p_106739;       /* 0x106739 (slot 0x79358): gate 1 */
    unsigned char *p_106738;             /* 0x106738 (slot 0x793e4): gate 2, arg de fn_58a20, 0 al final */
    const int *p_110f03;                 /* 0x110f03 (slot 0x79b1c): lado A de la diferencia */
    int *p_106734;                       /* 0x106734 (slot 0x79bc0): lado B y copia final */
    const signed char *p_b875c;          /* 0xb875c (.rodata, 0x75 en el fichero): arg de fn_4cfb8 */

    /* warp-gate (0x106980..0x106986, slots 0x7957c/0x79580/0x79584/0x79588) */
    unsigned char *warp_gate;
    const short *warp_map;
    const short *warp_px;
    const short *warp_py;

    /* resetGrenade @0x4b9d8 y setCanUseSkillMap @0x4f3e0 */
    unsigned char *grenade_arr;          /* *(0x799ac) = 0x10feec; A[0] y A[0x24] */
    unsigned char *grenade_flag;         /* *(0x79364) = 0x110f02 */
    unsigned char *can_use_skill;        /* *(0x79afc) = 0x11018c */

    ZoneHooks hooks;
} ZoneEnv;

/* cOtP @0x60d04: celda -> pixel centro. */
int zone_cotp(int v);

/* cPtO @0x60d10: pixel -> celda (division C, trunca a 0 como el asm). */
int zone_cpto(int v);

/* setGameStatusGamePlaying @0x4a8c4: r3 = (modo!=0 && modo!=2) ? modo
 * : *status_aux; switch (p): 0 -> loader (modo 0, b_74b=8, paso=0,
 * BGM_StopMusic, stop, *w_11c3fc=-1, *b_10fb20=getRandom(0x42),
 * setGameReadyStatus(2)); 1 -> jugar (modo 1, b_11f05=8, b_74a=0,
 * *w_11c41c=1, *b_10fddc=0, GL_SetFontType); 2 -> dialogo (modo 2, fn_4a77c);
 * 0xa con *p_10fdc8==3 -> cae al caso 1 (@0x4a8e0 movs r5,#1); 0xa -> modo 0xa;
 * 5 -> modo 5, *p_case_b?(0x110a34)=0x1e, fn_58a20(0xc,0); 0xb -> modo 0xb,
 * *p_case_b=0, fn_70280 x2, fn_58a20(9,1); 0xc -> modo 0xc, *b?(0x10fdcc)=0,
 * *p_case_c=0, *p_case_b=0; default (3/4/6..9) -> modo = p. Todos los casos
 * escriben *status_aux = r3. */
void zone_set_game_status(ZoneEnv *z, int p);

/* updateGamePlaying modo 0 @0x55718: un paso de la maquina de recarga por
 * llamada (un paso por frame). Si modo > 6 no hace nada; modos 1..6 -> hook
 * on_mode; modo 0 ejecuta el caso paso y SIEMPRE la cola @0x55b40 (paso++). */
void zone_step(ZoneEnv *z);

/* Accion 11 de runResult @0x2639a..0x26462 (C==0 garantizado por el
 * dispatcher; C!=0 ya corto en event.c):
 *   *next = (s16)map_id;                         @0x263a8..0x263b6
 *   removeUnitPosition(board, cPtO(px), cPtO(py), (s8)*lider);   @0x23598
 *   lider.px = cOtP(tile_x); lider.py = cOtP(tile_y);            @0x60d04
 *   si *cur == *next: dropUnit(board, cPtO(px), cPtO(py), id, 0) y status 1;
 *   si no: status 0 (maquina de recarga).        @0x4a8c4
 * El bl 0x27582 final es la cola del loop de runResult (continue). */
void zone_teleport(ZoneEnv *z, int map_id, int tile_x, int tile_y);

/* Case 7 (C==0x11) @0x26adc..0x26b1e: con *warp_gate == 0 no hace nada
 * (bl 0x27582 = continue); si no: *next = *warp_map, lider.px = *warp_px,
 * lider.py = *warp_py (pixeles directos, sin cOtP), *warp_gate = 0,
 * setGamePlayStatus(2) y setGameStatusGamePlaying(0). */
void zone_warp_gate(ZoneEnv *z);

/* resetGrenade @0x4b9d8: A = *(0x799ac); A[0] = 0 (strb @0x4b9e4);
 * A[0x24] = 0 (adds r3,#5 + strb [r3,#0x1f] @0x4b9e6..e8);
 * setUnitStatus(**(0x79318), 0) (bl 0x58df0 @0x4b9f2; status 0 no
 * desreferencia UnitStatusEnv); *(0x79364) = 0 (strb @0x4b9fc). */
void zone_reset_grenade(ZoneEnv *z);

/* setCanUseSkillMap @0x4f3e0: devuelve 1 si map_id es 0x5c/0x2b/0x44/0x18
 * (0x4f3e6..f8) o 0x6e, o (unsigned)(map_id - 0xdd) <= 6 (0x4f400..06);
 * si no, record = *(0x79508) + map_id*0x24: si (s16)+2 < 0 && (s16)+4 < 0
 * && (s16)+6 < 0 (ldrsh @0x4f414..2c) -> 0, si no 1. Escribe el byte en
 * *(0x79afc) (strb @0x4f432). */
void zone_set_can_use_skill_map(ZoneEnv *z, int map_id);

/* ---- u285: initDefenseMode -------------------------------------------- */

/* Globals del modo defensa (todas .bss en el original; inyectadas). */
typedef struct ZoneDefenseGlobals {
    short *wave_spawn_count;   /* 0x10fdc2 (GOT 0x79b94) */
    short *wave_spawn_index;   /* 0x10fdc0 (GOT 0x79a80) */
    short *wave_level;         /* 0x10fdbe (GOT 0x79b98) */
    short *b4_map_number;      /* 0x10fdb8 (GOT 0x79530) */
    short *b4_hero_x;          /* 0x10fdb6 (GOT 0x79534) */
    short *b4_hero_y;          /* 0x10fdb4 (GOT 0x79538) */
    short *wave_spawn_total;   /* 0x10fdba (GOT 0x79a84) */
    const short *current_field_map;              /* 0x110efe */
    const unsigned char *crystal_dungeon_number; /* 0x110a1e, byte */
    const unsigned char *hero; /* *(unitIndex 0x11181c) */
} ZoneDefenseGlobals;

/* initDefenseMode @0x53b04 (contract_loop §4, u252; asm re-verificado
 * con capstone en u285; sin bl, todo pool): waveSpawnCount/Index = 0,
 * waveLevel = 1; b4MapNumber = (s16)currentFieldMap; b4HeroX/Y =
 * (s16)hero[+0x92]/[+0x94]; key = (s8)*crystalDungeonNumber - 10;
 * scan DEFENSE_WAVE_DATA 0xb94e0 (350 x 0xe, inyectada): por record
 * key=(s16)[+0], val=(s16)[+2]; se queda con el ULTIMO val != -1
 * matcheando key; waveSpawnTotalNumbers = val + 1. */
void zone_init_defense_mode(const unsigned char *wave_data,
                            ZoneDefenseGlobals *g);

/* ---- u286: freeGamePlayingImgs ---------------------------------------- */

/* Hooks de los loaders que freeGamePlayingImgs invoca (dynsym:
 * 0x603cc loadPlayingImgs, 0x6048c loadCombatEffectImgs, 0x60504
 * loadEmoticonImgs, 0x6057c loadItemIconImgs, 0x605f4
 * loadSkillIconImgs; sin port aún). log 1..5 = orden de llamada. */
typedef struct ZoneLoadImgsEnv {
    void (*load_playing_imgs)(void);
    void (*load_combat_effect_imgs)(void);
    void (*load_emoticon_imgs)(void);
    void (*load_item_icon_imgs)(void);
    void (*load_skill_icon_imgs)(void);
    unsigned char log[8];
    int log_n;
} ZoneLoadImgsEnv;

/* freeGamePlayingImgs @0x606b8 (asm re-verificado con capstone y
 * dynsym en u286; CORRECCION contract_loop §3: NO llama a los free* —
 * llama a los 5 LOAD en orden fijo + pop, sin freeTmpImgs). El nombre
 * dynsym es engañoso: es un (re)cargador. */
void zone_free_game_playing_imgs(ZoneLoadImgsEnv *env);

/* u306: loadGamePlayingImgs @ELF 0x606a0..0x606b6 (0x18 B, Thumb,
 * capstone): GEMEA de freeGamePlayingImgs 0x606b8 — push {r3,lr} + los
 * MISMOS 5 bl a los LOAD en el MISMO orden (0x603cc playing @0x606a2,
 * 0x6048c combatEffect @0x606a6, 0x60504 emoticon @0x606aa, 0x6057c
 * itemIcon @0x606ae, 0x605f4 skillIcon @0x606b2) + pop {r3,pc}. Mismo
 * env y semantica que zone_free_game_playing_imgs. */
void zone_load_game_playing_imgs(ZoneLoadImgsEnv *env);

/* ---- u287: familia free*Imgs (5 funciones) ---------------------------- */

/* Env del destroy (GL_DestroyTexture 0x6cc84) + log de ids destruidos
 * en orden (para el golden). NULL en el hook = solo log. */
typedef struct ZoneFreeImgsEnv {
    void (*destroy_texture)(unsigned int tex);
    unsigned int log[96];
    int log_n;
} ZoneFreeImgsEnv;

/* freePlayingImgs @0x60454 (asm re-verificado capstone u286-u287):
 * scan de 0x128/4 = 74 slots word de gamePlayingImg 0x11c670 (GOT
 * 0x792d4); slot != 0 -> GL_DestroyTexture + slot = 0; luego
 * *(GOT 0x79458) = 0 (contador 0x10670c, compartido por las 5). */
void zone_free_playing_imgs(unsigned int *slots, unsigned int *counter,
                            ZoneFreeImgsEnv *env);

/* freeCombatEffectImgs @0x604d0: 17 slots (0x44/4) de 0x11c62c. */
void zone_free_combat_effect_imgs(unsigned int *slots,
                                  unsigned int *counter,
                                  ZoneFreeImgsEnv *env);

/* freeItemIconImgs @0x605c0: 7 slots (0x1c/4) de itemIconImg 0x11c5ec
 * (contract_save §5). */
void zone_free_item_icon_imgs(unsigned int *slots, unsigned int *counter,
                              ZoneFreeImgsEnv *env);

/* freeSkillIconImgs @0x60638: 3 slots (0xc/4). */
void zone_free_skill_icon_imgs(unsigned int *slots, unsigned int *counter,
                               ZoneFreeImgsEnv *env);

/* freeTmpImgs @0x6066c: 5 slots (0x14/4). */
void zone_free_tmp_imgs(unsigned int *slots, unsigned int *counter,
                        ZoneFreeImgsEnv *env);

/* u308: freeCutSceneImage @0x471d8..0x47202 (0x34 B, capstone): scan de
 * cutSceneImage 0x110008 (dynsym, 24 B = 6 slots word, GOT 0x79994);
 * slot != 0 -> GL_DestroyTexture @0x6cc84 + slot = 0; luego
 * *(GOT 0x79458) = 0 (tick 0x10670c, compartido con la familia u287). */
void zone_free_cutscene_imgs(unsigned int *slots, unsigned int *counter,
                             ZoneFreeImgsEnv *env);

/* ---- u288: familia load*Imgs (5 funciones) ---------------------------- */

/* Env de los loaders (createImage 0x60280 + buffer 0x10675c +
 * device byte 0x106978 inyectados). names/log_n los rellena el hook
 * create_image del golden (orden de carga). */
typedef struct ZoneLoadImgEnv {
    int (*create_image)(unsigned int *slot, const char *name);
    void (*reset_joy_pad)(void);  /* 0x4fb5c resetJoyPadTouchdata4iPad,
                                   * solo loadPlayingImgs @0x60430 */
    const unsigned char *device_byte; /* 0x106978 */
    char *name_buf;                   /* 0x10675c */
    char names[80][52];
    int log_n;
} ZoneLoadImgEnv;

/* loadPlayingImgs @0x603cc (asm re-verificado capstone u288;
 * contract_map §6.6): loop i 0..0x49 (74); slot == 0 -> sprintf(buf,
 * fmt, i) + createImage(&slot, buf). fmt general
 * res/img/playing/playing_%d.png; para i == 0x49/0x46 depende de
 * *device_byte: 1 -> playing_%dK.png, 2 -> playing_%dJ.png, otro ->
 * general. Cola: bl resetJoyPadTouchdata4iPad @0x60430. */
void zone_load_playing_imgs(unsigned int *slots, ZoneLoadImgEnv *env);

/* loadCombatEffectImgs @0x6048c: 17 slots (i 0..0x10),
 * res/img/effects/effects_%d.png. */
void zone_load_combat_effect_imgs(unsigned int *slots, ZoneLoadImgEnv *env);

/* loadEmoticonImgs @0x60504: 9 slots (i 0..8),
 * res/img/emot/emot_%d.png. */
void zone_load_emoticon_imgs(unsigned int *slots, ZoneLoadImgEnv *env);

/* loadItemIconImgs @0x6057c (contract_save §5): 7 slots (i 0..6),
 * res/img/itemicon/itemicon_%d.png. */
void zone_load_item_icon_imgs(unsigned int *slots, ZoneLoadImgEnv *env);

/* loadSkillIconImgs @0x605f4: 3 slots (i 0..2),
 * res/img/skillicon/skillicon_%d.png. */
void zone_load_skill_icon_imgs(unsigned int *slots, ZoneLoadImgEnv *env);

/* ---- u305: releaseAllEffectObjects + clearAllUiEffects ---------------- */

/* Env del pool de efectos para zone_release_all_effect_objects (los 4
 * slots GOT de la seccion .data del motor): effect_recs = *(GOT 0x79d8c)
 * -> 0x130a84 (m_stEffectObject, 32 records de 0x2c, campo +8 = -1
 * libre); effect_ptr_tab = *(GOT 0x79d90) -> 0x130a04 (m_pstEffect, 32
 * dwords); effect_count = *(GOT 0x79d94) -> 0x130a00
 * (m_nCurrentEffectCount); effect_sort_flag = *(GOT 0x79d98) -> 0x1309fe
 * (m_bCallSortEffect, byte). */
typedef struct ZoneEffectPoolEnv {
    unsigned int *effect_recs;
    unsigned int *effect_ptr_tab;
    int *effect_count;
    unsigned char *effect_sort_flag;
} ZoneEffectPoolEnv;

/* releaseAllEffectObjects @ELF 0x66b80..0x66bb8 (Thumb, verificado con
 * capstone en u305; contract_combate §18.3): reset del pool de efectos.
 * Bucle @0x66b92-a6 (r4 = 0xb0<<3 = 0x580, paso 0x2c, 32 records):
 * record[+8] = -1 (movs r6,#1; rsbs r6,r6,#0; str r6,[r0,#8] @0x66b94/
 * 66b9e con r0 = off + *(GOT 0x79d8c)) y *tab++ = 0 (stm r3!,{r5} con
 * r5 = 0 @0x66b96/66ba0, tab = *(GOT 0x79d90)); cola: *count = 0 (str
 * r0,[r3] @0x66bae, count = *(GOT 0x79d94)) y *sort_flag = 0 (strb
 * @0x66bb6, flag = *(GOT 0x79d98)). Espejo exacto de
 * releaseAllSkillObjects 0x6b928 (skill.c, u168). */
void zone_release_all_effect_objects(const ZoneEffectPoolEnv *env);

/* Env de clearAllUiEffects: hooks de los 5 callees (patron u286;
 * init_damage_print = 0x46b80 REAL hud_init_damage_print, clear_missile
 * = 0x4b494 REAL skill_clear_missile, set_shake = 0x48124 hook del
 * CombatEnv (real no portada como fn), release_all_skill_objects =
 * 0x6b928 REAL skill_release_all_objects; releaseAllEffectObjects
 * 0x66b80 se llama REAL via zone_release_all_effect_objects con el
 * pool). log 1..5 = orden de llamada. */
typedef struct ZoneClearUiEnv {
    void (*init_damage_print)(void);
    void (*clear_missile)(void);
    void (*set_shake)(void *ud, int a, int b);
    void *shake_ud;
    void (*release_all_skill_objects)(void);
    ZoneEffectPoolEnv pool;
    unsigned char log[8];
    int log_n;
} ZoneClearUiEnv;

/* clearAllUiEffects @ELF 0x4b4b4..0x4b4ce (0x1c B, Thumb, verificado
 * con capstone en u305): push {r3,lr} + 5 bl en orden fijo:
 * initDamagePrint 0x46b80 @0x4b4b6, clearMissile 0x4b494 @0x4b4ba,
 * setShake 0x48124 con (0, 0) @0x4b4be-c2 (movs r0,#0; adds r1,r0),
 * releaseAllEffectObjects 0x66b80 @0x4b4c6, releaseAllSkillObjects
 * 0x6b928 @0x4b4ca + pop {r3,pc}. Sin pool, sin GOT propia. Caller en
 * el motor: zone_step (hook z->hooks.clear_all_ui_effects, zone.h:44;
 * rayapp lo deja NULL). */
void zone_clear_all_ui_effects(ZoneClearUiEnv *env);

/* ---- u-BM5.67: checkNewFreePowerDungeon @0x49f5c ---------------------- */

/* Env del ticket de dungeon gratis. Globals del asm: obj.currentTime
 * @0x10fff0 (3 ints, fuente del ldm {r4,r5,r6} @0x49f68) y
 * obj.m_stFreeTicket @0x11bbb0 (4 ints: t0/t1/t2 + flag @+0xc); en el
 * port los posee el driver (punteros). Hooks (patron zone.h: NULL =
 * no-op): get_current_time = bl 0x47d28 @0x49f5e (getCurrentTime,
 * actualiza *current_time), load_joypad_from_file = bl 0x49e30 @0x49f6a
 * (loadJoypadFromFile, u117 de save.c: puede reescribir *free_ticket
 * desde el fichero), save_joypad_2_file = bl 0x49d3c @0x49faa
 * (saveJoypad2File, u117). log registra 't'/'l'/'s' en orden de
 * llamada. */
typedef struct ZoneFreeTicketEnv {
    int *current_time;              /* @0x10fff0 obj.currentTime (3) */
    int *free_ticket;               /* @0x11bbb0 m_stFreeTicket (4) */
    void (*get_current_time)(struct ZoneFreeTicketEnv *env);
    void (*load_joypad_from_file)(struct ZoneFreeTicketEnv *env);
    void (*save_joypad_2_file)(struct ZoneFreeTicketEnv *env);
    unsigned char log[8];
    int log_n;
} ZoneFreeTicketEnv;

/* checkNewFreePowerDungeon @ELF 0x49f5c..0x49fb0 (Thumb, verificado con
 * capstone en u-BM5.67; pdc sym.checkNewFreePowerDungeon; caller
 * updateGamePlaying +0x2c6): bl getCurrentTime 0x47d28 @0x49f5e; ldm
 * {r4,r5,r6} de *(GOT) = 0x10fff0 @0x49f68; bl loadJoypadFromFile
 * 0x49e30 @0x49f6a (r4/r5/r6 callee-saved sobreviven); r3 = *(GOT) =
 * 0x11bbb0; si r3[3] (flag) > 0 return 0 @0x49f76-7a. Comparacion
 * lexicografica firma (bgt/ble) campo a campo:
 *   ft[0] != t0 -> t0 > ft[0] ? update : return 0   @0x49f7e-92
 *   ft[1] != t1 -> t1 > ft[1] ? update : return 0   @0x49f82-98
 *   ft[2] != t2 -> t2 > ft[2] ? update : return 0   @0x49f88-9e
 *   los 3 iguales -> return 0 (sin update)          @0x49f8e
 * update @0x49fa0-a8: ft[0..2] = t0..t2 (str/str/str), ft[3] = 1; bl
 * saveJoypad2File 0x49d3c @0x49faa; return 1 @0x49fae. */
int zone_check_new_free_power_dungeon(ZoneFreeTicketEnv *env);

/* ---- u-BM5.78: DUNGEONS ESPECIALES — drawPowerDungeonMenu @0x403c4 +
 * drawSetDungeonMenu @0x40254 + powerDungeonMenuTouch @0x4000c +
 * setDungeonMenuTouch @0x400e0 (GEMELAS) + saveUseFreePowerDungeon
 * @0x49fd8 + freePigDungeonInfo @0x261dc. Cierra el bloque 8/8
 * (con checkFreePowerDungeon u-BM5.x y checkNewFreePowerDungeon
 * u-BM5.67). Trazado capstone FRESCO insn a insn (3 erratas del
 * contract_map §7.16 corregidas, citadas abajo). Inyectables (slots GOT
 * verificados con reubicaciones R_ARM_RELATIVE):
 *   CX/CY/SCRW    0x79210->0x1ec188, 0x79214->0x1ec184,
 *                 0x791f8->0x1ec190
 *   cursor a3d    0x796fc->0x10ea3d  (ldrsb (s8))
 *   cursor a3c    0x79738->0x10ea3c  (ldrsb (s8))
 *   tmpBuffer     0x7922c->0x10675c
 *   KEY_STR_60    0x766da (fmt de la línea 1 en AMBOS draws: r1 =
 *                 resultado de getLocalizedString @0x40462/0x402f2)
 *   KEY_STR_1540  base *(0x792fc)=0xf69ad + 0x8a57 = 0xff404
 *   "%s: %d"      0x75e46 (fmt de la línea 2, @0x404a2/0x40330)
 *   current_time  0x794a0->0x10fff0 (fuente de la copia de
 *                 saveUseFreePowerDungeon; ERRATA §7.16.5: el contrato
 *                 decía questData 0x110dae vía 0x7949c)
 *   free_ticket   0x799e4->0x11bbb0 (dst de la copia)
 *   mapId         src 0x79530->0x10fdb8 (u16) -> dst 0x79328->0x110efc
 *                 [freePigDungeonInfo]
 *   hero          0x79318->0x11181c (puntero a la unidad líder;
 *                 +0x92/+0x94 px/py u16)
 *   pos px/py     0x79534->0x10fdb6, 0x79538->0x10fdb4 (u16)
 *   pigMapStatus  0x7953c->0x110a16 (u16, = 0)
 *   questData     0x7949c->0x110dae (u16 @+0x14a = 0)
 *   lastAsked     0x7937c->0x110af4 (u16, = 0xa5)
 * ERRATA §7.16.1/§7.16.2: rect de cierre de las touch = (SCRW-0x1f,
 *   0x23, 0x1f, 0x1f) (y = 0x23 heredado de r7 @0x40096, callee-saved)
 *   y play(0x1b, 0x23) @0x400ae (r1 = r7 = 0x23), no y=0/flag 0.
 * ERRATA §7.16 (freePig): removeQuestReceiveData se llama con r0 = 0xa5
 *   @0x2622c (movs r0,#0xa5 @0x26216 sobrevive), no con 0.
 * Los draws comparten esqueleto insn a insn; solo difieren literales
 * (título/cuerpo/pie) y el ancho del widthbox del pie (0xc8 power /
 * 0xf0 set). Hooks NULL = no se emite la llamada. */
typedef struct ZoneDungeonMenu {
    /* datos inyectables */
    int screen_a;               /* *0x1ec188 */
    int screen_b;               /* *0x1ec184 */
    int scrwidth;               /* *0x1ec190 */
    const signed char *g_10ea3d;/* 0x10ea3d */
    const signed char *g_10ea3c;/* 0x10ea3c */
    char *tmp_10675c;
    const char *key_str_242;    /* 0x766f2 título power */
    const char *key_str_58;     /* 0x766fe cuerpo power */
    const char *key_str_59;     /* 0x76709 pie power */
    const char *key_str_2046;   /* 0x766c0 título set */
    const char *key_str_2047;   /* 0x766cd cuerpo set */
    const char *key_str_2048;   /* 0x766e5 pie set */
    const char *key_str_60;     /* 0x766da fmt loc línea 1 */
    const char *key_str_1540;   /* 0xff404 */
    const char *fmt_s_d;        /* "%s: %d" 0x75e46 */
    const char *key_str_61;     /* 0x7669f popup a3d>0 */
    const char *key_str_62;     /* 0x766aa popup a3c>0 */
    const char *key_str_63;     /* 0x766b5 popup resto */

    /* hooks de draw */
    void (*draw_dark_background)(struct ZoneDungeonMenu *d);
    void (*draw_game_ui_box)(struct ZoneDungeonMenu *d, int x, int y,
                             int w, int h, int a, int b);
    void (*grp_set_color)(struct ZoneDungeonMenu *d, int color);
    void (*gl_set_font_type)(struct ZoneDungeonMenu *d, int v);
    void (*gl_draw_string)(struct ZoneDungeonMenu *d, const char *s,
                           int x, int y, int f);
    void (*draw_simple_text)(struct ZoneDungeonMenu *d,
                             const char *txt, int x, int y, int w,
                             int m, int f, int color);
    void (*grp_draw_box)(struct ZoneDungeonMenu *d, int x, int y,
                         int w, int h, int a, int b);
    void (*draw_game_ui_width_box)(struct ZoneDungeonMenu *d, int x,
                                   int y, int w, int a, int b);
    const char *(*get_localized_string)(struct ZoneDungeonMenu *d,
                                        const char *key);
    void (*draw_cancel_button)(struct ZoneDungeonMenu *d);

    /* hooks de touch */
    const int *(*get_touch_event)(struct ZoneDungeonMenu *d);
                                            /* bl 0x22e24; t[0]/t[1]
                                             * (bytes +0/+4) */
    int (*ready_touch_press)(struct ZoneDungeonMenu *d);
                                            /* bl 0x22d60 */
    int (*is_touch_in_box)(struct ZoneDungeonMenu *d, int tx, int ty,
                           int x, int y, int w, int h);
                                            /* bl 0x22fac */
    void (*set_popup_info)(struct ZoneDungeonMenu *d, int a, int b,
                           const char *txt, int color, int c, int e);
                                            /* bl 0x2b334 (0,-1,str,
                                             * 0xfff9d7,-1,4) */
    void (*set_game_play_status)(struct ZoneDungeonMenu *d, int v);
                                            /* bl 0x22850 */
    void (*set_game_status_game_playing)(struct ZoneDungeonMenu *d,
                                         int v);
                                            /* bl 0x4a8c4 */
    void (*play)(struct ZoneDungeonMenu *d, int id, int flag);
                                            /* bl 0x58a20 */

    /* saveUseFreePowerDungeon + freePigDungeonInfo */
    int *current_time;          /* 0x10fff0 (3 ints) */
    int *free_ticket;           /* 0x11bbb0 (4 ints) */
    void (*get_current_time)(struct ZoneDungeonMenu *d);
                                            /* bl 0x47d28 (resultado
                                             * NO usado, quirk u117) */
    void (*save_joypad_2_file)(struct ZoneDungeonMenu *d);
                                            /* bl 0x49d3c */
    unsigned short *map_id_dst; /* 0x110efc */
    const unsigned short *map_id_src; /* 0x10fdb8 */
    void *hero;                 /* *0x11181c */
    const unsigned short *pos_x_src; /* 0x10fdb6 */
    const unsigned short *pos_y_src; /* 0x10fdb4 */
    void (*set_unit_status)(struct ZoneDungeonMenu *d, void *hero,
                            int flag);     /* bl 0x58df0 (hero, 0) */
    unsigned short *pig_map_status;        /* 0x110a16 */
    unsigned short *quest_data;            /* 0x110dae */
    unsigned short *last_asked_quest;      /* 0x110af4 */
    void (*remove_quest_receive_data)(struct ZoneDungeonMenu *d,
                                      int arg);
                                            /* bl 0x46ca4 (r0=0xa5,
                                             * ERRATA §7.16) */
    void (*end_even_play_time)(struct ZoneDungeonMenu *d);
                                            /* bl 0x261c8 (OMITIDA
                                             * red) */
    void (*set_game_status_game_menu)(struct ZoneDungeonMenu *d,
                                      int v);/* bl 0x29e14 */

    /* registro de llamadas (para golden; el hook externo, si está
     * instalado, sigue siendo el efecto real) */
    char log[512];
    int log_n;
} ZoneDungeonMenu;

void zone_dungeon_menu_draw_power(ZoneDungeonMenu *d);
void zone_dungeon_menu_draw_set(ZoneDungeonMenu *d);
void zone_dungeon_menu_touch_power(ZoneDungeonMenu *d);
void zone_dungeon_menu_touch_set(ZoneDungeonMenu *d);
void zone_dungeon_menu_save_use_free(ZoneDungeonMenu *d);
void zone_dungeon_menu_free_pig(ZoneDungeonMenu *d);

#endif
