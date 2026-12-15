/* touchevent.h — familia touch-event, nucleo de input (unidad u67-u73,
 * carril B2 BRAVO).
 *
 * Port 1:1 de las 7 funciones FALTANTE de la familia touch-event
 * (docs/fase0_eventos_cutscene.md §2 "Familia touch-event"; 6 logica +
 * initTouchEvent):
 *
 *   initTouchEvent          @0x32e50 (Ghidra; ELF 0x22e50, 0x1c B)
 *   pressGameTouchEvent     @0x32d74 (Ghidra; ELF 0x22d74, 0x44 B)
 *   releaseGameTouchEvent   @0x32dec (Ghidra; ELF 0x22dec, 0x38 B)
 *   dragGameTouchEvent      @0x32db8 (Ghidra; ELF 0x22db8, 0x34 B)
 *   pressTouchEvent         @0x33104 (Ghidra; ELF 0x23104, 0x88 B)
 *   releaseTouchEvent       @0x3318c (Ghidra; ELF 0x2318c, 0x78 B)
 *   dragTouchEvent          @0x33204 (Ghidra; ELF 0x23204, 0x84 B)
 *
 * Verificacion 1:1 (metodologia del admin 2026-12-12): ASM desensamblado
 * Thumb (capstone) completo de las 7 funciones; las ramas/orden de
 * escrituras del port salen del ASM, no del pdc.
 *
 * Globals del original (todas ELF; forma Ghidra = +0x10000):
 *   0x1066d0  struct touch (puntero en GOT 0x8932c, leido con elfread):
 *             +0x00 x axis (s32), +0x04 mirror (s32), +0x08 axis copia,
 *             +0x0c mirror copia, +0x10 byte estado (ready/flag),
 *             +0x11 byte pressed (1 = pulsado), +0x14 s32 (=0 en press)
 *   0x1ec18c  s32 ancho de pantalla para el espejo (GOT 0x89200):
 *             mirror = *screen_w - x (solo si viewType != 2)
 *   0x1ec180  char flag de escala activa (GOT 0x8920c): si != 0, se
 *             aplica x*scaleX/scaleW y y*scaleY/scaleH (blx __divsi3
 *             @0x6e9b8 en press/drag/release de nivel superior)
 *   0x1ec198  s32 scaleX (GOT 0x89204); 0x1ec1a0 s32 scaleW (GOT
 *             0x891f4); 0x1ec194 s32 scaleY (GOT 0x89208); 0x1ec19c s32
 *             scaleH (GOT 0x891fc)
 *
 * Hooks (citas ELF = bl en el ASM de cada fn; Ghidra = +0x10000):
 *   getViewType               @0x691d8 (Ghidra 0x791d8): 2 = vista iPad
 *                             (swap de eje SIN espejo; quirk ASM: en
 *                             vista 2 el mirror copia y sin restar)
 *   updateTouchPressCounter   @0x22e30
 *   checkReturnKey            @0x60b88 (Ghidra 0x70b88)
 *   readyTouchPress           @0x22d60
 *   isPad                     @0x6c090 (Ghidra 0x7c090)
 *   gamePlayingPressTouch     @0x5053c (Ghidra 0x6053c; 2 args, drag
 *                             pasa r2=1 como tercer arg)
 *   gamePlayingPressTouch4iPad @0x5092c (Ghidra 0x6092c; 3 args: press
 *                             r2=0, drag r2=1)
 *   gamePlayingReleaseTouch   @0x50854 (Ghidra 0x60854; 2 args)
 *   gamePlayingReleaseTouch4iPad @0x50c84 (Ghidra 0x60c84; 2 args)
 *
 * Diferencias estructurales verificadas contra ASM (el binario manda):
 *   - pressTouchEvent: gate checkReturnKey()==0 @0x23112; escala; gate
 *     readyTouchPress()!=0 @0x2314c (¡procede con != 0, al reves que el
 *     uso de readyTouchPress en las UI de menu!); pressGameTouchEvent;
 *     isPad() ? 4iPad(x,y,0) : press(x,y).
 *   - dragTouchEvent: gate checkReturnKey()==0 @0x23212; escala; SIN
 *     readyTouchPress; dragGameTouchEvent; handlers con r2=1.
 *   - releaseTouchEvent: SIN gate checkReturnKey (unico de la familia);
 *     escala; releaseGameTouchEvent; release handlers con 2 args.
 *   - pressGameTouchEvent escribe t[0x10]=0 ANTES del swap de eje y
 *     t[0x11]=1 al final (orden ASM 0x22d88..0x22dac).
 *
 * Sin inventar: los handlers gamePlaying* son hooks inyectables (si el
 * hook es NULL la llamada se omite, documentado por caso). El cableado en
 * rayapp.c/Makefile es del COORDINADOR (PREGUNTA ref: rayapp.c).
 */
#ifndef TOUCHEVENT_H
#define TOUCHEVENT_H

#include <stdint.h>

typedef struct TouchEvent TouchEvent;

struct TouchEvent {
    /* globals inyectables (direcciones ELF citadas arriba) */
    uint8_t *touch;                /* 0x1066d0: struct touch */
    const int *screen_w_mirror;    /* *0x1ec18c (espejo horizontal) */
    const char *scale_flag;        /* *0x1ec180 (byte) */
    const int *scale_x;            /* *0x1ec198 */
    const int *scale_w;            /* *0x1ec1a0 */
    const int *scale_y;            /* *0x1ec194 */
    const int *scale_h;            /* *0x1ec19c */

    /* hooks a funciones del original */
    int (*get_view_type)(void);                        /* @0x691d8 */
    void (*update_touch_press_counter)(void);          /* @0x22e30 */
    int (*check_return_key)(void);                     /* @0x60b88 */
    int (*ready_touch_press)(void);                    /* @0x22d60 */
    int (*is_pad)(void);                               /* @0x6c090 */
    void (*game_playing_press_touch)(int x, int y, int extra);
                                                       /* @0x5053c */
    void (*game_playing_press_touch4ipad)(int x, int y, int extra);
                                                       /* @0x5092c */
    void (*game_playing_release_touch)(int x, int y);  /* @0x50854 */
    void (*game_playing_release_touch4ipad)(int x, int y);
                                                       /* @0x50c84 */

    /* registro para el golden (el hook externo sigue siendo el efecto
     * real si esta instalado) */
    int utc_count;                   /* updateTouchPressCounter */
    int gpt_count;                   /* gamePlayingPressTouch */
    int last_gpt_x, last_gpt_y, last_gpt_e;
    int gpt4_count;                  /* gamePlayingPressTouch4iPad */
    int last_gpt4_x, last_gpt4_y, last_gpt4_e;
    int grt_count;                   /* gamePlayingReleaseTouch */
    int last_grt_x, last_grt_y;
    int grt4_count;                  /* gamePlayingReleaseTouch4iPad */
    int last_grt4_x, last_grt4_y;
};

TouchEvent *touchevent_init(void);
void touchevent_free(TouchEvent *m);

/* initTouchEvent @0x32e50 (Ghidra; ELF 0x22e50), unidad u67. */
void touchevent_init_touch(TouchEvent *m);

/* pressGameTouchEvent @0x32d74 (Ghidra; ELF 0x22d74), unidad u68. */
void touchevent_press_game(TouchEvent *m, int x, int y);

/* releaseGameTouchEvent @0x32dec (Ghidra; ELF 0x22dec), unidad u69. */
void touchevent_release_game(TouchEvent *m, int x, int y);

/* dragGameTouchEvent @0x32db8 (Ghidra; ELF 0x22db8), unidad u70. */
void touchevent_drag_game(TouchEvent *m, int x, int y);

/* pressTouchEvent @0x33104 (Ghidra; ELF 0x23104), unidad u71. */
void touchevent_press(TouchEvent *m, int x, int y);

/* releaseTouchEvent @0x3318c (Ghidra; ELF 0x2318c), unidad u72. */
void touchevent_release(TouchEvent *m, int x, int y);

/* dragTouchEvent @0x33204 (Ghidra; ELF 0x23204), unidad u73. */
void touchevent_drag(TouchEvent *m, int x, int y);

#endif
