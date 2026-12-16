/* questbookui.h — libro de quests, UI: unidad u64-u66 (carril B2 BRAVO).
 *
 * Port 1:1 de las 3 funciones FALTANTE del submenu quest book
 * (docs/fase0_eventos_cutscene.md, matriz EVENTOS/CUTSCENE/DIALOGO/QUEST):
 *
 *   inGameMenuQuestBookKey    @0x43e5c (Ghidra; ELF 0x33e5c, 0x2e8 B)
 *   inGameMenuQuestBookTouch  @0x43c54 (Ghidra; ELF 0x33c54, 0x15c B)
 *   drawInGameMenuQuestBook   @0x44144 (Ghidra; ELF 0x34144, 0x458 B)
 *
 * Verificacion 1:1 (metodologia del admin 2026-12-12):
 *   - ASM desensamblado Thumb (capstone) de las 3 funciones completo; las
 *     ramas/clamps/llamadas del port salen del ASM, no del pdc.
 *   - Globals resueltas con la regla GOT pre-inicializado
 *     (docs/fase0_tablas_datos_inventario.md §1): ancla r4 = word(ELF
 *     0x340e8) + 0x43e68 = 0x89eb4 (Ghidra) — LA MISMA ancla de las
 *     unidades 4-11 de ingamemenu; las 3 funciones comparten ancla
 *     (Touch: word(ELF 0x33d98) + 0x43c66 = 0x89eb4; draw: word(ELF
 *     0x34494) + 0x44150 = 0x89eb4). Puntero (Ghidra) = word(slot) +
 *     0x10000.
 *
 * Globals del original (todas ELF; forma Ghidra = +0x10000):
 *   0x110b00  s16  total de quests de la lista (GOT 0x89424) — la MISMA
 *             global list_total de questbook.h
 *   0x110b02  u16  tabla plana de ids de quest (GOT 0x89670) — list_src
 *   0x1066f8  u8   bKey (**doble; GOT 0x89254) — la misma de ingamemenu
 *   0x1066f4  s32  keyCode (**doble; GOT 0x89258)
 *   0x10ea3d  u8   cursor de seleccion de la lista (GOT 0x896fc);
 *             pagina*6 + fila (0..pages*6-1)
 *   0x10ea3e  u8   fila resaltada / estado (GOT 0x896f0): el Key escribe 5
 *             al volver (back) y el Touch escribe 6 al cerrar y la fila
 *             (0..5) al tocar una fila
 *   0xcbbce   char names_ff[QUEST_MAX][0xff] (GOT 0x8981c): claves de
 *             nombre QUEST_EXP_n, stride 0xff (leido con elfread: fila 0 =
 *             "QUEST_EXP_0")
 *   0xd6227   char popup_31[...][0x31] (GOT 0x89820): claves de texto de
 *             la lista/detalle, stride 0x31 ("KEY_STR_1621", "KEY_STR_1622")
 *   0xd8c90   u8   quest completada por id (GOT 0x89544)
 *   0x110af8  s16  show_flag (GOT 0x89808) — questbook.h; aqui sirve de
 *             "tipo de progreso": 0 = solo nombre, 1 = tabla prog1, otro =
 *             tabla prog2
 *   0x110afc  s16  show_index (GOT 0x89810): indice del record activo
 *   0x110afa  s16  show_value (GOT 0x89814): contador actual del quest
 *   0xcb904   u8   prog1[...][8] (GOT 0x8980c): +2 = offset cond (s16),
 *             +6 = requerido (u16 leido con ldrh)
 *   0xcb820   u8   prog2[...][6] (GOT 0x89818): +2 = offset cond (s16),
 *             +4 = requerido
 *   0x102210  char cond1_39[...][0x39] (GOT 0x897e0): claves de condicion
 *             tipo 1 ("KEY_STR_261"), stride 0x39
 *   0xf69ad   char cond2_2d[...][0x2d] (GOT 0x892fc): claves de condicion
 *             tipo 2 ("KEY_STR_753"), stride 0x2d
 *   0x10675c  char buffer de texto del detalle (GOT 0x8922c)
 *   0x1ec190  s32 scrwidth (GOT 0x891f8); 0x1ec18c scrheight (GOT 0x89200);
 *             0x1ec188 screen_a (GOT 0x89210) — solo draw
 *   0x11c7b4  u32 tabla de handles de imagen UI (GOT 0x892bc; solo draw):
 *             +0x10 = tex de puntos de paginacion, +0x98 = flecha prev,
 *             +0x9c = flecha next
 *
 * Strings rodata (citas Ghidra = ELF + 0x10000; leidas del ELF):
 *   0x860b1 (ELF 0x760b1)  fmt completado del Key: "%s|`3-완료-$"
 *   0x860c0 (ELF 0x760c0)  fmt progreso del Key: "%s|`1%s|( %d/%d )$"
 *   0x860d3 (ELF 0x760d3)  titulo del draw: "KEY_STR_94"
 *   0x860de (ELF 0x760de)  clave "completada" del draw: "KEY_STR_2025"
 *   0x860eb (ELF 0x760eb)  fmt 2 args del draw: "%s\n%s"
 *   0x860f1 (ELF 0x760f1)  fmt 4 args del draw: "%s\n%s\n ( %d/%d )"
 *
 * Colores literales (pool de literales, citas Ghidra):
 *   titulo 0x94a6c4 (DAT_444a8), panel 0x313958 (DAT_444b4),
 *   fila 0x233145 (DAT_444bc), fila seleccionada 0x4263a6 (DAT_444c0),
 *   nombre quest activa/completada 0x68a5f1 (DAT_444c4/44138),
 *   nombre incompleta 0xf5b802 (DAT_444cc/44134), detalle 0xfff9d7
 *   (DAT_44504/4413c), tex puntos 0x11b (DAT_44594).
 *
 * HALLAZGO contra el pdc (el binario manda, ORDENES.md regla 2): el pdc
 * de inGameMenuQuestBookKey presenta kc == -3 como NO-OP ("cae fuera de
 * todas las ramas", tambien en docs/fase0_eventos_cutscene.md), pero el
 * ASM @ELF 0x33ec0..c2 (adds r1,r3,#3; beq 0x33f28) envia -3 a la rama
 * sel-5, la MISMA de 0x34. El port replica el ASM: -3 = cursor-5.
 *
 * Quirk documentado (binario manda): pages = ceil(count/6), pero los
 * clamps de TECLADO usan pages*5 (con count multiplo de 6 el teclado no
 * llega a la ultima pagina) y el TOUCH usa pages*6. Fiel al binario.
 *
 * Sin inventar: los hooks son las funciones del original citadas por
 * direccion; las que aun no existen en el port se inyectan (si el hook es
 * NULL la funcion retorna sin efecto, documentado por caso). El cableado
 * en rayapp.c/Makefile es del COORDINADOR (PREGUNTA ref: rayapp.c).
 */
#ifndef QUESTBOOKUI_H
#define QUESTBOOKUI_H

#include <stdint.h>

#define QUESTBOOKUI_KEY_STR_94     0x860d3 /* "KEY_STR_94" (Ghidra) */
#define QUESTBOOKUI_KEY_STR_2025   0x860de /* "KEY_STR_2025" (Ghidra) */
#define QUESTBOOKUI_FMT2           0x860eb /* "%s\n%s" (Ghidra) */
#define QUESTBOOKUI_FMT4           0x860f1 /* "%s\n%s\n ( %d/%d )" (Ghidra) */
#define QUESTBOOKUI_FMT_KEY_DONE   0x860b1 /* "%s|`3-완료-$" (Ghidra) */
#define QUESTBOOKUI_FMT_KEY_PROG   0x860c0 /* "%s|`1%s|( %d/%d )$" (Ghidra) */

typedef struct QuestBookUI QuestBookUI;

struct QuestBookUI {
    /* globals inyectables (direcciones ELF citadas arriba) */
    const uint16_t *quest_total;   /* 0x110b00 */
    const int16_t *list_src;       /* 0x110b02 (ldrsh: ids con signo) */
    const uint8_t *bkey_1066f8;    /* **(0x1066f8) */
    const int *keycode_1066f4;     /* **(0x1066f4) */
    uint8_t *sel_cursor;           /* 0x10ea3d */
    uint8_t *row_state;            /* 0x10ea3e */
    const char *names_ff;          /* 0xcbbce, stride 0xff */
    const char *popup_31;          /* 0xd6227, stride 0x31 */
    const uint8_t *completed;      /* 0xd8c90 */
    const uint16_t *show_flag;     /* 0x110af8 */
    const uint16_t *show_index;    /* 0x110afc */
    const uint16_t *show_value;    /* 0x110afa */
    const uint8_t *prog1;          /* 0xcb904, stride 8 */
    const uint8_t *prog2;          /* 0xcb820, stride 6 */
    const char *cond1_39;          /* 0x102210, stride 0x39 */
    const char *cond2_2d;          /* 0xf69ad, stride 0x2d */
    char *text_buffer;             /* 0x10675c */
    int scrwidth;                  /* *0x1ec190 (default 480) */
    int scrheight;                 /* *0x1ec18c (default 320) */
    int screen_a;                  /* *0x1ec188 (default 320) */
    const uint32_t *ui_imgs;       /* 0x11c7b4 */
    const uint8_t *touch;          /* struct touch: x @+0, y @+4 */

    /* hooks a funciones del original (citas: bl en el ASM de cada fn) */
    void (*play)(int id, int flag);                     /* @0x68a20 */
    void (*change_in_game_menu)(int state, int init);   /* @0x3cbb0 */
    void (*set_game_status_game_menu)(int v);           /* @0x39eac */
    void (*check_show_quest)(int id);                   /* @0x33db0 (dynsym checkShowQuest 0x33db1; errata Fase 2 B-F2.1: decía 0x33dbc) */
    void (*set_popup_info)(uintptr_t a, uint32_t b, const char *str,
                           uint32_t c, int d, int e);   /* @0x3b334 */
    const char *(*get_localized_string)(const char *key); /* @0x1cc74 (dynsym getLocalizedString 0x1cc75; errata Fase 2 B-F2.1: decía 0x2cc74) */

    /* hooks de dibujo (solo draw) */
    void (*draw_game_ui_box)(int x, int y, int w, int h, int a4, int a5);
                                                        /* @0x61670 ELF = drawGameUIBox (dynsym 0x61671; errata Fase 2 B-F2.5: decía 0x71964 = drawGameUIWidthBox) */
    void (*draw_game_ui_width_box)(int x, int y, int w, int a4, int a5);
                                                        /* @0x61964 ELF = drawGameUIWidthBox (dynsym 0x61965; errata Fase 2 B-F2.5: decía 0x71208 = drawGameUIBaseWidthBox) */
    void (*grp_set_color)(uint32_t c);                  /* @0x69228 ELF = GRP_SetColor (errata Fase 2 B-F2.5: decía 0x6928c = GRP_getScaleType) */
    void (*gl_set_font_type)(int t);                    /* @0x6c278 ELF = GL_SetFontType (errata Fase 2 B-F2.5: decía 0x6932c, sin símbolo) */
    void (*draw_thick_string)(const char *key, int x, int y, int a3);
                                                        /* @0x61e82 ELF = drawThickString (dynsym 0x61e83; errata Fase 2 B-F2.5: decía 0x69172, sin símbolo) */
    void (*grp_fill_box)(int x, int y, int w, int h, uint32_t align, int a5);
                                                        /* @0x69370 ELF = GRP_FillBox (errata Fase 2 B-F2.5: decía 0x69676, sin símbolo); 5º arg = align/inset de 0x6ccaa, NO color; el color va por grp_set_color previo — Fase 2 B-F2.1 */
    void (*gl_draw_string)(const char *str, int x, int y, int a3);
                                                        /* @0x6c414 familia */
    void (*draw_simple_text)(const char *text, int x, int y, int w, int a4,
                             int a5, uint32_t color);   /* @0x622ac ELF = drawSimpleText (dynsym 0x622ad; errata Fase 2 B-F2.5: decía 0x69764, sin símbolo) */
    void (*grp_draw_image)(uint32_t img, int x, int y, int a3, int a4);
                                                        /* @0x6964a */
    void (*grp_draw_sub_image)(int x, int y, int w, int h, uint32_t img,
                               int off, int a6, int a7, int a8);
                                                        /* @0x69618 */

    /* hooks de touch (solo touch) */
    const uint8_t *(*get_touch_event)(void);            /* @0x22e24 */
    int (*ready_touch_press)(void);                     /* @0x22d60 */
    int (*close_point_to_rect)(int px, int py, int x, int y, int w,
                               int h);                  /* @0x22fac */

    /* registro para el golden (el hook externo sigue siendo el efecto
     * real si esta instalado) */
    int play_count;
    int last_play_id;
    int last_play_flag;
    int change_count;
    int last_change_state;
    int last_change_init;
    int game_menu_status;        /* ultimo setGameStatusGameMenu */
    int check_show_count;
    int last_check_show_id;
    int popup_info_count;
    uintptr_t last_popup_a;
    uint32_t last_popup_b;
    const char *last_popup_str;
    uint32_t last_popup_c;
    int last_popup_d;
    int last_popup_e;
    /* registro de dibujo (draw) */
    int draw_log_count;
    char draw_log[48][80];
};

QuestBookUI *questbookui_init(void);
void questbookui_free(QuestBookUI *m);

/* inGameMenuQuestBookKey @0x43e5c (Ghidra; ELF 0x33e5c), unidad u64. */
void questbookui_key(QuestBookUI *m);

/* inGameMenuQuestBookTouch @0x43c54 (Ghidra; ELF 0x33c54), unidad u65. */
void questbookui_touch(QuestBookUI *m);

/* drawInGameMenuQuestBook @0x44144 (Ghidra; ELF 0x34144), unidad u66. */
void questbookui_draw(QuestBookUI *m);

#endif
