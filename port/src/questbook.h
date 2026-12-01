/* questbook.h \u2014 libro de quests (busqueda + lista paginada):
 *   checkShowQuest @ELF 0x33dbc (Ghidra 0x43db0; INDEX 0x43db0 size 52+)
 *   getQuestList   @ELF 0x29910 (Ghidra 0x39910)
 *
 * Estado (verificado con capstone + words del ELF; ancla r4 = GOT 0x79eb4):
 *   0x110af8  s16 show_flag   (GOT 0x79808): 0 nada, 1 main, 2 side
 *   0x110afc  s16 show_index  (GOT 0x79810): indice del record hallado
 *   0x110afa  s16 show_value  (GOT 0x79814): valor del quest
 *   Tabla main: *(GOT 0x7980c) = 0xcb904 (statica en ELF), 0x49 = 73
 *     records de 8 bytes: {s16 id; s16 x; s16 value_idx; s16 y} (el asm
 *     usa [0] = id y [+4] = value_idx).
 *   Tabla side: *(GOT 0x79818) = 0xcb820 (statica), 0x26 = 38 records de
 *     6 bytes: {s16 id; s16 item_id; s16 x} (usa [0] y [+2]).
 *   Tabla de valores u16: *(GOT 0x79498) = 0x110c6e (.bss, runtime),
 *     indexada por value_idx*2.
 *   getQuestList: out s16[6] @0x10edf4 (GOT 0x7966c); total s16
 *     @0x110b00 (GOT 0x79424); tabla fuente u16 plana @0x110b02 (GOT
 *     0x79670, .bss; 6 u16 por pagina).
 *
 * checkShowQuest @0x33dbc: *(s16*)0x110af8 = 0 (strh @0x33dbe); loop 1
 *   (r3 = 0..0x48, stride 8, ldrsh rec[0] @0x33dca): si rec[0] == id ->
 *   flag = 1 (0x33dd4..d6), *(s16*)0x110afc = (u16)i (lsls/lsrs #0x10
 *   @0x33dcc..ce + strh @0x33ddc), value = *(u16*)(value_table +
 *   (s16)rec[4]*2) (ldrsh @0x33de2, lsls #1 @0x33de8, ldrh @0x33dec) ->
 *   *(s16*)0x110afa (b 0x33e30/strh @0x33e30); si no hay match -> loop 2
 *   (stride 6, i = 0..0x25; si i llega a 0x26 sin match -> return con
 *   flag 0, cmp/bne @0x33e38): flag = 2 (0x33e0a..0c), index = (u16)i
 *   (strh @0x33e12), it = searchItemFromInven((s16)rec[2]) (ldrsh
 *   @0x33e1c, bl 0x6295c @0x33e1e); it == 0 -> *(s16*)0x110afa = 0
 *   (0x33e2a), si no = *(u16*)(it + 2) (ldrh @0x33e2e).
 *
 * getQuestList @0x29910: out[0..5] = 0xffff (0x2991e..28); base =
 *   page*6 (muls r0,#6 @0x2992c), src_off = page*12 (lsls #1
 *   @0x29930); total = *(s16*)0x110b00 (ldrsh @0x29938); para k = 0..5:
 *   sale si base + k >= total (adds/cmp/bge @0x29954..58, signed) y el
 *   guard del bucle (lsrs #0x1f + cmp #5/adcs @0x2995a..5e) equivale a
 *   k < 6; out[k] = *(u16*)(src + page*12 + k*2) (ldrh/strh
 *   @0x2994e..50).
 */
#ifndef QUESTBOOK_H
#define QUESTBOOK_H

#include <stdint.h>

typedef struct QuestBookEnv {
    unsigned short *show_flag;             /* 0x110af8 (GOT 0x79808) */
    unsigned short *show_index;            /* 0x110afc (GOT 0x79810) */
    unsigned short *show_value;            /* 0x110afa (GOT 0x79814) */
    const unsigned char *main_table;       /* *(GOT 0x7980c) = 0xcb904 */
    const unsigned char *side_table;       /* *(GOT 0x79818) = 0xcb820 */
    const unsigned short *value_table;     /* *(GOT 0x79498) = 0x110c6e */
    unsigned char *(*search_item)(int id); /* searchItemFromInven @0x6295c */
    /* getQuestList */
    unsigned short *list_out;              /* *(GOT 0x7966c) = 0x10edf4 */
    const unsigned short *list_total;      /* 0x110b00 (GOT 0x79424) */
    const unsigned short *list_src;        /* 0x110b02 (GOT 0x79670) */
} QuestBookEnv;

/* checkShowQuest @0x33dbc. */
void questbook_check_show(const QuestBookEnv *env, int id);

/* getQuestList @0x29910. */
void questbook_get_list(const QuestBookEnv *env, int page);

#endif
