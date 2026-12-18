/* boot.c — arranque 1:1: logos + pantalla de carga + titulo animado + musica.
 *
 * Todo el flujo esta portado del pseudocodigo y del binario (direcciones en
 * espacio Ghidra = ELF + 0x10000):
 *
 *   startGameInit @0x32934        locale -> estado inicial (4 en es)
 *   setGameStatusGameMenu @0x39eac  cases 1/3/4/6/7 (logo, titulo, menu)
 *   handleLogo @0x38db4           alpha +15/hold ms/-15/freeTmpImgs
 *   drawViolence @0x3a7f0         estado 1 (solo locale ko; inalcanzable es)
 *   drawOddyArtsLogo @0x38e3c     estado 4: logo2.png blanca 2000ms
 *   setLoadType @0x32884          case 0: paso=0 total=8, playStatus 3
 *   updateLoad @0x32b90           jumptable ELF 0x22bba; paso 6 =
 *                                 loadOpenImgs @0x70354; paso 8 @0x22c5c ->
 *                                 setGameStatusGameMenu(6)+playStatus 1
 *   drawLoadStatus @0x32a00       barra 0xb4x8 en (xc-0x60, screenH-0x18)
 *                                 (borde 0x413a2f, relleno 0xcf680d mode 1),
 *                                 base_24 (elem 24 de loadBaseImg @0x70288,
 *                                 "res/img/base/base_%d.png") a SetScale(10),
 *                                 tip TIP_TEXT_0 del arsc en (xc, yc-0x19)
 *                                 color 0xe7ad60 (pool @ELF 0x22b1c)
 *   openPaint @0x50ccc            jumptable ELF 0x40cfe; tail @0x51060:
 *                                 counter 0x10ede8 += 1 en TODOS los estados
 *   drawGameTitle @0x38ee0        fases del titulo sobre el counter
 *   gameTitleTouch @0x3a4d0 / gameTitleKey @0x3a4ac
 *                                 play(0x1c) + setGameStatusGameMenu(7)
 *
 * Semantica de render portada de GL:
 *   GRP_SetScale(n) @0x79240: factor = n*0.1 + 1.0 (DAT_00079268 = 0.1f).
 *   GRP_SetAlign @0x7ccaa: 1/2 = centro-x (2 usa w completo), 3 = centro-y,
 *     4/5 = centro, 7/8 = como 1/2 + centro-y.
 *   GL_DrawSubImageEX @0x7dd00: aplica la escala SOLO a w/h (trunc), luego
 *     align; al terminar resetea alpha=255 (GL_SetAlpha @0x7cda0), rotacion,
 *     escala=1.0 y flip. GL_DrawSubImage @0x7da80 NO aplica escala.
 *   GL_SetAlpha @0x7cda0: negativo->0, >=256->255.
 *   GRP_FillBox @0x79370: mode 0 = rect entero, mode 1 = 3 rects con bordes
 *     sup/inf inset (FUN_00078f9e); al final SetAlpha(0xff).
 *   GRP_SetColor: color RGB global de los fills.
 *
 * Adaptaciones minimas (documentadas, sin evidencia de invento):
 *   - locale: el original lo recibe por JNI (getPlatformInstance); aqui se
 *     lee LANG (ko->1, ja->2, resto->0 como @0x32934).
 *   - version del titulo: getPlatformVersion @0x2ce4c via JNI; aqui "1.0.2"
 *     (versionName del APK original).
 *   - isThisTouchPhone()==1 en Android: drawGameTitle usa el camino touch
 *     (src (0,0) 0x9d x 0xc de open_4); es el que porta este fichero.
 *   - pasos 1-5 y 7 de updateLoad cargan datos del motor (0x7e280, 0x63510,
 *     0x3c4ae/0x36ea6, 0x4d658, tabla de 40 items r5*480, 0x636c8); en el
 *     port esos datos se cargan en world_setup, aqui el paso solo avanza.
 *   - loadBaseImg @0x70288 carga 50 base_%d + 4 shadow_%d para toda la UI;
 *     el boot solo necesita base_24 (drawLoadStatus), las demas llegaran con
 *     las rebanadas de UI (R2+).
 *   - el flag de sonido del case 6 (BGM_StopMusic + play(0,1) = BGM 0 en
 *     loop) se asume activo: el port siempre tiene audio inicializado.
 *   - "touch" = click de raton / Enter / Espacio (no hay pantalla tactil).
 *   - RAYAPP_BOOT_CONFIRM_AT=N (env): auto-confirma el titulo en el frame N
 *     (solo verificacion automatica del handover boot -> menu).
 */
#include "boot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "atlas.h"
#include "audio.h"
#include "grp.h"
#include "rng.h"
#include "openimgs.h"

/* screenW/screenH 0x1ec190/0x1ec18c: ahora vienen del canvas dinamico
 * (vp->w/vp->h); en 480x320 es identico al layout 1:1 original. */

struct Boot {
    char root[256];
    Audio *audio;

    int game_menu_status;        /* 0x10edec (GOT 0x8969c) */
    int game_play_status;        /* 0x106758 (GOT 0x893d0) */
    int counter;                 /* 0x10ede8 (GOT 0x89660) */
    int popup_type;              /* setPopupType @0x39eac */

    int logo_status;             /* setLogoStatus/getLogoStatus */
    short logo_alpha;            /* 0x11c5ca (GOT 0x89658) */
    unsigned proc_t0;            /* setProcessTime @0x61d9c */
    unsigned now_ms;             /* reloj virtual: frames * 50 */

    uint8_t *tmp_img;            /* 0x11c5cc (GOT 0x8965c) */
    int tmp_w, tmp_h;

    uint8_t *load_img;           /* base_24, elem 24 de 0x11c7b4 (GOT 0x892bc) */
    int load_w, load_h;

    unsigned char paso;          /* 0x10674c (GOT 0x893d8) */
    unsigned char total;         /* 0x10674a (GOT 0x893dc) */
    int load_type;               /* 0x106750 (GOT 0x893cc) */

    unsigned paint_counter;      /* 0x1ea100 (GOT 0x89250), blink del prompt */
    int confirm_at;              /* RAYAPP_BOOT_CONFIRM_AT (-1 = off) */
    int finished;
};

/* ---- carga de imagenes (createImage @0x60662 guarda el puntero) --------- */

static void boot_create_tmp(Boot *b, const char *rel)   /* createImage(tmpImg) */
{
    char p[512];
    if (b->tmp_img)
        free(b->tmp_img);
    b->tmp_img = NULL;
    snprintf(p, sizeof p, "%s/%s", b->root, rel);
    b->tmp_img = image_load_png(p, &b->tmp_w, &b->tmp_h);
}

/* freeTmpImgs @0x6066c */
static void boot_free_tmp(Boot *b)
{
    free(b->tmp_img);
    b->tmp_img = NULL;
    b->tmp_w = b->tmp_h = 0;
}

/* ---- logica del boot ---------------------------------------------------- */

static void set_load_type(Boot *b, int lt);   /* @0x32884 */

/* setGameStatusGameMenu @0x39eac (solo los cases del arranque). */
static void set_game_status_game_menu(Boot *b, int st)
{
    b->game_menu_status = st;
    b->popup_type = -1;          /* @0x39eac: popupType = 0xffffffff */
    switch (st) {
    case 1:   /* createImage(tmpImg, "res/img/open/open_3.png") + setLogoStatus */
        boot_create_tmp(b, "img/open/open_3.png");
        b->logo_alpha = 0;
        boot_set_logo_status(&b->logo_status, 0);
        break;
    case 3:   /* "res/img/tmp/logo1.png" SIN setLogoStatus (huérfano: sin
               * callers con literal 3 en este build; documentado) */
        boot_create_tmp(b, "img/tmp/logo1.png");
        b->logo_alpha = 0;
        break;
    case 4:   /* createImage(tmpImg, "res/img/tmp/logo2.png") + setLogoStatus */
        boot_create_tmp(b, "img/tmp/logo2.png");
        b->logo_alpha = 0;
        boot_set_logo_status(&b->logo_status, 0);
        break;
    case 6:
        b->popup_type = 0;       /* setPopupType(0) */
        /* GRP_SetScaleType(0): no-op efectivo (GRP_getScaleType @0x7928c sin
         * ningun caller en este build, verificado con bl-scan). */
        if (b->audio) {
            audio_play_bgm(b->audio, 0);   /* BGM_StopMusic + play(0,1): BGM 0 */
            fprintf(stderr, "boot: titulo (BGM 0 en loop)\n");
        }
        b->counter = 0;      /* 0x10ede8 = 0 @0x39eac */
        b->proc_t0 = b->now_ms;        /* setProcessTime() */
        break;
    case 7:    /* reset flags + connectNetwork(0) si startDataP==0 (online) */
        b->finished = 1;   /* handover al menu principal del port */
        break;
    default:
        break;
    }
}

/* handleLogo @0x38db4. Devuelve 1 al terminar el fade-out. */
static int handle_logo(Boot *b, unsigned hold_ms)
{
    short a;
    if (boot_get_logo_status(&b->logo_status) == 1) {
        if (b->now_ms - b->proc_t0 >= hold_ms)   /* getProcessTime @0x61db4 */
            boot_set_logo_status(&b->logo_status, 2);
    } else if (boot_get_logo_status(&b->logo_status) == 2) {
        a = (short)(b->logo_alpha - 0xf);
        b->logo_alpha = a;
        if (a < 1) {
            b->logo_alpha = 0;
            boot_free_tmp(b);                    /* freeTmpImgs @0x6066c */
            return 1;
        }
        return 0;
    } else if (boot_get_logo_status(&b->logo_status) == 0) {
        a = (short)(b->logo_alpha + 0xf);
        if (a < 0xff) {
            b->logo_alpha = a;
            return 0;
        }
        b->logo_alpha = 0xff;
        boot_set_logo_status(&b->logo_status, 1);
        b->proc_t0 = b->now_ms;                  /* setProcessTime @0x61d9c */
        return 0;
    }
    return 0;
}

/* drawViolence @0x3a7f0 (estado 1; solo locale ko — inalcanzable en es). */
static void draw_violence(Boot *b, Canvas *vp)
{
    grp_set_color(0xffffff);   /* pool @ELF 0x2a850 = 0xffffff */
    grp_fill_box(vp, 0, 0, vp->w, vp->h, 0, 0);
    grp_set_alpha(b->logo_alpha);
    grp_draw_image_ex(vp, b->tmp_img, b->tmp_w, b->tmp_h,
                      vp->w / 2, vp->h / 2 - 0x14, 4);
    if (handle_logo(b, 0xbb8))              /* pool @ELF 0x2a870 = 3000 ms */
        set_game_status_game_menu(b, 4);
}

/* drawOddyArtsLogo @0x38e3c (estado 4). */
static void draw_oddy_arts_logo(Boot *b, Canvas *vp)
{
    grp_set_color(0xffffff);   /* pool @ELF 0x28ec0 = 0xffffff */
    grp_fill_box(vp, 0, 0, vp->w, vp->h, 0, 0);
    grp_set_alpha(b->logo_alpha);
    /* GRP_DrawSubImage(x, y, w-1, h-1, logo2, 0, 0, 4, 0) — sin escala */
    grp_draw_subimage(vp, b->tmp_img, b->tmp_w, b->tmp_h,
                      vp->w / 2, vp->h / 2, b->tmp_w - 1, b->tmp_h - 1, 0, 0, 4);
    if (handle_logo(b, 2000))               /* movs r0,#0xfa; lsls #3 = 0x7d0 */
        set_load_type(b, 0);
}

/* ---- drawPublishLogo @0x2a4e8 (Ghidra 0x3a4e8, u-D1) --------------------- */

/* Tabla indice T0 @0x7ce1c (42 u8): 21 pares {start, count} sobre los
 * records T1, indexados por g con idx2 = (g <= 0x18) ? (g-5)*2 : 0x26 y
 * bound = (g <= 0x18) ? g*2-9 : 0x27 (ldr r5 base via GOT 0x796b8). */
static const uint8_t PUB_LOGO_IDX[42] = {
    0, 2, 2, 2, 4, 2, 6, 2, 8, 3, 11, 3, 14, 3, 17, 3,
    20, 4, 24, 4, 28, 4, 32, 4, 36, 5, 41, 5, 46, 5, 51, 6,
    57, 7, 64, 7, 71, 7, 78, 7, 85, 0
};

/* Tabla records T1 @0x7ce46 (85 records x 3 s8 = 0xff bytes, termina
 * exacto en 0x7cf45): {char, dx, dy} por record; dx/dy se suman a W/2 y
 * H/2 (la doc c05 section 65 los tenia rotados con las metricas: dx/dy
 * NO son quads). */
static const int8_t PUB_LOGO_REC[85][3] = {
    {0, 44, -40}, {7, -60, 32}, {1, 44, -40}, {2, -60, 28},
    {3, 44, -40}, {2, -60, 29}, {4, 44, -40}, {2, -60, 31},
    {5, 43, -40}, {2, -60, 31}, {6, -42, 32}, {8, 43, -40},
    {2, -60, 31}, {9, -42, 28}, {10, 43, -40}, {2, -60, 31},
    {9, -42, 29}, {11, 43, -40}, {2, -60, 31}, {9, -42, 31},
    {12, 43, -40}, {2, -60, 31}, {9, -42, 31}, {13, -24, 32},
    {14, 43, -40}, {2, -60, 31}, {9, -42, 31}, {15, -24, 28},
    {16, 43, -40}, {2, -60, 31}, {9, -42, 31}, {15, -24, 29},
    {17, 43, -40}, {2, -60, 31}, {9, -42, 31}, {15, -24, 31},
    {18, 19, 31}, {17, 43, -40}, {2, -60, 27}, {9, -42, 31},
    {15, -24, 31}, {19, 6, 31}, {17, 43, -40}, {2, -60, 31},
    {9, -42, 27}, {15, -24, 31}, {19, 9, 31}, {17, 43, -40},
    {2, -60, 31}, {9, -42, 31}, {15, -24, 27}, {19, 9, 31},
    {20, -6, 33}, {17, 43, -40}, {2, -60, 31}, {9, -42, 31},
    {15, -24, 31}, {21, -90, -20}, {19, 9, 31}, {20, -6, 33},
    {17, 43, -40}, {2, -60, 31}, {9, -42, 31}, {15, -24, 31},
    {19, 9, 31}, {20, -6, 33}, {17, 43, -40}, {22, -90, -20},
    {2, -60, 31}, {9, -42, 31}, {15, -24, 31}, {19, 9, 31},
    {20, -6, 33}, {17, 43, -40}, {23, -90, -20}, {2, -60, 31},
    {9, -42, 31}, {15, -24, 31}, {19, 9, 31}, {20, -6, 33},
    {17, 43, -40}, {24, -90, -20}, {2, -60, 31}, {9, -42, 31},
    {15, -24, 31}
};

/* Metricas T2 @0x7cf45 (25 entries x 4 u8, 0x7cf45..0x7cfa9): {w, h,
 * srcx, srcy} por char id, indexadas con 4*c (c = s8 T1[3*off]);
 * chars 0-19 = linea de texto, 20-24 = wordmark 151x22. */
static const uint8_t PUB_LOGO_MET[25][4] = {
    {34, 18, 46, 126}, {34, 18, 0, 88}, {16, 16, 174, 148},
    {34, 18, 82, 88}, {34, 18, 163, 76}, {46, 38, 0, 110},
    {16, 16, 197, 62}, {16, 16, 190, 148}, {46, 38, 151, 38},
    {16, 16, 174, 132}, {46, 38, 82, 110}, {46, 38, 128, 126},
    {47, 38, 164, 94}, {16, 16, 197, 78}, {47, 38, 151, 0},
    {16, 16, 190, 132}, {47, 38, 35, 88}, {47, 38, 117, 88},
    {64, 16, 64, 148}, {64, 16, 0, 148}, {12, 12, 151, 76},
    {151, 22, 0, 44}, {151, 22, 0, 22}, {151, 22, 0, 0},
    {151, 22, 0, 66}
};

/* drawPublishLogo @0x2a4e8..0x2a7c8 (pool 0x2a7c8..0x2a7ec): logo de
 * texto progresivo sobre tmpImg (img/tmp/logo1.png, creado por
 * setGameStatusGameMenu(3) @0x29f0e, que NO toca logoStatus). Fases
 * sobre el counter 0x10ede8 (el MISMO global del Boot):
 *   g <= 4: solo el fill blanco (GRP_SetColor(0xffffff) lit @0x2a7c8 +
 *   GL_FillRect(0, 0, W, H) @0x69370, SIEMPRE al entrar).
 *   4 < g <= 0x22: dibuja los records T0[g] (start, count) con
 *   GRP_DrawSubImage @0x69618(x = W/2 + dx, y = H/2 + dy, w = T2[4c],
 *   h = T2[4c+1], src = T2[4c+2]/T2[4c+3], align 0); al salir con
 *   g == 0x22: setProcessTime @0x61d9c + *(u16*)0x11c5ca = 0xff.
 *   g > 0x22: mismo loop con GRP_SetAlpha((s16)alpha) ANTES de cada
 *   draw (el back-edge 0x2a78e b 0x2a660 re-ejecuta el SetAlpha por
 *   iteracion; el draw lo resetea a 0xff, asi que NO es inocuo); al
 *   salir, getProcessTime @0x61db4: si (hi > 0) || (hi == 0 && lo >
 *   0x3e8) decay: alpha = (s16)(alpha - 0xf) (u16, strh @0x2a7ae) y si
 *   el valor NUEVO <= 0 (cmp @0x2a7b4, bgt @0x2a7b6): freeTmpImgs
 *   @0x6066c + setGameStatusGameMenu(4) @0x29eac.
 * Divisions W/2/H/2 con redondeo hacia 0 (adds r0,r0,lsr #31). */
static void draw_publish_logo(Boot *b, Canvas *vp)
{
    int g = b->counter;
    grp_set_color(0xffffff);
    grp_fill_box(vp, 0, 0, vp->w, vp->h, 0, 0);
    if (g <= 4)
        return;
    if (g <= 0x22) {
        int i, start, n;
        unsigned idx2 = (g <= 0x18) ? (unsigned)(g - 5) * 2 : 0x26;
        unsigned bound = (g <= 0x18) ? (unsigned)g * 2 - 9 : 0x27;
        start = PUB_LOGO_IDX[idx2];
        n = PUB_LOGO_IDX[bound];
        for (i = 0; i < n; i++) {
            const int8_t *r = PUB_LOGO_REC[start + i];
            const uint8_t *m = PUB_LOGO_MET[r[0]];
            grp_draw_subimage(vp, b->tmp_img, b->tmp_w, b->tmp_h,
                              vp->w / 2 + r[1], vp->h / 2 + r[2],
                              m[0], m[1], m[2], m[3], 0);
        }
        if (g == 0x22) {
            b->proc_t0 = b->now_ms;   /* setProcessTime @0x61d9c */
            b->logo_alpha = 0xff;     /* strh 0xff @0x2a65c */
        }
    } else {
        int i;
        short alpha = b->logo_alpha;
        int start = PUB_LOGO_IDX[0x26];
        int n = PUB_LOGO_IDX[0x27];
        int32_t el_lo, el_hi;
        int32_t rec[2] = { (int32_t)b->proc_t0, 0 };   /* rec 64-bit @0x795d8 */
        for (i = 0; i < n; i++) {
            const int8_t *r = PUB_LOGO_REC[start + i];
            const uint8_t *m = PUB_LOGO_MET[r[0]];
            grp_set_alpha(alpha);   /* re-armado por back-edge @0x2a660-8 */
            grp_draw_subimage(vp, b->tmp_img, b->tmp_w, b->tmp_h,
                              vp->w / 2 + r[1], vp->h / 2 + r[2],
                              m[0], m[1], m[2], m[3], 0);
        }
        boot_get_process_time_ex(rec, b->now_ms, 0, &el_lo, &el_hi);
        if (el_hi > 0 || (el_hi == 0 && (uint32_t)el_lo > 0x3e8)) {
            alpha = (short)((unsigned short)alpha - 0xf);
            b->logo_alpha = alpha;
            if (alpha <= 0) {
                boot_free_tmp(b);              /* freeTmpImgs @0x6066c */
                set_game_status_game_menu(b, 4);   /* @0x29eac */
            }
        }
    }
}

/* setLoadType @0x32884 (jumptable 4 casos + tail setGamePlayStatus(3)).
 * lt1/lt2 NO pasan por la pantalla de carga: freeOpenImgs + initGamePlaying
 * (+ clearFieldAllUnit/clearAllUiEffects/freeObject en lt2),
 * setGamePlayStatus(2), setGameStatusGamePlaying(0), setGameReadyStatus
 * (0 en lt1, 1 en lt2) y total=7, SIN setGamePlayStatus(3). En el port ese
 * handover lo hace el front-end via world_setup (rayapp.c, puente
 * provisional del fallo #10): aqui solo el estado observable del Boot. */
static void set_load_type(Boot *b, int lt)
{
    b->paso = 0;           /* 0x10674c = 0 */
    b->load_type = lt;     /* 0x106750 */
    switch (lt) {
    case 0:
        b->total = 8;      /* 0x10674a = 8 */
        break;
    case 3:
        b->total = 6;      /* 0x10674a = 6 */
        break;
    case 1:
    case 2:
        b->total = 7;            /* 0x10674a = 7 */
        b->game_play_status = 2; /* setGamePlayStatus(2) */
        return;
    default:
        break;
    }
    b->game_play_status = 3;   /* setGamePlayStatus(3) */
}

/* updateLoad @0x32b90: DOS jumptables TBB segun loadType (getLoadType
 * @0x22840): lt0 -> ELF 0x22bba pasos 1..8 (tabla 04 10 36 3b 3e 7e 7b 51);
 * lt3 -> ELF 0x22c74 pasos 1..6 (tabla 03 0e 17 1c 1f 22). Tail comun
 * @0x22cc8: paso += 1 en TODOS los caminos. */
static void update_load(Boot *b)
{
    int p = b->paso;
    if (b->load_type == 0) {
        if (p >= 1 && p <= 8) {
            switch (p) {
            case 6:                      /* @ELF 0x22cb6 */
                openimgs_load(b->root);  /* loadOpenImgs @0x70354 (globals 0x11c798) */
                break;
            case 8:                      /* @ELF 0x22c5c */
                set_game_status_game_menu(b, 6);
                b->game_play_status = 1; /* setGamePlayStatus(1) */
                break;
            default:
                /* pasos 1-5 y 7: cargas de datos del motor, verificadas en
                 * ASM: p1 createTempBuffer @0x7e280 (0x384) + @0x33510,
                 * p2 globals (strh), p3 @0x5f0d4 + @0x59acc, p4 loadBaseImg
                 * @0x70288, p5 bucle de 40 items (@0x68c80/@0x56d64),
                 * p7 @0x636c8. En el port esos datos se cargan en
                 * world_setup (adaptacion documentada en la cabecera). */
                break;
            }
        }
    } else if (b->load_type == 3) {
        if (p >= 1 && p <= 6) {
            switch (p) {
            case 5:                      /* @ELF 0x22cb6 (mismo case que lt0) */
                openimgs_load(b->root);  /* loadOpenImgs @0x70354 */
                break;
            case 6:                      /* @ELF 0x22cbc: orden INVERTIDO vs lt0 */
                b->game_play_status = 1; /* setGamePlayStatus(1) primero */
                set_game_status_game_menu(b, 6);
                break;
            default:
                /* pasos 1-4: p1 @0x76e84 + @0x669a0, p2 @0x566a4 + @0x57088
                 * + @0x33300, p3 @0x57330 + @0x706b8, p4 @0x636c8 (cargas
                 * de datos del motor; en el port, world_setup). */
                break;
            }
        }
    }
    b->paso++;   /* tail comun @ELF 0x22cc8 */
}

/* drawLoadStatus @0x22a01 (errata: la cita vieja 0x32a00 es
 * drawBladeSimpleInfo). DrawBox mode 1 @0x22a6a (borde 1px, esquinas
 * vacias) + fill del relleno mode 1 @0x22aa8. */
static void draw_load_status(Boot *b, Canvas *vp, UiTextList *text)
{
    int fill_w;
    grp_set_color(0);
    grp_fill_box(vp, 0, 0, vp->w, vp->h, 0, 0);
    grp_set_scale(10);   /* factor 2.0 */
    /* DrawImageEX(base_24, -0x3c, screenH-0x3c, 3): engranaje grande abajo-
     * izquierda, medio fuera de pantalla (geometria original). */
    grp_draw_image_ex(vp, b->load_img, b->load_w, b->load_h,
                      -0x3c, vp->h - 0x3c, 3);
    grp_set_color(0x413a2f);   /* pool @ELF 0x22b00 */
    grp_draw_box(vp, vp->w / 2 - 0x60, vp->h - 0x18, 0xb4, 8, 0, 1);
    grp_set_color(0xcf680d);   /* pool @ELF 0x22b04 */
    fill_w = (int)((signed char)b->paso) * 0xb0 / (int)((signed char)b->total);
    grp_fill_box(vp, vp->w / 2 - 0x5e, vp->h - 0x16, fill_w, 4, 0, 1);
    /* SetFontType(3) + drawSimpleText(strtable[*(u8*)0x1066e8], (xc,
     * yc-0x19), w 0xdc, color 0xe7ad60) + SetFontType(2). El indice
     * 0x1066e8 lo fija _INIT_0 @0x22fd4 = getRandom(0x42) (aleatorio en
     * [0, 0x42), NO siempre 0): el tip varia por ejecucion. El port
     * mantiene TIP_TEXT_0 fijo: el mapping TIP_TEXT_i -> num de
     * strtable vive en ae.<clinit> del dex (sin encoded_values salvo
     * 4/2656) y queda PENDIENTE — ver boot_init_tip_index. */
    uitext_push(text,
                "Put potions and skills on Quick slots to use them instantly!",
                vp->w / 2, vp->h / 2 - 0x19, 1, 0xe7ad60);
}

/* Golden CLI de drawLoadStatus @0x32a00 (solo verificacion offline).
 * El Boot real solo aporta load_img/paso/total a esta funcion (draw_load_status
 * trata la imagen como opaca): Boot sintetico en pila + base_24 real. */
int boot_golden_load_status(const char *assets_root, Canvas *vp, int paso,
                            int total, UiTextList *text)
{
    char p[512];
    Boot b;
    memset(&b, 0, sizeof b);
    snprintf(p, sizeof p, "%s/img/base/base_24.png", assets_root);
    b.load_img = image_load_png(p, &b.load_w, &b.load_h);
    if (!b.load_img)
        return -1;
    b.paso = (unsigned char)paso;
    b.total = (unsigned char)total;
    draw_load_status(&b, vp, text);
    free(b.load_img);
    return 0;
}

/* Golden CLI de la secuencia de carga (solo verificacion offline):
 * entra directo en playStatus 3 via setLoadType y corre boot_frame
 * (reloj virtual determinista, audio NULL). */
/* confirm_at: frame (1-based, paint_counter) con boot_confirm automatico
 * (gameTitleKey @0x2a4ac / gameTitleTouch @0x2a4d0 via RAYAPP_BOOT_CONFIRM_AT);
 * <0 = sin confirm. Con confirm el STATE lleva un 6o campo: finished. */
void boot_golden_run_load(const char *assets_root, int load_type, int frames,
                          int confirm_at)
{
    Canvas *vp = canvas_new(1, 1);
    UiTextList text;
    Boot *b;
    int f;
    uitext_clear(&text);
    b = boot_init(assets_root, NULL);
    if (!b) {
        printf("ERR boot_init\n");
        canvas_free(vp);
        return;
    }
    if (confirm_at >= 0)
        b->confirm_at = confirm_at;
    set_load_type(b, load_type);
    for (f = 0; f < frames; f++) {
        boot_frame(b, vp, &text);
        if (confirm_at >= 0)
            printf("STATE %d %d %d %d %d %d\n", f, b->game_play_status,
                   b->game_menu_status, b->paso, b->total, b->finished);
        else
            printf("STATE %d %d %d %d %d\n", f, b->game_play_status,
                   b->game_menu_status, b->paso, b->total);
    }
    boot_free(b);
    canvas_free(vp);
}

/* Golden CLI del logo (golden u95): handleLogo @0x38db4 via drawViolence
 * @0x3a7f0 (hold 3000 ms) / drawOddyArtsLogo @0x38e3c (hold 2000 ms,
 * setLoadType(0) al completar el fade-out). Linea "LOGO f playStatus
 * menuStatus paso total logoStatus logoAlpha" por frame (internos del
 * logo visibles, a diferencia del STATE de bootrun). */
void boot_golden_run_logo(const char *assets_root, int load_type, int frames)
{
    Canvas *vp = canvas_new(1, 1);
    UiTextList text;
    Boot *b;
    int f;
    uitext_clear(&text);
    b = boot_init(assets_root, NULL);
    if (!b) {
        printf("ERR boot_init\n");
        canvas_free(vp);
        return;
    }
    set_load_type(b, load_type);
    for (f = 0; f < frames; f++) {
        boot_frame(b, vp, &text);
        printf("LOGO %d %d %d %d %d %d %d\n", f, b->game_play_status,
               b->game_menu_status, b->paso, b->total,
               boot_get_logo_status(&b->logo_status), b->logo_alpha);
    }
    boot_free(b);
    canvas_free(vp);
}

/* Golden CLI de startGameInit @0x32934 / setLocaleType @0x1cdb8 (golden
 * u96): parte observable del Boot. boot_init ya corre setLocaleType
 * sobre LANG; aqui el lang viene como argumento (override, sin mutar
 * el entorno del proceso). */
static const char *boot_golden_lang;

void boot_golden_run_init(const char *assets_root, const char *lang)
{
    Canvas *vp = canvas_new(1, 1);
    UiTextList text;
    Boot *b;
    int locale;
    uitext_clear(&text);
    boot_golden_lang = lang;
    b = boot_init(assets_root, NULL);
    if (!b) {
        printf("ERR boot_init\n");
        canvas_free(vp);
        return;
    }
    locale = boot_set_locale_type(lang ? lang : "");
    printf("INIT %d %d %d %d %d %d %d %d %d\n", locale, b->game_menu_status,
           b->game_play_status, b->paso, b->total, b->tmp_w, b->tmp_h,
           boot_get_logo_status(&b->logo_status), b->logo_alpha);
    boot_free(b);
    canvas_free(vp);
    boot_golden_lang = NULL;
}

/* Golden CLI de drawPublishLogo @0x2a4e8 (u-D1): estado 3 forzado tras
 * boot_init (setGameStatusGameMenu(3) NO resetea counter ni logoStatus:
 * el runner pone counter = 0 como condicion inicial documentada del
 * caso), N frames de boot_frame (openPaint case 3; reloj virtual 50ms).
 * "PUB f counter logoAlpha menuStatus chk" por frame, chk = suma de los
 * bytes RGBA del canvas 480x320 (el espejo Python la replica con fill +
 * draws propios sobre los pixeles de logo1.png). */
void boot_golden_run_publish(const char *assets_root, int frames)
{
    Canvas *vp = canvas_new(480, 320);
    UiTextList text;
    Boot *b;
    int f;
    uitext_clear(&text);
    b = boot_init(assets_root, NULL);
    if (!b) {
        printf("ERR boot_init\n");
        canvas_free(vp);
        return;
    }
    set_game_status_game_menu(b, 3);   /* tmpImg = logo1.png, alpha 0 */
    b->counter = 0;
    for (f = 0; f < frames; f++) {
        size_t i, n = (size_t)vp->w * vp->h * 4;
        unsigned chk = 0;
        boot_frame(b, vp, &text);
        for (i = 0; i < n; i++)
            chk = chk * 31 + vp->px[i];
        printf("PUB %d %d %d %d %u\n", f, b->counter, b->logo_alpha,
               b->game_menu_status, chk & 0xffffffffu);
    }
    boot_free(b);
    canvas_free(vp);
}

/* drawGameTitle @0x38ee0: fases sobre el counter 0x10ede8. */
static void draw_game_title(Boot *b, Canvas *vp, UiTextList *text)
{
    int sw = vp->w, sh = vp->h;
    int xc = vp->w / 2, yc = vp->h / 2;
    int frame = b->counter;
    int w0, h0, w1, h1, w2, h2, w4, h4, w5, h5;
    const uint8_t *o0 = openimgs_get(0, &w0, &h0);
    const uint8_t *o1 = openimgs_get(1, &w1, &h1);
    const uint8_t *o2 = openimgs_get(2, &w2, &h2);
    const uint8_t *o4 = openimgs_get(4, &w4, &h4);
    const uint8_t *o5 = openimgs_get(5, &w5, &h5);

    grp_set_color(0);
    grp_fill_box(vp, 0, 0, sw, sh, 0, 0);

    if (frame < 0x14) {
        /* fundido de negro: alpha = 255 - frame*20 */
        grp_set_scale(3);
        grp_draw_image_ex(vp, o0, w0, h0, xc, yc, 4);
        grp_set_color(0);
        grp_set_alpha(0xff - frame * 0x14);
        grp_fill_box(vp, 0, 0, sw, sh, 0, 0);
        /* vestigio del original: logoAlpha decae 15/frame (clamp 0) */
        if (b->logo_alpha > 0xf)
            b->logo_alpha = (short)(b->logo_alpha - 0xf);
        else
            b->logo_alpha = 0;
    } else if (frame < 0x1c) {
        if (frame - 0x18 < 2) {
            /* pulsillo de entrada del logo: scale 3 (frame 0x18), 2 (0x19) */
            grp_set_scale(0x1b - frame);
            grp_draw_image_ex(vp, o0, w0, h0,
                              xc - 4, yc - 4, 4);
        } else {
            grp_set_scale(3);
            grp_draw_image_ex(vp, o0, w0, h0, xc, yc, 4);
        }
        if (frame > 0x18) {
            grp_set_scale(3);
            grp_draw_image_ex(vp, o1, w1, h1,
                              xc + 0x31, yc - 2, 4);
            /* GRP_SetScaleType(scaleType==0): no-op (documentado) */
            return;
        }
        /* emblema gigante encogiendo: alpha 1000-frame*40, scale 150-frame*5 */
        grp_set_alpha(1000 - frame * 0x28);
        grp_set_scale(150 - frame * 5);
        grp_draw_image_ex(vp, o1, w1, h1,
                          xc + 0x31, yc - 2, 4);
    } else if (frame <= 0x22) {
        grp_set_scale(3);
        grp_draw_image_ex(vp, o0, w0, h0, xc, yc, 4);
        grp_set_scale(3);
        grp_draw_image_ex(vp, o1, w1, h1,
                          xc + 0x31, yc - 2, 4);
    } else if (frame <= 0x2c) {
        grp_set_scale(3);
        grp_draw_image_ex(vp, o0, w0, h0, xc, yc, 4);
        grp_set_scale(3);
        grp_draw_image_ex(vp, o1, w1, h1,
                          xc + 0x31, yc - 2, 4);
        /* banner (open_2) fade-in: alpha = frame*20 - 661 (DAT_00039278) */
        grp_set_alpha(frame * 0x14 - 661);
        if (sw > 299) {   /* DAT_0003927c = 0x12b */
            grp_set_scale(3);
            grp_draw_image_ex(vp, o2, w2, h2,
                              xc, yc + 5, 1);
        } else {
            grp_set_scale(3);
            grp_draw_subimage_ex(vp, o2, w2, h2,
                                 xc, yc + 5, 0x98, 0x28, 0, 0, 1);
            grp_set_alpha(frame * 0x14 - 661);
            grp_set_scale(3);
            grp_draw_subimage_ex(vp, o2, w2, h2,
                                 xc, yc + 5, 0x82, 0x28, 0xa3, 0, 1);
        }
        if (frame == 0x2c)
            b->proc_t0 = b->now_ms;   /* setProcessTime() @0x2c */
    } else {
        grp_set_scale(3);
        grp_draw_image_ex(vp, o0, w0, h0, xc, yc, 4);
        grp_set_scale(3);
        grp_draw_image_ex(vp, o1, w1, h1,
                          xc + 0x31, yc - 2, 4);
        if (sw > 299) {
            grp_set_scale(3);
            grp_draw_image_ex(vp, o2, w2, h2,
                              xc, yc + 5, 1);
        } else {
            grp_set_scale(3);
            grp_draw_subimage_ex(vp, o2, w2, h2,
                                 xc, yc + 5, 0x98, 0x28, 0, 0, 1);
            grp_set_scale(3);
            grp_draw_subimage_ex(vp, o2, w2, h2,
                                 xc, yc + 5, 0x82, 0x28, 0xa3, 0, 1);
        }
        /* strcpy(buf, version) + GL_DrawString(buf, 5, 5, 0) color 0x8a8fb4
         * (pool @ELF 0x29288); version = versionName del APK (documentado). */
        uitext_push(text, boot_get_platform_version(), 5, 5, 0, 0x8a8fb4);
        grp_set_scale(3);
        grp_draw_image_ex(vp, o5, w5, h5,
                          xc, sh - 0x14, 4);
        /* prompt parpadeante: paint_counter % 10 <= 7 */
        if (b->paint_counter % 10 <= 7) {
            /* isThisTouchPhone()==1 en Android: camino touch (src (0,0),
             * 0x9d x 0xc de open_4, align 1) — documentado. */
            grp_set_scale(3);
            grp_draw_subimage_ex(vp, o4, w4, h4,
                                 xc, sh - 0x34, 0x9d, 0xc, 0, 0, 1);
        }
    }
}

/* openPaint @0x50ccc (solo los estados del boot; los demas estados del menu
 * son rebanadas R2+). */
static void open_paint(Boot *b, Canvas *vp, UiTextList *text)
{
    int st = b->game_menu_status;
    /* drawMainMenuBG primero si (1 << st) & 0x00f9ff80 (DAT_00050fc0):
     * estados 7-15, 16-19, 23, 24 — ninguno del arranque logistico. */
    switch (st) {
    case 1:
        draw_violence(b, vp);
        break;
    case 3:   /* drawPublishLogo @0x2a4e8 — huérfano en este build (sin
               * callers con literal 3), portado 1:1 en u-D1 */
        draw_publish_logo(b, vp);
        break;
    case 4:
        draw_oddy_arts_logo(b, vp);
        break;
    case 6:
        draw_game_title(b, vp, text);
        /* counter > 0x2d: gameTitleTouch @0x3a4d0 + gameTitleKey @0x3a4ac
         * (entrada via boot_confirm desde rayapp) */
        break;
    default:
        break;
    }
    b->counter++;   /* tail comun @0x51060: counter += 1 en TODOS los estados */
    if (st == 6 && b->counter > 0x64)
        b->counter = 0x64;   /* clamp @0x50d5e */
}

/* ---- API ----------------------------------------------------------------- */

Boot *boot_init(const char *assets_root, Audio *audio)
{
    Boot *b = calloc(1, sizeof *b);
    const char *lang;
    int locale = 0;
    if (!b)
        return NULL;
    boot_init_tip_index();   /* _INIT_0 @0x22fd4 (init_array -> aqui) */
    snprintf(b->root, sizeof b->root, "%s", assets_root);
    b->audio = audio;

    /* startGameInit @0x32934: setLocaleType @0x1cdb8 (strcmp exacto:
     * ko_KR/ko->1, ja_JP/ja->2, resto->0 — strings en .rodata ELF
     * 0x74beb-0x74bfa); locale via JNI en el original (getPlatformInstance
     * @0x1cdac -> bl 0x1b07c(0)), aqui LANG (adaptacion documentada). */
    lang = boot_golden_lang ? boot_golden_lang : getenv("LANG");
    if (lang)
        locale = boot_set_locale_type(lang);
    /* locale 1 -> estado 1 (violencia); resto -> estado 4 (logo OddyArts). */
    set_game_status_game_menu(b, locale == 1 ? 1 : 4);
    b->game_play_status = 1;   /* setGamePlayStatus(1) */
    b->confirm_at = -1;
    {
        const char *ca = getenv("RAYAPP_BOOT_CONFIRM_AT");
        if (ca)
            b->confirm_at = atoi(ca);
    }
    return b;
}

void boot_free(Boot *b)
{
    if (!b)
        return;
    boot_free_tmp(b);
    free(b->load_img);
    free(b);
}

void boot_frame(Boot *b, Canvas *vp, UiTextList *text)
{
    b->now_ms += 50;   /* reloj virtual 20fps (GLSurfaceView sleep 50ms) */
    b->paint_counter++;

    /* verificacion automatica: gameTitleTouch/gameTitleKey en frame N */
    if (b->confirm_at >= 0 && (int)b->paint_counter == b->confirm_at)
        boot_confirm(b);

    /* updateGame2 @0x32d0c: playStatus 3 -> updateLoad @0x32b90 */
    if (b->game_play_status == 3)
        update_load(b);

    /* paintGame2 @0x32ec4: playStatus 3 -> drawLoadStatus; resto -> openPaint
     * (case 1 de su jumptable ELF 0x22ede: playStatus 1 -> bl openPaint) */
    if (b->game_play_status == 3)
        draw_load_status(b, vp, text);
    else
        open_paint(b, vp, text);
}

void boot_confirm(Boot *b)
{
    if (b->game_menu_status == 6 && b->counter > 0x2d) {
        audio_play_sfx(b->audio, 0x1c);   /* play(0x1c) @0x3a4d0 */
        set_game_status_game_menu(b, 7);  /* setGameStatusGameMenu(7) */
    }
}

void boot_reenter_title(Boot *b)
{
    b->game_play_status = 1;
    set_game_status_game_menu(b, 6);
    b->finished = 0;
    /* paint_counter NO se resetea (global 0x1ea100 persiste en el original). */
}

int boot_finished(const Boot *b) { return b->finished; }

/* setProcessTime @ELF 0x61d9c..0x61dae (Ghidra 0x71d9c): bl 0x6c050
 * (reloj 64-bit: r0 = lo, r1 = hi) + r3 = *(GOT 0x795d8, W @0x61db0
 * -> record del tiempo); str r0,[r3] + str r1,[r3,#4]: rec[0] = lo,
 * rec[1] = hi. El port recibe el reloj como argumento (el callee real
 * lee el reloj del sistema) y el record como array de 2 int32. */
void boot_set_process_time(int32_t *rec, int32_t now_lo, int32_t now_hi)
{
    rec[0] = now_lo;
    rec[1] = now_hi;
}

/* getProcessTime @ELF 0x61db4..0x61dd2 (Ghidra 0x71db4): bl 0x6c050
 * (now en r0:r1); r2 = rec[0], r3 = rec[1]; subs r4,r4,r2 + sbcs r5,r3
 * (resta 64-bit now - rec). DEVUELVE EL ELAPSED, no un booleano:
 * asrs r3,r5,#31 (signo del bit 63 de la resta) + mvns r1,r3 +
 * asrs r2,r1,#31 + ands: si la resta es negativa, r0:r1 = (0,0)
 * (mascara r3 invertida 0x00000000); si es >= 0, r0:r1 = lo:hi del
 * elapsed 64-bit sin tocar. Verificado por bytes @0x61dc8-0x61dd0
 * (u-D1, drawPublishLogo fase 2 consume el par r0:r1 completo). */
int boot_get_process_time(const int32_t *rec, int32_t now_lo, int32_t now_hi)
{
    uint64_t now = ((uint64_t)(uint32_t)now_hi << 32) | (uint32_t)now_lo;
    uint64_t t0 = ((uint64_t)(uint32_t)rec[1] << 32) | (uint32_t)rec[0];
    uint64_t d = now - t0;
    return d > 0x7fffffffffffffffULL ? 0 : (int32_t)(uint32_t)d;
}

/* Variante del port para consumidores del par r0:r1 completo (fase 2 de
 * drawPublishLogo @0x2a4e8: hi != 0 lo trata distinto de lo > 0x3e8).
 * Misma resta 64-bit; out_lo/out_hi = elapsed (0,0) si negativa. */
void boot_get_process_time_ex(const int32_t *rec, int32_t now_lo,
                              int32_t now_hi, int32_t *out_lo,
                              int32_t *out_hi)
{
    uint64_t now = ((uint64_t)(uint32_t)now_hi << 32) | (uint32_t)now_lo;
    uint64_t t0 = ((uint64_t)(uint32_t)rec[1] << 32) | (uint32_t)rec[0];
    uint64_t d = now - t0;
    if (d > 0x7fffffffffffffffULL) {
        *out_lo = 0;
        *out_hi = 0;
    } else {
        *out_lo = (int32_t)(uint32_t)d;
        *out_hi = (int32_t)(uint32_t)(d >> 32);
    }
}

/* setLocaleType @ELF 0x1cdb8..0x1ce0c (Ghidra 0x2cdb8): cadena de strcmp
 * (blx 0x1ad1c) contra "ko_KR" (ELF 0x74beb), "ko" (0x74bf1), "ja_JP"
 * (0x74bf4) y "ja" (0x74bfa): 1 si ko_KR/ko, 2 si ja_JP/ja, 0 resto.
 * Guarda el byte (strb @0x1ce06) en el global ultimo del segmento
 * @0x202628 (via GOT 0x7921c) y devuelve el valor. El tail blx 0x1acec
 * @0x1ce08 libera la copia JNI del string (no aplica aqui). El port
 * devuelve el valor para el golden; el global queda para el estado. */
/* ---- _INIT_0 @0x22fd4 (Ghidra 0x32fd4; .init_array[0] = 0x22fd5) -------- */

/* Global u8 @0x1066e8 (GOT slot 0x79404, addend: lit 0x56422 + pc crudo
 * 0x22fe2 @0x22fde; la doc contract_combate §1692 lo lista como
 * "myGEM (int)" por via distinta — ahi 0x79400 es myGEM, 0x79404 es
 * ESTE byte). Consumidor: drawLoadStatus @0x32a00 usa el byte como
 * INDICE de strtable para el texto del tip de la pantalla de carga. */
static uint8_t g_tip_index;

/* _INIT_0 @0x22fd4..0x22fe4: push {r3,lr}; movs r0,#0x42; bl 0x6baf4
 * (getRandom); ldr r3,[pc,#8] + add r3,pc + ldr r3,[r3] (slot 0x79404
 * -> 0x1066e8); strb r0,[r3]; pop. En el port: init_array se ejecuta
 * al cargar la .so; aqui se llama al inicio de boot_init (adaptacion
 * documentada) y el op CLI bootinit0 la invoca directamente para el
 * golden. NOTA: el valor NO es "siempre 0" (correccion de la nota
 * previa en draw_load_status y docs/globals.md): getRandom(0x42)
 * devuelve un indice aleatorio en [0, 0x42). El wiring del texto
 * (TIP_TEXT_i -> num de strtable, valores de ae en <clinit> del dex
 * sin encoded_values salvo 4/2656) queda PENDIENTE: el port mantiene
 * TIP_TEXT_0 fijo hasta resolver el mapping. */
void boot_init_tip_index(void)
{
    g_tip_index = (uint8_t)rng_get(0x42);   /* movs r0,#0x42; bl 0x6baf4 */
}

int boot_get_tip_index(void) { return g_tip_index; }

static uint8_t g_locale_type;
int boot_set_locale_type(const char *locale)
{
    uint8_t v = 0;
    if (!strcmp(locale, "ko_KR") || !strcmp(locale, "ko"))
        v = 1;
    else if (!strcmp(locale, "ja_JP") || !strcmp(locale, "ja"))
        v = 2;
    g_locale_type = v;
    return v;
}

/* m_bTouchPhone @0x1d640c: byte de estado touch (via GOT 0x79dd8).
 * setTouchPhone @0x691a4: strb r0 -> global (cast u8 @0x691aa).
 * isThisTouchPhone @0x691b4: ldrb plano del global (sin sign-extension
 * @0x691ba). isTouchScreenSupport @0x691a0: constante 1 (movs r0,#1). */
static uint8_t g_touch_phone;
void boot_set_touch_phone(int v)
{
    g_touch_phone = (uint8_t)v;
}
int boot_is_this_touch_phone(void)
{
    return g_touch_phone;
}
int boot_is_touch_screen_support(void)
{
    return 1;
}

/* getPlatformVersion @ELF 0x1ce4c..0x1ce54 (Ghidra 0x2ce4c): movs r0,#5
 * + bl 0x1b07c (getPlatformInstance(5) via JNI) — devuelve el string de
 * version. En el port el valor es el versionName del APK original
 * (adaptacion documentada). */
const char *boot_get_platform_version(void)
{
    return "1.0.2";
}

/* setLogoStatus @ELF 0x28d90..0x28d98 (Ghidra 0x38d90): strb r0 ->
 * global (cast u8, via GOT 0x79324). getLogoStatus @0x28da0..0x28dac:
 * ldrb + sign-extension (lsls/asrs #0x18 @0x28da8-c) -> s8. El port
 * guarda el estado en b->logo_status y recibe el global por puntero
 * (patron boot pair de u88). */
void boot_set_logo_status(int *g, int v)
{
    *g = (uint8_t)v;
}
int boot_get_logo_status(const int *g)
{
    return (int8_t)(uint8_t)*g;
}

/* --- u-BM5.79: buffers de render GLES (contract_render §1, u242) ---
 * Ver boot.h para contratos, erratas y el mapa de celdas/hooks. --- */

void boot_create_back_buffer(BootRenderBuffers *rb, void *img_obj,
                             int a2, int a3)
{
    unsigned int tex;

    if (!rb)
        return;
    tex = rb->jni_create_bitmap_image
              ? (unsigned int)rb->jni_create_bitmap_image(rb->ud, a2, a3)
              : 0;                       /* bl 0x1cbd8 @0x6e348 */
    if (rb->gl_make_texture)
        rb->gl_make_texture(rb->ud, img_obj, (int)tex); /* bl 0x6c8a8 */
    if (rb->gen_framebuffers) {          /* @0x6e358-62 */
        rb->gen_framebuffers(rb->ud, 1, &rb->back_frame);
    }
    if (rb->bind_framebuffer)            /* @0x6e362-8 */
        rb->bind_framebuffer(rb->ud, 0x8d40, rb->back_frame);
    if (rb->gen_renderbuffers) {         /* @0x6e36c-8 */
        rb->gen_renderbuffers(rb->ud, 1, &rb->back_render);
    }
    if (rb->bind_renderbuffer)           /* @0x6e378-80 */
        rb->bind_renderbuffer(rb->ud, 0x8d41, rb->back_render);
    if (rb->framebuffer_texture2d) {     /* @0x6e380-92: tex = *(*(img_obj));
                                          * el hook gl_make_texture del port
                                          * escribe el handle en
                                          * **(int**)img_obj (cadena doble
                                          * del asm, fiel) */
        unsigned int handle =
            *(const unsigned int *)(const void *)*(const void **)img_obj;

        rb->framebuffer_texture2d(rb->ud, 0x8d40, 0x8ce0, 0xde1, handle, 0);
    }
    if (rb->check_framebuffer_status) {  /* @0x6e392-a0 */
        int st = rb->check_framebuffer_status(rb->ud, 0x8d40);

        if (st == 0x8cd5) {              /* COMPLETE @0x6e39c-3ae */
            if (rb->gl_clear)
                rb->gl_clear(rb->ud, 0x82 << 7);        /* 0x4100 @0x6e3ae-b2 */
            if (rb->set_current_buffer)  /* bl 0x6e1f0 @0x6e3bc */
                rb->set_current_buffer(rb->ud, 2, a2, a3);
        } else if (rb->log_print) {      /* @0x6e39e-a8: log y RETURN */
            rb->log_print(rb->ud, 4, "KEY_STR_1940",
                          "\xeb\xb2\x84\xed\x8d\xbc \xec\x83\x9d\xec\x84\xb1"
                          " \xec\x8b\xa4\xed\x8c\xa8!!!\n");
        }
    }
}

static void boot_delete_buffer_pair(BootRenderBuffers *rb, int arg,
                                    unsigned int *render, unsigned int *frame)
{
    if (arg == 0)                        /* @0x6e182-4 */
        return;
    if (rb->gl_destroy_texture)
        rb->gl_destroy_texture(rb->ud, arg);            /* bl 0x6cc84 */
    if (rb->delete_renderbuffers) {     /* blx 0x1af44 @0x6e196 */
        rb->delete_renderbuffers(rb->ud, 1, render);
    }
    *render = 0;                        /* str r5(0) @0x6e19a */
    if (rb->delete_framebuffers) {      /* blx 0x1af50 @0x6e1a6 */
        rb->delete_framebuffers(rb->ud, 1, frame);
    }
    *frame = 0;                         /* str r5(0) @0x6e1aa */
}

void boot_delete_back_buffer(BootRenderBuffers *rb, int arg)
{
    if (!rb)
        return;
    boot_delete_buffer_pair(rb, arg, &rb->back_render, &rb->back_frame);
}

void boot_delete_temp_buffer(BootRenderBuffers *rb, int arg)
{
    if (!rb)
        return;
    boot_delete_buffer_pair(rb, arg, &rb->temp_render, &rb->temp_frame);
}

/* ===== paintGame2 @0x22ec4 + paintGame @0x230e4 (u-D6; trazado en boot.h
 * y docs/c05_fase2_retrazado.md §104) ===== */

/* Arbol 0x22eee..0x22f24 del caso 4: gameMenuPaint 0x420b8 si el byte
 * (s8)0x10ea41 esta en el conjunto; gamePlayingPaint 0x55f80 si no. */
static int bpg_menu_painted(unsigned char s)
{
    if ((signed char)s < 0)
        return 0;
    if (s <= 2 || s == 0x15 || s == 0x1b || s == 0x1d)
        return 1;
    if (s <= 5)
        return s >= 4;          /* 3: r2 = 0xffffffff -> playing; 4/5: menu */
    return s == 0x21 || s == 0x22;
}

void boot_paint_game2(BootPaintState *st, const BootPaintEnv *env)
{
    switch (st->play_status - 1) {          /* 0x22ed4..0x22eda + jt 0x22ede */
    case 0:
        env->open_paint(env->ud);           /* 0x22f2a */
        break;
    case 1:
        env->game_playing_paint(env->ud);   /* 0x22ee2 */
        break;
    case 2:
        env->draw_load_status(env->ud);     /* 0x22ee8 */
        break;
    case 3:                                 /* 0x22eee: arbol de 0x10ea41 */
        if (bpg_menu_painted(st->mode_10ea41))
            env->game_menu_paint(env->ud);
        else
            env->game_playing_paint(env->ud);
        break;
    default:
        break;                              /* 0x22ed8 bhi 0x22f2e */
    }
    env->draw_front_screen_effect(env->ud); /* 0x22f2e SIEMPRE */
    if (st->fade)
        st->fade--;                         /* 0x22f3c */
    if (!st->fade)
        st->byte_106700 = 0;                /* 0x22f44 + 0x22f48 (store SIEMPRE) */
    st->byte_110004 = 1;                    /* 0x22f4e */
    st->popup_1066f8 = 0;                   /* 0x22f56 */
    env->draw_touch_effect(env->ud);        /* 0x22f5e */
    env->init_touch_event(env->ud);         /* 0x22f62 */
    env->play2(env->ud);                    /* 0x22f66 */
}

void boot_paint_game(BootPaintState *st, const BootPaintEnv *env)
{
    boot_paint_game2(st, env);              /* 0x230e6 */
    if (st->spawn_flag) {                   /* 0x230f2 */
        st->spawn_flag = 0;                 /* 0x230f6 */
        env->spawn_my_unit(env->ud);        /* 0x230fa */
    }
}

/* ===== GameMainInit @0x23098 (u-D7; trazado en boot.h y §105) ===== */

void boot_game_main_init(GameMainInitState *st, const char *lang,
                         const GameMainInitEnv *env)
{
    if (env->gl_init)                       /* 0x230ba GL_Init @0x6c7b0 */
        env->gl_init(env->ud, st->scrwidth, st->scrheight,
                     st->real_lcd_width, st->real_lcd_height);
    if (env->gl_font_init)                  /* 0x230be GL_FontInit 0x6c2b8 */
        env->gl_font_init(env->ud);
    /* startGameInit @0x22934: slice observable (los init de dispositivo/
     * red no corren en host; ver boot_init para la misma adaptacion). */
    st->locale = boot_set_locale_type(lang ? lang : "");  /* 0x22936 */
    st->game_menu_status = (st->locale == 1) ? 1 : 4;     /* 0x22990-98 */
    st->game_play_status = 1;                             /* 0x2299c-e */
}
