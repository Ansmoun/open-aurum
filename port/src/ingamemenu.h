/* ingamemenu.h — menu in-game M3, unidad 1: maquina de estados 1:1 de
 * changeInGameMenu @0x3cbb0 (Ghidra; ELF 0x2cbb0).
 *
 * Fuente original (espacio Ghidra = ELF + 0x10000):
 *   changeInGameMenu @0x3cbb0(uint state, int init):
 *     prologo @0x3cbb0..bc8: prev = *inGameStatus (0x10ea41);
 *     *inGameStatus = state; *inGamePreStatus (0x10ea40) = prev;
 *     if (state > 0x25) return (epilogo @0x3d658 = pop).
 *     dispatcher __gnu_thumb1_case_uhi (bl 0x7e9a4, helper verificado en
 *     ELF 0x6e9a4: target = lr + entry*2 con lr = 0x2cbd0 ELF) sobre
 *     jumptable u16 @ELF 0x2cbd0, 38 entradas (estados 0..0x25):
 *       0->0x2cc48, 1->0x2cc86, 2->0x2ccae, 3->default, 4->0x2cd16,
 *       5->0x2d54a, 6->0x2cd24, 7->0x2cd4e, 8->default, 9->0x2cd84,
 *       0xa->0x2d650, 0xb->0x2cdb6, 0xc->0x2cdee, 0xd->0x2ce2a,
 *       0xe->0x2ce5a, 0xf->default, 0x10->0x2ce5a, 0x11..0x14->default,
 *       0x15->0x2d424, 0x16->0x2d4d6, 0x17->0x2d51c, 0x18->0x2d544,
 *       0x19/0x1a->default, 0x1b->0x2d55a, 0x1c->0x2cc1c, 0x1d->0x2d650,
 *       0x1e..0x20->default, 0x21/0x22->0x2cf14, 0x23/0x24->0x2d400,
 *       0x25->0x2cd9a.
 *     Cada "return" del pseudocodigo original es bl/b 0x3d658 (epilogo).
 *
 * Cola de plantilla (estados 0x21/0x22, ELF 0x2cf5a..0x2d3ee): 88 checks
 * i16 (ldrsh) sobre la struct S1 @0xbaa1a en offsets pares 0x00..0xae,
 * en el orden exacto del binario (extraidos con extractor capstone propio;
 * re-verificacion en tests/ingamemenu_test.py contra el ELF). El check 5
 * compara S1[0x08] contra S1[0x00] (cmp r1,r2 @0x2cf8e); el resto contra
 * constantes (inmediatas o literal pool @ELF 0x2d290..0x2d2b4: 0x310,
 * 0x312, 0x319, 0x31a, 0x2ff, 0x31c, 0x313, 0x316, 0x317, 0x318, 0x314,
 * 0x315, 0x31d, 0x31e, 0x31f, 0x320, 0x321, 0x322, 0x323, 0x324 = IDs de
 * item/armadura). Cualquier fallo (bne/beq-no-taken -> 0x2d3f2):
 *   setGamePlayStatus(1) (bl 0x32850) + setGameStatusGameMenu(0x18)
 *   (bl 0x39eac) + return. Si todos pasan: return (b 0x3d658 @0x2d3f0).
 *
 * Helpers UI porteado 1:1 (estaticos aqui; en el original son funciones
 * globales del motor con sus propias GOTs locales, verificadas):
 *   setBoxUIInfo  @0x38cd0 (ELF 0x28cd0): box = m_stUIBoxArea @0x10eac0
 *     (GOT local slot 0x79648): box[0]=w, box[4]=h, box[8]=x+w/2,
 *     box[0xc]=y+h/2, box[0x10]=x, box[0x14]=y (asrs aritmeticos).
 *   getBoxUIInfo  @0x38cf4 (ELF 0x28cf4): devuelve la misma struct.
 *   setButtonUIBaseInfo @0x38d00 (ELF 0x28d00): btn = m_stUIButtonArea
 *     @0x10ea9c (9 ints): btn[0]=w, btn[4]=h, btn[8]=h/2, btn[0xc]=x,
 *     btn[0x10]=y, btn[0x14]=x+w/2, btn[0x18]=a5, btn[0x1c]=a6,
 *     btn[0x20]=h+a6 (a5=sp[0x10], a6=sp[0x14]).
 *   setButtonUIInfoByBoxInfo @0x38d2c (ELF 0x28d2c; r0=box, x=r1, w=r2,
 *     h=r3, a5=sp[0x10]): btn[0]=x, btn[4]=w, btn[8]=w/2, btn[0xc]=
 *     box.x - x/2, btn[0x10]= box.y - ((h*(w+a5))-a5)/2, btn[0x14]=box.x,
 *     btn[0x18]=h, btn[0x1c]=a5, btn[0x20]=w+a5 (muls r2,r3,r2 @0x28d3e;
 *     asrs aritmeticos).
 *   setSelectIndex @0x38d70 (ELF 0x28d70): *(int*)0x10ea98 = r0
 *     (m_nSelectIndex, GOT local slot 0x79650).
 *   setButtonInfoIndex @0x39b5c (ELF 0x29b5c): *(int*)0x10eb04 = r0.
 *   setDrawItemInfoStartY2 @0x3cba0 (ELF 0x2cba0): *(int*)0x10eaf0 = r0
 *     (m_nScrollStartY2, GOT local slot 0x796f4).
 *   setSendGiftInvenIndex @0x2efc4 (ELF 0x1efc4): *(int*)0x106404 = r0
 *     (GOT local slot 0x792cc). Escritura pura de estado, sin red.
 *   initSendGiftPhoneNumber @0x2ef0c (ELF 0x1ef0c): *(byte*)0x106474 = 0
 *     y *(byte*)0x106473 = 0 (GOT local slots 0x79280/0x792c4). Sin red.
 *   setPopupType(0) @0x39e14: ya portado (popup.c); aqui via hook
 *     set_popup_type (patron de popupdraw.h), con registro local del
 *     ultimo valor para el golden.
 *
 * Colas compartidas del original (trucos de salto a codigo comun):
 *   0x2d554: "ldr r2,[r4,r2]; strb r3,[r2]" = escribe (byte)r3 en la
 *     global cuya direccion llega en r2 (pool resuelto por el llamador).
 *   0x2d556: solo el "strb r3,[r2]" con el puntero ya resuelto.
 *   Ambas inlined 1:1 en cada caso (ver comentarios por caso).
 *
 * Casos que llaman a sistemas aun no porteados (hooks inyectables; si el
 * hook es NULL se comporta como retorno 0/NULL, documentado por caso):
 *   checkFreePowerDungeon @0x59fbc (casos 0x23/0x24), searchItemFromInven
 *   @0x7295c (casos 0x23/0x24). Las structs externas (heroe @0x11e872,
 *   records @0x123b4a, obj del ptr global 0x10fe1c, S1 @0xbaa1a) se
 *   inyectan como espejos de bytes via los campos correspondientes.
 *
 * Unidad 2 (inGameMenuCharInfoKey @0x40738, ELF 0x30738): dispatcher de
 * keycode con 6 ramas (-1/0x32 a3e izq, -2/0x38 a3e der, -3/0x34 e98b
 * izq, -4/0x36 e98b der, -5/0x35 gasto de punto, -0x10/0x30 case E de
 * tab), ver docs/contract_ingamemenu.md §7. Nota de desensamblado: los
 * 4 bytes en ELF 0x3080a..0d (02 04 06 08) son la TABLA del case_uqi
 * (capstone los decodifica como lsls/lsrs basura, no son codigo).
 *
 * Sin inventar: los campos usan el nombre g_<addr> de la global original;
 * lo no verificable al 100% esta marcado como AVISO/PENDIENTE en
 * docs/contract_ingamemenu.md.
 */
#ifndef INGAMEMENU_H
#define INGAMEMENU_H

#include <stdint.h>

#include "optiontouch.h"

#define INGAMEMENU_S1_LEN 0xb0   /* checks de plantilla: offsets 0x00..0xae */

typedef struct InGameMenu InGameMenu;

struct InGameMenu {
    /* globals del original (bytes salvo que se indique) */
    uint8_t in_game_status;      /* 0x10ea41 */
    uint8_t in_game_pre_status;  /* 0x10ea40 */
    uint8_t g_10ea3a;
    uint8_t g_10ea3b;
    uint8_t g_10ea3c;
    uint8_t g_10ea3d;
    uint8_t g_10ea3e;
    uint8_t g_10ea3f;            /* 0x10ea3f inGameMenuTabStatus (unid. 2) */
    uint8_t g_10e989;
    uint8_t g_10e98a;
    uint8_t g_10e98b;
    uint8_t g_10e999;
    uint8_t g_10e9a0;
    uint8_t g_10e9a1;
    uint8_t g_10e9a2;
    uint8_t g_10e9a3;
    uint8_t g_10e9d0;
    uint8_t g_10e9d1;
    uint8_t g_10e9d2;
    uint8_t g_10e9d3;
    uint8_t g_10ea4a;
    uint8_t g_10ea4b;
    uint8_t g_10ea4d;
    uint8_t g_10ea4e;
    uint8_t g_10ea4f;
    uint8_t g_10ea50;
    uint8_t g_10ea51;
    uint16_t g_10ea54;
    uint16_t g_11c580;
    uint16_t g_11c582;
    uint16_t g_11c584;
    uint16_t g_11c586;
    uint16_t g_11c58a;
    uint16_t g_11c590;
    uint16_t g_11c596;
    uint16_t g_11c59c;
    int g_10ea58;                /* puntero de trabajo (addr simbolica) */
    int g_10eddc;
    int g_11c938;                /* word @0x11c938 */
    int g_11c944;                /* word @0x11c944 */
    uint8_t g_10fdd9;
    uint8_t g_11c918;
    uint8_t g_11c941;
    uint8_t g_11ccad;
    uint8_t g_11ccae;            /* byte @0x11ccae (solo se usa su addr) */
    uint8_t g_11d9ef;
    int g_11d9f0;                /* word @0x11d9f0 (solo se usa su addr) */
    int g_10fe24;                /* contenido de la global @0x10fe24
                                    (0x10fe1c + 8; caso 0x25) */
    int16_t g_11ebc4;
    uint8_t s2_10e988_0;         /* byte[0] de la struct S2 @0x10e988 */

    /* inyectables/globals de la unidad 5 (inGameMenuSelectKey @0x3b5c8 /
     * inGameMenuSelectTouch @0x3b7dc). */
    uint8_t g_10ede0;            /* byte @0x10ede0 (GOT 0x79238); strb 0
                                  * tras save/cash y en ramas del touch */
    uint8_t g_10edf1;            /* byte @0x10edf1 (GOT 0x7925c); strb 2
                                  * en la caja SCRWIDTH-0x28 del touch */
    int16_t g_110a16;            /* s16 @0x110a16 (GOT 0x7953c); ldrsh en
                                  * la rama 0x12 del touch @0x3b934 */
    uint32_t g_106758;           /* word @0x106758 (GOT 0x793d0); se copia
                                  * su byte bajo a 0x7cdb8 @0x3b8f2 */
    uint8_t g_7cdb8;             /* byte @0x7cdb8 (GOT 0x79884); snapshot
                                  * de save @0x3b8f2 (rama 0x21 touch) */
    uint8_t g_7cdb9;             /* byte @0x7cdb9 (GOT 0x79888); = byte
                                  * 0x10ea41 @0x3b8fe (rama 0x21 touch) */
    const uint8_t *g_110c50;     /* tabla de bytes .bss @0x110c50 (GOT
                                  * 0x794b8); LostMemory key: tabla[(s8)cur]
                                  * == 1 habilita el popup @0x3d14a-c */
    uint8_t g_10eb0c;            /* byte @0x10eb0c (GOT 0x795d8); lo escribe
                                  * setPopupNextStepType @0x277d8 (strb r0
                                  * @0x277de, solo usa r0) */
    uint8_t g_1066b4;            /* byte @0x1066b4 (GOT 0x79248); flag de
                                  * pressTouchKeyEvent @0x22f88 (strb 1
                                  * @0x22f96 si era 0) */
    int touch_key_word;          /* palabra escrita por pressTouchKeyEvent
                                  * @0x22f9e (str r0 en 0x10edf1; el byte
                                  * bajo solapa con g_10edf1) */
    int g_1d6424;                /* word .bss @0x1d6424 (GOT 0x79df8); caja
                                  * de cierre del touch LostMemory:
                                  * x0 = *0x1d6424 - 0x28 @0x3d27a-82 */

    /* inyectables de la unidad 8 (inGameMenuLoadGameKey @0x2b580 /
     * inGameMenuLoadGameTouch @0x2b39c). */
    uint8_t g_110a20;            /* byte .bss @0x110a20 (GOT 0x7927c): slot
                                  * seleccionado del LoadGame (strb
                                  * @0x2b5f6 key / @0x2b3f4 touch) */
    const int16_t *g_110a22;     /* array s16 .bss @0x110a22 (GOT 0x79278):
                                  * flags por slot; ldrsh [(s8)cur*2]
                                  * @0x2b600 / [i*2] @0x2b3fa; -1 = vacio */

    /* inyectables de la unidad 9 (inGameMenuSkillTreeKey @0x351fc /
     * inGameMenuSkillTreeTouch @0x35ab0). */
    uint8_t g_10ea39;            /* byte .bss @0x10ea39 (GOT 0x79678); gate
                                  * <= 0x7f del grid del touch @0x35c4a /
                                  * @0x35cce y del confirm del key
                                  * @0x353b6 (el original lo escribe otro
                                  * modulo, ej. buttonInfoWindow*) */
    uint8_t g_7d808;             /* byte .data @0x7d808 (GOT 0x7958c) =
                                  * selectBlade (docs/globals.md M2b u30);
                                  * strb del cur en el touch @0x35be8 */
    const uint8_t *g_11bc09;     /* tabla de bytes .bss @0x11bc09 (GOT
                                  * 0x79550); key confirm: ldrb (u8)
                                  * [(s8)cur] @0x352ae; touch cierre 2:
                                  * ldrsb (s8) [(s8)cur] @0x35bda */

    /* inyectables de la unidad 10 (inGameMenuItemInvenKey @0x3543c /
     * inGameMenuItemInvenTouch @0x35d14). GOT base 0x79eb4 resuelta
     * sistematicamente con pyelftools (todos los slots EXACTOS).
     * Dispatcher 0x10eddc (simpleInfoStatus, GOT 0x79704), gate byte
     * 0x10ea3b (inventoryStatus, GOT 0x7972c), cursor 0x10ea51
     * (selectItemIdx, GOT 0x796cc) y word store 0x10ea58 (selectItem,
     * GOT 0x79624) usan campos ya existentes del struct; bKey/kc son
     * bkey_1066f8/keycode_1066f4 (GOT 0x79254/0x79258). */
    const uint8_t *g_123b48;     /* mainInvenMaxSize @0x123b48 (GOT
                                  * 0x792f8); count tab d=0: (s8)/4 =
                                  * filas @0x35458-68, limite del
                                  * page-down @0x356ac */
    const uint8_t *g_122e06;     /* stuffInvenMaxSize @0x122e06 (GOT
                                  * 0x794a8); count tab d=1 */
    const uint8_t *g_120644;     /* cardInvenMaxSize @0x120644 (GOT
                                  * 0x79310); count tab d=2 */
    const int16_t *g_123b4a;     /* mainItemInven @0x123b4a (GOT 0x792e8);
                                  * array tab d=0; lectura ldrsh
                                  * [base + 0x6a*(s8)idx] @0x3561a (id de
                                  * item, structs de 0x6a bytes) */
    const int16_t *g_122e08;     /* stuffItemInven @0x122e08 (GOT
                                  * 0x7961c); array tab d=1 */
    const int16_t *g_120646;     /* cardItemInven @0x120646 (GOT
                                  * 0x79314); array tab d=2 */

    /* inyectables de la unidad 11 (inGameMenuEquipItemKey @0x3571c /
     * inGameMenuEquipItemTouch @0x36034). GOT base 0x79eb4 resuelta con
     * pyelftools: 0xfffff70c @0x3589c/@0x360cc -> slot 0x795c0 ->
     * 0x11e872 (inventario de equipo, records de 0x6a bytes; lectura
     * ldrsh [base + 0x6a*(s8)cur] @0x358aa/@0x360d4). Cursor 0x10ea3e
     * (GOT 0x796f0), store 0x10ea58 (GOT 0x79624), dispatcher 0x10eddc
     * (GOT 0x79704) y ciclo 0x10e98b (GOT 0x79728) ya existen; SIN gate
     * 0x10ea3b en esta unidad. */
    const int16_t *g_11e872;     /* equipItemInven @0x11e872 (GOT
                                  * 0x795c0); id de item (s16), structs
                                  * de 0x6a bytes */

    /* inyectables de la unidad 12 (inGameMenuStashKey @0x3c3a4 /
     * inGameMenuStashTouch @0x3c808). GOT base 0x79eb4 resuelta con
     * pyelftools: 0xfffff8c8 @0x3c644/@0x3c89a/@0x3c9c6/@0x3cca4/@0x3cd00
     * -> slot 0x7977c -> 0x11ebc4 (base del array del stash, records de
     * 0x6a bytes, lectura ldrsh [base + 0x6a*(s8)cur]); 0xfffff974
     * @0x3c50c/@0x3c5ba/@0x3c7c2/@0x3cc78 -> slot 0x79828 -> 0x11ebc2
     * (stashStuffCount, byte); 0xfffff7cc @0x3c6e6/@0x3c720/@0x3c874/
     * @0x3c8d2 -> slot 0x79800 -> 0xdd08e (byte .data, toggle de vista:
     * lo leen y escriben key y touch). El campo g_11ebc4 (valor s16 de la
     * unidad 5) y el store simbolico 0x11ebc4 comparten direccion con la
     * base del array. */
    const uint8_t *g_11ebc2;     /* stashStuffCount @0x11ebc2 (GOT
                                  * 0x79828); limite del page-down del
                                  * tab2 @0x3cc8a y del 0x23 gate==2
                                  * @0x3c7d2 (DOWN/RIGHT usan
                                  * (s8)count - 4 y ((s8)count/4)*4-1) */
    const int16_t *g_11ebc4_ptr; /* base del array stash @0x11ebc4 (GOT
                                  * 0x7977c); confirm tab2, rect 1, grid
                                  * tab2, colas stash y rama biwt2 */
    uint8_t g_dd08e;             /* byte .data @0xdd08e (GOT 0x79800);
                                  * toggle de vista 0x39 (rsbs/adcs
                                  * @0x3c726-8), gate del ciclo 0x31
                                  * @0x3c6ea y rects 1/2 del touch
                                  * @0x3c87a/@0x3c8de */

    int box[6];                  /* m_stUIBoxArea @0x10eac0 */
    int btn[9];                  /* m_stUIButtonArea @0x10ea9c */
    int select_index;            /* 0x10ea98 m_nSelectIndex */
    int button_info_index;       /* 0x10eb04 m_nButtonInfoIndex */
    int selected_button_type;    /* 0x10eb00 (set/get 0x29b7c/0x29b8c,
                                  * u144; SIN doc en globals.md) */
    int scroll_start_y2;         /* 0x10eaf0 m_nScrollStartY2 */
    int scroll_start_y;          /* 0x10eaf8 m_nScrollStartY (setDraw
                                  * ItemInfoStartY @0x29e04) */
    int item_info_total_line;    /* 0x10eaf4 m_nItemInfoTotalLine
                                  * (getItemInfoTotalLine @0x2d968,
                                  * u194) */
    int item_info_scroll_memo;   /* 0x10e97c: memoria del scroll entre
                                  * aperturas del popup de selección
                                  * (pareja 0x10e978/0x10e97c; aquí
                                  * solo se ESCRIBE 0x10e97c cuando
                                  * t->[0x14] == 1, u526) */
    int item_info_scroll_memo2;  /* 0x10e980: igual, para el popup v2
                                  * (tercero del trío 0x10e978/7c/80;
                                  * se ESCRIBE cuando t->[0x14] == 1,
                                  * str [r3,#8] @0x2dee2, u528) */

    int send_gift_inven_index;   /* 0x106404 m_nSendGiftInvenIndex */
    uint8_t send_gift_phone_idx; /* 0x106473 m_bySendGiftPhoneNumberIndex */
    uint8_t send_gift_phone;     /* 0x106474 m_szSendGiftPhoneNumber[0] */

    /* pantalla del original: SCRWIDTH 0x1ec190 = 480, SCRHEIGHT 0x1ec18c
     * = 320; screen_a 0x1ec188 = H (horizontal/ancho), screen_b 0x1ec184
     * = V (vertical/alto) segun docs/globals.md (AREA struct del popup). */
    int screen_a;                /* *0x1ec188 (default 480) */
    int screen_b;                /* *0x1ec184 (default 320) */
    int scrwidth;                /* *0x1ec190 (default 480) */
    int scrheight;               /* *0x1ec18c (default 320) */

    /* structs externas inyectables (espejos de bytes) */
    const uint8_t *hero;         /* struct heroe @0x11e872 (lee i16+0x13e) */
    const uint8_t *rec_123b4a;   /* records @0x123b4a (lee i16 en +0) */
    const uint8_t *s1;           /* struct plantilla @0xbaa1a (0xb0 bytes) */

    /* inyectables de la unidad 2 (inGameMenuCharInfoKey @0x40738):
     * en el original son dobles indirecciones GOT (**slot). */
    const uint8_t *bkey_1066f8;  /* **(0x1066f8): byte bKey (0 = sin tecla) */
    const int *keycode_1066f4;   /* **(0x1066f4): int keyCode */
    const uint8_t *mode_106978;  /* **(0x106978): byte leido con ldrb en
                                  * inGameMenuHelpTouch @0x36258/0x36292
                                  * (la misma global int que dialog.c usa
                                  * como close_timer2; aqui solo su byte 0). */
    const void *unit_index_11181c; /* contenido de 0x11181c: ptr a word
                                    * cuyo [0] es la unit lider
                                    * (ldr r2,[r3] @0x307ec). */
    const uint8_t *touch_1066d0; /* *(0x1066d0) (GOT 0x7932c): struct touch
                                  * del motor (int x @+0, int y @+4,
                                  * byte estado @+0x10); la leen los
                                  * helpers 0x22e24/0x22d60 (unidad 3). */

    /* hooks a sistemas externos (patron popupdraw.h) */
    void (*set_popup_type)(int type);              /* @0x39e14 */
    int (*check_free_power_dungeon)(void);         /* @0x59fbc */
    const uint8_t *(*search_item_from_inven)(void);/* @0x7295c */

    /* hooks de la unidad 2 (bl directos en @0x30738) */
    void (*play)(int id, int flag);                /* @0x68a20 */
    void (*reset_my_stat)(const void *unit);       /* @0x6d174; r0 = lider */
    void (*set_popup_info)(int a, int b, const char *str, int c,
                           int d, int e);          /* @0x3b334; d,e por
                                                    * pila (sp[0]=-1,
                                                    * sp[4]=4 en el asm) */

    /* hooks de la unidad 5 (bl directos en @0x3b5c8/@0x3b7dc) */
    int (*can_i_save)(void);                       /* @0x34614 (zone) */
    void (*check_craft_crystal)(void);             /* @0x2834c (shop) */
    const uint8_t *(*get_cash_dungeon_play_struct)(void); /* @0x50d90
                                  * (OMITIDA red; struct con byte0 = flag) */
    void (*set_processing_type)(int type);         /* @0x27c10 (shop) */

    /* hooks de la unidad 8 (bl directos en @0x2b580/@0x2b39c) */
    void (*set_load_type)(int type);               /* @0x22884 (boot) */

    /* hooks de la unidad 9 (bl directos en @0x351fc/@0x35ab0) */
    void (*button_info_window_key)(void);          /* @0x350f4 (shop.c,
                                  * PORTADA; lee bKey/kc de sus globals) */
    void (*button_info_window_touch2)(int x, int y); /* @0x35924 (main.c
                                  * /shop.c, PORTADA); r0 = *0x1ec188+0xa,
                                  * r1 = 0x1e @0x35cd6-de */

    /* hooks de la unidad 10 (bl directos en @0x3543c/@0x35d14) */
    int (*is_pad)(void);                       /* @0x6c090 (JNI; bx de las
                                  * paginas del touch @0x35e84/@0x35efc) */
    void (*sort_all_item_inven)(int param);    /* @0x65b78 (shop.c,
                                  * PORTADA; key 0x31 @0x35684 con r0 = 0
                                  * @0x354d6 y touch sort @0x35df6 con r0
                                  * = [sp,0x14] = 0) */

    /* hooks de la unidad 12 (bl directos en @0x3c3a4/@0x3c808) */
    void (*set_game_status_game_playing)(void);  /* @0x4a8c4 (main.c,
                                  * setGameStatusGamePlaying; cierre del
                                  * key @0x3c6d2, sin argumentos) */

    /* hooks de la unidad 11 (bl directos en @0x3571c/@0x36034) */
    void (*get_item_list)(int n);  /* @0x643b4 (shop.c, getItemList;
                                  * confirm @0x358b0 y touch @0x360da
                                  * con r0 = (s8)cur residual del
                                  * ldrsb/extension de signo) */

    /* inyectables/hooks de bladeSimpleInfoKey @0x32c9c /
     * bladeSimpleInfoTouch @0x32d48 (u524). bKey/kc = bkey_1066f8/
     * keycode_1066f4; idx2/idx = g_10ea3d/g_10ea3e; selectBlade =
     * g_7d808; bladeLevel = g_11bc09; SCRHEIGHT = scrheight. */
    uint8_t *blade_points;         /* *(0x79590): bladePoints, acceso
                                    * [idx*3 + (s8)idx2] (CORRECCION
                                    * §2.3 u524: el asm suma (s8)idx2,
                                    * no idx — el quirk "stride 4" de
                                    * u153 es errata) */
    /* hooks touch (getTouchEvent 0x22e24 / readyTouchPress 0x22d60 /
     * closePointToRect 0x22fac) */
    const void *(*get_touch_event)(void);  /* struct touch del motor:
                                            * x @+0, y @+4, estado @+0x14
                                            * (int); u524/u525 solo leen
                                            * x/y (OptionTouchPoint),
                                            * u526 lee +0x14 */
    int (*ready_touch_press)(void);
    int (*close_point_to_rect)(int px, int py, int x, int y, int w,
                               int h);
    void (*set_item_select_index)(int v);  /* @0x282f8 (u526) */
    void (*free_tmp_item_inven)(void);     /* @0x638dc (u526) */

    /* string rodata que el original pasa a setPopupInfo @0x308ae
     * (pool 0x30910 + pc): "KEY_STR_1955" en ELF 0x75ed2. */
#define INGAMEMENU_STR_KEY_1955 0x75ed2

    /* strings rodata de la unidad 5 (pc-rel verificadas contra el ELF):
     *   0x764f2 "KEY_STR_65"    0x764fd "KEY_STR_64"
     *   0x76508 "KEY_STR_2029"  0x76515 "KEY_STR_2052"
     *   0x74d93 "서버 접속시\n통화료가 부과됩니다.\n접속할까요?" (tarifa
     *   de servidor; precede a setProcessingType 5/6). */
#define INGAMEMENU_STR_KEY_65   0x764f2
#define INGAMEMENU_STR_KEY_64   0x764fd
#define INGAMEMENU_STR_KEY_2029 0x76508
#define INGAMEMENU_STR_KEY_2052 0x76515
#define INGAMEMENU_STR_SRV_FEE  0x74d93
#define INGAMEMENU_STR_LM_TITLE 0xe7050
#define INGAMEMENU_STR_LM_DESC  0xe3d92
#define INGAMEMENU_STR_KEY_1898 0x76102
#define INGAMEMENU_STR_KEY_1899 0x7610f
#define INGAMEMENU_STR_KEY_2002 0x75b76

    /* strings rodata de la unidad 8 (pc-rel verificadas contra el ELF):
     *   0x75ca1 (coreano "no hay datos guardados...", popup del key
     *   cuando el slot esta vacio; r2 = 0x4a691 + pc(0x2b610) @0x2b60c)
     *   y 0x75c87 "KEY_STR_1894" (popup del touch; r2 = 0x4a87d +
     *   pc(0x2b40a) @0x2b406). */
#define INGAMEMENU_STR_LG_NODATA 0x75ca1
#define INGAMEMENU_STR_LG_1894  0x75c87

    /* strings rodata de la unidad 9 (pc-rel verificadas contra el ELF):
     *   0x7628a (coreano "...para desafiar a la mazmorra Blade..."; r2 =
     *   0x40fca + pc(0x352c0) @0x352bc) y 0x762da ("...consigue la
     *   cualificacion al superar la mazmorra Blade"; r2 = 0x41004 +
     *   pc(0x352d6) @0x352d2), popups del confirm del key tab 0. */
#define INGAMEMENU_STR_ST_A     0x7628a
#define INGAMEMENU_STR_ST_B     0x762da

    /* registro del ultimo setPopupType (para golden; el hook externo,
     * si esta instalado, sigue siendo el efecto real) */
    int popup_type;

    /* registro de llamadas de la unidad 2 (para golden; el hook externo,
     * si esta instalado, sigue siendo el efecto real) */
    int play_count;              /* llamadas a play @0x68a20 */
    int last_play_id;
    int last_play_flag;
    int reset_stat_count;        /* llamadas a reset_my_stat @0x6d174 */
    const void *last_reset_unit; /* lider pasado en r0 @0x30832 */
    int popup_info_count;        /* llamadas a set_popup_info @0x3b334 */
    int popup_info_a;
    int popup_info_b;
    int popup_info_c;
    int popup_info_d;
    int popup_info_e;
    uintptr_t popup_info_str;

    /* registro de la unidad 5 (para golden) */
    int processing_type;         /* ultimo setProcessingType @0x27c10 */
    int crystal_count;           /* llamadas a checkCraftCrystal @0x2834c */

    /* registro de la unidad 8 (para golden) */
    int load_type;               /* ultimo setLoadType @0x22884 */

    /* pendientes (el original llama a funciones de otros modulos) */
    int pending_play_status;      /* setGamePlayStatus @0x32850 (0=nada) */
    int pending_game_menu_status; /* setGameStatusGameMenu @0x39eac */

    /* campos del port de DELTA (agente bravo) */
    const char *key_str_211;
    const char *help_exp_0;
    const char *game_info_left;
    const char *game_info_right;
    const uint8_t *help_flag_106978;
    char *tmp_10675c;
    const char *lm_names;
    const char *lm_descs;
    const int32_t *gp_792d4;
    const char *char_name_798b8;
    const int32_t *coins_10efe8;
    const int32_t *g_10ead8;
    const int32_t *gold_79400;
    const int32_t *ui_79ebc;

    /* hooks de render (bl directos; NULL = no se emite la llamada;
     * draw_dark_background @0x401b4 ya PORTADA en selecthero/shop: el
     * wiring la conecta; SetSystem le pasa el puntero rows[3]+12 tal
     * cual el asm (r0 = retorno del memset @0x41fe2-ff0) y Select el
     * r0 heredado del caller, modelado como 0). */
    void (*draw_game_ui_box)(int x, int y, int w, int h, int a, int b);
    void (*draw_game_ui_width_box)(int x, int y, int w, int a, int b);
    void (*grp_set_color)(int color);
    void (*grp_set_alpha)(int alpha);
    void (*grp_fill_box)(int x, int y, int w, int h, int a, int b);
    void (*grp_draw_box)(int x, int y, int w, int h, int a, int b);
    void (*grp_draw_image)(int id, int x, int y, int a, int b);
    void (*grp_draw_sub_image)(int x, int y, int w, int h, int spr,
                               int row, int a, int b, int c);
    void (*gl_set_font_type)(int v);
    void (*gl_draw_string)(const char *s, int x, int y, int f);
    void (*draw_simple_text)(const char *txt, int x, int y, int w,
                             int m, int f, int color);
    void (*draw_thick_string)(const char *s, int x, int y, int f);
    void (*draw_cancel_button)(void);
    void (*draw_dark_background)(const void *arg);
    const char *(*get_localized_string)(const char *key);
};

InGameMenu *ingamemenu_init(void);
void ingamemenu_free(InGameMenu *m);

/* Helpers UI del motor, porteado 1:1 como funciones publicas:
 *   setBoxUIInfo @0x28cd0: box[0]=w, [1]=h, [2]=x+w/2, [3]=y+h/2
 *     (asrs aritmeticos), [4]=x, [5]=y (m_stUIBoxArea @0x10eac0).
 *   getBoxUIInfo @0x28cf4: devuelve el puntero del record (GOT 0x79648).
 *   setButtonUIBaseInfo @0x28d00: btn[0]=w, [1]=h, [2]=h/2, [3]=x,
 *     [4]=y, [5]=x+w/2, [6]=a5, [7]=a6, [8]=h+a6 (m_stUIButtonArea
 *     @0x10ea9c).
 *   setButtonUIInfoByBoxInfo @0x28d2c: btn[0]=x, [1]=w, [2]=w/2,
 *     [3]=box.y - ((h*(w+a5))-a5)/2, [4]=box.x - x/2, [5]=box.x,
 *     [6]=h, [7]=a5, [8]=w+a5 (muls r2,r3,r2 @0x28d3e).
 *   getButtonUIInfo @0x28d64: puntero del record (GOT 0x7964C ->
 *     0x10ea9c). */
void ingamemenu_set_box_ui_info(InGameMenu *m, int x, int y, int w, int h);
int *ingamemenu_get_box_ui_info(InGameMenu *m);
int *ingamemenu_get_button_ui_info(InGameMenu *m);

/* setDrawItemInfoStartY2 @0x2cba0: store plano de 32 bits en el global
 * 0x10eaf0 (GOT 0x796f4; golden: global por puntero). El port interno
 * usa m->scroll_start_y2 via set_draw_item_info_start_y2. */
void ingamemenu_set_draw_item_info_start_y2(int *g, int v);

/* setButtonInfoIndex @0x29b5c: store plano de 32 bits en el global
 * 0x10eb04 (GOT 0x79684; golden: global por puntero). El uso interno
 * del port usa m->button_info_index via set_button_info_index. */
void ingamemenu_set_button_info_index(int *g, int v);

/* setSelectedButtonType @0x29b7c (u144): store plano de 32 bits en el
 * global 0x10eb00 (GOT 0x79688; golden: global por puntero). SIN doc
 * en globals.md. El getter par @0x29b8c lee el mismo global con ldr
 * plano (mismo slot GOT, lit @0x29b98). */
void ingamemenu_set_selected_button_type(int *g, int v);
int ingamemenu_get_selected_button_type(const int *g);

/* changeInGameMenu @0x3cbb0 (1:1): state = nuevo estado, init = 2o arg. */
void ingamemenu_change(InGameMenu *m, int state, int init);

/* bladeSimpleInfoKey @0x32c9c (u524, 1:1 asm; CORRECCIONES a contract
 * combate §2.3: kc 0x35 entra al MISMO dispatch 0x32cc8 que -5 (el
 * reparto seleccionar/subir-nivel lo hace idx2, no la tecla); el
 * offset de bladePoints es idx*3 + (s8)idx2, no idx*4). Con
 * (s8)bladeLevel[idx] <= 1 solo play(0x1b). */
void ingamemenu_bladesimpleinfo_key(InGameMenu *m);

/* bladeSimpleInfoTouch @0x32d48 (u524, 1:1 asm; hipotesis de §2.4
 * resuelta: rect = (0x136, SCRHEIGHT-0x41, 0x64, 0x23) contra
 * (t.x, t.y)). */
void ingamemenu_bladesimpleinfo_touch(InGameMenu *m);

/* statUpgradeTouch @0x30cb0 (u525): touch del reparto de puntos.
 * Loop 1 celdas STR/DEX/INT/VIT (cap (s16)399, gasta 1 punto y suma
 * al pendiente), boton A copia pendientes->temp, boton B confirma:
 * heroX1 = tempHeroX y devuelve puntos la diff (s16)heroX1-(s16)tempHeroX. */
void ingamemenu_stat_upgrade_touch(InGameMenu *m);

/* itemSelectPopupKey @0x2db30 (u526, 1:1 asm): teclado del popup de
 * selección de item. Scrolls solo con totalLine > 3 (rango
 * [0x7a-0x14*L, 0x3e]); -3/-4 ciclan el cursor 0x10ea4f con cnt
 * (s8)0x11c941 y resetean scroll a 0x3e; -5 confirma sin reset;
 * -0x10 cierra con freeTmpItemInven + play(0x1c,0). */
void ingamemenu_item_select_popup_key(InGameMenu *m);

/* itemSelectPopupTouch @0x2dc50 (u526, 1:1 asm; CORRECCIONES a
 * contract_items §3: el rect Cerrar es (SCRWIDTH-0x1e, y=ret del rect
 * fila2 = 0 — quirk de registro, el contrato decía screen_b-0x1e); el
 * rect Página-5 usa ejes intercambiados (screen_b-0x4f, screen_a-0x96);
 * Página-5 con (s8)sel <= 4 escribe (u8)[sp+0x14] = ret del rect
 * Confirmar (siempre 0 en este camino); Página+5 con sel == cnt-1
 * escribe 0x84 (byte bajo del ptr 0x1ec184 — BUG del binario,
 * reproducido tal cual). */
void ingamemenu_item_select_popup_touch(InGameMenu *m);

/* itemSelectPopupTouch2 @0x2deb4 (ELF, Thumb, fin 0x2e0d2; pool
 * 0x2e0d4-0x2e0ea; único caller gameMenuPaint 0x420b8 @0x42224, u221):
 * gemelo v2 de la función anterior (contract_items §4, u528).
 *   - setItemSelectIndex(-1) preventivo @0x2deca-d0; si t->[0x14] == 1
 *     escribe start_y en 0x10e980 (slot propio de v2, trío
 *     0x10e978/7c/80 — str [r3,#8] @0x2dee2, base 0x10e978 via add pc).
 *   - 7 rects (r2,r3,[sp],[sp+4] = x,y,w,h):
 *     fila 1 info (0x14, S2+0xa, 0xf0, 0x1e) @0x2df08 — CORRECCION
 *     u528: x = 0x14 fijo (r2 se reasigna a 0x14 @0x2df06 tras leer
 *     S2; el contrato decía x = screen_b) y h = 0x1e (el contrato
 *     decía 0xf0×0x14); scroll abajo min(startY+0x14, 0x3e) con gate
 *     L > 3 (L = [sp+0x10], ret de getItemInfoTotalLine 0x2d968).
 *     fila 2 info (0x14, S2+0x28, 0xf0, 0x1e) @0x2df34, ret ->
 *     [sp+0xc]; scroll arriba: floor = 0x7a - 0x14*L; floor <
 *     startY-0x14 -> startY-0x14, si no floor.
 *     Cerrar (SCRWIDTH-0x1e, r3 = ret fila2 = 0, 0x1e, 0x1e)
 *     @0x2df70 — mismo quirk de y que v1 (el contrato decía
 *     y = screen_b); setPopupType(ret) + freeTmpItemInven +
 *     play(0x1c, ret).
 *     Confirmar (0x5a, S2+0x5d, 0x64, 0x1e) @0x2df9c, ret ->
 *     [sp+0xc]; setItemSelectIndex((s8)*0x10ea4f) +
 *     setSelectedButtonType(0x11).
 *     Página -5 (r14 = ret Confirmar = 0, 0x55, 0x1e, 0x28) @0x2dfc8
 *     — CORRECCION u528: w/h = 0x1e/0x28 (el contrato decía 0x28×
 *     0x1e); gate (s8)cnt <= 0 sin coda; ramas: sel == 0 -> cnt-1
 *     (el contrato lo omite, mismo caso que §3), (s8)sel <= 4 ->
 *     (u8)[sp+0xc] = ret Confirmar (= 0, quirk igual que v1), si no
 *     sel-5; coda setDrawItemInfoStartY(0x3e).
 *     Página +5 (0xe6, 0x55, 0x28, 0x28) @0x2e010 — CORRECCION
 *     u528: h = 0x28 (el contrato decía 0x1e); gate (s8)cnt <= 0 sin
 *     coda; sel == cnt-1 -> (u8)[sp+0x10] = L (total_line — CORREC-
 *     CION u528: el contrato afirmaba que [sp+0x10] contiene 0, pero
 *     contiene el ret de getItemInfoTotalLine leído en el prólogo
 *     @0x2dec2; la "intención 0" de §3.2.3 queda SIN confirmar por
 *     este camino); (s8)sel+4 >= cnt-1 -> cnt-1; si no sel+5; coda.
 *     Grid 5 celdas (0x19 + 0x2d*i, S2-0x71, 0x28, 0x23) @0x2e07e;
 *     el store del hit es INCONDICIONAL en cada celda (str @0x2e086,
 *     sin guard de primer hit — con rects disjuntos 0x2d > 0x28 es
 *     equivalente) → gana el ÚLTIMO hit; (u8)hit > 4 -> out sin
 *     coda; gate (s8)cnt <= 0 sin coda; gate adicional (s8)sel <= 0
 *     sin coda @0x2e0a2; divisor EXPLICITO r6 = 5 (r6 queda en 5 al
 *     salir del bucle, adds r1,r6 @0x2e0aa antes de __divsi3
 *     0x6e9b8 — a diferencia del quirk de §3); sel' = (u8)(q*5+hit);
 *     clamp (s8)sel' < (s8)cnt; coda.
 *   Anchors (base r5 = 0x79eb4 via lit @0x2e0d4, verificados):
 *   S2 0x79214, SCRWIDTH 0x791f8, sel 0x79638->0x10ea4f,
 *   cnt 0x796d8->0x11c941; par de scroll 0x10e978 via add pc. */
void ingamemenu_item_select_popup_touch2(InGameMenu *m);

/* inGameMenuCharInfoKey @0x40738 (Ghidra; ELF 0x30738), unidad 2. */
void ingamemenu_charinfo_key(InGameMenu *m);

/* inGameMenuCharInfoTouch @0x40918 (Ghidra; ELF 0x30918), unidad 3. */
void ingamemenu_charinfo_touch(InGameMenu *m);
void ingamemenu_help_key(InGameMenu *m);
void ingamemenu_help_touch(InGameMenu *m);

/* inGameMenuSelectKey @0x3b5c8 (Ghidra 0x4b5c8) + inGameMenuSelectTouch
 * @0x3b7dc (Ghidra 0x4b7dc), unidad 5. */
void ingamemenu_select_key(InGameMenu *m);
void ingamemenu_select_touch(InGameMenu *m);

/* inGameMenuLostMemoryKey @0x3d09c (Ghidra 0x4d09c) +
 * inGameMenuLostMemoryTouch @0x3d1b4 (Ghidra 0x4d1b4), unidad 6. */
void ingamemenu_lostmemory_key(InGameMenu *m);
void ingamemenu_lostmemory_touch(InGameMenu *m);

/* inGameMenuSetSystemKey @0x34648 (Ghidra 0x44648) +
 * inGameMenuSetSystemTouch @0x3459c (Ghidra 0x4459c), unidad 7. */
void ingamemenu_setsystem_key(InGameMenu *m);
void ingamemenu_setsystem_touch(InGameMenu *m);

/* inGameMenuLoadGameKey @0x2b580 (Ghidra 0x3b580) +
 * inGameMenuLoadGameTouch @0x2b39c (Ghidra 0x3b39c), unidad 8. */
void ingamemenu_loadgame_key(InGameMenu *m);
void ingamemenu_loadgame_touch(InGameMenu *m);

/* inGameMenuSkillTreeKey @0x351fc (Ghidra 0x451fc) +
 * inGameMenuSkillTreeTouch @0x35ab0 (Ghidra 0x45ab0), unidad 9. */
void ingamemenu_skilltree_key(InGameMenu *m);
void ingamemenu_skilltree_touch(InGameMenu *m);

/* inGameMenuItemInvenKey @0x3543c (Ghidra 0x4543c) +
 * inGameMenuItemInvenTouch @0x35d14 (Ghidra 0x45d14), unidad 10. */
void ingamemenu_iteminven_key(InGameMenu *m);
void ingamemenu_iteminven_touch(InGameMenu *m);

/* inGameMenuEquipItemKey @0x3571c (Ghidra 0x4571c) +
 * inGameMenuEquipItemTouch @0x36034 (Ghidra 0x46034), unidad 11. */
void ingamemenu_equipitem_key(InGameMenu *m);
void ingamemenu_equipitem_touch(InGameMenu *m);

/* Unidad 12 (inGameMenuStashKey @0x3c3a4 / inGameMenuStashTouch
 * @0x3c808): dispatcher 0x10eddc == 1 -> buttonInfoWindowKey; el stash
 * usa DOS cursores (0x10ea51 tab1 / 0x10ea4d tab2) con gate 0x10ea3b
 * (1 = tabs del inventario, 2 = stash), count 0x11ebc2, array stash
 * 0x11ebc4 y toggle de vista 0xdd08e. */
void ingamemenu_stash_key(InGameMenu *m);
void ingamemenu_stash_touch(InGameMenu *m);

/* Layout de joypad iPad (contract_unidades §4, u535). Globals del
 * original modeladas en JoyPadEnv:
 *   joypadData 0x10fe1c y JOYPAD_DATA 0x10fe7c — arrays de words (el
 *     ASM escribe con str, WORD); joypadTouchData 0x10fddc — 8 pares
 *     (w,h) de u32; gamePlayingImg 0x11c670 — array de punteros a
 *     imagen (width en +0x14, height en +0x18, getters GL_GetImage*
 *     0x6cc9a/0x6cc9e); SCRWIDTH/SCRHEIGHT (0x1ec190/0x1ec194, via
 *     doble indirección GOT). */
typedef struct JoyPadEnv {
    unsigned int *joypad_data;       /* 0x10fe1c */
    unsigned int *joypad_data2;      /* 0x10fe7c */
    unsigned int *joypad_touch_data; /* 0x10fddc */
    unsigned int *const *game_playing_img; /* 0x11c670 */
    int scr_width;                   /* 0x1ec190 */
    int scr_height;                  /* 0x1ec194 */
    void (*load_joypad_from_file)(void); /* 0x49e30 */
    int (*calc_scaled_size)(int size, int scale); /* 0x4fa5c */
} JoyPadEnv;

/* resetJoyPad4iPad @0x4fa8c (Thumb, fin 0x4fb4a; caller initGamePlaying
 * @0x5399c, contract_unidades §4, u535): gate isPad() bl 0x6c090
 * (ldrb de g_bScreenScale 0x1ec180) != 0. CORRECCION u535: el store
 * inicial de 0x50 es WORD (str @0x4faa6/0x4faa8), no byte. Tabla
 * completa (word offsets, ambos structs en paralelo):
 *   común:  +0=0x50, +4=SCH-0x50, +8=1, +0xc=SCW-0x3c, +0x14=1,
 *           +0x18=SCW-0xe6, +0x20=1, +0x24=SCW-0xa8, +0x28=SCH-0x32,
 *           +0x2c=1, +0x30=SCW-0x93, +0x34=SCH-0x69, +0x38=1,
 *           +0x3c=SCW-0x69, +0x40=SCH-0x93, +0x44=1, +0x48=SCW-0x32,
 *           +0x4c=SCH-0xa8, +0x50=1, +0x54=SCW-0x32, +0x58=SCH-0xd4,
 *           +0x5c=1
 *   quirk:  joypadData +0x10 = SCH-0x2d; JOYPAD_DATA +0x10 = SCH-0x3c
 *           y +0x1c = SCH-0x2d (joypadData +0x1c no se escribe).
 * Termina loadJoypadFromFile() bl 0x49e30 @0x4fb46 (hook). */
void ingamemenu_reset_joypad_4_ipad(const JoyPadEnv *env);

/* resetJoyPadTouchdata4iPad @0x4fb5c (Thumb, fin 0x4fc56; callers
 * gameMenuPaint @0x42746, controlCustomTouch @0x50376/0x5040c,
 * loadPlayingImgs @0x60430, contract_unidades §4, u535). 8 pares
 * (w,h) = calcScaledSize(GL_GetImageW/H(img), joypadData[+8 k]):
 *   CORRECCION u535: los punteros de imagen exactos son
 *   gamePlayingImg[0x47] (= *(gpi+0x11c), par 1), [0x1e] (par 2),
 *   [0x14] (par 3) y — tras adds r6,#4 @0x4fbc6 — [0x20] (= *(gpi+
 *   0x80), pares 4-8); el contrato decía "+0xfc/+0x78/+0x50/+0x7c" a
 *   secas. Getters: [img+0x14] (0x6cc9a) / [img+0x18] (0x6cc9e).
 *   Escalas: joypadData +8, +0x14, +0x20, +0x2c, +0x38, +0x44,
 *   +0x50, +0x5c (las "1" del layout). Destino: touch +0x00..+0x3c
 *   (u32). calcScaledSize = paperdoll_calc_scaled_size @0x4fa5c. */
void ingamemenu_reset_joypad_touchdata_4_ipad(const JoyPadEnv *env);

/* unidades de draw del port de DELTA (agente bravo) */
void ingamemenu_draw_help(InGameMenu *m);
void ingamemenu_draw_game_info(InGameMenu *m, int cx, int y);
void ingamemenu_draw_lostmemory(InGameMenu *m);
void ingamemenu_draw_select(InGameMenu *m);
void ingamemenu_draw_setsystem(InGameMenu *m);

void ingamemenu_set_button_ui_base_info(InGameMenu *m, int x, int y,
                                        int w, int h, int a5, int a6);

void ingamemenu_set_button_ui_info_by_box_info(InGameMenu *m, int x,
                                               int w, int h, int a5);

#endif
