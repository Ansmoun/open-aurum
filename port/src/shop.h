/* shop.h — port 1:1 del sistema de tienda (M-lane ALFA).
 *
 * Unidad 1: shopKey @ELF 0x36f00..0x374bc (Ghidra 0x46f00; INDEX dice
 * 406 lineas y su rango ELF real 0x36f00 lo confirma el prologo
 * `push {r3,r4,r5,r6,lr}` b5 f0 — ver docs/contract_shop.md §1: el
 * pseudocodigo vive en extracted/pdc/shopKey.c como @00046f00).
 *
 * Unidad 2: shopTouch @ELF 0x37510..0x37b0a (Ghidra 0x47510; prologo
 * `push {r4,r5,r6,r7,lr}` f0 b5 + `sub sp,#0x24` 89 b0 verificado en
 * bytes @0x37510; el pseudocodigo extracted/pdc/shopTouch.c vive como
 * @00047510 = ELF+0x10000). Estructura (asm verificado):
 *
 *   Prologo @0x37510..0x37552:
 *     touch = getTouchEvent() bl 0x22e24 @0x37514 (struct: x @+0,
 *       y @+4, estado @+0x10); r4 = GOT base 0x79eb4.
 *     page = *(u8*)0x10ea3a @0x37522; page==1 -> base = 0x122e08
 *       @0x3753c; (s8)page==2 -> 0x120646 @0x37540; (s8)page==0 ->
 *       0x123b4a @0x37544; otro -> base = 0 @0x37536.
 *     readyTouchPress() bl 0x22d60 @0x3754a = (touch[0x10] != 0);
 *       != 0 -> EXIT @0x37b06.
 *     screen_a = *(int*)0x1ec188 @0x37558 (ancho H).
 *
 *   Rects (closePointToRect bl 0x22fac, caja INCLUSIVA):
 *     rect1 @0x37570: (screen_a-0x55, 0, 0x50, 0x1e) -> modo venta:
 *       *0x10e9d2=1 @0x37586, *0x10ea3b=2 @0x3758c, ceroes a3d/a4f/
 *       a4b/a4a @0x37592..0x375a4; switch (s8)*0x11c918 @0x375aa:
 *       ==3 -> guard (s8)*0x11d9ef > 0 @0x375c4 (si no EXIT), *0x10eddc=1,
 *       *(int*)0x10ea58 = 0x11d9f0 @0x375f4..f6 (valor del slot GOT),
 *       setButtonInfoIndex(0) bl 0x29b5c @0x375fa, setDrawItemInfoStartY2
 *       (0x3e) bl 0x2cba0 @0x37600, EXIT.
 *       ==4 -> igual con 0x11ccad / 0x11ccae @0x375d8..0x375f6.
 *       otro -> *0x11c944 = *0x11c938 @0x3760a..10; guard (s8)*0x11c941
 *       > 0 @0x3761c (si no EXIT sin play); *0x10eddc=1 @0x37626;
 *       setButtonInfoIndex(0)/setDrawItemInfoStartY2(0x3e), EXIT.
 *       (Esta rama NO llama play.)
 *     rect2 @0x3763c: (screen_a+5, 0, 0x50, 0x1e) -> modo compra:
 *       *0x10e9d2=0 @0x37648, *0x10ea3b=1 @0x3764e, ceroes a51/a4d/a3e/
 *       a3d @0x37654..66; guard *(i16*)0x123b4a >= 0 @0x3766e (si no
 *       EXIT); *(int*)0x10ea58 = 0x123b4a @0x3767c (base pagina 0);
 *       *0x10eddc=1 @0x37682; setButtonInfoIndex(0)/setDIISY2(0x3e), EXIT.
 *       (NO llama play.)
 *
 *   Franja de paginas (solo si *0x10e9d2 == 0) @0x3768e..0x37732:
 *     3 rects (0x72 + i*0x2d, 0x1b, 0x28, 0x28) i=0..2:
 *       hit -> *0x10ea3a = i (1->items 0x122e08, 2->0x120646, 0->
 *       0x123b4a), *0x10ea51=0, *0x10ea3e=0 @0x376d6..da; guard
 *       *(i16*)base >= 0 @0x376de; *0x10eddc=1 @0x376ec;
 *       setButtonInfoIndex(0)/setDIISY2(0x3e); *(int*)0x10ea58 = base +
 *       (s8)*0x10ea51*0x6a @0x376fa..0x37706; EXIT. (NO play.)
 *     rect sort @0x37724: (0xa, 0x1b, 0x28, 0x28) -> sortAllItemInven(0)
 *       bl 0x65b78 @0x3772e (r0 = resultado previo del rect = 0), EXIT.
 *
 *   Grid 4x4 tab1 (*0x10ea3b == 1) @0x37746..0x377d2: 16 rects
 *     ((i&3)*0x32+0x21, (i>>2)*0x28+0x65, 0x23, 0x23):
 *       hit -> *0x10ea3e = i @0x3777a; idx = (u8)(i + ((s8)*0x10ea51
 *       /16 redondeo a piso)*16) @0x37782..92 (asrs #0x1f/lsrs #0x1c/
 *       asrs #4/lsls #4); *0x10ea51 = *0x10ea4e = *0x10ea50 = idx
 *       @0x37794..a2; guard *(i16*)(base + idx*0x6a) >= 0 @0x377b0;
 *       *0x10eddc=1 @0x377c0; *(int*)0x10ea58 = base + idx*0x6a
 *       @0x377c6; setButtonInfoIndex(0)/setDIISY2(0x3e) via 0x375fa;
 *       EXIT. (NO play.)
 *
 *   Grid 4x4 tab2 (*0x10ea3b == 2) @0x37848..0x37924: mismos 16 rects:
 *       hit -> ceroes... no: *0x10ea3d = *0x10ea4f = *0x10ea4b =
 *       *0x10ea4a = i @0x3787a..8c; switch (s8)*0x11c918 @0x37898:
 *       ==3 -> guard (s8)*0x11d9ef > i @0x378ac (falla -> 0x37948 play);
 *       *0x10eddc=1 @0x378b6; *(int*)0x10ea58 = i*0x6a + 0x11d9f0
 *       @0x378e4..e8. ==4 -> igual con 0x11ccad / 0x11ccae @0x378c4..
 *       e8. otro -> *0x11c944 = *0x11c938 @0x378f4; guard (s8)*0x11c941
 *       > i @0x37902; *0x10eddc=1 @0x3790c. Tras TODAS: setButtonInfoIndex
 *       (0) @0x37910, setDIISY2(0x3e) @0x37916, y 0x37948: play(0x1b, 0)
 *       bl 0x58a20 @0x3794c (SIEMPRE, guard falle o no).
 *
 *   Rect salir @0x37926 (tras grids sin hit o tab no 1/2):
 *     (screen_b-0x28, 0, 0x28, 0x28) con screen_b = *(int*)0x1ec184
 *     @0x3792e: hit -> setGamePlayStatus(2) bl 0x22850 @0x37944 y cae a
 *     0x37948: play(0x1b, 0) @0x3794c. Sin hit -> colas @0x37952.
 *
 *   Colas @0x37952 (tab = (s8)*0x10ea3b):
 *     tab==1 @0x3795e: yv = isPad() bl 0x6c090 ? *(int*)0x1ec184+0x78 :
 *       0x11a @0x37966..72; rect scroll- (0xb, yv-0x14, 0x28, 0x28)
 *       @0x37982: re-check tab==1 @0x3798e (si no EXIT); guard
 *       (s8)*0x10ea51 > 0xf @0x379a0; *0x10ea51 -= 0x10 @0x379a6..ac;
 *       guard *(i16*)(base + (s8)*a51*0x6a) >= 0 @0x379b8; via 0x37a46:
 *       *0x10eddc = 1 (r2=1 del re-check), setButtonInfoIndex(0)
 *       @0x37a4a, setDIISY2(0x3e) @0x37a50, *(int*)0x10ea58 = base +
 *       (s8)*0x10ea51*0x6a @0x37a54..62, EXIT. (NO play.)
 *       rect scroll+ (0xd1, yv-0x14, 0x28, 0x28) @0x379e8: sin hit ->
 *       colas no-tab1 @0x37a66. Con hit: cnt = *(u8*)count de la pagina
 *       ACTIVA (*0x10ea3a: 1->0x122e06 @pool 0x37b54, 2->0x120644
 *       @0x37b58, 0->0x123b48 @0x37b50, otro -> 0 @0x37a00); guard
 *       (s8)*0x10ea51 < (s8)cnt-0x10 @0x37a1c..24 (mismo techo que kc
 *       0x23 de shopKey); *0x10ea51 += 0x10 @0x37a28..2e; guard item
 *       >= 0 @0x37a3a; *0x10eddc=1 @0x37a42; cola 0x37a46 comun, EXIT.
 *       (NO play.)
 *     tab!=1 @0x37a66: si *(int*)0x10eddc != 1 -> EXIT @0x37a6e.
 *       tab==2 @0x37a76: switch (s8)*0x11c918: ==3 -> guard (s8)*0x11d9ef
 *       <= (s8)*0x10ea4b -> EXIT @0x37aa4; ==4 -> igual con 0x11ccad /
 *       0x10ea4a @0x37ac0; otro -> (s8)*0x11c941 <= (s8)*0x10ea4f
 *       @0x37ada. Si el guard pasa: r0 = *(int*)0x1ec188 @0x37aa8 y
 *       0x37afe: buttonInfoWindowTouch2(r0+0xa, 0x1e) bl 0x35924
 *       @0x37b02, EXIT.
 *       tab!=2 (0 u otro) @0x37ae4: guard *(i16*)(base + (s8)*0x10ea51*
 *       0x6a) >= 0 @0x37af6 (si no EXIT); igual buttonInfoWindowTouch2.
 *
 *   Sustitucion base NULL (page invalida): el original leeria la
 *   direccion absoluta idx*0x6a; el port lee 0 y *(int*)0x10ea58 recibe
 *   idx*0x6a (misma sustitucion de la unidad 1).
 *
 * Estructura del original (verificado instruccion a instruccion con
 * capstone + tools/elfread.py, GOT base ELF 0x79eb4):
 *
 *   Prologo @0x36f00..0x36f70:
 *     page = (s8)*(u8*)0x10ea3a                    @0x36f08..0x36f0e
 *     page==1 -> cnt = (u8)(((s8)*(u8*)0x122e06 + sign>>30) >> 2),
 *                base = 0x122e08                   @0x36f36..0x36f6a
 *     page==2 -> cnt de 0x120644, base 0x120646    @0x36f50..0x36f6a
 *     page==0 -> cnt de 0x123b48, base 0x123b4a    @0x36f1c..0x36f6a
 *     otro    -> cnt = 0, base = NULL              @0x36f6c
 *     (division (x + (x<0 ? 3 : 0)) >> 2, aritmetica; cnt enmascarado u8;
 *      las bases son ARRAYS de items stride 0x6a cuyo i16 [0] es el id,
 *      confirmado por ldrsh [idx*0x6a + base] @0x3729a.)
 *
 *   Gates @0x36f70..0x36f9e:
 *     st = *(int*)0x10eddc; ==1 -> buttonInfoWindowKey() y EXIT @0x36f84;
 *     ==2|==0 -> sigue; otro -> EXIT @0x36f82.
 *     bkey = *(u8*)0x1066f8; ==0 -> EXIT @0x36f94.
 *     *(int*)0x10eddc = 0 @0x36f98; kc = *(int*)0x1066f4 @0x36f9e.
 *
 *   Dispatcher @0x36fa0..0x37008 (arbol adds/beq, mismo patron que
 *   CharInfoKey @0x30738):
 *     0x30/-0x10/0x10 -> EXIT-salir   @0x37380
 *     -3/0x34         -> cursor-      @0x370fc
 *     -5/0x35/0x37    -> ACCION       @0x37278
 *     -4/0x36         -> cursor+      @0x3717e (asm: -4 cae en 0x3717e
 *                        via bgt @0x36fbc, MISMO cuerpo que 0x36)
 *     -1/0x32         -> lateral-     @0x3700a
 *     -2/0x38         -> lateral+     @0x37074
 *     0x23            -> pagina +0x10 @0x3747e (techo (s8)count-0x10,
 *                        SIN dividir entre 4 @0x374ac..0x374b6)
 *     0x2a            -> cursor -0x10 @0x37460 (piso (s8)0xf)
 *     0x33            -> modo 1->2->0->1 @0x373f6
 *     0x31            -> sortAllItemInven(0) @0x37420 (r0 = *(u8*)0x10e9d2
 *                        = 0 demostrado: el guard previo exige ==0)
 *     0x39            -> toggle 0x10e9d2 + tab 2/1 @0x3742c
 *     default         -> EXIT @0x374bc (pop)
 *
 *   Cola comun @0x3745c: `strb r3,[r2]` escribe (u8) en la global cuyo
 *   puntero llega en r2 (pool del propio handler); inlined por caso.
 *
 *   Escritura modular @0x371b6..0x371c8 (tabs 1, cursores u8):
 *     r3 = v & 0x8000000f; si < 0: r3 = ((r3-1) | 0xfffffff0) + 1;
 *     *0x10ea3e = (u8)r3  (misma convencion %16 de CharInfoKey).
 *
 *   Handlers tab2 (seleccion de puntero por (s8)*(u8*)0x11c918):
 *     3 -> 0x10ea4b, 4 -> 0x10ea4a, otro -> 0x10ea4f @0x37054..0x37064
 *     (y equivalentes 0x3714c/0x37162/0x37174, 0x3720c..0x37214,
 *      0x37242..0x3726e, 0x374c8..0x374d0).
 *
 *   ACCION @0x37278 (tab1): item = *(i16*)(base + (s8)*0x10ea51*0x6a);
 *     item < 0 -> EXIT @0x3729e; si no: *0x10eddc = 1 @0x372a2,
 *     setButtonInfoIndex(0) bl 0x29b5c @0x372a6,
 *     setDrawItemInfoStartY(0x3e) bl 0x29e04 @0x372ac,
 *     *(int*)0x10ea58 = base + idx*0x6a @0x372ba..0x372bc, EXIT.
 *     (tab1 NO toca play.)
 *   ACCION (tab2): sel==3 -> guard *0x10ea4b < (s8)*0x11d9ef @0x372e6;
 *     setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x372f6;
 *     *0x10ea58 = idx*0x6a + *(int*)0x11d9f0 @0x3733e..0x37342.
 *     sel==4 -> igual con 0x10ea4a/0x11ccad/0x11ccae @0x3730a..0x37344.
 *     otro   -> *(int*)0x11c944 = *(int*)0x11c938 @0x3734e..0x37350;
 *     guard *0x10ea4f < (s8)*0x11c941 @0x37366.
 *     TODAS las ramas de tab2 terminan play(0x1b, 0) @0x3737a..0x373f0
 *     (incluso con guard fallado: bge 0x3737a salta directo al play).
 *
 *   EXIT-salir @0x37380 (tab==1 @0x37396 / tab==2 @0x373c0; otro EXIT):
 *     ceroes 0x10ea3e/0x10ea51/0x10ea4f/0x10ea4b/0x10ea4a (strb #0 x5),
 *     setGameStatusGamePlaying(1) bl 0x4a8c4 @0x373b8/0x373e2 (r0 = 1
 *     en AMBAS ramas: tab1 pasa r6=tab=1, tab2 hace movs r0,#1
 *     @0x373c4), setGamePlayStatus(tab) bl 0x22850 @0x373e8 (r0 = tab:
 *     1 o 2), play(0x1c, 0) @0x373ec..0x373f0.
 *     setGamePlayStatus @0x32850: *(int*)0x106758 = p @0x3285a,
 *     *(u8*)0x10ea41 = 0x19 @0x32862; si p==4 ademas setUnitStatus
 *     (inalcanzable desde shopKey: p = tab ∈ {1,2}; hook documentado).
 *
 *   Modo 0x33 @0x373f6: *(u8*)0x10e9d2 == 0; new = (page==1) ? 2 :
 *     (page==2) ? 0 : (page==0 ? 1 : sin cambio) @0x373fc..0x37412;
 *     *0x10ea51 = 0 @0x3741a; *0x10ea3e = 0 @0x3745c.
 *
 *   Toggle 0x39 @0x3742c: *0x10e9d2 = !*0x10e9d2; *0x10ea3b = 2 si el
 *     nuevo valor es 1, 1 si es 0 @0x3743a..0x37448; *0x10ea51 = 0
 *     @0x37450; *0x10ea3e = 0 @0x37456; *0x10ea3d = 0 @0x3745c.
 *
 * Sustituciones documentadas (regla 1 de ia-read/ORDENES.md):
 *   - buttonInfoWindowKey @0x450f4, sortAllItemInven @0x75b78 (que llama
 *     a sortItemInven, inventario no porteado) y setGameStatusGamePlaying
 *     @0x5a8c4 (toca GL_SetFontType y globals del motor de escena): HOOKS
 *     con registro de llamada (patron popup.h). Los args reales del asm
 *     se citan en cada hook.
 *   - setButtonInfoIndex @0x39b5c = *(int*)0x10eb04 (slot ELF 0x79684),
 *     setDrawItemInfoStartY @0x39e04 = *(int*)0x10eaf8 (slot ELF
 *     0x79694), setDrawItemInfoStartY2 @0x3cba0 = *(int*)0x10eaf0:
 *     escrituras locales directas (verificadas con elfread).
 *
 * Sin inventar: los campos usan el nombre g_<addr> de la global original.
 */
#ifndef SHOP_H
#define SHOP_H

#include <stdint.h>

typedef struct Shop Shop;

struct Shop {
    /* globals del original (bytes salvo que se indique) */
    uint8_t g_10ea3a;            /* page/modo de la tienda */
    uint8_t g_10ea3b;            /* tab (1 = lista tienda, 2 = sub-tabs) */
    uint8_t g_10e9d2;            /* gate de sort/pagina (0 = activo) */
    uint8_t g_10ea3d;            /* cursor sub-tab */
    uint8_t g_10ea3e;            /* cursor pagina (u8, %16 modular) */
    uint8_t g_10ea4a;            /* cursor sel==4 */
    uint8_t g_10ea4b;            /* cursor sel==3 */
    uint8_t g_10ea4d;            /* cursor aux (rect compra, cero) */
    uint8_t g_10ea4e;            /* cursor aux (grid tab1) */
    uint8_t g_10ea4f;            /* cursor sel==otro */
    uint8_t g_10ea50;            /* cursor aux (grid tab1) */
    uint8_t g_10ea51;            /* cursor principal (idx de item) */
    uint8_t g_10673c;            /* flag sortInventory @0x10673c
                                  * (GOT 0x7934c; deleteMultiItemPopupKey
                                  * @0x2c5e0 sortInventory(0) si != 0,
                                  * u100) */
    uint16_t g_10ea52;           /* *(GOT 0x7962c): cantidad de venta del
                                  * popup multi (sellMultiItemPopupKey
                                  * @0x2bd24 / Touch @0x2be84, u98) */
    uint8_t g_10eb04_pad;        /* separador (alineacion int) */
    intptr_t g_10ea58;           /* *(int*)0x10ea58: puntero de trabajo
                                    (base + idx*0x6a o idx*0x6a + base2;
                                    intptr_t desde u106: es un u32
                                    PUNTERO que moveItemShopToInven
                                    desreferencia @0x65514-1a, la
                                    truncacion a int segfaultaba en
                                    x86-64, mismo caso u105 de
                                    g_11d9f0/g_11ccae) */
    int g_10eddc;                /* *(int*)0x10eddc: estado/popup flag */
    int g_10eaf8;                /* m_nScrollStartY (setDrawItemInfoStartY) */
    int g_10eaf0;                /* m_nScrollStartY2 */
    int g_10eb04;                /* m_nButtonInfoIndex */

    uint8_t g_11c918;            /* seleccion de puntero tab2 (3/4/otro) */
    intptr_t g_11c938;           /* word @0x11c938 (fuente del copy; en
                                  * buyMultiItemPopup* contiene el puntero
                                  * al array de ids s16, u99) */
    uint8_t g_11c941;            /* bound del caso "otro" */
    intptr_t g_11c944;           /* word @0x11c944 (destino del copy) */
    uint8_t g_11ccad;            /* bound sel==4 */
    intptr_t g_11ccae;           /* base sel==4 (puntero u32 a records
                                  * stride 0x6a; dereferenciado por
                                  * removeShopItem u105) */
    uint8_t g_11d9ef;            /* bound sel==3 */
    intptr_t g_11d9f0;           /* base sel==3 (puntero u32 a records
                                  * stride 0x6a; dereferenciado por
                                  * removeShopItem u105) */

    /* counts de pagina (u8) y bases de items (arrays stride 0x6a) */
    uint8_t g_123b48;            /* max size @0x123b48 (GOT 0x792f8;
                                  * inventario cat 0) */
    uint8_t g_123b49;            /* cur size @0x123b49 (GOT 0x792e4;
                                  * buyMultiItemPopupKey @0x2c068 / Touch
                                  * @0x2c2e8, u99) */
    const uint8_t *items_123b4a; /* array @0x123b4a */
    uint8_t g_122e06;            /* count page 1 */
    const uint8_t *items_122e08; /* array @0x122e08 */
    uint8_t g_120644;            /* count page 2 */
    const uint8_t *items_120646; /* array @0x120646 */

    /* **(0x1066f8)/ **(0x1066f4): inputs de menu (patron ingamemenu) */
    const uint8_t *bkey_1066f8;
    const int *keycode_1066f4;

    /* inputs de touch (unidad 2): struct touch *(0x1066d0) (int x @+0,
     * int y @+4, byte estado @+0x10; la leen getTouchEvent @0x22e24 y
     * readyTouchPress @0x22d60); pantalla (AREA struct del popup:
     * 0x1ec188 = H ancho, 0x1ec184 = V alto) e isPad @0x7c090 (flag
     * global del motor, inyectable). */
    const uint8_t *touch_1066d0;
    int screen_a;                /* *(int*)0x1ec188 (default 480) */
    int screen_b;                /* *(int*)0x1ec184 (default 320) */
    int is_pad;                  /* isPad() @0x7c090 (0 = no pad) */
    int device_type;             /* getDeviceType() @0x7c0b0 (s8; 2 =
                                  * fondo plano en drawDarkBackground) */

    /* setGamePlayStatus @0x32850 (EXIT-salir): *(int*)0x106758 = p y
     * *(u8*)0x10ea41 = 0x19. p==4 llamaria a setUnitStatus (hook; desde
     * shopKey p = tab ∈ {1,2}, inalcanzable). */
    int set_play_status_106758;
    uint8_t status_10ea41;
    int set_play_status_count;
    void (*set_unit_status)(int a, int b, int c, int d, int e);

    /* hooks (sistemas no porteados; el registro local es el observable
     * del golden; NULL = solo registro) */
    void (*button_info_window_key)(void); /* bl 0x350f4, sin args */
    int button_info_window_key_count;
    void (*sort_all_item_inven)(int param); /* bl 0x65b78, r0=0 */
    int sort_all_item_inven_count;
    int sort_all_item_inven_param;
    void (*set_game_status_game_playing)(int v); /* bl 0x4a8c4, r0=1 */
    int ssgp_count;
    int ssgp_last_v;
    void (*button_info_window_touch2)(int a, int b); /* bl 0x35924,
                                     * r0 = *(int*)0x1ec188 + 0xa, r1=0x1e */
    int biwt2_count;
    int biwt2_last_a;
    int biwt2_last_b;

    /* play @0x68a20 (bl @0x3794c en touch; cola unica): play(id, flag) */
    int play_count;
    int last_play_id;
    int last_play_flag;

    /* registro de closePointToRect bl 0x22fac (geometria de los rects
     * para el golden): secuencia (bx, by, bw, bh) de cada llamada */
    int rects[48][4];
    int rect_count;

    /* ---- unidad 3: handleShopPopup @ELF 0x37b5c..0x37d1a ----
     *
     * Dispatcher de popups de la tienda (param_1 = tipo de popup):
     *   0 -> shopTouch() + shopKey() y return;
     *   4 -> drawQuestionPopup + questionPopupTouch + questionPopupKey;
     *        si key != 0 y *(u8*)0x10ede0 == 0 ejecuta la VENTA
     *        (*(GOT 0x7967c) == 0) o la COMPRA; else return;
     *   0xe -> drawBuyMultiItemPopup + touch + key;
     *   0xf -> drawSellMultiItemPopup + touch + key;
     *   otro -> drawBasePopup().
     *
     * VENTA (slot GOT 0x7967c == 0): price = getItemSellPrice(rec)
     * (bl 0x63b4c, rec = *(void**)item_ptr); resetMyMoney(price, 0)
     * (bl 0x60e54); ret = removeItemFromInvenUseIdx((s16)[rec], 1,
     * (s8)*0x10ea51) (bl 0x62f88); ret==0 -> rollback:
     * resetMyMoney(getItemSellPrice(rec), 1) y return; ret!=0 ->
     * setPopupInfo(0,-1,MSG_VENDIDO,0xfff9d7,-1,1) (bl 0x2b334;
     * msg = str @0x75d91 "KEY_STR_1915").
     *
     * COMPRA (flag != 0): rec = *(void**)item_ptr (NULL -> return);
     * kind = *(u8*)kind_ptr (slot 0x79554); ptbl = *(const int**)slot
     * 0x79640 (ITEM_PRICE_DATA):
     *   kind 3/4: t = rec[0x12]; mult = (t<=4) ? (s8)TABLA[t] : 0
     *     (tabla inline @0x777f8 = 1,5,0xa,1,1); id = (s16)[rec];
     *     price = ptbl[id] * mult; full = checkFullInven(id, 1)
     *     (bl 0x65074).
     *   otro: src = *(int*)src_ptr (slot 0x79634); *(int*)dst_ptr
     *     (slot 0x79638) = src; id = (s16)src[(s8)*0x10ea51] (u16);
     *     full = checkFullInven(id, 1); price = ptbl[id].
     * money = *(int*)money_ptr (slot 0x79380): money < price ->
     *   setPopupInfo(0,-1,MSG_SIN_DINERO,0xf03300,-1,1) (msg = str
     *   @0x75db7 "KEY_STR_1917"); return.
     *   full==2 -> resetMyMoney(price, 1); kind==3 -> id3 = (s8)
     *     *(int8_t**)slot 0x79748: r = moveItemShopToInven(id3)
     *     (bl 0x654dc); r!=0 -> removeShopItem(id3) (bl 0x62840);
     *     kind==4 -> idem con slot 0x7974c; otro -> putItemToInven(id,
     *     1, 0) (bl 0x65178); luego setPopupInfo(0,-1,MSG_COMPRADO,
     *     0xfff9d7,-1,1) (msg = str @0x75daa "KEY_STR_1916").
     *   full==3 -> setPopupInfo(0,-1,MSG_SIN_ESPACIO,0xf03300,-1,1)
     *     (msg = str @0x7632c, coreano "inventario sin espacio!!").
     *   otro full -> return sin efecto.
     *
     * Los slots GOT (0x79238/0x7967c/0x79624/0x79554/0x79640/0x79634/
     * 0x79638/0x796cc/0x79380/0x79748/0x7974c) estan SIN relocar en el
     * .so (R_ARM_RELATIVE con addend 0xffffffff, .so ofuscado); las
     * direcciones 0x10ede0 y 0x10ea51 vienen de docs/globals.md (uso
     * comun con questionPopupKey/leftRightQuestionPopup); el resto se
     * modela por su rol semantico con punteros inyectables. */
    uint8_t g_10ede0;            /* confirm del questionPopup */
    uint8_t popup_flag;          /* *(GOT 0x7967c): 0 = vender */
    const void *const *item_ptr; /* *(GOT 0x79624): [0] = rec */
    const uint8_t *kind_ptr;     /* *(GOT 0x79554): 3/4/otro */
    const int32_t *price_table;  /* *(GOT 0x79640): ITEM_PRICE_DATA */
    const intptr_t *src_ptr;     /* *(GOT 0x79634): *(p) = ptr array ids
                                  * (word 32-bit en ARM; intptr_t aqui) */
    intptr_t *dst_ptr;           /* *(GOT 0x79638): *(p) = *src_ptr */
    int32_t *money_ptr;          /* *(GOT 0x79380): dinero; u107: sin
                                  * const — resetMyMoney (bl 0x60e54)
                                  * ESCRIBE en él (str @0x60e64/@0x60e6e) */
    const int8_t *shop3_ptr;     /* *(GOT 0x79748): id tienda kind 3 */
    const int8_t *shop4_ptr;     /* *(GOT 0x7974c): id tienda kind 4 */

    /* hooks del dispatcher (registro local = observable del golden) */
    void (*draw_question_popup)(void);       /* bl 0x27ab0 */
    int dqp_count;
    void (*question_popup_touch)(void);      /* bl 0x27b84 */
    int qpt_count;
    int (*question_popup_key)(void);         /* bl 0x2b1f8 */
    int qpk_count;
    void (*draw_base_popup)(void);           /* bl 0x2b2d8 */
    int dbp_count;
    int dbmp_count;                          /* bl 0x2884c (port real
                                              * u104: shop_draw_buy_multi;
                                              * hook eliminado, precedente
                                              * u101/u102/u103) */
    int bmt_count;                           /* bl 0x2c2e8 (port real u99:
                                              * shop_buy_multi_touch) */
    int bmk_count;                           /* bl 0x2c068 (port real u99:
                                              * shop_buy_multi_key) */
    int dsmp_count;                          /* bl 0x285dc (port real
                                              * u103: shop_draw_sell_multi;
                                              * hook eliminado, precedente
                                              * u101/u102) */
    int smt_count;                           /* bl 0x2be84 (port real u98:
                                              * shop_sell_multi_touch) */
    int smk_count;                           /* bl 0x2bd24 (port real u98:
                                              * shop_sell_multi_key) */
    int dmt_count;                           /* bl 0x2c770 (port real u100:
                                              * shop_delete_multi_touch;
                                              * call-site real
                                              * handleItemInvenPopup
                                              * @0x3e4ac bl 0x3e514) */
    int dmk_count;                           /* bl 0x2c5e0 (port real u100:
                                              * shop_delete_multi_key;
                                              * handleItemInvenPopup
                                              * bl 0x3e518) */
    int (*get_item_sell_price)(const void *rec);  /* bl 0x63b4c */
    int gisp_count;
    int gisp_last_rec;
    int rmm_count;
    int rmm_last_price;
    /* u107: hook reset_my_money (bl 0x60e54) ELIMINADO — popup_reset_my_money
     * llama shop_reset_my_money(money_ptr, ...) (port real @shop.c). */
    int rmm_last_flag;
    int (*remove_item_from_inven_use_idx)(int id, int n, int sort);
    int rem_count;                           /* bl 0x62f88 */
    int rem_last_id;
    int rem_last_sort;
    uint8_t (*check_full_inven)(int id, int n);   /* bl 0x65074 */
    int cfi_count;
    int cfi_last_id;
    int cfi_last_n;                          /* u99 (buyMultiItemPopup*) */
    int pit_count;
    /* u107: hook put_item_to_inven (bl 0x65178) ELIMINADO — popup_put_item
     * llama inven_put_item (port real inventory.c @0x65178). */
    int pit_last_id;
    int pit_last_n;                          /* u99 (buyMultiItemPopup*) */
    int pit_last_flag;
    int mist_count;                          /* bl 0x654dc (port real
                                              * u106: shop_move_item_shop_
                                              * to_inven; hook eliminado,
                                              * precedente u101-u105) */
    int mist_last_id;
    int rsi_count;                           /* bl 0x62840 (port real
                                              * u105: shop_remove_shop_item;
                                              * hook eliminado, precedente
                                              * u101-u104) */
    int rsi_last_id;
    int (*get_sort_index)(int a);            /* bl 0x630d4 (u100:
                                              * deleteMultiItemPopupKey,
                                              * solo cat == 0) */
    int gsort_count;
    int gsort_last_a;
    int gsort_ret;
    void (*sort_inventory)(int a);           /* bl 0x629d8 (u100: solo key,
                                              * si *(u8*)0x10673c != 0) */
    int sinv_count;
    int sinv_last_a;
    void (*grp_draw_sub_image_ex)(int x, int y, int w, int h, int img,
                                  int srcx, int srcy, int p8, int p9,
                                  int p10); /* bl 0x69668 (u101) */
    int gsx_count;
    int gsx_last[10];
    void (*set_popup_info)(int a, int b, const void *msg, int c, int d,
                           int e);           /* bl 0x2b334 */
    int spif_count;
    int spif_last_a;
    int spif_last_msg;   /* 1915/1916/1917/0 = str FULL @0x7632c */
    int spif_last_c;
    int spif_last_d;
    int spif_last_e;

    /* --- drawShopInventory @ELF 0x36304 (unidad 4) ---
     * Globals via GOT base 0x79eb4 (slots SIN relocar, mapeo por rol y
     * cruce con unidad 3/popup): tab 0x7972c, assets 0x792d4 (+0x8c img
     * vacia / +0x90 img seleccion), recs_a 0x79754, cnt_a 0x79750,
     * cur_a 0x79748 (= shop3 del popup), recs_b 0x7975c, cnt_b 0x79758,
     * cur_b 0x7974c (= shop4), cnt_c 0x796d8, cur_c 0x79638 (= dst del
     * popup), flag nombres 0x79704, namebuf 0x7922c, itemdb 0x792e0
     * (recs 9B: +3 fila, +8 tipo), sprtab 0x792dc, idlist_var 0x79630,
     * idlist_init 0x79634 (= src del popup), namebase 0x792fc (recs
     * 0x2d), gold_y 0x79200, gold_val 0x79380 (= money del popup). */
    const uint8_t *inv_tab;
    const uint32_t *inv_assets;
    const void *inv_recs_a;
    const uint8_t *inv_cnt_a;
    const uint8_t *inv_cur_a;
    const void *inv_recs_b;
    const uint8_t *inv_cnt_b;
    const uint8_t *inv_cur_b;
    const uint8_t *inv_cnt_c;
    const uint8_t *inv_cur_c;
    const int32_t *inv_flag;
    char *inv_namebuf;
    const void *inv_itemdb;
    const int32_t *inv_sprtab;
    intptr_t *inv_idlist_var;    /* ** = lista de ids (s16) */
    intptr_t *inv_idlist_init;   /* ** = valor escrito en idlist_var */
    const void *inv_namebase;
    const int32_t *inv_gold_y;
    const int32_t *inv_gold_val;
    void (*grp_set_color)(int color);        /* bl 0x79228 */
    int gsc_count;
    int gsc_last;
    void (*grp_set_alpha)(int alpha);        /* bl 0x79230 */
    int gsa_count;
    int gsa_last;
    void (*grp_set_scale)(int v);            /* bl 0x79240 */
    int gss_count;
    int gss_last;
    void (*grp_fill_box)(int x, int y, int w, int h, int a, int b);
    int gfb_count;                           /* bl 0x79370 */
    int gfb_last[6];
    void (*grp_draw_image)(int id, int x, int y);   /* bl 0x79736 */
    int gdi_count;
    int gdi_last_id;
    int gdi_last_x;
    int gdi_last_y;
    void (*draw_game_ui_active_box)(int x, int y, int w, int h);
    int gab_count;                           /* bl 0x717a4 */
    int gab_last[4];
    int (*get_image_string_length)(const char *s);  /* bl 0x71e64 */
    int gisl_count;
    int gisl_last;
    int (*get_item_str_color)(int c);        /* bl 0x39b40: RETORNA
                                  * el color (usado por
                                  * drawItemSimpleInfoUsingItemIdFor
                                  * Craft u11) */
    int gisc_count;
    int gisc_last;
    void (*gl_draw_string)(const char *s, int x, int y, int f);
    int gds_count;                           /* bl 0x7c414 */
    int gds_last_x;
    int gds_last_y;
    int (*check_wear_item_inven)(const void *rec, int flag);
    int cwi_count;                           /* bl 0x381a0 */
    int cwi_last;
    void (*grp_draw_sub_image)(int x, int y, int w, int h, int spr,
                               int row);     /* bl 0x79668 */
    int gsi_count;
    int gsi_last_spr;
    int gsi_last_row;
    void (*draw_gold)(int x, int y, int val);/* bl 0x40ed8 */
    int dg_count;
    int dg_last[3];
    int inv_name_last;   /* offset del strcpy: cur*0x6a+0x2a o id*0x2d */

    /* ---- drawShop @ELF 0x36928..0x36e96 (unidad 5) ----
     * Prologo: tab byte = **(GOT 0x79730) (rol: tab de tienda 1/2/0,
     * coherente con 0x10ea3b de unidades 1-2; slot sin relocar);
     * dispatch por tab: cnt byte = **(0x794ac tab1 / 0x794b0 tab2 /
     * 0x792e4 tab0) y records = *(0x7961c = items_122e08 / 0x79314 =
     * items_120646 / 0x792e8 = items_123b4a); otro -> cnt 0, recs NULL
     * (ambos re-dispachados @0x469c2 tras el titulo). Dimensiones por
     * DOBLE indireccion: w = *(GOT 0x791f8) -> 0x1ec190 (scrwidth),
     * h = *(GOT 0x79200) -> 0x1ec184 (el mismo slot que gold_y de la
     * unidad 4), split = *(GOT 0x79210) -> 0x1ec188 (screen_a).
     * mode = *(u8*)(GOT 0x7967c) (= popup_flag unidad 3); tab2 =
     * *(u8*)(GOT 0x79554) (= kind_ptr); cursor venta = (s8)*(GOT
     * 0x796cc) (= 0x10ea51, g_10ea51); write-back venta **(GOT
     * 0x79624) (= item_ptr) = recs + (s8)*0x10ea51*0x6a; sprtab de
     * precios = *(GOT 0x79640) (= price_table); idlist = *(GOT
     * 0x79630/0x79634) (= inv_idlist_var/inv_idlist_init); namebuf =
     * *(GOT 0x7922c) (= inv_namebuf); gate item-info = *(int*)(GOT
     * 0x79704) (= inv_flag) == 1; tab de grid = *(u8*)(GOT 0x7972c)
     * (= inv_tab); cola cancel = *(int*)(GOT 0x795d4) == 0 (TYPE
     * 0x10edd8, docs/globals.md). Strings pc-rel: titulo "KEY_STR_37"
     * @G0x86318, etiquetas "BUY" @G0x86323 / "SELL" @G0x86327, caja
     * "Price" @G0x85c1f (comun a venta/tab3/tab4/otro), formato
     * sprintf "%d" @G0x84e30 (comun); tablas de multiplicador (s8)
     * {1,5,0xa,1,1} @G0x877ee (tab2==3) y @G0x877f3 (tab2==4), mismo
     * contenido que la tabla inline 0x777f8 de la unidad 3. */
    const uint8_t *ds_tab_ptr;     /* *(GOT 0x79730): tab byte */
    const uint8_t *ds_cnt_p1;      /* *(GOT 0x794ac): count page 1 */
    const uint8_t *ds_cnt_p2;      /* *(GOT 0x794b0): count page 2 */
    const uint8_t *ds_cnt_p0;      /* *(GOT 0x792e4): count page 0 */
    const int32_t *ds_w;           /* *(GOT 0x791f8): scrwidth */
    const int32_t *ds_h;           /* *(GOT 0x79200): alto (gold_y u4) */
    const int32_t *ds_split;       /* *(GOT 0x79210): screen_a */
    const int32_t *ds_cancel_flag; /* *(GOT 0x795d4): TYPE popup */

    void (*draw_game_ui_box)(int x, int y, int w, int h, int a, int b);
    int dgx_count;                 /* bl 0x71670 */
    int dgx_last[6];
    void (*draw_game_ui_width_box)(int x, int y, int w, int a, int b);
    int dgw_count;                 /* bl 0x71964 */
    int dgw_last[5];
    void (*gl_set_font_type)(int v);          /* bl 0x7c278 */
    int gsft_count;
    int gsft_last;
    void (*draw_thick_string)(const char *s, int x, int y, int f);
    int dts_count;                 /* bl 0x71e82 */
    int dts_last_x;
    int dts_last_y;
    int dts_last_f;
    void (*draw_my_inventory_on_menu)(void);  /* bl 0x41ca4 */
    int mi_count;
    void (*grp_draw_shop_inventory)(int px, int py);  /* bl 0x46304 */
    int si_count;
    int si_last_x;
    int si_last_y;
    void (*draw_item_simple_info2)(int off, int x, int y);
    int dis2_count;                /* bl 0x3e9e8; off = rec - base */
    int dis2_last[3];
    void (*draw_item_simple_info_using_item_id)(int id, int x, int y,
                                                int f);
    int disi_count;                /* bl 0x3f318 */
    int disi_last[4];
    void (*draw_cancel_button)(void);         /* bl 0x70bdc */
    int cb_count;
    int (*get_sell_price)(void);   /* bl 0x73b4c, sin args (lee
                                    * *(int*)0x10ea58 del item_ptr) */
    int gsp_count;
    int gsp_last;
    int ds_ipw_last;   /* offset del ultimo write-back *item_ptr (venta) */

    /* ---- checkCraftAlchemy @ELF 0x283b0..0x2848e +
     * getCheckCraftAlchemy @ELF 0x284bc (unidad 6) ----
     * Recorre 0x22 recetas (stride 0xe) de *(GOT 0x79618)
     * (EQUIP_RECIPE_DATA): 3 ingredientes como pares u16 (id,
     * cantidad) @+2/+4, +6/+8, +0xa/+0xc; por ingrediente con
     * (s16)id >= 0 llama getItemInvenType (bl 0x72930; 1 = stuff
     * 0x122e08/count *(GOT 0x794a8), 2 = card 0x120646/count *(GOT
     * 0x79310), 0 = main 0x123b4a/count *(GOT 0x792e4 = ds_cnt_p0),
     * otro -> have 0 SIN llamada) y luego getItemTotalCount (bl
     * 0x75018, args: inven, (s8)*count, id) y GRP_SetColor(0xff0000)
     * @0x38424 (SIEMPRE que id >= 0, incluso con tipo desconocido).
     * ok por ingrediente: carry(have >=u (s16)need) + signo(need) -
     * signo(have) != 0 (quirk de signos del asm @0x38432..38; un
     * ingrediente con ok=0 CORTA el bucle interno @0x38440: los slots
     * restantes no se evaluan). Peso final: r4 = carry(*money(0x79380
     * = money_ptr u3) >=u (s8)need_gold[i](0x79620, ldrsb)) +
     * signo(need_gold) - signo(money) (@0x3846a..70) y check =
     * ok & (-r4) escrito en
     * *(GOT 0x79614) (crystalCraftCheck u8[0x22]) @0x3847c. El getter
     * @0x284bc lee check[idx] sin limites (ldrb [r3,r0]). */
    const uint8_t *al_recipes;     /* *(GOT 0x79618) */
    const uint8_t *al_need_gold;   /* *(GOT 0x79620): s8[0x22] */
    uint8_t *al_check;             /* *(GOT 0x79614): u8[0x22] out */
    const uint8_t *al_cnt_stuff;   /* *(GOT 0x794a8) */
    const uint8_t *al_cnt_card;    /* *(GOT 0x79310) */
    int (*get_item_inven_type)(int id);       /* bl 0x72930 */
    int giit_count;
    int giit_last_id;
    int giit_last;
    int (*get_item_total_count)(const void *inven, int cnt, int id);
    int gitc_count;                           /* bl 0x75018 */
    int gitc_last_cnt;
    int gitc_last_id;
    int gitc_last;

    /* ---- checkCraftCrystal @ELF 0x2834c..0x2838e +
     * getCheckCraftCrystal @ELF 0x283a0 (unidad 7) ----
     * Recorre 0x30 entradas (stride 0xe) de *(GOT 0x79610): solo lee
     * el id u16 en +2 de cada bloque (ldrsh @0x3836e) y llama
     * getItemTotalCount (bl 0x75018 @0x38372) con inventario FIJO
     * *(GOT 0x79314 = items_120646, cards) y count (s8)**(GOT
     * 0x794b0 = ds_cnt_p2 u5); sin tipo ni dinero. check[i] = have >
     * 2 (cmp r0,#2 bgt con signo @0x38380..84) escrito en *(GOT
     * 0x79514) (u8[0x30]) @0x38388. El getter @0x283a0 lee
     * check[idx] sin limites (ldrb [r3,r0] @0x383a6). */
    const uint8_t *cr_recipes;     /* *(GOT 0x79610) */
    const uint8_t *cr_cnt;         /* *(GOT 0x794b0) = ds_cnt_p2 */
    uint8_t *cr_check;             /* *(GOT 0x79514): u8[0x30] out */

    /* ---- drawCraftCrystalPopup @ELF 0x2f684..0x2f81e (unidad 8) ----
     * Popup de forja de cristal. getPopupArea (bl 0x277bc) -> area;
     * box(x=*(area+8), y=*(area+0xc), 0xf0, 0xb4, 0, 1); widthboxes
     * (split-0x4b, y+0x96, 0x3e, 0, 0x10) y (split+0xe, ...) con
     * split = **(GOT 0x79210 = ds_split u5); drawImageAlphabet("YES"
     * @ELF 0x7521d, split-0x2c, y+0x9b, 1,0,1,0,0) y ("NO" @0x75221,
     * split+0x2d, ...) (bl 0x70998 G). id_info = (s16)rec[idx].w0 y
     * id_cnt = (s16)rec[idx].w1 (ldrsh @0x2f71e / @0x2f756) con idx
     * = (s8)**(GOT 0x796fc) y rec = *(GOT 0x79610 = cr_recipes u7);
     * drawItemSimpleInfoUsingItemIdForCraft(id_info, split-0x5a,
     * yb-0x3c) (bl 0x2f5bc) con yb = **(GOT 0x79214). have =
     * getItemTotalCount (bl 0x65018; items_120646, (s8)*cr_cnt u7,
     * id_cnt); SetColor(have > 2 ? 0xffffff : 0xf03300) @0x2f764..6e;
     * strcpy(namebuf 0x7922c u4, namebase 0x792fc u4 + 0x2d*id_cnt);
     * GL_DrawString(namebuf, split-0x46, yb+0x23, 0); sprintf
     * (namebuf, "%d/%d" @ELF 0x75ea1, have, 3); GL_DrawString
     * (namebuf, split, yb+0xa, 1). Loop i=0..2 (x = split-0x28 +
     * i*0x28, y = yb-0xf): GRP_DrawImage(*(int*)(assets 0x792d4 u4 +
     * 0xc4), x, y, 4, 0) (bl 0x7964a, 5 args) SIEMPRE; si (s16)i <
     * have: GRP_DrawSubImage(x, y, 0x12, 0x12,
     * sprtab[(s8)itemdb[id_cnt*9+8]], (s8)itemdb[id_cnt*9+3]*0x12,
     * 0, 4, 0) (bl 0x79618, 9 args; ldrsb con signo en ambos
     * campos). */
    const uint8_t *ccp_idx_ptr;    /* *(GOT 0x796fc): idx receta (s8) */
    const int32_t *ccp_ybase;      /* *(GOT 0x79214): y base */
    const void *(*get_popup_area)(void);      /* bl 0x277bc */
    int gpa_count;
    void (*draw_image_alphabet)(const char *s, int x, int y, int a,
                                int b, int c, int d, int e);
    int gia_count;                            /* bl 0x70998 */
    int gia_last_x;
    int gia_last_y;
    void (*draw_item_simple_info_using_item_id_for_craft)(int id,
                                                          int x, int y);
    int dic_count;                            /* bl 0x2f5bc */
    int dic_last[3];
    void (*grp_draw_image_full)(int id, int x, int y, int a, int b);
    int gdi5_count;                           /* bl 0x7964a */
    int gdi5_last[5];
    void (*grp_draw_sub_image_full)(int x, int y, int w, int h,
                                    int spr, int row, int a, int b,
                                    int c);
    int gsi9_count;                           /* bl 0x79618 */
    int gsi9_last[9];

    /* ---- drawCraftItemPopup @ELF 0x2f864..0x2fa48 (unidad 9) ----
     * Popup de forja de equipo (hermano de la unidad 8). Misma
     * cabecera (area/box/widthboxes/YES-NO), info con offsets
     * DISTINTOS (split-0x5f, yb-0x46). idx = (s8)**(GOT 0x796fc =
     * ccp_idx_ptr u8) e yb = **(GOT 0x79214 = ccp_ybase u8);
     * recetas = *(GOT 0x79618 = al_recipes u6), id_info =
     * (s16)rec[idx].w0. Gate con *(GOT 0x794c0) (slot NUEVO, u8 por
     * receta; NO es el crystalCraftCheck 0x79614 de la unidad 6):
     * check[idx] == 0 -> NO craftable: SetColor(0xff0000), sprintf
     * (namebuf, "%s \xed\x95\x84\xec\x9a\x94!" @ELF 0x75ea7, msgtbl
     * (GOT 0x797a0, strings stride 0x31) + 0x31*(s8)idx) y
     * GL_DrawString(namebuf, split, yb+0x1c, 4). Craftable: loop k =
     * 0..2 (y = yb-0x20, paso 0x10) con pares u16 (id, need) en
     * rec+2/+4, +6/+8, +0xa/+0xc (mismos slots que la unidad 6);
     * strcpy(namebuf, namebase 0x792fc + 0x2d*id) SIEMPRE; id >= 0 ->
     * getItemInvenType (bl 0x62930; OJO counts de PAGINA u5, no los
     * de alquimia: t==1 -> items_122e08/cnt *(GOT 0x794ac =
     * ds_cnt_p1), t==2 -> items_120646/cnt *(GOT 0x794b0 =
     * ds_cnt_p2 = cr_cnt), t==0 -> items_123b4a/cnt *(GOT 0x792e4 =
     * ds_cnt_p0), otro -> have 0) + getItemTotalCount (bl 0x65018,
     * contadores gitc_* compartidos); SetColor(0xff0000) SIEMPRE y
     * SetColor(0xffffff) si have >= need (cmp/blt con signo tras
     * sxth de ambos); GL_DrawString(name, split-0x4f, y, 0) +
     * sprintf(namebuf, "%d/%d" @ELF 0x75ea1, have, need) +
     * GL_DrawString(buf, split+0x51, y, 2). id < 0: solo strcpy, sin
     * draws (y avanza igual). */
    const uint8_t *cip_check;      /* *(GOT 0x794c0): u8 por receta */
    const void *cip_msgtbl;        /* *(GOT 0x797a0): stride 0x31 */

    /* ---- forja (unidades 13/14: forge CrystalCraft y EquipCraft) ----
     *
     * Globals nuevos (GOT base 0x79eb4, verificado igual que unidades
     * 1-11): 0x10e98a = modo forja (escrito 0x16 por kc 0x33 / rect tab),
     * 0x10e9d1 = tab de forja (dispatcher handleForge @0x41d4a: 2 =
     * crystal-craft, 3 = equip-craft; el binario gana),
     * 0x10e9a5 = lista de items del equip-craft (char por slot, indexada
     * por el cursor 0x10ea3d con signo), 0x1ec18c/0x1ec190 = AREA del
     * popup (y del rect YES, x del rect de salir). */
    uint8_t g_10e98a;              /* modo forja */
    uint8_t g_10e9d0;              /* slot de melting (item colocado;
                                    * getMeltingResultRate @0x65bf8 lee
                                    * (s16)items[(s8)*0x10e9d0*0x6a]) */
    uint8_t g_10e9d1;              /* tab forja (2 crystal, 3 equip) */
    const uint8_t *itemlist_10e9a5;/* lista u8 indexada por cursor */
    int area_1ec18c;               /* *(int*)0x1ec18c (default 240) */
    int area_1ec190;               /* *(int*)0x1ec190 (default 480) */

    /* u24 handleForge @ELF 0x41d30: dispatcher de la forja. 0x10eafe =
     * (s16) que devuelve getItemSelectIndex @0x28324 (GOT 0x79604);
     * 0x11c948 = puntero (BSS) a tabla u8 indexada por (s8)0x10ea4f
     * (evento 0x13 escribe tab[(s8)0x10ea4f] en 0x10e9d0 @0x41efe).
     * Hooks de funciones aun no porteadas: drawItemSelectPopup 0x3221c,
     * itemSelectPopupTouch 0x2dc50, itemSelectPopupKey 0x2db30,
     * freeTmpItemInven 0x638dc, drawProcessItem 0x39e24 (bl @0x41ed2/
     * 0x41ed6/0x41eda/0x41f0c/0x41f36). Hook: NULL = solo registro. */
    int16_t g_10eafe;              /* (s16) @0x10eafe (GOT 0x79604) */
    const uint8_t *tab_11c948;     /* *(int*)0x11c948 (u8 por 0x10ea4f) */
    void (*draw_item_select_popup)(const void *items);  /* bl 0x3221c */
    void (*item_select_popup_touch)(void);              /* bl 0x2dc50 */
    void (*item_select_popup_key)(void);                /* bl 0x2db30 */
    void (*free_tmp_item_inven)(void);                  /* bl 0x638dc */
    void (*gil_free)(void *);        /* MC_knlFree bl 0x6bfc4 (u115:
                                      * lo usan freeTmpItemInven y
                                      * getItemListFromData); NULL ->
                                      * free() */
    void (*draw_process_item)(int x, int y);            /* bl 0x39e24 */
    int disp_count;                /* bl 0x3221c @0x41ed2 */
    int dispt_count;               /* bl 0x2dc50 @0x41ed6 */
    int dispk_count;               /* bl 0x2db30 @0x41eda */
    int fti_count;                 /* bl 0x638dc @0x41f0c */
    int dpro_count;                /* bl 0x39e24 @0x41f36 */
    int dpro_last_x;
    int dpro_last_y;

    /* --- u25 utilidades A2 (TIENDA/ALQUIMIA/CRAFT) ---
     * GOT base 0x79eb4 en todas. isRecipeAll @0x64fc0: tabla = *(GOT
     * 0x794b8 -> 0x110c50), 0x1e bytes u8. initUsingCrystalSlotInfo
     * @0x65004: struct = *(GOT 0x79d84 -> 0x11c914), 2 x s16 a -1.
     * shopItemReset @0x65f00: cnt_a = *(GOT 0x79750 -> 0x11d9ef) (a 0),
     * cnt_b = *(GOT 0x79758 -> 0x11ccad) (a 0), n_a = (s8)*(u8*)
     * *(GOT 0x79b8c -> 0x11d9ee), recs_a = *(GOT 0x79754 -> 0x11d9f0)
     * (s16 -1 por record, stride 0x6a), n_b = (s8)*(u8*)*(GOT 0x79b90
     * -> 0x11ccac), recs_b = *(GOT 0x7975c -> 0x11ccae).
     * getItemIdInShop @0x65dd0: struct = *(GOT 0x79318 -> 0x11181c)
     * (id (s16) en +0x90), ventana db = *(GOT 0x792e0, itemdb stride 9,
     * 868 records (ip = 0x5828/0x1a)), tabla Y = *(GOT 0x795f0 ->
     * 0xe7bc2, stride 0x1a, campo (s16)+6); getRandom @0x6baf4 (ya
     * portado como hook rng). getCrystalSocketCount @0x6436c usa el
     * itemdb 0x792e0 ya modelado (inv_itemdb). */
    const uint8_t *recipe_all_110c50;   /* *(GOT 0x794b8) */
    int16_t *crystal_slot_11c914;       /* *(GOT 0x79d84) */
    uint8_t *reset_cnt_a;               /* *(GOT 0x79750) */
    uint8_t *reset_cnt_b;               /* *(GOT 0x79758) */
    const uint8_t *reset_n_a;           /* *(GOT 0x79b8c) */
    const uint8_t *reset_n_b;           /* *(GOT 0x79b90) */
    void *reset_recs_a;                 /* *(GOT 0x79754) */
    void *reset_recs_b;                 /* *(GOT 0x7975c) */
    const void *gis_79318;              /* *(GOT 0x79318) */
    const void *gis_y_795f0;            /* *(GOT 0x795f0) */
    int (*get_random)(int n);           /* bl 0x6baf4 */
    int (*fluctuant)(int n);            /* bl 0x6bbd4 (u302) */
    int (*decide_rate)(int rate);       /* bl 0x6bb80 (u302) */

    /* --- u26 popups crystal-equip (extract/equip) ---
     * crystalExtractSelect @0x2b754 y crystalEquipPopupSelect
     * @0x2b7d0 (GOT base 0x79eb4). Callees aun no en el port:
     * removeItemFromInven @0x6301c (SUBSISTEMAS.md lo marca
     * "PORTADA event.c" pero no existe en port/src -> hook, entrada
     * stale a corregir), removeCopyItem @0x62d60 (A6 FALTANTE),
     * resetMyStat @0x5d174. inven_get_main_item_index @0x28334 /
     * inven_main_sel_ptr @0x10eafc son de BRAVO (B2): se declaran
     * extern weak en shop.c para enlazar en solitario. Hooks: NULL =
     * solo registro. */
    int (*remove_item_from_inven)(int id, int n);   /* bl 0x6301c */
    int rifn_count;
    int rifn_last_id;
    int rifn_last_n;
    void (*remove_copy_item)(int id, int idx);      /* bl 0x62d60 (u110:
                                             * firma 1:1, r1 = idx; en
                                             * crystalEquipPopupSelect
                                             * @0x2b826 r1 = (s8)0x10ea4e) */
    int rci_count;
    int rci_last_id;
    void (*reset_my_stat)(const void *unit);        /* bl 0x5d174 */
    int rms_count;
    const void *rms_last_unit;

    /* --- u27 popups crystal-equip-inven-question (touch/key) ---
     * crystalEqupInvenQuestionPopupTouch @0x2ad0c y ...Key @0x2ae4c
     * (GOT base 0x79eb4). Globals: 0x10ea4f (ya en Shop), 0x11c940
     * (size byte, escrito 0x70), 0x11c941 (count de la lista),
     * 0x11c93c y 0x11c948 (ptrs del buffer 0x70; 0x11c948 es la
     * "tabla" que leia u24 via su slot), 0x10ede0 (confirm byte,
     * misma que question.c), 0x10ea92 (estado 1/2, ya en Shop),
     * 0x11e872 (records escaneados), 0x1066f8/0x1066f4 (draw_flag /
     * key code, como question.c). Callees: freeTmpItemInven 0x638dc
     * (hook ya existente), getItemList 0x643b4 (hook ya existente),
     * alloc 0x1acb0 (nuevo hook), getTouchEvent 0x22e24 /
     * readyTouchPress 0x22d60 / getPopupArea 0x277bc (modelos ya
     * existentes), helper usable-record 0x64320 (portado 1:1 como
     * estatico). drawCrystalEqupInvenQuestionPopup @0x28078 es render
     * puro (0x61670/0x6964a/0x62622/0x622ac/0x61964/0x69228/0x6c414):
     * NO portado en sesion [G] (regla 4), pendiente sesion visual. */
    uint8_t ceq_size_11c940;       /* escrito 0x70 (strb @0x2ad5e) */
    uint8_t ceq_cnt_11c941;        /* count de indices utiles */
    uint8_t *ceq_buf_11c93c;       /* *(0x11c93c) = buffer */
    uint8_t *ceq_buf_11c948;       /* *(0x11c948) = buffer (tab u24) */
    /* getItemList @0x643b4 (u141) lee ademas: mySkillLevel (GOT
     * 0x795ec -> 0x11c37f, array 98B, casos 4 con offsets 0x42/0x44)
     * y el byte flag 0x11c5a1 (GOT 0x794a4, casos 3 y 4; global SIN
     * documentar en docs/globals.md — citar en SUBSISTEMAS). */
    const uint8_t *gil_skill_11c37f;   /* mySkillLevel (GOT 0x795ec) */
    const uint8_t *gil_flag_11c5a1;    /* byte flag (GOT 0x794a4) */
    /* g_10ede0 (confirm byte) ya existe: campo de la unidad 3 @350. */
    void *(*alloc_1acb0)(int size);/* blx 0x1acb0 (malloc 0x70) */
    int ceq_pt_count;              /* calls a 0x64320 en el scan */
    int ceq_spt_count;             /* setPopupType via set_popup_type */

    /* ---- u28: gemShopTouch @ELF 0x3fe44 (drawGemShop @0x3fc30 es
     * render-only, NO portado en sesion [G], regla 4) ----
     *
     * Globals (GOT base 0x79eb4): 0x79400 -> 0x110ae8 (gemas/money,
     * ldr r4,[r3] @0x3fedc); 0x79414 -> 0x1066eb (BSS, array de
     * precios int, ldr [r0,r3] @0x3fee8 con r0 = sel*4); 0x79888 ->
     * 0x7cdb9 (byte A request compra, .data ff en file); 0x79884 ->
     * 0x7cdb8 (byte B estado, .data ff en file); 0x79740 -> 0x10e988
     * (gate u8, ldrb @0x3ffce); 0x791f8 -> 0x1ec190 NO se usa aqui
     * (el rect medio usa box[0]/2 + box[8] - 0x14, ldr [r7]/[r7,#8]
     * @0x3ffae-b6). Tabla .rodata 0x7cda0 = 6 class names Java
     * (0x7593a..0x759d1, "com.oddyarts.aur*"), copiada a stack
     * (ldm/stm @0x3fe66-70). setSelectIndex/getSelectIndex
     * @0x28d70/@0x28d80 = writer/reader de 0x10ea98 (inline).
     * getBoxUIInfo @0x28cf4 y getButtonUIInfo @0x28d64 = hooks
     * (structs de layout del menu in-game, no portadas). 0x1c8c4 =
     * helper JNI (blx vtable @0x1c8e6/@0x1c902) -> hook. 0x22850
     * (setGamePlayStatus) y 0x4a8c4 (setGameStatusGamePlaying) y
     * 0x2cbb0 (changeInGameMenu) reutilizan helpers/campos
     * existentes; setUnitStatus directo @0x3ff8e (r1 = 4) -> hook
     * propio (el hook set_unit_status existente firma 5 args para el
     * path p==4 de setGamePlayStatus). */
    const int32_t *(*get_box_ui_info)(void);    /* bl 0x28cf4 @0x3fe4e */
    const int32_t *(*get_button_ui_info)(void); /* bl 0x28d64 @0x3fe54 */
    int select_index_10ea98;       /* 0x10ea98 (set/get 0x28d70/0x28d80) */
    int gem_money_110ae8;          /* *(0x110ae8) @0x3fedc */
    int gem_prices_1066eb[6];      /* *(0x1066eb + sel*4) @0x3fee8 */
    int gem_strs_7cda0[6];         /* copia tabla .rodata 0x7cda0 */
    uint8_t gem_req_a_7cdb9;       /* byte A @0x3ff4c (ldrsb) */
    uint8_t gem_req_b_7cdb8;       /* byte B @0x3ff54 (ldrsb) */
    uint8_t s2_10e988_0;           /* gate (u8)*0x10e988 @0x3ffce */
    void (*gem_open_activity)(int str_addr, int idx); /* bl 0x1c8c4 */
    int goa_count;
    int goa_last_str;
    int goa_last_idx;
    void (*gem_set_unit_status)(void *unit, int st); /* bl 0x58df0 */
    int gsus_count;
    void *gsus_last_unit;
    int gsus_last_st;

    /* setPopupType @ELF 0x29e14 (bl @0x387f8/0x38f4e/0x38966/0x390c8):
     * r0 = 0x15 en todas las ramas de forja. Hook: NULL = solo registro. */
    void (*set_popup_type)(int t);
    int spt_count;
    int spt_last_t;

    /* changeInGameMenu @ELF 0x2cbb0 (bl @0x38808 key crystal,
     * 0x38f5a key equip, 0x38994 touch crystal, 0x390f6 touch equip):
     * siempre (0x1c, 0) desde la forja. Hook. */
    void (*change_in_game_menu)(int state, int init);
    int cigm_count;
    int cigm_last_state;
    int cigm_last_init;

    /* ---- forja draw (unidades 15/16: drawForgeCrystalCraft /
     * drawForgeEquipCraft) ----
     *
     * Globals nuevos (GOT base 0x79eb4): 0x79784 = tabla de strings
     * de tipo del item (stride 0x1d, indexada por (s8)itemdb[id*9]),
     * 0x79300 = tabla de textos de descripcion (stride 0x99, indice
     * id > 0x283 ? id-0x284 : 0), 0x792bc = struct GRP de la forja
     * (+0x10 strip de 8 dots, +0x98/+0x9c flechas de scroll).
     * Reusa: 0x791f8/0x79200 (screenW/H), 0x79210 (ds_split),
     * 0x792d4 (assets +0x8c/+0xc0), 0x792dc/0x792e0/0x7922c/0x792fc
     * (sprtab/itemdb/namebuf/namebase), 0x79610 (cr_recipes). */
    const char *tstr_79784;        /* strings de tipo, stride 0x1d */
    const char *desc_79300;        /* descripciones, stride 0x99 */
    const int32_t *forge_grp_792bc;/* struct GRP forja */

    /* drawSimpleText @ELF 0x622ac (bl @0x385d6): 7 args
     * (txt, x, y, w, m, f, color). Hook: NULL = solo registro. */
    void (*draw_simple_text)(const char *txt, int x, int y, int w,
                             int m, int f, int color);
    int dst_count;
    int dst_last[7];

    /* GL_DrawString con string arbitrario (bl 0x6c414; el wrapper
     * inv_draw_string u2 siempre manda inv_namebuf). */
    int fds_count;
    int fds_last_x;
    int fds_last_y;

    /* Log de ops del draw de forja (sustitucion documentada del log
     * de hooks de las unidades 8/9): entradas "op:args" separadas
     * por ';' escritas por el port; forge_ops = buffer del CLI. */
    char *forge_ops;
    int forge_ops_cap;
    int forge_ops_n;

    /* u16 specifics (drawForgeEquipCraft): 0x792d4+0xcc = imagen de
     * fila bloqueada (itemlist[base+i] == 0 -> DrawImage @0x38bd4);
     * y del detalle locked = **(GOT 0x79214 = ccp_ybase u8) @0x38dbe;
     * recetas = al_recipes (GOT 0x79618, NO cr_recipes 0x79610);
     * checks = al_check via getCheckCraftAlchemy @0x284bc;
     * checkEquipItem @0x63b3c = item_check_equip (item.c). */

    /* ---- forja (u18: forgeEnchantKey @0x37d68 / forgeEnchantTouch
     * @0x37f40) ----
     *
     * Globals nuevos (GOT base 0x79eb4, pool key 0x37efc..0x37f3c y
     * touch 0x380ec..0x3813c): 0x10ea40 = inGamePreStatus (estado de
     * confirmacion del enchant: 1 -> devolver item al equip 0x11e872,
     * 2 -> moverlo a la pagina 0 del inventario 0x123b4a), 0x10ea92 =
     * slot de equip seleccionado (s8), 0x10ea54 = u16 escrito 0x84,
     * 0x106754 = u8 escrito 0, 0x11cc42 = item colocado en la forja
     * (struct 0x6a; leido id (s16)[0] y color (s8)[0xc] y +0x12),
     * 0x11e872 = inventario de equip (records 0x6a). 0x123b49 (count
     * pagina 0) ya esta como ds_cnt_p0 (GOT 0x792e4 -> 0x123b49). */
    uint8_t g_10ea40;              /* estado confirm enchant */
    uint8_t g_10ea92;              /* slot de equip seleccionado */
    uint16_t g_10ea54;             /* escrito 0x84 (strh @0x37e18/0x37ff2) */
    uint8_t g_106754;              /* escrito 0 (strb @0x37dca/0x37ff8) */
    const uint8_t *forge_item_11cc42;  /* item en forja (struct 0x6a) */
    uint8_t *equip_inv_11e872;     /* inventario equip (records 0x6a) */

    /* setItem @ELF 0x64230 (bl @0x37e74/0x37ecc key, 0x38068/0x380c0
     * touch): setItem(dest, (s16)item[0], (s8)item[0x12]). Hook: NULL
     * = solo registro. */
    void (*set_item)(void *dst, int id, int color);
    int sit_count;
    int sit_last_id;
    int sit_last_color;

    /* searchEmptyIdx @ELF 0x627ae (bl @0x37eb2/0x380a6):
     * searchEmptyIdx(items_123b4a, (s8)*(u8*)0x123b48). Hook. */
    int (*search_empty_idx)(const uint8_t *base, int flag);
    int sei_count;
    int sei_last_flag;
    int sei_last_ret;

    /* getItemList @ELF 0x643b4 (bl @0x37e38/0x37f86): r0 = 0xe. Hook. */
    void (*get_item_list)(int n);
    int gil_count;
    int gil_last_n;

    /* canISave @ELF 0x34614 (bl @0x37dda/0x37fb2). 0 -> popup
     * KEY_STR_1991. Hook. */
    int (*can_i_save)(void);
    int cis_count;
    int cis_last_ret;

    /* ---- drawForgeMelting @ELF 0x411b8..0x4149e (unidad 21) ----
     * Globals propias: 0x7985c (int, id del cristal seleccionado en
     * melting; se usa como idx de itemdb*9, namebase+0x2d*id y arg
     * (s16) de getMeltingResultRate/getMeltingResutItemId). Hook
     * GRP_DrawImageEX @0x79736 (bl @0x401e8 en drawDarkBackground):
     * id==0 -> SetScale(0)+SetAlpha(0xff)+SetFlipType(0) (dentro del
     * callee, cubierto por el hook); si no 0x6de50(id,x,y,p3,a,(b!=0)).
     * getLocalizedString @0x1cc74 (bl @0x41418/0x41430): sin strtable
     * en PC se resuelve por hook; NULL -> la clave se usa como texto
     * (sustitucion documentada). */
    int sel_crystal_7985c;       /* *(int*)0x7985c (u21) */
    void (*grp_draw_image_ex)(int id, int x, int y, int p3,
                              int a, int b);   /* bl 0x79736 */
    const char *(*get_localized_string)(const char *key);
                                            /* bl 0x1cc74 */
    int gdx_count;               /* llamadas grp_draw_image_ex */
    int gdx_last[6];

    /* ---- u-BM5.76: drawGemShop @ELF 0x3fc30..0x3fe0c (Ghidra 0x4fc30)
     * + drawGameUIGemItemBoxIphone @ELF 0x3fb10..0x3fc02 +
     * drawCrystalEqupInvenQuestionPopup @ELF 0x28078..0x2818a (Ghidra
     * 0x38078) — cierra los 2 últimos FALTANTES del censo
     * SUBSISTEMAS (TIENDA/ALQUIMIA/CRAFT 36: 2 ENTENDIDO RENDER-ONLY
     * regla 4 [G] de §30/§31, trazados insn a insn y re-verificados
     * con capstone fresco en esta unidad).
     * Slots (GOT base 0x79eb4): 0x792d4 (inv_assets, atlas = word@
     * *(0x792d4)+0xfc+0x18 = +0x114), 0x792bc (forge_grp, icono gemas
     * = +0x80, cursor = +0x18, icono popup = +0x44), 0x7922c
     * (inv_namebuf como tmpBuffer del sprintf), 0x79740 -> 0x10e988
     * (bOnlyGemShop byte), 0x79400 -> 0x110ae8 (contador gemas =
     * gem_money_110ae8), 0x79238 -> 0x10ede0 (g_10ede0, cursor del
     * popup Sí/No), select 0x10ea98 (select_index_10ea98).
     * Literales .data/.rodata verificados byte a byte: T_GEMS
     * *(0x79454) = .data 0xba994 int[6] {10,22,35,62,125,260};
     * T_PRICES *(0x798b4) = .data 0xba970 char[6][6] {"0.99","1.99",
     * "2.99","4.99","9.99","19.99"} (stride 6); "%d Gems" 0x76603,
     * "$ %s" 0x7668d, "Gem" 0x7660b, "%s: %d" 0x75e46, "Price"
     * 0x75c1f, KEY_STR_8 0x75c0b, KEY_STR_9 0x75c15.
     * ERRATAS del §30.2/§31 (el binario manda, trazado fresco):
     * (a) los 2 GL_DrawString del helper van a y+h-0x1e (subs #0x13
     *     @0x3fba6 + subs #0xb @0x3fbbbe encadenados), no a y+h-0xb;
     * (b) drawSimpleText del popup: y = A[0x10]-0x28 (el A[0xc]+8
     *     de §31 era el y del icono), 4º arg w = A[0x10]-0x28,
     *     5º ([sp]) = 3, 6º ([sp,4]) = 1, 7º = word@(Q+0x84);
     * (c) la "pregunta" Q[0x88] se usa COMO PUNTERO char* directamente
     *     (r3 = Q+0x88 @0x2808a se pasa tal cual a getStrHalfHeight/
     *     drawSimpleText). */
    const void *(*get_popup_info)(void);      /* bl 0x2785c (nuevo) */
    int (*get_str_half_height)(const char *s, int max_w);
                                              /* bl 0x62622 (nuevo) */
    int gshh_count;
    int gshh_last[2];
    void (*grp_draw_box)(int x, int y, int w, int h, int a, int b);
                                              /* bl 0x69468 (nuevo) */
    int gdb_count;
    int gdb_last[6];
    void (*draw_game_ui_active_box_ex)(int x, int y, int w, int h,
                                       int a, int b);
                                              /* bl 0x617a4, variante 6
                                               * args (la de 4 args
                                               * existente no se toca) */
    int gabx_count;
    int gabx_last[6];
};

Shop *shop_init(void);
void shop_free(Shop *s);

/* shopKey @ELF 0x36f00 (Ghidra 0x46f00).
 *
 * Firma real CONFIRMADA (u12, sesion 2026-12-01): en el original es
 * `void shopKey(void)` — evidencia asm: prologo `push {r3,r4,r5,r6,lr}`
 * @0x36f00 y r0 no se lee antes de su primer uso como destino
 * (`lsls r0, r3, #0x18` @0x36f0c); pdc `void shopKey(void)`; SIN callers
 * internos en el .so (escaneo BL + words + relocs vacio: funcion exportada
 * para dispatch externo por la maquina de estados). El parametro Shop* del
 * port es la sustitucion documentada del bloque de globals del original
 * (misma convencion que ingamemenu_charinfo_key(InGameMenu*)). */
void shop_key(Shop *s);

/* shopTouch @ELF 0x37510 (Ghidra 0x47510).
 *
 * Firma real CONFIRMADA (u12): `void shopTouch(void)` — prologo
 * `push {r4,r5,r6,r7,lr}` + `sub sp,#0x24` @0x37510..14 y primer uso de r0
 * como destino del retorno de getTouchEvent (bl 0x22e24 @0x37514); pdc
 * `void shopTouch(void)`; sin callers internos (mismo escaneo que shopKey).
 * Sustitucion Shop* = globals, igual que shop_key. */
void shop_touch(Shop *s);

/* handleShopPopup @ELF 0x37b5c (Ghidra 0x47b5c). Firma real:
 * `void handleShopPopup(int)` — asm `cmp r0, #4` @0x37b64 antes de tocar
 * r1+; pdc `void handleShopPopup(int param_1)`. El Shop* del port lleva el
 * contexto de globals (mismas sustitucion/convencion que arriba). */
void shop_popup(Shop *s, int param);

/* drawShopInventory @ELF 0x36304 (Ghidra 0x46304). */
void shop_inventory_draw(Shop *s, int px, int py);

/* drawShop @ELF 0x36928 (Ghidra 0x46928). */
void shop_draw(Shop *s);

/* checkCraftAlchemy @ELF 0x283b0 (Ghidra 0x383b0). */
void shop_check_craft_alchemy(Shop *s);

/* getCheckCraftAlchemy @ELF 0x284bc (Ghidra 0x384bc). */
uint8_t shop_get_check_craft_alchemy(const Shop *s, int idx);

/* checkCraftCrystal @ELF 0x2834c (Ghidra 0x3834c). */
void shop_check_craft_crystal(Shop *s);

/* getCheckCraftCrystal @ELF 0x283a0 (Ghidra 0x383a0). */
uint8_t shop_get_check_craft_crystal(const Shop *s, int idx);

/* drawCraftCrystalPopup @ELF 0x2f684 (Ghidra 0x3f684). */
void shop_draw_craft_crystal_popup(Shop *s);

/* drawCraftItemPopup @ELF 0x2f864 (Ghidra 0x3f864). */
void shop_draw_craft_item_popup(Shop *s);

/* drawGemShop @ELF 0x3fc30 + drawGameUIGemItemBoxIphone @ELF 0x3fb10 +
 * drawCrystalEqupInvenQuestionPopup @ELF 0x28078 (u-BM5.76, erratas
 * (a)(b)(c) documentadas en el bloque de campos). */
void shop_draw_gem_shop(Shop *s, const char *key);
void shop_draw_gem_item_box_iphone(Shop *s, int x, int y, int w, int h,
                                   int idx);
void shop_draw_crystal_equip_inven_question_popup(Shop *s);

/* drawItemSimpleInfoUsingItemIdForCraft @ELF 0x2f5bc..0x2f664
 * (Ghidra 0x3f5bc). param_2 (r1) NO se usa en el asm; solo y (r2,
 * [sp,0x20]). itemdb = *(GOT 0x792e0) (entradas 9B: +1 color, +3
 * fila, +8 tipo), sprtab = *(GOT 0x792dc), x-anchor = *ds_split
 * (0x79210), namebase 0x792fc, namebuf 0x7922c; color default
 * 0x84ff (literal @0x2f670) si db[9id+1] == 0. */
void shop_draw_item_simple_info_using_item_id_for_craft(Shop *s,
                                                        int id,
                                                        int y);

/* craftItemPopupKey @ELF 0x2b274..0x2b28c (Ghidra 0x3b274).
 * questionPopupKey() != 0 && (s8)g_10ede0 == 0 (ldrsb de *(GOT
 * 0x79238 -> 0x10ede0, campo g_10ede0 de la unidad 3) + rsbs/adcs
 * @0x2b288-8a: 1 solo si el byte de confirmacion es 0). */
int shop_craft_item_popup_key(Shop *s);

/* craftItemPopupTouch @ELF 0x28344..0x2834a (Ghidra 0x38344):
 * wrapper puro de questionPopupTouch (bl 0x27b84 @0x28346), void. */
void shop_craft_item_popup_touch(Shop *s);

/* forgeCrystalCraftKey @ELF 0x38720..0x3883a (Ghidra 0x48720).
 * Firma real void(void); gate *(u8*)0x1066f8, keycode *(int*)0x1066f4.
 * Dispatcher bin search: 0x30/-0x10 -> setGamePlayStatus(4) +
 * changeInGameMenu(0x1c,0) + *(u8*)0x10ea3e=4 + play(0x1c,0);
 * -4/0x36 -> cursor 0x10ea3d +=6 con wrap -0x2a (techo 0x2f);
 * -3/0x34 -> -=6 con wrap +0x2a (piso 0); -2/0x38 -> +1 wrap 0x2f->0;
 * -1/0x32 -> -1 wrap 0->0x2f; 0x33 -> 0x10e98a=0x16, 0x10e9d1=3,
 * checkCraftAlchemy(), 0x10ea3d=0; -5/0x35 -> setPopupType(0x15). */
void shop_forge_crystal_craft_key(Shop *s);

/* forgeCrystalCraftTouch @ELF 0x3883c..0x389a6 (Ghidra 0x4883c).
 * readyTouchPress (touch[0x10] != 0) -> EXIT. Rects closePointToRect
 * INCLUSIVA (bl 0x22fac): tab (0xb4,0xf,0x3c,0x20) -> 0x10e98a=0x16,
 * 0x10e9d1=3, checkCraftAlchemy(), 0x10ea3d=0; scroll- (10,0x10a,
 * 0x28,0x28) -> -6/+0x2a; scroll+ (0xd7,0x10a,0x28,0x28) -> +6/-0x2a;
 * 6 filas (0x14, 0x36+i*0x25, 0xdc, 0x21) -> 0x10ea3e=i,
 * 0x10ea3d=i+(s8)old/6*6, play(0x1b,0); YES (0x136,*(int*)0x1ec18c-
 * 0x41,100,0x23) con guard (s8)0x10ea3d <= 0x2f -> setPopupType(0x15),
 * play(0x1b,0); salir (x=*(int*)0x1ec190-0x28,0,0x28,0x28) ->
 * setGamePlayStatus(4) + changeInGameMenu(0x1c,0) + 0x10ea3e=4 +
 * play(0x1b,0). */
void shop_forge_crystal_craft_touch(Shop *s);

/* forgeEquipCraftKey @ELF 0x38e5c..0x38f8e (Ghidra 0x48e5c).
 * Igual estructura que crystal pero: 0x30/-0x10 -> changeInGameMenu
 * (0x1c,0) + 0x10ea3e=4 + play(0x1c,0) SIN setGamePlayStatus;
 * -4/0x36 -> +=5 con wrap -0x1e (techo (s8)>0x22 -> -0x1e);
 * -3/0x34 -> -=5 con wrap +0x1e; -2/0x38 -> +1 clamp 0x22;
 * -1/0x32 -> guard (s8)<=0 EXIT, -1; 0x33 -> 0x10e98a=0x16,
 * 0x10e9d1=2, checkCraftCrystal(), 0x10ea3d=0; -5/0x35 -> guard
 * (s8)>0x21 EXIT + itemlist[(s8)cursor] == 0 EXIT -> setPopupType
 * (0x15) + play(0x1b,0). */
void shop_forge_equip_craft_key(Shop *s);

/* forgeEquipCraftTouch @ELF 0x38f90..0x3910e (Ghidra 0x48f90).
 * Igual que crystal touch con: rect tab (0x73,0xf,0x3c,0x20) ->
 * 0x10e9d1=2 + checkCraftCrystal(); YES con guards (s8)>0x21 EXIT y
 * itemlist[(s8)cursor] == 0 EXIT; mismo play(0x1b,0) comun. */
void shop_forge_equip_craft_touch(Shop *s);

/* drawForgeCrystalCraft @ELF 0x382ec..0x3871e (Ghidra 0x482ec).
 *
 * void drawForgeCrystalCraft(void) en el original (pdc); Shop* =
 * bloque de globals (convencion de casa). Secuencia 1:1:
 * memset(0x20) + strings de stack "Crystal"/"Alchemy" (W@0x38640/48/
 * 4c/50 @0x38300-10); base = (u16)((s8)cursor/6*6) (__divsi3 blx
 * 0x6e9b8 @0x38320) y rem = (u16)(s8)(cursor%6) (idivmod blx 0x6ea94
 * @0x38336); drawGameUIBox(0,0,screenW,screenH,0,2) bl 0x61670
 * @0x38358; widthbox(4,4,0x5a,0,0x11) bl 0x61964 @0x38368;
 * SetColor(0x94a6c4) @0x3836e; SetFontType(2) bl 0x6c278 @0x38374;
 * drawThickString("KEY_STR_19" @0x76394, 0x31,0xe,4) bl 0x61e82
 * @0x38382; SetFontType(1) @0x38388; widthbox(0x73,0x14,0x3c,0,0x10)
 * @0x38398; SetColor(0x1d8ff) @0x3839e; GL_DrawString("Crystal",
 * 0x91,0x1f,4) bl 0x6c414 @0x383aa; widthbox(0xb4,0x14,0x3c,0,0x10)
 * @0x383ba; SetColor(0x99b2da) @0x383c0; GL_DrawString("Alchemy",
 * 0xd2,0x1f,4) @0x383cc; SetColor(0x313958) @0x383de; FillBox(split+
 * 0xa,0x28,screenW>>1-0x14,screenH-0x41,0,2) bl 0x69370 @0x383f6
 * (split = *0x79210); loop 6 filas y=0x37+i*0x25: id = (s16)cr[
 * base+i] (ldrh stride 0xe @0x38414), SetColor(0x233145) +
 * FillBox(0x14,y,0xdc,0x15,0,2) @0x3842e, si (s16)i == rem:
 * SetColor(0x4263a6) + FillBox otra vez @0x38448-5c, si base+i <=
 * 0x2f: DrawSubImage(0x18,y+2,0x12,0x12,sprtab[(s8)db[id*9+8]],
 * (s8)db[id*9+3]*0x12,0,0,0) bl 0x69618 @0x3849e, SetColor(i==rem ?
 * 0xffc000 : 0x298ad9) @0x384aa-b0, si getCheckCraftCrystal((s16)
 * (base+i)) bl 0x283a0 @0x384bc == 0: SetColor(0xaaaaaa) @0x384c6,
 * strcpy(namebuf, namebase + id*0x2d) blx @0x384dc +
 * GL_DrawString(namebuf, 0x8c,y+3,1) @0x384ea; panel de detalle si
 * (s16)(base+rem) <= 0x2f @0x384fe-504: id2 = (s16)cr[cursor]
 * (ldrsh @0x3850e), DrawImage(assets+0x8c, split+0x16,0x34,0,0) bl
 * 0x6964a @0x3852e, DrawSubImage(split+0x19,0x36,0x12,0x12,...) bl
 * 0x69618 @0x3856c, GL_DrawString(namebase + id2*0x2d, split+0x37,
 * 0x37,0) @0x38582, SetColor(0xbbf9ff) @0x38588, SetFontType(1)
 * @0x3858e, GL_DrawString(tstr_79784 + (s8)db[id2*9]*0x1d,
 * split+0xd2,0x5a,2) @0x385aa, drawSimpleText(desc_79300 + (id2 >
 * 0x283 ? id2-0x284 : 0)*0x99, split+0x1e,0x6e,0xb4,5,0,0xbdb6ce) bl
 * 0x622ac @0x385d6, DrawImage(assets+0xc0, split+0x78, screenH-0x3c,
 * 1,0) @0x385ee, SetColor(0x443419) @0x385f4, GL_DrawString
 * ("KEY_STR_2040" @0x7639f, split+0x78, screenH-0x30,4) @0x38606;
 * 8 dots @0x3860a..0x386ee: page = (s8)cursor/6 (__divsi3 @0x38616),
 * DrawSubImage(0x62+i*0xa, 0x11b, 6,6, *(grp+0x10), i==page ? 0 : 6,
 * 0,0,1) bl 0x69618 @0x386e6 (y = W@0x386c8 = 0x11b en la pagina
 * actual y W@0x3871c = 0x11b en el resto: MISMO valor); DrawImage(
 * *(grp+0x98), 0x1e,0x11e,4,1) bl 0x6964a @0x38704; DrawImage(
 * *(grp+0x9c), 0xeb,0x11e,4,1) @0x38714.
 *
 * Cada op se registra en forge_ops ("op:args";) ademas de los
 * contadores/hooks; hooks NULL = solo registro. */
void shop_draw_forge_crystal_craft(Shop *s);

/* drawForgeEquipCraft @ELF 0x389c8..0x38e46 (Ghidra 0x489c8, u16).
 *
 * Misma arquitectura que u15 con estas DIFERENCIAS (todo verificado
 * contra capstone):
 * - Tabs "Crystal"/"Alchemy" iguales, pero colores INTERCAMBIADOS:
 *   Crystal = 0x99b2da (W@0x38d4c @0x38a78), Alchemy = 0x1d8ff
 *   (W@0x38d50 @0x38a9a).
 * - Recetas = al_recipes (GOT 0x79618, tabla de 0x22 entradas), NO
 *   cr_recipes (0x79610); gate de filas base+i > 0x21 (bgt @0x38b42).
 * - checks via getCheckCraftAlchemy bl 0x284bc (al_check GOT 0x79614).
 * - Filas bloqueadas: itemlist[base+i] == 0 (GOT 0x794c0) ->
 *   DrawImage(assets+0xcc, 0x18, y-2,0,0) @0x38bd4 + SetColor(0xaaaaaa)
 *   @0x38bda, SIN subimage ni color rem (assets+0xcc es nuevo vs u15).
 * - GL_DrawString(namebase + id*0x2d, 0x8c, y, 1) DIRECTO @0x38bec: sin
 *   strcpy ni namebuf (u15 hacia strcpy a inv_namebuf @0x384dc); y de
 *   string = r7 = 0x3a+i*0x25 (rect y = r7-3 = 0x37+i*0x25, mismo y
 *   efectivo que u15).
 * - Detalle: gate (s8)cursor > 0x21 (cmp/ble @0x38c02-4), NO
 *   (s16)(base+rem) <= 0x2f; id2 = (s16)cr[cursor] (ldrsh @0x38c1e).
 *   Locked: itemlist[cursor] == 0 -> SetColor(0xfff9d7) @0x38daa +
 *   GL_DrawString("KEY_STR_191" @0x763b7, split + (split>>1),
 *   **(GOT 0x79214), 4) @0x38dc2 (sin imagen/desc/KEY_STR_2040).
 *   Normal: igual que u15 pero drawSimpleText SOLO si
 *   checkEquipItem((s8)db[id2*9]) bl 0x63b3c @0x38cc2 == 0, y descidx
 *   = id2 > 0x283 ? id2-0x684 : 0 (W@0x38d94 = -0x684 @0x38cd2-4;
 *   u15 usaba id2-0x284).
 * - 6 dots (cmp #6 @0x38e18), x = 0x6a+i*0xa, mismo y = 0x11b
 *   (W@0x38e58); mismas flechas grp+0x98/+0x9c @0x38e30/40.
 *
 * Sustituciones documentadas: cursor = g_10ea3d (asm **(GOT 0x796fc),
 * mismo byte @0x389f0-f8); guards NULL de slots GOT; hooks NULL =
 * solo registro; ops en forge_ops (r:/d:/D:). */
void shop_draw_forge_equip_craft(Shop *s);

/* getMeltingResultRate @ELF 0x65bf8..0x65cd5 (Ghidra 0x75bf8, u17).
 * param (r0) = id del ingrediente (el 2o arg del caller, r1, NO se
 * usa en el asm). id2 = (s16)items_123b4a[(s8)g_10e9d0*0x6a] (ldrsh
 * @0x65c12); u4 = (u8)itemdb[id2*9] @0x65c22; switch u32 de
 * (param - 0x30a) (W@0x65ce0 = -778 @0x65c16; cmp #5 bhi default
 * @0x65c24-6; tabla uqi inline @0x65c2c via __gnu_thumb1_case_uqi
 * bl 0x6e990 @0x65c28): case 0 @0x65c32 base=3, u4>0xd -> default,
 * si no (u16)(s8)tbl0[u4] (tbl0 @0x77a2e, 14B); case 1 @0x65c44:
 * u4<=0xd -> base 0x19, si (1<<u4)&0x67c (W@0x65cec) default, base
 * 0xa, si (1<<u4)&0x3803 (W@0x65cf0) default, si no base 3 @0x65c90;
 * case 2 @0x65cac base = 0xf; case 3 @0x65c60 base 3, u4>0x10 ->
 * default, si no (u16)(s8)tbl3[u4] (tbl3 @0x77a3a, 17B); case 4
 * @0x65c72: u4<0x11 -> base 0xf, si (1<<u4)&0x1c180 (W@0x65cf8)
 * default, base 5, si (1<<u4)&0x3e7f (W@0x65cfc) default, si no base
 * 3 @0x65c90, u4>=0x11 base 3; case 5 @0x65c94 base 3, u4>0x10 ->
 * default, si no (u16)(s8)tbl5[u4] (tbl5 @0x77a4b, 17B). Cola comun
 * @0x65cae: (s16)((s8)itemdb[id2*9+2]*2 + (s8)itemdb[id2*9+1]*10 +
 * base) con clamp > 100 -> 100 (cmp #0x64 ble @0x65cca-cce).
 * Sustituciones documentadas: guards NULL de items_123b4a/
 * inv_itemdb y id2 < 0 (OOB de itemdb no determinista igual que en
 * el asm) -> return 0. */
int shop_get_melting_result_rate(const Shop *s, int id);

/* getMeltingResutItemId @ELF 0x65d04..0x65d23 (Ghidra 0x75d04, u17;
 * "Resut" [sic] es el simbolo original). idx = (u16)(id - 0x30a)
 * (adds con W@0x65d24 = -778 @0x65d06; u16 @0x65d08-a); idx < 6 ->
 * (s16)tbl[idx] (ldrh @0x65d18; tbl @0x77a60 = 6 u16: 0x2c2..0x2c7);
 * idx >= 6 -> -1 (W@0x65d2c = 0xffff, (s16) @0x65d1e-20). */
int shop_get_melting_result_item_id(int id);

/* forgeEnchantKey @ELF 0x37d68..0x37ef6 (Ghidra 0x47d68, u18).
 * void forgeEnchantKey(void) en el original; Shop* = bloque de globals
 * (convencion de casa). GOT base 0x79eb4: slots 0x79254 -> 0x1066f8
 * (bkey), 0x79258 -> 0x1066f4 (keycode), 0x796fc -> 0x10ea3d,
 * 0x79760 -> 0x10e9d0, 0x79834 -> 0x11cc42, 0x79734 -> 0x10ea54,
 * 0x79838 -> 0x106754, 0x796f8 -> 0x10ea40, 0x796e4 -> 0x10ea92,
 * 0x795c0 -> 0x11e872, 0x796f0 -> 0x10ea3e, 0x792e8 -> 0x123b4a,
 * 0x792f8 -> 0x123b48, 0x792e4 -> 0x123b49. Secuencia 1:1:
 * gate *(u8*)0x1066f8 == 0 -> EXIT @0x37d74-7a; kc = *(int*)0x1066f4
 * @0x37d80. Dispatch:
 * - -1/0x32 @0x37db4/0x37d9a-c: *(u8*)0x10ea3d = 0 (b 0x37e1c ->
 *   movs r2,#0; strb @0x37dca).
 * - -2/0x38 @0x37db8: guard *(u8*)0x10e9d0 > 0x7f -> EXIT
 *   @0x37dbc-c2; si no *(u8*)0x10ea3d = 1 (strb r2=1 @0x37dc6-ca).
 * - -5/0x35 @0x37dce: r4 = (s8)*(u8*)0x10ea3d (ldrsb @0x37dd4);
 *   r4 != 1 -> getItemList(0xe) bl 0x643b4 @0x37e38 + setPopupType
 *   (0x13) bl 0x29e14 @0x37e3e. r4 == 1: canISave() bl 0x34614
 *   @0x37dda; 0 -> setPopupInfo(0,-1,0x7637a "KEY_STR_1991",
 *   0xf03300,-1,r4) bl 0x2b334 @0x37e30 ([sp]=-1, [sp,4]=r4).
 *   Guard *(u8*)0x10e9d0 > 0x7f -> EXIT @0x37de6-ec. Guard
 *   (s8)(*(u8*)(*(int*)0x11cc42 + 0xc)) > 0xe (ldrb +0xc @0x37df2,
 *   sxtb @0x37df4-6) -> setPopupInfo(0,-1,0x76355 (texto coreano),
 *   0xf03300,-1,r4) @0x37dfc-e2a. Si no: setPopupType(0x14)
 *   bl 0x29e14 @0x37e0e + *(u16*)0x10ea54 = 0x84 (strh @0x37e14-18)
 *   + *(u8*)0x106754 = 0 (via 0x37e1a: slot 0x79838; strb @0x37dca).
 * - 0x30/-0x10 @0x37e44 (cmp r3,#0 beq 0x37da6; adds #0x10 beq
 *   0x37d98): state = (s8)*(u8*)0x10ea40 (ldrb+sxtb @0x37e48-4c):
 *   state==1 @0x37e52: slot = (s8)*(u8*)0x10ea92 (ldrsb @0x37e5c);
 *   dest = 0x11e872 + slot*0x6a (muls @0x37e60; adds @0x37e66);
 *   setItem(dest, (s16)item[0], (s8)item[0x12]) bl 0x64230 @0x37e74
 *   (item = *(int*)0x11cc42; ldrsh [r4,#0] + ldrsb [r4,#0x12]);
 *   memcpy(dest, 0x11cc42, 0x6a) blx 0x1ad04 @0x37e88 (dest
 *   recomputado igual @0x37e7e-84); changeInGameMenu(state, state)
 *   bl 0x2cbb0 @0x37e90 (adds r1,r6; adds r0,r6); *(u8*)0x10ea3e =
 *   *(u8*)0x10ea92 (ldrb/strb @0x37e9a-c).
 *   state==2 @0x37ea4: searchEmptyIdx(*(int*)0x123b4a,
 *   (s8)*(u8*)0x123b48) bl 0x627ae @0x37eb2; dest = 0x123b4a +
 *   ret*0x6a (muls @0x37eba; adds @0x37ebe); setItem @0x37ecc;
 *   memcpy @0x37ed6; (*(u8*)0x123b49)++ (ldrb/adds/strb
 *   @0x37ee2-6); changeInGameMenu(2, 1) bl 0x2cbb0 @0x37ee8.
 *   state otro: sin Item/memcpy, cae al play comun.
 * - play comun: play(0x1c, 0) bl 0x58a20 @0x37ef0.
 * Sustituciones documentadas: guard NULL de forge_item_11cc42 (slot
 * GOT siempre valido en asm), OOB no determinista (item NULL) -> sin
 * efecto; hooks NULL = solo registro. */
void shop_forge_enchant_key(Shop *s);

/* forgeEnchantTouch @ELF 0x37f40..0x380ea (Ghidra 0x47f40, u18).
 * touch = getTouchEvent() bl 0x22e24 @0x37f44; readyTouchPress
 * bl 0x22d60 @0x37f4e != 0 -> EXIT sin rects. Rects closePointToRect
 * (bl 0x22fac, INCLUSIVA; tx = [r4], ty = [r4,#4]):
 * - Rect1 @0x37f7c: (tx, ty, *(int*)*(0x79210) - 0x62,
 *   *(int*)*(0x79214) - 0xe, 0xc4, 0x25) (0x79210 -> 0x1ec188
 *   = ds_split, 0x79214 -> 0x1ec184 = ccp_ybase; DOBLE indireccion).
 *   Hit -> getItemList(0xe) @0x37f86 + setPopupType(0x13) @0x37f8c.
 * - Rect2 @0x37faa: (tx, ty, *(int*)*(0x79210) + 0x51,
 *   *(int*)*(0x79214) - 0x46, 0x8c, 0x1e). Hit -> canISave()
 *   @0x37fb2: 0 -> setPopupInfo(0,-1,0x7637a,0xf03300,-1,1)
 *   (r3 = W@0x38110 = 0xf03300 @0x3800a-c). Guard 0x10e9d0 > 0x7f
 *   -> EXIT @0x37fbc-c4. Guard (s8)item[0xc] > 0xe ->
 *   setPopupInfo(0,-1,0x76387 "KEY_STR_1990",0xf03300,-1,1)
 *   (r2 = 0x37fe0 + W@0x38100). Si no: setPopupType(0x14) @0x37fe8 +
 *   *(u16*)0x10ea54 = 0x84 @0x37ff2 + *(u8*)0x106754 = 0 (strb r7=0,
 *   r7 = ret-0 de Rect1 = 0) @0x37ff8.
 * - Rect3 @0x38030: (tx, ty, *(int*)*(0x791f8) - 0x24,
 *   *(int*)*(0x79214) - (*(int*)*(0x79200) >> 1) + 4, 0x1f, 0x1f)
 *   (0x791f8 -> 0x1ec190 = area_1ec190, 0x79200 -> 0x1ec18c =
 *   area_1ec18c; ldm r4!,{r0,r1} lee tx/ty @0x38014). Miss -> EXIT
 *   sin play.
 * - Hit -> state = (s8)*(u8*)0x10ea40 @0x3803c-40: MISMO manejo
 *   state 1/2 que la Key (slots del pool 0x3811c-0x38134 identicos:
 *   0x796e4 -> 0x10ea92, 0x795c0 -> 0x11e872, 0x796f0 -> 0x10ea3e,
 *   0x792e8 -> 0x123b4a, 0x792f8 -> 0x123b48, 0x792e4 -> 0x123b49)
 *   -> play comun play(0x1c, 0) bl 0x58a20 @0x380e4.
 * Sustituciones documentadas: mismas que forgeEnchantKey. */
void shop_forge_enchant_touch(Shop *s);

/* forgeMeltingKey @ELF 0x39130..0x391de (Ghidra 0x49130, u19).
 * push {r4, lr}; r4 = GOT base 0x79eb4 (ldr [pc,#0xac] @0x39132 +
 * add r4,pc @0x39136; W@0x391e0 = 0x40d7a). Pool 0x391e0..0x391fc:
 * slots 0x79254 -> 0x1066f8 (bkey), 0x79258 -> 0x1066f4 (keycode),
 * 0x796fc -> 0x10ea3d, 0x79760 -> 0x10e9d0, 0x79734 -> 0x10ea54,
 * 0x79838 -> 0x106754. Gate *(u8*)bkey == 0 -> EXIT (ldrb @0x3913a;
 * beq @0x3913e). kc = *(int*)keycode (ldr [r3] @0x39144):
 * - -1/0x32 (adds r2,#1 beq @0x39146-8; cmp #0x32 beq @0x3915c-e):
 *   b 0x391b0: movs r2,#0; strb @0x391b4 (slot 0x796fc) ->
 *   *(u8*)0x10ea3d = 0.
 * - -2/0x38 (adds #2 beq @0x39152-4; cmp #0x38 beq @0x3916c-e):
 *   guard *(u8*)0x10e9d0 > 0x7f (ldrb @0x3917a; cmp #0x7f; bhi
 *   @0x3917e) -> EXIT; si no movs r2,#1 @0x39182 + strb via 0x391b4
 *   (slot 0x796fc) -> *(u8*)0x10ea3d = 1.
 * - -5/0x35 (adds #5 beq @0x3914e-50; cmp #0x35 beq @0x39168-a):
 *   r3 = (s8)*(u8*)0x10ea3d (ldrb @0x3918c + lsls #0x18/asrs #0x18
 *   @0x3918e-90); cmp #1; bne 0x391b8:
 *   * != 1: getItemList(0xd) (movs r0,#0xd @0x391b8; bl 0x643b4
 *     @0x391ba) + setPopupType(0x13) (movs r0,#0x13 @0x391be; bl
 *     0x29e14 @0x391c0). SIN canISave ni setPopupInfo.
 *   * == 1: guard *(u8*)0x10e9d0 > 0x7f (ldrb @0x3919a; bhi
 *     @0x3919e) -> EXIT; si no setPopupType(0x14) (movs r0,#0x14
 *     @0x391a0; bl 0x29e14 @0x391a2) + *(u16*)0x10ea54 = 0x8a
 *     (movs r2,#0x8a; strh @0x391a8-ac; slot 0x79734) +
 *     *(u8*)0x106754 = 0 (via 0x391b0: slot 0x79838; movs r2,#0;
 *     strb @0x391b4).
 * - 0x30/-0x10 (cmp #0x30 beq @0x39162-6; adds r3,#0x10 bne EXIT
 *   @0x39156-8): setGamePlayStatus(4) (movs r0,#4 @0x391c6; bl
 *   0x22850 @0x391c8) + changeInGameMenu(2, 1) (movs r0,#2; movs
 *   r1,#1 @0x391cc-e; bl 0x2cbb0 @0x391d0) + play(0x1c, 0) (movs
 *   r0,#0x1c; movs r1,#0 @0x391d4-6; bl 0x58a20 @0x391d8). SIN
 *   confirm de estado 0x10ea40 (a diferencia de forgeEnchantKey).
 * EXIT @0x391dc: pop {r4, pc}. Hooks NULL = solo registro. */
/* sellMultiItemPopupKey @ELF 0x2bd24 (u98): gate *(u8*)0x1066f8,
 * kc = *(int*)0x1066f4, item = *(0x10ea58) ([2] u16 = max),
 * qty = *(u16*)0x10ea52, tipo tienda = (s8)0x10ea51. */
void shop_sell_multi_key(Shop *s);
/* sellMultiItemPopupTouch @ELF 0x2be84 (u98): 6 rects sobre
 * split = *(int*)0x1ec188 (GOT 0x79210) y ybase = *(int*)0x1ec184
 * (GOT 0x79214); mismos globals que la Key. */
void shop_sell_multi_touch(Shop *s);

/* buyMultiItemPopupKey @ELF 0x2c068..0x2c2e8 (u99): gate *(u8*)0x1066f8,
 * kc = *(int*)0x1066f4 (NOTA binario: el bloque qty+10 entra con
 * kc == -1, adds r3,#1; beq @0x2c12a-c), qty = *(u16*)0x10ea52,
 * cap = min(money/price, 1000, n*50 - c + 50*(max - cur)). */
void shop_buy_multi_key(Shop *s);
/* buyMultiItemPopupTouch @ELF 0x2c2e8..0x2c5e1 (u99): 6 rects sobre
 * split = *(int*)0x1ec188 (GOT 0x79210) y ybase = *(int*)0x1ec184
 * (GOT 0x79214); SIN gate de bkey. */
void shop_buy_multi_touch(Shop *s);

/* deleteMultiItemPopupKey @ELF 0x2c5e0..0x2c770 (u100): gate
 * *(u8*)0x1066f8, kc = *(int*)0x1066f4, item = *(0x10ea58) ([2] u16 =
 * max; SIN cap de dinero, el tope es el max del item), qty =
 * *(u16*)0x10ea52. DELETE (kc -5/0x35): id = (s16)rec[0]; cat =
 * getItemInvenType @0x62930; sort = (cat == 0) ? (s8)getSortIndex
 * @0x630d4((s8)0x10ea51) : (s8)*(u8*)0x10ea50; ret =
 * removeItemFromInvenUseIdx @0x62f88(id, (s16)qty, sort); ret != 0 &&
 * *(u8*)0x10673c != 0 -> sortInventory(0) @0x629d8; ret != 0 ->
 * setPopupInfo(0,-1,KEY_STR_1911 @0x75dc4,0xfff9d7,-1,1); play(0x1b,0)
 * SIEMPRE. Call-site real: handleItemInvenPopup @0x3e4ac (bl 0x3e518).
 * Contador dmk_count incrementado dentro de la funcion (sin dispatcher
 * portado). */
void shop_delete_multi_key(Shop *s);
/* deleteMultiItemPopupTouch @ELF 0x2c770..0x2c906 (u100): SIN gate; 6
 * rects sobre split = *(int*)0x1ec188 (GOT 0x79210) y ybase =
 * *(int*)0x1ec184 (GOT 0x79214); mismos globals que la Key. R5: sort =
 * (s8)0x10ea51 DIRECTO (sin getItemInvenType/getSortIndex), SIN
 * sortInventory; setPopupInfo(res R4, -1, KEY_STR_1911, 0xfff9d7, -1, 1)
 * si ret != 0; play(0x1b,0) siempre. Call-site real: bl 0x3e514.
 * Contador dmt_count dentro de la funcion. */
void shop_delete_multi_touch(Shop *s);

/* drawOkPopupBox @ELF 0x28580..0x285d2 (u102): caja OK compartida
 * (llamada por 0x285fe, drawBuyMultiItemPopup @0x28886 y
 * drawDeleteMultiItemPopup @0x28af8). drawGameUIBox(x, y, 0xf0,
 * 0xb4, 0, 1) bl 0x61670; drawGameUIWidthBox(split - 0x28, y +
 * 0x93, 0x50, 0, 0x10) bl 0x61964 (split = *(int*)0x1ec188, **GOT
 * 0x79210); GRP_SetScale(0) bl 0x69240; drawImageAlphabet("OK"
 * @0x74d76, split, y + 0x97, 1, 0, 1, 0, 0) bl 0x60998. */
void shop_draw_ok_popup_box(Shop *s, int x, int y);

/* drawDeleteMultiItemPopup @ELF 0x28ad8..0x28c96 (u101): dibujo del
 * popup de borrado multiple; call-site real handleItemInvenPopup
 * @0x3e4ac (bl 0x28ad8 @0x3e510). split = *(int*)0x1ec188 (GOT
 * 0x79210), ybase = *(int*)0x1ec184 (GOT 0x79214); item rec =
 * *(0x10ea58) (GOT 0x79624), qty = *(u16*)0x10ea52 (GOT 0x7962c);
 * namebuf 0x7922c, namebase 0x792fc (stride 0x2d), itemdb 0x792e0,
 * sprtab 0x792dc, assets 0x792d4 (+0x8c/+0x70/+0x74/+0x68/+0x6c),
 * grp 0x792bc (+0x44). Mensaje "KEY_STR_1910" @0xb8b5c (GOT 0x79644);
 * sprintf fmt "%d" @0x74e30 (0x4c24e + pc 0x28be2). */
void shop_draw_delete_multi(Shop *s);

/* drawSellMultiItemPopup @ELF 0x285dc..0x28800 (u103): dibujo del
 * popup de venta multiple; call-site real handleShopPopup @0x37b5c
 * (bl 0x285dc @0x37b94). split = *(int*)0x1ec188 (GOT 0x79210),
 * ybase = *(int*)0x1ec184 (GOT 0x79214); item rec = *(0x10ea58) (GOT
 * 0x79624), qty = *(u16*)0x10ea52 (GOT 0x7962c); namebuf 0x7922c,
 * namebase 0x792fc (stride 0x2d), itemdb 0x792e0, sprtab 0x792dc,
 * assets 0x792d4 (+0x8c/+0x70/+0x74/+0x68/+0x6c), grp 0x792bc
 * (+0x44). Mensaje "KEY_STR_199" @0xb83dc (GOT 0x79628); etiqueta
 * "%s: %d" @0x75b1f (literal @0x28844 + pc 0x287d0); sprintf fmt
 * "%d" @0x74e30 (0x4c748 + pc 0x286e8); precio getItemSellPrice
 * bl 0x63b4c @0x287dc (price*qty). Colores 0x1a1c2f/0xa8bbf8/
 * 0xf8d60b (literales @0x2883c/@0x28840/@0x28848). */
void shop_draw_sell_multi(Shop *s);

/* drawBuyMultiItemPopup @ELF 0x2884c..0x28a82 (Ghidra 0x3884c, u104).
 * push {r4-r7, lr}; sub sp,#0x34; SIN ramas. GOT base r5 = 0x79eb4 (W
 * 0x5165c @0x28a84 + pc 0x28858). Pool 0x28a84..0x28ad4. Companion de
 * u103 con 4 diferencias: sync g_11c944 = g_11c938 @0x28874-76 e id =
 * (s16)ids[(s8)g_10ea4f] @0x2887a-aa (ids = *(int*)0x11c938, GOT
 * 0x79634; cursor 0x10ea4f, GOT 0x79638; en la venta id = rec *(0x10ea58)
 * @0x28632); DrawImage(assets+0x8c, split, ybase-0x41, 0, 1) @0x288e6
 * (subs #0x41 @0x288d8, como u101); mensaje "KEY_STR_197" @0xb841c (GOT
 * 0x7963c, addend REL) @0x28938; cola de precio con etiqueta "Price"
 * @0x75c1f (W 0x4d1cf + pc 0x28a50) @0x28a4e y precio = price_table[id]
 * (GOT 0x79640 -> 0xed414 @0x28a5c; ldr [r1,r2] @0x28a62, patron u99)
 * * qty (muls @0x28a6c). Resto 1:1 con u103 (drawOkPopupBox bl 0x28580
 * @0x28886, DrawImage grp+0x44 @0x2889c, strcpy namebase+id*0x2d
 * @0x288be, DrawSubImage icono @0x28922, FillBox 0x32 @0x28950, sprintf
 * "%d" @0x74e30 + qty @0x2896e, 4x SetScale(-7)+DrawSubImageEX
 * @0x289a4/cc/f4/0x28a1c, cola 0x1a1c2f/0xa8bbf8/0xf8d60b + FillBox 0x8c
 * @0x28a38). Sustitucion documentada: ids NULL -> id 0; price_table
 * NULL o id < 0 -> 0 (u99 @0x2c0b8). */
void shop_draw_buy_multi(Shop *s);

/* removeShopItem @ELF 0x62840..0x62917 (Ghidra 0x72840, u105). push
 * {r0,r1,r2,r4-r7,lr}; GOT base r4 = 0x79eb4 (W 0x17668 @0x62918 + pc
 * 0x6284c). Pool 0x62918..0x6292c. kind = (s8)*(u8*)*(GOT 0x79554) ->
 * 0x11c918 @0x6284a-c (selector tab2); ==3 -> records = *(int*)
 * *(GOT 0x79754) -> 0x11d9f0 (g_11d9f0) y count = *(u8*)*(GOT
 * 0x79750) -> 0x11d9ef (g_11d9ef); ==4 -> *(GOT 0x7975c) -> 0x11ccae
 * (g_11ccae) y *(GOT 0x79758) -> 0x11ccad (g_11ccad); otro -> pop sin
 * tocar. Loop (records stride 0x6a): for (i = 0; (s8)(u8)(idx+i) <
 * (s8)count; i++): dst = records + idx*0x6a + i*0x6a; si (idx+i) <
 * (s8)count-1: memcpy(dst, dst+0x6a, 0x6a) blx 0x1ad04 @0x62882/
 * @0x628de; si no: *(u16*)dst = 0xffff (strh @0x62872/@0x628ce). Tail:
 * count = (u8)(count-1) @0x62912-4. Retorno r0 = iteraciones (r1 =
 * idx*0x6a); el caller handleShopPopup @0x37c7c lo ignora.
 * Sustitucion documentada: records NULL (base 0) -> sin tocar. */
int shop_remove_shop_item(Shop *s, int idx);

/* moveItemShopToInven @ELF 0x654dc..0x65608 (Ghidra 0x754dc, u106).
 * push {r4-r7, lr}; sub sp,#0x1c; r4 = GOT base 0x79eb4 (W 0xfffff5f8
 * @0x6560c + add r4,pc @0x654e4, pc 0x654e8). Pool 0x6560c..0x65640.
 * kind = *(u8*)0x11c918 (GOT 0x79554 @0x654e8-ec): ==3 -> *0x10ea58 =
 * idx*0x6a + 0x11d9f0 (GOT 0x79754 @0x654fe-65512); ==4 -> + 0x11ccae
 * (GOT 0x7975c @0x6550a-12); otro -> 0x10ea58 sin tocar. rec = *0x10ea58
 * (0x65514); id = (s16)rec[0] (ldrsh @0x65518) y sub = (u16)rec[2]
 * (ldrh @0x6551a). t = getItemInvenType(id) bl 0x62930 @0x65520; por t
 * (0/1/2): start = *(u8*)0x123b48/0x122e06/0x120644, cur = *(u8*)
 * 0x123b49/0x122e07/0x120645 y base = 0x123b4a/0x122e08/0x120646 (slots
 * GOT 0x792f8/0x792e4/0x792e8, 0x794a8/0x794ac/0x7961c, 0x79310/
 * 0x794b0/0x79314; t otro -> return 0 @0x655fe). checkFullInven(id,
 * (s16)sub) bl 0x65074 @0x65576: != 2 -> return 0. e = searchEmptyIdx
 * (base, (s8)start) bl 0x627ae @0x65588: < 0 -> return 0. setItem
 * (base + e*0x6a, id, (s8)rec[0x12]) bl 0x64230 @0x655a2 (ldrsb
 * [r3,#0x12] @0x655a0). Relee kind: ==3 -> memcpy(dst, 0x11d9f0 +
 * idx*0x6a, 0x6a) blx 0x1ad04 @0x655d0; ==4 -> 0x11ccae + idx*0x6a;
 * otro -> sin memcpy. cur del tipo = (u8)(cur+1) (strb @0x655f2/@0x655fa,
 * switch sobre t @0x655dc-e6). return 1 (r7 @0x65602); fallos -> 0.
 * Los inventarios (0x123b48/49/4a, 0x122e06/07/08, 0x120644/45/46) son
 * los globals reales del port (inven_main, inven_stuff e inven_card con
 * sus max/cur size de inventory.h). Sustitucion documentada: rec NULL
 * (0x10ea58 = 0) o base de tab NULL -> no-op (el original
 * desreferenciaria). */
int shop_move_item_shop_to_inven(Shop *s, int idx);

void shop_forge_melting_key(Shop *s);

/* forgeMeltingTouch @ELF 0x391fc..0x392ca (Ghidra 0x491fc, u19).
 * push {r4-r7, lr}; sub sp,#0x14; r5 = GOT base 0x79eb4 (ldr
 * [pc,#0xc4] @0x39204 + add r5,pc @0x39208; W@0x392cc = 0x40ca8).
 * Pool 0x392cc..0x392e8: slots 0x79210 -> 0x1ec188 (ds_split),
 * 0x79214 -> 0x1ec184 (ccp_ybase), 0x79760 -> 0x10e9d0,
 * 0x79734 -> 0x10ea54, 0x79838 -> 0x106754, 0x791f8 -> 0x1ec190
 * (ds_w), 0x79200 -> 0x1ec18c (ds_h). touch = getTouchEvent()
 * bl 0x22e24 @0x39200 (tx = [r4] @0x39214, ty = [r4,#4] @0x39216);
 * readyTouchPress bl 0x22d60 @0x3920a != 0 -> EXIT @0x39210 sin
 * rects. Rects closePointToRect bl 0x22fac (INCLUSIVA):
 * - Rect1 @0x39232: (tx, ty, *(int*)*(0x79210) - 0x6e (subs @0x39220),
 *   *(int*)*(0x79214) - 0xa (subs @0x39224; str [sp,#0xc]
 *   @0x39226), 0xdc ([sp] @0x39228-a), 0x25 ([sp,4] @0x3922c-e)).
 *   Resultado str [sp,#0xc] @0x39236 (se reusa en Rect2). Hit ->
 *   getItemList(0xd) (movs r0,#0xd @0x3923c; bl 0x643b4 @0x3923e) +
 *   setPopupType(0x13) @0x39244. SIN canISave ni setPopupInfo.
 * - Rect2 @0x3925e: (tx, ty, *(int*)*(0x79210) - 0x44 (subs
 *   @0x39254), *(int*)*(0x79214) + 0x46 (adds @0x39258), 0x88
 *   ([sp] @0x39256), 0x15 ([sp,4] @0x3925a-c)). Hit -> guard
 *   *(u8*)0x10e9d0 > 0x7f (ldrb @0x3926a; bhi @0x3926e) -> EXIT;
 *   si no setPopupType(0x14) @0x39272 + *(u16*)0x10ea54 = 0x8a
 *   (strh @0x3927e) + *(u8*)0x106754 = (u8)ret_Rect1 (movs r2,#0xc;
 *   ldrb r1,[r2,r1] con r1=sp -> ldrb [sp,#0xc] @0x39282-4; strb
 *   @0x39288; = 0 en este camino porque Rect1 hit salio antes).
 * - Rect3 @0x392aa: (tx, ty (ldm r4!,{r0,r1} @0x3928e),
 *   *(int*)*(0x791f8) - 0x24 (ldr @0x39294; subs @0x39298),
 *   *(int*)*(0x79214) - (*(int*)*(0x79200) >> 1) + 4 (ldr r4,[r6]
 *   @0x39290; ldr @0x39294; asrs #1 @0x3929e; subs @0x392a0; adds
 *   #4 @0x392a2), 0x1f, 0x1f ([sp]=[sp,4] @0x392a4-a8)). Miss ->
 *   EXIT @0x392b0 SIN play. Hit -> setGamePlayStatus(4) (movs
 *   r0,#4 @0x392b2; bl 0x22850 @0x392b4) + changeInGameMenu(2, 1)
 *   (movs r0,#2; movs r1,#1 @0x392b8-a; bl 0x2cbb0 @0x392bc) +
 *   play(0x1c, r7) (movs r0,#0x1c @0x392c0; adds r1,r7,#0 @0x392c2;
 *   bl 0x58a20 @0x392c4; r7 = ret-0 de Rect2 = 0 en este camino).
 * Sustituciones documentadas: ds_split/ccp_ybase/ds_w/ds_h NULL ->
 * 0 (slots GOT siempre validos en asm); hooks NULL = solo registro. */
void shop_forge_melting_touch(Shop *s);

/* forgeSokettingKey @ELF 0x38138..0x381de (Ghidra 0x48138, u20).
 * push {r4, lr}; r4 = GOT base 0x79eb4 (ldr [pc,#0xa4] @0x3813a +
 * add r4,pc @0x3813e; W@0x381e0 = 0x41d72). Pool 0x381e0..0x381f8:
 * slots IDENTICOS a melting key (0x79254 -> 0x1066f8 bkey, 0x79258 ->
 * 0x1066f4 keycode, 0x796fc -> 0x10ea3d, 0x79760 -> 0x10e9d0,
 * 0x79734 -> 0x10ea54, 0x79838 -> 0x106754). Mismo gate y mismo
 * dispatch que forgeMeltingKey con DOS diferencias:
 * - kc -5/0x35, rama (s8)0x10ea3d == 1: *(u16*)0x10ea54 = 0x83
 *   (movs r2,#0x83 @0x381b0; strh @0x381b2-4) en vez de 0x8a.
 * - kc -5/0x35, rama != 1: getItemList(0xa) (movs r0,#0xa @0x381c0;
 *   bl 0x643b4 @0x381c2) en vez de 0xd.
 * - kc 0x30/-0x10 @0x381ce: SIN setGamePlayStatus (a diferencia de
 *   melting @0x391c6-8): directo changeInGameMenu(2, 1) (movs r0,#2;
 *   movs r1,#1 @0x381ce-d0; bl 0x2cbb0 @0x381d2) + play(0x1c, 0)
 *   (movs r0,#0x1c; movs r1,#0 @0x381d6-8; bl 0x58a20 @0x381da).
 * EXIT @0x381de: pop {r4, pc}. Hooks NULL = solo registro. */
void shop_forge_soketting_key(Shop *s);

/* forgeSokettingTouch @ELF 0x381fc..0x382ca (Ghidra 0x481fc, u20).
 * push {r4-r7, lr}; sub sp,#0x14; r5 = GOT base 0x79eb4 (ldr
 * [pc,#0xc4] @0x38204 + add r5,pc @0x38208; W@0x382cc; 0x3820c + W =
 * 0x79eb4). Pool 0x382cc..0x382e8: slots IDENTICOS a melting touch
 * (0x79210 -> 0x1ec188 ds_split, 0x79214 -> 0x1ec184 ccp_ybase,
 * 0x79760 -> 0x10e9d0, 0x79734 -> 0x10ea54, 0x79838 -> 0x106754,
 * 0x791f8 -> 0x1ec190 ds_w, 0x79200 -> 0x1ec18c ds_h). Misma
 * estructura de 3 rects con diferencias:
 * - Rect1 @0x38232: y = *(int*)*(0x79214) - 0xc (subs @0x38224) en
 *   vez de -0xa. Hit -> getItemList(0xa) @0x3823e + setPopupType(0x13)
 *   @0x38244.
 * - Rect2 @0x3825e: x = *(int*)*(0x79210) - 0x48 (subs @0x38254) en
 *   vez de -0x44; w = 0x91 (movs r7,#0x91 @0x3824e; str [sp]
 *   @0x38256) en vez de 0x88. Hit -> guard + setPopupType(0x14) +
 *   *(u16*)0x10ea54 = 0x83 (movs r2,#0x83 @0x38278; strh @0x3827a-e)
 *   + *(u8*)0x106754 = (u8)ret_Rect1.
 * - Rect3 @0x382aa: IDENTICO a melting (ds_w - 0x24, ccp_ybase -
 *   (ds_h >> 1) + 4, 0x1f, 0x1f; asrs #1 @0x3829e). Hit ->
 *   setGamePlayStatus(4) @0x382b4 + changeInGameMenu(2, 1) @0x382bc +
 *   play(0x1c, r7=0) @0x382c4.
 * Sustituciones documentadas: mismas que forgeMeltingTouch. */
void shop_forge_soketting_touch(Shop *s);

/* drawDarkBackground @ELF 0x401b4..0x4023a (Ghidra 0x501b4, u21;
 * compartido por drawForgeMelting/Soketting/Inchant). IGNORA sus args
 * (push {r0,r1,r2} solo padding). r5 = isPad() (bl 0x7c090 @0x401b6;
 * ldr r4 = GOT base 0x79eb4 @0x401ba-be, W@0x4023c).
 * - isPad() != 0 @0x401c0-2: GRP_SetScale(3) (movs r0,#3; bl 0x79240
 *   @0x401c4-6); img = *(forge_grp 0x792bc + 0xc4) (@0x401ca-d0);
 *   x = *(int*)*(0x79210) @0x401d2-d6; y = *(int*)*(0x79214)
 *   @0x401d8-dc; GRP_DrawImageEX(img, x, y, 4, 0, 1) (movs r3,#0;
 *   str [sp] @0x401de-e0; movs r3,#1; str [sp,4] @0x401e2-e4; movs
 *   r3,#4 @0x401e6; bl 0x79736 @0x401e8); b EXIT @0x401ec.
 * - isPad() == 0: dev = getDeviceType() (bl 0x7c0b0 @0x401ee, (s8));
 *   dev == 2 @0x401f2-4: GRP_SetAlpha(0x7d) (bl 0x79230 @0x401f6-8);
 *   GRP_SetColor(0) (adds r0,r5,#0 con r5=0; bl 0x79228 @0x401fc-fe);
 *   GRP_FillBox(0, 0, *(int*)*(0x791f8), *(int*)*(0x79200), 0, 0)
 *   (ldr w @0x40202-0a, ldr h @0x4020c-10; str r5 [sp]/[sp,4]
 *   @0x40212-4; bl 0x69370 @0x40216); b EXIT @0x4021a.
 * - dev != 2: img/x/y como arriba (@0x4021c-2e); GRP_DrawImageFull
 *   (img, x, y, 4, 1) (movs r3,#1; str [sp] @0x40230-2; movs r3,#4
 *   @0x40234; bl 0x6964a @0x40236).
 * EXIT @0x4023a: pop {r0,r1,r2,r4,r5,pc}. Pool 0x4023c..0x40250:
 * 0x792bc, 0x79210, 0x79214, 0x791f8, 0x79200. Hooks NULL = solo
 * registro; is_pad/device_type son campos inyectables. */
void shop_forge_draw_dark_background(Shop *s);

/* drawForgeMelting @ELF 0x411b8..0x4149e (Ghidra 0x511b8, u21).
 * push {r4-r7, lr}; sub sp,#0x34; r4 = GOT base 0x79eb4 (ldr
 * [pc,#0x2e4] @0x411ba + add r4,pc @0x411c0; W@0x414a0). Pool
 * 0x414a0..0x41500: 0x79210 (ds_split), 0x79214 (ccp_ybase), colores
 * 0xded7de/0x314673/0x7698cf/0xd7ecff/0x363e63/0xeab369/0xa2f6ff/
 * 0xd8ff/0xaaaaaa, strings "KEY_STR_48" @0x76764, "KEY_STR_49"
 * @0x7676f, "KEY_STR_1946" @0x7677a, "KEY_STR_50" @0x76787,
 * "KEY_STR_51" @0x76792, slots 0x792d4 (assets +0x8c), 0x7985c
 * (sel cristal, NUEVA), 0x792e0 (itemdb), 0x792dc (sprtab), 0x792fc
 * (namebase), 0x79760 -> 0x10e9d0, 0x792e8 (items_123b4a), 0x7922c
 * (namebuf).
 * Secuencia: drawDarkBackground (bl 0x401b4 @0x411d4); ui_box
 * (split-0x8c, ybase-0x7c, 0x118, 0x10e, 0, 2) @0x411ee; width_box
 * (split-0x88, ybase-0x78, 0x5e, 0, 0x11) @0x41202; SetColor(0xded7de)
 * @0x41208; thick("KEY_STR_48", split-0x5d, ybase-0x6e, 4) @0x4121a;
 * ui_box(split-0x73, ybase-0x4f, 0xe6, 0x32, 0, 3) @0x41236;
 * SetColor(0x314673) @0x4123e; fill(split-0x71, ybase-0x4d, 0x82,
 * 0x10, 0, 1) @0x41256; SetColor(0x7698cf) @0x4125c; str("KEY_STR_49",
 * split-0x32, ybase-0x4d, 1) @0x4126c; image_full(*(assets+0x8c),
 * split-0x5f, ybase-0x3b, 1, 0) @0x4128c.
 * sel = *(int*)0x7985c @0x41294-6: sel >= 0 -> sub_image_full
 * (split-0x5f, ybase-0x39, 0x12, 0x12, sprtab[(s8)db[sel*9+8]],
 * 0x12*(s8)db[sel*9+3], 0, 1, 0) @0x412d6; SetColor(0xd7ecff)
 * @0x412dc; str(namebase+0x2d*sel, split-0x41, ybase-0x39, 0)
 * @0x412f6. Comun @0x412fc: SetColor(0x363e63); fill(split-0x73,
 * ybase-0x16, 0xe6, 0x87, 0, 1) @0x41312; ui_box(split-0x6e,
 * ybase-0xc, 0xdc, 0x25, 0, 5) @0x41328; image_full(*(assets+0x8c),
 * split-0x5a, ybase-6, 1, 0) @0x41340.
 * e9d0 = (s8)*(u8*)0x10e9d0 @0x41348-4e: >= 0 -> id = (s16)items
 * [(s8)e9d0*0x6a] @0x41356-5e; id >= 0 -> sub_image_full(split-0x5a,
 * ybase-3, 0x12, 0x12, spr, row, 0, 1, 0) @0x413a2; SetColor
 * (getItemStrColor((s8)items[...+0x12])) bl 0x39b40+0x79228
 * @0x413b8-bc; str(namebase+0x2d*id, split+0xa, ybase-1, 1) @0x413d2.
 * Comun (e9d0 >= 0) @0x413d6: SetColor(0xeab369); rate =
 * getMeltingResultRate((s16)sel) bl 0x65bf8 @0x413e4; t1 =
 * (s16)(rate/20) blx __divsi3 @0x413ea; cnt = (s16)items[...+0x10]
 * @0x41402; total = t1 + 1 + (s16)(cnt/30) @0x4140a-12; fmt =
 * getLocalizedString("KEY_STR_1946") @0x41418; itemid =
 * getMeltingResutItemId((s16)sel) bl 0x65d04 @0x41424; name =
 * getLocalizedString(namebase+0x2d*itemid) @0x41430; sprintf
 * (namebuf 0x7922c, fmt, name, total) blx 0x1ad34 @0x41440;
 * str(namebuf, split, ybase+0x29, 1) @0x4145e.
 * e9d0 < 0 @0x4144e: SetColor(0xa2f6ff); str("KEY_STR_50", split,
 * ybase-1, 1) @0x4145e. Comun final: width_box(split, ybase+0x47,
 * 0x88, 1, 0x10) @0x41472 (r3=1, [sp]=0x10; drawGameUIWidthBox solo
 * lee [sp], verificado 0x61964..0x61a82); SetColor((u8)e9d0 > 0x7f ?
 * 0xaaaaaa : 0xd8ff) @0x4147a-84; str("KEY_STR_51", split,
 * ybase+0x49, 1) @0x41494. drawCancelButton (bl 0x60bdc @0x41498):
 * touch-only, omitido en PC (precedent selecthero.c:277). EXIT
 * @0x4149c-e. Hooks NULL = solo registro. */
void shop_draw_forge_melting(Shop *s);

/* drawForgeSoketting @ELF 0x41a2c..0x41cc6 (Ghidra 0x51a2c; u22).
 * push {r4-r7, lr}; sub sp,#0x3c @0x51a2c-32. GOT base r5 = 0x79eb4
 * (ldr [pc,#0x298] @0x51a2e; add r5,pc @0x51a34; W@0x51cc8).
 * Pool 0x51cc8..0x51d2c RESUELTO: slots 0x79210 (split) / 0x79214
 * (ybase) / 0x792d4 (assets+0x8c) / 0x79624 (item_ptr, crystal rec) /
 * 0x792dc (sprtab) / 0x792e0 (itemdb) / 0x79760 (0x10e9d0) / 0x792e8
 * (items) / 0x792fc (namebase) / 0x7922c (namebuf); colores
 * 0x94a6c4/0x314673/0x7698cf/0xd7ecff/0x363e63/0xeab369/0xa2f6ff/
 * 0xd8ff/0xaaaaaa; strings pc-rel "KEY_STR_48" @0x76853, "KEY_STR_1552"
 * @0x7685e, "KEY_STR_56" @0x7686b, fmt "%s : %d" @0x75feb,
 * "KEY_STR_54" @0x76876, "KEY_STR_55" @0x76881. Secuencia: dark bg
 * (bl 0x401b4 @0x51a4a); ui box (split-0x8c, ybase-0x7c, 0x8c<<1,
 * 0x87<<1, 0, 2) @0x51a62; width box (split-0x88, ybase-0x78, 0x5e,
 * 0, 0x11) @0x51a76; setColor(0x94a6c4) @0x51a7c; GL_SetFontType(2)
 * (bl 0x6c278) @0x51a82; thick "KEY_STR_48" (split-0x5d, ybase-0x6e,
 * 4) @0x51a94; GL_SetFontType(1) @0x51a9a; ui box (split-0x73,
 * ybase-0x4f, 0xe6, 0x32, 0, 3) @0x51ab4; setColor(0x314673);
 * fill (split-0x71, ybase-0x4d, 0x82, 0x10, 0, 1) @0x51ad4;
 * setColor(0x7698cf); str "KEY_STR_1552" (split-0x32, ybase-0x4d, 1)
 * @0x51aea; image_full (assets+0x8c, split-0x5a, ybase-0x3b, 1, 0)
 * @0x51b08. Bloque crystal INCONDICIONAL (sin gate, vs melting
 * @0x5129a): sel = (s16)*(item_ptr[0]) (ldrsh @0x51b1e); spr =
 * spt[(s8)db[sel*9+8]] @0x51b38; row = 0x12*(s8)db[sel*9+3] @0x51b48;
 * sub_image_full (split-0x5a, ybase-0x38, 0x12, 0x12, spr, row, 0, 1,
 * 0) @0x51b54; setColor(0xd7ecff); str (rec+0x2a, split, ybase-0x39,
 * 1) @0x51b6e. setColor(0x363e63); fill (split-0x73, ybase-0x16,
 * 0xe6, 0x87, 0, 1) @0x51b88; ui box (split-0x6e, ybase-0xc, 0xdc,
 * 0x25, 0, 5) @0x51b9e; image_full (split-0x5a, ybase-6, 1, 0)
 * @0x51bae. e9d0 = (s8)*0x10e9d0 @0x51bb8-be; if >= 0: id =
 * (s16)items[e9d0*0x6a] @0x51bcc; if id >= 0: sub_image_full
 * (split-0x5a, ybase-3, 0x12, 0x12, spr, row, 0, 1, 0) @0x51c06;
 * setColor(getItemStrColor((s8)items[+0x12])) (bl 0x29b40 @0x51c1c);
 * str (namebase+0x2d*id, split, ybase-1, 1) @0x51c36. Converge
 * @0x51c3a: setColor(0xeab369); sprintf(namebuf 0x7922c, "%s : %d",
 * getLocalizedString("KEY_STR_56"), (s8)items[e9d0*0x6a+4]) (blx
 * 0x1ad34 @0x51c68; SIN rate/total, byte +4 no +0x10); str (namebuf,
 * split, ybase+0x29, 1) @0x51c86. Else: setColor(0xa2f6ff); str
 * "KEY_STR_54" (split, ybase-1, 1) @0x51c86. Tail: width box (split,
 * ybase+0x47, 0x92, 1, 0x10) @0x51c9a (w 0x92, vs melting 0x88);
 * setColor(e9d0<=0x7f ? 0xd8ff : 0xaaaaaa) @0x51cac; str "KEY_STR_55"
 * (split, ybase+0x49, 1) @0x51cbc; drawCancelButton @0x51cc0
 * (touch-only, omitido). EXIT @0x51cc4-6. Hooks NULL = solo registro;
 * rec NULL -> sel 0 y nombre "" (sustitucion documentada). */
void shop_draw_forge_soketting(Shop *s);

/* drawForgeInchant @ELF 0x41504..0x419d0 (Ghidra 0x51504; u23).
 * push {r4-r7, lr}; sub sp,#0x4c @0x51504-a. GOT base r7 = 0x79eb4
 * (ldr [pc,#0x244] @0x51506; add r7,pc @0x5150c; W@0x5174c = 0x389a4).
 * Pool 0x5174c..0x517a7 + tail 0x519d4..0x51a2b RESUELTO: slots 0x79210
 * (split) / 0x79214 (ybase) / 0x792d4 (assets+0x8c) / 0x79834 ->
 * 0x11cc42 (P = item colocado en la forja, struct 0x6a; ya documentado
 * en globals.md desde u18 forgeEnchantKey/Touch) / 0x792dc (sprtab) /
 * 0x792e0 (itemdb) / 0x7922c (namebuf) / 0x79760 (0x10e9d0) / 0x792e8
 * (items) / 0x792fc (namebase); colores 0x94a6c4/0x314673/0x7698cf/
 * 0xffffff/0x363e63/0x576c92/0xd7ecff/0xeab369/0xa2f6ff/0xd8ff/
 * 0xaaaaaa; strings pc-rel "KEY_STR_38" @0x7679d, "KEY_STR_39"
 * @0x767a8, "KEY_STR_40" @0x767b3, fmt "%s(%d/%d)" @0x767be,
 * "%s: %d-%d >> %d-%d" @0x767c8, "%s: %d-%d" @0x767db, "KEY_STR_133"
 * @0x767e5, "%s: %d >> %d" @0x767f1, "KEY_STR_41" @0x767fe,
 * "KEY_STR_47" @0x76809, "KEY_STR_44" @0x7681c, "KEY_STR_45"
 * @0x76827, "KEY_STR_46" @0x76832, "KEY_STR_42" @0x7683d,
 * "KEY_STR_43" @0x76848, "%s: %d" @0x75e46, "%" @0x75ed0,
 * fmt "%s %d%s" @0x76814, "KEY_STR_163" @0x75dff; tabla de bonus
 * @0x77830 (+0x54 del base) = {3,4,5,8,0xb,0x11,0x17,0x1d,0x23,0x32,
 * 0x37,0x3c,0x4b,0x64} (14 entradas, default 2). Secuencia: dark bg
 * (bl 0x401b4 @0x51522); ui box (split-0x8c, ybase-0x7c, 0x8c<<1,
 * 0x87<<1, 0, 2) @0x5153a; width box (split-0x88, ybase-0x78, 0x6e,
 * 0, 0x11) @0x5154e (w 0x6e, vs 0x5e melting/soketting); setColor
 * (0x94a6c4) @0x51554; GL_SetFontType(2) @0x5155a; thick "KEY_STR_38"
 * (split-0x55, ybase-0x6e, 4) @0x5156c; GL_SetFontType(1) @0x51572;
 * ui box (split-0x73, ybase-0x5e, 0xe6, 0x3a, 0, 3) @0x5158c;
 * setColor(0x314673); fill (split-0x71, ybase-0x5c, 0x50, 0x10, 0, 1)
 * @0x515ac; setColor(0x7698cf); str "KEY_STR_39" (split-0x4b,
 * ybase-0x5c, 1) @0x515c2; DrawImage(assets+0x8c, split-0x6b,
 * ybase-0x4a, 0, 0) @0x515dc (r3=0, vs soketting 1). Bloque crystal
 * INCONDICIONAL: P = *(GOT 0x79834) @0x515e6-ec; sel = (s16)*P
 * (ldrsh @0x515f2); sub_image (split-0x5f, ybase-0x46, 0x12, 0x12,
 * spt[(s8)db[sel*9+8]], 0x12*(s8)db[sel*9+3], 0, 1, 0) @0x5162a;
 * setColor(getItemStrColor((s8)P[0x12])) bl 0x29b40 @0x51634;
 * sprintf(namebuf 0x7922c, "%s(%d/%d)", getLocalizedString
 * ("KEY_STR_40"), (s8)P[0xc], 0xf) blx 0x1ad34 @0x5165c ([sp]=0xf =
 * max nivel); str (namebuf, split+0x23, ybase-0x5c, 1) @0x5166a;
 * strcpy(namebuf, P+0x2a) blx 0x1ad28 @0x51674 (el sprintf se
 * DESCARTA); str (namebuf, split-0x45, ybase-0x46, 0) @0x51682
 * (flag 0, unico ds_str con flag 0 de la escena). setColor(0xffffff)
 * @0x51688. DOS ramas por db[sel*9] (ldrb @0x5169c; cmp #8 bhi
 * 0x51722) y (s8)P[0xc] (cmp #0xf):
 * - tipo<=8, P[0xc]!=0xf: bonus = 2 default @0x516ae-b2; si
 *   (u32)((s8)P[0xc]-1) <= 0xd: bonus = (u16)(s8)bonus_tab[(s8)P[0xc]
 *   -1] @0x516b8-c4; key = loc("KEY_STR_163") @0x516ca; v14 =
 *   (s16)P[0x14], v16 = (s16)P[0x16]; sprintf(namebuf, "%s: %d-%d >>
 *   %d-%d", key, v14, v16, v14+bonus, v16+bonus) @0x516fa.
 * - tipo<=8, P[0xc]==0xf: key = loc("KEY_STR_163") @0x51704;
 *   sprintf(namebuf, "%s: %d-%d", key, v14, v16) @0x51746.
 * - tipo>8, P[0xc]==0xf: key = loc("KEY_STR_133") @0x517ac (codigo
 *   en 0x517a8, tras el pool); sprintf(namebuf, "%s: %d", key, v14)
 *   @0x517be.
 * - tipo>8, resto: key = loc("KEY_STR_133") @0x51730; sprintf
 *   (namebuf, "%s: %d >> %d", key, v14, v14+2) @0x51746 ([sp]=v14+2).
 * Comun: str (namebuf, split, ybase-0x34, 1) @0x517cc;
 * setColor(0x363e63); fill (split-0x73, ybase-0x20, 0xe6, 0x9c, 0, 1)
 * @0x517e8; setColor(0x576c92); fill (split-0x71, ybase-0x1e, 0x78,
 * 0x10, 0, 1) @0x51808; setColor(0xd7ecff); str "KEY_STR_41"
 * (split-0x37, ybase-0x1e, 1) @0x5181e; ui box (split-0x62, ybase-0xc,
 * 0xc4, 0x25, 0, 5) @0x51836; DrawImage(assets+0x8c, split-0x4d,
 * ybase-6, 1, 0) @0x51850. e9d0 = (s8)*0x10e9d0 @0x51858-5e; if < 0 ->
 * b 0x5197e. if >= 0: id = (s16)items[e9d0*0x6a] @0x51870; if id >= 0:
 * sub_image (split-0x4d, ybase-3, 0x12, 0x12, spr, row, 0, 1, 0)
 * @0x518a6; setColor(getItemStrColor((s8)items[+0x12])) @0x518bc;
 * str (namebase+0x2d*id, split+0xc, ybase-1, 1) @0x518d8. Converge
 * @0x518dc: setColor(0xeab369); rate: 100 si (s8)P[0xc] <= 3;
 * (u8)((s8)P[0xc]*247 + 0x7f) si 4..0xb; 0x19 si 0xc..0xd; 0xa si
 * >0xd @0x518e4-0a; sprintf(namebuf, "%s %d%s",
 * getLocalizedString("KEY_STR_47"), (s8)rate, "%") @0x51926 ("%"@
 * 0x75ed0); str (namebuf, split, ybase+0x1c, 1) @0x51934. Linea de
 * probabilidad: strcpy(namebuf, key) @0x51970 con key = KEY_STR_44 si
 * id == 0x31c (rsbs+adcs @0x5193e-46) o (s8)P[0xc] < 0 o <= 5;
 * KEY_STR_45 si <= 0xa; KEY_STR_46 resto; str (namebuf, split,
 * ybase+0x30, 1) @0x51990. e9d0 < 0 @0x5197e: setColor(0xa2f6ff);
 * str "KEY_STR_42" (split+0xc, ybase-1, 1) @0x51990. Tail: width box
 * (split, ybase+0x56, 0x88, 1, 0x10) @0x519a4; setColor((u8)e9d0 >
 * 0x7f ? 0xaaaaaa : 0xd8ff) @0x519b6; str "KEY_STR_43" (split,
 * ybase+0x58, 1) @0x519c6; drawCancelButton (bl 0x60bdc @0x519ca):
 * touch-only, omitido. EXIT @0x519ce-d0. Hooks NULL = solo registro;
 * sustituciones documentadas: P NULL -> sel 0, color 0 y nombres ""
 * (el original no tiene gate). */
void shop_draw_forge_inchant(Shop *s);

/* handleForge @ELF 0x41d30..0x41f40 (Ghidra 0x51d30; u24). Firma real:
 * push {r0,r1,r2,r4,r5,lr} @0x41d30 guarda param_1/param_2 en stack y el
 * pop {r0,r1,r2,r4,r5,pc} @0x41f40 los restaura -> ret = param_1.
 * GOT base r4 = 0x41d3c + W@0x41f44 (0x38178) = 0x79eb4.
 * state = (s8)*(u8*)*(GOT 0x79558 -> 0x10e9d1) @0x41d34-3e; cmp #5; bls
 * @0x41d40-2 (comparacion UNSIGNED; negativo -> EXIT). Switch
 * __gnu_thumb1_case_uhi (bl 0x6e9a4 @0x41d46), tabla @0x41d4a = {6,
 * 0x1d,0x34,0x63,0xfb,0xb5} (u16; target = 0x41d4a + 2*e): 0 -> 0x41d56
 * (drawForgeSoketting), 1 -> 0x41d84 (drawForgeInchant), 2 -> 0x41db2
 * (drawForgeCrystalCraft), 3 -> 0x41e10 (drawForgeEquipCraft), 4 ->
 * 0x41f40 (return directo), 5 -> 0x41eb4 (drawForgeMelting).
 * Dispatcher por param_1 (type) tras el draw del estado:
 * - 0x13 -> bloque item-select @0x41ece..0x41f18: drawItemSelectPopup(
 *   items_123b4a) (r0 = *(GOT 0x792e8) @0x41ece-d0; bl 0x3221c
 *   @0x41ed2) + itemSelectPopupTouch (bl 0x2dc50 @0x41ed6) +
 *   itemSelectPopupKey (bl 0x2db30 @0x41eda) + getItemSelectIndex (bl
 *   0x28324 @0x41ede: (s16)*(GOT 0x79604 -> 0x10eafe) @0x2832c); idx <
 *   0 -> EXIT @0x41ee2-4. tab = *(int*)(GOT 0x796e0 -> 0x11c948)
 *   @0x41ef2; *(u8*)0x10e9d0 = tab[(s8)*(u8*)0x10ea4f] (ldrb @0x41ef0 +
 *   lsls/asrs @0x41ef4-6 + ldrb [r2,r3] @0x41ef8 + strb @0x41efe, slot
 *   0x79760); *(u8*)0x10ea3d = 1 (movs r2,#1 @0x41f02; strb @0x41f06,
 *   slot 0x796fc); setPopupType(0) (r0 = 0 @0x41eea; bl 0x29e14
 *   @0x41f08); freeTmpItemInven (bl 0x638dc @0x41f0c); play(0x1b,0)
 *   (bl 0x58a20 @0x41f14).
 * - 0x14 -> (s16)*(GOT 0x79734 -> 0x10ea54) vs 0x83 (soketting,
 *   ldrsh @0x41d7a + cmp @0x41d7c) / 0x84 (inchant @0x41da8-c) / 0x8b
 *   (crystal @0x41e06-c) / 0x8c (equip @0x41eac-b0) / 0x8a (melting
 *   @0x41f20-4); si coincide -> @0x41f26..0x41f3a: drawProcessItem(
 *   screen_a - 0x5a, screen_b - 0x29) (ldr r0,[GOT 0x79210] @0x41f28-a
 *   + subs #0x5a @0x41f2e; ldr r1,[GOT 0x79214] @0x41f30-2 + subs
 *   #0x29 @0x41f34; bl 0x39e24 @0x41f36).
 * - 0 -> touch+key del estado (soketting bl 0x381fc/0x38138 @0x41d6a-e;
 *   inchant bl 0x37f40/0x37d68 @0x41d98-c; crystal bl 0x3883c/0x38720
 *   @0x41dc4-8; equip bl 0x38f90/0x38e5c @0x41e22-6; ambos craft caen
 *   en drawCancelButton bl 0x60bdc @0x41e2a; melting bl 0x391fc/0x39130
 *   @0x41ec4-8).
 * - otro -> drawBasePopup (bl 0x2b2d8 @0x41f3c).
 * - 0x15 (solo crystal @0x41dba/equip @0x41e18): crystal @0x41dce:
 *   drawCraftCrystalPopup (bl 0x2f684) + craftItemPopupTouch (bl
 *   0x28344 @0x41dd2) + craftItemPopupKey (bl 0x2b274 @0x41dd6); ret !=
 *   0 (cmp r0,#0; bne @0x41dda-c) -> idx = (s8)*(u8*)0x10ea3d (ldrsb
 *   @0x41de2-6, slot 0x796fc); getCheckCraftCrystal(idx) (bl 0x283a0
 *   @0x41de8) != 0 -> setPopupType(0x14) (movs r0,#0x14 @0x41df2; bl
 *   @0x41df4) + *(u16*)0x10ea54 = 0x8b (movs r2,#0x8b @0x41dfa; strh
 *   @0x41e9a via b 0x41dfe) + *(u8*)0x106754 = 0 (movs r2,#0 @0x41e9e;
 *   strb @0x41ea2, slot 0x79838).
 *   equip @0x41e30: drawCraftItemPopup (bl 0x2f864) + touch/key idem
 *   @0x41e34-8; ret != 0 -> idx idem @0x41e42-8 (via r5); getCheckCraf-
 *   tCrystal (bl 0x283a0 @0x41e4a; QUIRK del original: usa el check de
 *   crystal, NO getCheckCraftAlchemy 0x284bc) != 0 -> itemlist = *(GOT
 *   0x794c0 -> 0x10e9a5) @0x41e54-5a; itemlist[(s8)idx] == 0 -> EXIT
 *   (ldrb [r2,r3] @0x41e5c; cmp #0; beq @0x41e5e-60); id = (s16)*(GOT
 *   0x79618 -> 0xcb600 + (s8)idx*0xe) @0x41e64-6a (muls r3,r1,r3 con
 *   r1 = 0xe; primera columna de la receta idx); checkFullInven(id,1)
 *   (movs r1,#1 @0x41e6c; bl 0x65074 @0x41e6e) == 2 -> setPopupType
 *   (0x14) @0x41e8e-90 + *(u16*)0x10ea54 = 0x8c @0x41e96-9a + *(u8*)
 *   0x106754 = 0 @0x41e9c-e2; otro -> setPopupInfo(0, -1, "KEY_STR_1989"
 *   @0x7616a (W@0x41f5c + add r2,pc @0x41e80), 0xf03300 (W@0x41f60,
 *   r3 literal @0x41e84), -1, 1) @0x41e76-88 (helper forge_popup_info,
 *   mismo patron que u18).
 * Sustituciones documentadas: tab_11c948 NULL -> 0x10e9d0 = 0 (sin
 * gate en el original); itemlist NULL -> EXIT del check (sin gate);
 * al_recipes NULL -> id 0 (sin gate). */
int shop_get_item_select_index(const Shop *s);

/* setSelectIndex @0x28d70 (str plano de 32 bits en el global 0x10ea98,
 * GOT 0x79618) y getSelectIndex @0x28d80 (ldr de 32 bits, misma GOT).
 * El global lo comparten ingamemenu y shop; el golden lo recibe por
 * puntero (patron boot pair de u88). */
void shop_set_select_index(int *g, int v);
int shop_get_select_index(const int *g);
/* resetMyMoney @ELF 0x60e54..0x60e76 (Ghidra 0x70e54): delta del dinero
 * global (GOT 0x79380): flag == 0 -> money += price con techo 2000000000
 * (literal @0x60e7c); flag != 0 -> money -= price con suelo 0. El port
 * toma el puntero del global (equivalente a money_ptr); aritmetica
 * int32 con wrap antes del clamp. */
void shop_reset_my_money(int32_t *money, int price, int flag);
int shop_handle_forge(Shop *s, int type);

/* --- u25 utilidades A2 (TIENDA/ALQUIMIA/CRAFT) ---
 * isRecipeAll @ELF 0x64fc0..0x64fd6 (Ghidra 0x74fc0): r3 = *(GOT
 *   0x794b8 -> 0x110c50) (ldr [pc,#0x14] @0x64fc0 + add r3,pc @0x64fc4
 *   + ldr @0x64fc6, W@0x64fd8 = 0x144f0); bucle r2 = 0..0x1d: r0 =
 *   (u8)t[r2] @0x64fc8, == 0 -> bx lr con r0 = 0 (el byte, siempre 0)
 *   @0x64fcc; bucle completo -> movs r0,#1 @0x64fd4. Devuelve 1 sii los
 *   0x1e primeros bytes de la tabla son != 0.
 * initUsingCrystalSlotInfo @ELF 0x65004..0x65012 (Ghidra 0x75004): r2 =
 *   -1 (movs #1 + rsbs @0x65006-8); r3 = *(GOT 0x79d84 -> 0x11c914)
 *   (ldr [pc,#0xc] @0x65004 + add r3,pc @0x650a, W@0x65014 = 0x14d76);
 *   strh r2,[r3] @0x650e y strh r2,[r3,#2] @0x6510: (s16)[0] = -1 y
 *   (s16)[1] = -1.
 * getCrystalSocketCount @ELF 0x6436c..0x643ac (Ghidra 0x7436c): item ==
 *   0 -> movs #1 + rsbs -> -1 @0x643a8-aa; id = (s16)*item (ldrsh
 *   @0x64376); r2 = id*9 (lsls #3 + adds @0x6437c-80); r0 = (s8)
 *   itemdb[id*9] (ldrsb [r2,r3] @0x64380, itemdb = *(GOT 0x792e0,
 *   W@0x643b0 = 0x14f64); helper bl 0x63b3c @0x64382: (u8)v <= 0x10 ->
 *   1 (lsls #24/lsrs #24 + cmp #0x10 + adcs @0x63b3c-46, vecino de
 *   getItemSellPrice 0x63b4c); 0 -> -1 @0x64386-8a; n = (s8)item[4]
 *   (movs #4 + ldrsb @0x6438a-e); bucle r3 = 0..n-1: gem = (s16)
 *   item[6 + 2*i] (movs #6 + ldrsh @0x64394-6, r4 += 2 @0x6439a);
 *   cuenta gem != -1 (mvns + lsrs #31 @0x6439c-9e: ~gem < 0 sii
 *   gem >= 0; -1 = socket vacio). Devuelve gem sockets ocupados.
 * shopItemReset @ELF 0x65f00..0x65f62 (Ghidra 0x75f00): GOT base r3 =
 *   0x65f0c + W@0x65f64 (0x13fa8); *(u8*)*(GOT 0x79750) = 0 (strb
 *   @0x65f10, W@0x65f68); *(u8*)*(GOT 0x79758) = 0 (strb @0x65f16,
 *   W@0x65f6c); n_a = (s8)*(u8*)*(GOT 0x79b8c) (ldrb+sx @0x65f1c-24,
 *   W@0x65f74... ldr [pc,#0x54] @0x65f18 -> literal 0x65f70 =
 *   0xfffffcd8 -> slot 0x79b8c); bucle i < n_a: (s16)recs_a[i*0x6a] =
 *   -1 (strh r4 @0x65f2c, r4 = -1 rsbs @0x65f0e, recs_a = *(GOT
 *   0x79754), W@0x65f74 = 0xfffff8a0); n_b = (s8)*(u8*)*(GOT 0x79b90)
 *   (W@0x65f78 = 0xfffffcdc); bucle i < n_b: (s16)recs_b[i*0x6a] = -1
 *   (strh @0x65f54, recs_b = *(GOT 0x7975c), W@0x65f7c = 0xfffff8a8).
 * getItemIdInShop @ELF 0x65dd0..0x65ee4 (Ghidra 0x75dd0): GOT base r5 =
 *   0x65dde + W@0x65ee8 (0x140d6) = 0x79eb4. (int)p0 < 0 -> return -1
 *   (cmp/bge @0x65ddc-e0; tail ldr r3,[pc,#0x1c] @0x65edc -> literal
 *   0x65efc = 0xffff). base = *(u32*)*(GOT 0x79318 -> 0x11181c) + 0x90
 *   (ldr r6,[r5,r3] @0x65de4, W@0x65eec = 0xfffff464 -> slot 0x79318;
 *   ldr r3,[r6] + adds #0x90 @0x65de6-8); id = (s16)*base (ldrsh
 *   @0x65dec); q1 = id / 15 (blx 0x6e9b8 = __aeabi_idiv, r1 = 0xf
 *   @0x65df0; veneer b 0x6f060); r4 = (q1+1)*15 (adds #1 + lsls #4 +
 *   subs @0x65df4-8); r7 = r4 + getRandom(7) (movs #7 + bl 0x6baf4
 *   @0x65dfa-fc); r6b = getRandom(2) @0x65e04-0a; si r7 > 0x63 -> r7 =
 *   0x63, r4 = 0x5a @0x65e10-30 (bgt); si no: r4 = (id/15)*15 (ldrsh +
 *   blx idiv + lsls #4/subs @0x65e14-20), r4 -= r6b, r4 -= 2, y si r4
 *   == -1 -> 0 (subs/mvns/asrs/ands @0x65e22-2a). Bucle 1 (i =
 *   0..867, ip = W@0x65ef4 = 0x5828, r3 += 0x1a / r2 += 9
 *   @0x65e70-6): match = (s8)itemdb[i*9] == p0 @0x65e44-4a && (s8)
 *   itemdb[i*9+1] == p1 @0x65e4c-54 (itemdb = *(GOT 0x792e0),
 *   W@0x65ef0 = 0xfffff42c -> slot 0x792e0); ventana v = (s16)Y[i*0x1a
 *   + 6] @0x65e5c-e (Y = *(GOT 0x795f0 -> 0xe7bc2), W@0x65ef8 =
 *   0xfffff73c -> slot 0x795f0); r4 <= v <= r7 -> count++ (u16)
 *   @0x65e62-6e. count == 0 -> -1 @0x65e7a-c. target = getRandom((s16)
 *   count) + 1 @0x65e7e-8a. Bucle 2 (mismo match/ventana, seen u16
 *   @0x65eba-e): seen == target -> return (s16)i (lsls/asrs r3
 *   @0x65ede-e2). Fin -> -1 (tail 0x65edc).
 * Sustituciones documentadas: recipe_all_110c50 NULL -> return 0;
 *   crystal_slot_11c914 NULL -> sin escritura; itemdb NULL en
 *   getCrystalSocketCount -> -1 (el original crashearia); reset_* /
 *   gis_* NULL -> sin escritura / return -1; get_random NULL -> 0
 *   (determinista). Helper 0x64fdc (contiguo a isRecipeAll, escanea
 *   150 records (s16) de items_120646 via GOT 0x79314, id < 0 -> 0):
 *   fuera de la lista A2, no portado. */
int shop_is_recipe_all(const Shop *s);
void shop_init_using_crystal_slot_info(Shop *s);
int shop_get_crystal_socket_count(const Shop *s, const void *item);
void shop_item_reset(Shop *s);
int shop_get_item_id_in_shop(Shop *s, int p0, int p1);

/* --- u302: shopItemSet @ELF 0x65f80..0x665e0 ---
 *
 * Repone el stock de la tienda al agotarse (caller updateDrawWar/zone
 * paso 7 @0x55854). Prologo: budget_w = getRandom(2) (r7); 7x
 * getfluctuantNumber(1): n1..n3 = (u8)(fl+4) (bounds A/B1/B2), n4..n7
 * = (u8)(fl+3) (bounds B3/B4/B5/B6); shopItemReset() (bl 0x65f00
 * @0x65fee); categoria persistente r6 = 0 @0x65ff6. GOT base r5 =
 * W(0x66314) + pc 0x66000 = 0x79eb4; slots = r5 + word relativo:
 * 0x66318 (-0x764) -> 0x79750 reset_cnt_a, 0x6631c -> 0x79754
 * reset_recs_a, 0x66320/0x665d8 -> 0x79758 reset_cnt_b, 0x66324/
 * 0x665dc -> 0x7975c reset_recs_b (mismos slots u25).
 * Bloques (cuerpo comun identico hoisteado en shop_sis_block, 8
 * copias inline en el asm): id = getItemIdInShop(cat, 0) (bl
 * 0x65dd0); id < 0 -> fuera; scan dup (s16)rec[j][0] == id, j <
 * (s8)*cnt (stride 0x6a); dup -> fuera; presupuesto > 0 Y
 * decideRunByRandomRate(0x50) == 0 -> tail: nivel = decide(0x50)==0 ?
 * 2 : 1 (rsbs/adcs/adds), presupuesto -= 1; si no nivel 0;
 * item_set(recs + (s8)idx*0x6a, id, nivel) (bl 0x64230) con adds
 * r4,#1 DESPUES del computo del offset; idx = (u8)(idx+1);
 * (*cnt)++. Bloque A @0x66006 (armas, bound n1 = (s8)getRandom(2) <=
 * 1 iter): cat = (s8)getRandom(4), jt de bytes EN 0x66018 (`08 02 04
 * 06`, helper 0x6e990 con lr = 0x66018, target = (lr&~1) +
 * 2*tabla[idx]) -> MAPEO IDENTIDAD 0..3 -> r6, (u8)>3 sin cambio.
 * B1 @0x660cc (armas, bound n2): getRandom(3): 1->5, 2->6, 0->4.
 * B2 @0x66190 (armas, bound n3): getRandom(2): 0->7, 1->8. Indice
 * de colocacion r4 armas compartido A/B1/B2 (arranca 0 @0x65ffe).
 * @0x6623a: budget_a = getRandom(2) (r6, sin (s8)); r4 = 0. B3
 * @0x66250 (armaduras, bound n4): cat fijo 9. B4 @0x662ea (bound
 * n5): 0xa. B5 @0x66398 (bound n6, pools 2a copia 0x665d8/dc): 0xb.
 * B6 @0x66432 (bound n7): 0xc. B7 @0x664c4: 0xd, bound REUSA
 * [sp+0x14] = (s8)n7 (sin re-carga desde 0x6642e hasta 0x66546).
 * B3-B7 comparten budget_a e indice armaduras. Contadores de loop
 * u8 comparados como (s8). Tails @0x66552..0x665c2: presupuesto
 * r7 (armas) / r6 (armaduras) -= 1 y CONTINUA con la colocacion.
 * Hooks: fluctuant/decide_rate NULL -> 0 (determinista, patron
 * get_random); cnt/recs NULL -> bloque sin efecto (sustitucion
 * documentada del grupo reset_*). */
void shop_item_set(Shop *s);

/* --- u26: popups crystal-equip ---
 *
 * crystalExtractSelect @ELF 0x2b754..0x2b7be (Touch de "extraer").
 * idx = inven_get_main_item_index() (bl 0x28334); rec =
 * items_123b4a + idx*0x6a (GOT 0x792e8); n = (s8)rec[4] (ldrsb
 * @0x2b786-8a); por cada gem (s16)rec[6+2i] >= 0: putItemToInven
 * (gem, 1, 0) (bl 0x65178 @0x2b77a) y rec[6+2i] = -1 (strh
 * @0x2b780). Luego id = (s16)*(int16_t*)item_ptr (ldrsh [r3]
 * @0x2b79a; r3 = *(GOT 0x79624 = 0x10ea58): lee el (s16) BAJO de
 * la variable item_ptr, 1:1), removeItemFromInven(id, 1) (r1 = 1
 * movs @0x2b790; bl 0x6301c @0x2b794), setPopupInfo(0, -1,
 * msg@0x75d0a, 0xfff9d7, -1, 1) (bl 0x2b334 @0x2b7a8; W@0x2b7cc =
 * 0xfff9d7) y play 0x1b (bl 0x58a20 @0x2b7b2, r1 = 0).
 *
 * crystalEquipPopupSelect @ELF 0x2b7d0..0x2b862 (Touch de
 * "equipar gem"). idx = inven_get_main_item_index() (bl 0x28334
 * @0x2b7da); si (s8)g_10ea92 == 1 (ldrsb @0x2b7e4, cmp #1
 * @0x2b7e8-e) recs = equip_inv_11e872 (GOT 0x795c0) sino recs =
 * items_123b4a (GOT 0x792e8); rec = recs + idx*0x6a; n = (s8)
 * rec[4]; por cada gem (s16)rec[6+2i] < 0 (bge skip @0x2b812):
 * c = (s8)g_10ea4e (ldrsb; GOT 0x796e8), id = (u16)
 * items_120646[c*0x6a] (ldrh @0x2b81e; GOT 0x79314), rec[6+2i] =
 * id (strh @0x2b820), removeCopyItem((s16)id) (bl 0x62d60
 * @0x2b826), setPopupInfo(0, -1, msg@0x75d17, 0xfff9d7, -1, 1)
 * (W@0x2b880 = 0xfff9d7) y BREAK (b 0x2b848). Fuera del bucle, si
 * (s8)g_10ea92 == 1: resetMyStat(*(void**)gis_79318) (ldr [r3]
 * @0x2b854; bl 0x5d174 @0x2b85a). Al final play 0x1b (bl 0x58a20
 * @0x2b85e, r1 = 0).
 * Sustituciones documentadas: items_123b4a / items_120646 /
 * equip_inv_11e872 NULL -> sin escritura; inven_main_sel_ptr NULL
 * -> idx = 0; gis_79318 NULL -> resetMyStat sin llamada (solo
 * registro); hooks de callees NULL -> solo registro. */
void shop_crystal_extract_select(Shop *s);
void shop_crystal_equip_popup_select(Shop *s);

/* --- u27: crystalEqupInvenQuestionPopup touch/key ---
 *
 * crystalEqupInvenQuestionPopupTouch @ELF 0x2ad0c..0x2ae2a:
 * t = getTouchEvent (bl 0x22e24 @0x2ad10); area = getPopupArea (bl
 * 0x277bc @0x2ad16); si readyTouchPress (bl 0x22d60 @0x2ad1c) != 0 ->
 * return (solo procede con t[0x10] == 0). Region A
 * (closePointToRect @0x22fac @0x2ad40: tx, ty, area[0x20],
 * area[0x24], area[0x30], area[0x34]): si NO -> region B. A:
 * freeTmpItemInven (bl 0x638dc @0x2ad48); *(u8*)0x10ea4f = 0 (strb
 * @0x2ad52); *(u8*)0x11c941 = 0 (@0x2ad5a); *(u8*)0x11c940 = 0x70
 * (@0x2ad5e); buf = alloc(0x70) (blx 0x1acb0 @0x2ad60); *(void**)
 * 0x11c93c = buf (@0x2ad6c); *(void**)0x11c948 = buf (@0x2ad74);
 * buf[0..(s8)0x11c940-1] = 0xff (@0x2ad7a-8a); scan i = 0..7 de
 * records 0x11e872 + 0x6a*i con el helper usable 0x64320 (bl
 * @0x2ada2): usable -> buf[(s8)0x11c941] = i (@0x2adb2) y
 * (*(u8*)0x11c941)++ (@0x2adba); setPopupType(0x11) (bl 0x29e14
 * @0x2adc4); *(u8*)0x10ea92 = 1 (strb @0x2adfa via W@0x2ae48 ->
 * GOT 0x796e4 = 0x10ea92); return. Region B (@0x2add0-ec:
 * area[0x28]/[0x2c]/[0x30]/[0x34]): si NO -> region C. B:
 * getItemList(0xb) (movs r0,#0xb; bl 0x643b4 @0x2adea); setPopupType
 * (0x11) (@0x2adf0); *(u8*)0x10ea92 = 2 (movs r2,#2 @0x2adf6);
 * return. Region C (@0x2adfe-12: area[8]+area[0x10]-0x19,
 * area[0xc]+8, 0x28, 0x28): si NO -> return. C: setPopupType(0)
 * (movs r0,#0 @0x2ae1a con r7 = 0 del gate); play(0x1c, 0) (movs
 * r0,#0x1c; bl 0x58a20 @0x2ae24, r1 = r7 = 0).
 *
 * crystalEqupInvenQuestionPopupKey @ELF 0x2ae4c..0x2af48: gate
 * *(u8*)0x1066f8 == 0 -> return (ldrb @0x2ae56, cmp/bne/beq
 * @0x2ae58-5c); key = *(int*)0x1066f4 (ldr r3,[r3] @0x2ae54/62).
 * TOGGLE (key 0x34 beq @0x2ae7a, 0x36 cae @0x2ae8a, -3/-4 adds
 * r3,#3/r4 bgt/bge @0x2ae64-8c): *(u8*)0x10ede0 ^= 1 (ldrb/eors/
 * strb @0x2ae8e-96 via GOT 0x79238) y return. REBUILD (key -5 adds
 * #5 bne @0x2ae72-6 y 0x35 beq @0x2ae86): c = *(u8*)0x10ede0
 * (ldrb @0x2ae9c); c != 0 -> si c == 1 (cmp #1 bne @0x2af2a-2c):
 * getItemList(0xb) (bl 0x643b4 @0x2af30), setPopupType(0x11)
 * (@0x2af36), *(u8*)0x10ea92 = 2 (movs r2,#2 @0x2af3c), return;
 * c != 1 -> return. c == 0 -> bloque REBUILD identico al de la
 * region A del touch (freeTmpItemInven @0x2aea2, resets @0x2aeac-b8,
 * alloc @0x2aeba, *(0x11c93c) @0x2aec6, *(0x11c948) @0x2aece-74,
 * fill 0xff @0x2aed4-e4, scan 8 records @0x2aeee-1a, setPopupType
 * 0x11 @0x2af1e) con *(u8*)0x10ea92 = 1 (movs r2,#1 @0x2af24).
 * ACCEPT (key 0x30 beq @0x2ae80 y -0x10 adds #0x10 beq @0x2ae6e-70):
 * setPopupType(0) (movs r0,#0; bl 0x29e14 @0x2af44-6). resto:
 * return.
 *
 * helper usable-record @ELF 0x64320..0x64364: rec NULL -> 0; id =
 * (s16)rec[0] < 0 -> 0; (s8)itemdb[id*9] (itemdb = *(0x792e0), ldrsb
 * @0x6433c) con checkEquipItem bl 0x63b3c == 0 -> 0; n = (s8)rec[4]
 * (ldrsb @0x64348); existe j < n con (s16)rec[6+2j] < 0 -> 1 (ldrsh
 * @0x64352, blt @0x64356); si no 0.
 * Sustituciones documentadas: touch_1066d0 NULL -> no-op (el
 * original asume touch valido); area NULL -> ninguna region
 * (return); alloc_1acb0 NULL -> buf NULL, sin fill ni scan (el
 * original no falla); inv_itemdb NULL -> usable = 0; hooks NULL ->
 * solo registro. */
void shop_crystal_equip_inven_question_popup_touch(Shop *s);
void shop_crystal_equip_inven_question_popup_key(Shop *s);

/* ---- u28: gemShopTouch @ELF 0x3fe44..0x3ffde (A2 10/12).
 *
 * Contrato asm: gate readyTouchPress bl 0x22d60 @0x3fe74 (igual que
 * u27: procede SOLO si (u8)t[0x10] == 0); bucle idx 0..5 con rect
 * paridad: bx = btn[0xc] + (idx&1)*(btn[0] + btn[0x1c]/2), by =
 * btn[0x10] + ((s8)idx>>1)*btn[0x20], bw = btn[0], bh = btn[4]
 * (@0x3fe8a-c2), bl 0x22fac @0x3feca; hit -> setSelectIndex(idx)
 * (bl 0x28d70 @0x3fed4), total = *(0x110ae8) + *(int*)(0x1066eb +
 * sel*4) (@0x3fedc-8, sel = getSelectIndex bl 0x28d80 @0x3fede);
 * total > 0x3e8 (0xfa<<2) -> setPopupInfo(0,-1,0x76692,0xf03300,-1,1)
 * (@0x3fef4-06, KEY_STR_2043) y return; si no ->
 * openActivity(strs[sel], sel) (bl 0x1c8c4 @0x3ff1e, helper JNI) y
 * return. Sin hit en 0..5: rect esquina (scrwidth_1ec190 - 0x1f, 0,
 * 0x1f, 0x1f) via **(GOT 0x791f8) (@0x3ff2e-3a); hit -> maquina A/B
 * (bytes .data 0x7cdb9/0x7cdb8): ambos (s8)-1 -> setGamePlayStatus(2)
 * (bl 0x22850 @0x3ff5c) + setGameStatusGamePlaying(1) (bl 0x4a8c4
 * @0x3ff62); si no, B[0] == 2 -> setGamePlayStatus(2) +
 * setGameStatusGamePlaying((s8)A[0]) + (A[0] == 5 ->
 * setUnitStatus(*(GOT 0x79318), 4) bl 0x58df0 @0x3ff8e); B[0] == 4 ->
 * setGamePlayStatus(4) (p==4 -> setUnitStatus interno del helper) +
 * changeInGameMenu((s8)A[0], 1) (bl 0x2cbb0 @0x3ffa2); en ambos ->
 * A[0] = B[0] = 0xff (@0x3ffa6-aa). Esquina sin hit: rect medio
 * (box[0]/2 + box[8] - 0x14, 0, 0xc8, 0x28) (@0x3ffae-c2); hit y
 * (u8)*0x10e988 == 0 -> changeInGameMenu(0x21, 1) (@0x3ffd4-8).
 * drawGemShop @0x3fc30: render-only (0x61670/0x6c278/0x61964/
 * 0x69240/0x69736/0x69228/0x61e82/0x3fb10), NO portado (regla 4).
 * Sustituciones: touch_1066d0 NULL -> no-op; get_box_ui_info o
 * get_button_ui_info NULL -> campos leidos como 0 (rects degenerados;
 * el asm derefencia sin check); gem_open_activity /
 * gem_set_unit_status NULL -> solo registro; gem_strs_7cda0 sin
 * inicializar (0) -> openActivity recibe 0. */
void shop_gem_shop_touch(Shop *s);

/* u115: reales @ELF 0x638dc (freeTmpItemInven) y 0x6392c
 * (getItemListFromData). El hook free_tmp_item_inven se conserva SOLO
 * para ops legacy del CLI (precedencia hook, caida a la real).
 * getItemListFromData escribe las mismas vars 0x11c938/0x11c93c/
 * 0x11c940/0x11c941/0x11c944/0x11c948/0x10ea4f que ven los campos
 * g_11c938, g_11c944, ceq_buf y tab_11c948, g_11c941, g_10ea4f
 * (vistas duplicadas del mismo BSS, se mantienen sincronizadas).
 * Caller en el binario: runResult @0x262ec bl 0x6392c @0x266cc
 * (rama C==2 "tienda", llega por hook on_ui -> rayapp.c, COORD). */
void shop_free_tmp_item_inven(Shop *s);
void shop_get_item_list_from_data(Shop *s, int id);

/* getItemList @0x643b4..0x64a12 (u141, 1:1). r0 = selector de lista
 * (switch u16 sobre tabla inline @0x64412, 15 casos 0..14; arg > 0xe
 * unsigned -> return @0x64406-0a). Prologo @0x643ba-0x64402: bl
 * freeTmpItemInven 0x638dc; *0x10ea4f = 0 (GOT 0x79638); *0x11c941 = 0
 * (GOT 0x796d8); *0x11c940 = 0x70 (GOT 0x796dc); malloc(0x70) via blx
 * 0x1acb0 @0x643d6 -> el MISMO ptr en *0x11c93c (GOT 0x79608) y
 * *0x11c948 (GOT 0x796e0); fill buf[i] = 0xff para i < (s8)*0x11c940
 * @0x643ee-0x64402. Resultado por globals: buf = ceq_buf_11c93c y
 * count = g_11c941 (espejo ceq_cnt_11c941). Casos main-inven (count
 * byte = (s8)*(GOT 0x792e4 -> 0x123b49), records 0x123b4a stride 0x6a,
 * id = (s16)rec[0], type = ITEM_DATA[id*9] con GOT 0x792e0): el asm
 * tiene UN loop por caso (0x64494/88/7c/58/64/70/48/645c2/646a8/
 * 648cc/64918/6497c/6443c/64430); el port hoistea el loop compartido
 * (sustitucion documentada, sin cambio de conducta):
 *   0: (s8)type == 0xe (@0x64520); 1: == 0xb (@0x6455c);
 *   2: (u8)type - 0xf <= 1 (@0x64598-9c); 3: getWeaponItemType(id) bl
 *      0x63894 == 0 @0x645e4 Y flag=(s8)*0x11c5a1 @0x645ce: flag==2 ->
 *      (u8)type ∈ {7,8} (@0x645fc-600), otro -> ∉ {7,8} (@0x6464c-e);
 *   4: flag=(u8)*0x11c5a1 @0x646ac: 0 -> sl=(s8)mySkillLevel[0x42]
 *      @0x646c4: sl>0 -> (u8)type <= 9 Y (1<<(s8)type) & 0x20f
 *      (literals @0x64978) @0x646d8-e8, sl<=0 -> (s8)type == 9
 *      @0x646f6-fa; 1 -> sl=(s8)mySkillLevel[0x44] @0x6473e: sl>0 ->
 *      mask 0x9c<<2 = 0x270 @0x6475a-62, sl<=0 -> type == 9;
 *      2 -> type == 9 (loop @0x647b0-c6); otro -> return @0x647a2;
 *   5: == 0xa (@0x6483c); 6: == 0xc (@0x64878); 7: == 0xd (@0x64800);
 *   8: checkEquipItem((s8)type) bl 0x63b3c != 0 @0x644b0-b4;
 *   10: checkBlockSocketItem(&rec) bl 0x642d0 != 0 @0x648ae-b4;
 *   11: checkEmptySocketItem(&rec) bl 0x64320 != 0 @0x648fa-900;
 *   12: getCrystalSocketCount(&rec) bl 0x6436c > 0 @0x6494a-c;
 *   13: (s8)rec[0xc] <= 0xe @0x6499e-a2 Y (u8)type <= 0x10
 *       @0x649b6-ba; 14: (u16)((u16)rec[0] - 0x31b) <= 1 (ldr r6
 *       constante @0x649e2-6, NO GOT) @0x649e6-ec.
 *   Caso 9 SIN main-inven (loop @0x644f8-0x6450a): llena buf[k] = k
 *   para k < (s8)*(GOT 0x794b0 -> 0x120645, card cur size) @0x644e2-
 *   0x64508. Match comun @0x644b8-c4 y similares: buf[(s8)*0x11c941]
 *   = (u8)i; *0x11c941 = (u8)(*0x11c941 + 1). */
void shop_get_item_list(Shop *s, int n);

#endif /* SHOP_H */
