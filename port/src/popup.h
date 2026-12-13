/* popup.h — cluster de popups (estado + posicion + tipo + eventPopupKey):
 *   setPopupInfo          @ELF 0x2b334 (Ghidra 0x3b334)
 *   setPopupType          @ELF 0x29e14 (Ghidra 0x39e14)
 *   setPopupPos           @ELF 0x277fc (Ghidra 0x377fc)
 *   getPopupArea          @ELF 0x277bc (Ghidra 0x377bc)
 *   getPopupType          @ELF 0x277c8 (Ghidra 0x377c8)
 *   getPopupInfo          @ELF 0x2785c (Ghidra 0x3785c)
 *   setPopupNextStepType  @ELF 0x277d8 (Ghidra 0x377d8)
 *   getPopupNextStepType  @ELF 0x277e8 (Ghidra 0x377e8)
 *   eventPopupKey         @ELF 0x4b440 (Ghidra 0x5b440)
 *
 * Structs .bss (verificadas con capstone):
 *   AREA *(GOT 0x795d0) = 0x10eb14 — escrita por setPopupPos:
 *     [0x00] int H          (screen_a = *(int*)*(0x79210) = 0x1ec188)
 *     [0x04] int V          (screen_b = *(int*)*(0x79214) = 0x1ec184)
 *     [0x08] int H - 0x78   [0x0c] int V - (param >> 1)
 *     [0x10] int 0xf0       [0x14] int param
 *     [0x18] int H - 0x28   [0x1c] int V - (param>>1) + param - 0x21
 *     [0x20] int H - 0x50   [0x24] int (igual que 0x1c)
 *     [0x28] int H + 0x0f   [0x30] int 0x50   [0x34] int 0x16
 *   INFO *(GOT 0x795dc) = 0x10eb4c — escrita por setPopupInfo:
 *     [0x00] int param_2; +0x04 char text[128] (len <= 0x80);
 *     [0x84] int param_4; +0x88 char text2[0x200] (len <= 0x200);
 *     [0x288] s16 param_5. setPopupNextStepType/getPopupNextStepType
 *     usan *(GOT 0x795d8) = 0x10eb0c (byte con signo).
 *   TYPE *(GOT 0x795d4) = 0x10edd8 — *(int*)[0] = tipo actual.
 *
 * setPopupType @0x29e14: escribe el tipo; altura = 0xb4 por defecto y
 * tabla de 4 bytes *(0x7775c)+0x28 para tipos 0x17..0x1a (puntero .data
 * llenado en boot; el port lo recibe en env->height_table ya avanzado);
 * llama setPopupPos(altura). Dispatch (bl verificados):
 *   tipo 0xb, 9, 0x11..0x13 -> setButtonInfoIndex(0) @0x29b5c +
 *     setDrawItemInfoStartY(0x3e) @0x29e04.
 *   tipo 6  -> setDeadServerTime @0x6b16c.
 *   tipo 0  -> *(u8*)*(GOT 0x79698) (= 0x11c3fa) = 0 (strb r4 @0x29e94).
 *   tipo 0x1a -> checkStringLineNum(info+0x88, area[0x10] - 0x14) @0x62608
 *     (area[0x10] = 0xf0 recien escrito por setPopupPos -> 0xdc),
 *     setNoticeTotalLineCount @0x1d4fc, setNoticeIndex(0) @0x1d4dc.
 *   resto -> return.
 *
 * setPopupInfo @0x2b334: *(int*)info[0] = param_2 (str @0x2b348, ANTES de
 * las validaciones); si text1: len = strlen; len > 0x80 -> EARLY RETURN
 * (0x2b394: salta el resto, incluido setPopupType); strcpy(info+4).
 * *(int*)(info+0x84) = param_4 (@0x2b366). Si text2: len > 0x200 -> early
 * return; strcpy(info+0x88). *(s16*)(info+0x288) = (s16)param_5
 * (ldrsh del arg en pila @0x2b346 + strh @0x2b38c). setPopupType(param_6)
 * (bl 0x29e14 @0x2b390). Devuelve param_1 (el pop restaura r0).
 *
 * eventPopupKey @0x4b440: si *(u8*)*(GOT 0x79254) (= 0x1066f8, flag de
 * popup dibujado) != 0 y key = *(int*)*(GOT 0x79258) (= 0x1066f4) es -5 u
 * 0x35 (adds r1,r3,#5/beq @0x4b456) y nextAlert() != 0 (bl 0x4b3f0):
 *   setPopupType(0) (bl 0x29e14); setGameStatusGamePlaying(1)
 *   (bl 0x4a8c4); si (s16)*(GOT 0x79a34 -> 0x110afe, timer del toast de
 *   quest) < 0 -> = 0x14 (strh @0x4b482).
 *
 * eventPopupTouch @0x4b3ba NO se porta: getTouchEvent/getPopupArea/
 * readyTouchPress/closePointToRect/pressTouchKeyEvent son motor de input
 * (pendiente el cluster touch).
 */
#ifndef POPUP_H
#define POPUP_H

#include <stdint.h>

typedef struct PopupEnv {
    /* structs .bss */
    unsigned char *area;              /* *(0x795d0) = 0x10eb14 */
    unsigned char *info;              /* *(0x795dc) = 0x10eb4c (+0x10eb0c
                                       * next-step, via GOT 0x795d8) */
    int *type_global;                 /* *(0x795d4) = 0x10edd8 */
    unsigned char *byte_11c3fa;       /* *(GOT 0x79698), tipo 0 la borra */
    /* dims de pantalla (dobles indirecciones del motor) */
    const int *screen_a;              /* *(0x79210) -> 0x1ec188 */
    const int *screen_b;              /* *(0x79214) -> 0x1ec184 */
    const unsigned char *height_table; /* *(0x7775c) + 0x28 (4 bytes) */
    /* eventPopupKey */
    const unsigned char *draw_flag;   /* *(0x79254) -> 0x1066f8 */
    const int *key_global;            /* *(0x79258) -> 0x1066f4 */
    unsigned short *toast_timer;      /* *(0x79a34) -> 0x110afe */
    /* initPopupInfo */
    unsigned char *clr_10eac0;        /* *(GOT 0x79648) = 0x10eac0 */
    unsigned char *clr_10ea9c;        /* *(GOT 0x7964c) = 0x10ea9c */
    unsigned char *proc_type;         /* *(GOT 0x795e4) = 0x10eb0d */
    /* hooks (side-effects de setPopupType y eventPopupKey) */
    void (*set_button_info_index)(int idx);
    void (*set_draw_item_info_start_y)(int y);
    void (*set_dead_server_time)(void);
    void (*check_string_line_num)(const char *text, int max_w);
    void (*set_notice_total_line_count)(void);
    void (*set_notice_index)(int idx);
    int (*next_alert)(void);
    void (*set_game_status_game_playing)(int v);
} PopupEnv;

/* setPopupInfo @0x2b334. Devuelve text1 (el asm lo restaura con el pop). */
const char *popup_set_info(const PopupEnv *env, const char *text1, int p2,
                           const char *text2, int p4, short p5, int type);

/* setPopupType @0x29e14. */
void popup_set_type(const PopupEnv *env, int type);

/* setPopupPos @0x277fc. */
void popup_set_pos(const PopupEnv *env, int param);

/* getPopupArea @0x277bc: devuelve el puntero a la struct de area. */
unsigned char *popup_get_area(const PopupEnv *env);

/* getPopupType @0x277c8. */
int popup_get_type(const PopupEnv *env);

/* getPopupInfo @0x2785c: devuelve el puntero a la struct de info. */
unsigned char *popup_get_info(const PopupEnv *env);

/* setPopupNextStepType @0x277d8 / getPopupNextStepType @0x277e8 (s8). */
void popup_set_next_step_type(const PopupEnv *env, int v);
int popup_get_next_step_type(const PopupEnv *env);

/* eventPopupKey @0x4b440. */
void popup_event_key(const PopupEnv *env);

/* initPopupInfo @ELF 0x2cb30 (Ghidra 0x3cb30, INDEX 0003cb30 14): 4
 * memsets (blx 0x1ad10) + 3 setters:
 *   memset(*(GOT 0x795d0) = 0x10eb14 (AREA), 0, 0x38) (lit@0x2cb80 =
 *   0x4ca94 + pc(0x2cb3c); r2=0x38 @0x2cb36).
 *   memset(*(GOT 0x795dc) = 0x10eb4c (INFO), 0, 0x28c) (lit@0x2cb84 =
 *   0x4ca92 + pc(0x2cb4a); r2 = 0xa3<<2 = 0x28c @0x2cb42..48).
 *   memset(*(GOT 0x79648) = 0x10eac0, 0, 0x18) (lit@0x2cb88 = 0x4caee
 *   + pc(0x2cb5a); r2=0x18 @0x2cb54).
 *   memset(*(GOT 0x7964c) = 0x10ea9c, 0, 0x24) (lit@0x2cb8c = 0x4cae4
 *   + pc(0x2cb68); r2=0x24 @0x2cb62).
 *   setPopupType(0) (movs r0,#0; bl 0x29e14 @0x2cb6c..6e).
 *   setProcessingType(0) (bl 0x27c10 @0x2cb74; INDEX 00037c10:
 *   ldr r3,[pc,#8] = lit@0x27c1c 0x519ce + pc(0x27c16) = 0x795e4;
 *   ldr r3,[r3] = 0x10eb0d; strb r0,[r3] @0x27c16 — portado, sin
 *   hook).
 *   setPopupNextStepType(0) (bl 0x277d8 @0x2cb7a).
 */
void popup_init_info(PopupEnv *env);

/* setProcessingType @0x27c10: *(u8*)*(GOT 0x795e4) = (u8)v. */
void popup_set_processing_type(const PopupEnv *env, int v);
/* setNoticeIndex @0x1d4dc: *(int *)GOT = idx (store plano; el port
 * recibe el global por puntero). setNoticeTotalLineCount @0x1d4fc:
 * guarda max(n - 5, 0) (subs #5 + suelo 0 @0x1d506-c). */
void popup_set_notice_index(int *g, int idx);
void popup_set_notice_total_line_count(int *g, int n);

/* setDrawItemInfoStartY @0x29e04: store plano de 32 bits en el global
 * 0x10eaf8 (GOT 0x79694; el port recibe el global por puntero). */
void popup_set_draw_item_info_start_y(int *g, int v);

#endif
