/* sceneinput.h — input de cutscene y dialogo (unidades u74-u76, carril
 * B2 BRAVO).
 *
 * Port 1:1 de las 3 funciones FALTANTE
 * (docs/fase0_eventos_cutscene.md §2 "Cutscene: salto" y "Dialogo"):
 *
 *   cutSceneKey   @0x57244 (Ghidra; ELF 0x47244, 0x30 B) — leaf
 *   cutSceneTouch @0x5720c (Ghidra; ELF 0x4720c, 0x38 B)
 *   dialogTouch   @0x5aae8 (Ghidra; ELF 0x4aae8, 0xc4 B)
 *
 * Verificacion 1:1 (metodologia del admin 2026-12-12): ASM Thumb
 * desensamblado (capstone) completo; el orden de escrituras/ramas sale
 * del ASM, no del pdc.
 *
 * Globals del original (todas ELF; forma Ghidra = +0x10000):
 *   cutSceneKey (slots GOT 0x89254/0x89258/0x894e8):
 *     0x1066f8  char bKey (gate != 0; la misma de ingamemenu/touchevent)
 *     0x1066f4  s32  keyCode (== 0x23 sostenida)
 *     0x106988  char skip (se escribe 1)
 *   cutSceneTouch (slot GOT 0x891f8):
 *     0x1ec190  s32 ancho de pantalla (rect x = *screen_w - 0x4b)
 *   dialogTouch (ancla r4 = 0x89eb4, la misma de la familia quest book;
 *     slots 0x899e8/0x891f8/0x89200/0x89524/0x89528/0x89420/0x893a4/
 *     0x89378):
 *     0x110938  s32 contador (gate: procede si < 1, cmp/bgt @0x4ab04)
 *     0x1ec190  s32 ancho (rect1 x = w - 0x4b; rect2 w = w)
 *     0x1ec18c  s32 alto (rect2 h)
 *     0x110953  char flag 1 (gate != 0 -> return, cmp/bne @0x4ab48)
 *     0x110952  char flag 2 (gate != 0 -> return, cmp/bne @0x4ab52)
 *     0x116508  event board (arg1 de putEvent; el valor del slot es el
 *               puntero: ldr r0,[r4,off] SIN deref extra @0x4ab68)
 *     0x1109c0  s32 dialog_store (arg5 de putEvent, en pila @0x4ab70)
 *     0x110f00  char saved_status (setGameStatusGamePlaying((s8)*p)
 *               ldrsb @0x4ab7e)
 *
 * Hooks (citas ELF = bl en el ASM; Ghidra = +0x10000):
 *   getTouchEvent      @0x22e24   readyTouchPress @0x22d60
 *   closePointToRect   @0x22fac   pressTouchKeyEvent @0x22f88
 *   clearAllDialogEmoticon @0x4a68c   nextDialogSetting @0x4a6b8
 *   clearDialogBuffer  @0x4a71c   putEvent @0x245dc
 *   setGameStatusGamePlaying @0x4a8c4
 *
 * Quirk de retorno verificado en ASM (el binario manda; los callers
 * parecen ignorarlo, se replica 1:1 via out-params):
 *   - cutSceneTouch: pop {r0,r1,...} del push inicial — devuelve (x,y)
 *     originales si readyTouchPress != 0; si no, sp[0]/sp[4] se
 *     sobreescriben con (0x4b, 0x23) @0x47228/0x4722e -> devuelve
 *     (0x4b, 0x23) siempre que llegue al rect.
 *   - dialogTouch: igual — (x,y) originales si los gates tempranos
 *     cortan; (0x4b, 0x23) si el tap cae en el rect de salto (los str a
 *     sp @0x4ab14/0x4ab1a ya ocurrieron); (w, h) de pantalla en CUALQUIER
 *     otro camino que alcance el segundo rect (los str @0x4ab2e/0x4ab36
 *     sobreescriben antes del closePointToRect @0x4ab3a).
 *
 * Sin inventar: hooks inyectables (NULL = llamada omitida, documentado
 * por caso). El cableado en rayapp.c/Makefile es del COORDINADOR
 * (PREGUNTA ref: rayapp.c).
 */
#ifndef SCENEINPUT_H
#define SCENEINPUT_H

#include <stdint.h>

typedef struct SceneInput SceneInput;

struct SceneInput {
    /* globals inyectables (direcciones ELF citadas arriba) */
    const uint8_t *bkey_1066f8;    /* cutSceneKey gate */
    const int *keycode_1066f4;     /* cutSceneKey == 0x23 */
    uint8_t *skip_106988;          /* cutSceneKey escribe 1 */
    const int *screen_w_1ec190;    /* cutSceneTouch + dialogTouch */
    const int *screen_h_1ec18c;    /* dialogTouch rect2 h */
    const int *counter_110938;     /* dialogTouch gate < 1 */
    const uint8_t *flag1_110953;   /* dialogTouch gate != 0 */
    const uint8_t *flag2_110952;   /* dialogTouch gate != 0 */
    void *ev_board_116508;         /* putEvent arg1 (puntero) */
    const int *dialog_store_1109c0;/* putEvent arg5 */
    const char *saved_status_110f00;/* setGameStatusGamePlaying((s8)*p) */

    /* hooks a funciones del original */
    const uint8_t *(*get_touch_event)(void);          /* @0x22e24 */
    int (*ready_touch_press)(void);                   /* @0x22d60 */
    int (*close_point_to_rect)(int px, int py, int x, int y, int w, int h);
                                                      /* @0x22fac */
    void (*press_touch_key_event)(int key);           /* @0x22f88 */
    void (*clear_all_dialog_emoticon)(void);          /* @0x4a68c */
    int (*next_dialog_setting)(void);                 /* @0x4a6b8 */
    void (*clear_dialog_buffer)(void);                /* @0x4a71c */
    void (*put_event)(void *board, int a2, int a3, int a4, int a5);
                                                      /* @0x245dc */
    void (*set_game_status_game_playing)(int st);     /* @0x4a8c4 */

    /* registro para el golden */
    int ptke_count;                /* pressTouchKeyEvent */
    int last_ptke_key;
    int cae_count;                 /* clearAllDialogEmoticon */
    int nds_count;                 /* nextDialogSetting */
    int last_nds_ret;
    int cdb_count;                 /* clearDialogBuffer */
    int pe_count;                  /* putEvent */
    int last_pe_a2, last_pe_a3, last_pe_a4, last_pe_a5;
    int sgsp_count;                /* setGameStatusGamePlaying */
    int last_sgsp_status;
};

SceneInput *sceneinput_init(void);
void sceneinput_free(SceneInput *m);

/* cutSceneKey @0x57244 (Ghidra; ELF 0x47244), unidad u74. */
void sceneinput_cutscene_key(SceneInput *m);

/* cutSceneTouch @0x5720c (Ghidra; ELF 0x4720c), unidad u75.
 * rx/ry replican el retorno (quirk del pop {r0,r1}; ver cabecera). */
void sceneinput_cutscene_touch(SceneInput *m, int x, int y, int *rx,
                               int *ry);

/* dialogTouch @0x5aae8 (Ghidra; ELF 0x4aae8), unidad u76.
 * rx/ry replican el retorno (quirk del pop {r0,r1}; ver cabecera). */
void sceneinput_dialog_touch(SceneInput *m, int x, int y, int *rx,
                             int *ry);

#endif
