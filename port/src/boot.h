/* boot.h — arranque 1:1 de AurumBladeEX (rebanada R1 del ROADMAP).
 *
 * Secuencia original (direcciones en espacio Ghidra = ELF + 0x10000):
 *   ndkOpenGLDraw @0x2b398 = updateGame() + paintGame() por frame.
 *   GameMainInit @0x23098 (re-trazado u314, capstone): GL_Init @0x6c7b0
 *     (*SCRWIDTH 0x1ec190 GOT 0x791f8, *SCRHEIGHT 0x1ec18c GOT 0x79200,
 *     *REAL_LCD_WIDTH 0x1ec1a0 GOT 0x791f4, *REAL_LCD_HEIGHT 0x1ec19c
 *     GOT 0x791fc; addends verificados) + GL_FontInit @0x6c2b8 +
 *     startGameInit @0x22934 (setLocaleType
 *     (ko_KR/ko->1, ja_JP/ja->2, resto->0); locale 1 ->
 *     setGameStatusGameMenu(1) (violencia), resto -> (4) (logo OddyArts);
 *     setGamePlayStatus(1) (0x106758)).
 *   paintGame2 @0x32ec4 (re-trazado u-D6, §104): jumptable de
 *     (gamePlayStatus 0x106758)-1 (case_uqi tabla 0x22ede): 1 -> openPaint
 *     @0x50ccc; 2 -> gamePlayingPaint 0x55f80; 3 -> drawLoadStatus
 *     @0x32a00; 4 -> arbol de *(u8*)0x10ea41 (NO gameMenuStatus 0x10edec —
 *     errata corregida; el gate BGM de optionDataKey §102 usa el MISMO
 *     global); tras el switch SIEMPRE: drawFrontScreenEffect 0x67a04,
 *     fade 0x106701--, 0x110004=1, 0x1066f8=0, drawTouchEffect,
 *     initTouchEvent, play2. Port 1:1 con hooks: boot_paint_game2/
 *     boot_paint_game (seccion u-D6 al final de esta cabecera).
 *   updateGame2 @0x32d0c: playStatus 3 -> updateLoad @0x32b90.
 *
 * Estados del boot (gameMenuStatus): 1=violencia -> 4=logo OddyArts ->
 *   carga (playStatus 3, pasos 0..8) -> 6=titulo animado -> 7=menu.
 * En locale no-coreano (el caso del APK es) el arranque entra directo en 4.
 *
 * Ritmo: el original corre el paint a 20fps (el GLSurfaceView mide el dt de
 * ndkOpenGLDraw y duerme hasta 50ms), asi que aqui 1 llamada a boot_frame =
 * 1 frame = 50ms de reloj virtual; handleLogo @0x38db4 usa getProcessTime
 * (ms reales) y aqui se mide sobre ese reloj virtual (identico en ventana a
 * 20Hz, determinista en --png).
 */
#ifndef BOOT_H
#define BOOT_H

#include "raster.h"
#include "uitext.h"

typedef struct Audio Audio;
typedef struct Boot Boot;

/* startGameInit @0x32934 + setGameStatusGameMenu @0x39eac (case 4 o 1). */
Boot *boot_init(const char *assets_root, Audio *audio);
void boot_free(Boot *b);

/* 1 frame: updateGame2 @0x32d0c (updateLoad si playStatus 3) + openPaint
 * @0x50ccc / drawLoadStatus @0x32a00 (paintGame2 @0x32ec4). */
void boot_frame(Boot *b, Canvas *vp, UiTextList *text);

/* gameTitleTouch @0x3a4d0 / gameTitleKey @0x3a4ac: play(0x1c) +
 * setGameStatusGameMenu(7). Solo actua en estado 6 con counter > 0x2d
 * (openPaint @0x50ccc solo las llama en esa ventana). */
void boot_confirm(Boot *b);

/* setGameStatusGameMenu(7) ejecutado: handover al menu principal. */
int boot_finished(const Boot *b);

/* _INIT_0 @0x22fd4 (.init_array[0], u-D2): *(u8*)0x1066e8 (GOT 0x79404)
 * = (u8)getRandom(0x42) bl 0x6baf4 — indice aleatorio en [0, 0x42) del
 * tip de la pantalla de carga (drawLoadStatus @0x32a00 lo usa como
 * indice de strtable). En el original corre al cargar la .so; el port
 * lo llama en boot_init y el op CLI bootinit0 lo invoca directo para el
 * golden. El mapping TIP_TEXT_i -> num de strtable (ae.<clinit> del
 * dex, sin encoded_values) queda PENDIENTE. */
void boot_init_tip_index(void);
int boot_get_tip_index(void);

/* setGameStatusGameMenu(6) @0x39eac: volver al titulo desde el menu
 * (mainMenuKey @0x3a324 con tecla back / mainMenuTouch zona cancel). El
 * original resetea counter y relanza el BGM: la animacion del titulo se
 * repite completa. El Boot se reusa (no boot_init: no re-corre logos). */
void boot_reenter_title(Boot *b);

/* Golden CLI de drawLoadStatus @0x32a00 (verificacion offline, golden u68):
 * carga base_24 (elem 24 de loadBaseImg @0x70288) y pinta la pantalla de
 * carga con paso/total dados. Devuelve 0 OK, -1 si falta el PNG. */
int boot_golden_load_status(const char *assets_root, Canvas *vp, int paso,
                            int total, UiTextList *text);

/* Golden CLI de la secuencia de carga (golden u69): setLoadType @0x32884
 * + updateLoad @0x32b90 (tail paso++ @0x22cc8) sobre boot_frame con el
 * reloj virtual 20fps. Una linea "STATE f playStatus menuStatus paso
 * total" por frame. confirm_at >= 0: boot_confirm automatico en el frame
 * (paint_counter, 1-based) dado — gameTitleKey @0x2a4ac / gameTitleTouch
 * @0x2a4d0 (golden u94); el STATE lleva un 6o campo: finished. */
void boot_golden_run_load(const char *assets_root, int load_type, int frames,
                          int confirm_at);

/* Golden CLI del logo (golden u95): handleLogo @0x38db4 (fade in +0xf,
 * hold, fade out -0xf) via drawViolence @0x3a7f0 (hold 3000) /
 * drawOddyArtsLogo @0x38e3c (hold 2000, setLoadType(0) al completar).
 * Una linea "LOGO f playStatus menuStatus paso total logoStatus
 * logoAlpha" por frame. */
void boot_golden_run_logo(const char *assets_root, int load_type, int frames);

/* Golden CLI de drawPublishLogo @0x2a4e8 (u-D1): fuerza estado 3
 * (tmpImg = img/tmp/logo1.png, logoStatus intacto, logoAlpha 0) y corre
 * openPaint N frames con counter reiniciado a 0 y el reloj virtual 50ms
 * por frame. Una linea "PUB f counter logoAlpha menuStatus chk" por
 * frame (chk = checksum de los bytes RGBA del canvas, el espejo replica
 * fill + draws con PIL). */
void boot_golden_run_publish(const char *assets_root, int frames);

/* Golden CLI de startGameInit @0x32934 / setLocaleType @0x1cdb8 (golden
 * u96): fija LANG (NULL = unsetenv) y corre boot_init. Una linea "INIT
 * locale menuStatus playStatus paso total tmpW tmpH logoStatus
 * logoAlpha"; locale via boot_set_locale_type (strcmp exacto contra
 * "ko_KR"/"ko" -> 1, "ja_JP"/"ja" -> 2, resto 0; strings ELF
 * 0x74beb-0x74bfa); menuStatus 1 (violencia, img/open/open_3.png) si
 * locale 1, 4 (logo OddyArts, img/tmp/logo2.png) en el resto. */
void boot_golden_run_init(const char *assets_root, const char *lang);

/* setProcessTime @0x61d9c: guarda el reloj 64-bit del sistema (en el
 * original bl 0x6c050; el port lo recibe como argumento) en rec[0]=lo,
 * rec[1]=hi (record via GOT 0x795d8). getProcessTime @0x61db4: resta
 * 64-bit now - rec (subs + sbcs) y devuelve el ELAPSED (no un booleano):
 * r0:r1 = lo:hi del elapsed; si la resta es negativa, (0,0) (asrs/mvns/
 * ands @0x61dc8-0x61dd0, verificado por bytes en u-D1). La variante _ex
 * expone el par r0:r1 completo para drawPublishLogo fase 2. */
void boot_set_process_time(int32_t *rec, int32_t now_lo, int32_t now_hi);
int boot_get_process_time(const int32_t *rec, int32_t now_lo, int32_t now_hi);
void boot_get_process_time_ex(const int32_t *rec, int32_t now_lo,
                              int32_t now_hi, int32_t *out_lo,
                              int32_t *out_hi);

/* setLocaleType @0x1cdb8: strcmp exacto contra "ko_KR"/"ko" -> 1,
 * "ja_JP"/"ja" -> 2, resto 0 (strings ELF 0x74beb-0x74bfa); guarda el
 * byte en el global @0x202628 (GOT 0x7921c) y devuelve el valor.
 * startGameInit @0x32934 lo llama con el locale via JNI; aqui boot_init
 * le pasa LANG (adaptacion documentada). */
int boot_set_locale_type(const char *locale);

/* Estado touch (m_bTouchPhone @0x1d640c, byte via GOT 0x79dd8):
 * setTouchPhone @0x691a4 (strb, cast u8), isThisTouchPhone @0x691b4
 * (ldrb plano, sin sign-extension) e isTouchScreenSupport @0x691a0
 * (constante 1). El escritor real es el lado JNI del APK. */
void boot_set_touch_phone(int v);
int boot_is_this_touch_phone(void);
int boot_is_touch_screen_support(void);

/* getPlatformVersion @0x1ce4c: getPlatformInstance(5) via JNI en el
 * original; aqui devuelve el versionName del APK ("1.0.2",
 * adaptacion documentada). drawGameTitle lo pinta en (5,5). */
const char *boot_get_platform_version(void);

/* Estado del logo (global via GOT 0x79324): setLogoStatus @0x28d90
 * (strb, cast u8) y getLogoStatus @0x28da0 (ldrb + sign-extension
 * lsls/asrs #0x18 -> s8). El port guarda el estado en b->logo_status
 * (Boot) y el golden recibe el global por puntero. */
void boot_set_logo_status(int *g, int v);
int boot_get_logo_status(const int *g);

/* --- u-BM5.79: buffers de render GLES (contract_render §1, u242) ---
 * createBackBuffer @0x6e33c (172 B) + deleteBackBuffer @0x6e180 (56 B) +
 * deleteTempBuffer @0x6e1b8 (56 B). Las 3 SIN callers BL (blsweep 0,
 * patrón vtable-callback; NO reclasificar OMITIDA red unilateralmente).
 * Globals (celdas u32; slots .got verificados con pyelftools:
 * 0x79e84->0x1ec178 back_render, 0x79e88->0x1ec17c back_frame,
 * 0x79e8c->0x1ec170 temp_render, 0x79e90->0x1ec174 temp_frame).
 * ERRATA §1.2/§1 intro: el gate del status es AL REVÉS y sin exit —
 * status == 0x8cd5 (COMPLETE) -> glClear(0x4100, no 0x41000; callee
 * glClear @PLT 0x1acd4, no exit) + GL_SetCurrentBuffer(2, a2, a3);
 * status != 0x8cd5 -> __android_log_print(4, "KEY_STR_1940" @0x72320,
 * "버퍼 생성 실패!!!\n" @0x77568) y RETURN sin clear ni SetCurrentBuffer.
 * ERRATA §1.3: GL_DestroyTexture recibe el ARG de la función, no
 * *(0x79e84). OJO anchors delete: los lits 0xbcf4/0xbce4 (back) y
 * 0xbcc4/0xbcb4 (temp) resuelven a .data 0x7eb84-0x7eb92 (sin
 * reubicación, fichero 0xd342d341...): se modelan como las celdas
 * gemelas del create (hipótesis, el contrato ya la marcaba). */
typedef struct BootRenderBuffers {
    unsigned int back_render;    /* 0x1ec178 */
    unsigned int back_frame;     /* 0x1ec17c */
    unsigned int temp_render;    /* 0x1ec170 */
    unsigned int temp_frame;     /* 0x1ec174 */
    void *ud;
    /* hooks GLES/JNI (NULL = el paso se omite; en el binario son PLT) */
    int (*jni_create_bitmap_image)(void *ud, int a, int b); /* 0x1cbd8 */
    void (*gl_make_texture)(void *ud, void *img_obj, int handle); /* 0x6c8a8 */
    void (*gl_destroy_texture)(void *ud, int handle);       /* 0x6cc84 */
    void (*gen_framebuffers)(void *ud, int n, unsigned int *cell);
    void (*bind_framebuffer)(void *ud, int target, unsigned int name);
    void (*gen_renderbuffers)(void *ud, int n, unsigned int *cell);
    void (*bind_renderbuffer)(void *ud, int target, unsigned int name);
    void (*framebuffer_texture2d)(void *ud, int target, int attachment,
                                  int textarget, unsigned int tex, int level);
    int (*check_framebuffer_status)(void *ud, int target);
    void (*delete_renderbuffers)(void *ud, int n, unsigned int *cell);
    void (*delete_framebuffers)(void *ud, int n, unsigned int *cell);
    void (*gl_clear)(void *ud, int mask);
    void (*log_print)(void *ud, int prio, const char *tag, const char *msg);
    void (*set_current_buffer)(void *ud, int mode, int w, int h); /* 0x6e1f0 */
} BootRenderBuffers;

/* createBackBuffer @0x6e33c: JNI_CreateBitmapImage(a2, a3) ->
 * GL_MakeTexture(img_obj, ret) (en el port, el hook escribe el handle
 * en *(int*)img_obj; el asm lo lee como *(*(img_obj)) para
 * glFramebufferTexture2DOES). Tras el status: ver errata arriba. */
void boot_create_back_buffer(BootRenderBuffers *rb, void *img_obj,
                             int a2, int a3);

/* deleteBackBuffer @0x6e180 / deleteTempBuffer @0x6e1b8 (gemelas byte a
 * byte): arg == 0 -> nada; si no, GL_DestroyTexture(arg) +
 * deleteRenderbuffers(1, &render) + render = 0 + deleteFramebuffers(1,
 * &frame) + frame = 0 (back o temp segun la función). */
void boot_delete_back_buffer(BootRenderBuffers *rb, int arg);
void boot_delete_temp_buffer(BootRenderBuffers *rb, int arg);

#endif

/* ===== paintGame2 @0x22ec4 + paintGame @0x230e4 (u-D6, trazado §104) =====
 *
 * paintGame2 (ELF 0x22ec4..0x22f6a): switch sobre (gamePlayStatus 0x106758,
 * GOT 0x793d0) - 1 con case_uqi 0x6e990 (tabla @0x22ede = 26 02 05 08):
 *   playStatus 1 -> openPaint 0x40ccc; 2 -> gamePlayingPaint 0x55f80;
 *   3 -> drawLoadStatus 0x22a00; 4 -> arbol sobre *(u8*)0x10ea41 (GOT
 *   0x793d4; NO es gameMenuStatus 0x10edec — errata de la cabecera vieja):
 *   gameMenuPaint 0x420b8 si el byte ∈ {0,1,2,4,5,0x15,0x1b,0x1d,0x21,0x22},
 *   gamePlayingPaint 0x55f80 en los demas (arbol 0x22eee..0x22f24);
 *   default (0 o >4): nada.
 * SIEMPRE despues (0x22f2e..): drawFrontScreenEffect 0x67a04; byte fade
 *   0x106701 (GOT 0x7943c): si !=0 decrementa y store SIEMPRE; al llegar a
 *   0 pone *(u8*)0x106700 (GOT 0x7940c) = 0 (tambien si ya era 0); luego
 *   *(u8*)0x110004 (GOT 0x79440) = 1; *(u8*)0x1066f8 (GOT 0x79254, el
 *   popup draw_flag de optionDataKey §102) = 0; drawTouchEffect 0x22e6c;
 *   initTouchEvent 0x22e50; play2 0x58b64.
 * paintGame (ELF 0x230e4..0x230fe): bl paintGame2; si *(u8*)0x10fedc
 *   (GOT 0x79450) != 0 -> lo pone a 0 y bl spawnMyUnit 0x5b898.
 * Ancla GOT de la funcion: r4 = *(0x22f6c) + 0x22ed2 = 0x79eb4 (pc SIN
 * align-down, mismo metodo que §102/u-D3).
 */
typedef struct BootPaintState {
    int play_status;            /* *(u32*)0x106758 */
    unsigned char mode_10ea41;  /* *(u8*)0x10ea41: selector del arbol caso 4 */
    unsigned char fade;         /* *(u8*)0x106701 */
    unsigned char byte_106700;  /* *(u8*)0x106700 */
    unsigned char byte_110004;  /* *(u8*)0x110004 */
    unsigned char popup_1066f8; /* *(u8*)0x1066f8 */
    unsigned char spawn_flag;   /* *(u8*)0x10fedc (solo paintGame) */
} BootPaintState;

typedef struct BootPaintEnv {
    void (*open_paint)(void *ud);               /* 0x40ccc */
    void (*game_playing_paint)(void *ud);       /* 0x55f80 */
    void (*draw_load_status)(void *ud);         /* 0x22a00 */
    void (*game_menu_paint)(void *ud);          /* 0x420b8 */
    void (*draw_front_screen_effect)(void *ud); /* 0x67a04 */
    void (*draw_touch_effect)(void *ud);        /* 0x22e6c */
    void (*init_touch_event)(void *ud);         /* 0x22e50 */
    void (*play2)(void *ud);                    /* 0x58b64 */
    void (*spawn_my_unit)(void *ud);            /* 0x5b898 */
    void *ud;
} BootPaintEnv;

void boot_paint_game2(BootPaintState *st, const BootPaintEnv *env);
void boot_paint_game(BootPaintState *st, const BootPaintEnv *env);

/* ===== u-D7: GameMainInit @0x23098 (ELF 0x23098..0x230c6) =====
 * GameMainInit = GL_Init @0x6c7b0 (*SCRWIDTH, *SCRHEIGHT,
 *   *REAL_LCD_WIDTH, *REAL_LCD_HEIGHT) + GL_FontInit @0x6c2b8 +
 *   startGameInit @0x22934.
 * Anclas GOT verificadas por reloc (R_ARM_RELATIVE, contenido del .got):
 *   0x230c8+0x230a0 = 0x791f8 -> SCRWIDTH  0x1ec190
 *   0x230cc+0x230a8 = 0x79200 -> SCRHEIGHT 0x1ec18c
 *   0x230d0+0x230b0 = 0x791f4 -> REAL_LCD_WIDTH  0x1ec1a0
 *   0x230d4+0x230b8 = 0x791fc -> REAL_LCD_HEIGHT 0x1ec19c
 * startGameInit @0x22934 (re-verificado insn a insn): setLocaleType
 *   0x1cdb8 (strb del retorno en global @0x22946), setDeviceType(3)
 *   0x6c0a0, cero de contadores, GRP_Init 0x697b4, getVibLevel 0x58c7c,
 *   0x96=150 y byte 1 a globals, setPhoneInfo 0x60198,
 *   initGameNetworkFile 0x6b498, initFunction 0x225b0, initSound 0x5888c,
 *   loadOption 0x4f0d4; luego locale==1 -> setGameStatusGameMenu(1)
 *   0x29eac, resto -> (4); setGamePlayStatus(1) 0x22850; MC_fsIsExist
 *   0x6c00e (string .rodata). Los init de dispositivo/red/red no son
 *   observables en host (adaptacion, como en boot_init); el slice
 *   observable completo es el que replica boot_game_main_init.
 * Entre GameMainInit y paintGame: updateGame @0x230d8 = updateTimeCount
 *   0x22d40 + updateGame2 0x22d0c (ya citado en la cabecera).
 */
typedef struct GameMainInitState {
    int scrwidth;        /* *SCRWIDTH 0x1ec190 */
    int scrheight;       /* *SCRHEIGHT 0x1ec18c */
    int real_lcd_width;  /* *REAL_LCD_WIDTH 0x1ec1a0 */
    int real_lcd_height; /* *REAL_LCD_HEIGHT 0x1ec19c */
    int locale;          /* retorno de setLocaleType (global @0x22946) */
    int game_menu_status; /* setGameStatusGameMenu: locale==1 ? 1 : 4 */
    int game_play_status; /* setGamePlayStatus(1) */
} GameMainInitState;

typedef struct GameMainInitEnv {
    void (*gl_init)(void *ud, int w, int h, int lcd_w, int lcd_h);
    void (*gl_font_init)(void *ud);
    void *ud;
} GameMainInitEnv;

void boot_game_main_init(GameMainInitState *st, const char *lang,
                         const GameMainInitEnv *env);
