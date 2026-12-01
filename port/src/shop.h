/* shop.h — port 1:1 del sistema de tienda (M-lane ALFA).
 *
 * Unidad 1: shopKey @ELF 0x36f00..0x374bc (Ghidra 0x46f00; INDEX dice
 * 406 lineas y su rango ELF real 0x36f00 lo confirma el prologo
 * `push {r3,r4,r5,r6,lr}` b5 f0 — ver docs/contract_shop.md §1: el
 * pseudocodigo vive en extracted/pdc/shopKey.c como @00046f00).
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
    uint8_t g_10ea4f;            /* cursor sel==otro */
    uint8_t g_10ea51;            /* cursor principal (idx de item) */
    uint8_t g_10eb04_pad;        /* separador (alineacion int) */
    int g_10ea58;                /* *(int*)0x10ea58: puntero de trabajo
                                    (base + idx*0x6a o idx*0x6a + base2) */
    int g_10eddc;                /* *(int*)0x10eddc: estado/popup flag */
    int g_10eaf8;                /* m_nScrollStartY (setDrawItemInfoStartY) */
    int g_10eaf0;                /* m_nScrollStartY2 */
    int g_10eb04;                /* m_nButtonInfoIndex */

    uint8_t g_11c918;            /* seleccion de puntero tab2 (3/4/otro) */
    int g_11c938;                /* word @0x11c938 (fuente del copy) */
    uint8_t g_11c941;            /* bound del caso "otro" */
    int g_11c944;                /* word @0x11c944 (destino del copy) */
    uint8_t g_11ccad;            /* bound sel==4 */
    int g_11ccae;                /* base sel==4 */
    uint8_t g_11d9ef;            /* bound sel==3 */
    int g_11d9f0;                /* base sel==3 */

    /* counts de pagina (u8) y bases de items (arrays stride 0x6a) */
    uint8_t g_123b48;            /* count page 0 */
    const uint8_t *items_123b4a; /* array @0x123b4a */
    uint8_t g_122e06;            /* count page 1 */
    const uint8_t *items_122e08; /* array @0x122e08 */
    uint8_t g_120644;            /* count page 2 */
    const uint8_t *items_120646; /* array @0x120646 */

    /* **(0x1066f8)/ **(0x1066f4): inputs de menu (patron ingamemenu) */
    const uint8_t *bkey_1066f8;
    const int *keycode_1066f4;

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

    /* play @0x68a20 (bl @0x373f0 y @0x373f0 unica cola): play(id, flag) */
    int play_count;
    int last_play_id;
    int last_play_flag;
};

Shop *shop_init(void);
void shop_free(Shop *s);

/* shopKey @ELF 0x36f00 (Ghidra 0x46f00). */
void shop_key(Shop *s);

#endif /* SHOP_H */
