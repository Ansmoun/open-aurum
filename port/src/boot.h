/* boot.h — arranque 1:1 de AurumBladeEX (rebanada R1 del ROADMAP).
 *
 * Secuencia original (direcciones en espacio Ghidra = ELF + 0x10000):
 *   ndkOpenGLDraw @0x2b398 = updateGame() + paintGame() por frame.
 *   GameMainInit @0x33098 -> startGameInit @0x32934: setLocaleType
 *     (ko_KR/ko->1, ja_JP/ja->2, resto->0); locale 1 ->
 *     setGameStatusGameMenu(1) (violencia), resto -> (4) (logo OddyArts);
 *     setGamePlayStatus(1) (0x106758).
 *   paintGame2 @0x32ec4 (jumptable de gamePlayStatus, ELF 0x22ede):
 *     playStatus 1 -> openPaint @0x50ccc (jumptable de gameMenuStatus
 *     0x10edec); playStatus 3 -> drawLoadStatus @0x32a00.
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
 * total" por frame. */
void boot_golden_run_load(const char *assets_root, int load_type, int frames);

/* setProcessTime @0x61d9c: guarda el reloj 64-bit del sistema (en el
 * original bl 0x6c050; el port lo recibe como argumento) en rec[0]=lo,
 * rec[1]=hi (record via GOT 0x795d8). getProcessTime @0x61db4: resta
 * 64-bit now - rec (subs + sbcs) y devuelve -1 si now >= rec (bit 63
 * de la resta en 0) y 0 si now < rec. */
void boot_set_process_time(int32_t *rec, int32_t now_lo, int32_t now_hi);
int boot_get_process_time(const int32_t *rec, int32_t now_lo, int32_t now_hi);

#endif
