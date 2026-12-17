/* ingamemenu.c — unidad 1 del M3: changeInGameMenu @0x3cbb0 1:1, y unidad
 * 2: inGameMenuCharInfoKey @0x30738. Cada caso cita su target ELF de la
 * jumptable @0x2cbd0. "return" del original = epilogo @0x2d658 (pop).
 * Colas compartidas 0x2d554/0x2d556 inlined. Detalle completo en
 * ingamemenu.h y docs/contract_ingamemenu.md.
 *
 * Convencion de arrays: box[]/btn[] son ints y los indices [0..5]/[0..8]
 * corresponden a los offsets de byte 0x00..0x14/0x00..0x20 del original
 * (box[2] = box+0x08, btn[5] = btn+0x14, etc.).
 */
#include "ingamemenu.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>























/* ---- unidad 2: inGameMenuCharInfoKey @0x40738 (Ghidra; ELF 0x30738) ---- */




/* ---- unidad 3: inGameMenuCharInfoTouch @0x40918 (Ghidra; ELF 0x30918) -- */



/* ---- unidad 4: inGameMenuHelpKey @0x36194 + inGameMenuHelpTouch
 *      @0x36218 (ELF; Ghidra 0x46194/0x46218) -------------------------- */



/* ---- unidad 5: inGameMenuSelectKey @0x3b5c8 + inGameMenuSelectTouch
 *      @0x3b7dc (ELF; Ghidra 0x4b5c8/0x4b7dc) -------------------------- */











/* =====================================================================
 * Unidad 6 (u127): inGameMenuLostMemoryKey @0x3d09c (ELF;
 * Ghidra 0x4d09c) e inGameMenuLostMemoryTouch @0x3d1b4 (Ghidra 0x4d1b4).
 * push {r0,r1,r4,lr} / push {r4-r7,lr} + sub sp,#0x14. GOT base
 * 0x79eb4 (0x3ce0e + pc @0x3d0a2-6 / 0x3c538 + pc @0x3d1c0-2 -> 0x796fc).
 * Cursor de paginas COMPARTIDO con Help: **(GOT 0x796fc) = 0x10ea3d
 * (ldrb @0x3d0f8 / @0x3d1c4; strb comun @0x3d138 / @0x3d258).
 *  -1/0x32 arriba @0x3d0f4: (s8)cur > 0 (lsls #0x18 + cmp/bgt
 *    @0x3d0fa..00) -> cur-1 (subs @0x3d0fc).
 *  -2/0x38 abajo @0x3d104: (s8)cur <= 0x1c (lsls/asrs + cmp/ble
 *    @0x3d10a..12) -> cur+1 (adds @0x3d10e).
 *  -3/0x34 @0x3d116: (s8)cur > 5 -> cur-6 (subs @0x3d120).
 *  -4/0x36 @0x3d128: (s8)cur <= 0x17 -> cur+6 (adds @0x3d136).
 *  -0x10/0x30 @0x3d182: setGamePlayStatus(2) bl 0x22850 @0x3d184 +
 *    play(0x1c,0) bl 0x58a20 @0x3d188-8c.
 *  -5/0x35 confirmar @0x3d13c: cur = (s8)**0x10ea3d (ldrb+lsls/asrs
 *    @0x3d144..48); r2 = **(GOT 0xfffff604 -> 0x794b8 -> 0x110c50,
 *    tabla .bss); tabla[(s8)cur] == 1 (ldrb [r2,r3] @0x3d14a + cmp/bne
 *    @0x3d14c) -> popup bl 0x2b334 @0x3d17a con
 *      r0 = 0x29 * (s8)cur + **(GOT 0xfffff9dc -> 0x79890 -> 0xe7050)
 *          (muls @0x3d152-54 + adds @0x3d158; titulo por pagina,
 *          stride 0x29: "KEY_STR_1871/1872/1873/1647/1874/1875..."),
 *      r1 = -1 (rsbs @0x3d16a-c),
 *      r2 = 433 * (s8)cur + **(GOT 0xfffff9e0 -> 0x79894 -> 0xe3d92)
 *          (lsls/adds @0x3d15a-64: 2cur+cur=3cur; lsls 3 = 24cur;
 *          24+3=27cur; lsls 4 = 432cur; +cur = 433cur; adds @0x3d16e;
 *          stride 0x1b1),
 *      r3 = 0xfff9d7, [sp] = -1, [sp+4] = 0x17;
 *    y play(0x1b,0) @0x3d17e-8c.
 * Touch @0x3d1b4: t = getTouchEvent bl 0x22e24 @0x3d1b8; cur = ldrb
 * **0x796fc @0x3d1c4 (+copia [sp+0xc] @0x3d1c8); readyTouchPress
 * bl 0x22d60 @0x3d1ca (t[0x10] != 0 -> epilogo @0x3d2a6).
 *  Caja 1 @0x3d1dc: isTouchInBox @0x22fac (t0, t4, 0x0a, 0x10a,
 *    0x28, 0x28) -> igual que -3 del key @0x3d1ee-f4.
 *  Caja 2 @0x3d206: isTouchInBox (t0, t4, 0xd7, 0x10a, 0x28, 0x28)
 *    -> igual que -4 del key @0x3d212-18.
 *  6 barras @0x3d21e-6e (r5 = idx 0..5, r6 = y): isTouchInBox (t0, t4,
 *    x = 0x14, y = 0x36 + 0x25*i, w = 0xdc, h = 0x21). Hit @0x3d236:
 *    *(byte)**(GOT 0x3c4ae+pc = 0x796f0 -> 0x10ea3e) = idx strb
 *    @0x3d242; r0 = (s8)cur / 6 (__aeabi_idiv blx 0x6e9b8, r1 = 6
 *    @0x3d23c-4a); cur = idx + 6*(s8)(cur/6) (muls @0x3d254 + adds
 *    @0x3d256 + strb [r7] @0x3d258); play(0x1b,0) @0x3d25a-5e; salida.
 *  Cierre @0x3d270-86: r2 = *(int*)**(GOT 0x3bf7e+pc = 0x791f8 ->
 *    0x1ec190 = SCRWIDTH de esta pantalla) - 0x28 (subs @0x3d282);
 *    isTouchInBox (t0, t4 via ldm r4!,{r0,r1} @0x3d274, r2, y = 0
 *    (r7 = r0 = 0 del ultimo miss @0x3d272), 0x28, 0x28). Hit:
 *    setGamePlayStatus(2) bl 0x22850 @0x3d28e-90 + play(0x1b, r1=0)
 *    bl 0x58a20 @0x3d294-98 + *(byte)**(GOT 0x3bfb8+pc = 0x7925c ->
 *    0x10edf1) = 2 strb @0x3d29e-a4 (la misma global de la caja 2 del
 *    touch Select u126).
 * ===================================================================== */



/* ---- unidad 7: inGameMenuSetSystemKey @0x34648 (Ghidra 0x44648) /
 *      inGameMenuSetSystemTouch @0x3459c (Ghidra 0x4459c) ---- */





/* ---- unidad 8: inGameMenuLoadGameKey @0x2b580 (Ghidra 0x3b580) /
 *      inGameMenuLoadGameTouch @0x2b39c (Ghidra 0x3b39c) ---- */




/* ---- unidad 9: inGameMenuSkillTreeKey @0x351fc (Ghidra 0x451fc) /
 *      inGameMenuSkillTreeTouch @0x35ab0 (Ghidra 0x45ab0) ---- */

/* inGameMenuSkillTreeKey @ELF 0x351fc..0x35406 (Ghidra 0x451fc).
 * r4 = GOT base (0x44cae + pc(0x35206) = 0x79eb4); r5 = *(int*)0x10eddc
 * (GOT 0x79704, word). Dispatcher inicial sobre *0x10eddc @0x35206-14:
 *   == 1 -> bl 0x350f4 (buttonInfoWindowKey, PORTADA en shop.c; lee
 *     bKey/kc de sus globals) @0x35216 + epilogo @0x35404.
 *   == 0 o == 2 -> sigue @0x3521c; resto -> epilogo.
 * Gate bKey **0x1066f8 (0xfffff3a0) ldrb @0x35220 + kc **0x1066f4
 * (0xfffff3a4) ldr @0x35236; *0x10eddc = 0 (str r0,[r5] @0x3522c, ANTES
 * del dispatch); tab = (u8)*0x10e9d3 (GOT 0x79674) ldrb @0x35232.
 * Dispatch en dos arboles segun tab == 0 (0x3523c) o != 0 (0x352fc):
 *   tab == 0 (arbol A):
 *     -1/0x32 -> @0x3527a: si (s8)cur > 0 -> *0x10ea3e = (u8)(cur-1)
 *       (strb @0x35402); SIN play.
 *     -2/0x38 -> @0x3528c: si (s8)cur <= 4 -> cur+1 (strb @0x35402).
 *     -5/0x35 -> @0x352a0: v = tabla **0x79550 -> 0x11bc09 [(s8)cur]
 *       (ldrb SIN signo @0x352ae): (s8)v < 0 (lsls/bpl @0x352b0-2) ->
 *       popup(0,-1, 0x7628a, 0xfff9d7,-1,1) bl 0x2b334 @0x352da (r2 =
 *       0x40fca + pc(0x352c0) @0x352bc; sp[0] = -1 @0x352be; sp[4] = 1
 *       @0x352c0); v == 0 (cmp/bne @0x352c6-8) -> popup(0,-1, 0x762da,
 *       0xfff9d7,-1,1) @0x352da (r2 = 0x41004 + pc(0x352d6) @0x352d2);
 *       v > 0 -> *0x10ea3e = 3 (movs r2,#3 @0x352e2 + strb @0x352e8) +
 *       setPopupType(0x16) (movs r0,#0x16 @0x352e4 + bl 0x29e14
 *       @0x352ea). Todas las vias -> play(0x1b,0) @0x353cc-3e4.
 *     0x33 -> @0x352f0: *0x10e9d3 = 1 (movs r3,#1 + strb [r2] @0x352f0-f2;
 *       tab == 0 aqui) + *0x10ea3e = tab (strb r1,[r3] @0x352f8, r1 =
 *       0); SIN play.
 *     -0x10/0x30 -> @0x353d0 (comun): change(0x1c,0) bl 0x2cbb0 @0x353d4
 *       + *0x10ea3e = 3 (movs r2,#3 @0x353da + strb @0x353e0) +
 *       play(0x1c,0) @0x353e4.
 *   tab != 0 (arbol B):
 *     -1/0x32 -> @0x35342: si (s8)cur > 3 -> cur-4 (strb @0x35402).
 *     -2/0x38 -> @0x35354: si (s8)cur <= 0xb -> cur+4 (strb @0x35402).
 *     0x34 -> @0x35366: md = (s8)cur % 4 (ands 0x80000003 + idioma
 *       ((x-1)|-4)+1 @0x3536e-7e); si md > 0 -> cur-1 (strb @0x35402).
 *     -4/0x36 -> @0x3538a: md = (s8)cur % 4 (@0x35392-a2); si md != 3
 *       (cmp/beq @0x353a8-aa) -> cur+1 (strb @0x35402).
 *     -5/0x35 -> @0x353b2: si *0x10ea39 (GOT 0x79678) > 0x7f (ldrb/bhi
 *       @0x353b6-ba) -> epilogo SIN play; si no: *0x10eddc = 1 (movs
 *       r3,#1 @0x353bc + str @0x353c0) + setButtonInfoIndex(0) bl
 *       0x29b5c @0x353c2 (movs r0,#0 @0x353be) + setDrawItemInfoStartY2
 *       (0x3e) bl 0x29e04 @0x353c8 (movs r0,#0x3e @0x353c6) + play(0x1b,0)
 *       @0x353cc-3e4.
 *     0x33 -> @0x353ea: nt = (u8)(tab+1) (adds/lsls/lsrs @0x353ea-ee) +
 *       *0x10e9d3 = nt (strb @0x353f0); si (s8)nt > 2 (lsls/asrs/cmp/ble
 *       @0x353f2-f8) -> nt = 0 (strb r0,[r2] @0x353fa); *0x10ea3e = 0
 *       (movs r2,#0 @0x353fe + strb @0x35402); SIN play.
 *   resto -> epilogo @0x35404. */
static void ingamemenu_skilltree_close(InGameMenu *m);




/* ---- unidad 10: inGameMenuItemInvenKey @0x3543c + Touch @0x35d14 ---- */

/* setDrawItemInfoStartY @ELF 0x29e04..0x29e0c (Ghidra 0x39e04):
 * *(int*)0x10eaf8 = v (slot GOT 0x79694, docs/globals.md 0x10eaf8;
 * gemelo de 0x2cba0 que escribe 0x10eaf0). */




/* ---- unidad 11: inGameMenuEquipItemKey @ELF 0x3571c..0x35922 +
 * inGameMenuEquipItemTouch @ELF 0x36034..0x36194 (Ghidra 0x4571c /
 * 0x46034). GOT base 0x79eb4 (0x4478e + pc(0x35726) / 0x43e70 +
 * pc(0x36044)), resuelta con pyelftools: 0xfffff850 -> 0x79704
 * (&0x10eddc), 0xfffff3a0 -> 0x79254 (&0x1066f8 bKey), 0xfffff3a4 ->
 * 0x79258 (&0x1066f4 kc), 0xfffff83c -> 0x796f0 (&0x10ea3e cursor),
 * 0xfffff70c -> 0x795c0 (&0x11e872 equipItemInven), 0xfffff770 ->
 * 0x79624 (&0x10ea58), 0xfffff874 -> 0x79728 (&0x10e98b); SIN gate
 * 0x10ea3b en toda la unidad. */

/* Tablas de los switch Thumb-1 (bl 0x6e990 __gnu_thumb1_case_uqi,
 * helper libgcc NO una llamada de negocio): 1 byte por caso,
 * dest = lr + 2*tabla[cur] con lr = inicio de la tabla.
 *   UP   @0x357ba = {4,4,4,6,8,8,10,6}: lr = 0x357ba -> 0x357c2 (+5),
 *        0x357c6 (-3), 0x357ca (-2), 0x357ce (movs r2,#1).
 *   DOWN @0x357e6 = {6,10,8,8,6,4,4,4}: lr = 0x357e6 -> 0x357ee (-5),
 *        0x357f2 (+3), 0x357f6 (+2), 0x357fa (movs r2,#6).
 * Ambas terminan en el store comun strb r2,[r3] @0x35900 (0x10ea3e). */
static const uint8_t eqkey_up_tbl[8] = {4, 4, 4, 6, 8, 8, 10, 6};
static const uint8_t eqkey_down_tbl[8] = {6, 10, 8, 8, 6, 4, 4, 4};

/* Tabla PC-rel del touch: r7 = 0x41788 + pc(0x36054) = 0x777DC; carga
 * (s8)[0x777DC + i + 0xc] = bytes @0x777e8 = {224,0,32,224,0,32,1,5}
 * -> s8 {-32,0,32,-32,0,32,1,5}; solo i=3 usa -32 (0x777eb) e i=5 usa
 * +32 (0x777ed). */
static const int8_t eqtouch_tbl[8] = {-32, 0, 32, -32, 0, 32, 1, 5};



/* ---- unidad 12: inGameMenuStashKey @ELF 0x3c3a4..0x3c7de +
 * inGameMenuStashTouch @ELF 0x3c808..0x3cd38 ---- */



/* ===== u524: bladeSimpleInfoKey @0x32c9c / bladeSimpleInfoTouch
 * @0x32d48 (contract combate §2.3/§2.4, asm re-verificado insn a insn)
 * ===== Slots GOT (base 0x79eb4, negativos): bKey 0x79254 -> 0x1066f8,
 * kc 0x79258 -> 0x1066f4, idx2 0x796fc -> 0x10ea3d, idx 0x796f0 ->
 * 0x10ea3e, selectBlade 0x7958c -> 0x7d808, bladeLevel 0x79550 ->
 * 0x11bc09, bladePoints 0x79590; touch SCRH 0x79200 -> 0x1ec18c. */




/* ===== u526: itemSelectPopupKey @0x2db30 / itemSelectPopupTouch
 * @0x2dc50 (contract_items §2/§3, asm re-verificado insn a insn;
 * pools 0x2dc3c..0x2deb0 verificados con pyelftools: drawflag
 * 0x79254->0x1066f8, key 0x79258->0x1066f4, cnt 0x796d8->0x11c941,
 * sel 0x79638->0x10ea4f, S1 0x79210->0x1ec188, S2 0x79214->0x1ec184,
 * SCRWIDTH 0x791f8->0x1ec190; par 0x10e978/0x10e97c via add pc
 * @0x2dc7c). ===== */

InGameMenu *ingamemenu_init(void)
{
    InGameMenu *m = calloc(1, sizeof *m);
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;
    m->scrheight = 320;
    return m;
}

void ingamemenu_free(InGameMenu *m)
{
    free(m);
}

/* setSelectIndex @0x38d70: *(int*)0x10ea98 = v. */
static void set_select_index(InGameMenu *m, int v)
{
    m->select_index = v;
}

/* setButtonInfoIndex @0x39b5c: *(int*)0x10eb04 = v. */
static void set_button_info_index(InGameMenu *m, int v)
{
    m->button_info_index = v;
}

/* setButtonInfoIndex @ELF 0x29b5c..0x29b64 (Ghidra 0x39b5c): ldr/add/
 * ldr (GOT 0x79684 -> 0x10eb04) + str r0,[r3] @0x29b62: store plano de
 * 32 bits (golden: global por puntero, patron u91). El getter par
 * @0x29b6c lee el mismo global con ldr plano. */
void ingamemenu_set_button_info_index(int *g, int v)
{
    *g = v;                                  /* str r0,[r3] @0x29b62 */
}

/* setSelectedButtonType @ELF 0x29b7c..0x29b84 (Ghidra 0x39b7c, u144):
 * ldr/add/ldr (GOT 0x79688 -> 0x10eb00; lit @0x29b88 = 0x4fb06, add
 * r3,pc pc=0x29b82) + str r0,[r3] @0x29b82: store plano de 32 bits
 * (golden: global por puntero, patron u91). 0x10eb00 SIN doc en
 * globals.md. */
void ingamemenu_set_selected_button_type(int *g, int v)
{
    *g = v;                                  /* str r0,[r3] @0x29b82 */
}

/* getSelectedButtonType @ELF 0x29b8c..0x29b94 (Ghidra 0x39b8c, u144):
 * ldr/add/ldr (mismo GOT 0x79688 -> 0x10eb00; lit @0x29b98 = 0x4faf6,
 * add r3,pc pc=0x29b92) + ldr r0,[r3] @0x29b90 + bx lr @0x29b92. */
int ingamemenu_get_selected_button_type(const int *g)
{
    return *g;                               /* ldr r0,[r3] @0x29b90 */
}

/* setDrawItemInfoStartY2 @0x3cba0: *(int*)0x10eaf0 = v. */
static void set_draw_item_info_start_y2(InGameMenu *m, int v)
{
    m->scroll_start_y2 = v;
}

/* setDrawItemInfoStartY2 @ELF 0x2cba0..0x2cba8 (Ghidra 0x3cba0):
 * ldr/add/ldr (GOT 0x796f4 -> 0x10eaf0) + str r0,[r3] @0x2cba6:
 * store plano de 32 bits (golden: global por puntero, patron u91). */
void ingamemenu_set_draw_item_info_start_y2(int *g, int v)
{
    *g = v;                                  /* str r0,[r3] @0x2cba6 */
}

/* setDrawItemInfoStartY @ELF 0x29e04..0x29e0c (Ghidra 0x39e04):
 * *(int*)0x10eaf8 = v (slot GOT 0x79694, docs/globals.md 0x10eaf8;
 * gemelo de 0x2cba0 que escribe 0x10eaf0). CORRECCION u130: el confirm
 * del skilltree @0x353c8 llama a 0x29e04, no a 0x2cba0. */
static void set_draw_item_info_start_y(InGameMenu *m, int v)
{
    m->scroll_start_y = v;
}

/* setSendGiftInvenIndex @0x2efc4: *(int*)0x106404 = v. */
static void set_send_gift_inven_index(InGameMenu *m, int v)
{
    m->send_gift_inven_index = v;
}

/* initSendGiftPhoneNumber @0x2ef0c: 0x106474[0] = 0; 0x106473 = 0. */
static void init_send_gift_phone_number(InGameMenu *m)
{
    m->send_gift_phone = 0;
    m->send_gift_phone_idx = 0;
}

/* setBoxUIInfo @0x38cd0 (box = m_stUIBoxArea @0x10eac0):
 * box+0x00=w, +0x04=h, +0x08=x+w/2, +0x0c=y+h/2, +0x10=x, +0x14=y. */
void ingamemenu_set_box_ui_info(InGameMenu *m, int x, int y, int w, int h)
{
    m->box[0] = w;
    m->box[1] = h;
    m->box[2] = x + (w >> 1);
    m->box[3] = y + (h >> 1);
    m->box[4] = x;
    m->box[5] = y;
}

/* setButtonUIBaseInfo @0x38d00: btn+0x00=w, +0x04=h, +0x08=h/2,
 * +0x0c=x, +0x10=y, +0x14=x+w/2, +0x18=a5, +0x1c=a6, +0x20=h+a6. */
void ingamemenu_set_button_ui_base_info(InGameMenu *m, int x, int y, int w,
                                        int h, int a5, int a6)
{
    m->btn[0] = w;
    m->btn[1] = h;
    m->btn[2] = h >> 1;
    m->btn[3] = x;
    m->btn[4] = y;
    m->btn[5] = x + (w >> 1);
    m->btn[6] = a5;
    m->btn[7] = a6;
    m->btn[8] = h + a6;
}

/* setButtonUIInfoByBoxInfo @0x38d2c (r0=box, x=r1, w=r2, h=r3, a5=sp+0x10):
 * btn+0x00=x, +0x04=w, +0x08=w/2, +0x0c=box.y - ((h*(w+a5))-a5)/2,
 * +0x10=box.x - x/2, +0x14=box.x, +0x18=h, +0x1c=a5, +0x20=w+a5.
 * (muls r2,r3,r2 @0x28d3e = h*(w+a5); asrs aritmeticos.) */
void ingamemenu_set_button_ui_info_by_box_info(InGameMenu *m, int x, int w,
                                               int h, int a5)
{
    int t = w + a5;
    int prod = h * t;
    m->btn[0] = x;
    m->btn[1] = w;
    m->btn[2] = w >> 1;
    m->btn[3] = m->box[5] - ((prod - a5) >> 1);
    m->btn[4] = m->box[4] - (x >> 1);
    m->btn[5] = m->box[4];
    m->btn[6] = h;
    m->btn[7] = a5;
    m->btn[8] = t;
}

/* getBoxUIInfo @0x28cf4: devuelve el puntero del record (ldr r0,[pc,#4]
 * @0x28cf4 + add r0,pc @0x28cf6 + ldr r0,[r0] @0x28cf8; GOT 0x79648 ->
 * m_stUIBoxArea). */
int *ingamemenu_get_box_ui_info(InGameMenu *m)
{
    return m->box;
}

/* getButtonUIInfo @0x28d64: mismo patron, GOT 0x28d6a+0x508e2 =
 * 0x7964C -> 0x10ea9c (m_stUIButtonArea; verificado con R_ARM_RELATIVE;
 * 0x79660 -> 0x10ede8 es otra global, no esta). */
int *ingamemenu_get_button_ui_info(InGameMenu *m)
{
    return m->btn;
}

/* setPopupType(0) @0x39e14 (caso 0x1c): hook + registro local. */
static void call_set_popup_type(InGameMenu *m, int type)
{
    m->popup_type = type;
    if (m->set_popup_type)
        m->set_popup_type(type);
}

/* Fallo de la cola de plantilla @0x2d3f2: setGamePlayStatus(1) (bl
 * 0x32850) + setGameStatusGameMenu(0x18) (bl 0x39eac) + return. */
static int template_fail(InGameMenu *m)
{
    m->pending_play_status = 1;
    m->pending_game_menu_status = 0x18;
    return 1;
}

/* Cola de plantilla ELF 0x2cf5a..0x2d3ee: 88 checks i16 sobre S1
 * @0xbaa1a (offsets pares 0x00..0xae, orden exacto del binario; el check
 * de 0x08 compara contra S1[0x00], cmp r1,r2 @0x2cf8e; el ultimo, 0xac
 * contra 0x32, usa bne @0x2d3ee). Devuelve 0 = todos pasan. */
static int template_check(InGameMenu *m)
{
    static const struct { int off, val; } tab[] = {
        {0x00, 0x310}, {0x02, 5}, {0x04, 9}, {0x06, 0}, {0x08, -1},
        {0x0a, 0x0a}, {0x0e, 1}, {0x0c, 0x0f}, {0x10, 0x312}, {0x12, 1},
        {0x14, 9}, {0x16, 1}, {0x18, 0x319}, {0x1a, 1}, {0x1c, 9},
        {0x1e, 1}, {0x20, 0x31a}, {0x22, 1}, {0x24, 9}, {0x26, 0},
        {0x28, 0x2ff}, {0x2a, 1}, {0x2c, 9}, {0x2e, 0}, {0x30, 0x31c},
        {0x32, 5}, {0x34, 0x19}, {0x36, 1}, {0x38, 0x313}, {0x3a, 1},
        {0x3c, 5}, {0x3e, 0}, {0x40, 0x313}, {0x42, 8}, {0x44, 0x26},
        {0x46, 1}, {0x48, 0x316}, {0x4a, 1}, {0x4c, 0x0f}, {0x4e, 0},
        {0x50, 0x317}, {0x52, 1}, {0x54, 0x0a}, {0x56, 0}, {0x58, 0x318},
        {0x5a, 1}, {0x5e, 0}, {0x5c, 8}, {0x60, 0x314}, {0x62, 7},
        {0x64, 0x19}, {0x66, 1}, {0x68, 0x315}, {0x6a, 0x14}, {0x6c, 0x23},
        {0x6e, 0}, {0x70, 0x31d}, {0x72, 1}, {0x74, 9}, {0x76, 0},
        {0x78, 0x31e}, {0x7a, 1}, {0x7c, 9}, {0x7e, 0}, {0x80, 0x31f},
        {0x82, 0x0a}, {0x84, 0x13}, {0x86, 0}, {0x88, 0x320}, {0x8a, 1},
        {0x8c, 0x28}, {0x8e, 1}, {0x90, 0x321}, {0x92, 1}, {0x94, 0x19},
        {0x96, 0}, {0x98, 0x322}, {0x9a, 1}, {0x9c, 0x19}, {0x9e, 0},
        {0xa0, 0x323}, {0xa2, 1}, {0xa4, 0x19}, {0xa6, 0}, {0xa8, 0x324},
        {0xaa, 1}, {0xae, 1}, {0xac, 0x32},
    };
    const uint8_t *s1 = m->s1;
    int i;

    if (!s1) {
        /* struct plantilla no disponible: el original la tiene siempre
         * mapeada; el port no puede verificar los checks. Fallo
         * conservador (mismo camino de fallo del asm). */
        return template_fail(m);
    }
    for (i = 0; i < (int)(sizeof tab / sizeof tab[0]); i++) {
        int off = tab[i].off;
        int16_t field = (int16_t)((uint16_t)s1[off] |
                                  ((uint16_t)s1[off + 1] << 8));
        if (tab[i].val == -1) {
            int16_t base = (int16_t)((uint16_t)s1[0] |
                                     ((uint16_t)s1[1] << 8));
            if (field != base)
                return template_fail(m);
        } else if (field != (int16_t)tab[i].val) {
            return template_fail(m);
        }
    }
    return 0;
}

void ingamemenu_change(InGameMenu *m, int state, int init)
{
    int prev = m->in_game_status;          /* prologo @0x2cbb0..c2 */
    m->in_game_status = (uint8_t)state;
    m->in_game_pre_status = (uint8_t)prev;
    if ((unsigned)state > 0x25)            /* cmp r0,#0x25; bhi @0x2cbc4 */
        return;

    switch (state) {
    case 0:                                 /* 0x2cc48 */
        /* 4 espejos u16 @0x2cc48..76; g_10ea3e=0; cola 0x2d554 con
         * r2=0x10e98b, r3=0 -> g_10e98b=0; cae en caso 1 (0x2cc86). */
        m->g_11c586 = m->g_11c59c;
        m->g_11c584 = m->g_11c596;
        m->g_11c582 = m->g_11c590;
        m->g_11c580 = m->g_11c58a;
        m->g_10ea3e = 0;
        m->g_10e98b = 0;
        /* fall through */
    case 1:                                 /* 0x2cc86 */
        m->g_10ea3e = 3;
        m->g_10eddc = 0;
        if (m->hero) {
            int w = (int16_t)((uint16_t)m->hero[0x13e] |
                              ((uint16_t)m->hero[0x13f] << 8));
            if (w < 0)
                return;
            m->g_10eddc = 1;
        }
        set_button_info_index(m, 0);        /* cola 0x2ccf8 */
        set_draw_item_info_start_y2(m, 0x3e);
        m->g_10ea58 = 0x11e872 + 0x6a * (int)(int8_t)m->g_10ea3e;
        return;

    case 2:                                 /* 0x2ccae */
        m->g_10ea3b = 1;
        m->g_10ea3a = 0;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea51 = 0;
        m->g_10ea50 = 0;
        m->g_10ea4e = 0;
        m->g_10ea54 = 0;
        m->g_10eddc = 1;
        if (m->rec_123b4a) {
            int v = (int16_t)((uint16_t)m->rec_123b4a[0] |
                              ((uint16_t)m->rec_123b4a[1] << 8));
            if (v < 0)
                return;
        }
        set_button_info_index(m, 0);
        set_draw_item_info_start_y2(m, 0x3e);
        m->g_10ea58 = 0x123b4a + 0x6a * (int)(int8_t)m->g_10ea51;
        return;

    case 4:                                 /* 0x2cd16 */
        m->g_10ea3e = 0;
        m->g_10e9d3 = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 5:                                 /* 0x2d54a */
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 6:                                 /* 0x2cd24 */
        if (init != 0) {
            m->g_10ea3e = 0;
            m->g_10ea3d = 0;
            m->g_10ea3c = 0;                /* cola 0x2d556 (r3=0) */
            return;
        }
        m->g_10ea3d = (uint8_t)init;        /* strb r1 @0x2cd42 */
        m->g_10ea3c = (uint8_t)init;
        m->g_10ea3e = m->g_10e98a;          /* ldrb/strb @0x2cd46..48 */
        return;

    case 7:                                 /* 0x2cd4e */
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x8c, m->screen_b - 0x7c,
                        0x118, 0x10e);
        /* getBoxUIInfo @0x38cf4 + setButtonUIInfoByBoxInfo(box,0x7e,
         * 0x16,4,0x14) @0x2cd74..e6 (b 0x2cde6). */
        ingamemenu_set_button_ui_info_by_box_info(m, 0x7e, 0x16, 4, 0x14);
        return;

    case 9:                                 /* 0x2cd84; cae en 0x25 */
        if (init == 0)
            return;
        m->g_10ea3d = 0;
        m->g_10ea3c = 0;                    /* cola 0x2d554 (r3=0) */
        /* fall through */
    case 0x25:                              /* 0x2cd9a */
        m->g_10ea3d = 0;
        m->g_10ea3c = (uint8_t)(m->g_10fe24 + 2);
        m->g_10fdd9 = 0;                    /* cola 0x2d554 (r3=0) */
        /* fall through */
    case 0xb:                               /* 0x2cdb6 */
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_info_by_box_info(m, 0x7e, 0x16, 2, 0x11);
        return;

    case 0xc:                               /* 0x2cdee */
        if (init != 0) {
            set_send_gift_inven_index(m, -1);
            set_select_index(m, 0);
            init_send_gift_phone_number(m);
        }
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_info_by_box_info(m, 0xa7, 0x34, 2, 0x0a);
        return;

    case 0xd:                               /* 0x2ce2a */
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_info_by_box_info(m, 0xc3, 0x16, 2, 5);
        return;

    case 0xe:                               /* 0x2ce5a (tambien 0x10) */
    case 0x10:
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_base_info(m, m->screen_a - 0x72, m->screen_b - 0x3e,
                                0x70, 0x2b, 6, 8);
        return;

    case 0x15:                              /* 0x2d424 */
        if (init == 0)
            return;
        m->g_10e9d2 = 1;
        m->g_10ea3b = 2;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea51 = 0;
        m->g_10ea4b = 0;
        m->g_10ea4a = 0;
        m->g_10ea4f = 0;
        if ((int8_t)m->g_11c918 == 3) {     /* 0x2d46a..d492 */
            if ((int8_t)m->g_11d9ef <= 0)
                return;
            m->g_10eddc = 1;
            m->g_10ea58 = 0x11d9f0;         /* str r2,[r3] @0x2d5ac */
        } else if ((int8_t)m->g_11c918 == 4) {
            if ((int8_t)m->g_11ccad <= 0)
                return;
            m->g_10eddc = 1;
            m->g_10ea58 = 0x11ccae;
        } else {
            m->g_11c944 = m->g_11c938;      /* str r1,[r2] @0x2d4bc */
            if ((int8_t)m->g_11c941 <= 0)
                return;
            m->g_10eddc = 1;
        }
        set_button_info_index(m, 0);        /* 0x2d5ae */
        set_draw_item_info_start_y2(m, 0x3e);
        return;

    case 0x16:                              /* 0x2d4d6 */
        if (init == 0)
            return;
        if ((int8_t)m->g_10e9d1 == 2)
            m->g_10ea3a = (uint8_t)(int8_t)m->g_10e9d1; /* strb r3 @0x2d4ee */
        m->g_10e9d0 = 0xff;
        m->g_10ea51 = 0;
        m->g_10ea3b = 1;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea54 = 0;
        return;

    case 0x17:                              /* 0x2d51c */
        if (init == 0)
            return;
        m->g_10e9a3 = 0x14;
        m->g_10e9a1 = 0;
        m->g_10e9a2 = 0;
        m->g_10e9a0 = 0xff;
        m->g_10e999 = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 0x18:                              /* 0x2d544; cae en caso 5 */
        if (init == 0)
            return;
        m->g_10ea3e = 0;                    /* 0x2d54a (cuerpo del 5) */
        m->g_10ea3d = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 0x1b:                              /* 0x2d55a */
        if (init == 0)
            return;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea3a = 0;
        m->g_10ea3b = 2;
        m->g_10ea51 = 0;
        m->g_10ea4d = 0;
        m->g_10e989 = 0;
        m->g_10ea54 = 0;
        if (m->g_11ebc4 < 0)
            return;
        m->g_10ea58 = 0x11ebc4;             /* str r3,[r2] @0x2d5a4 */
        m->g_10eddc = 1;
        set_button_info_index(m, 0);
        set_draw_item_info_start_y2(m, 0x3e);
        return;

    case 0x1c:                              /* 0x2cc1c */
        if (init != 0) {
            m->g_10ea3e = 0;                /* strb r2,[r3] @0x2cc26 */
            m->g_10ea3d = 0;                /* strb r2,[r3] @0x2cc34 */
        } else {
            m->g_10ea3e = m->g_10e98a;      /* r2=ldrb 0x10e98a @0x2cc32 */
        }
        call_set_popup_type(m, 0);          /* bl 0x39e14 @0x2cc38 */
        m->g_10eddc = 0;
        return;

    case 0x21:                              /* 0x2cf14 (tambien 0x22) */
    case 0x22:
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, 0, 0, m->scrwidth, m->scrheight);
        ingamemenu_set_button_ui_base_info(m, 0x10, 0x3a,
                                (m->scrwidth >> 1) - 0x12, 0x3f, 6, 8);
        if ((int8_t)m->in_game_status == 0x21)  /* @0x2cf4c..50 */
            m->s2_10e988_0 = 0;
        template_check(m);                  /* fallo -> pendings + return */
        return;

    case 0x23:                              /* 0x2d400 (tambien 0x24) */
    case 0x24:
        m->g_10ea3d = (uint8_t)(m->check_free_power_dungeon
                                ? m->check_free_power_dungeon() : 0);
        m->g_10ea3c = 0;
        if (m->search_item_from_inven) {
            const uint8_t *it = m->search_item_from_inven();
            if (it)
                m->g_10ea3c = (uint8_t)((uint16_t)it[2] |
                                        ((uint16_t)it[3] << 8));
        }
        return;

    case 0xa:                               /* 0x2d650 (tambien 0x1d) */
    case 0x1d:
        m->g_10ea3d = 0;
        return;

    default:                                /* 0x2d658: solo el epilogo */
        return;
    }
}

/* play @0x68a20 (Ghidra), bl @0x307e4 / @0x308c8: play(id, flag).
 * r1 = flag = 0 en ambas llamadas del original. */
static void do_play(InGameMenu *m, int id, int flag)
{
    m->play_count++;
    m->last_play_id = id;
    m->last_play_flag = flag;
    if (m->play)
        m->play(id, flag);
}

/* setPopupInfo @0x3b334 (Ghidra), bl @0x308b2: a=r0, b=r1, str=r2,
 * c=r3, d=sp[0], e=sp[4] (d = -1 via rsbs @0x308a6, e = 4 @0x308a2). */
static void do_set_popup_info(InGameMenu *m, int a, int b, const char *str,
                              int c, int d, int e)
{
    m->popup_info_count++;
    m->popup_info_a = a;
    m->popup_info_b = b;
    m->popup_info_str = (uintptr_t)str;
    m->popup_info_c = c;
    m->popup_info_d = d;
    m->popup_info_e = e;
    if (m->set_popup_info)
        m->set_popup_info(a, b, str, c, d, e);
}

/* inGameMenuCharInfoKey @0x30738 (ELF; push {r0,r1,r2,r4,r5,lr}).
 * Dispatch de keyCode (arbol de adds/beq @0x30750..0x30798):
 *   -1 / 0x32 -> a3e izq   @0x3079a      -3 / 0x34 -> e98b izq @0x307b6
 *   -2 / 0x38 -> a3e der   @0x307a6      -4 / 0x36 -> e98b der @0x307c8
 *   -5 / 0x35 -> gasto     @0x307e0      -0x10 / 0x30 -> case E @0x3083c
 *   resto     -> epilogo @0x308cc (pop), sin efecto.
 * Wraps de tabs con lsls/lsrs #0x18 (u8) @0x307d8..da. */
void ingamemenu_charinfo_key(InGameMenu *m)
{
    int kc;

    /* **(0x1066f8) bKey: ldrb+cmp @0x30742..46; 0 -> epilogo @0x30748. */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;
    /* **(0x1066f4) keyCode: ldr r3,[r3] @0x3074e. El original no puede
     * tener el slot a NULL; el port devuelve sin efecto (AVISO). */
    if (m->keycode_1066f4 == NULL)
        return;
    kc = *m->keycode_1066f4;

    if (kc == -1 || kc == 0x32) {           /* @0x3079a: a3e izq */
        /* r3 = 3 @0x307a2; beq (==0) conserva 3; si no, r2-1 @0x307c4. */
        m->g_10ea3e = (m->g_10ea3e == 0) ? 3 : (uint8_t)(m->g_10ea3e - 1);
        return;                             /* b 0x308cc @0x307de */
    }
    if (kc == -2 || kc == 0x38) {           /* @0x307a6: a3e der */
        /* r3 = 0 @0x307ae; bne (!=3) -> r2+1 @0x307d6; ==3 conserva 0. */
        m->g_10ea3e = (m->g_10ea3e == 3) ? 0 : (uint8_t)(m->g_10ea3e + 1);
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* @0x307b6: e98b izq */
        /* r3 = 2 @0x307be; beq (==0) conserva 2; si no, r2-1 @0x307c4. */
        m->g_10e98b = (m->g_10e98b == 0) ? 2 : (uint8_t)(m->g_10e98b - 1);
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* @0x307c8: e98b der */
        /* r3 = 0 @0x307d0; bne (!=2) -> r2+1 @0x307d6; ==2 conserva 0. */
        m->g_10e98b = (m->g_10e98b == 2) ? 0 : (uint8_t)(m->g_10e98b + 1);
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* case D @0x307e0: gastar */
        const void *leader;
        uint16_t *stat;
        int pts;

        do_play(m, 0x1b, 0);                /* r0=0x1b r1=0 @0x307e0..e4 */
        if (m->unit_index_11181c == NULL)
            return;                         /* AVISO: slot siempre valido */
        leader = *(void *const *)m->unit_index_11181c;  /* ldr r2,[r3] @0x307ec */
        if (leader == NULL)
            return;                         /* AVISO: lider siempre valido */
        /* pts = *(int*)(lider + 0xc0) @0x307f0..f2; ble -> epilogo. */
        pts = *(const int *)((const uint8_t *)leader + 0xc0);
        if (pts <= 0)
            return;                         /* ble 0x308cc @0x307f6 */
        /* (s8)a3e con cmp r0,#3 bhi @0x307fe..02: solo 0..3 pasa. */
        if (m->g_10ea3e > 3)
            return;                         /* bhi 0x308cc @0x30802 */
        /* dispatch case_uqi @0x30806 (lr=0x3080a), tabla de bytes en
         * ELF 0x3080a..0d = 02 04 06 08 (los lsls/lsrs del desensamblado
         * son la tabla, no codigo); targets @0x3080e/12/16/1a. */
        stat = (m->g_10ea3e == 0) ? &m->g_11c59c
             : (m->g_10ea3e == 1) ? &m->g_11c596
             : (m->g_10ea3e == 2) ? &m->g_11c590 : &m->g_11c58a;
        /* cap 399 (0x18f, pool @0x308e8): ldrsh+sxt; cmp r0,r3 bgt. */
        if ((int16_t)*stat > 399)
            return;                         /* bgt 0x308cc @0x30826 */
        *stat = (uint16_t)(*stat + 1);      /* adds r5,#1; strh @0x3082a/30 */
        *(int *)((uint8_t *)leader + 0xc0) = pts - 1;   /* @0x3082e/34 */
        m->reset_stat_count++;              /* bl 0x5d174 @0x30836, r0=lider */
        m->last_reset_unit = leader;
        if (m->reset_my_stat)
            m->reset_my_stat(leader);
        return;                             /* b 0x308cc @0x3083a */
    }

    if (kc == -0x10 || kc == 0x30) {        /* case E @0x3083c: tab */
        uint8_t tab = m->g_10ea3f;          /* ldrb @0x30840 */

        if (tab == 0) {                     /* beq 0x30850 @0x30848 */
            /* 4 pares ldrsh+cmp @0x30850..9e; iguales -> change, si no
             * popup. r1 en el bl @0x308ba = (s8)tab fijado @0x30842..44
             * = 0 en esta rama. */
            if ((int16_t)m->g_11c586 == (int16_t)m->g_11c59c &&
                (int16_t)m->g_11c584 == (int16_t)m->g_11c596 &&
                (int16_t)m->g_11c582 == (int16_t)m->g_11c590 &&
                (int16_t)m->g_11c580 == (int16_t)m->g_11c58a)
                ingamemenu_change(m, 0x1c, 0);  /* movs r0,#0x1c @0x308b8 */
            else
                do_set_popup_info(m, 0, -1,     /* rsbs r1 @0x308a6 */
                                  (const char *)(uintptr_t)INGAMEMENU_STR_KEY_1955,
                                  (int)0xfff9d7, -1, 4);  /* r3 / sp[0] / sp[4] */
        } else if ((int8_t)tab == 2) {      /* cmp r1,#2 bne @0x3084a..4c */
            m->g_10ea3f = 0;                /* movs r2,#0; strb @0x308c0..c2 */
        }
        do_play(m, 0x1c, 0);                /* r0=0x1c r1=0 @0x308c4..c8 */
        return;
    }
    /* default: epilogo @0x308cc (pop), sin efecto. */
}

/* isTouchInBox @0x22fac (Ghidra 0x32fac) 1:1, incluido el truco de signo
 * lsrs r0,r1,#0x1f / asrs r2,r3,#0x1f / adcs r0,r2 @0x22fc4..cc y el
 * enmascarado u8 @0x22fce..d0. Caja INCLUSIVA en los 4 bordes. */
static uint8_t touch_in_box(int x, int y, int bx, int by, int bw, int bh)
{
    uint32_t t;
    int lo, hi;

    if (bx > x)                             /* cmp r2,r4; bgt @0x22fb2 */
        return 0;
    hi = bx + bw;                           /* adds r2,r2,r5 @0x22fb8 */
    if (x > hi)                             /* cmp r4,r2; bgt @0x22fba */
        return 0;
    if (by > y)                             /* cmp r3,r1; bgt @0x22fbe */
        return 0;
    lo = (int)((uint32_t)y >> 31);          /* lsrs r0,r1,#0x1f @0x22fc4 */
    t = ((by + bh) < 0) ? 0xFFFFFFFFu : 0u; /* asrs r2,r3,#0x1f @0x22fc8 */
    t += (uint32_t)lo;                      /* adcs r0,r2 @0x22fcc (C = */
    t += ((uint32_t)(by + bh) >= (uint32_t)y) ? 1u : 0u;
    return (uint8_t)((t << 24) >> 24);      /* lsls/lsrs #0x18 @0x22fce..d0 */
}

/* inGameMenuCharInfoTouch @0x30918 (ELF; push {r0,r1,r4,r5,r6,lr}).
 * r4 = *(0x1066d0) via bl 0x22e24 @0x3091a (devuelve la struct touch);
 * estado = (touch[0x10] != 0) via bl 0x22d60 @0x30920 (ldrb @0x22d66,
 * subs/sbcs @0x22d68..6a); si != 0 -> epilogo @0x30986 (bne @0x30926).
 * Dos cajas con isTouchInBox @0x22fac:
 *   hit1 @0x30936: (x, y, 0, 0xb4, 0x8c, 0x8c) -> boton + stat.
 *   hit2 @0x3096e: (x, y, scrwidth-0x29, 0, 0x28, 0x28) -> cerrar
 *     (scrwidth = *(0x1ec190) via GOT 0x791f8, ldr r2,[r3] @0x30962,
 *     subs r2,#0x29 @0x3096a).
 * hit1: pts = *(int*)(lider+0xc0) via **0x79318 @0x30942..48; ble ->
 *   epilogo; si no setPopupType(0x1d) (bl 0x29e14 @0x30950) y
 *   play(0x1b, 0) (r1 = r6 = 0 @0x30956).
 * hit2: changeInGameMenu(0x1c, 0) (movs r0,#0x1c @0x30976, r1 = r5 = 0,
 *   bl 0x2cbb0 @0x3097a) y play(0x1b, 0) (r1 = r5 = 0 @0x30980). */
void ingamemenu_charinfo_touch(InGameMenu *m)
{
    const uint8_t *t;
    const void *leader;
    int x, y;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r4] @0x3092a */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r4,#4] @0x3092c */
    if (t[0x10] != 0)
        return;                             /* bne 0x30986 @0x30926 */

    if (touch_in_box(x, y, 0, 0xb4, 0x8c, 0x8c) != 0) {   /* @0x30936 */
        if (m->unit_index_11181c == NULL)
            return;                         /* AVISO: slot siempre valido */
        leader = *(void *const *)m->unit_index_11181c;    /* @0x30944 */
        if (leader == NULL)
            return;                         /* AVISO: lider siempre valido */
        if (*(const int *)((const uint8_t *)leader + 0xc0) <= 0)
            return;                         /* ble 0x30986 @0x3094c */
        call_set_popup_type(m, 0x1d);       /* movs r0,#0x1d @0x3094e */
        do_play(m, 0x1b, 0);                /* r1 = r6 = 0 @0x30956/82 */
        return;
    }
    if (touch_in_box(x, y, m->scrwidth - 0x29, 0, 0x28, 0x28) != 0) {
        ingamemenu_change(m, 0x1c, 0);      /* r1 = r5 = 0 @0x3097a */
        do_play(m, 0x1b, 0);                /* r1 = r5 = 0 @0x30980/82 */
    }
    /* default: epilogo @0x30986 (pop), sin efecto. */
}

/* inGameMenuHelpKey @0x36194 (ELF; push {r3, lr}).
 * Gate: **(0x1066f8) bKey ldrb+cmp @0x3619c..a2; 0 -> epilogo @0x36206.
 * kc = **(0x1066f4) int @0x361a6..a8. Arbol adds/beq/bgt @0x361aa..c8:
 *   kc == -3        -> pagina abajo @0x361cc
 *   kc == 0x34      -> pagina abajo @0x361cc (cmp #0x34 beq @0x361be..c0)
 *   kc == 0x36      -> pagina arriba @0x361de
 *   kc == -4        -> pagina arriba @0x361de (adds #4; bne @0x361b8..ba)
 *   kc == 0x30      -> cerrar ayuda @0x361f6
 *   kc == -0x10     -> cerrar ayuda @0x361f6 (adds #0x10 beq @0x361b4..b6)
 *   resto           -> epilogo @0x36206, sin efecto.
 * Pagina abajo @0x361cc..f2 (cursor = byte 0x10ea3d via GOT 0x796fc):
 *   cur == 0 -> 0x24; si no cur-1 (u8 @0x361ee..f0). El maximo 0x24 es
 *   FIJO en la via de tecla (sin mirar el byte 0x106978).
 * Pagina arriba @0x361de..f2: cur == 0x24 -> 0; si no cur+1 (u8).
 * Cerrar @0x361f6..02: changeInGameMenu(7, 0) bl 0x2cbb0 @0x361fa +
 *   play(0x1c, 0) bl 0x58a20 @0x36202. */
void ingamemenu_help_key(InGameMenu *m)
{
    int kc;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* beq 0x36206 @0x361a2 */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr @0x361a8 */

    if (kc == -3 || kc == 0x34) {           /* @0x361ac/0x361be..c0 */
        /* @0x361d6: beq (==0) -> 0x24; si no cur-1 @0x361da. */
        m->g_10ea3d = (m->g_10ea3d == 0) ? 0x24
                                         : (uint8_t)(m->g_10ea3d - 1);
        return;                             /* b 0x36206 @0x361f4 */
    }
    if (kc == 0x36 || kc == -4) {           /* @0x361c2/0x361b8..ba */
        /* @0x361e8: beq (==0x24) -> 0; si no cur+1 @0x361ec. */
        m->g_10ea3d = (m->g_10ea3d == 0x24) ? 0
                                            : (uint8_t)(m->g_10ea3d + 1);
        return;
    }
    if (kc == 0x30 || kc == -0x10) {        /* @0x361c6..ca/0x361b4..b6 */
        ingamemenu_change(m, 7, 0);         /* r1 = 0 @0x361f8..fa */
        do_play(m, 0x1c, 0);                /* r1 = 0 @0x36200..02 */
        return;
    }
    /* default: epilogo @0x36206 (pop), sin efecto. */
}

/* inGameMenuHelpTouch @0x36218 (ELF; push {r4,r5,r6,r7,lr}; sub sp,#0x14).
 * t = getTouchEvent bl 0x22e24 @0x3621c (struct touch *(0x1066d0));
 * readyTouchPress bl 0x22d60 @0x36234 -> (t[0x10] != 0); != 0 -> epilogo
 * @0x362e6 (bne @0x3623a). Layout: CX = *(int*)0x1ec188 (GOT 0x79210,
 * [sp+8] @0x3622c), CY = *(int*)0x1ec184 (GOT 0x79214, r4 @0x36232),
 * SCRWIDTH = *(int*)0x1ec190 (GOT 0x791f8 @0x362b8..be).
 * Tres cajas isTouchInBox @0x22fac (w/h por pila):
 *   caja 1 @0x36250: (CX-0x41, CY+0x56, 0x2d, 0x2d) -> pagina abajo:
 *     max = (byte 0x106978 ldrb @0x3625c == 1) ? 0x24 : 0x23 @0x36264..6c;
 *     cur != 0 -> cur-1 @0x36272..6, si no max (strb @0x36278).
 *   caja 2 @0x3628a: (CX+0x14, CY+0x56, 0x2d, 0x2d) -> pagina arriba:
 *     cur == (byte 0x106978 == 1 ? 0x24 : 0x23) @0x362a0..ac -> 0
 *     (r7 = 0 por el subs de la caja 1 @0x36254); si no cur+1 @0x362ae..2.
 *   caja 3 @0x362ca: (SCRWIDTH-0x1f, 0, 0x1f, 0x1f) -> cerrar:
 *     changeInGameMenu(7, 0) bl 0x2cbb0 @0x362d6 + play(0x1c, 0)
 *     bl 0x58a20 @0x362e2 (r1 = r4 = 0).
 * default: epilogo @0x362e6 (pop), sin efecto. */
void ingamemenu_help_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, cx, cy, cur, mode;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x36242/7e */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x36244/80 */
    if (t[0x10] != 0)
        return;                             /* bne 0x362e6 @0x3623a */
    if (m->mode_106978 == NULL)
        return;                             /* AVISO: slot siempre valido */
    cx = m->screen_a;                       /* [sp+8] @0x3622c */
    cy = m->screen_b;                       /* r4 @0x36232 */
    mode = *m->mode_106978;                 /* ldrb @0x3625c/0x3629a */

    cur = m->g_10ea3d;
    if (touch_in_box(x, y, cx - 0x41, cy + 0x56, 0x2d, 0x2d) != 0) {
        /* @0x36264..78: r2 = (mode==1) ? 0x24 : 0x23; cur != 0 -> cur-1. */
        int n = (mode == 1) ? 0x24 : 0x23;

        if (cur != 0)
            n = (int)(uint8_t)(cur - 1);    /* subs/lsls/lsrs @0x36272..6 */
        m->g_10ea3d = (uint8_t)n;           /* strb @0x36278 */
        return;                             /* b 0x362e6 @0x3627a */
    }
    if (touch_in_box(x, y, cx + 0x14, cy + 0x56, 0x2d, 0x2d) != 0) {
        /* @0x362a0..b4: cur == max -> 0 (r7=0); si no cur+1 (u8). */
        if (!((mode == 1) ? cur != 0x24 : cur != 0x23))
            m->g_10ea3d = 0;                /* strb r7 (=0) @0x362b4 */
        else
            m->g_10ea3d = (uint8_t)(cur + 1); /* adds @0x362ae..b2 */
        return;
    }
    if (touch_in_box(x, y, m->scrwidth - 0x1f, 0, 0x1f, 0x1f) != 0) {
        ingamemenu_change(m, 7, 0);         /* r1 = r4 = 0 @0x362d4..d6 */
        do_play(m, 0x1c, 0);                /* r1 = r4 = 0 @0x362e0..e2 */
    }
    /* default: epilogo @0x362e6 (pop), sin efecto. */
}

static void do_set_processing_type(InGameMenu *m, int type)
{
    m->processing_type = type;
    if (m->set_processing_type)
        m->set_processing_type(type);
}

static void do_check_craft_crystal(InGameMenu *m)
{
    m->crystal_count++;
    if (m->check_craft_crystal)
        m->check_craft_crystal();
}

static int do_can_i_save(InGameMenu *m)
{
    if (m->can_i_save == NULL)
        return 0;               /* AVISO: en el original siempre valida */
    return m->can_i_save();
}

/* Cola comun 0x3b78a: changeInGameMenu((s8)*0x10e98a, 1) bl 0x2cbb0
 * @0x3b794 (r0 = ldrsb de la global, r1 = 1 @0x3b78e..90). */
static void select_change_target(InGameMenu *m)
{
    ingamemenu_change(m, (int8_t)m->g_10e98a, 1);
}

/* Rama save del confirm @0x3b6e4 (indice 6 de la tabla case_uqi
 * @0x3b69c): canISave bl 0x34614 @0x3b6e4; == 0 -> popup rojo
 * "KEY_STR_65" (0xf03300,-1,1) @0x3b6f0..3c y salida SIN tocar 0x10ede0
 * (b 0x3b7a0 @0x3b740); != 0 -> popup "tarifa servidor" (0xfff9d7,-1,4)
 * @0x3b6fc..0a + setProcessingType(5) bl 0x27c10 @0x3b710 + *(byte)
 * 0x10ede0 = 0 @0x3b77e (cola 0x3b778) y salida. */
static void select_save_key(InGameMenu *m)
{
    if (do_can_i_save(m) == 0) {            /* cmp r0,#0 @0x3b6ec */
        do_set_popup_info(m, 0, -1,         /* r0 = 0 (retval canISave) */
                          (const char *)INGAMEMENU_STR_KEY_65,
                          0xf03300, -1, 1);
        return;
    }
    do_set_popup_info(m, 0, -1,             /* movs r0,#0 @0x3b704 */
                      (const char *)INGAMEMENU_STR_SRV_FEE,
                      0xfff9d7, -1, 4);
    do_set_processing_type(m, 5);           /* movs r0,#5 @0x3b70e */
    m->g_10ede0 = 0;                        /* movs r2,#0 + strb @0x3b77a..7e */
}

/* Rama cash del confirm @0x3b716 (indice 7 de la tabla): getCashDungeon
 * PlayStruct bl 0x50d90 @0x3b716 (OMITIDA red -> hook); c = (s8)p[0]
 * ldrsb @0x3b71c; c != 0 -> popup "KEY_STR_64" (0xfff9d7,-1,4)
 * @0x3b764..74 + *(byte)0x10ede0 = 0 @0x3b77e; c == 0 -> canISave
 * @0x3b726: != 0 -> popup "tarifa servidor" (0xfff9d7,-1,4) @0x3b742..52
 * + setProcessingType(6) @0x3b758 + *(byte)0x10ede0 = c (=0) strb r6
 * @0x3b760; == 0 -> popup "KEY_STR_65" (0xf03300,-1,1) @0x3b72e..3c y
 * salida sin tocar 0x10ede0 (b 0x3b7a0 @0x3b740). */
static void select_cash_key(InGameMenu *m)
{
    const uint8_t *p;
    int c;

    p = m->get_cash_dungeon_play_struct
            ? m->get_cash_dungeon_play_struct() : NULL;
    if (p == NULL)
        return;                             /* AVISO: struct siempre valida */
    c = (int8_t)p[0];                       /* ldrsb r6,[r0,r6] @0x3b71c */
    if (c != 0) {                           /* bne 0x3b764 @0x3b724 */
        do_set_popup_info(m, 0, -1,         /* movs r0,#0 @0x3b76c */
                          (const char *)INGAMEMENU_STR_KEY_64,
                          0xfff9d7, -1, 4);
        m->g_10ede0 = 0;                    /* @0x3b77a..7e */
        return;
    }
    if (do_can_i_save(m) != 0) {            /* bne 0x3b742 @0x3b72c */
        do_set_popup_info(m, 0, -1,         /* adds r0,r6,#0 @0x3b74c
                                             * (r6 = 0 en esta rama) */
                          (const char *)INGAMEMENU_STR_SRV_FEE,
                          0xfff9d7, -1, 4);
        do_set_processing_type(m, 6);       /* movs r0,#6 @0x3b756 */
        m->g_10ede0 = (uint8_t)c;           /* strb r6 @0x3b760 */
        return;
    }
    do_set_popup_info(m, 0, -1,             /* r0 = retval canISave = 0 */
                      (const char *)INGAMEMENU_STR_KEY_65,
                      0xf03300, -1, 1);
}

/* Confirmar @0x3b68a: sel = (s8)*0x10ea3e ldrsb @0x3b690; (u8)sel > 8 ->
 * 0x3b78a directo (bhi @0x3b694..96). Si no, dispatcher
 * __gnu_thumb1_case_uqi bl 0x6e990 @0x3b698 con tabla u8 cruda en
 * ELF 0x3b69c = 05 09 0d 11 15 20 24 3d 73 (target = 0x3b69c + 2*byte;
 * capstone decodifica la tabla como lsrs/asrs/movs basura, no es codigo).
 *   0 -> 0x3b6a6 (*0x10e98a = 0)   1 -> 0x3b6ae (= 1)
 *   2 -> 0x3b6b6 (= 2)             3 -> 0x3b6be (= 4)
 *   4 -> 0x3b6c6 (= 0x16; ademas *(byte)0x10e9d1 = 2 @0x3b6d4 y
 *        checkCraftCrystal bl 0x2834c @0x3b6d6)
 *   5 -> 0x3b6dc (= 5)             6 -> 0x3b6e4 (save, ver arriba)
 *   7 -> 0x3b716 (cash, ver arriba)
 *   8 -> 0x3b782 (= 7)
 * Cada caso de escritura cae en la cola 0x3b788 (strb r2 -> *0x10e98a) y
 * luego en 0x3b78a (change final). Save/cash salen por pop sin change. */
static void select_confirm(InGameMenu *m)
{
    int sel = (int8_t)m->g_10ea3e;          /* ldrsb @0x3b690 */
    int r2;

    if ((unsigned int)(unsigned char)sel > 8u) {
        select_change_target(m);            /* b 0x3b78a @0x3b696 */
        return;
    }
    switch (sel) {
    case 0: r2 = 0; break;                  /* movs r2,#0 @0x3b6a8 */
    case 1: r2 = 1; break;                  /* @0x3b6b0 */
    case 2: r2 = 2; break;                  /* @0x3b6b8 */
    case 3: r2 = 4; break;                  /* @0x3b6c0 */
    case 5: r2 = 5; break;                  /* @0x3b6de */
    case 8: r2 = 7; break;                  /* @0x3b784 */
    case 4:                                 /* @0x3b6c6 */
        m->g_10e98a = 0x16;                 /* movs r2,#0x16 @0x3b6c8 +
                                             * strb @0x3b6cc */
        m->g_10e9d1 = 2;                    /* movs r2,#2 @0x3b6d0 +
                                             * strb @0x3b6d4 */
        do_check_craft_crystal(m);          /* bl 0x2834c @0x3b6d6 */
        select_change_target(m);            /* b 0x3b78a @0x3b6da */
        return;
    case 6:
        select_save_key(m);                 /* 0x3b6e4 */
        return;                             /* b 0x3b7a0 @0x3b740/0x3b762 */
    default:                                /* case 7 @0x3b716 */
        select_cash_key(m);
        return;
    }
    m->g_10e98a = (uint8_t)r2;              /* strb r2,[r3] @0x3b788 */
    select_change_target(m);                /* cae a 0x3b78a */
}

/* inGameMenuSelectKey @0x3b5c8 (ELF; push {r0,r1,r4,r5,r6,lr}).
 * Gate: **(0x1066f8) bKey ldrb+cmp @0x3b5d0..d6; 0 -> epilogo @0x3b7a0.
 * kc = **(0x1066f4) int @0x3b5da..e0. Arbol adds/beq/bgt @0x3b5e2..628:
 *   kc == -1 / 0x32 -> fila arriba @0x3b62a (cursor 0x10ea3e, GOT
 *     0x796f0): nv = (u8)(cur-3) strb @0x3b636; si bit7 de nv (lsls/bmi
 *     @0x3b63a..40) -> cur+6 strb @0x3b65c.
 *   kc == -2 / 0x38 -> fila abajo @0x3b642: nv = (u8)(cur+3) strb
 *     @0x3b64e; si (s8)nv > 8 @0x3b650..56 -> cur-6 strb @0x3b65c.
 *   kc == -3 / 0x34 -> col izq @0x3b660: cur == 0 -> 8 (movs @0x3b668..6c),
 *     si no cur-1 @0x3b66e; strb @0x3b686.
 *   kc == -4 / 0x36 -> col der @0x3b672: cur == 8 -> 0 (movs @0x3b67a..7e),
 *     si no cur+1 @0x3b680; strb @0x3b686.
 *   kc == -5 / 0x35 -> confirmar @0x3b68a (select_confirm).
 *   kc == -0x10     -> setGamePlayStatus(2) movs r0,#2 @0x3b79a + bl
 *     0x22850 @0x3b79c.
 *   resto           -> epilogo @0x3b7a0, sin efecto. */
void ingamemenu_select_key(InGameMenu *m)
{
    int kc, v;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* bne/beq 0x3b7a0 @0x3b5d6 */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr @0x3b5de */

    if (kc == -1 || kc == 0x32) {           /* adds #1 beq / cmp #0x32 */
        v = m->g_10ea3e;                    /* ldrb @0x3b62e */
        m->g_10ea3e = (uint8_t)(v - 3);     /* subs/lsls/lsrs/strb
                                             * @0x3b630..36 */
        if ((uint8_t)(v - 3) & 0x80)        /* lsls/bmi @0x3b63a..40 */
            m->g_10ea3e = (uint8_t)(v + 6); /* adds @0x3b638 + strb
                                             * @0x3b65c */
        return;                             /* b 0x3b7a0 @0x3b63e */
    }
    if (kc == -2 || kc == 0x38) {           /* adds #2 / cmp #0x38 */
        v = m->g_10ea3e;                    /* ldrb @0x3b646 */
        m->g_10ea3e = (uint8_t)(v + 3);     /* adds/lsls/lsrs/strb
                                             * @0x3b648..4e */
        if ((int8_t)m->g_10ea3e > 8)        /* lsls/asrs/cmp/bgt
                                             * @0x3b650..56 */
            m->g_10ea3e = (uint8_t)(v - 6); /* subs @0x3b65a + strb
                                             * @0x3b65c */
        return;                             /* b 0x3b7a0 @0x3b658 */
    }
    if (kc == -3 || kc == 0x34) {           /* adds #3 / cmp #0x34 */
        v = m->g_10ea3e;                    /* ldrb @0x3b664 */
        m->g_10ea3e = (v == 0) ? 8 : (uint8_t)(v - 1);
        return;                             /* strb @0x3b686 + b @0x3b688 */
    }
    if (kc == -4 || kc == 0x36) {           /* adds #4 / cmp #0x36 */
        v = m->g_10ea3e;                    /* ldrb @0x3b676 */
        m->g_10ea3e = (v == 8) ? 0 : (uint8_t)(v + 1);
        return;
    }
    if (kc == -0x10) {                      /* adds #0x10 beq @0x3b5f2..f6 */
        m->pending_play_status = 2;         /* movs r0,#2 @0x3b79a + bl
                                             * 0x22850 @0x3b79c */
        return;                             /* b 0x3b7a0 @0x3b798 */
    }
    if (kc == -5 || kc == 0x35) {           /* adds #5 beq / cmp #0x35 */
        select_confirm(m);                  /* b/bl 0x3b68a */
    }
    /* default: epilogo @0x3b7a0 (pop), sin efecto. */
}

/* Rama 0x12 del touch @0x3b92e (celda 7 -> r7 = 0x12 via tabla @0x3b87c):
 * (s16)*0x110a16 ldrsh @0x3b934; == 2 -> popup "KEY_STR_2052"
 * (0xfff9d7,-1,4) @0x3b93a/0x3b986..90 + *(byte)0x10ede0 = 0 @0x3b994..9a
 * y salida; si no getCashDungeonPlayStruct bl 0x50d90 @0x3b944; c =
 * (s8)p[0] @0x3b94a; c != 0 -> popup "KEY_STR_64" (0xfff9d7,-1,4)
 * @0x3b97e..90 + *(byte)0x10ede0 = 0; c == 0 -> canISave bl 0x34614
 * @0x3b950: != 0 -> changeInGameMenu(0x23, 1) @0x3b96e..72 + *(byte)
 * 0x10ede0 = 0 strb r5 @0x3b97a y salida; == 0 -> popup "KEY_STR_65"
 * (0xf03300,-1,1) @0x3b958..68 y salida SIN tocar 0x10ede0 (b 0x3ba02
 * @0x3b96c). Todas las vias de esta rama salen sin 0x3b99c. */
static void select_touch_cash(InGameMenu *m)
{
    const uint8_t *p;
    int c;

    if ((int16_t)m->g_110a16 == 2) {        /* ldrsh+cmp @0x3b934..38 */
        do_set_popup_info(m, 0, -1,         /* movs r0,#0 @0x3b98a */
                          (const char *)INGAMEMENU_STR_KEY_2052,
                          0xfff9d7, -1, 4);
        m->g_10ede0 = 0;                    /* @0x3b994..9a */
        return;                             /* b 0x3ba02 @0x3b99c... via
                                             * 0x3b99a -> 0x3b9fa -> pop */
    }
    p = m->get_cash_dungeon_play_struct
            ? m->get_cash_dungeon_play_struct() : NULL;
    if (p == NULL)
        return;                             /* AVISO: struct siempre valida */
    c = (int8_t)p[0];                       /* ldrsb r5,[r0,r5] @0x3b94a */
    if (c != 0) {                           /* bne 0x3b97e @0x3b94e */
        do_set_popup_info(m, 0, -1,         /* movs r0,#0 @0x3b98a */
                          (const char *)INGAMEMENU_STR_KEY_64,
                          0xfff9d7, -1, 4);
        m->g_10ede0 = 0;                    /* @0x3b994..9a */
        return;
    }
    if (do_can_i_save(m) != 0) {            /* bne 0x3b96e @0x3b956 */
        ingamemenu_change(m, 0x23, 1);      /* movs r0,#0x23 @0x3b96e..70 */
        m->g_10ede0 = 0;                    /* strb r5(0) @0x3b97a */
        return;                             /* b 0x3ba02 @0x3b97c */
    }
    do_set_popup_info(m, 0, -1,             /* r0 = retval canISave = 0 */
                      (const char *)INGAMEMENU_STR_KEY_65,
                      0xf03300, -1, 1);
}

/* inGameMenuSelectTouch @0x3b7dc (ELF; push {r4,r5,r6,r7,lr}; sub
 * sp,#0x24). t = getTouchEvent bl 0x22e24 @0x3b7e0; readyTouchPress bl
 * 0x22d60 @0x3b7ea -> (t[0x10] != 0); != 0 -> epilogo @0x3ba02 (bne
 * @0x3b7f0..f2). CX = *(int*)0x1ec188 (GOT 0x79210, [sp+0xc] = CX-0x76
 * @0x3b7fc..800), CY = *(int*)0x1ec184 (GOT 0x79214, [sp+0x10] = CY-0x50
 * @0x3b806..0a). r7 = 0xff @0x3b7f6.
 * Loop de 9 celdas r6 = 0..8 @0x3b80c..6c: col = r6 % 3 (blx 0x6ea94 =
 * idivmod, resto en r1 @0x3b81e..28), fila = r6 / 3 (blx 0x6e9b8 =
 * idiv, cociente en r0 @0x3b836..40); caja isTouchInBox @0x22fac
 * bl @0x3b854: (CX-0x76 + 0x6e*col - 0x23 @0x3b82e..30, CY-0x50 +
 * 0x46*fila - 0x19 @0x3b848..4e, 0x5a, 0x46); hit -> *(byte)0x10ea3e = r6
 * @0x3b862 y r7 = r6 @0x3b85e.
 * Sin hit (0x3b8a6: (s8)r7+1 == 0 solo con r7 = 0xff) -> 0x3b9a8:
 *   caja 1 @0x3b9a8: (0, SCRHEIGHT-0x23, 0x9b, 0x23) con
 *     SCRHEIGHT = *(int*)0x1ec18c (GOT 0x79200 @0x3b9a8..b8); hit ->
 *     setGamePlayStatus(4) bl 0x22850 @0x3b9c8 + changeInGameMenu(0x22,1)
 *     @0x3b9cc..d0.
 *   caja 2 @0x3b9d6: (SCRWIDTH-0x28 @0x3b9d6..e4, SCRHEIGHT-0x23 (r3 se
 *     arrastra del calculo de la caja 1; isTouchInBox preserva r1/r3,
 *     verificado @0x22fac..d2), 0x28, 0x28); hit -> setGamePlayStatus(2)
 *     @0x3b9f0 + *(byte)0x10edf1 = 2 (GOT 0x7925c) strb @0x3b9fa.
 * Con hit -> dispatcher case_uqi bl 0x6e990 @0x3b878 con r3 = r7 (adds
 * @0x3b870) y tabla u8 cruda en ELF 0x3b87c = c1 c1 c1 05 07 c1 0f 11 13:
 *   0,1,2,5 -> 0x3b9fe (r7 = r3 = indice de celda)
 *   3 -> 0x3b886 (r3 = 4)
 *   4 -> 0x3b88a (*(byte)0x10e9d1 = 2 @0x3b890 + checkCraftCrystal bl
 *        0x2834c @0x3b892; r3 = 0x16 @0x3b896)
 *   6 -> 0x3b89a (r3 = 0x21)   7 -> 0x3b89e (r3 = 0x12)
 *   8 -> 0x3b8a2 (r3 = 7)
 * 0x3b9fe (adds r7,r3,#0; b 0x3b8ac) reentrena en el bloque comun:
 *   0x3b8ac: *(byte)0x10e98a = r7 strb @0x3b8b0; (s8)r7:
 *     0x12 -> rama 0x12 (select_touch_cash, sale sin 0x3b99c);
 *     0x21 -> rama 0x21 @0x3b8c4: canISave bl 0x34614 @0x3b8c4; != 0 ->
 *       0x3b99c con r7 = 0x21; == 0 -> popup "KEY_STR_2029"
 *       (0xfff9d7,-1,1) @0x3b8cc..dc + *(byte)0x10e988 = 1 strb r5
 *       @0x3b8e8 + *(byte)0x7cdb8 = (byte)*0x106758 @0x3b8ea..f2 +
 *       *(byte)0x7cdb9 = *(byte)0x10ea41 @0x3b8f4..fe, r7 = 0x22 (movs
 *       @0x3b8e4: el change final usa 0x22, no 0x21) -> 0x3b99c;
 *     0x0e -> rama 0xe @0x3b902 (no alcanzable desde la tabla: ningun
 *       byte produce 0xe; se porta 1:1): canISave; == 0 -> popup
 *       "KEY_STR_65" (0xf03300,-1,1) @0x3b960..68 y salida SIN 0x10ede0;
 *       != 0 -> popup "tarifa servidor" (0xfff9d7,-1,4) @0x3b91c..22 +
 *       setProcessingType(5) bl 0x27c10 @0x3b928 + *(byte)0x10ede0 = 0
 *       @0x3b994..9a y salida;
 *     default -> 0x3b99c.
 *   0x3b99c: setGamePlayStatus(4) movs r0,#4 @0x3b99c + bl 0x22850
 *   @0x3b9a0 + changeInGameMenu((s8)r7, 1) @0x3b9a4..d0. */
void ingamemenu_select_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, cx, cy, c, hit, r7;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x3b80c */
    y = (int)((const uint32_t *)t)[1];      /* ldr r2,[r5,#4] @0x3b80e */
    if (t[0x10] != 0)
        return;                             /* readyTouchPress @0x3b7ea..f2 */

    cx = m->screen_a - 0x76;                /* subs #0x76 @0x3b7fe */
    cy = m->screen_b - 0x50;                /* subs #0x50 @0x3b808 */
    hit = -1;                               /* movs r7,#0xff @0x3b7f6 */
    for (c = 0; c <= 8; c++) {              /* loop r6 @0x3b80c..6c */
        int col = c % 3;                    /* idivmod r1 @0x3b81e..28 */
        int row = c / 3;                    /* idiv r0 @0x3b836..40 */

        if (touch_in_box(x, y,
                         cx + 0x6e * col - 0x23,
                         cy + 0x46 * row - 0x19,
                         0x5a, 0x46) != 0) {    /* bl 0x22fac @0x3b854 */
            m->g_10ea3e = (uint8_t)c;       /* strb r6 @0x3b862 */
            hit = c;                        /* adds r7,r6,#0 @0x3b85e */
        }
    }

    if ((unsigned int)(unsigned char)hit > 8u) {    /* bhi @0x3b874..76 */
        if ((int8_t)hit != -1)
            return;                         /* 0x3b8a6: imposible en el
                                             * original (r7 = 0xff o hit) */
        if (touch_in_box(x, y, 0, m->scrheight - 0x23, 0x9b, 0x23) != 0) {
            m->pending_play_status = 4;     /* movs r0,#4 @0x3b9c6 + bl
                                             * 0x22850 @0x3b9c8 */
            ingamemenu_change(m, 0x22, 1);  /* movs r0,#0x22 @0x3b9cc */
            return;                         /* b 0x3ba02 @0x3b9d4 */
        }
        if (touch_in_box(x, y, m->scrwidth - 0x28, m->scrheight - 0x23,
                         0x28, 0x28) != 0) {
            m->pending_play_status = 2;     /* movs r0,#2 @0x3b9ee + bl
                                             * 0x22850 @0x3b9f0 */
            m->g_10edf1 = 2;                /* movs r2,#2 @0x3b9f6 + strb
                                             * @0x3b9fa (GOT 0x7925c) */
        }
        return;                             /* 0x3ba02 */
    }

    switch (hit) {
    case 0: case 1: case 2: case 5:
        r7 = hit; break;                    /* 0x3b9fe: adds r7,r3,#0 */
    case 3:
        r7 = 4; break;                      /* movs r3,#4 @0x3b886 */
    case 4:
        m->g_10e9d1 = 2;                    /* strb r2(2) @0x3b890 */
        do_check_craft_crystal(m);          /* bl 0x2834c @0x3b892 */
        r7 = 0x16; break;                   /* movs r3,#0x16 @0x3b896 */
    case 6:
        r7 = 0x21; break;                   /* movs r3,#0x21 @0x3b89a */
    case 7:
        r7 = 0x12; break;                   /* movs r3,#0x12 @0x3b89e */
    default:
        r7 = 7; break;                      /* movs r3,#7 @0x3b8a2 */
    }
    m->g_10e98a = (uint8_t)r7;              /* strb r7 @0x3b8b0 */

    if ((int8_t)r7 == 0x12) {               /* beq 0x3b92e @0x3b8b8 */
        select_touch_cash(m);
        return;                             /* todas sus vias salen */
    }
    if ((int8_t)r7 == 0x21) {               /* beq 0x3b8c4 @0x3b8bc */
        if (do_can_i_save(m) == 0) {        /* cmp r0,#0 @0x3b8c8 */
            do_set_popup_info(m, 0, -1,     /* r0 = retval canISave = 0 */
                              (const char *)INGAMEMENU_STR_KEY_2029,
                              0xfff9d7, -1, 1);
            m->s2_10e988_0 = 1;             /* strb r5(1) @0x3b8e8 */
            m->g_7cdb8 = (uint8_t)m->g_106758;  /* ldr r2,[r2]+strb
                                                 * @0x3b8ea..f2 */
            m->g_7cdb9 = m->in_game_status; /* ldrb+strb @0x3b8f4..fe */
            r7 = 0x22;                      /* movs r7,#0x22 @0x3b8e4 */
        }
    } else if ((int8_t)r7 == 0x0e) {        /* beq 0x3b902 @0x3b8c0 */
        if (do_can_i_save(m) == 0) {        /* bl 0x34614 @0x3b902 */
            do_set_popup_info(m, 0, -1,
                              (const char *)INGAMEMENU_STR_KEY_65,
                              0xf03300, -1, 1);     /* @0x3b960..68 */
            return;                         /* b 0x3ba02 @0x3b96c */
        }
        do_set_popup_info(m, 0, -1,         /* movs r0,#0 @0x3b91c */
                          (const char *)INGAMEMENU_STR_SRV_FEE,
                          0xfff9d7, -1, 4);
        do_set_processing_type(m, 5);       /* movs r0,#5 @0x3b926 + bl
                                             * 0x27c10 @0x3b928 */
        m->g_10ede0 = 0;                    /* @0x3b994..9a */
        return;                             /* b 0x3ba02 @0x3b99c */
    }
    /* 0x3b99c: setGamePlayStatus(4) + changeInGameMenu((s8)r7, 1). */
    m->pending_play_status = 4;             /* movs r0,#4 @0x3b99c + bl
                                             * 0x22850 @0x3b9a0 */
    ingamemenu_change(m, (int8_t)r7, 1);    /* movs r1,#1 @0x3b9ce + bl
                                             * 0x2cbb0 @0x3b9d0 */
}

void ingamemenu_lostmemory_key(InGameMenu *m)
{
    int kc, cur;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* @0x3d0a6-aa */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr @0x3d0ae */

    if (kc == -1 || kc == 0x32) {           /* adds #1 beq / cmp 0x32 */
        cur = m->g_10ea3d;                  /* ldrb @0x3d0f8 */
        if ((int8_t)cur > 0)                /* lsls/cmp/bgt @0x3d0fa-00 */
            m->g_10ea3d = (uint8_t)(cur - 1);   /* subs @0x3d0fc + strb
                                                 * @0x3d138 */
        return;                             /* b 0x3d190 @0x3d102 */
    }
    if (kc == -2 || kc == 0x38) {           /* adds #2 / cmp 0x38 */
        cur = m->g_10ea3d;                  /* ldrb @0x3d108 */
        if ((int8_t)cur <= 0x1c)            /* lsls/asrs/cmp/ble
                                             * @0x3d10a-12 */
            m->g_10ea3d = (uint8_t)(cur + 1);   /* adds @0x3d10e + strb
                                                 * @0x3d138 */
        return;                             /* b 0x3d190 @0x3d114 */
    }
    if (kc == -3 || kc == 0x34) {           /* adds #3 / cmp 0x34 */
        cur = m->g_10ea3d;                  /* ldrb @0x3d11a */
        if ((int8_t)cur > 5)                /* lsls/asrs/cmp/bgt
                                             * @0x3d11c-24 */
            m->g_10ea3d = (uint8_t)(cur - 6);   /* subs @0x3d120 + strb
                                                 * @0x3d138 */
        return;                             /* b 0x3d190 @0x3d126 */
    }
    if (kc == -4 || kc == 0x36) {           /* adds #4 / cmp 0x36 */
        cur = m->g_10ea3d;                  /* ldrb @0x3d12c */
        if ((int8_t)cur <= 0x17)            /* lsls/asrs/cmp/bgt
                                             * @0x3d12e-34 */
            m->g_10ea3d = (uint8_t)(cur + 6);   /* adds @0x3d136 + strb
                                                 * @0x3d138 */
        return;                             /* b 0x3d190 @0x3d13a */
    }
    if (kc == -0x10) {                      /* adds #0x10 beq @0x3d0c2-6 */
        m->pending_play_status = 2;         /* movs r0,#2 @0x3d182 + bl
                                             * 0x22850 @0x3d184 */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x3d188 + bl
                                             * 0x58a20 @0x3d18c */
        return;                             /* b/ cae 0x3d190 */
    }
    if (kc != -5 && kc != 0x35)
        return;                             /* epilogo @0x3d190 */

    /* Confirmar @0x3d13c: popup condicionado a la tabla 0x110c50. */
    cur = (int8_t)m->g_10ea3d;              /* ldrb+lsls/asrs @0x3d144-48 */
    if (m->g_110c50 == NULL)
        return;                             /* AVISO: tabla .bss inyectada */
    if (m->g_110c50[cur] != 1)              /* ldrb [r2,r3] @0x3d14a +
                                             * cmp #1/bne @0x3d14c-4e */
        return;
    do_set_popup_info(m,                    /* bl 0x2b334 @0x3d17a */
                      (int)(INGAMEMENU_STR_LM_TITLE + 0x29 * cur),
                                          /* muls r0,r3,#0x29 @0x3d152-54 +
                                           * adds r0,r0,r2 @0x3d158 */
                      -1,                 /* rsbs r3,r3,#0 @0x3d16a-c */
                      (const char *)(uintptr_t)(INGAMEMENU_STR_LM_DESC +
                                                433 * cur),
                                          /* 433 = ((3cur<<3 + 3cur)<<4) +
                                           * cur @0x3d15a-64 + adds
                                           * @0x3d16e */
                      0xfff9d7, -1, 0x17);
    do_play(m, 0x1b, 0);                    /* movs r0,#0x1b @0x3d17e + bl
                                             * 0x58a20 @0x3d18c */
}

void ingamemenu_lostmemory_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, cur, i;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r4] @0x3d1d4 */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r4,#4] @0x3d1d6 */
    if (t[0x10] != 0)
        return;                             /* readyTouchPress @0x3d1ca-d0 */
    cur = m->g_10ea3d;                      /* ldrb [r5] @0x3d1c4 (+ str
                                             * [sp,#0xc] @0x3d1c8) */

    if (touch_in_box(x, y, 0x0a, 0x10a, 0x28, 0x28) != 0) {
                                            /* bl 0x22fac @0x3d1e2 */
        if ((int8_t)cur > 5)                /* lsls/asrs/cmp/bgt
                                             * @0x3d1ee-f4 */
            m->g_10ea3d = (uint8_t)(cur - 6);   /* subs @0x3d1f0 + strb
                                                 * @0x3d21a */
        return;                             /* b 0x3d2a6 @0x3d1f6 */
    }
    if (touch_in_box(x, y, 0xd7, 0x10a, 0x28, 0x28) != 0) {
                                            /* bl 0x22fac @0x3d206 */
        if ((int8_t)cur <= 0x17)            /* lsls/asrs/cmp/bgt
                                             * @0x3d212-16 */
            m->g_10ea3d = (uint8_t)(cur + 6);   /* adds @0x3d218 + strb
                                                 * @0x3d21a */
        return;                             /* b 0x3d2a6 @0x3d21c */
    }
    for (i = 0; i < 6; i++) {               /* r5 @0x3d220..6e; r6 = y
                                             * empieza 0x36 @0x3d21e y suma
                                             * 0x25 @0x3d26a */
        if (touch_in_box(x, y, 0x14, 0x36 + 0x25 * i, 0xdc, 0x21) != 0) {
                                            /* bl 0x22fac @0x3d232 */
            m->g_10ea3e = (uint8_t)i;       /* strb r5,[r3] @0x3d242
                                             * (**0x796f0 -> 0x10ea3e) */
            m->g_10ea3d = (uint8_t)(i + 6 * ((int8_t)cur / 6));
                                            /* idiv blx 0x6e9b8 @0x3d24a
                                             * (r1 = 6 @0x3d23c) + lsls/asrs
                                             * @0x3d24e-52 + muls @0x3d254 +
                                             * adds @0x3d256 + strb [r7]
                                             * @0x3d258 */
            do_play(m, 0x1b, 0);            /* movs r0,#0x1b @0x3d25a + bl
                                             * 0x58a20 @0x3d25e */
            return;                         /* b 0x3d2a6 @0x3d262 */
        }
    }
    if (touch_in_box(x, y, m->g_1d6424 - 0x28, 0, 0x28, 0x28) != 0) {
                                            /* r2 = *(int*)0x1ec190 - 0x28
                                             * (ldr @0x3d27a + subs @0x3d282);
                                             * r3 = r7 = 0 @0x3d272/84 */
        m->pending_play_status = 2;         /* movs r0,#2 @0x3d28e + bl
                                             * 0x22850 @0x3d290 */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x3d294 +
                                             * adds r1,r7,#0(=0) @0x3d296 +
                                             * bl 0x58a20 @0x3d298 */
        m->g_10edf1 = 2;                    /* movs r2,#2 @0x3d29e + strb
                                             * @0x3d2a4 (GOT 0x7925c ->
                                             * 0x10edf1) */
    }
}

/* pressTouchKeyEvent @0x22f88 (Ghidra 0x32f88): flag *(GOT 0x79248) ->
 * 0x1066b4 (ldrb/cmp/bne @0x22f8e-92); si era 0: *flag = 1 (movs/strb
 * @0x22f94-96) y *(int*)*(GOT 0x7925c -> 0x10edf1) = key (str r0,[r3]
 * @0x22f9e; store de 32 bits: el byte bajo solapa con g_10edf1). */
static void do_press_touch_key(InGameMenu *m, int key)
{
    if (m->g_1066b4 != 0)
        return;                             /* bne 0x22fa0 @0x22f92 */
    m->g_1066b4 = 1;                        /* movs r2,#1 + strb @0x22f94-96 */
    m->touch_key_word = key;                /* str r0,[r3] @0x22f9e */
    m->g_10edf1 = (uint8_t)key;             /* solape little-endian del store */
}

/* setPopupNextStepType @0x277d8 (Ghidra 0x377d8): *(byte)*(GOT
 * 0x277de+0x51dfa = 0x795d8 -> 0x10eb0c) = type (strb r0,[r3] @0x277de;
 * solo se usa r0: r1/r2/r3 en las llamadas de 0x34648 son basura de
 * registro, no argumentos). */
static void do_set_popup_next_step_type(InGameMenu *m, int type)
{
    m->g_10eb0c = (uint8_t)type;
}

/* inGameMenuSetSystemKey @ELF 0x34648..0x34754 (Ghidra 0x44648).
 * sel = getSelectIndex bl 0x28d80 @0x3464a (**GOT 0x79650 -> 0x10ea98);
 * r4 = GOT base (0x4585c+pc(0x34658) = 0x79eb4). Gate bKey **0x1066f8
 * (offset 0xfffff3a0) @0x34656-5e + kc **0x1066f4 (0xfffff3a4)
 * @0x34660-64.
 *   -1/0x32 -> @0x34692: setSelectIndex((sel==0)?3:sel-1) bl 0x28d70
 *     @0x346a4; sin play (b 0x34752 @0x346a8).
 *   -2/0x38 -> @0x3469c: setSelectIndex((sel==3)?0:sel+1) @0x346a4.
 *   -0x10/0x30 -> @0x3473a: change(0x1c,0) bl 0x2cbb0 @0x3473e (el caso
 *     0x1c con init=0 copia 0x10e98a a 0x10ea3e @0x2cc32 y pone
 *     popup_type=0) + a3e = 8 (movs r2,#8 @0x34744 + strb @0x3474a,
 *     **GOT 0x796f0 -> 0x10ea3e, DESPUES del change) + play(0x1c,0)
 *     (movs r0,#0x1c @0x34746 + movs r1,#0 @0x3474c + bl 0x58a20
 *     @0x3474e).
 *   -5/0x35 -> @0x346aa: si (u32)sel > 3 (cmp/bhi @0x346ac) -> solo
 *     play(0x1b,0) @0x3474e via 0x34736-4c; si no, salto por tabla
 *     case_uqi bl 0x6e990 @0x346b0, tabla @0x346b4 = bytes crudos
 *     02 28 2a 2f (target = 0x346b4 + 2*byte):
 *       0 -> 0x346b8: canISave bl 0x34614 @0x346b8 (r6 = retval @0x346be).
 *         != 0 (cmp/beq @0x346c2-4): popup(0,-1,0x76102 "KEY_STR_1898",
 *         0xfff9d7,-1,4) bl 0x2b334 @0x346d6 (r2 = 0x41a32+pc(0x346d0)
 *         @0x346cc; r3=4 @0x346c8; sp[4]=4 @0x346ca; sp[0]=-1 r5
 *         @0x346d4) + ede0 = 0 (movs r2,#0 @0x346dc + strb @0x346e2,
 *         **GOT 0x79238) + setPopupNextStepType(1) (movs r0,#1 @0x346de +
 *         bl 0x277d8 @0x34732) + play(0x1b,0) @0x3474e (via 0x34736-4c).
 *         == 0: play(0x1b,r6) bl 0x58a20 @0x346ea (adds r1,r6,#0
 *         @0x346e6; r6 = 0 en esta via) + popup(0,-1,0x75b76
 *         "KEY_STR_2002",0xf03300,-1,1) bl 0x2b334 @0x346fe (r2 =
 *         0x4147e+pc(0x346f8) @0x346f4; r3=0xf03300 @0x346fa; sp[0]=-1;
 *         sp[4]=1 @0x346f2) + play(0x1b,0) SEGUNDO @0x3474e (doble play).
 *       1 -> 0x34704: change(9,0) bl 0x2cbb0 @0x3470c (movs r0,#9
 *         @0x34704 + movs r1,#0 @0x3470a; b 0x34736 @0x34710) + play.
 *       2 -> 0x34708: change(0xa,0) (movs r0,#0xa @0x34708) + play.
 *       3 -> 0x34712: popup(0,-1,0x7610f "KEY_STR_1899",0xfff9d7,-1,4) bl
 *         0x2b334 @0x34724 (r2 = 0x419f1+pc(0x3471e) @0x3471a; sp[0]=-1
 *         @0x34722; sp[4]=4 @0x3471c) + ede0 = 0 (movs r2,#0 @0x3472a +
 *         strb @0x34730) + setPopupNextStepType(3) (movs r0,#3 @0x3472c +
 *         bl 0x277d8 @0x34732) + play(0x1b,0) @0x3474e.
 *   resto -> epilogo @0x34752 (pop {r0,r1,r4-r6,pc}), sin efecto. */
void ingamemenu_setsystem_key(InGameMenu *m)
{
    int kc, sel;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* bne/beq 0x34752 @0x3465c */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x34664 */
    sel = m->select_index;                  /* bl 0x28d80 @0x3464a */

    if (kc == -1 || kc == 0x32) {           /* adds #1 beq / cmp 0x32 */
        set_select_index(m, (sel == 0) ? 3 : sel - 1);
                                            /* movs r0,#3 @0x34692 / subs
                                             * @0x34698 + bl 0x28d70
                                             * @0x346a4 */
        return;                             /* b 0x34752 @0x346a8 */
    }
    if (kc == -2 || kc == 0x38) {           /* adds #2 / cmp 0x38 */
        set_select_index(m, (sel == 3) ? 0 : sel + 1);
                                            /* movs r0,#0 @0x3469c / adds
                                             * @0x346a2 + bl 0x28d70 */
        return;
    }
    if (kc == -0x10 || kc == 0x30) {        /* adds #0x10 / cmp 0x30 */
        ingamemenu_change(m, 0x1c, 0);      /* movs r0,#0x1c @0x3473a +
                                             * movs r1,#0 @0x3473c + bl
                                             * 0x2cbb0 @0x3473e */
        m->g_10ea3e = 8;                    /* movs r2,#8 @0x34744 + strb
                                             * @0x3474a (**0x796f0) */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x34746 +
                                             * movs r1,#0 @0x3474c + bl
                                             * 0x58a20 @0x3474e */
        return;
    }
    if (kc != -5 && kc != 0x35)
        return;                             /* epilogo @0x34752 */

    if ((unsigned)sel > 3u) {               /* cmp r2,#3 bhi @0x346ac */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x34736 +
                                             * movs r1,#0 @0x3474c + bl
                                             * 0x58a20 @0x3474e */
        return;
    }
    switch (sel) {                          /* bl 0x6e990 @0x346b0, tabla
                                             * @0x346b4 = 02 28 2a 2f */
    case 0: {                               /* -> 0x346b8 */
        int cs = do_can_i_save(m);          /* bl 0x34614 @0x346b8 + adds
                                             * r6,r0,#0 @0x346be */
        if (cs != 0) {                      /* cmp r0,#0 beq @0x346c2-4 */
            do_set_popup_info(m, 0, -1,
                              (const char *)INGAMEMENU_STR_KEY_1898,
                              0xfff9d7, -1, 4);
                                            /* bl 0x2b334 @0x346d6 */
            m->g_10ede0 = 0;                /* movs r2,#0 @0x346dc + strb
                                             * @0x346e2 (**0x79238) */
            do_set_popup_next_step_type(m, 1);
                                            /* movs r0,#1 @0x346de + bl
                                             * 0x277d8 @0x34732 */
        } else {
            do_play(m, 0x1b, cs);           /* adds r1,r6,#0 @0x346e6 +
                                             * movs r0,#0x1b @0x346e8 + bl
                                             * 0x58a20 @0x346ea */
            do_set_popup_info(m, 0, -1,
                              (const char *)INGAMEMENU_STR_KEY_2002,
                              0xf03300, -1, 1);
                                            /* bl 0x2b334 @0x346fe */
        }
        do_play(m, 0x1b, 0);                /* 0x34736-4c: bl 0x58a20
                                             * @0x3474e (SEGUNDO play en la
                                             * via canISave == 0) */
        return;
    }
    case 1:                                 /* -> 0x34704 */
        ingamemenu_change(m, 9, 0);         /* movs r0,#9 @0x34704 + movs
                                             * r1,#0 @0x3470a + bl 0x2cbb0
                                             * @0x3470c */
        break;                              /* b 0x34736 @0x34710 */
    case 2:                                 /* -> 0x34708 */
        ingamemenu_change(m, 0xa, 0);       /* movs r0,#0xa @0x34708 + bl
                                             * 0x2cbb0 @0x3470c */
        break;
    case 3:                                 /* -> 0x34712 */
        do_set_popup_info(m, 0, -1,
                          (const char *)INGAMEMENU_STR_KEY_1899,
                          0xfff9d7, -1, 4);
                                            /* bl 0x2b334 @0x34724 */
        m->g_10ede0 = 0;                    /* movs r2,#0 @0x3472a + strb
                                             * @0x34730 */
        do_set_popup_next_step_type(m, 3);  /* movs r0,#3 @0x3472c + bl
                                             * 0x277d8 @0x34732 */
        break;
    }
    do_play(m, 0x1b, 0);                    /* movs r0,#0x1b @0x34736 +
                                             * movs r1,#0 @0x3474c + bl
                                             * 0x58a20 @0x3474e */
}

/* inGameMenuSetSystemTouch @ELF 0x3459c..0x34610 (Ghidra 0x4459c).
 * t = getTouchEvent bl 0x22e24 @0x345a0 (r5); btn = getButtonUIInfo bl
 * 0x28d64 @0x345a6 (**GOT 0x7964C -> 0x10ea9c = m_stUIButtonArea); r7 =
 * btn[0x10]+8 = btn[4]+8 @0x345aa-ae ([sp,#0xc] @0x345b0); readyTouchPress
 * bl 0x22d60 @0x345b2 (t[0x10] != 0) -> epilogo @0x3460c.
 * Loop r6 = 0..3 @0x345ba-e8: isTouchInBox(t0, t4, x = btn[0xc] = btn[3]
 * (ldr r2,[r4,#0xc] @0x345ca), y = r7 + btn[0x20]*i = btn[4]+8+btn[8]*i
 * @0x345bc-c4, w = btn[0] @0x345c6->sp, h = btn[1] @0x345ce->sp+4) bl
 * 0x22fac @0x345d2; hit -> setSelectIndex(i) bl 0x28d70 @0x345dc (adds
 * r0,r6,#0 @0x345da) + pressTouchKeyEvent(-5) (movs r0,#5 @0x345e0 +
 * rsbs @0x34606 + bl 0x22f88 @0x34608); el touch NO llama a play.
 * Cierre @0x345ea-fa: r3 heredado de la ultima iteracion (i=3): y =
 * btn[4]+8+3*btn[8]; x = *0x1ec190-0x1f (GOT 0x44c04+pc(0x345f4)=0x791F8);
 * w = h = 0x1f @0x345ee/f6-f8; hit -> pressTouchKeyEvent(-0x10) (movs
 * r0,#0x10 @0x34604 + rsbs @0x34606 + bl 0x22f88 @0x34608). */
void ingamemenu_setsystem_touch(InGameMenu *m)
{
    const uint8_t *t;
    const int *btn;
    int x, y, i;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x345c0 */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x345c8 */
    btn = ingamemenu_get_button_ui_info(m); /* bl 0x28d64 @0x345a6 */
    if (t[0x10] != 0)
        return;                             /* readyTouchPress @0x345b2-b8 */
    for (i = 0; i < 4; i++) {               /* r6 @0x345ba-e8 */
        if (touch_in_box(x, y,
                         btn[3],
                         btn[4] + 8 + btn[8] * i,
                         btn[0], btn[1]) != 0) {
                                            /* bl 0x22fac @0x345d2 */
            set_select_index(m, i);         /* adds r0,r6,#0 @0x345da + bl
                                             * 0x28d70 @0x345dc */
            do_press_touch_key(m, -5);      /* movs r0,#5 @0x345e0 + rsbs
                                             * @0x34606 + bl 0x22f88
                                             * @0x34608 */
            return;                         /* b 0x3460c @0x345e2 */
        }
    }
    if (touch_in_box(x, y,
                     m->scrwidth - 0x1f,
                     btn[4] + 8 + 3 * btn[8],
                     0x1f, 0x1f) != 0) {
                                            /* bl 0x22fac @0x345fc */
        do_press_touch_key(m, -0x10);       /* movs r0,#0x10 @0x34604 +
                                             * rsbs @0x34606 + bl 0x22f88
                                             * @0x34608 */
    }
}

/* setLoadType @0x22884: store de estado en el modulo boot del original;
 * aqui via hook inyectable con registro local para el golden. */
static void do_set_load_type(InGameMenu *m, int type)
{
    m->load_type = type;
    if (m->set_load_type)
        m->set_load_type(type);
}

/* inGameMenuLoadGameKey @ELF 0x2b580..0x2b642 (Ghidra 0x3b580).
 * r4 = GOT base (0x4e92a + pc(0x2b58a) = 0x79eb4). Gate bKey **0x1066f8
 * (0xfffff3a0) ldrb @0x2b58a + beq @0x2b58e; kc = **0x1066f4
 * (0xfffff3a4) ldr @0x2b594. Dispatch (arbol adds/beq @0x2b596..0x2b5c0):
 *   -1/0x32 -> @0x2b5c2: cur = *0x10edf1 (ldrb @0x2b5c6); *cursor =
 *     (cur == 0) ? 2 : (u8)(cur - 1) (strb @0x2b5e8); SIN play
 *     (b 0x2b642 @0x2b5ea).
 *   -2/0x38 -> @0x2b5d4: *cursor = (cur == 2) ? 0 : (u8)(cur + 1)
 *     (strb @0x2b5e8); SIN play.
 *   -0x10/0x30 -> @0x2b62c: setGameStatusGameMenu(7) bl 0x29eac @0x2b62e
 *     + *0x10edf1 = 1 (movs r2,#1 @0x2b634 + strb @0x2b63a) + play(0x1c,0)
 *     (movs r0,#0x1c @0x2b636 + movs r1,#0 @0x2b63c + bl 0x58a20
 *     @0x2b63e).
 *   -5/0x35 -> @0x2b5ec: *0x110a20 = (u8)cur (strb @0x2b5f6; slot
 *     **0x7927c, GOT 0xfffff3c8); r1 = *(s16*)(*0x79278 + (s8)cur*2)
 *     (lsls #0x18 @0x2b5fa + asrs #0x17 @0x2b5fc + ldrsh @0x2b600;
 *     **0x79278 -> 0x110a22); r1 == -1 (adds r2,r1,#1 beq @0x2b602-4):
 *     popup(0,-1, 0x75ca1, 0xf03300,-1,4) bl 0x2b334 @0x2b614 (r2 =
 *     0x4a691 + pc(0x2b610) @0x2b60c; r3 = 0xf03300 @0x2b60e; sp[4] = 4
 *     @0x2b60a; sp[0] = r1 = -1 @0x2b612) + *0x10ede0 = 0 (movs r2,#0
 *     @0x2b61a + strb @0x2b61e, **0x79238) + play(0x1b,0) @0x2b628-3e;
 *     r1 != -1: setLoadType(2) bl 0x22884 @0x2b624 + play(0x1b,0)
 *     @0x2b628-3e.
 *   resto -> epilogo @0x2b642, sin efecto. */
void ingamemenu_loadgame_key(InGameMenu *m)
{
    int kc, cur;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* ldrb/beq @0x2b58a-8e */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x2b594 */
    cur = m->g_10edf1;                      /* ldrb @0x2b5c6/da (0..255) */

    if (kc == -1 || kc == 0x32) {           /* adds #1 beq / cmp 0x32 */
        m->g_10edf1 = (uint8_t)((cur == 0) ? 2 : cur - 1);
                                            /* strb @0x2b5e8 */
        return;                             /* b 0x2b642 @0x2b5ea */
    }
    if (kc == -2 || kc == 0x38) {           /* adds #2 / cmp 0x38 */
        m->g_10edf1 = (uint8_t)((cur == 2) ? 0 : cur + 1);
                                            /* strb @0x2b5e8 */
        return;
    }
    if (kc == -0x10 || kc == 0x30) {        /* adds #0x10 / cmp 0x30 */
        m->pending_game_menu_status = 7;    /* movs r0,#7 @0x2b62c + bl
                                             * 0x29eac @0x2b62e */
        m->g_10edf1 = 1;                    /* movs r2,#1 @0x2b634 + strb
                                             * @0x2b63a */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x2b636 +
                                             * movs r1,#0 @0x2b63c + bl
                                             * 0x58a20 @0x2b63e */
        return;
    }
    if (kc != -5 && kc != 0x35)
        return;                             /* epilogo @0x2b642 */

    if (m->g_110a22 == NULL)
        return;                             /* AVISO: slot siempre valido */
    m->g_110a20 = (uint8_t)cur;             /* strb @0x2b5f6 (**0x7927c) */
    if (m->g_110a22[(int8_t)cur] == -1) {   /* ldrsh @0x2b600 + adds/beq
                                             * @0x2b602-04 */
        do_set_popup_info(m, 0, -1,
                          (const char *)INGAMEMENU_STR_LG_NODATA,
                          0xf03300, -1, 4); /* bl 0x2b334 @0x2b614 */
        m->g_10ede0 = 0;                    /* movs r2,#0 @0x2b61a + strb
                                             * @0x2b61e (**0x79238) */
    } else {
        do_set_load_type(m, 2);             /* movs r0,#2 @0x2b622 + bl
                                             * 0x22884 @0x2b624 */
    }
    do_play(m, 0x1b, 0);                    /* movs r0,#0x1b @0x2b628 +
                                             * movs r1,#0 @0x2b63c + bl
                                             * 0x58a20 @0x2b63e */
}

/* inGameMenuLoadGameTouch @ELF 0x2b39c..0x2b466 (Ghidra 0x3b39c).
 * t = getTouchEvent bl 0x22e24 @0x2b3a0 (r5); readyTouchPress bl 0x22d60
 * @0x2b3aa -> !=0 epilogo @0x2b464. x0 = *0x1ec188 - 0xa0 (ldr
 * @0x2b3b6 + subs #0xa0 @0x2b3ba, **GOT 0x79210) -> sp[0x14]; y0 =
 * *0x1ec184 - 0x71 (ldr @0x2b3c0 + subs @0x2b3c4, **GOT 0x79214) ->
 * sp[0xc]. Loop r6 = 0..2 @0x2b3c8-32: isTouchInBox(t[0], t[4], x0,
 * y0, 0x140, 0x50) bl 0x22fac @0x2b3da (w = 0xa0 lsls 1 @0x2b3c8-ca,
 * h = 0x50 @0x2b3cc; sp[0x10] = resultado @0x2b3e2);
 *   hit -> r7 = (u8)r6 (lsls/lsrs @0x2b3de-e0); *0x10edf1 = (u8)i
 *     (strb @0x2b3ee, **0x7925c) + *0x110a20 = (u8)i (strb @0x2b3f4,
 *     **0x7927c) + r6 = i*2 (lsls @0x2b3ea) y r1 = *(s16*)(*0x79278 +
 *     2*i) (ldrsh @0x2b3fa): r1 == -1 -> popup(0,-1, 0x75c87
 *     "KEY_STR_1894", 0xf03300,-1,4) bl 0x2b334 @0x2b40e (r2 = 0x4a87d
 *     + pc(0x2b40a) @0x2b406; sp[0] = -1 @0x2b40c; sp[4] = 4 @0x2b404)
 *     + *0x10ede0 = 0 @0x2b418 + SIN play (b 0x2b464 @0x2b41a);
 *     r1 != -1 -> setLoadType(2) bl 0x22884 @0x2b41e + play(0x1b,0)
 *     (movs r0,#0x1b @0x2b422 + movs r1,#0 @0x2b424 + bl 0x58a20
 *     @0x2b460).
 * Cierre @0x2b434-4c: ldm r5!,{r0,r1} = t[0], t[4] otra vez; x =
 * *0x1ec190 - 0x1f (ldr @0x2b43a + subs @0x2b442, **GOT 0x791f8); y =
 * r3 = [sp,0x10] = 0 (resultado del ULTIMO miss del loop @0x2b444);
 * w = h = 0x1f @0x2b43c/40; isTouchInBox bl 0x22fac @0x2b446 ->
 * setGameStatusGameMenu(7) (movs r0,#7 @0x2b44e + bl 0x29eac @0x2b450)
 * + r1 = [sp,0x10] = 0 (ldr @0x2b456) + *0x10edf1 = 1 (movs r2,#1
 * @0x2b458 + strb @0x2b45e) + play(0x1c, 0) (movs r0,#0x1c @0x2b45c +
 * bl 0x58a20 @0x2b460; el flag r1 = [sp,0x10], siempre 0 en esta via).
 * El touch SIN hit no llama a play. */
void ingamemenu_loadgame_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, x0, y0, i, last;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x2b3ce */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x2b3d0 */
    if (t[0x10] != 0)
        return;                             /* readyTouchPress @0x2b3aa-b0 */

    x0 = m->screen_a - 0xa0;                /* subs @0x2b3ba */
    y0 = m->screen_b - 0x71;                /* subs @0x2b3c4 */
    last = 0;
    for (i = 0; i < 3; i++) {               /* r6 @0x2b3c8-32 */
        last = touch_in_box(x, y, x0, y0, 0x140, 0x50);
                                            /* bl 0x22fac @0x2b3da + str
                                             * r0,[sp,#0x10] @0x2b3e2 */
        if (last != 0) {                    /* cmp/beq @0x2b3e4-6 */
            m->g_10edf1 = (uint8_t)i;       /* strb @0x2b3ee (**0x7925c) */
            m->g_110a20 = (uint8_t)i;       /* strb @0x2b3f4 (**0x7927c) */
            if (m->g_110a22 == NULL)
                return;                     /* AVISO: slot siempre valido */
            if (m->g_110a22[i] == -1) {     /* ldrsh @0x2b3fa + adds/bne
                                             * @0x2b3fc-fe */
                do_set_popup_info(m, 0, -1,
                                  (const char *)INGAMEMENU_STR_LG_1894,
                                  0xf03300, -1, 4);
                                            /* bl 0x2b334 @0x2b40e */
                m->g_10ede0 = 0;            /* movs r2,#0 @0x2b414 + strb
                                             * @0x2b418 */
                return;                     /* b 0x2b464 @0x2b41a: SIN
                                             * play */
            }
            do_set_load_type(m, 2);         /* movs r0,#2 @0x2b41c + bl
                                             * 0x22884 @0x2b41e */
            do_play(m, 0x1b, 0);            /* movs r0,#0x1b @0x2b422 +
                                             * movs r1,#0 @0x2b424 + bl
                                             * 0x58a20 @0x2b460 */
            return;
        }
        y0 += 0x54;                         /* adds r2,#0x54 @0x2b42c +
                                             * str @0x2b42e */
    }
    if (touch_in_box(x, y, m->scrwidth - 0x1f, last, 0x1f, 0x1f) != 0) {
                                            /* bl 0x22fac @0x2b446; y =
                                             * [sp,0x10] = ultimo miss */
        m->pending_game_menu_status = 7;    /* movs r0,#7 @0x2b44e + bl
                                             * 0x29eac @0x2b450 */
        m->g_10edf1 = 1;                    /* movs r2,#1 @0x2b458 + strb
                                             * @0x2b45e */
        do_play(m, 0x1c, last);             /* r1 = [sp,0x10] @0x2b456 +
                                             * movs r0,#0x1c @0x2b45c + bl
                                             * 0x58a20 @0x2b460 */
    }
}

void ingamemenu_skilltree_key(InGameMenu *m)
{
    int kc, tab, cur;

    if (m->g_10eddc == 1) {                 /* cmp/beq @0x35208-0a */
        if (m->button_info_window_key)      /* bl 0x350f4 @0x35216 */
            m->button_info_window_key();
        return;                             /* b 0x35404 @0x3521a */
    }
    if (m->g_10eddc != 0 && m->g_10eddc != 2)
        return;                             /* cmp/beq @0x3520c-14 */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* ldrb/bne @0x35220-26 */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    m->g_10eddc = 0;                        /* movs r0,#0 @0x3522a + str
                                             * r0,[r5] @0x3522c */
    tab = m->g_10e9d3;                      /* ldrb [r2] @0x35232 */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x35236 */
    cur = m->g_10ea3e;                      /* ldrb **0x796f0 @0x3527e/90 */

    if (tab == 0) {                         /* cmp r1,r0 bne @0x35238-3a */
        if (kc == -0x10 || kc == 0x30) {    /* adds #0x10 / cmp 0x30 */
            ingamemenu_skilltree_close(m);  /* @0x353d0-3e4 (cola comun) */
            return;
        }
        if (kc == -5 || kc == 0x35) {       /* adds #5 / cmp 0x35 */
            int v;
            if (m->g_11bc09 == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = m->g_11bc09[(int8_t)cur];   /* ldrb [r2,r3] @0x352ae */
            if ((int8_t)v < 0) {            /* lsls/bpl @0x352b0-2 */
                do_set_popup_info(m, 0, -1,
                                  (const char *)INGAMEMENU_STR_ST_A,
                                  0xfff9d7, -1, 1);   /* bl 0x2b334
                                                       * @0x352da */
            } else if (v == 0) {            /* cmp/bne @0x352c6-8 */
                do_set_popup_info(m, 0, -1,
                                  (const char *)INGAMEMENU_STR_ST_B,
                                  0xfff9d7, -1, 1);   /* @0x352da */
            } else {
                m->g_10ea3e = 3;            /* movs r2,#3 @0x352e2 + strb
                                             * @0x352e8 */
                call_set_popup_type(m, 0x16);   /* movs r0,#0x16 @0x352e4
                                                 * + bl 0x29e14 @0x352ea */
            }
            do_play(m, 0x1b, 0);            /* movs r0,#0x1b @0x353cc + b
                                             * 0x353e2-3e4 */
            return;
        }
        if (kc == -1 || kc == 0x32) {       /* adds #1 / cmp 0x32 */
            if ((int8_t)cur > 0)            /* lsls/cmp/ble @0x35280-8a */
                m->g_10ea3e = (uint8_t)(cur - 1);   /* subs @0x35282 +
                                                     * strb @0x35402 */
            return;
        }
        if (kc == -2 || kc == 0x38) {       /* adds #2 / cmp 0x38 */
            if ((int8_t)cur <= 4)           /* cmp/bgt @0x35298-9e */
                m->g_10ea3e = (uint8_t)(cur + 1);   /* adds @0x35296 */
            return;
        }
        if (kc == 0x33) {                   /* cmp 0x33 @0x35260 */
            m->g_10e9d3 = 1;                /* movs r3,#1 @0x352f0 + strb
                                             * [r2] @0x352f2 (tab == 0) */
            m->g_10ea3e = (uint8_t)tab;     /* strb r1,[r3] @0x352f8 */
            return;                         /* b 0x35404 @0x352fa */
        }
        return;                             /* epilogo @0x35404 */
    }

    /* arbol B (tab != 0) @0x352fc */
    if (kc == -0x10 || kc == 0x30) {        /* cmp 0x30 @0x352fc */
        ingamemenu_skilltree_close(m);
        return;
    }
    if (kc == -1 || kc == 0x32) {           /* adds #1 / cmp 0x32 */
        if ((int8_t)cur > 3)                /* cmp/bgt @0x3534e-52 */
            m->g_10ea3e = (uint8_t)(cur - 4);   /* subs #4 @0x3534c */
        return;
    }
    if (kc == -2 || kc == 0x38) {           /* adds #2 / cmp 0x38 */
        if ((int8_t)cur <= 0xb)             /* cmp/ble @0x35360-4 */
            m->g_10ea3e = (uint8_t)(cur + 4);   /* adds #4 @0x3535e */
        return;
    }
    if (kc == 0x34) {                       /* cmp 0x34 @0x35326 */
        int md = (int8_t)cur % 4;           /* ands 0x80000003 + idioma
                                             * ((x-1)|-4)+1 @0x3536e-7e */
        if (md > 0)                         /* lsls/cmp/bgt @0x35380-6 */
            m->g_10ea3e = (uint8_t)(cur - 1);   /* subs #1 @0x35382 */
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* adds #4 / cmp 0x36 */
        int md = (int8_t)cur % 4;           /* @0x35392-a2 */
        if ((int8_t)md != 3)                /* cmp/beq @0x353a8-aa */
            m->g_10ea3e = (uint8_t)(cur + 1);   /* adds #1 @0x353ac */
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* adds #5 / cmp 0x35 */
        if (m->g_10ea39 > 0x7f)             /* ldrb/cmp/bhi @0x353b6-ba */
            return;                         /* epilogo SIN play */
        m->g_10eddc = 1;                    /* movs r3,#1 @0x353bc + str
                                             * [r5] @0x353c0 */
        set_button_info_index(m, 0);        /* movs r0,#0 @0x353be + bl
                                             * 0x29b5c @0x353c2 */
        set_draw_item_info_start_y(m, 0x3e);    /* movs r0,#0x3e @0x353c6
                                                 * + bl 0x29e04 @0x353c8
                                                 * (CORREGIDO: era y2) */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x353cc + b
                                             * 0x353e2-3e4 */
        return;
    }
    if (kc == 0x33) {                       /* cmp 0x33 @0x35330 */
        int nt = (uint8_t)(tab + 1);        /* adds/lsls/lsrs @0x353ea-ee */
        m->g_10e9d3 = (uint8_t)nt;          /* strb @0x353f0 */
        if ((int8_t)nt > 2)                 /* lsls/asrs/cmp/ble
                                             * @0x353f2-f8 */
            nt = 0;                         /* strb r0,[r2] @0x353fa */
        m->g_10e9d3 = (uint8_t)nt;
        m->g_10ea3e = 0;                    /* movs r2,#0 @0x353fe + strb
                                             * @0x35402 */
        return;
    }
}

/* Cola comun de cierre @0x353d0-3e4 (los dos arboles del key): change
 * (0x1c,0) bl 0x2cbb0 @0x353d4 + *0x10ea3e = 3 (movs r2,#3 @0x353da +
 * strb @0x353e0) + play(0x1c,0) (movs r0,#0x1c @0x353dc + movs r1,#0
 * @0x353e2 + bl 0x58a20 @0x353e4). */
static void ingamemenu_skilltree_close(InGameMenu *m)
{
    ingamemenu_change(m, 0x1c, 0);
    m->g_10ea3e = 3;
    do_play(m, 0x1c, 0);
}

/* inGameMenuSkillTreeTouch @ELF 0x35ab0..0x35ce4 (Ghidra 0x45ab0).
 * r5 = GOT base (0x443ee + pc(0x35ac6) = 0x79eb4). t = getTouchEvent bl
 * 0x22e24 @0x35ab4 (r4); ready = readyTouchPress bl 0x22d60 @0x35aba ->
 * sp[8] @0x35ac0; != 0 -> epilogo @0x35ce2. x = t[0], y = t[4].
 * Caja cierre 1 @0x35af4: isTouchInBox(x, y, *0x1ec190 - 0x24 (**0x791f8,
 * subs @0x35ad4), *0x1ec184 - (*0x1ec18c / 2) + 4 (asrs #1 @0x35ae6 +
 * subs @0x35ae8 + adds #4 @0x35af0; **0x79214 -> 0x1ec184 y **0x79200 ->
 * 0x1ec18c), 0x1f, 0x1f): hit -> setGamePlayStatus(4) bl 0x22850
 * @0x35b02 + change(0x1c, r1 = [sp,8] = ready = 0) bl 0x2cbb0 @0x35b0a +
 * *0x10ea3e = 3 (movs r2,#3 @0x35b10 + strb @0x35b14) + play(0x1b,
 * r1 = [sp,8] = ready) @0x35bee-b5a.
 * Loop tabs r7 = 0..2 @0x35b1c-6a (r6 = 0x18 + 0x46*i): isTouchInBox(x,
 * y, 0x18 + 0x46*i, 0x19, 0x3c, 0x1e) bl 0x22fac @0x35b2c; hit ->
 * *0x10e9d3 = (u8)i (strb r7,[r3] @0x35b3e, **0x79674) + *0x10ea3e = 0
 * (strb r4,[r3] @0x35b44) + *0x10eddc = 1 (movs r2,#1 @0x35b38 + str
 * @0x35b4a, **0x79704) + setButtonInfoIndex(0) bl 0x29b5c @0x35b4c
 * (adds r0,r4,#0 @0x35b3c) + setDrawItemInfoStartY2(0x3e) bl 0x2cba0
 * @0x35b52 + play(0x1b, 0) @0x35b56-5a (adds r1,r4,#0 @0x35b58).
 * tab = (s8)*0x10e9d3 (ldrsb [r1,0] @0x35b72-4; sp[8] = ptr 0x10e9d3
 * @0x35b76, reutilizado por el resultado del loop de filas @0x35b94).
 * tab == 0 -> loop filas r6 = 0..5 @0x35b7c-bac (r7 = 0x47 + 0x25*i):
 *   isTouchInBox(x, y, 0x14, 0x47 + 0x25*i, 0xdc, 0x24) bl 0x22fac
 *   @0x35b90 (sp[8] = res @0x35b94); hit -> *0x10ea3e = i (strb r6,[r3]
 *   @0x35b9e) + play(0x1b, 0) @0x35c64-8 (movs r1,#0 @0x35c66).
 *   Caja cierre 2 @0x35bc2: isTouchInBox(x, y, 0x136 (0x9b lsls 1
 *   @0x35bc0), *0x1ec18c - 0x41 (ldr @0x35bb4 + subs @0x35bbe), 0x64,
 *   0x23): miss -> epilogo @0x35bca SIN play; hit -> v = *(s8*)(
 *   *0x79550 -> 0x11bc09 + (s8)*0x10ea3e) (ldrb @0x35bd4 + ldrsb
 *   @0x35bda): v <= 0 -> epilogo @0x35be0 SIN play; v > 0 (cmp/bgt
 *   @0x35bdc-e0) -> *0x7d808 = (u8)cur (strb r3,[r2] @0x35be8, **0x7958c
 *   -> 0x7d808 selectBlade) + setPopupType(r0 = [sp,8] = 0) bl 0x29e14
 *   @0x35bea + play(0x1b, r1 = [sp,8] = 0) @0x35bee-b5a.
 * tab != 0 -> loop grid r6 = 0..0xf @0x35bf4-c72: col = r6 & 3 (ands
 *   @0x35bf6); bx = (col <= 1) ? 0x2d*col + 0x24 : 0x2d*(col-2) + 0x97
 *   (muls/adds @0x35bf8-0e); row = r6/4 (asrs #0x1a @0x35c14); by =
 *   ((s8)r6 <= 7) ? 0x25*row + 0x67 : 0x25*(row-2) + 0xd9 (muls/adds
 *   @0x35c16-28); isTouchInBox(x, y, bx-5, by-5, 0x25, 0x25) bl 0x22fac
 *   @0x35c38 (subs #5 @0x35c30/32): hit -> *0x10ea3e = r6 (strb r6,[r3]
 *   @0x35c44) + si *0x10ea39 (ldrb @0x35c4a) > 0x7f (cmp/bhi @0x35c4c-e)
 *   -> epilogo SIN play; si no: *0x10eddc = 1 (movs r2,#1 @0x35c52 + str
 *   @0x35c58) + setButtonInfoIndex(0) bl 0x29b5c @0x35c5a (movs r0,#0
 *   @0x35c54) + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x35c60 (movs
 *   r0,#0x3e @0x35c5e) + play(0x1b, 0) @0x35c64-8.
 *   Caja cierre 1 (2a vez) @0x35c92 (mismas coords, ldm r4!,{r0,r1}
 *   @0x35c78): hit -> setGamePlayStatus(4) bl 0x22850 @0x35c9c + change
 *   (0x1c, r1 = r7 = 0) bl 0x2cbb0 @0x35ca4 + *0x10ea3e = 3 (movs r2,#3
 *   @0x35ca8 + strb @0x35cb2) + play(0x1b, r1 = r7 = 0) @0x35cac-5a;
 *   miss -> si *0x10eddc == 1 (ldr/cmp/bne @0x35cba-be) y (s8)*0x10e9d3
 *   != 0 (ldrsb/cmp/beq @0x35cc4-8) y *0x10ea39 <= 0x7f (ldrb/cmp/bhi
 *   @0x35cce-d2) -> buttonInfoWindowTouch2(*0x1ec188 + 0xa, 0x1e) bl
 *   0x35924 @0x35cde (PORTADA en main.c/shop.c; adds r0,#0xa @0x35cdc,
 *   movs r1,#0x1e @0x35cd6), SIN play. */
void ingamemenu_skilltree_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, ready, i;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r4] @0x35acc */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r4,#4] @0x35ace */
    ready = (t[0x10] != 0);                 /* bl 0x22d60 @0x35aba */
    if (ready != 0)
        return;                             /* cmp/beq/b @0x35ac4-8 */

    if (touch_in_box(x, y,
                     m->scrwidth - 0x24,
                     m->screen_b - m->scrheight / 2 + 4,
                     0x1f, 0x1f) != 0) {    /* bl 0x22fac @0x35af4 */
        m->pending_play_status = 4;         /* movs r0,#4 @0x35b00 + bl
                                             * 0x22850 @0x35b02 */
        ingamemenu_change(m, 0x1c, ready);  /* r1 = [sp,8] @0x35b08 + bl
                                             * 0x2cbb0 @0x35b0a */
        m->g_10ea3e = 3;                    /* movs r2,#3 @0x35b10 + strb
                                             * @0x35b14 */
        do_play(m, 0x1b, ready);            /* movs r0,#0x1b @0x35bee +
                                             * r1 = [sp,8] @0x35bf0 + bl
                                             * 0x58a20 @0x35b5a */
        return;                             /* b 0x35ce2 @0x35b16 */
    }
    for (i = 0; i < 3; i++) {               /* r7 0..2, r6 = 0x18+0x46*i
                                             * @0x35b18-6a */
        if (touch_in_box(x, y, 0x18 + 0x46 * i, 0x19, 0x3c, 0x1e) != 0) {
                                            /* bl 0x22fac @0x35b2c */
            m->g_10e9d3 = (uint8_t)i;       /* strb r7,[r3] @0x35b3e */
            m->g_10ea3e = 0;                /* strb r4,[r3] @0x35b44 */
            m->g_10eddc = 1;                /* movs r2,#1 @0x35b38 + str
                                             * @0x35b4a */
            set_button_info_index(m, 0);    /* adds r0,r4,#0 @0x35b3c + bl
                                             * 0x29b5c @0x35b4c */
            set_draw_item_info_start_y2(m, 0x3e);   /* movs r0,#0x3e
                                                     * @0x35b50 + bl
                                                     * 0x2cba0 @0x35b52 */
            do_play(m, 0x1b, 0);            /* adds r1,r4,#0 @0x35b58 + bl
                                             * 0x58a20 @0x35b5a */
            return;                         /* b 0x35ce2 @0x35b5e */
        }
    }
    if ((int8_t)m->g_10e9d3 == 0) {         /* ldrsb/cmp/bne @0x35b72-7a */
        int last = 0;
        for (i = 0; i < 6; i++) {           /* r6 0..5, r7 = 0x47+0x25*i
                                             * @0x35b7c-bac */
            last = touch_in_box(x, y, 0x14, 0x47 + 0x25 * i, 0xdc, 0x24);
                                            /* bl 0x22fac @0x35b90 + str
                                             * r0,[sp,#8] @0x35b94 */
            if (last != 0) {                /* cmp/beq @0x35b96-8 */
                m->g_10ea3e = (uint8_t)i;   /* strb r6,[r3] @0x35b9e */
                do_play(m, 0x1b, 0);        /* movs r0,#0x1b @0x35c64 +
                                             * movs r1,#0 @0x35c66 + bl
                                             * 0x58a20 @0x35b5a */
                return;                     /* b 0x35ce2 @0x35ba0 */
            }
        }
        if (touch_in_box(x, y, 0x136, m->scrheight - 0x41,
                         0x64, 0x23) != 0) {    /* bl 0x22fac @0x35bc2 */
            int v;
            if (m->g_11bc09 == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = m->g_11bc09[(int8_t)m->g_10ea3e];   /* ldrb @0x35bd4 +
                                                     * ldrsb @0x35bda */
            if (v > 0) {                    /* cmp/bgt @0x35bdc-e0 */
                m->g_7d808 = m->g_10ea3e;   /* strb r3,[r2] @0x35be8
                                             * (**0x7958c -> 0x7d808) */
                call_set_popup_type(m, last);   /* r0 = [sp,8] = 0 @0x35be4
                                                 * + bl 0x29e14 @0x35bea */
                do_play(m, 0x1b, last);     /* movs r0,#0x1b @0x35bee +
                                             * r1 = [sp,8] @0x35bf0 + bl
                                             * 0x58a20 @0x35b5a */
            }
            return;                         /* b 0x35ce2 @0x35be0/62 */
        }
        return;                             /* b 0x35ce2 @0x35bca */
    }
    for (i = 0; i < 16; i++) {              /* r6 0..0xf @0x35bf4-c72 */
        int col = i & 3;                    /* ands r2,r6 @0x35bf6 */
        int row = i / 4;                    /* asrs #0x1a @0x35c14 */
        int bx = (col <= 1) ? 0x2d * col + 0x24
                            : 0x2d * (col - 2) + 0x97;
                                            /* muls/adds @0x35bf8-0e */
        int by = (i <= 7) ? 0x25 * row + 0x67
                          : 0x25 * (row - 2) + 0xd9;
                                            /* muls/adds @0x35c16-28 */
        if (touch_in_box(x, y, bx - 5, by - 5, 0x25, 0x25) != 0) {
                                            /* subs #5 @0x35c30/32 + bl
                                             * 0x22fac @0x35c38 */
            m->g_10ea3e = (uint8_t)i;       /* strb r6,[r3] @0x35c44 */
            if (m->g_10ea39 > 0x7f)         /* ldrb/cmp/bhi @0x35c4a-4e */
                return;                     /* epilogo SIN play */
            m->g_10eddc = 1;                /* movs r2,#1 @0x35c52 + str
                                             * @0x35c58 */
            set_button_info_index(m, 0);    /* movs r0,#0 @0x35c54 + bl
                                             * 0x29b5c @0x35c5a */
            set_draw_item_info_start_y2(m, 0x3e);   /* movs r0,#0x3e
                                                     * @0x35c5e + bl
                                                     * 0x2cba0 @0x35c60 */
            do_play(m, 0x1b, 0);            /* movs r0,#0x1b @0x35c64 +
                                             * movs r1,#0 @0x35c66 + bl
                                             * 0x58a20 @0x35b5a */
            return;                         /* b 0x35ce2 */
        }
    }
    if (touch_in_box(x, y,
                     m->scrwidth - 0x24,
                     m->screen_b - m->scrheight / 2 + 4,
                     0x1f, 0x1f) != 0) {    /* ldm r4!,{r0,r1} @0x35c78 +
                                             * bl 0x22fac @0x35c92 */
        m->pending_play_status = 4;         /* movs r0,#4 @0x35c9a + bl
                                             * 0x22850 @0x35c9c */
        ingamemenu_change(m, 0x1c, 0);      /* r1 = r7 = 0 @0x35ca2 + bl
                                             * 0x2cbb0 @0x35ca4 */
        m->g_10ea3e = 3;                    /* movs r2,#3 @0x35ca8 + strb
                                             * @0x35cb2 */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x35cac +
                                             * r1 = r7 = 0 @0x35cb0 + bl
                                             * 0x58a20 @0x35b5a */
        return;                             /* b 0x35ce2 @0x35cb4 */
    }
    if (m->g_10eddc != 1)                   /* ldr/cmp/bne @0x35cba-be */
        return;
    if ((int8_t)m->g_10e9d3 == 0)           /* ldrsb/cmp/beq @0x35cc4-8 */
        return;
    if (m->g_10ea39 > 0x7f)                 /* ldrb/cmp/bhi @0x35cce-d2 */
        return;
    if (m->button_info_window_touch2)       /* bl 0x35924 @0x35cde */
        m->button_info_window_touch2(m->screen_a + 0xa, 0x1e);
                                            /* adds r0,#0xa @0x35cdc +
                                             * movs r1,#0x1e @0x35cd6 */
}

/* Cola comun del item-inven (rutas de touch; el confirm del key usa la
 * misma secuencia con 0x29e04 en vez de 0x2cba0, ver abajo):
 * *(int*)0x10eddc = 1 (simpleInfoStatus, GOT 0x79704; str r2,[r3]
 * @0x35db2 / @0x35ede) + setButtonInfoIndex(0) bl 0x29b5c @0x35db4/
 * @0x35ee2 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x35dba/@0x35ee8 +
 * *(int*)0x10ea58 = base_tab + 0x6a*(s8)cur (selectItem, GOT 0x79624;
 * adds r5,r5,r2 @0x35dca / r7 += r6 @0x35ef6 + str @0x35dcc/@0x35ef8;
 * base_tab = stuffItemInven 0x122e08 (d=1, GOT 0x7961c) / cardItemInven
 * 0x120646 (d=2, GOT 0x79314) / mainItemInven 0x123b4a (d=0, GOT
 * 0x792e8)). SIN play. */
static void ingamemenu_iteminven_tail(InGameMenu *m, int d, int cur)
{
    int base = (d == 1) ? 0x122e08 : (d == 2) ? 0x120646 : 0x123b4a;

    m->g_10eddc = 1;                        /* str r2,[r3] @0x35db2/@0x35ede */
    set_button_info_index(m, 0);            /* movs r0,#0 + bl 0x29b5c
                                             * @0x35db4/@0x35ee2 */
    set_draw_item_info_start_y2(m, 0x3e);   /* movs r0,#0x3e + bl 0x2cba0
                                             * @0x35dba/@0x35ee8 */
    m->g_10ea58 = base + 0x6a * cur;        /* adds + str @0x35dca-dcc/
                                             * @0x35ef2-f8 */
}

/* inGameMenuItemInvenKey @ELF 0x3543c..0x356d2 (Ghidra 0x4543c).
 * push {r3-r7,lr}; r4 = 0x44a6e + pc(0x35446) = 0x79eb4 (GOT base).
 * Prologo @0x35446-aa: d = *(u8*)0x10ea3a (inventorySelectidx, GOT
 * 0x79730); array r5 y filas r2 segun el estado:
 *   byte d == 1 (cmp r3,#1 beq @0x3544c) -> count **(GOT 0x794a8 ->
 *   0x122e06 stuffInvenMaxSize) ldrb @0x35476; rows = (u8)((s8)count/4)
 *   (idioma asrs 0x1f/lsrs 0x1e/adds/asrs 0x2 @0x3547c-82, division C
 *   truncada; u8 @0x35484-6); r5 = *(GOT 0x7961c -> 0x122e08
 *   stuffItemInven) @0x354a4.
 *   (s8)d == 2 (@0x35450) -> count **(GOT 0x79310 -> 0x120644
 *   cardInvenMaxSize); rows = (u8)((s8)count/4); r5 = *(GOT 0x79314 ->
 *   0x120646 cardItemInven) @0x3549e-a4.
 *   (s8)d == 0 (@0x35454) -> count **(GOT 0x792f8 -> 0x123b48
 *   mainInvenMaxSize); rows idem; r5 = *(GOT 0x792e8 -> 0x123b4a
 *   mainItemInven) @0x3546e-a4.
 *   resto -> rows = 0 (movs r2,#0 @0x354a8), r5 = 0 @0x354aa.
 * Dispatcher @0x354ac-c6: w = *(int*)0x10eddc (simpleInfoStatus, GOT
 *   0x79704): w == 1 -> buttonInfoWindowKey bl 0x350f4 @0x354c2 (PORTADA
 *   shop.c) + epilogo; w == 2 o 0 -> sigue; resto -> epilogo @0x356d2.
 * Gate bKey @0x354c8-d2: *(u8*)0x1066f8 (GOT 0x79254) == 0 -> epilogo;
 *   *(int*)0x10eddc = 0 (movs r0,#0 @0x354d6 + str @0x354d8); kc =
 *   *(int*)0x1066f4 (GOT 0x79258) @0x354de.
 * Dispatch kc (arbol adds/beq/blt/bgt @0x354e0-0x3553a):
 *   -1 (@0x35502-4) -> arriba @0x3553c: gate (s8)**(GOT 0x7972c ->
 *   0x10ea3b inventoryStatus) == 1 (ldrb/lsls/asrs/cmp/bne @0x3553e-4a)
 *   sino epilogo; cur = *(u8*)0x10ea51 (selectItemIdx, GOT 0x796cc) ldrb
 *   @0x35550; si (s8)cur > 3 (lsls/asrs/cmp/bgt @0x35552-5a) -> cur -= 4
 *   (subs @0x35556 + strb @0x355a4); cola @0x355a6-f2: cur = (s8) recargado
 *   (ldrsb @0x355aa) -> *(u8*)0x10ea3e (inGameMenuSelectIdx, GOT 0x796f0)
 *   = (u8)((s8)cur % 16) (ands 0x8000000f + idioma ((x-1)|-16)+1
 *   @0x355e2-f2 + strb @0x35680; semantica C truncada: bpl guarda cur&0xf
 *   para cur >= 0); SIN play.
 *   -2 / 0x38 (blt @0x35508 / beq @0x35536) -> abajo @0x3555e: gate igual
 *   @0x3555e-6c; r2 = (s8)rows*4 (lsls 0x18/asrs 0x16 @0x35570-2) - 4
 *   (subs @0x35576); cur ldrb @0x35578; si (s8)cur < r2 (cmp/blt
 *   @0x35580-2) -> cur += 4 (adds @0x3557e + strb @0x355d6); cola
 *   @0x355d8-f2 (0x10ea3e = (u8)((s8)cur%16)); SIN play.
 *   -3 / 0x34 (beq @0x354ea / 0x3552e) -> izq @0x35586: gate igual;
 *   cur ldrb @0x3559a; si (s8)cur > 0 (cmp/ble @0x3559c-a0) -> cur -= 1
 *   (subs @0x355a2 + strb @0x355a4); cola @0x355a6-f2; SIN play.
 *   -4 / 0x36 (bgt @0x354f8 / beq @0x35532) -> der @0x355b0: gate igual;
 *   r2 = (s8)rows*4 - 1 (@0x355c2-c8); cur ldrb @0x355ca; si (s8)cur < r2
 *   (cmp/bge @0x355d0-2) -> cur += 1 (adds @0x355d4 + strb @0x355d6);
 *   cola @0x355d8-f2; SIN play.
 *   -5 / 0x35 (beq @0x354f2 / 0x3552c) -> confirmar @0x355f4: gate
 *   (s8)**0x10ea3b == 1 (movs r2,#0 + ldrsb r2,[r3,r2] @0x355fa + cmp/bne
 *   @0x355fc-fe; r2 queda = 1); cur = *(u8*)0x10ea51 ldrb @0x3560a;
 *   *0x10ea4e = cur (selectCardItemIdx, strb @0x3560c, GOT 0x796e8) y
 *   *0x10ea50 = cur (selectPocketItemIdx, strb @0x35612, GOT 0x796ec)
 *   ANTES del check; v = *(s16*)(arr + 0x6a*(s8)cur) (muls r7=0x6a
 *   @0x35618 + ldrsh [r3,r5] @0x3561a): v < 0 -> epilogo SIN nada mas;
 *   si no: *(int*)0x10eddc = r2 = 1 (mov r3,ip + str @0x35622) +
 *   setButtonInfoIndex(0) bl 0x29b5c @0x35626 + setDrawItemInfoStartY
 *   (0x3e) bl 0x29e04 @0x3562c (-> 0x10eaf8, NO 0x2cba0) +
 *   *(int*)0x10ea58 = arr + 0x6a*(s8)cur (ldrsb r2,[r6,0] @0x35632 + muls
 *   @0x35636 + adds r5,r5,r7 @0x3563a + str @0x3563c, GOT 0x79624); SIN
 *   play.
 *   -0x10 / 0x30 (beq @0x354fc / 0x35524) -> cerrar @0x35640: gate byte
 *   crudo *(u8*)0x10ea3b == 1 (ldrb/cmp/bne @0x35642-8) sino epilogo;
 *   change(0x1c,0) bl 0x2cbb0 @0x3564e + play(0x1c,0) bl 0x58a20
 *   @0x35656.
 *   0x2a (cmp/beq @0x354e0-4) -> @0x3568a: cur ldrb @0x3568e; si (s8)cur
 *   > 0xf (lsls/asrs/cmp/ble @0x35690-6) -> cur -= 0x10 (subs @0x35698 +
 *   strb @0x3569a); SIN gate ni play.
 *   0x23 (cmp/beq @0x3550a-c) -> @0x3569e: count segun r1 = (s8)d (d==1
 *   -> GOT 0x794a8 @0x356b0; d==2 -> 0x79310 @0x356b4; d==0 -> GOT
 *   0x792f8 @0x356ac; otro -> movs r3,#0 @0x356a6 sin load: count = 0);
 *   limite = (s8)count - 0x10 (lsls/asrs @0x356bc-be + subs @0x356c2);
 *   cur ldrb @0x356c4; si (s8)cur >= limite (cmp/bge @0x356c6-ca) ->
 *   epilogo; cur += 0x10 (adds @0x356ce + strb @0x356d0); SIN play.
 *   0x31 (cmp/beq @0x3551a-1e) -> sortAllItemInven(r0 = 0 @0x354d6) bl
 *   0x65b78 @0x35684 (PORTADA shop.c); SIN play.
 *   0x33 (cmp/beq @0x35512-6) -> ciclo de tab @0x3565c: r1 = (s8)d:
 *   d==1 -> *0x10ea3a = 2 (movs r3,#2 @0x3566c + strb @0x3566e); d==2 ->
 *   *0x10ea3a = 0 (strb r0,[r6] @0x35672, r0 = 0 @0x354d6); d==0 ->
 *   *0x10ea3a = 1 (movs r3,#1 @0x35664 + strb @0x3566e); otro no escribe;
 *   *0x10ea51 = 0 (movs r3,#0 @0x35678 + strb [r2] @0x3567a) y *0x10ea3e
 *   = 0 (ldr r2 = 0xfffff83c @0x3567c + strb r3,[r2] @0x35680); SIN play.
 *   resto -> epilogo @0x356d2. */
void ingamemenu_iteminven_key(InGameMenu *m)
{
    int d, kc, cur, rows, v;
    const int16_t *arr;

    d = m->g_10ea3a;                        /* ldrb r3,[r6] @0x35446 */
    if (d == 1) {                           /* cmp/beq @0x3544c-4e */
        if (m->g_122e06 == NULL)
            return;                         /* AVISO: slot siempre valido */
        rows = (uint8_t)((int)(int8_t)*m->g_122e06 / 4);
                                                /* ldrb + idioma /4 trunc
                                                 * @0x35476-84 + u8
                                                 * @0x35484-6 */
        arr = m->g_122e08;                      /* ldr r5,[r4,r3] @0x354a4 */
    } else if (d == 2) {                    /* cmp/beq @0x35450-2 */
        if (m->g_120644 == NULL)
            return;                         /* AVISO: slot siempre valido */
        rows = (uint8_t)((int)(int8_t)*m->g_120644 / 4);
        arr = m->g_120646;                  /* 0xfffff460 @0x3549e */
    } else if (d == 0) {                    /* cmp/bne @0x35454-6 */
        if (m->g_123b48 == NULL)
            return;                         /* AVISO: slot siempre valido */
        rows = (uint8_t)((int)(int8_t)*m->g_123b48 / 4);
        arr = m->g_123b4a;                  /* 0xfffff434 @0x3546e */
    } else {
        rows = 0;                           /* movs r2,#0 @0x354a8 */
        arr = NULL;                         /* adds r5,r2,#0 @0x354aa */
    }

    if (m->g_10eddc == 1) {                 /* ldr r3,[r0] cmp/beq
                                             * @0x354b0-b6 (GOT 0x79704) */
        if (m->button_info_window_key)      /* bl 0x350f4 @0x354c2 */
            m->button_info_window_key();
        return;                             /* b 0x356d2 @0x354c6 */
    }
    if (m->g_10eddc != 0 && m->g_10eddc != 2)
        return;                             /* cmp/beq/b @0x354b8-c0 */
    if (m->bkey_1066f8 == NULL)
        return;                             /* AVISO: slot siempre valido */
    if (*m->bkey_1066f8 == 0)               /* ldrb/cmp/bne @0x354cc-d2
                                             * (GOT 0x79254 -> 0x1066f8) */
        return;                             /* b 0x356d2 @0x354d2 */
    m->g_10eddc = 0;                        /* movs r0,#0 @0x354d6 + str
                                             * r0,[r3] @0x354d8 */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x354de (GOT
                                             * 0x79258 -> 0x1066f4) */

    if (kc == -1) {                         /* adds #1/beq @0x35502-4 */
        if ((int)(int8_t)m->g_10ea3b != 1)  /* ldrb/lsls/asrs/cmp/bne
                                             * @0x3553e-4a (GOT 0x7972c) */
            return;                         /* b 0x356d2 @0x3554a */
        cur = m->g_10ea51;                  /* ldrb r2,[r3] @0x35550 (GOT
                                             * 0x796cc) */
        if ((int)(int8_t)cur > 3) {         /* lsls/asrs/cmp/bgt
                                             * @0x35552-5a */
            m->g_10ea51 = (uint8_t)(cur - 4);
                                                /* subs #4 @0x35556 + strb
                                                 * @0x355a4 */
        }
        cur = m->g_10ea51;                  /* ldrsb r1,[r3,0] @0x355aa */
        m->g_10ea3e = (uint8_t)((int)(int8_t)cur % 16);
                                                /* ands 0x8000000f + idioma
                                                 * @0x355e2-f2 + strb
                                                 * @0x35680 (GOT 0x796f0) */
        return;                             /* b 0x356d2 @0x35682 */
    }
    if (kc == -2 || kc == 0x38) {           /* blt @0x35508 / beq
                                             * @0x35536-3a */
        if ((int)(int8_t)m->g_10ea3b != 1)  /* @0x35560-6c */
            return;
        cur = m->g_10ea51;                  /* ldrb r0,[r1] @0x35578 */
        if ((int)(int8_t)cur < (int)(int8_t)rows * 4 - 4) {
                                                /* lsls 0x18/asrs 0x16
                                                 * @0x35570-2 + subs #4
                                                 * @0x35576 + cmp/blt
                                                 * @0x35580-2 */
            m->g_10ea51 = (uint8_t)(cur + 4);
                                                /* adds #4 @0x3557e + strb
                                                 * @0x355d6 */
        }
        cur = m->g_10ea51;                  /* ldrb r1,[r1] @0x355da */
        m->g_10ea3e = (uint8_t)((int)(int8_t)cur % 16);   /* @0x355e2-f2 */
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* beq @0x354ea / 0x3552e-30 */
        if ((int)(int8_t)m->g_10ea3b != 1)  /* @0x35588-94 */
            return;
        cur = m->g_10ea51;                  /* ldrb r2,[r3] @0x3559a */
        if ((int)(int8_t)cur > 0) {         /* lsls/cmp/ble @0x3559c-a0 */
            m->g_10ea51 = (uint8_t)(cur - 1);
                                                /* subs #1 @0x355a2 + strb
                                                 * @0x355a4 */
        }
        cur = m->g_10ea51;                  /* ldrsb [r3,0] @0x355aa */
        m->g_10ea3e = (uint8_t)((int)(int8_t)cur % 16);   /* @0x355e2-f2 */
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* bgt @0x354f8 / beq
                                             * @0x35532 */
        if ((int)(int8_t)m->g_10ea3b != 1)  /* @0x355b2-be */
            return;
        cur = m->g_10ea51;                  /* ldrb r0,[r1] @0x355ca */
        if ((int)(int8_t)cur < (int)(int8_t)rows * 4 - 1) {
                                                /* lsls 0x18/asrs 0x16
                                                 * @0x355c2-4 + subs #1
                                                 * @0x355c8 + cmp/bge
                                                 * @0x355d0-2 */
            m->g_10ea51 = (uint8_t)(cur + 1);
                                                /* adds #1 @0x355d4 + strb
                                                 * @0x355d6 */
        }
        cur = m->g_10ea51;                  /* ldrb r1,[r1] @0x355da */
        m->g_10ea3e = (uint8_t)((int)(int8_t)cur % 16);   /* @0x355e2-f2 */
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* beq @0x354f2-4 / 0x3552c */
        if ((int)(int8_t)m->g_10ea3b != 1)  /* movs r2,#0 + ldrsb r2,[r3,r2]
                                             * @0x355fa + cmp/bne
                                             * @0x355fc-fe */
            return;                         /* b 0x356d2 @0x35600 */
        cur = m->g_10ea51;                  /* ldrb r3,[r6] @0x3560a */
        m->g_10ea4e = (uint8_t)cur;         /* strb r3,[r1] @0x3560c (GOT
                                             * 0x796e8) */
        m->g_10ea50 = (uint8_t)cur;         /* strb r3,[r1] @0x35612 (GOT
                                             * 0x796ec) */
        if (arr == NULL)
            return;                         /* AVISO: slot siempre valido */
        v = *(const int16_t *)((const char *)arr +
                               0x6a * (int)(int8_t)cur);
                                                /* muls r7=0x6a @0x35618 +
                                                 * ldrsh [r3,r5] @0x3561a */
        if (v < 0)                          /* cmp/blt @0x3561c-20 */
            return;                         /* b 0x356d2 @0x35620 */
        m->g_10eddc = 1;                    /* mov r3,ip + str r2,[r3]
                                             * @0x35622 (r2 = (s8)gate = 1) */
        set_button_info_index(m, 0);        /* movs r0,#0 @0x35624 + bl
                                             * 0x29b5c @0x35626 */
        set_draw_item_info_start_y(m, 0x3e);    /* movs r0,#0x3e @0x3562a +
                                                 * bl 0x29e04 @0x3562c (NO
                                                 * 0x2cba0) */
        m->g_10ea58 = ((d == 1) ? 0x122e08 : (d == 2) ? 0x120646 :
                       0x123b4a) + 0x6a * (int)(int8_t)cur;
                                                /* ldrsb r2,[r6,0] @0x35632 +
                                                 * muls @0x35636 + adds
                                                 * r5,r5,r7 @0x3563a + str
                                                 * @0x3563c (GOT 0x79624) */
        return;                             /* b 0x356d2 @0x3563e */
    }
    if (kc == -0x10 || kc == 0x30) {        /* beq @0x354fc-500 / 0x35524 */
        if (m->g_10ea3b != 1)               /* ldrb/cmp/bne @0x35642-8
                                             * (byte crudo) */
            return;                         /* b 0x356d2 @0x35648 */
        ingamemenu_change(m, 0x1c, 0);      /* movs r0,#0x1c @0x3564a +
                                             * movs r1,#0 @0x3564c + bl
                                             * 0x2cbb0 @0x3564e */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x35652 +
                                             * movs r1,#0 @0x35654 + bl
                                             * 0x58a20 @0x35656 */
        return;                             /* b 0x356d2 @0x3565a */
    }
    if (kc == 0x2a) {                       /* cmp/beq @0x354e0-4 */
        cur = m->g_10ea51;                  /* ldrb r2,[r3] @0x3568e */
        if ((int)(int8_t)cur > 0xf) {       /* lsls/asrs/cmp/ble
                                             * @0x35690-6 */
            m->g_10ea51 = (uint8_t)(cur - 0x10);
                                                /* subs #0x10 @0x35698 +
                                                 * strb @0x3569a */
        }
        return;                             /* b 0x356d2 @0x3569c */
    }
    if (kc == 0x23) {                       /* cmp/beq @0x3550a-c */
        int cnt, limit;
        if (d == 1) {                       /* cmp r1,#1 beq @0x3569e-a0 */
            if (m->g_122e06 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cnt = *m->g_122e06;             /* 0xfffff5f4 @0x356b0 */
        } else if (d == 2) {                /* cmp/beq @0x356a2-4 */
            if (m->g_120644 == NULL)
                return;
            cnt = *m->g_120644;             /* 0xfffff45c @0x356b4 */
        } else if (d == 0) {                /* movs r3,#0 + cmp r1,#0
                                             * beq @0x356a6-aa */
            if (m->g_123b48 == NULL)
                return;
            cnt = *m->g_123b48;             /* 0xfffff444 @0x356ac */
        } else {
            cnt = 0;                        /* movs r3,#0 @0x356a6 sin
                                             * load (bne @0x356aa) */
        }
        limit = (int)(int8_t)cnt - 0x10;    /* lsls/asrs @0x356bc-be + subs
                                             * #0x10 @0x356c2 */
        cur = m->g_10ea51;                  /* ldrb r0,[r1] @0x356c4 */
        if ((int)(int8_t)cur >= limit)      /* lsls/asrs/cmp/bge
                                             * @0x356c6-ca */
            return;                         /* b 0x356d2 @0x356d2 */
        m->g_10ea51 = (uint8_t)(cur + 0x10);
                                                /* adds #0x10 @0x356ce +
                                                 * strb @0x356d0 */
        return;
    }
    if (kc == 0x31) {                       /* cmp/beq @0x3551a-1e */
        if (m->sort_all_item_inven)         /* bl 0x65b78 @0x35684 (r0 = 0
                                             * @0x354d6) */
            m->sort_all_item_inven(0);
        return;                             /* b 0x356d2 @0x35688 */
    }
    if (kc == 0x33) {                       /* cmp/beq @0x35512-6 */
        if (d == 1)                         /* cmp r1,#1 beq @0x3565c-5e */
            m->g_10ea3a = 2;                /* movs r3,#2 @0x3566c + strb
                                             * @0x3566e */
        else if (d == 2)                    /* cmp/beq @0x35660-2 */
            m->g_10ea3a = 0;                /* strb r0,[r6] @0x35672 (r0 =
                                             * 0 @0x354d6) */
        else if (d == 0)                    /* movs r3,#1 @0x35664 + cmp
                                             * r1,#0 beq @0x35666-8 */
            m->g_10ea3a = 1;                /* strb r3,[r6] @0x3566e */
        m->g_10ea51 = 0;                    /* movs r3,#0 @0x35678 + strb
                                             * [r2] @0x3567a (GOT 0x796cc) */
        m->g_10ea3e = 0;                    /* ldr r2 = 0xfffff83c @0x3567c
                                             * + strb r3,[r2] @0x35680 (GOT
                                             * 0x796f0) */
        return;                             /* b 0x356d2 @0x35682 */
    }
}

/* inGameMenuItemInvenTouch @ELF 0x35d14..0x35fe4 (Ghidra 0x45d14).
 * push {r4-r7,lr}; sub sp,#0x1c; getTouchEvent bl 0x22e24 @0x35d18 (r5 =
 * struct touch); r4 = 0x4418e + pc(0x35d26) = 0x79eb4 (GOT base).
 * Prologo @0x35d1c-48: d = *(u8*)0x10ea3a (GOT 0x79730) ldrb @0x35d26
 * (ptr guardado en [sp,0x10]); array r7 segun el estado: byte d == 1 ->
 * GOT 0x7961c -> 0x122e08 stuffItemInven (0xfffff768 @0x35ff0), (s8)d ==
 * 2 -> GOT 0x79314 -> 0x120646 cardItemInven (0xfffff460 @0x35ff4), (s8)d
 * == 0 -> GOT 0x792e8 -> 0x123b4a mainItemInven (0xfffff434 @0x35ff8),
 * resto r7 = 0 (movs r7,#0 @0x35d36 + bne @0x35d3a).
 * readyTouchPress bl 0x22d60 @0x35d4a: t[0x10] != 0 -> epilogo @0x35fe2.
 * x = [r5] ldr @0x35d5c, y = [r5,#4] ldr @0x35d5e.
 * Loop 3 tabs @0x35d54-dca: isTouchInBox(x, y, 0x72 + 0x2d*i, 0x1b,
 * 0x28, 0x28) bl 0x22fac @0x35d68 (r6 = i, [sp,0xc] = 0x72 + 0x2d*i);
 * hit -> *0x10ea3a = i (strb r6/[r1] @0x35d7e/88/8e) + r5 = array de i
 * (i==0 -> GOT 0x792e8 mainItemInven @0x35d80, i==1 -> 0x7961c
 * stuffItemInven @0x35d86, i==2 -> 0x79314 cardItemInven @0x35d90) +
 * *0x10ea51 = 0 (movs r0,#0 @0x35d96 + strb [r6] @0x35d9c, GOT 0x796cc) +
 * *0x10ea3e = 0 (strb [r3] @0x35da0, GOT 0x796f0) + arr[0] (ldrsh [r5,0]
 * @0x35da4) < 0 -> epilogo; si no cola comun @0x35dac-dcc (r2 = 1, r3 =
 * GOT 0x79704 -> 0x10eddc; r0 = 0; ldrsb [r6,0] @0x35dc0 = (s8)cur = 0;
 * muls 0x6a @0x35dc6 + adds r5,r5,r2 + str [r3] @0x35dcc -> 0x10ea58);
 * SIN play; return.
 * Sort box @0x35ddc-fa: isTouchInBox(x, y, 0xa, 0x1b, 0x28, 0x28) bl
 * 0x22fac @0x35dea; hit -> sortAllItemInven(r0 = [sp,0x14] = 0, resultado
 * del ultimo isTouchInBox del loop de tabs) bl 0x65b78 @0x35df6 (PORTADA
 * shop.c); SIN play; return.
 * Grid 16 celdas @0x35dfe-e82: bx = 0x32*(i&3) + 0x21 (ands/muls/adds
 * @0x35e02-14), by = 0x28*(i>>2) + 0x65 (asrs/muls/adds @0x35e08-1a);
 * isTouchInBox(x, y, bx, by, 0x23, 0x23) bl 0x22fac @0x35e1e; hit ->
 * *0x10ea3e = (u8)i (lsls/lsrs/strb @0x35e2a-30, GOT 0x796f0) + cur =
 * (s8)*0x10ea51 (ldrsb [r5,0] @0x35e38) + nw = (u8)((u8)i +
 * ((s8)cur/16)*16) (idioma asrs 0x1f/lsrs 0x1c/adds/asrs 4/lsls 4
 * @0x35e3a-44, division C truncada + adds r2 @0x35e44 + u8 @0x35e46-4a) +
 * *0x10ea51 = nw (strb [r5] @0x35e4c) + *0x10ea4e = nw (strb @0x35e50,
 * GOT 0x796e8) + *0x10ea50 = nw (strb @0x35e56, GOT 0x796ec) + gate byte
 * crudo *(u8*)0x10ea3b == 1 (ldrb/lsls/asrs/cmp r1,#1/beq/b @0x35e5a-66,
 * GOT 0x7972c; r2 = (s8)gate = 1 queda para el str de la cola) + v =
 * *(s16*)(arr + 0x6a*(s8)nw) (lsls/asrs + movs r6,#0x6a + muls @0x35e68-6e
 * + ldrsh [r3,r7] @0x35e70): v < 0 -> epilogo; si no cola @0x35e78 +
 * b 0x35ede (str r2=1 en 0x10eddc + setButtonInfoIndex(0) @0x35ee2 +
 * setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x35ee8 + store 0x10ea58 con
 * cur = (s8) recargado ldrsb [r5,0] @0x35eee); SIN play; return.
 * Pagina arriba @0x35e84-efa: isPad bl 0x6c090 @0x35e84 (JNI -> hook);
 * bx = (pad != 0) ? *(int*)0x1ec184 + 0x78 (GOT 0x79214, screen_b del
 * port) : 0x11a (movs 0x8d + lsls 1 @0x35e96-8); bx -= 0x14 (subs
 * @0x35ea0); isTouchInBox(x, y, 0xb, bx, 0x28, 0x28) bl 0x22fac @0x35ea8
 * (r2 = 0xb @0x35ea6, r3 = bx); hit -> cur = *(u8*)0x10ea51 (ldrb @0x35eb4,
 * GOT 0x796cc): (s8)cur <= 0xf (lsls/asrs/cmp/bgt @0x35eb6-be) ->
 * epilogo; cur = (u8)(cur - 0x10) (subs @0x35ec0 + strb @0x35ec6) + v =
 * *(s16*)(arr + 0x6a*(s8)cur) (lsls/asrs + movs r6,#0x6a + muls @0x35ec8-ce
 * + ldrsh [r3,r7] @0x35ed0): v < 0 -> epilogo; si no cola @0x35ed8-f8
 * (r2 = 1, store con cur = (s8) recargado); SIN gate 0x10ea3b aqui; SIN
 * play; return.
 * Pagina abajo @0x35efc-f72: isPad bl 0x6c090 @0x35efc; bx igual;
 * isTouchInBox(x, y, 0xd1, bx, 0x28, 0x28) bl 0x22fac @0x35f20 (r2 = 0xd1
 * @0x35f1e, r3 = bx, w = h = 0x28); hit -> count segun d (byte d == 1 ->
 * **GOT 0x794a8 -> 0x122e06 stuffInvenMaxSize ldrb @0x35f4a (0xfffff5f4
 * @0x36020), (s8)d == 2 -> **GOT 0x79310 -> 0x120644 cardInvenMaxSize
 * (0xfffff45c @0x36024), (s8)d == 0 -> **GOT 0x792f8 -> 0x123b48
 * mainInvenMaxSize (0xfffff444 @0x3601c), resto movs r2,#0 @0x35f38 sin
 * load: count = 0) + limit = (s8)count - 0x10 (lsls/asrs @0x35f4e-50 +
 * subs @0x35f54) + cur ldrb @0x35f56: (s8)cur >= limit (cmp/bge
 * @0x35f5c-e) -> epilogo; cur = (u8)(cur + 0x10) (adds @0x35f60 + strb
 * @0x35f66) + v = *(s16*)(arr + 0x6a*(s8)cur) (muls @0x35f6e + ldrsh
 * @0x35f70 -> b 0x35ed2): v < 0 -> epilogo; si no cola @0x35ed8-f8; SIN
 * play; return.
 * Cierre @0x35f74-b4 (ldm r5!,{r0,r1} @0x35f76 recarga x,y del touch):
 * isTouchInBox(x, y, *(int*)0x1ec190 - 0x24 (GOT 0x791f8, scrwidth),
 * *(int*)0x1ec184 - (*(int*)0x1ec18c (GOT 0x79200, scrheight)/2) + 4
 * (asrs 1 @0x35f8a), 0x1f, 0x1f) bl 0x22fac @0x35f96; hit ->
 * setGamePlayStatus(4) bl 0x22850 @0x35fa0 + change(0x1c, r1 = r6 = 0)
 * bl 0x2cbb0 @0x35fa8 + play(0x1b, r1 = r6 = 0) bl 0x58a20 @0x35fb0;
 * return.
 * Miss rama biwt2 @0x35fb6-fde: *(int*)0x10eddc != 1 (GOT 0x79704) ->
 * epilogo; v = *(s16*)(arr + 0x6a*(s8)*(u8*)0x10ea51) (ldrb @0x35fc6 +
 * lsls/asrs + movs r2,#0x6a + muls @0x35fcc + ldrsh [r3,r7] @0x35fce): v
 * < 0 -> epilogo; si no buttonInfoWindowTouch2(*(int*)0x1ec188 + 0xa
 * (GOT 0x79210, screen_a), 0x1e) bl 0x35924 @0x35fde (PORTADA);
 * SIN play. */
void ingamemenu_iteminven_touch(InGameMenu *m)
{
    const uint8_t *t;
    const int16_t *arr;
    int x, y, ready, i, d, cur, pad, bx, nw, cnt, limit, v;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x35d5c */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x35d5e */
    d = m->g_10ea3a;                        /* ldrb r2,[r1] @0x35d26 (GOT
                                             * 0x79730) */
    arr = (d == 1) ? m->g_122e08            /* 0xfffff768 @0x35ff0 */
        : (d == 2) ? m->g_120646            /* 0xfffff460 @0x35ff4 */
        : (d == 0) ? m->g_123b4a            /* 0xfffff434 @0x35ff8 */
        : NULL;                             /* movs r7,#0 @0x35d36 */
    ready = (t[0x10] != 0);                 /* bl 0x22d60 @0x35d4a */
    if (ready != 0)
        return;                             /* cmp/beq/b @0x35d4e-52 */

    for (i = 0; i < 3; i++) {               /* r6 = i @0x35d54-dde */
        if (touch_in_box(x, y, 0x72 + 0x2d * i, 0x1b, 0x28, 0x28) != 0) {
                                            /* bl 0x22fac @0x35d68 */
            m->g_10ea3a = (uint8_t)i;       /* strb @0x35d7e/88/8e */
            arr = (i == 1) ? m->g_122e08    /* ldr r3 = 0xfffff768 @0x35d86 */
                : (i == 2) ? m->g_120646    /* 0xfffff460 @0x35d90 */
                : m->g_123b4a;              /* 0xfffff434 @0x35d80 */
            m->g_10ea51 = 0;                /* movs r0,#0 @0x35d96 + strb
                                             * [r6] @0x35d9c (GOT 0x796cc) */
            m->g_10ea3e = 0;                /* strb r0,[r3] @0x35da0 (GOT
                                             * 0x796f0) */
            if (arr == NULL)
                return;                     /* AVISO: slot siempre valido */
            if (arr[0] < 0)                 /* ldrsh r3,[r5,0] @0x35da4 +
                                             * cmp/bge @0x35da6-8 */
                return;                     /* b 0x35fe2 @0x35daa */
            ingamemenu_iteminven_tail(m, m->g_10ea3a, 0);
                                            /* movs r2,#1 @0x35dae + str
                                             * @0x35db2 + bl 0x29b5c
                                             * @0x35db4 + movs r0,#0x3e
                                             * @0x35db8 + bl 0x2cba0
                                             * @0x35dba + ldrsb [r6,0]
                                             * @0x35dc0 + muls @0x35dc6 +
                                             * adds/str @0x35dca-dcc */
            return;                         /* b 0x35fe2 @0x35dce */
        }
    }
    if (touch_in_box(x, y, 0xa, 0x1b, 0x28, 0x28) != 0) {
                                            /* bl 0x22fac @0x35dea */
        if (m->sort_all_item_inven)         /* ldr r0,[sp,0x14] @0x35df4 (= 0,
                                             * ultimo isTouchInBox) + bl
                                             * 0x65b78 @0x35df6 */
            m->sort_all_item_inven(0);
        return;                             /* b 0x35fe2 @0x35dfa */
    }
    for (i = 0; i < 0x10; i++) {            /* r6 @0x35dfe-e82 */
        int gx = 0x32 * (i & 3) + 0x21;     /* ands/muls/adds @0x35e02-14 */
        int gy = 0x28 * (i >> 2) + 0x65;    /* asrs/muls/adds @0x35e08-1a */
        if (touch_in_box(x, y, gx, gy, 0x23, 0x23) != 0) {
                                            /* bl 0x22fac @0x35e1e */
            m->g_10ea3e = (uint8_t)i;       /* lsls/lsrs/strb @0x35e2a-30
                                             * (GOT 0x796f0) */
            cur = m->g_10ea51;              /* ldrsb r3,[r5,0] @0x35e38 */
            nw = (uint8_t)((uint8_t)i +
                           ((int)(int8_t)cur / 16) * 16);
                                            /* idioma /16 trunc @0x35e3a-44 +
                                             * adds @0x35e44 + u8
                                             * @0x35e46-4a */
            m->g_10ea51 = nw;               /* strb r3,[r5] @0x35e4c */
            m->g_10ea4e = nw;               /* strb r3,[r2] @0x35e50 (GOT
                                             * 0x796e8) */
            m->g_10ea50 = nw;               /* strb r3,[r2] @0x35e56 (GOT
                                             * 0x796ec) */
            if (m->g_10ea3b != 1)           /* ldrb/cmp r1,#1/beq/b
                                             * @0x35e5a-66 (byte crudo,
                                             * GOT 0x7972c) */
                return;                     /* b 0x35fe2 @0x35e66 */
            if (arr == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = *(const int16_t *)((const char *)arr +
                                   0x6a * (int)(int8_t)nw);
                                            /* lsls/asrs + movs r6,#0x6a +
                                             * muls @0x35e68-6e + ldrsh
                                             * [r3,r7] @0x35e70 */
            if (v < 0)                      /* cmp/bge @0x35e72-4 */
                return;                     /* b 0x35fe2 @0x35e76 */
            ingamemenu_iteminven_tail(m, d, (int)(int8_t)nw);
                                            /* ldr r3 = 0xfffff850 @0x35e78 +
                                             * b 0x35ede: str r2,[r3]
                                             * @0x35ede (r2 = (s8)gate = 1) +
                                             * movs r0,#0 @0x35ee0 + bl
                                             * 0x29b5c @0x35ee2 + movs
                                             * r0,#0x3e @0x35ee6 + bl
                                             * 0x2cba0 @0x35ee8 + ldrsb
                                             * [r5,0] @0x35eee + muls
                                             * @0x35ef2 + adds/str
                                             * @0x35ef6-f8 */
            return;                         /* b 0x35fe2 @0x35efa */
        }
    }
    pad = (m->is_pad != NULL) ? m->is_pad() : 0;
                                            /* bl 0x6c090 @0x35e84 (JNI ->
                                             * hook) */
    bx = ((pad != 0) ? m->screen_b + 0x78 : 0x11a) - 0x14;
                                            /* ldr [r3] + adds #0x78
                                             * @0x35e8c-92 / movs 0x8d +
                                             * lsls 1 @0x35e96-8 + subs
                                             * #0x14 @0x35ea0 */
    if (touch_in_box(x, y, 0xb, bx, 0x28, 0x28) != 0) {
                                            /* movs r2,#0xb @0x35ea6 + bl
                                             * 0x22fac @0x35ea8 */
        cur = m->g_10ea51;                  /* ldrb r3,[r5] @0x35eb4 */
        if ((int)(int8_t)cur <= 0xf)        /* lsls/asrs/cmp/bgt
                                             * @0x35eb6-be */
            return;                         /* b 0x35fe2 @0x35ebe */
        m->g_10ea51 = (uint8_t)(cur - 0x10);
                                            /* subs #0x10 @0x35ec0 + strb
                                             * @0x35ec6 */
        if (arr == NULL)
            return;                         /* AVISO: slot siempre valido */
        v = *(const int16_t *)((const char *)arr +
                               0x6a * (int)(int8_t)(uint8_t)(cur - 0x10));
                                            /* lsls/asrs @0x35ec8-ca + movs
                                             * r6,#0x6a @0x35ecc + muls
                                             * @0x35ece + ldrsh [r3,r7]
                                             * @0x35ed0 */
        if (v < 0)                          /* cmp/bge @0x35ed2-4 */
            return;                         /* b 0x35fe2 @0x35ed6 */
        ingamemenu_iteminven_tail(m, d, (int)(int8_t)(uint8_t)(cur - 0x10));
                                            /* ldr r3 = 0xfffff850 @0x35ed8 +
                                             * movs r2,#1 @0x35eda + str
                                             * @0x35ede + bl 0x29b5c
                                             * @0x35ee2 + bl 0x2cba0
                                             * @0x35ee8 + ldrsb/muls/adds/
                                             * str @0x35eee-f8 */
        return;                             /* b 0x35fe2 @0x35efa */
    }
    pad = (m->is_pad != NULL) ? m->is_pad() : 0;
                                            /* bl 0x6c090 @0x35efc */
    bx = ((pad != 0) ? m->screen_b + 0x78 : 0x11a) - 0x14;
                                            /* @0x35f04-18 */
    if (touch_in_box(x, y, 0xd1, bx, 0x28, 0x28) != 0) {
                                            /* movs r2,#0xd1 @0x35f1e + bl
                                             * 0x22fac @0x35f20 */
        if (d == 1) {                       /* cmp r2,#1 beq @0x35f30-2 */
            if (m->g_122e06 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cnt = *m->g_122e06;             /* 0xfffff5f4 @0x36020 */
        } else if (d == 2) {                /* cmp/beq @0x35f34-6 */
            if (m->g_120644 == NULL)
                return;
            cnt = *m->g_120644;             /* 0xfffff45c @0x36024 */
        } else if (d == 0) {                /* movs r2,#0 + cmp r3,#0 bne
                                             * @0x35f38-3c */
            if (m->g_123b48 == NULL)
                return;
            cnt = *m->g_123b48;             /* 0xfffff444 @0x3601c */
        } else {
            cnt = 0;                        /* movs r2,#0 @0x35f38 sin
                                             * load */
        }
        limit = (int)(int8_t)cnt - 0x10;    /* lsls/asrs @0x35f4e-50 + subs
                                             * #0x10 @0x35f54 */
        cur = m->g_10ea51;                  /* ldrb r3,[r5] @0x35f56 */
        if ((int)(int8_t)cur >= limit)      /* lsls/asrs/cmp/bge
                                             * @0x35f58-e */
            return;                         /* b 0x35fe2 @0x35f5e */
        m->g_10ea51 = (uint8_t)(cur + 0x10);
                                            /* adds #0x10 @0x35f60 + strb
                                             * @0x35f66 */
        if (arr == NULL)
            return;                         /* AVISO: slot siempre valido */
        v = *(const int16_t *)((const char *)arr +
                               0x6a * (int)(int8_t)(uint8_t)(cur + 0x10));
                                            /* lsls/asrs @0x35f68-6a + movs
                                             * r6,#0x6a @0x35f6c + muls
                                             * @0x35f6e + ldrsh [r3,r7]
                                             * @0x35f70 -> b 0x35ed2 */
        if (v < 0)                          /* cmp/bge @0x35ed2-4 */
            return;                         /* b 0x35fe2 @0x35ed6 */
        ingamemenu_iteminven_tail(m, d, (int)(int8_t)(uint8_t)(cur + 0x10));
                                            /* cola @0x35ed8-f8 */
        return;                             /* b 0x35fe2 @0x35efa */
    }
    if (touch_in_box(x, y,
                     m->scrwidth - 0x24,
                     m->screen_b - m->scrheight / 2 + 4,
                     0x1f, 0x1f) != 0) {    /* ldm r5!,{r0,r1} @0x35f76 +
                                             * bl 0x22fac @0x35f96 (GOT
                                             * 0x791f8/0x79214/0x79200) */
        m->pending_play_status = 4;         /* movs r0,#4 @0x35f9e + bl
                                             * 0x22850 @0x35fa0 */
        ingamemenu_change(m, 0x1c, 0);      /* adds r1,r6,#0 @0x35fa4 (r6 =
                                             * 0 @0x35f24) + movs r0,#0x1c
                                             * @0x35fa6 + bl 0x2cbb0
                                             * @0x35fa8 */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x35fac + adds
                                             * r1,r6,#0 @0x35fae + bl
                                             * 0x58a20 @0x35fb0 */
        return;                             /* b 0x35fe2 @0x35fb4 */
    }
    if (m->g_10eddc != 1)                   /* ldr r3,[r3] cmp/bne
                                             * @0x35fb6-be (GOT 0x79704) */
        return;
    if (arr == NULL)
        return;                             /* AVISO: slot siempre valido */
    v = *(const int16_t *)((const char *)arr +
                           0x6a * (int)(int8_t)m->g_10ea51);
                                            /* ldr r3 = 0xfffff818 @0x35fc0 +
                                             * ldrb @0x35fc6 + lsls/asrs +
                                             * movs r2,#0x6a @0x35fc2 + muls
                                             * @0x35fcc + ldrsh [r3,r7]
                                             * @0x35fce */
    if (v < 0)                              /* cmp/blt @0x35fd0-2 */
        return;                             /* b 0x35fe2 @0x35fd2 */
    if (m->button_info_window_touch2)       /* ldr r3 = 0xfffff35c @0x35fd4 +
                                             * movs r1,#0x1e @0x35fd6 + ldr
                                             * r0,[r3] @0x35fda + adds
                                             * r0,#0xa @0x35fdc + bl
                                             * 0x35924 @0x35fde (GOT
                                             * 0x79210 -> 0x1ec188) */
        m->button_info_window_touch2(m->screen_a + 0xa, 0x1e);
}

/* inGameMenuEquipItemKey @ELF 0x3571c..0x35922. Prologo: dispatcher
 * @0x35726-34: *0x10eddc == 1 -> buttonInfoWindowKey bl 0x350f4
 * @0x35736 + epilogo; ==2 o ==0 -> sigue @0x3573c; resto -> epilogo.
 * Gate bKey @0x3573c-46: *(u8*)0x1066f8 == 0 -> epilogo; *0x10eddc = 0
 * (movs r1,#0 @0x3574a + str r1,[r2] @0x3574c); kc = *(int*)0x1066f4
 * @0x3574e-50. Dispatch (arbol adds/beq/blt/bgt @0x35752-0x357a4):
 *   -1/0x32 -> UP @0x357a6: cur = *(u8*)0x10ea3e ldrb @0x357aa;
 *     (s8)cur > 7 (lsls/asrs/cmp/bls @0x357ac-b4) -> epilogo; switch
 *     case_uqi (tabla eqkey_up_tbl @0x357ba); store comun strb
 *     @0x35900. Mapping cur -> nuevo: {+5,+5,+5,-3,-2,-2,=1,-3} =
 *     [5,6,7,0,2,3,1,4].
 *   -2/0x38 -> DOWN @0x357d2: igual con eqkey_down_tbl @0x357e6;
 *     mapping {-5,+3,+2,+2,-5,=6,=6,=6} = [3,6,4,5,7,0,1,2] (inversa
 *     exacta de UP).
 *   -3/0x34 -> LEFT @0x357fe: cur > 7 (cmp/bls @0x35806-a) ->
 *     epilogo; r0 = 1 << (s8)cur @0x35810-12; tst 0xe0 @0x35816 ->
 *     cur 5,6,7 @0x35840-4a: cur==5 -> 7, resto (u8)(cur-1);
 *     tst 0x18 @0x3581c -> cur 3,4 @0x35832-3a: idioma subs r1,#3;
 *     subs r3,r1,#1; sbcs; movs r3,#4; subs r1,r3,r1 = 4-(cur-3)
 *     (swap 3<->4) + strb @0x3583c + epilogo; resto (cur 0,1,2)
 *     @0x35820-30: cur==0 -> 2 (movs r2,#2 @0x35824 + beq @0x35828),
 *     resto (u8)(cur-1) @0x3582a-30; store comun strb @0x3584c.
 *   -4/0x36 -> RIGHT @0x35850: cur > 7 (cmp/bhi @0x35858-5c) ->
 *     epilogo; tst 0xe0 @0x35866 -> cur 5,6,7 @0x35886-90: cur==7 ->
 *     5 (movs r3,#5 @0x35886 + beq @0x3588a), resto (u8)(cur+1)
 *     @0x3588c-90; ands 0x18 @0x3586c -> cur 3,4 @0x3587a-80: idioma
 *     subs r1,#4; subs r3,r1,#1; sbcs; adds r1,#3 = swap 3<->4 +
 *     strb @0x35882 + epilogo; resto (cur 0,1,2) @0x35870-90: cur==2
 *     -> 0 (r3 = 0, resultado del ands @0x3586c, via b 0x35878 ->
 *     strb @0x35892), resto (u8)(cur+1) @0x3588c-90; store comun
 *     strb r3,[r5] @0x35892.
 *   -5/0x35 -> confirmar @0x35896: r5 = &0x10ea3e, r6 = 0x6a, r7 =
 *     &0x11e872; cur = ldrb + (s8) @0x3589e-a4; v = ldrsh
 *     [0x11e872 + 0x6a*(s8)cur] (muls @0x358a8 + ldrsh @0x358aa):
 *     v < 0 -> getItemList(r0 = (s8)cur residual) bl 0x643b4 @0x358b0
 *     + setPopupType(0xb) bl 0x29e14 @0x358b4-b6 + b 0x358da (play);
 *     v >= 0 -> *0x10eddc = 1 (movs r3,#1 + str r3,[r2] @0x358bc-be,
 *     r2 = &0x10eddc intacto del prologo) + setButtonInfoIndex(0) bl
 *     0x29b5c @0x358c0-c2 + setDrawItemInfoStartY(0x3e) bl 0x29e04
 *     @0x358c6-c8 (-> 0x10eaf8) + *0x10ea58 = 0x11e872 + 0x6a*(s8)cur
 *     (ldrsb r2,[r5,0] @0x358ce + muls @0x358d2 + adds @0x358d6 + str
 *     @0x358d8); AMBAS rutas -> play(0x1b,0) (movs r0,#0x1b @0x358da +
 *     movs r1,#0 @0x358e8 + bl 0x58a20 @0x358ea).
 *   -0x10/0x30 -> cerrar @0x358de: change(0x1c,0) bl 0x2cbb0 @0x358e2
 *     + play(0x1c,0) (cae en 0x358e8-ea).
 *   0x23 -> ciclo @0x358f0: r3 = &0x10e98b (GOT 0xfffff874 -> 0x79728);
 *     *0x10e98b == 2 -> strb r1 (= 0, del prologo @0x3574a) @0x358fa;
 *     resto adds r2,#1 @0x358fe + strb @0x35900. Ciclo 0->1->2->0. */
void ingamemenu_equipitem_key(InGameMenu *m)
{
    int kc, cur, v;

    if (m->g_10eddc == 1) {                 /* ldr/cmp/beq @0x35726-2a */
        if (m->button_info_window_key)      /* bl 0x350f4 @0x35736 */
            m->button_info_window_key();
        return;                             /* b 0x35902 @0x3573a */
    }
    if (m->g_10eddc != 0 && m->g_10eddc != 2)
        return;                             /* cmp/beq/b @0x3572c-34 */
    if (m->bkey_1066f8 == NULL)
        return;                             /* AVISO: slot siempre valido */
    if (*m->bkey_1066f8 == 0)               /* ldrb/cmp/bne @0x35740-6 */
        return;                             /* b 0x35902 @0x35746 */
    m->g_10eddc = 0;                        /* movs r1,#0 @0x3574a + str
                                             * r1,[r2] @0x3574c */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x3574e-50 */

    if (kc == 0x23) {                       /* cmp/beq @0x35752-6 ->
                                             * 0x358f0 */
        if (m->g_10e98b == 2)               /* ldrb/cmp/bne @0x358f4-fe */
            m->g_10e98b = 0;                /* strb r1 (=0) @0x358fa */
        else
            m->g_10e98b = (uint8_t)(m->g_10e98b + 1);
                                            /* adds r2,#1 @0x358fe + strb
                                             * @0x35900 */
        return;                             /* b 0x35902 @0x358fc */
    }
    if (kc == -1 || kc == 0x32) {           /* UP @0x357a6 */
        cur = m->g_10ea3e;                  /* ldrb r2,[r3] @0x357aa */
        if (cur > 7)                        /* lsls/asrs/cmp/bls
                                             * @0x357ac-b4 */
            return;                         /* b 0x35902 @0x357b4 */
        switch (eqkey_up_tbl[cur]) {        /* bl 0x6e990 @0x357b6 +
                                             * tabla @0x357ba */
        case 4:                             /* -> 0x357c2 */
            cur += 5;                       /* adds r2,#5 */
            break;
        case 6:                             /* -> 0x357c6 */
            cur -= 3;                       /* subs r2,#3 */
            break;
        case 8:                             /* -> 0x357ca */
            cur -= 2;                       /* subs r2,#2 */
            break;
        case 10:                            /* -> 0x357ce */
            cur = 1;                        /* movs r2,#1 */
            break;
        }
        m->g_10ea3e = (uint8_t)cur;         /* strb r2,[r3] @0x35900 */
        return;                             /* b 0x35902 @0x35900 */
    }
    if (kc == -2 || kc == 0x38) {           /* DOWN @0x357d2 */
        cur = m->g_10ea3e;                  /* ldrb r2,[r3] @0x357d6 */
        if (cur > 7)                        /* @0x357d8-e0 */
            return;
        switch (eqkey_down_tbl[cur]) {      /* bl 0x6e990 @0x357e2 +
                                             * tabla @0x357e6 */
        case 4:                             /* -> 0x357ee */
            cur -= 5;                       /* subs r2,#5 */
            break;
        case 6:                             /* -> 0x357f2 */
            cur += 3;                       /* adds r2,#3 */
            break;
        case 8:                             /* -> 0x357f6 */
            cur += 2;                       /* adds r2,#2 */
            break;
        case 10:                            /* -> 0x357fa */
            cur = 6;                        /* movs r2,#6 */
            break;
        }
        m->g_10ea3e = (uint8_t)cur;         /* strb @0x35900 */
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* LEFT @0x357fe */
        cur = m->g_10ea3e;                  /* ldrb r3,[r2] @0x35802;
                                             * r4 = &0x10ea3e @0x35804 */
        if (cur > 7)                        /* cmp/bls @0x35806-a */
            return;                         /* b 0x35902 @0x3580a */
        if ((1 << cur) & 0xe0) {            /* lsls r0,r1 + movs
                                             * r5,#0xe0 + tst/bne
                                             * @0x35810-18 (cur 5,6,7) */
            if (cur == 5)                   /* movs r2,#7 @0x35840 + cmp
                                             * r1,#5 + beq @0x35842-4 */
                cur = 7;
            else
                cur = (uint8_t)(cur - 1);   /* subs r3,#1 @0x35846 +
                                             * lsls/lsrs @0x35848-4a */
        } else if ((1 << cur) & 0x18) {     /* movs r5,#0x18 + tst/bne
                                             * @0x3581a-1e (cur 3,4) */
            cur = 4 - (cur - 3);            /* subs r1,#3 @0x35832 +
                                             * subs/sbcs @0x35834-6 +
                                             * movs r3,#4 + subs r1,r3,r1
                                             * @0x35838-3a = 4-(cur-3) */
        } else {                            /* cur 0,1,2 @0x35820-30 */
            if (cur == 0)                   /* movs r2,#2 @0x35824 + cmp
                                             * r3,#0 + beq @0x35826-8 */
                cur = 2;
            else
                cur = (uint8_t)(cur - 1);   /* subs r3,#1 @0x3582a +
                                             * lsls/lsrs r2,r5 (=0x18)
                                             * @0x3582c-30 */
        }
        m->g_10ea3e = (uint8_t)cur;         /* strb @0x3584c (ramas
                                             * 0xe0/0,1,2) o @0x3583c
                                             * (rama 0x18) + b 0x35902 */
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* RIGHT @0x35850 */
        cur = m->g_10ea3e;                  /* ldrb r2,[r0] @0x35854;
                                             * r5 = &0x10ea3e @0x35856 */
        if (cur > 7)                        /* cmp/bhi @0x35858-5c */
            return;                         /* b 0x35902 @0x3585a */
        if ((1 << cur) & 0xe0) {            /* lsls r4 + movs
                                             * r3,#0xe0 + tst/bne
                                             * @0x35860-8 (cur 5,6,7) */
            if (cur == 7)                   /* movs r3,#5 @0x35886 + cmp
                                             * r1,#7 + beq @0x35888-a */
                cur = 5;
            else
                cur = (uint8_t)(cur + 1);   /* adds r3,r2,#1 @0x3588c +
                                             * lsls/lsrs @0x3588e-90 */
        } else if ((1 << cur) & 0x18) {     /* movs r3,#0x18 + ands/bne
                                             * @0x3586a-6e (cur 3,4) */
            cur = 4 - (cur - 3);            /* subs r1,#4 @0x3587a +
                                             * subs/sbcs @0x3587c-e +
                                             * adds r1,#3 @0x35880 = swap
                                             * 3<->4 (3->4, 4->3) */
        } else {                            /* cur 0,1,2 @0x35870-90 */
            if (cur == 2)                   /* lsls/beq (muerto)
                                             * @0x35870-2 + cmp r1,#2
                                             * @0x35874 + bne @0x35876 +
                                             * b 0x35878 -> 0x35892 */
                cur = 0;                    /* r3 = 0, resultado del
                                             * ands @0x3586c */
            else
                cur = (uint8_t)(cur + 1);   /* adds r3,r2,#1 @0x3588c +
                                             * lsls/lsrs @0x3588e-90 */
        }
        m->g_10ea3e = (uint8_t)cur;         /* strb r3,[r5] @0x35892
                                             * (o @0x35882 rama 0x18) +
                                             * b 0x35902 */
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* confirmar @0x35896 */
        if (m->g_11e872 == NULL)
            return;                         /* AVISO: slot siempre valido */
        cur = m->g_10ea3e;                  /* ldrb r0,[r5] @0x3589e +
                                             * lsls/asrs @0x358a2-a4 */
        v = *(const int16_t *)((const char *)m->g_11e872 +
                               0x6a * (int)(int8_t)cur);
                                            /* adds r3,r6,#0 (r6=0x6a
                                             * @0x35898) + muls r3,r0,r3
                                             * @0x358a8 + ldrsh r3,[r3,r7]
                                             * @0x358aa */
        if (v < 0) {                        /* cmp/bge @0x358ac-b0 */
            if (m->get_item_list)           /* bl 0x643b4 @0x358b0 (r0 =
                                             * (s8)cur residual) */
                m->get_item_list((int)(int8_t)cur);
            call_set_popup_type(m, 0xb);    /* movs r0,#0xb @0x358b4 + bl
                                             * 0x29e14 @0x358b6 */
            do_play(m, 0x1b, 0);            /* movs r0,#0x1b @0x358da + b
                                             * 0x358e8 + movs r1,#0
                                             * @0x358e8 + bl 0x58a20
                                             * @0x358ea */
            return;                         /* b 0x35902 @0x358ee */
        }
        m->g_10eddc = 1;                    /* movs r3,#1 @0x358bc + str
                                             * r3,[r2] @0x358be (r2 =
                                             * &0x10eddc del prologo) */
        set_button_info_index(m, 0);        /* movs r0,#0 @0x358c0 + bl
                                             * 0x29b5c @0x358c2 */
        set_draw_item_info_start_y(m, 0x3e);    /* movs r0,#0x3e @0x358c6
                                                 * + bl 0x29e04 @0x358c8
                                                 * (-> 0x10eaf8) */
        m->g_10ea58 = 0x11e872 + 0x6a * (int)(int8_t)m->g_10ea3e;
                                            /* movs r2,#0 @0x358cc + ldrsb
                                             * r2,[r5,r2] @0x358ce + ldr
                                             * r3 = 0xfffff770 @0x358d0 +
                                             * muls r6,r2,r6 @0x358d2 +
                                             * adds r7,r6,r7 @0x358d6 +
                                             * str r7,[r3] @0x358d8 */
        do_play(m, 0x1b, 0);                /* @0x358da-ea */
        return;
    }
    if (kc == -0x10 || kc == 0x30) {        /* cerrar @0x358de */
        ingamemenu_change(m, 0x1c, 0);      /* movs r0,#0x1c @0x358de +
                                             * movs r1,#0 @0x358e0 + bl
                                             * 0x2cbb0 @0x358e2 */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x358e6 +
                                             * cae en 0x358e8-ea (bl
                                             * 0x58a20 @0x358ea) */
        return;                             /* b 0x35902 @0x358ee */
    }
}

/* inGameMenuEquipItemTouch @ELF 0x36034..0x36194. Prologo: getTouchEvent
 * bl 0x22e24 @0x36038 (r6 = struct touch); readyTouchPress bl 0x22d60
 * @0x36042: t[0x10] != 0 -> epilogo @0x36170. r5 = retorno de
 * readyTouchPress (0) = INDICE DE LOOP: i = r5 = 0..8 (adds r5,#1 +
 * cmp #9 + bne 0x36052 @0x36108-0c); i==4 -> continue (cmp r5,#4 + beq
 * 0x36108 @0x36052-4). Por iteracion: col = i%3 (blx 0x6ea94
 * __aeabi_idivmod, r1 = resto @0x3606e-74); tbl = (u32)(i-3) <= 2 ->
 * (s8)[0x777e8 + i] (subs r3,r5,#3 + cmp/bhi @0x36058-5e + ldrb + sign
 * extend @0x36060-6, tabla eqtouch_tbl @0x777e8); bx = 0x29*(i%3) +
 * 0x43 + tbl (muls/adds @0x36072-7c, [sp,0xc]); row = i/3 (blx 0x6e9b8
 * __divsi3 @0x36082); by = 0x2c*(i/3) + 0x3c (muls/adds @0x36086-98);
 * idx = [sp,8]: str r5 (= i) @0x3608a + si i > 4 (ble @0x3608c-e) ->
 * [sp,8] = i-1 @0x36090-2 -> idx = (i <= 4) ? i : i-1. Caja:
 * isTouchInBox(x, y, bx - 5 (subs @0x360a6), by, 0x22, 0x28) bl 0x22fac
 * @0x360aa. Cajas resultantes (x0, y0): i=0 (62,60), i=1 (103,60), i=2
 * (144,60), i=3 (30,104), i=5 (176,104), i=6 (62,148), i=7 (103,148),
 * i=8 (144,148) - grid 3x3 con hueco central.
 * Hit @0x360b2-06: *0x10ea3e = (u8)idx (lsls/lsrs/strb @0x360ba-c0) +
 * *0x10ea58 = 0x11e872 + 0x6a*(s8)idx (r6 = &0x11e872 @0x360ce, muls
 * @0x360ca, adds/str @0x360d0-2, ANTES del check) + v = ldrsh
 * [0x11e872 + 0x6a*(s8)idx] @0x360d4: v < 0 -> getItemList(r0 = (s8)idx
 * residual) bl 0x643b4 @0x360da + setPopupType(0xb) bl 0x29e14
 * @0x360de-e0 + b 0x36136 (play); v >= 0 -> *0x10eddc = 1 (movs r2,#1 +
 * str @0x360e8-ee) + setButtonInfoIndex(0) bl 0x29b5c @0x360f0 +
 * setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x360f6 (-> 0x10eaf0) +
 * *0x10ea58 = 0x11e872 + 0x6a*(s8)cursor (ldrsb r3,[r7,0] @0x360fc +
 * muls @0x36100 + adds/str @0x36102-4, mismo valor) + b 0x36136; AMBAS
 * rutas -> play(0x1b,0) @0x36136-3a.
 * Cierre @0x3610e-32 (tras las 9 misses): ldm r6!,{r0,r1} @0x36110
 * recarga x,y del touch; isTouchInBox(x, y, *(int*)0x1ec190 - 0x28 (GOT
 * 0xfffff344 -> 0x791f8, scrwidth), 0, 0x28, 0x28) bl 0x22fac @0x36120
 * - esquina superior derecha; hit -> setGamePlayStatus(4) bl 0x22850
 * @0x3612a + change(0x1c,0) bl 0x2cbb0 @0x36132 + (cae a 0x36136)
 * play(0x1b,0).
 * Miss/biwt2 @0x36140-6c: *0x10eddc != 1 -> epilogo SIN play; cur =
 * ldrb [0x10ea3e] + (s8) @0x36154-8; v = ldrsh [0x11e872 +
 * 0x6a*(s8)cur] @0x3615a-5c: v < 0 -> epilogo; si no
 * buttonInfoWindowTouch2(*(int*)0x1ec188 + 0xa (GOT 0xfffff35c ->
 * 0x79210, screen_a), 0x1e) bl 0x35924 @0x3616c; SIN play. */
void ingamemenu_equipitem_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, ready, i, cur, v;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r6] @0x3609c */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r6,#4] @0x3609e */
    ready = (t[0x10] != 0);                 /* bl 0x22d60 @0x36042 */
    if (ready != 0)
        return;                             /* cmp/beq/b @0x36046-4a */

    for (i = 0; i < 9; i++) {               /* r5 = i @0x3604e-0x3610c */
        int col, tbl, bx, by, idx;

        if (i == 4)                         /* cmp r5,#4 + beq
                                             * @0x36052-4 (hueco central) */
            continue;                       /* b 0x36108 */
        col = i % 3;                        /* blx 0x6ea94 (r1 = resto)
                                             * @0x3606e-74 */
        tbl = ((unsigned)(i - 3) <= 2u)     /* subs r3,r5,#3 + cmp/bhi
                                             * @0x36058-5e (i 3,4,5) */
            ? eqtouch_tbl[i]                /* ldrb [r3,#0xc] + (s8)
                                             * @0x36060-6 (0x777e8 + i) */
            : 0;                            /* movs r1,#0 + str [sp,8]
                                             * @0x36056-5a */
        bx = 0x29 * col + 0x43 + tbl;       /* muls r2,r1,r2 + adds #0x43
                                             * + adds r2,r2,r3
                                             * @0x36072-7c */
        by = 0x2c * (i / 3) + 0x3c;         /* blx 0x6e9b8 (r0 = cociente)
                                             * @0x36082 + muls/adds
                                             * @0x36086-98 */
        idx = (i <= 4) ? i : i - 1;         /* str r5,[sp,8] @0x3608a +
                                             * ble @0x3608c-e + subs/str
                                             * @0x36090-2 */
        if (touch_in_box(x, y, bx - 5, by, 0x22, 0x28) != 0) {
                                            /* subs r2,#5 @0x360a6 + bl
                                             * 0x22fac @0x360aa */
            if (m->g_11e872 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cur = idx;                      /* ldr r1,[sp,8] @0x360b4 */
            m->g_10ea3e = (uint8_t)cur;     /* lsls/lsrs/strb
                                             * @0x360ba-c0 */
            m->g_10ea58 = 0x11e872 + 0x6a * (int)(int8_t)cur;
                                            /* muls r3,r0,r3 @0x360ca +
                                             * adds r2,r3,r6 @0x360d0 +
                                             * str r2,[r5] @0x360d2 (antes
                                             * del check) */
            v = *(const int16_t *)((const char *)m->g_11e872 +
                                   0x6a * (int)(int8_t)cur);
                                            /* ldrsh r3,[r3,r6]
                                             * @0x360d4 */
            if (v < 0) {                    /* cmp/bge @0x360d6-d8 */
                if (m->get_item_list)       /* bl 0x643b4 @0x360da (r0 =
                                             * (s8)idx residual) */
                    m->get_item_list((int)(int8_t)cur);
                call_set_popup_type(m, 0xb);    /* movs r0,#0xb @0x360de +
                                                 * bl 0x29e14 @0x360e0 */
                do_play(m, 0x1b, 0);        /* b 0x36136 @0x360e4 + bl
                                             * 0x58a20 @0x3613a */
                return;                     /* b 0x36170 @0x3613e */
            }
            m->g_10eddc = 1;                /* movs r2,#1 @0x360e8 + str
                                             * @0x360ee */
            set_button_info_index(m, 0);    /* movs r0,#0 @0x360ea + bl
                                             * 0x29b5c @0x360f0 */
            set_draw_item_info_start_y2(m, 0x3e);   /* movs r0,#0x3e
                                                     * @0x360f4 + bl
                                                     * 0x2cba0 @0x360f6
                                                     * (-> 0x10eaf0) */
            m->g_10ea58 = 0x11e872 + 0x6a * (int)(int8_t)m->g_10ea3e;
                                            /* movs r3,#0 @0x360fa + ldrsb
                                             * r3,[r7,r3] @0x360fc + muls
                                             * @0x36100 + adds r6,r3,r6
                                             * @0x36102 + str r6,[r5]
                                             * @0x36104 */
            do_play(m, 0x1b, 0);            /* b 0x36136 @0x36106 + bl
                                             * 0x58a20 @0x3613a */
            return;                         /* b 0x36170 @0x3613e */
        }
    }
    if (touch_in_box(x, y, m->scrwidth - 0x28, 0, 0x28, 0x28) != 0) {
                                            /* ldm r6!,{r0,r1} @0x36110 +
                                             * subs r2,#0x28 @0x3611c +
                                             * bl 0x22fac @0x36120 */
        m->pending_play_status = 4;         /* movs r0,#4 @0x36128 + bl
                                             * 0x22850 @0x3612a */
        ingamemenu_change(m, 0x1c, 0);      /* movs r0,#0x1c @0x3612e +
                                             * movs r1,#0 @0x36130 + bl
                                             * 0x2cbb0 @0x36132 */
        do_play(m, 0x1b, 0);                /* cae en 0x36136-3a */
        return;                             /* b 0x36170 @0x3613e */
    }
    if (m->g_10eddc != 1)                   /* ldr/cmp/bne @0x36140-8 */
        return;                             /* SIN play */
    if (m->g_11e872 == NULL)
        return;                             /* AVISO: slot siempre valido */
    v = *(const int16_t *)((const char *)m->g_11e872 +
                           0x6a * (int)(int8_t)m->g_10ea3e);
                                            /* ldrb r2,[r2] @0x36154 +
                                             * lsls/asrs @0x36156-8 + muls
                                             * @0x3615a + ldrsh [r2,r3]
                                             * @0x3615c */
    if (v < 0)                              /* cmp/blt @0x3615e-60 */
        return;                             /* b 0x36170 @0x36160 */
    if (m->button_info_window_touch2)       /* ldr r3 = 0xfffff35c
                                             * @0x36162 + movs r1,#0x1e
                                             * @0x36164 + ldr r0,[r3]
                                             * @0x36168 + adds r0,#0xa
                                             * @0x3616a + bl 0x35924
                                             * @0x3616c */
        m->button_info_window_touch2(m->screen_a + 0xa, 0x1e);
}

/* inGameMenuStashKey @ELF 0x3c3a4..0x3c7de (Ghidra 0x4c3a4).
 * push {r3-r7,lr}; r3 = 0x3db06 + pc(0x3c3ae) = 0x79eb4 (GOT base).
 * Prologo @0x3c3a6-412: d = *(u8*)0x10ea3a (GOT 0x79730) ldrb @0x3c3ae
 * (ptr en r6); rows r1 y array r5 segun el estado:
 *   byte d == 1 (cmp/beq @0x3c3b4-6) -> count **(GOT 0x794a8 ->
 *   0x122e06 stuffInvenMaxSize) ldrb @0x3c3de; rows = (u8)((s8)count/4)
 *   (idioma asrs 0x1f/lsrs 0x1e/adds/asrs 2 @0x3c3e4-ee, division C
 *   truncada); r5 = *(GOT 0x7961c -> 0x122e08 stuffItemInven) @0x3c3f0.
 *   (s8)d == 2 (@0x3c3b8-ba) -> count **(GOT 0x79310 -> 0x120644
 *   cardInvenMaxSize) @0x3c3f8; rows idem @0x3c3fe-40a; r5 = *(GOT
 *   0x79314 -> 0x120646 cardItemInven) @0x3c406.
 *   (s8)d == 0 (@0x3c3bc-be) -> count **(GOT 0x792f8 -> 0x123b48
 *   mainInvenMaxSize) @0x3c3c4; rows idem @0x3c3ca-d6; r5 = *(GOT
 *   0x792e8 -> 0x123b4a mainItemInven) @0x3c3d6.
 *   resto -> rows = 0 (movs r1,#0 @0x3c410), r5 = 0 @0x3c412.
 * Dispatcher @0x3c414-2c: w = *(int*)0x10eddc (simpleInfoStatus, GOT
 *   0x79704): w == 1 -> buttonInfoWindowKey bl 0x350f4 @0x3c428 (PORTADA
 *   shop.c) + epilogo; w == 2 o 0 -> sigue; resto -> epilogo @0x3c7de.
 * Gate bKey @0x3c42e-42: *(u8*)0x1066f8 (GOT 0x79254) == 0 -> epilogo;
 *   *(int*)0x10eddc = 0 (movs r4,#0 @0x3c43c + str r4,[r7] @0x3c43e; r4
 *   = 0 se conserva para el cierre y el 0x39); kc = *(int*)0x1066f4
 *   (GOT 0x79258) @0x3c440-2.
 * Dispatch kc (arbol adds/beq/blt/bgt @0x3c444-0x3c4a2):
 *   -1 / 0x32 -> UP @0x3c4a4      -2 / 0x38 -> DOWN @0x3c4de
 *   -3 / 0x34 -> LEFT @0x3c52a    -4 / 0x36 -> RIGHT @0x3c582
 *   -5 / 0x35 -> CONFIRM @0x3c600 -0x10 / 0x30 -> CLOSE @0x3c6bc
 *   0x23 -> @0x3c77c              0x2a -> @0x3c752
 *   0x33 -> sortAllItemInven(1) bl 0x65b78 @0x3c718-1a (SIN play)
 *   0x39 -> toggle de vista @0x3c720
 *   0x31 -> ciclo de tab @0x3c6e6 (gate *0xdd08e != 0)
 *   resto -> epilogo @0x3c7de.
 * Cola comun UP/DOWN/LEFT/RIGHT: cur recargado (ldrsb/ldrb) ->
 *   *(u8*)0x10ea3e (tab1, GOT 0xfffff83c @0x3c550) o *(u8*)0x10ea3d
 *   (tab2, GOT 0xfffff848 @0x3c564) = (u8)((s8)cur % 16) (ands
 *   0x8000000f + idioma ((x-1)|-16)+1 @0x3c56a-7c / @0x3c5ec-fc);
 *   SIN play. */
void ingamemenu_stash_key(InGameMenu *m)
{
    int d, kc, cur, rows, limit, v, cnt, base;
    const int16_t *arr;

    d = m->g_10ea3a;                        /* ldrb r2,[r6] @0x3c3ae */
    if (d == 1) {                           /* cmp/beq @0x3c3b4-6 */
        if (m->g_122e06 == NULL)
            return;                         /* AVISO: slot siempre valido */
        rows = (uint8_t)((int)(int8_t)*m->g_122e06 / 4);
                                                /* ldrb + idioma /4 trunc
                                                 * @0x3c3de-ee */
        arr = m->g_122e08;                      /* ldr r5,[r3,r2]
                                                 * @0x3c3f0 */
    } else if (d == 2) {                    /* cmp/beq @0x3c3b8-ba */
        if (m->g_120644 == NULL)
            return;                         /* AVISO: slot siempre valido */
        rows = (uint8_t)((int)(int8_t)*m->g_120644 / 4);
        arr = m->g_120646;                  /* 0xfffff460 @0x3c406 */
    } else if (d == 0) {                    /* cmp/bne @0x3c3bc-be */
        if (m->g_123b48 == NULL)
            return;                         /* AVISO: slot siempre valido */
        rows = (uint8_t)((int)(int8_t)*m->g_123b48 / 4);
        arr = m->g_123b4a;                  /* 0xfffff434 @0x3c3d6 */
    } else {
        rows = 0;                           /* movs r1,#0 @0x3c410 */
        arr = NULL;                         /* adds r5,r1,#0 @0x3c412 */
    }

    if (m->g_10eddc == 1) {                 /* ldr r2,[r7] cmp/beq
                                             * @0x3c418-1c */
        if (m->button_info_window_key)      /* bl 0x350f4 @0x3c428 */
            m->button_info_window_key();
        return;                             /* b 0x3c7de @0x3c42c */
    }
    if (m->g_10eddc != 0 && m->g_10eddc != 2)
        return;                             /* cmp/beq/b @0x3c41e-26 */
    if (m->bkey_1066f8 == NULL)
        return;                             /* AVISO: slot siempre valido */
    if (*m->bkey_1066f8 == 0)               /* ldrb/cmp/bne @0x3c432-8 */
        return;                             /* b 0x3c7de @0x3c438 */
    m->g_10eddc = 0;                        /* movs r4,#0 @0x3c43c + str
                                             * r4,[r7] @0x3c43e */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r2,[r2] @0x3c442 */

    if (kc == -1 || kc == 0x32) {           /* @0x3c468-a2: UP */
        if (m->g_10ea3b == 1) {             /* ldrb/cmp/beq @0x3c4a8-b0 */
            cur = m->g_10ea51;              /* ldrb r1,[r2] @0x3c4be */
            if ((int)(int8_t)cur > 3) {     /* lsls/asrs/cmp/bgt
                                             * @0x3c4c0-c8 */
                cur -= 4;                   /* subs r1,#4 @0x3c4c4 */
                m->g_10ea51 = (uint8_t)cur; /* strb @0x3c54e */
            }
            m->g_10ea3e = (uint8_t)((int)(int8_t)m->g_10ea51 % 16);
                                                /* cola @0x3c550-80: ldrb
                                                 * + ands 0x8000000f +
                                                 * idioma ((x-1)|-16)+1
                                                 * @0x3c56a-7c + strb
                                                 * [0x10ea3e] (GOT
                                                 * 0xfffff83c) */
        } else if (m->g_10ea3b == 2) {      /* cmp r2,#2 beq @0x3c4b2-8 */
            cur = m->g_10ea4d;              /* ldrb r1,[r2] @0x3c4d0 */
            if ((int)(int8_t)cur > 3) {     /* @0x3c4d2-da */
                cur -= 4;
                m->g_10ea4d = (uint8_t)cur; /* strb @0x3c562 */
            }
            m->g_10ea3d = (uint8_t)((int)(int8_t)m->g_10ea4d % 16);
                                                /* cola @0x3c564-80: strb
                                                 * [0x10ea3d] (GOT
                                                 * 0xfffff848) */
        }
        return;                             /* resto -> epilogo @0x3c4b6 */
    }
    if (kc == -2 || kc == 0x38) {           /* @0x3c46c-f2: DOWN */
        if (m->g_10ea3b == 1) {             /* ldrb/cmp/beq @0x3c4e2-ea */
            limit = (int)(int8_t)rows * 4 - 4;
                                                /* lsls 0x18/asrs 0x16
                                                 * @0x3c4f6-8 + subs #4
                                                 * @0x3c4fc */
            cur = m->g_10ea51;              /* ldrb r4,[r0] @0x3c4fe */
            if ((int)(int8_t)cur < limit) { /* cmp/blt @0x3c506-8 */
                cur += 4;                   /* adds r4,#4 @0x3c504 */
                m->g_10ea51 = (uint8_t)cur; /* strb @0x3c5ae */
            }
            m->g_10ea3e = (uint8_t)((int)(int8_t)m->g_10ea51 % 16);
                                                /* cola @0x3c5b0-fc (ldrsb
                                                 * @0x3c5b4) */
        } else if (m->g_10ea3b == 2) {      /* cmp r2,#2 beq @0x3c4ec-f2 */
            if (m->g_11ebc2 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cnt = (int)(int8_t)*m->g_11ebc2;
                                                /* ldrb + (s8) @0x3c514-1a
                                                 * (GOT 0xfffff974) */
            cur = m->g_10ea4d;              /* ldrb r0,[r1] @0x3c516 */
            limit = cnt - 4;                /* subs r4,#4 @0x3c51e */
            if ((int)(int8_t)cur < limit) { /* cmp/blt @0x3c524-6 */
                cur += 4;                   /* adds r0,#4 @0x3c522 */
                m->g_10ea4d = (uint8_t)cur; /* strb @0x3c5e0 */
            }
            m->g_10ea3d = (uint8_t)((int)(int8_t)m->g_10ea4d % 16);
                                                /* cola @0x3c5e2-fc (ldrb
                                                 * @0x3c5e4) */
        }
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* @0x3c44c-e / 0x3c47e-80:
                                             * LEFT */
        if (m->g_10ea3b == 1) {             /* ldrb/cmp/beq @0x3c52e-36 */
            cur = m->g_10ea51;              /* ldrb r1,[r2] @0x3c544 */
            if ((int)(int8_t)cur > 0) {     /* lsls/cmp/ble @0x3c546-4a */
                cur -= 1;                   /* subs r1,#1 @0x3c54c */
                m->g_10ea51 = (uint8_t)cur; /* strb @0x3c54e */
            }
            m->g_10ea3e = (uint8_t)((int)(int8_t)m->g_10ea51 % 16);
                                                /* cola @0x3c550-80 */
        } else if (m->g_10ea3b == 2) {      /* cmp r2,#2 beq @0x3c538-3e */
            cur = m->g_10ea4d;              /* ldrb r1,[r2] @0x3c558 */
            if ((int)(int8_t)cur > 0) {     /* @0x3c55a-e */
                cur -= 1;
                m->g_10ea4d = (uint8_t)cur; /* strb @0x3c562 */
            }
            m->g_10ea3d = (uint8_t)((int)(int8_t)m->g_10ea4d % 16);
                                                /* cola @0x3c564-80 */
        }
        return;                             /* resto -> epilogo @0x3c53c */
    }
    if (kc == -4 || kc == 0x36) {           /* @0x3c45a-e / 0x3c48e-92:
                                             * RIGHT */
        if (m->g_10ea3b == 1) {             /* ldrb/cmp/beq @0x3c586-8e */
            limit = (int)(int8_t)rows * 4 - 1;
                                                /* lsls/asrs @0x3c59a-9c +
                                                 * subs #1 @0x3c5a0 */
            cur = m->g_10ea51;              /* ldrb r4,[r0] @0x3c5a2 */
            if ((int)(int8_t)cur < limit) { /* cmp/bge @0x3c5a8-aa */
                cur += 1;                   /* adds r4,#1 @0x3c5ac */
                m->g_10ea51 = (uint8_t)cur; /* strb @0x3c5ae */
            }
            m->g_10ea3e = (uint8_t)((int)(int8_t)m->g_10ea51 % 16);
                                                /* cola @0x3c5b0-fc */
        } else if (m->g_10ea3b == 2) {      /* cmp r2,#2 beq @0x3c590-6 */
            if (m->g_11ebc2 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cnt = (int)(int8_t)*m->g_11ebc2;
                                                /* ldrb + (s8) @0x3c5c2-c8 */
            cur = m->g_10ea4d;              /* ldrb r0,[r1] @0x3c5c4 */
            limit = ((int)(int8_t)cnt / 4) * 4 - 1;
                                                /* asrs 2/lsls 2
                                                 * @0x3c5ca-d2 + subs #1
                                                 * @0x3c5d6 */
            if ((int)(int8_t)cur < limit) { /* cmp/bge @0x3c5da-c */
                cur += 1;                   /* adds r0,#1 @0x3c5de */
                m->g_10ea4d = (uint8_t)cur; /* strb @0x3c5e0 */
            }
            m->g_10ea3d = (uint8_t)((int)(int8_t)m->g_10ea4d % 16);
                                                /* cola @0x3c5e2-fc */
        }
        return;                             /* resto -> epilogo @0x3c594 */
    }
    if (kc == -5 || kc == 0x35) {           /* @0x3c454-8 / 0x3c494-6:
                                             * CONFIRM */
        if (m->g_10ea3b == 1) {             /* ldrb/cmp/beq @0x3c604-c */
            if (arr == NULL)
                return;                     /* AVISO: slot siempre valido */
            cur = (int)(int8_t)m->g_10ea51;
                                                /* ldrb+extend @0x3c61c-20 */
            v = *(const int16_t *)((const char *)arr +
                                   0x6a * cur);
                                            /* muls r1,r0,r1 @0x3c622 +
                                             * adds r5,r5,r1 @0x3c624 +
                                             * ldrsh [r5,0] @0x3c628 */
            if (v < 0)                      /* cmp/bge @0x3c62a-c */
                return;                     /* b 0x3c7de @0x3c62e (SIN
                                             * play) */
            m->g_10eddc = 1;                /* str r2,[r7] @0x3c634 (r2 =
                                             * (s8)gate = 1) */
            base = (d == 1) ? 0x122e08 : (d == 2) ? 0x120646
                : 0x123b4a;
            m->g_10ea58 = base + 0x6a * cur;
                                            /* adds r5,r5,r1 @0x3c624 + str
                                             * r5,[r3] @0x3c636 (GOT
                                             * 0xfffff770 -> 0x10ea58) */
            set_button_info_index(m, 0);    /* movs r0,#0 @0x3c65e + bl
                                             * 0x29b5c @0x3c660 */
            set_draw_item_info_start_y(m, 0x3e);
                                            /* movs r0,#0x3e @0x3c664 + bl
                                             * 0x29e04 @0x3c666 (-> 0x10eaf8,
                                             * NO 0x2cba0) */
            return;                         /* b 0x3c7de @0x3c66a */
        }
        if (m->g_10ea3b == 2) {             /* cmp r2,#2 beq @0x3c60e-14 */
            if (m->g_11ebc4_ptr == NULL)
                return;                     /* AVISO: slot siempre valido */
            cur = (int)(int8_t)m->g_10ea4d;
                                                /* ldrsb [r2,0] @0x3c642 */
            v = *(const int16_t *)((const char *)m->g_11ebc4_ptr +
                                   0x6a * cur);
                                            /* muls @0x3c646 + ldrsh
                                             * [r1,r2] @0x3c64a (GOT
                                             * 0xfffff8c8 -> 0x11ebc4) */
            if (v < 0)                      /* cmp/bge @0x3c64c-e */
                return;                     /* b 0x3c7de @0x3c650 */
            m->g_10ea58 = 0x11ebc4 + 0x6a * cur;
                                            /* adds r2,r1,r2 @0x3c654 + str
                                             * r2,[r3] @0x3c658 (ANTES del
                                             * eddc en tab2) */
            m->g_10eddc = 1;                /* movs r3,#1 @0x3c65a + str
                                             * r3,[r7] @0x3c65c */
            set_button_info_index(m, 0);    /* cola 0x3c65e-6a */
            set_draw_item_info_start_y(m, 0x3e);
            return;
        }
        return;                             /* resto -> epilogo @0x3c612 */
    }
    if (kc == -0x10 || kc == 0x30) {        /* @0x3c444-8 / 0x3c460-6:
                                             * CLOSE */
        m->g_10ea3e = 0;                    /* strb r4,[r2] @0x3c6c4 (GOT
                                             * 0xfffff83c) */
        m->g_10ea51 = 0;                    /* strb r4,[r2] @0x3c6ca */
        m->g_10ea4d = 0;                    /* strb r4,[r3] @0x3c6d0 (NO
                                             * resetea 0x10ea3d) */
        if (m->set_game_status_game_playing)
            m->set_game_status_game_playing();
                                            /* bl 0x4a8c4 @0x3c6d2
                                             * (setGameStatusGamePlaying) */
        m->pending_play_status = 2;         /* movs r0,#2 @0x3c6d6 + bl
                                             * 0x22850 @0x3c6d8 */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x3c6dc +
                                             * adds r1,r4,#0 @0x3c6de (r4 =
                                             * 0) + bl 0x58a20 @0x3c6e0 */
        return;                             /* b 0x3c7de @0x3c6e4 */
    }
    if (kc == 0x31) {                       /* @0x3c484-8c (ble 0x3c48c):
                                             * ciclo de tab */
        if (m->g_dd08e == 0)                /* ldrb/cmp/bne @0x3c6ea-f0
                                             * (GOT 0xfffff7cc -> 0xdd08e) */
            return;                         /* b 0x3c7de @0x3c6f0 */
        if (d == 1)                         /* cmp r0,#1 beq @0x3c6f2-4 */
            m->g_10ea3a = 2;                /* movs r2,#2 @0x3c702 + strb
                                             * [r6] @0x3c708 */
        else if (d == 2)                    /* cmp/beq @0x3c6f6-8 */
            m->g_10ea3a = 0;                /* movs r2,#0 @0x3c706 */
        else if (d == 0)                    /* movs r2,#1 @0x3c6fa + cmp
                                             * r0,#0 beq @0x3c6fc-fe */
            m->g_10ea3a = 1;                /* strb r2,[r6] @0x3c708 (d > 2
                                             * NO escribe: b @0x3c700) */
        m->g_10ea3e = 0;                    /* movs r2,#0 @0x3c70e + strb
                                             * [0x10ea3e] @0x3c710 */
        m->g_10ea51 = 0;                    /* b 0x3c778: strb r2,[r3]
                                             * @0x3c778 (r3 = &0x10ea51) */
        return;                             /* b 0x3c7de @0x3c77a (SIN
                                             * play) */
    }
    if (kc == 0x33) {                       /* @0x3c482-8c */
        if (m->sort_all_item_inven)         /* movs r0,#1 @0x3c718 + bl
                                             * 0x65b78 @0x3c71a */
            m->sort_all_item_inven(1);
        return;                             /* b 0x3c7de @0x3c71e */
    }
    if (kc == 0x39) {                       /* @0x3c49c-a2: toggle de
                                             * vista */
        m->g_dd08e = (m->g_dd08e == 0) ? 1u : 0u;
                                            /* rsbs/adcs @0x3c726-8 + strb
                                             * @0x3c72a (NOT logico) */
        m->g_10ea3b = (uint8_t)((m->g_dd08e == 0) ? 2u : 1u);
                                            /* rsbs/adcs @0x3c72c-e (r2 =
                                             * !new) + adds #1 @0x3c732 +
                                             * strb @0x3c736 */
        m->g_10ea51 = 0;                    /* strb r4,[r2] @0x3c73c */
        m->g_10ea4d = 0;                    /* strb r4,[r2] @0x3c742 */
        m->g_10ea3e = 0;                    /* strb r4,[r2] @0x3c748 */
        m->g_10ea3d = 0;                    /* strb r4,[r3] @0x3c74e */
        return;                             /* b 0x3c7de @0x3c750 (SIN
                                             * play) */
    }
    if (kc == 0x2a) {                       /* @0x3c476-c */
        if (m->g_10ea3b == 1)               /* cmp r1,#1 bne @0x3c75c-62 */
            cur = m->g_10ea51;              /* ldr r2 = 0xfffff818
                                             * @0x3c760 */
        else if (m->g_10ea3b == 2)          /* cmp r2,#2 bne @0x3c764-6 */
            cur = m->g_10ea4d;              /* ldr r2 = 0xfffff8c4
                                             * @0x3c768 */
        else
            return;                         /* b 0x3c7de @0x3c766 */
        if ((int)(int8_t)cur > 0xf)         /* lsls/asrs/cmp/ble
                                             * @0x3c76e-4 */
            cur -= 0x10;                    /* subs r2,#0x10 @0x3c776 */
        if (m->g_10ea3b == 1)
            m->g_10ea51 = (uint8_t)cur;     /* strb r2,[r3] @0x3c778 */
        else
            m->g_10ea4d = (uint8_t)cur;
        return;                             /* b 0x3c7de @0x3c77a */
    }
    if (kc == 0x23) {                       /* @0x3c470-4 */
        if (m->g_10ea3b == 1) {             /* ldrb/cmp/bne @0x3c780-8 */
            if (d == 1) {                   /* cmp r0,#1 beq @0x3c78a-c */
                if (m->g_122e06 == NULL)
                    return;                 /* AVISO: slot siempre valido */
                cnt = *m->g_122e06;         /* 0xfffff5f4 @0x3c79c */
            } else if (d == 2) {            /* cmp/beq @0x3c78e-90 */
                if (m->g_120644 == NULL)
                    return;
                cnt = *m->g_120644;         /* 0xfffff45c @0x3c7a0 */
            } else if (d == 0) {            /* movs r2,#0 + cmp r0,#0 bne
                                             * @0x3c792-6 */
                if (m->g_123b48 == NULL)
                    return;
                cnt = *m->g_123b48;         /* 0xfffff444 @0x3c798 */
            } else {
                cnt = 0;                    /* movs r2,#0 @0x3c792 sin
                                             * load */
            }
            limit = (int)(int8_t)cnt - 0x10;
                                            /* lsls/asrs @0x3c7a8-aa + subs
                                             * #0x10 @0x3c7ae */
            cur = m->g_10ea51;              /* ldrb r0,[r1] @0x3c7b0 */
            if ((int)(int8_t)cur >= limit)  /* lsls/asrs/cmp/bge
                                             * @0x3c7b2-b8 */
                return;                     /* b 0x3c7de @0x3c7b8 */
            m->g_10ea51 = (uint8_t)(cur + 0x10);
                                            /* adds r0,#0x10 @0x3c7da + strb
                                             * @0x3c7dc */
        } else if (m->g_10ea3b == 2) {      /* cmp r2,#2 bne @0x3c7bc-be */
            if (m->g_11ebc2 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cnt = (int)(int8_t)*m->g_11ebc2;
                                                /* 0xfffff974 @0x3c7c2-6 */
            cur = m->g_10ea4d;              /* ldrb r0,[r1] @0x3c7c8 */
            limit = cnt - 0x10;             /* @0x3c7ce-d2 */
            if ((int)(int8_t)cur >= limit)  /* cmp/bge @0x3c7d6-8 */
                return;
            m->g_10ea4d = (uint8_t)(cur + 0x10);
        }
        return;
    }
}

/* inGameMenuStashTouch @ELF 0x3c808..0x3cd38 (Ghidra 0x4c808).
 * push {r4-r7,lr}; sub sp,#0x24; getTouchEvent bl 0x22e24 @0x3c80c (r5 =
 * struct touch); r4 = 0x3d69a + pc(0x3c816) = 0x79eb4 (GOT base).
 * Prologo @0x3c818-3c: d = *(u8*)0x10ea3a (GOT 0x79730) ldrb @0x3c81a
 * (ptr guardado [sp,0x14]); array r6 segun el estado: byte d == 1 ->
 * GOT 0x7961c -> 0x122e08 stuffItemInven (0xfffff768 @0x3cb18), (s8)d ==
 * 2 -> GOT 0x79314 -> 0x120646 cardItemInven (0xfffff460 @0x3cb1c), (s8)d
 * == 0 -> GOT 0x792e8 -> 0x123b4a mainItemInven (0xfffff434 @0x3cb20),
 * resto movs r6,#0 @0x3c82a. readyTouchPress bl 0x22d60 @0x3c83e:
 * t[0x10] != 0 -> epilogo @0x3cd36.
 * Rect 1 @0x3c848-b6: isTouchInBox(x, y, *0x1ec188 - 0x55 (GOT 0xfffff35c
 *   -> 0x79210, screen_a), r3 = r7 = ready = 0, 0x50, 0x1e) bl 0x22fac
 *   @0x3c864 (resultado [sp,0xc]); hit @0x3c874-b6: *0xdd08e = 0 (GOT
 *   0xfffff7cc; strb r7 = ready = 0 @0x3c87a) + *0x10ea3b = 2 (movs
 *   r3,#2 @0x3c87c) + *0x10ea51 = 0 (@0x3c884) + *0x10ea4d = 0 (@0x3c88a)
 *   + *0x10ea3e = 0 (@0x3c890) + *0x10ea3d = 0 (@0x3c896) + v = ldrsh
 *   [*(0x11ebc4) (GOT 0xfffff8c8), 0] @0x3c89e: v < 0 -> epilogo; v >= 0
 *   -> *0x10ea58 = 0x11ebc4 (str r3,[r2] @0x3c8ac, GOT 0xfffff770) +
 *   *0x10eddc = 1 (@0x3c8ae-b4) + b 0x3ca68: setButtonInfoIndex(0) bl
 *   0x29b5c @0x3ca68 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x3ca6e.
 * Rect 2 @0x3c8b8-94a: isTouchInBox(x, y, *0x1ec188 + 5 (adds r2,#5
 *   @0x3c8c6), r3 = [sp,0xc] = resultado del rect 1 = 0, 0x50, 0x1e) bl
 *   0x22fac @0x3c8ca; hit @0x3c8d2-94a: *0x10ea3b = 1 (movs r3,#1
 *   @0x3c8da) + *0xdd08e = 1 (strb r3 @0x3c8de) + r1 = t[0xc] (ldrb
 *   [sp],#0xc @0x3c8e2-4) + *0x10ea51 = r1 (@0x3c8ea) + *0x10ea4d = r1
 *   (@0x3c8ee) + *0x10ea3e = r1 (@0x3c8f4) + *0x10ea3d = r1 (@0x3c8fa) +
 *   re-carga r6 = array por d @0x3c8fc-1c + v = ldrsh [r6,0] @0x3c920:
 *   v < 0 -> epilogo; v >= 0 -> *0x10eddc = 1 (@0x3c930) +
 *   setButtonInfoIndex(0) bl 0x29b5c @0x3c932 + setDrawItemInfoStartY2
 *   (0x3e) bl 0x2cba0 @0x3c938 + cur = (s8)*0x10ea51 ldrsb @0x3c93e (=
 *   t[0xc]) + r6 = arr + 0x6a*(s8)cur (muls @0x3c944 + adds @0x3c948) +
 *   b 0x3cbbc: *0x10ea58 = r6 (str r6,[r3] @0x3cbbc).
 * Tabs (solo (s8)*0x10ea3b == 1, miss de ambos rects) @0x3c94c-d2:
 *   ldrsb gate @0x3c950-4; loop i = 0..2 @0x3c95c-e2 (r7 init = r0 =
 *   resultado del rect 2 = 0 @0x3c95a; tabx += 0x2d por miss @0x3c9da):
 *   isTouchInBox(x, y, 0x72 + 0x2d*i, 0x1b, 0x28, 0x28) bl 0x22fac
 *   @0x3c96a; hit @0x3c972-d2: *0x10ea3a = i (r7: 1 -> strb @0x3c98c con
 *   GOT 0xfffff768 stuffItemInven, 2 -> @0x3c994 con GOT 0xfffff460
 *   cardItemInven, resto -> *0x10ea3a = 0 @0x3c982 con GOT 0xfffff434
 *   mainItemInven) + r5 = array de i + *0x10ea51 = 0 (movs r0,#0
 *   @0x3c99a + strb [r6] @0x3c9a0, GOT 0xfffff818) + *0x10ea3e = 0 (strb
 *   [r3] @0x3c9a4, GOT 0xfffff83c) + v = ldrsh [r5,0] @0x3c9a8: v < 0 ->
 *   epilogo; v >= 0 -> *0x10eddc = 1 (@0x3c9b0-6) + setButtonInfoIndex(0)
 *   bl 0x29b5c @0x3c9b8 + setDrawItemInfoStartY2(0x3e) bl 0x2cba0
 *   @0x3c9be + cur = (s8)*0x10ea51 ldrsb [r6,0] @0x3c9c4 (= 0) +
 *   *0x10ea58 = arr + 0x6a*cur (muls @0x3c9ca + adds r5,r5,r2 @0x3c9ce +
 *   str [r3] @0x3c9d0). SIN play.
 * Grid tab1 (gate==1, miss de los 3 tabs) @0x3c9f0-a7e: loop i = 0..15
 *   ([sp,0xc] = i @0x3c9f6): bx = 0x32*(i&3) + 0x21 (ands/muls/adds
 *   @0x3c9f8-e), by = 0x28*((s8)i/4) + 0x65 (lsls 0x18/asrs 0x1a/muls/
 *   adds @0x3ca00-14); isTouchInBox(x, y, bx, by, 0x23, 0x23) bl 0x22fac
 *   @0x3ca18; hit @0x3ca20-72: *0x10ea3e = i (strb r7,[r3] @0x3ca28, GOT
 *   0xfffff83c) + cur = (s8)*0x10ea51 ldrsb [r2,0] @0x3ca30 + nw = (u8)
 *   (i + ((s8)cur/16)*16) (idioma asrs 0x1f/lsrs 0x1c/adds/asrs 4/lsls 4
 *   @0x3ca32-40 + adds r3,r0,r3 @0x3ca3c) + *0x10ea51 = nw (strb [r2]
 *   @0x3ca42) + v = ldrsh [arr + 0x6a*(s8)nw] (muls @0x3ca4a + adds
 *   r6,r6,r3 @0x3ca4c + ldrsh [r6,0] @0x3ca50): v < 0 -> epilogo; v >= 0
 *   -> *0x10ea58 = arr + 0x6a*(s8)nw (str r6,[r3] @0x3ca5c) + *0x10eddc =
 *   1 (movs r2,#1 @0x3ca60 + str @0x3ca66) + b 0x3ca68
 *   (setButtonInfoIndex(0) + setDrawItemInfoStartY2(0x3e)). SIN play.
 * Grid tab2 ((s8)gate == 2) @0x3ca80-d8: loop i = 0..15 con las mismas
 *   cajas @0x3ca8e-aa; hit @0x3cab0-d2: *0x10ea3d = i (strb r7,[r3]
 *   @0x3cab8, GOT 0xfffff848) + cur = (s8)*0x10ea4d ldrsb [r2,0]
 *   @0x3cac0 + nw = (u8)(i + ((s8)cur/16)*16) @0x3cac2-d0 + b 0x3cbd8:
 *   *0x10ea4d = nw (strb [r2] @0x3cbdc) + b 0x3cc9a: v = ldrsh
 *   [*(0x11ebc4) + 0x6a*(s8)nw] (muls @0x3cca2 + ldrsh [r3,r2]
 *   @0x3cca6): v < 0 -> epilogo; v >= 0 -> *0x10ea58 = 0x11ebc4 +
 *   0x6a*(s8)nw (adds r2,r3,r2 @0x3ccae + str [r1] @0x3ccb2) + b 0x3ca5e:
 *   *0x10eddc = 1 (movs r2,#1 @0x3ca60 + str @0x3ca64) +
 *   setButtonInfoIndex(0) bl 0x29b5c @0x3ca68 + setDrawItemInfoStartY2
 *   (0x3e) bl 0x2cba0 @0x3ca6e. SIN play.
 * Sort @0x3cade-fa: isTouchInBox(x, y, 0xa, 0x1b, 0x28, 0x28) bl 0x22fac
 *   @0x3caec; hit -> sortAllItemInven(1) movs r0,#1 @0x3caf4 + bl 0x65b78
 *   @0x3caf6; SIN play.
 * Page-up @0x3cafc-bbe: isPad bl 0x6c090 @0x3cafc (JNI -> hook); bx =
 *   (pad != 0) ? *0x1ec184 + 0x78 (GOT 0xfffff360 -> 0x79214, screen_b)
 *   : 0x11a (movs 0x8d + lsls 1 @0x3cb50-2); bx -= 0x14 (subs @0x3cb5a);
 *   isTouchInBox(x, y, 0xb, bx, 0x28, 0x28) bl 0x22fac @0x3cb62; hit ->
 *   gate (s8) (ldrb+extend @0x3cb6a-72): ==1 -> cur = *0x10ea51 ldrb
 *   @0x3cb7a: (s8)cur <= 0xf (cmp/bgt @0x3cb80-4) -> epilogo; cur =
 *   (u8)(cur - 0x10) (subs @0x3cb86 + strb @0x3cb8c) + v = ldrsh [arr +
 *   0x6a*(s8)cur] (muls r7=0x6a @0x3cb94 + ldrsh [r2,r6] @0x3cb96): v < 0
 *   -> epilogo; v >= 0 -> *0x10eddc = r3 = (s8)gate = 1 (str [r2]
 *   @0x3cba2) + setButtonInfoIndex(0) bl 0x29b5c @0x3cba6 +
 *   setDrawItemInfoStartY2(0x3e) bl 0x2cba0 @0x3cbac + cur = (s8)
 *   *0x10ea51 ldrsb [r5,0] @0x3cbb2 + *0x10ea58 = arr + 0x6a*cur (muls
 *   @0x3cbb6 + adds r6,r6,r7 @0x3cbba + str [r3] @0x3cbbc); ==2 -> cur =
 *   *0x10ea4d ldrb @0x3cbca: (s8)cur <= 0xf -> epilogo; cur = (u8)(cur -
 *   0x10) @0x3cbd6-dc + b 0x3cc9a (cola stash); resto -> epilogo
 *   @0x3cbc4. SIN play.
 * Page-down @0x3cbe0-cc: isPad bl 0x6c090 @0x3cbe0; bx igual @0x3cbe8-f4;
 *   isTouchInBox(x, y, 0xd1, bx, 0x28, 0x28) bl 0x22fac @0x3cc04
 *   (resultado [sp,0xc] @0x3cc08); hit -> gate (s8) ==1 @0x3cc0e-18 ->
 *   count segun d (d==1 -> **0x122e06 ldrb @0x3cc3c (0xfffff5f4
 *   @0x3cd54), d==2 -> **0x120644 (0xfffff45c @0x3cd58), d==0 -> **0x123b48
 *   (0xfffff444 @0x3cd50), resto movs r2,#0 @0x3cc2a sin load) + limit =
 *   (s8)count - 0x10 (@0x3cc46) + cur = *0x10ea51 ldrb @0x3cc48: (s8)cur
 *   >= limit (cmp/blt @0x3cc4e-50) -> epilogo; cur = (u8)(cur + 0x10)
 *   (adds @0x3cc54 + strb @0x3cc5a) + v = ldrsh [arr + 0x6a*(s8)cur]
 *   (muls r7=0x6a @0x3cc62 + ldrsh [r3,r6] @0x3cc64): v < 0 -> epilogo;
 *   v >= 0 -> *0x10eddc = 1 (movs r2,#1 @0x3cc6c + str @0x3cc70) + b
 *   0x3cba4 (setButtonInfoIndex(0) + setDrawItemInfoStartY2(0x3e) + cur
 *   ldrsb @0x3cbb2 + store 0x10ea58 @0x3cbb6-bc); ==2 @0x3cc74-98 ->
 *   count = (s8)*0x11ebc2 (GOT 0xfffff974 @0x3cd5c) @0x3cc80-6 + cur =
 *   *0x10ea4d ldrb @0x3cc82: (s8)cur >= (s8)count - 0x10 (cmp/bge
 *   @0x3cc8e-90) -> epilogo; cur = (u8)(cur + 0x10) @0x3cc92-98 + b
 *   0x3cc9a (cola stash); resto -> epilogo @0x3cc76. SIN play.
 * Cierre @0x3ccb6-e4 (ldm r5!,{r0,r1} @0x3ccb8 recarga x,y): r2 =
 *   *0x1ec190 - 0x28 (GOT 0xfffff344 -> 0x791f8, scrwidth) @0x3ccbc-c2;
 *   r3 = [sp,0xc] = resultado del page-down = 0 (y0); isTouchInBox(x, y,
 *   scrwidth - 0x28, 0, 0x28, 0x28) bl 0x22fac @0x3ccc6; hit ->
 *   setGamePlayStatus(2) movs r0,#2 @0x3ccce + bl 0x22850 @0x3ccd0 +
 *   play(0x1b, r1 = [sp,0xc] = 0) movs r0,#0x1b @0x3ccd4 + bl 0x58a20
 *   @0x3ccd8 + *0x10edf1 = 2 (GOT 0xfffff3a8 -> 0x7925c; strb r2,[r3]
 *   @0x3cce2); return.
 * Miss/biwt2 @0x3cce6-d4: *0x10eddc != 1 (GOT 0xfffff850) -> epilogo;
 *   (s8)*0x10ea3b == 2 (ldrsb @0x3ccf6-fa) -> v = ldrsh [*(0x11ebc4) +
 *   0x6a*(s8)*0x10ea4d] (GOT 0xfffff8c4/0xfffff8c8 @0x3ccfc-d00, muls
 *   @0x3cd0a, ldrsh @0x3cd0c): v < 0 -> epilogo; si no (gate != 2) v =
 *   ldrsh [arr + 0x6a*(s8)*0x10ea51] (GOT 0xfffff818 @0x3cd18, muls
 *   @0x3cd22, ldrsh [r3,r6] @0x3cd24): v < 0 -> epilogo; si no
 *   buttonInfoWindowTouch2(*0x1ec188 + 0xa (GOT 0xfffff35c), 0x1e) bl
 *   0x35924 @0x3cd32 (PORTADA); SIN play. */
void ingamemenu_stash_touch(InGameMenu *m)
{
    const uint8_t *t;
    const int16_t *arr;
    int x, y, ready, i, d, cur, nw, pad, bx, cnt, limit, v, base;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x3c858 */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x3c84a */
    d = m->g_10ea3a;                        /* ldrb r2,[r1] @0x3c81a */
    arr = (d == 1) ? m->g_122e08            /* 0xfffff768 @0x3cb18 */
        : (d == 2) ? m->g_120646            /* 0xfffff460 @0x3cb1c */
        : (d == 0) ? m->g_123b4a            /* 0xfffff434 @0x3cb20 */
        : NULL;                             /* movs r6,#0 @0x3c82a */
    ready = (t[0x10] != 0);                 /* bl 0x22d60 @0x3c83e */
    if (ready != 0)
        return;                             /* subs/beq/b @0x3c842-6 */

    if (touch_in_box(x, y, m->screen_a - 0x55, 0, 0x50, 0x1e) != 0) {
                                            /* subs r2,#0x55 @0x3c860 + r3
                                             * = r7 = ready = 0 @0x3c862 +
                                             * bl 0x22fac @0x3c864 */
        m->g_dd08e = 0;                     /* strb r7,[r3] @0x3c87a (r7 =
                                             * ready = 0) */
        m->g_10ea3b = 2;                    /* movs r3,#2 @0x3c87c + strb
                                             * @0x3c87e */
        m->g_10ea51 = 0;                    /* strb r7,[r3] @0x3c884 */
        m->g_10ea4d = 0;                    /* strb r7,[r3] @0x3c88a */
        m->g_10ea3e = 0;                    /* strb r7,[r3] @0x3c890 */
        m->g_10ea3d = 0;                    /* strb r7,[r3] @0x3c896 */
        if (m->g_11ebc4_ptr == NULL)
            return;                         /* AVISO: slot siempre valido */
        if (m->g_11ebc4_ptr[0] < 0)         /* ldrsh [r3,0] @0x3c89e +
                                             * cmp/bge @0x3c8a0-2 */
            return;                         /* b 0x3cd36 @0x3c8a4 */
        m->g_10ea58 = 0x11ebc4;             /* str r3,[r2] @0x3c8ac (r3 =
                                             * base stash, cur = 0) */
        m->g_10eddc = 1;                    /* movs r2,#1 @0x3c8b0 + str
                                             * @0x3c8b4 */
        set_button_info_index(m, 0);        /* b 0x3ca68 + bl 0x29b5c
                                             * @0x3ca68 */
        set_draw_item_info_start_y2(m, 0x3e);
                                            /* movs r0,#0x3e @0x3ca6c + bl
                                             * 0x2cba0 @0x3ca6e */
        return;                             /* b 0x3cd36 @0x3ca72 */
    }
    if (touch_in_box(x, y, m->screen_a + 5, 0, 0x50, 0x1e) != 0) {
                                            /* adds r2,#5 @0x3c8c6 + r3 =
                                             * [sp,0xc] = resultado rect 1
                                             * = 0 @0x3c8c8 + bl 0x22fac
                                             * @0x3c8ca */
        m->g_10ea3b = 1;                    /* movs r3,#1 @0x3c8da + strb
                                             * @0x3c8dc */
        m->g_dd08e = 1;                     /* strb r3,[r2] @0x3c8de */
        cur = t[0xc];                       /* ldrb [r1(sp),#0xc]
                                             * @0x3c8e2-4 (byte 0xc del
                                             * struct touch) */
        m->g_10ea51 = (uint8_t)cur;         /* strb [r5] @0x3c8ea */
        m->g_10ea4d = (uint8_t)cur;         /* strb [r3] @0x3c8ee */
        m->g_10ea3e = (uint8_t)cur;         /* strb [r3] @0x3c8f4 */
        m->g_10ea3d = (uint8_t)cur;         /* strb [r3] @0x3c8fa */
        if (arr == NULL)
            return;                         /* AVISO: slot siempre valido */
        if (arr[0] < 0)                     /* ldrsh [r6,0] @0x3c920 */
            return;                         /* b 0x3cd36 @0x3c926 */
        m->g_10eddc = 1;                    /* movs r2,#1 @0x3c92a + str
                                             * @0x3c930 */
        set_button_info_index(m, 0);        /* bl 0x29b5c @0x3c932 */
        set_draw_item_info_start_y2(m, 0x3e);
                                            /* movs r0,#0x3e @0x3c936 + bl
                                             * 0x2cba0 @0x3c938 */
        cur = (int)(int8_t)m->g_10ea51;     /* ldrsb [r5,0] @0x3c93e (=
                                             * t[0xc]) */
        base = (d == 1) ? 0x122e08 : (d == 2) ? 0x120646 : 0x123b4a;
        m->g_10ea58 = base + 0x6a * cur;    /* muls @0x3c944 + adds r6,r6,r2
                                             * @0x3c948 + b 0x3cbbc: str
                                             * r6,[r3] @0x3cbbc */
        return;                             /* b 0x3cd36 @0x3cbbe */
    }
    if ((int8_t)m->g_10ea3b == 1) {         /* ldrsb [r1,0] @0x3c950 + cmp
                                             * r3,#1 bne @0x3c952-4 */
        for (i = 0; i < 3; i++) {           /* r7 init = r0 = resultado
                                             * rect 2 = 0 @0x3c95a; loop
                                             * @0x3c95c-e2 */
            if (touch_in_box(x, y, 0x72 + 0x2d * i, 0x1b, 0x28,
                             0x28) != 0) {  /* str 0x72,[sp,0xc]
                                             * @0x3c956-8 + adds r2,#0x2d
                                             * @0x3c9da + bl 0x22fac
                                             * @0x3c96a */
                m->g_10ea3a = (uint8_t)i;   /* strb r3,[r0] @0x3c982 (i =
                                             * 0) / strb r7,[r1] @0x3c98c
                                             * (i = 1) / strb r7,[r2]
                                             * @0x3c994 (i = 2) */
                arr = (i == 1) ? m->g_122e08
                    : (i == 2) ? m->g_120646
                    : m->g_123b4a;          /* GOT 0xfffff768/460/434
                                             * @0x3c984-96 */
                m->g_10ea51 = 0;            /* movs r0,#0 @0x3c99a + strb
                                             * [r6] @0x3c9a0 */
                m->g_10ea3e = 0;            /* strb r0,[r3] @0x3c9a4 */
                if (arr == NULL)
                    return;                 /* AVISO: slot siempre valido */
                if (arr[0] < 0)             /* ldrsh [r5,0] @0x3c9a8 */
                    return;                 /* b 0x3cd36 @0x3c9ae */
                m->g_10eddc = 1;            /* movs r2,#1 @0x3c9b2 + str
                                             * @0x3c9b6 */
                set_button_info_index(m, 0);    /* bl 0x29b5c @0x3c9b8 */
                set_draw_item_info_start_y2(m, 0x3e);
                                            /* movs r0,#0x3e @0x3c9bc + bl
                                             * 0x2cba0 @0x3c9be */
                cur = (int)(int8_t)m->g_10ea51;
                                            /* ldrsb [r6,0] @0x3c9c4 (= 0) */
                base = (i == 1) ? 0x122e08 : (i == 2) ? 0x120646
                    : 0x123b4a;
                m->g_10ea58 = base + 0x6a * cur;
                                            /* muls @0x3c9ca + adds r5,r5,r2
                                             * @0x3c9ce + str [r3] @0x3c9d0 */
                return;                     /* b 0x3cd36 @0x3c9d2 */
            }
        }
        for (i = 0; i < 0x10; i++) {        /* grid tab1 @0x3c9f0-a7c */
            int gx = 0x32 * (i & 3) + 0x21; /* ands/muls/adds
                                             * @0x3c9f8-e */
            int gy = 0x28 * (i >> 2) + 0x65;
                                            /* lsls/asrs/muls/adds
                                             * @0x3ca00-14 */
            if (touch_in_box(x, y, gx, gy, 0x23, 0x23) != 0) {
                                            /* bl 0x22fac @0x3ca18 */
                m->g_10ea3e = (uint8_t)i;   /* ldrb [sp,0xc] @0x3ca24 +
                                             * strb r7,[r3] @0x3ca28 */
                cur = m->g_10ea51;          /* ldrsb [r2,0] @0x3ca30 */
                nw = (uint8_t)((uint8_t)i +
                               ((int)(int8_t)cur / 16) * 16);
                                            /* idioma /16 trunc
                                             * @0x3ca32-40 + adds r3,r0,r3
                                             * @0x3ca3c + u8 @0x3ca3e-40 */
                m->g_10ea51 = nw;           /* strb r3,[r2] @0x3ca42 */
                if (arr == NULL)
                    return;                 /* AVISO: slot siempre valido */
                v = *(const int16_t *)((const char *)arr +
                                       0x6a * (int)(int8_t)nw);
                                            /* muls @0x3ca4a + adds r6,r6,r3
                                             * @0x3ca4c + ldrsh [r6,0]
                                             * @0x3ca50 */
                if (v < 0)                  /* cmp/bge @0x3ca52-4 */
                    return;                 /* b 0x3cd36 @0x3ca56 */
                base = (d == 1) ? 0x122e08 : (d == 2) ? 0x120646
                    : 0x123b4a;
                m->g_10ea58 = base + 0x6a * (int)(int8_t)nw;
                                            /* adds r6,r6,r3 @0x3ca4c + str
                                             * r6,[r3] @0x3ca5c */
                m->g_10eddc = 1;            /* movs r2,#1 @0x3ca60 + str
                                             * @0x3ca66 */
                set_button_info_index(m, 0);    /* b 0x3ca68 + bl
                                                 * 0x29b5c @0x3ca68 */
                set_draw_item_info_start_y2(m, 0x3e);
                                            /* bl 0x2cba0 @0x3ca6e */
                return;                     /* b 0x3cd36 @0x3ca72 */
            }
        }
    } else if ((int8_t)m->g_10ea3b == 2) {  /* cmp r3,#2 bne @0x3ca80-2 */
        for (i = 0; i < 0x10; i++) {        /* grid tab2 @0x3ca84-d8 */
            int gx = 0x32 * (i & 3) + 0x21; /* @0x3ca8e-a2 */
            int gy = 0x28 * (i >> 2) + 0x65;
            if (touch_in_box(x, y, gx, gy, 0x23, 0x23) != 0) {
                                            /* bl 0x22fac @0x3caac */
                m->g_10ea3d = (uint8_t)i;   /* strb r7,[r3] @0x3cab8 (GOT
                                             * 0xfffff848) */
                cur = m->g_10ea4d;          /* ldrsb [r2,0] @0x3cac0 */
                nw = (uint8_t)((uint8_t)i +
                               ((int)(int8_t)cur / 16) * 16);
                                            /* @0x3cac2-d0 + b 0x3cbd8 */
                m->g_10ea4d = nw;           /* strb r3,[r2] @0x3cbdc */
                if (m->g_11ebc4_ptr == NULL)
                    return;                 /* AVISO: slot siempre valido */
                v = *(const int16_t *)((const char *)m->g_11ebc4_ptr +
                                       0x6a * (int)(int8_t)nw);
                                            /* b 0x3cc9a: muls @0x3cca2 +
                                             * ldrsh [r3,r2] @0x3cca6 */
                if (v < 0)                  /* cmp/blt @0x3cca8-aa */
                    return;                 /* b 0x3cd36 */
                m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)nw;
                                            /* adds r2,r3,r2 @0x3ccae + str
                                             * [r1] @0x3ccb2 */
                m->g_10eddc = 1;            /* b 0x3ca5e: movs r2,#1
                                             * @0x3ca60 + str @0x3ca64 */
                set_button_info_index(m, 0);    /* bl 0x29b5c @0x3ca68 */
                set_draw_item_info_start_y2(m, 0x3e);
                                            /* bl 0x2cba0 @0x3ca6e */
                return;                     /* b 0x3cd36 @0x3ca72 */
            }
        }
    }
    if (touch_in_box(x, y, 0xa, 0x1b, 0x28, 0x28) != 0) {
                                            /* sort @0x3cade-fa: movs
                                             * r2,#0xa @0x3cae4 + movs
                                             * r3,#0x1b @0x3caea + bl
                                             * 0x22fac @0x3caec */
        if (m->sort_all_item_inven)         /* movs r0,#1 @0x3caf4 + bl
                                             * 0x65b78 @0x3caf6 */
            m->sort_all_item_inven(1);
        return;                             /* b 0x3cd36 @0x3cafa */
    }
    pad = (m->is_pad != NULL) ? m->is_pad() : 0;
                                            /* bl 0x6c090 @0x3cafc (JNI ->
                                             * hook) */
    bx = ((pad != 0) ? m->screen_b + 0x78 : 0x11a) - 0x14;
                                            /* ldr [r3]+adds #0x78
                                             * @0x3cb04-c / movs 0x8d +
                                             * lsls 1 @0x3cb50-2 + subs
                                             * #0x14 @0x3cb5a */
    if (touch_in_box(x, y, 0xb, bx, 0x28, 0x28) != 0) {
                                            /* movs r2,#0xb @0x3cb60 + bl
                                             * 0x22fac @0x3cb62 */
        if (m->g_10ea3b == 1) {             /* ldrb+extend cmp r2,#1
                                             * @0x3cb6a-74 */
            cur = m->g_10ea51;              /* ldrb r2,[r5] @0x3cb7a */
            if ((int)(int8_t)cur <= 0xf)    /* lsls/asrs/cmp/bgt
                                             * @0x3cb7c-4 */
                return;                     /* b 0x3cd36 @0x3cb84 */
            cur -= 0x10;                    /* subs r2,#0x10 @0x3cb86 */
            m->g_10ea51 = (uint8_t)cur;     /* strb @0x3cb8c */
            if (arr == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = *(const int16_t *)((const char *)arr +
                                   0x6a * (int)(int8_t)(uint8_t)cur);
                                            /* lsls/asrs @0x3cb8e-90 + muls
                                             * r7=0x6a @0x3cb94 + ldrsh
                                             * [r2,r6] @0x3cb96 */
            if (v < 0)                      /* cmp/bge @0x3cb98-9c */
                return;                     /* b 0x3cd36 @0x3cb9c */
            m->g_10eddc = 1;                /* str r3,[r2] @0x3cba2 (r3 =
                                             * (s8)gate = 1) */
            set_button_info_index(m, 0);    /* movs r0,#0 @0x3cba4 + bl
                                             * 0x29b5c @0x3cba6 */
            set_draw_item_info_start_y2(m, 0x3e);
                                            /* movs r0,#0x3e @0x3cbaa + bl
                                             * 0x2cba0 @0x3cbac */
            cur = (int)(int8_t)m->g_10ea51; /* ldrsb [r5,0] @0x3cbb2 */
            base = (d == 1) ? 0x122e08 : (d == 2) ? 0x120646
                : 0x123b4a;
            m->g_10ea58 = base + 0x6a * cur;
                                            /* muls r7,r2,r7 @0x3cbb6 +
                                             * adds r6,r6,r7 @0x3cbba + str
                                             * r6,[r3] @0x3cbbc */
            return;                         /* b 0x3cd36 @0x3cbbe */
        }
        if (m->g_10ea3b == 2) {             /* cmp r3,#2 beq @0x3cbc0-6 */
            cur = m->g_10ea4d;              /* ldrb r3,[r2] @0x3cbca */
            if ((int)(int8_t)cur <= 0xf)    /* @0x3cbcc-d4 */
                return;                     /* b 0x3cd36 @0x3cbd4 */
            cur -= 0x10;                    /* subs r3,#0x10 @0x3cbd6 */
            m->g_10ea4d = (uint8_t)cur;     /* strb @0x3cbdc (via b
                                             * 0x3cbd8) */
            if (m->g_11ebc4_ptr == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = *(const int16_t *)((const char *)m->g_11ebc4_ptr +
                                   0x6a * (int)(int8_t)(uint8_t)cur);
                                            /* b 0x3cc9a: lsls/asrs
                                             * @0x3cc9a + muls @0x3cca2 +
                                             * ldrsh @0x3cca6 */
            if (v < 0)
                return;                     /* b 0x3cd36 @0x3cd36 */
            m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)(uint8_t)cur;
                                            /* adds r2,r3,r2 @0x3ccae + str
                                             * [r1] @0x3ccb2 */
            m->g_10eddc = 1;                /* b 0x3ca5e */
            set_button_info_index(m, 0);
            set_draw_item_info_start_y2(m, 0x3e);
            return;
        }
        return;                             /* b 0x3cd36 @0x3cbc4 */
    }
    pad = (m->is_pad != NULL) ? m->is_pad() : 0;
                                            /* bl 0x6c090 @0x3cbe0 */
    bx = ((pad != 0) ? m->screen_b + 0x78 : 0x11a) - 0x14;
                                            /* @0x3cbe8-f4 */
    if (touch_in_box(x, y, 0xd1, bx, 0x28, 0x28) != 0) {
                                            /* movs r2,#0xd1 @0x3cbfe + bl
                                             * 0x22fac @0x3cc04 (resultado
                                             * [sp,0xc] @0x3cc08) */
        if (m->g_10ea3b == 1) {             /* ldrb+extend cmp r2,#1
                                             * @0x3cc0e-18 */
            if (d == 1) {                   /* cmp r2,#1 beq @0x3cc22-4 */
                if (m->g_122e06 == NULL)
                    return;                 /* AVISO: slot siempre valido */
                cnt = *m->g_122e06;         /* 0xfffff5f4 @0x3cd54 */
            } else if (d == 2) {            /* cmp/beq @0x3cc26-8 */
                if (m->g_120644 == NULL)
                    return;
                cnt = *m->g_120644;         /* 0xfffff45c @0x3cd58 */
            } else if (d == 0) {            /* movs r2,#0 + cmp r3,#0 bne
                                             * @0x3cc2a-e */
                if (m->g_123b48 == NULL)
                    return;
                cnt = *m->g_123b48;         /* 0xfffff444 @0x3cd50 */
            } else {
                cnt = 0;                    /* movs r2,#0 @0x3cc2a sin
                                             * load */
            }
            limit = (int)(int8_t)cnt - 0x10;
                                            /* lsls/asrs @0x3cc40-2 + subs
                                             * #0x10 @0x3cc46 */
            cur = m->g_10ea51;              /* ldrb r3,[r5] @0x3cc48 */
            if ((int)(int8_t)cur >= limit)  /* cmp/blt @0x3cc4e-50 */
                return;                     /* b 0x3cd36 @0x3cc52 */
            cur += 0x10;                    /* adds r3,#0x10 @0x3cc54 */
            m->g_10ea51 = (uint8_t)cur;     /* strb @0x3cc5a */
            if (arr == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = *(const int16_t *)((const char *)arr +
                                   0x6a * (int)(int8_t)(uint8_t)cur);
                                            /* lsls/asrs @0x3cc5c-e + muls
                                             * r7=0x6a @0x3cc62 + ldrsh
                                             * [r3,r6] @0x3cc64 */
            if (v < 0)                      /* cmp/blt @0x3cc66-8 */
                return;                     /* b 0x3cd36 */
            m->g_10eddc = 1;                /* movs r2,#1 @0x3cc6c + str
                                             * @0x3cc70 */
            set_button_info_index(m, 0);    /* b 0x3cba4 + bl 0x29b5c
                                             * @0x3cba6 */
            set_draw_item_info_start_y2(m, 0x3e);
                                            /* bl 0x2cba0 @0x3cbac */
            cur = (int)(int8_t)m->g_10ea51; /* ldrsb [r5,0] @0x3cbb2 */
            base = (d == 1) ? 0x122e08 : (d == 2) ? 0x120646
                : 0x123b4a;
            m->g_10ea58 = base + 0x6a * cur;
                                            /* muls @0x3cbb6 + adds @0x3cbba
                                             * + str r6,[r3] @0x3cbbc */
            return;                         /* b 0x3cd36 @0x3cbbe */
        }
        if (m->g_10ea3b == 2) {             /* cmp r3,#2 bne @0x3cc74-6 */
            if (m->g_11ebc2 == NULL)
                return;                     /* AVISO: slot siempre valido */
            cnt = (int)(int8_t)*m->g_11ebc2;
                                            /* ldrb+extend @0x3cc80-6 (GOT
                                             * 0xfffff974) */
            cur = m->g_10ea4d;              /* ldrb r3,[r1] @0x3cc82 */
            limit = cnt - 0x10;             /* subs r0,#0x10 @0x3cc8a */
            if ((int)(int8_t)cur >= limit)  /* cmp/bge @0x3cc8e-90 */
                return;                     /* b 0x3cd36 */
            cur += 0x10;                    /* adds r3,#0x10 @0x3cc92 */
            m->g_10ea4d = (uint8_t)cur;     /* strb @0x3cc98 */
            if (m->g_11ebc4_ptr == NULL)
                return;                     /* AVISO: slot siempre valido */
            v = *(const int16_t *)((const char *)m->g_11ebc4_ptr +
                                   0x6a * (int)(int8_t)(uint8_t)cur);
                                            /* b 0x3cc9a: lsls/asrs +
                                             * muls @0x3cca2 + ldrsh
                                             * @0x3cca6 */
            if (v < 0)
                return;
            m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)(uint8_t)cur;
                                            /* adds r2,r3,r2 @0x3ccae + str
                                             * [r1] @0x3ccb2 */
            m->g_10eddc = 1;                /* b 0x3ca5e */
            set_button_info_index(m, 0);
            set_draw_item_info_start_y2(m, 0x3e);
            return;
        }
        return;                             /* b 0x3cd36 */
    }
    if (touch_in_box(x, y, m->scrwidth - 0x28, 0, 0x28, 0x28) != 0) {
                                            /* cierre @0x3ccb6-c6: ldm
                                             * r5!,{r0,r1} @0x3ccb8 + r2 =
                                             * *0x1ec190 - 0x28 (GOT
                                             * 0xfffff344 -> 0x791f8)
                                             * @0x3ccbc-c2 + r3 = [sp,0xc] =
                                             * resultado page-down = 0 + bl
                                             * 0x22fac @0x3ccc6 */
        m->pending_play_status = 2;         /* movs r0,#2 @0x3ccce + bl
                                             * 0x22850 @0x3ccd0 */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x3ccd4 + r1 =
                                             * [sp,0xc] = 0 @0x3ccd6 + bl
                                             * 0x58a20 @0x3ccd8 */
        m->g_10edf1 = 2;                    /* movs r2,#2 @0x3ccde + strb
                                             * [r3] @0x3cce2 (GOT
                                             * 0xfffff3a8 -> 0x10edf1) */
        return;                             /* b 0x3cd36 @0x3cce4 */
    }
    if (m->g_10eddc != 1)                   /* ldr r3,[r3] cmp/bne
                                             * @0x3ccea-ee */
        return;
    if ((int8_t)m->g_10ea3b == 2) {         /* ldrsb [r1,0] @0x3ccf6 + cmp
                                             * r2,#2 bne @0x3ccfa */
        if (m->g_11ebc4_ptr == NULL)
            return;                         /* AVISO: slot siempre valido */
        v = *(const int16_t *)((const char *)m->g_11ebc4_ptr +
                               0x6a * (int)(int8_t)m->g_10ea4d);
                                            /* muls r3=0x6a*(s8)*0x10ea4d
                                             * @0x3cd0a + ldrsh [r3,r2]
                                             * @0x3cd0c */
    } else {
        if (arr == NULL)
            return;                         /* AVISO: slot siempre valido */
        v = *(const int16_t *)((const char *)arr +
                               0x6a * (int)(int8_t)m->g_10ea51);
                                            /* muls r3=0x6a*(s8)*0x10ea51
                                             * @0x3cd22 + ldrsh [r3,r6]
                                             * @0x3cd24 */
    }
    if (v < 0)                              /* cmp/blt @0x3cd0e-10 /
                                             * @0x3cd28-8 */
        return;
    if (m->button_info_window_touch2)       /* bl 0x35924 @0x3cd32 (r0 =
                                             * *0x1ec188 + 0xa @0x3cd14-2e,
                                             * r1 = 0x1e @0x3cd30) */
        m->button_info_window_touch2(m->screen_a + 0xa, 0x1e);
}

void ingamemenu_bladesimpleinfo_key(InGameMenu *m)
{
    int kc;
    int idx;
    int idx2;
    int lvl;
    int off;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                            /* ldrb/cmp/beq @0x32ca6-aa */
    if (m->keycode_1066f4 == NULL)
        return;
    kc = *m->keycode_1066f4;               /* ldr @0x32cb0 */

    if (kc == -5 || kc == 0x35) {          /* adds #5 beq @0x32cb2-4;
                                            * cmp #0x35 @0x32cc4-6 caen
                                            * AMBAS en 0x32cc8 */
        idx2 = m->g_10ea3d;                /* ldrb @0x32ccc */
        idx = m->g_10ea3e;                 /* ldrb @0x32cdc */
        if (idx2 == 3) {                   /* cmp/bne @0x32cd6-8 */
            m->g_7d808 = (uint8_t)idx;     /* strb @0x32ce2 */
            call_set_popup_type(m, 0);     /* bl 0x29e14 @0x32ce4 */
            do_play(m, 0x1b, 0);           /* movs/bl @0x32d12-20 */
            return;
        }
        lvl = m->g_11bc09[idx];            /* ldrb [r0,r2] @0x32cf4 */
        if ((int8_t)lvl <= 1) {            /* lsls/asrs/cmp/ble
                                            * @0x32cf6-fc */
            do_play(m, 0x1b, 0);           /* @0x32d12-20 */
            return;
        }
        /* asm: strb @0x32d0c escribe en la tabla 0x11bc09 (puntero
         * const solo por convencion de lectura del port) */
        ((uint8_t *)(uintptr_t)m->g_11bc09)[idx] =
            (uint8_t)(lvl - 1);            /* strb @0x32d0c */
        if (m->blade_points) {             /* ldr r3,[r3,r5] @0x32d02 */
            off = idx * 3 + (int8_t)idx2;  /* lsls/adds/adds
                                            * @0x32d04-08; CORRECCION
                                            * §2.3: +(s8)idx2, no +idx */
            m->blade_points[off] =
                (uint8_t)(m->blade_points[off] + 1);  /* ldrb/adds/strb
                                                       * @0x32d0a-10 */
        }
        do_play(m, 0x1b, 0);
        return;
    }
    if (kc + 5 > 0) {                      /* bgt @0x32cb8 */
        if (kc != 0x30)                    /* cmp/bne @0x32cc0-6 */
            return;                        /* @0x32cc6 bne 0x32d24 */
    } else {
        if (kc + 0x10 != 0)                /* adds #0x10/bne @0x32cba-c */
            return;
    }
    call_set_popup_type(m, 0);             /* movs r0,#0 @0x32d16 + bl
                                            * 0x29e14 @0x32d18 */
    do_play(m, 0x1c, 0);                   /* movs r0,#0x1c @0x32d1c */
}

void ingamemenu_bladesimpleinfo_touch(InGameMenu *m)
{
    const OptionTouchPoint *t;
    const void *tb;

    if (m->get_touch_event == NULL)
        return;
    tb = m->get_touch_event();             /* bl 0x22e24 @0x32d4a */
    if (tb == NULL)
        return;
    t = (const OptionTouchPoint *)tb;
    if (m->ready_touch_press == NULL ||
        m->ready_touch_press() != 0)       /* bl 0x22d60/bne @0x32d50-6 */
        return;
    if (m->close_point_to_rect == NULL ||
        m->close_point_to_rect(t->x, t->y, 0x136,
                               m->scrheight - 0x41, 0x64,
                               0x23) == 0) /* bl 0x22fac/beq
                                            * @0x32d70-6; r2 = 0x9b<<1 =
                                            * 0x136, r3 = SCRH-0x41 */
        return;
    m->g_7d808 = m->g_10ea3e;              /* ldrb/strb @0x32d86-8 */
    call_set_popup_type(m, 0);             /* bl 0x29e14 @0x32d8a */
    do_play(m, 0x1b, 0);                   /* movs/bl @0x32d8e-92 */
}

/* ===== u525: statUpgradeTouch @0x30cb0 (contract_ingamemenu §10, asm
 * re-verificado insn a insn; pools 0x30e5c..0x30e8c verificados con
 * pyelftools: GOT 0x79eb4, CX 0x79210->0x1ec188, CY 0x79214->0x1ec184,
 * unitIndex 0x79318->0x11181c, cap 399 lit @0x30e6c, heroStr1 0x79708,
 * tempHeroStr 0x7970c, heroDex1 0x79710, tempHeroDex 0x79714,
 * heroInt1 0x79718, tempHeroInt 0x7971c, heroVit1 0x79720,
 * tempHeroVit 0x79724). CORRECCION §10: closePointToRect recibe
 * (w, h) en args 5/6 — celdas w=0xaa h=0x1e, botones w=0x50 h=0x23
 * (el contrato lista "0x1e, 0xaa"/"0x23, 0x50" intercambiados). ===== */
void ingamemenu_stat_upgrade_touch(InGameMenu *m)
{
    const OptionTouchPoint *t;
    const void *tb;
    int cx;
    int cy;
    int y;
    int last_rect;
    int i;

    if (m->get_touch_event == NULL)
        return;
    tb = m->get_touch_event();             /* bl 0x22e24 @0x30cb4 */
    if (tb == NULL)
        return;
    t = (const OptionTouchPoint *)tb;
    cx = m->screen_a;                      /* CX = *0x1ec188 @0x30cba-cc4 */
    cy = m->screen_b;                      /* CY = *0x1ec184 @0x30cc6-cc */
    if (m->ready_touch_press == NULL ||
        m->ready_touch_press() != 0)       /* bl 0x22d60/bne @0x30cce-d6 */
        return;

    /* loop 1 (0x30cd8..0x30d58): celdas STR/DEX/INT/VIT */
    y = cy - 0x46;                         /* subs #0x46 @0x30cde */
    last_rect = 0;
    for (i = 0; i < 4; i++) {              /* r6 = 0..3 @0x30cdc */
        int ret;

        ret = m->close_point_to_rect(t->x, t->y, cx + 0x23, y, 0xaa,
                                     0x1e);/* bl 0x22fac @0x30cf6;
                                            * arg5 w=0xaa, arg6 h=0x1e */
        last_rect = ret;                   /* str [sp+0x14] @0x30cfa */
        if (ret != 0) {
            const void *leader;
            uint16_t *stat;
            int pts;

            if (m->unit_index_11181c == NULL)
                return;                    /* AVISO: slot siempre valido */
            leader = *(void *const *)m->unit_index_11181c;
            if (leader == NULL)
                return;                    /* AVISO: lider siempre valido */
            /* pts = *(s32*)(lider+0xc0) @0x30d08-0a; cmp/bgt @0x30d0c */
            pts = *(const int *)((const uint8_t *)leader + 0xc0);
            if (pts <= 0)
                return;
            /* switch @0x30d14-2c (lits 0x30e70/74/78/7c): mismo orden
             * STR/DEX/INT/VIT que drawStatUpgrade §9 */
            stat = (i == 1) ? &m->g_11c596
                 : (i == 2) ? &m->g_11c590
                 : (i == 3) ? &m->g_11c58a : &m->g_11c59c;
            if ((int16_t)*stat > 399)      /* ldrh/lsls/asrs/cmp/ble
                                            * @0x30d30-3a; lit 0x30e6c */
                return;
            *stat = (uint16_t)(*stat + 1); /* adds r6,#1; strh
                                            * @0x30d3e-40 */
            *(int *)((uint8_t *)leader + 0xc0) = pts - 1;  /* subs r2,#1;
                                                            * str @0x30d3c/42 */
            m->reset_stat_count++;         /* bl 0x5d174 @0x30d44 */
            m->last_reset_unit = leader;
            if (m->reset_my_stat)
                m->reset_my_stat(leader);
            do_play(m, 0x1e, 0);           /* movs r0,r7(0x1e)/bl
                                            * @0x30d48-4c */
            return;                        /* b 0x30e54 */
        }
        y += 0x26;                         /* adds #0x26 @0x30d52 */
    }

    /* boton A (0x30d5a..0x30db4): guardar en espejos temp */
    if (m->close_point_to_rect(t->x, t->y, cx + 0x21, cy + 0x50, 0x50,
                               0x23) != 0) {/* bl 0x22fac @0x30d72;
                                             * arg5 w=0x50, arg6 h=0x23 */
        m->g_11c586 = m->g_11c59c;         /* strh @0x30d84-6 */
        m->g_11c584 = m->g_11c596;         /* @0x30d8e-92 */
        m->g_11c582 = m->g_11c590;         /* @0x30d98-9e */
        m->g_11c580 = m->g_11c58a;         /* @0x30da4-aa */
        /* QUIRK: r0 del bl 0x29e14 = [sp+0x14] = resultado del ultimo
         * rect del loop 1 = 0 @0x30dac; play r1 = mismo slot
         * @0x30db0-b4 */
        call_set_popup_type(m, last_rect);
        do_play(m, 0x1c, last_rect);
        return;
    }

    /* boton B (0x30db6..0x30e52): confirmar (ldm r5!,{r0,r1} recarga
     * touch y avanza r5 — sin consecuencia @0x30dba) */
    if (m->close_point_to_rect(t->x, t->y, cx + 0x7f, cy + 0x50, 0x50,
                               0x23) == 0) /* bl 0x22fac/beq
                                            * @0x30dc4-ca */
        return;
    {
        const void *leader;
        int pts;
        int diff;

        if (m->unit_index_11181c == NULL)
            return;                        /* AVISO: slot siempre valido */
        leader = *(void *const *)m->unit_index_11181c;  /* @0x30dcc-d0 */
        if (leader == NULL)
            return;                        /* AVISO: lider siempre valido */
        /* r5 = lider+0xc0 @0x30dd4-dd8; pts = [r5] @0x30dea */
        /* diff = (s16)heroX1 - (s16)tempHeroX (ldrsh/subs ANTES del
         * strh), heroX1 = tempHeroX (strh u16), por stat Str/Dex/Int/
         * Vit @0x30dda-30e44 */
        diff = (int16_t)m->g_11c59c - (int16_t)m->g_11c586;
        m->g_11c59c = m->g_11c586;         /* strh r1,[r7] @0x30dec:
                                            * heroStr1 = tempHeroStr */
        diff += (int16_t)m->g_11c596 - (int16_t)m->g_11c584;
        m->g_11c596 = m->g_11c584;         /* strh @0x30e0c */
        diff += (int16_t)m->g_11c590 - (int16_t)m->g_11c582;
        m->g_11c590 = m->g_11c582;         /* strh @0x30e20 */
        diff += (int16_t)m->g_11c58a - (int16_t)m->g_11c580;
        pts = *(const int *)((const uint8_t *)leader + 0xc0);
        *(int *)((uint8_t *)leader + 0xc0) = pts + diff;  /* str @0x30e42 */
        m->g_11c58a = m->g_11c580;         /* strh r7,[r4] @0x30e44 */
        m->reset_stat_count++;             /* bl 0x5d174 @0x30e46 */
        m->last_reset_unit = leader;
        if (m->reset_my_stat)
            m->reset_my_stat(leader);
        call_set_popup_type(m, 1);         /* movs r0,r6(ret=1)/bl
                                            * @0x30e4a-4c */
        do_play(m, 0x1c, 1);               /* movs r1,r6 @0x30e52 */
    }
}

/* setDrawItemInfoStartY @0x29e04: m->scroll_start_y (u194). */
static void isp_set_start_y(InGameMenu *m, int v)
{
    set_draw_item_info_start_y(m, v);
}

void ingamemenu_item_select_popup_key(InGameMenu *m)
{
    int total_line;
    int start_y;
    int kc;
    int cnt;
    int sel;

    total_line = m->item_info_total_line;  /* bl 0x2d968 @0x2db32 */
    start_y = m->scroll_start_y;           /* bl 0x2cb90 @0x2db3a */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                            /* ldrb/cmp/beq @0x2db42-4a */
    if (m->keycode_1066f4 == NULL)
        return;
    kc = *m->keycode_1066f4;               /* ldr @0x2db50 */

    if (kc == -1 || kc == 0x32) {          /* adds #1 beq @0x2db52;
                                            * cmp 0x32 @0x2db82-6 */
        if (total_line <= 3)               /* cmp/ble @0x2db94-6 */
            return;
        if (start_y + 0x14 <= 0x3e)        /* adds/cmp/ble @0x2db98-9c */
            isp_set_start_y(m, start_y + 0x14);   /* b 0x2dc0e */
        else
            isp_set_start_y(m, 0x3e);      /* movs r0,#0x3e @0x2dc0c */
        return;
    }
    if (kc == -2 || kc == 0x38) {          /* @0x2dba0/0x2db90-2 */
        int floor_y;

        if (total_line <= 3)
            return;
        floor_y = 0x7a - 0x14 * total_line;    /* muls rsbs adds
                                                * @0x2dba6-b0 */
        if (floor_y >= start_y - 0x14)     /* cmp/bge @0x2dbb2-4 */
            isp_set_start_y(m, floor_y);
        else
            isp_set_start_y(m, start_y - 0x14);   /* @0x2dbb6 */
        return;
    }
    if (kc == -3 || kc == 0x34) {          /* adds #3 beq @0x2db6e-70;
                                            * cmp 0x34 @0x2db78-a */
        cnt = m->g_11c941;                 /* ldrb @0x2dbbe */
        if ((int8_t)cnt <= 0)              /* lsls/cmp/ble @0x2dbc0-4 */
            return;
        sel = m->g_10ea4f;                 /* ldrb @0x2dbca */
        if (sel != 0)                      /* cmp/bne @0x2dbd4-6 */
            m->g_10ea4f = (uint8_t)(sel - 1);     /* strb @0x2dbde */
        else
            m->g_10ea4f = (uint8_t)(cnt - 1);     /* subs/strb
                                                   * @0x2dbd8-de */
        isp_set_start_y(m, 0x3e);          /* b 0x2dc0c */
        return;
    }
    if (kc == -4 || kc == 0x36) {          /* adds #4 beq @0x2db5a-c;
                                            * cmp 0x36 @0x2db88-a */
        cnt = m->g_11c941;
        if ((int8_t)cnt <= 0)              /* lsls/asrs/cmp/ble
                                            * @0x2dbe8-ee */
            return;
        sel = m->g_10ea4f;
        if ((int8_t)sel == cnt - 1)        /* subs r0,#1 / cmp
                                            * @0x2dbf2-00 */
            m->g_10ea4f = 0;               /* movs r3,#0 @0x2dbfa */
        else
            m->g_10ea4f = (uint8_t)(sel + 1);     /* adds/strb
                                                   * @0x2dc04-0a */
        isp_set_start_y(m, 0x3e);          /* movs r0,#0x3e @0x2dc0c */
        return;
    }
    if (kc == -5 || kc == 0x35) {          /* adds #5 beq @0x2db68-6c;
                                            * blt @0x2db8c */
        if (m->set_item_select_index)      /* ldrsb/bl 0x282f8
                                            * @0x2dc14-1c */
            m->set_item_select_index((int8_t)m->g_10ea4f);
        m->selected_button_type = 0x11;    /* movs/bl 0x29b7c
                                            * @0x2dc20-2 */
        return;                            /* sin reset de scroll */
    }
    if (kc == -0x10 || kc == 0x30) {       /* adds #0x10 beq
                                            * @0x2db64-6; cmp 0x30
                                            * @0x2db7e-80 */
        call_set_popup_type(m, 0);         /* movs/bl @0x2dc28-2a */
        if (m->free_tmp_item_inven)        /* bl 0x638dc @0x2dc2e */
            m->free_tmp_item_inven();
        do_play(m, 0x1c, 0);               /* movs/bl @0x2dc32-6 */
        return;
    }
    /* default: out @0x2dc3a (pop), sin efecto. */
}

void ingamemenu_item_select_popup_touch(InGameMenu *m)
{
    const OptionTouchPoint *t;
    int total_line;
    int start_y;
    int sa;                                /* screen_a *0x1ec188 (S1) */
    int sb;                                /* screen_b *0x1ec184 (S2) */
    int r3;                                /* [sp+0xc], se reutiliza */
    int r14;                               /* [sp+0x14], se reutiliza */
    int i;
    int hit;

    const void *tb;

    if (m->get_touch_event == NULL)
        return;
    tb = m->get_touch_event();             /* bl 0x22e24 @0x2dc54 */
    if (tb == NULL)
        return;
    t = (const OptionTouchPoint *)tb;
    total_line = m->item_info_total_line;  /* bl 0x2d968 @0x2dc5a */
    start_y = m->scroll_start_y;           /* bl 0x2cb90 @0x2dc60 */
    if (m->set_item_select_index)          /* movs/rsbs/bl 0x282f8
                                            * @0x2dc66-6c: -1 preventivo */
        m->set_item_select_index(-1);
    if (*(const int *)((const uint8_t *)tb + 0x14) == 1)  /* ldr
                                            * [r4,#0x14]/cmp @0x2dc70-6 */
        m->item_info_scroll_memo = start_y;    /* str [r3,#4]
                                                * @0x2dc7e */
    if (m->ready_touch_press == NULL ||
        m->ready_touch_press() != 0)       /* bl 0x22d60/bne
                                            * @0x2dc80-8 */
        return;
    if (m->close_point_to_rect == NULL)
        return;
    sa = m->screen_a;                      /* S1 @0x2dc8a-94 */
    sb = m->screen_b;                      /* S2 @0x2dc9a-a0 */

    /* fila 1 info (0x2dc8a..0x2dcca): (S1-0x64, S2+0xa, 0xb4, 0x1e) */
    if (m->close_point_to_rect(t->x, t->y, sa - 0x64, sb + 0xa, 0xb4,
                               0x1e) != 0) {
        if (total_line <= 3)               /* cmp/bgt @0x2dcb8-be */
            return;
        if (start_y + 0x14 <= 0x3e)        /* adds/cmp/bgt
                                            * @0x2dcc0-6 */
            isp_set_start_y(m, start_y + 0x14);   /* b 0x2de90 */
        else
            isp_set_start_y(m, 0x3e);      /* movs @0x2de8e */
        return;
    }

    /* fila 2 info (0x2dccc..0x2dd04): (S1-0x64, S2+0x28, 0xb4, 0x1e);
     * ret guardado en r3 @0x2dce0 (luego es el quirk del Cerrar) */
    r3 = m->close_point_to_rect(t->x, t->y, sa - 0x64, sb + 0x28, 0xb4,
                                0x1e);
    if (r3 != 0) {
        int floor_y;

        if (total_line <= 3)
            return;
        floor_y = 0x7a - 0x14 * total_line;
        if (floor_y < start_y - 0x14)      /* cmp/blt @0x2dcfc-fe */
            isp_set_start_y(m, start_y - 0x14);   /* @0x2dd02 */
        else
            isp_set_start_y(m, floor_y);   /* b 0x2de90 */
        return;
    }

    /* Cerrar (0x2dd06..0x2dd38): (SCRWIDTH-0x1e, r3 = ret fila 2 = 0,
     * 0x1e, 0x1e) — QUIRK u526: el 4o arg es el ret del rect anterior,
     * NO screen_b-0x1e (esquina sup. derecha con defaults) */
    if (m->close_point_to_rect(t->x, t->y, m->scrwidth - 0x1e, r3,
                               0x1e, 0x1e) != 0) {
        call_set_popup_type(m, r3);        /* ldr r0,[sp,0xc]/bl
                                            * @0x2dd26-8: quirk, = 0 */
        if (m->free_tmp_item_inven)
            m->free_tmp_item_inven();
        do_play(m, 0x1c, r3);              /* ldr r1,[sp,0xc] @0x2dd32 */
        return;
    }

    /* Confirmar (0x2dd3a..0x2dd6e): (S1-0x32, S2+0x5d, 0x64, 0x1e);
     * ret guardado en r14 @0x2dd56 */
    r14 = m->close_point_to_rect(t->x, t->y, sa - 0x32, sb + 0x5d, 0x64,
                                 0x1e);
    if (r14 != 0) {
        if (m->set_item_select_index)      /* ldrsb/bl @0x2dd5c-64 */
            m->set_item_select_index((int8_t)m->g_10ea4f);
        m->selected_button_type = 0x11;    /* movs/bl @0x2dd68-a */
        return;
    }

    /* Página -5 (0x2dd70..0x2ddc2): (S2-0x4f, S1-0x96, 0x28, 0x1e) —
     * CORRECCION u526: ejes intercambiados vs contrato (r1 = [sp+0x10]
     * = S2 para x, r2 = [r5] = S1 para y @0x2dd70-7e); con 480x320 la
     * y = 384 queda fuera de pantalla (quirk de reutilización) */
    if (m->close_point_to_rect(t->x, t->y, sb - 0x4f, sa - 0x96, 0x28,
                               0x1e) != 0) {
        int cnt = m->g_11c941;             /* ldrb @0x2dd94 */

        if ((int8_t)cnt <= 0)              /* lsls/cmp/bgt
                                            * @0x2dd96-9c */
            return;
        i = m->g_10ea4f;                   /* ldrb @0x2dda2 */
        if (i != 0) {                      /* cmp/bne @0x2dda6-8 */
            if ((int8_t)i > 4)             /* lsls/asrs/cmp/ble
                                            * @0x2ddb0-b8 */
                m->g_10ea4f = (uint8_t)(i - 5);   /* subs/strb
                                                   * @0x2ddba-c0 */
            else
                m->g_10ea4f = (uint8_t)r14;       /* ldr r3,[sp,0x14]/
                                                   * strb @0x2ddb4-c0:
                                                   * quirk = ret Confirmar
                                                   * (= 0 aqui) */
        } else {
            m->g_10ea4f = (uint8_t)(cnt - 1);     /* subs/strb
                                                   * @0x2ddaa-ac */
        }
        isp_set_start_y(m, 0x3e);          /* b 0x2de8e */
        return;
    }

    /* Página +5 (0x2ddc4..0x2de1a): (S1+0x6e, S2-0x4f, 0x28, 0x1e) */
    if (m->close_point_to_rect(t->x, t->y, sa + 0x6e, sb - 0x4f, 0x28,
                               0x1e) != 0) {
        int cnt = m->g_11c941;

        if ((int8_t)cnt <= 0)              /* ldrb/lsls/asrs/cmp/ble
                                            * @0x2dde0-e8 */
            return;
        i = m->g_10ea4f;
        if ((int8_t)i == cnt - 1)          /* ldrsh/cmp/bne
                                            * @0x2ddf4-fa */
            m->g_10ea4f = 0x84;            /* BUG del binario: byte
                                            * bajo de [sp+0x18] = ptr
                                            * S2 0x1ec184 @0x2ddfc-02,
                                            * reproducido tal cual */
        else if ((int8_t)i + 4 >= cnt - 1) /* subs r3,#1/adds r4,#4/
                                            * cmp/bge @0x2de06-10 */
            m->g_10ea4f = (uint8_t)(cnt - 1);     /* @0x2de18 */
        else
            m->g_10ea4f = (uint8_t)(i + 5);       /* adds/strb
                                                   * @0x2de12-18 */
        isp_set_start_y(m, 0x3e);          /* b 0x2de8e */
        return;
    }

    /* Grid 5 celdas (0x2de1c..0x2de8c): (S1-0x6e + i*0x2d, S2-0x63,
     * 0x28, 0x23); primer hit guarda i en r3 ([sp+0xc] init 0xff) */
    hit = 0xff;
    {
        int x0 = m->screen_a - 0x6e;       /* ldr [r5]/subs @0x2de1e-24 */
        int y0 = sb - 0x63;                /* ldr [sp,0x10]/subs
                                            * @0x2de1c-22 */

        for (i = 0; i < 5; i++) {          /* r5 u8 0..4 @0x2de46-54 */
            if (m->close_point_to_rect(t->x, t->y, x0 + i * 0x2d, y0,
                                       0x28, 0x23) != 0) {
                if (hit == 0xff)           /* str r5,[sp,0xc]
                                            * @0x2de44 solo el 1er hit */
                    hit = i;
            }
        }
    }
    if (hit > 4)                           /* cmp #4/bhi @0x2de5c-e */
        return;                            /* sin coda si ninguna celda */
    {
        int cnt = m->g_11c941;
        int sel;
        int q;

        if ((int8_t)cnt <= 0)              /* ldrb/lsls/asrs/cmp/ble
                                            * @0x2de64-6c */
            return;
        sel = m->g_10ea4f;
        /* __divsi3 0x6e9b8((s8)sel, 5) @0x2de76: el divisor 5 viaja en
         * r1 desde el (s8) del indice al salir del bucle (quirk
         * verificado, halfwords 0x0629/0x1609) */
        q = (int8_t)sel / 5;
        sel = (uint8_t)(q * 5 + hit);      /* lsls #2/adds/lsls/lsrs
                                            * @0x2de7a-82 */
        if ((int8_t)sel < (int8_t)cnt)     /* lsls/asrs/cmp/bge
                                            * @0x2de84-8a */
            m->g_10ea4f = (uint8_t)sel;    /* strb @0x2de8c */
    }
    isp_set_start_y(m, 0x3e);              /* coda @0x2de8e-90 */
}

void ingamemenu_item_select_popup_touch2(InGameMenu *m)
{
    const OptionTouchPoint *t;
    const void *tb;
    int total_line;
    int start_y;
    int sb;                                /* screen_b *0x1ec184 */
    int r3;                                /* [sp+0xc], se reutiliza */
    int r14;                               /* [sp+0x14] -> ret Confirmar */
    int i;
    int hit;

    if (m->get_touch_event == NULL)
        return;
    tb = m->get_touch_event();             /* bl 0x22e24 @0x2deb8 */
    if (tb == NULL)
        return;
    t = (const OptionTouchPoint *)tb;
    total_line = m->item_info_total_line;  /* bl 0x2d968 -> [sp+0x10] */
    start_y = m->scroll_start_y;           /* bl 0x2cb90 -> [sp+0x14] */
    if (m->set_item_select_index)          /* movs/rsbs/bl 0x282f8
                                            * @0x2deca-d0: -1 preventivo */
        m->set_item_select_index(-1);
    if (*(const int *)((const uint8_t *)tb + 0x14) == 1)  /* ldr
                                            * [r4,#0x14]/cmp @0x2ded4-8 */
        m->item_info_scroll_memo2 = start_y;   /* str [r3,#8] @0x2dee2 */
    if (m->ready_touch_press == NULL ||
        m->ready_touch_press() != 0)       /* bl 0x22d60/bne
                                            * @0x2dee4-ec */
        return;
    if (m->close_point_to_rect == NULL)
        return;
    sb = m->screen_b;                      /* S2 @0x2def4-f8 */

    /* fila 1 info (0x2deee..0x2df22): (0x14, S2+0xa, 0xf0, 0x1e) —
     * CORRECCION u528: x = 0x14 fijo y h = 0x1e */
    if (m->close_point_to_rect(t->x, t->y, 0x14, sb + 0xa, 0xf0,
                               0x1e) != 0) {
        if (total_line <= 3)               /* cmp/bgt @0x2df10-6 */
            return;
        if (start_y + 0x14 > 0x3e)         /* adds/cmp/bgt
                                            * @0x2df18-22 */
            isp_set_start_y(m, 0x3e);      /* b 0x2e0c8 */
        else
            isp_set_start_y(m, start_y + 0x14);   /* b 0x2e0ca */
        return;
    }

    /* fila 2 info (0x2df24..0x2df5c): (0x14, S2+0x28, 0xf0, 0x1e);
     * ret guardado en r3 @0x2df38 (luego es el quirk del Cerrar) */
    r3 = m->close_point_to_rect(t->x, t->y, 0x14, sb + 0x28, 0xf0,
                                0x1e);
    if (r3 != 0) {
        int floor_y;

        if (total_line <= 3)
            return;
        floor_y = 0x7a - 0x14 * total_line;    /* muls/adds @0x2df46-50 */
        if (floor_y < start_y - 0x14)      /* cmp/blt @0x2df54-a */
            isp_set_start_y(m, start_y - 0x14);
        else
            isp_set_start_y(m, floor_y);
        return;
    }

    /* Cerrar (0x2df5e..0x2df8a): (SCRWIDTH-0x1e, r3 = ret fila 2 = 0,
     * 0x1e, 0x1e) — mismo quirk de y que v1 (slot 0x791f8 verificado
     * para el x) */
    if (m->close_point_to_rect(t->x, t->y, m->scrwidth - 0x1e, r3,
                               0x1e, 0x1e) != 0) {
        call_set_popup_type(m, r3);        /* ldr r0,[sp,0xc]/bl
                                            * 0x29e14 @0x2df78-7a */
        if (m->free_tmp_item_inven)
            m->free_tmp_item_inven();      /* bl 0x638dc @0x2df7e */
        do_play(m, 0x1c, r3);              /* ldr r1,[sp,0xc] @0x2df84 */
        return;
    }

    /* Confirmar (0x2df8c..0x2dfb8): (0x5a, S2+0x5d, 0x64, 0x1e);
     * ret guardado en r14 @0x2dfa0 */
    r14 = m->close_point_to_rect(t->x, t->y, 0x5a, sb + 0x5d, 0x64,
                                 0x1e);
    if (r14 != 0) {
        if (m->set_item_select_index)      /* ldrsb/bl @0x2dfa6-ae */
            m->set_item_select_index((int8_t)m->g_10ea4f);
        m->selected_button_type = 0x11;    /* movs/bl 0x29b7c
                                            * @0x2dfb2-4 */
        return;
    }

    /* Página -5 (0x2dfba..0x2e002): (r14 = ret Confirmar = 0, 0x55,
     * 0x1e, 0x28) — CORRECCION u528: w/h = 0x1e/0x28 */
    if (m->close_point_to_rect(t->x, t->y, r14, 0x55, 0x1e,
                               0x28) != 0) {
        int cnt = m->g_11c941;             /* ldrb @0x2dfd6 */

        if ((int8_t)cnt <= 0)              /* lsls/cmp/ble
                                            * @0x2dfd8-dc */
            return;
        i = m->g_10ea4f;                   /* ldrb @0x2dfe2 */
        if (i == 0)                        /* cmp/bne @0x2dfe6-8 */
            m->g_10ea4f = (uint8_t)(cnt - 1);     /* subs/strb
                                                   * @0x2dfea-ec */
        else if ((int8_t)i <= 4)           /* lsls/asrs/cmp/ble
                                            * @0x2dff0-f8 */
            m->g_10ea4f = (uint8_t)r14;    /* ldr r3,[sp,0xc]/strb
                                            * @0x2dff4-0x2e000: quirk
                                            * = ret Confirmar (= 0) */
        else
            m->g_10ea4f = (uint8_t)(i - 5);       /* subs/strb
                                                   * @0x2dffa-0x2e000 */
        isp_set_start_y(m, 0x3e);          /* b 0x2e0c8 */
        return;
    }

    /* Página +5 (0x2e004..0x2e056): (0xe6, 0x55, 0x28, 0x28) —
     * CORRECCION u528: h = 0x28 */
    if (m->close_point_to_rect(t->x, t->y, 0xe6, 0x55, 0x28,
                               0x28) != 0) {
        int cnt = m->g_11c941;             /* ldrb @0x2e01c */

        if ((int8_t)cnt <= 0)              /* lsls/asrs/cmp/ble
                                            * @0x2e01e-24 */
            return;
        i = m->g_10ea4f;
        if ((int8_t)i == cnt - 1)          /* subs r0,#1/cmp
                                            * @0x2e028-36 */
            m->g_10ea4f = (uint8_t)total_line;    /* ldrb [sp+0x10]/
                                                   * strb @0x2e038-3e:
                                                   * CORRECCION u528 —
                                                   * [sp+0x10] = L, no 0 */
        else if ((int8_t)i + 4 >= cnt - 1) /* subs/adds/cmp/bge
                                            * @0x2e042-4c */
            m->g_10ea4f = (uint8_t)(cnt - 1);     /* strb @0x2e054 */
        else
            m->g_10ea4f = (uint8_t)(i + 5);       /* adds/strb
                                                   * @0x2e04e-54 */
        isp_set_start_y(m, 0x3e);          /* b 0x2e0c8 */
        return;
    }

    /* Grid 5 celdas (0x2e058..0x2e0c6): (0x19 + 0x2d*i, S2-0x71,
     * 0x28, 0x23); store INCONDICIONAL en cada hit (@0x2e086) →
     * último hit gana; [sp+0xc] init 0xff @0x2e060 */
    hit = 0xff;
    for (i = 0; i < 5; i++) {              /* r6 u8 0..4 @0x2e088-8c */
        if (m->close_point_to_rect(t->x, t->y, 0x19 + i * 0x2d,
                                   sb - 0x71, 0x28, 0x23) != 0)
            hit = i;                       /* str r7,[sp,0xc] */
    }
    if ((unsigned char)hit > 4)            /* lsls/lsrs/cmp/bhi
                                            * @0x2e090-6 */
        return;                            /* sin coda si ninguna */
    {
        int cnt = m->g_11c941;             /* ldrb @0x2e09c */
        int sel;
        int q;

        if ((int8_t)cnt <= 0)              /* lsls/asrs/cmp/ble
                                            * @0x2e09e-a4 */
            return;
        sel = m->g_10ea4f;
        if ((int8_t)sel <= 0)              /* gate adicional
                                            * @0x2e0a2-4 */
            return;
        /* __divsi3 0x6e9b8((s8)sel, 5) @0x2e0b0: divisor EXPLICITO
         * r6 = 5 (adds r1,r6 @0x2e0aa; r6 queda en 5 al salir del
         * bucle), a diferencia del quirk de viaje de §3 */
        q = (int8_t)sel / 5;
        sel = (uint8_t)(q * 5 + hit);      /* lsls #2/adds/lsls/lsrs
                                            * @0x2e0b4-be */
        if ((int8_t)sel < (int8_t)cnt)     /* lsls/asrs/cmp/bge
                                            * @0x2e0be-c6 */
            m->g_10ea4f = (uint8_t)sel;    /* strb @0x2e0c6 */
    }
    isp_set_start_y(m, 0x3e);              /* coda @0x2e0c8-ca */
}

/* resetJoyPad4iPad @0x4fa8c (contract_unidades §4, u535): verificado
 * insn a insn contra tools/fase0_dis.py 0x4fa8c 0x4fb4c. */
void ingamemenu_reset_joypad_4_ipad(const JoyPadEnv *env)
{
    unsigned int *jp = env->joypad_data;            /* r2 @0x4fa96-a2 */
    unsigned int *jd = env->joypad_data2;           /* r3 @0x4fa98-a0 */
    int w = env->scr_width;                         /* r4, doble ind @0x4faa4-b4 */
    int h = env->scr_height;                        /* r0 @0x4fab6 */
    int v;

    jp[0] = jd[0] = 0x50;                           /* str WORD @0x4faa6-8 */
    v = h - 0x50;
    jp[1] = jd[1] = v;                              /* @0x4fafe-b00 */
    jp[2] = jd[2] = 1;                              /* @0x4fb04-6 */
    v = w - 0x3c;
    jp[3] = jd[3] = v;                              /* @0x4fabc-be */
    jd[4] = h - 0x3c;                               /* @0x4fac4 */
    v = w - 0xe6;
    jp[6] = jd[6] = v;                              /* @0x4faca-c */
    jp[4] = h - 0x2d;                               /* @0x4fad2 */
    jd[7] = h - 0x2d;                               /* @0x4fad4 */
    v = w - 0xa8;
    jp[9] = jd[9] = v;                              /* @0x4fada-c */
    v = h - 0x32;
    jp[10] = jd[10] = v;                            /* @0x4fae2-4 */
    v = w - 0x93;
    jp[12] = jd[12] = v;                            /* @0x4faea-c */
    v = h - 0x69;
    jp[13] = jd[13] = v;                            /* @0x4faf6-8 */
    v = w - 0x69;
    jp[15] = jd[15] = v;                            /* @0x4fb16-8 */
    jp[5] = jd[5] = 1;                              /* +0x14 @0x4fb08-a */
    jp[8] = jd[8] = 1;                              /* +0x20 @0x4fb0c-e */
    jp[11] = jd[11] = 1;                            /* +0x2c @0x4fb10-2 */
    jp[14] = 1;                                     /* +0x38 @0x4fb14 */
    v = h - 0x93;
    jp[16] = jd[16] = v;                            /* @0x4fb22-4 */
    jd[14] = 1;                                     /* +0x38 @0x4fb28 */
    jp[17] = jd[17] = 1;                            /* +0x44 @0x4fb2a-c */
    v = w - 0x32;
    jp[18] = jd[18] = v;                            /* @0x4fb2e-30 */
    v = h - 0xa8;
    jp[19] = jd[19] = v;                            /* @0x4fb32-4 */
    jp[20] = jd[20] = 1;                            /* +0x50 @0x4fb36-8 */
    v = w - 0x32;
    jp[21] = jd[21] = v;                            /* @0x4fb3a-c */
    v = h - 0xd4;
    jp[22] = jd[22] = v;                            /* @0x4fb3e-40 */
    jp[23] = jd[23] = 1;                            /* +0x5c @0x4fb42-4 */
    env->load_joypad_from_file();                   /* bl 0x49e30 @0x4fb46 */
}

/* resetJoyPadTouchdata4iPad @0x4fb5c (contract_unidades §4, u535):
 * verificado insn a insn contra tools/fase0_dis.py 0x4fb5c 0x4fc58. */
void ingamemenu_reset_joypad_touchdata_4_ipad(const JoyPadEnv *env)
{
    unsigned int *const *gpi = env->game_playing_img;
                                                    /* r6 @0x4fb5e-66 */
    const unsigned int *jp = env->joypad_data;      /* r4 @0x4fb60/76 */
    unsigned int *td = env->joypad_touch_data;      /* r5 @0x4fb62/7e */
    const unsigned int *img;

    img = gpi[0x47];                                /* [r7+0x20] @0x4fb70 */
    td[0] = env->calc_scaled_size((int)img[5], (int)jp[2]);
                                                    /* bl 0x6cc9a/0x4fa5c */
    td[1] = env->calc_scaled_size((int)img[6], (int)jp[2]);
                                                    /* bl 0x6cc9e/0x4fa5c */
    img = gpi[0x1e];                                /* [r6+0x78] @0x4fb90 */
    td[2] = env->calc_scaled_size((int)img[5], (int)jp[5]);
    td[3] = env->calc_scaled_size((int)img[6], (int)jp[5]);
    img = gpi[0x14];                                /* [r6+0x50] @0x4fbac */
    td[4] = env->calc_scaled_size((int)img[5], (int)jp[8]);
    td[5] = env->calc_scaled_size((int)img[6], (int)jp[8]);
    gpi += 1;                                       /* adds r6,#4 @0x4fbc6 */
    img = gpi[0x1f];                                /* [r6+0x7c]=gpi+0x80 */
    td[6] = env->calc_scaled_size((int)img[5], (int)jp[11]);
    td[7] = env->calc_scaled_size((int)img[6], (int)jp[11]);
    td[8] = env->calc_scaled_size((int)img[5], (int)jp[14]);
    td[9] = env->calc_scaled_size((int)img[6], (int)jp[14]);
    td[10] = env->calc_scaled_size((int)img[5], (int)jp[17]);
    td[11] = env->calc_scaled_size((int)img[6], (int)jp[17]);
    td[12] = env->calc_scaled_size((int)img[5], (int)jp[20]);
    td[13] = env->calc_scaled_size((int)img[6], (int)jp[20]);
    td[14] = env->calc_scaled_size((int)img[5], (int)jp[23]);
    td[15] = env->calc_scaled_size((int)img[6], (int)jp[23]);
}

/* drawGameInfo @0x3ea84 (164 B, dynsym 0x3ea85): (cx=r0, y=r1) —
 * pagina '$' del Help: tabla de controles en 2 columnas. */
void ingamemenu_draw_game_info(InGameMenu *m, int cx, int y)
{
    int i;

    if (m->grp_set_color)
        m->grp_set_color(0x249200);         /* ldr pool @0x3ea8a-e */
    if (m->grp_fill_box)                    /* bl 0x69370 @0x3ea8c-a8:
                                             * r0=cx-0x82, r2=0x82<<1=0x104,
                                             * r3=0x73, [sp]=0, [sp,4]=0 */
        m->grp_fill_box(cx - 0x82, y, 0x104, 0x73, 0, 0);
    for (i = 0; i < 6; i++) {               /* r5=0..5 @0x3eaac-b4 */
        if (m->grp_set_color)               /* ldr pool @0x3eaae-b0
                                             * (=0xffffff) */
            m->grp_set_color(0xffffff);
        if (m->grp_draw_box)                /* bl 0x69468 @0x3eac0:
                                             * r0=cx-0x82, r2=0x87,
                                             * r3=0x13, [sp]=[sp,4]=0 */
            m->grp_draw_box(cx - 0x82, y, 0x87, 0x13, 0, 0);
        if (m->grp_draw_box)                /* @0x3ead0: r0=cx+5,
                                             * r2=0x7d, r3=0x13 */
            m->grp_draw_box(cx + 5, y, 0x7d, 0x13, 0, 0);
        if (m->grp_set_color)               /* movs r0,#0 @0x3ead4-d6 */
            m->grp_set_color(0);
        if (m->gl_draw_string)              /* bl 0x6c414 @0x3eaf2:
                                             * r0 = *(0x798a0)+32*i,
                                             * r1=cx-0x3f, r2=y+2, r3=1 */
            m->gl_draw_string(m->game_info_left ?
                              m->game_info_left + 32 * i : 0,
                              cx - 0x3f, y + 2, 1);
        if (m->gl_draw_string)              /* @0x3eb0a: r0 = *(0x798a4)
                                             * +32*i, r1=cx+0x43 */
            m->gl_draw_string(m->game_info_right ?
                              m->game_info_right + 32 * i : 0,
                              cx + 0x43, y + 2, 1);
        y += 0x13;                          /* adds r4,#0x13 @0x3eb0e */
    }
}

/* drawInGameMenuHelp @0x3eb28 (392 B, dynsym 0x3eb29). */
void ingamemenu_draw_help(InGameMenu *m)
{
    int cx = m->screen_a;                   /* r5 = *(0x1ec188) @0x3eb32-8 */
    int cy = m->screen_b;                   /* r6 = *(0x1ec184) @0x3eb3a-e */
    int idx2 = (int8_t)m->g_10ea3d;         /* ldrb+sxtb @0x3eb92-6 */
    int page_total;
    char *tmp = m->tmp_10675c;              /* r5 = *(0x7922c) @0x3ec06 */
    int x;

    if (m->draw_game_ui_box)                /* bl 0x61670 @0x3eb54:
                                             * [sp]=0, [sp,4]=1 */
        m->draw_game_ui_box(cx - 0x8c, cy - 0x5d, 0x118, 0xd8, 0, 1);
    if (m->grp_set_color)                   /* pool @0x3ec7c (=0xffba00)
                                             * @0x3eb58-5a */
        m->grp_set_color(0xffba00);
    if (m->gl_set_font_type)                /* movs r0,#2 @0x3eb5e */
        m->gl_set_font_type(2);
    if (m->gl_draw_string)                  /* bl 0x6c414 @0x3eb74:
                                             * "KEY_STR_3" @0x765ec
                                             * (0x37a78 + pc 0x3eb74) */
        m->gl_draw_string("KEY_STR_3", cx - 0x82, cy - 0x48, 0);
    if (m->gl_set_font_type)                /* movs r0,#1 @0x3eb78 */
        m->gl_set_font_type(1);
    if (m->grp_set_color)                   /* pool @0x3ec84 (=0xff5000)
                                             * @0x3eb7e-80 */
        m->grp_set_color(0xff5000);
    if (m->gl_draw_string)                  /* bl 0x6c414 @0x3eba2:
                                             * KEY_STR_211 + 0x27*(s8)idx2
                                             * (muls @0x3eb98), r1=cx+0x82,
                                             * r2=cy-0x48, r3=2 */
        m->gl_draw_string(m->key_str_211 ?
                          m->key_str_211 + 0x27 * idx2 : 0,
                          cx + 0x82, cy - 0x48, 2);
    if ((uint8_t)m->g_10ea3d == 0x24) {     /* cmp r2,#0x24 @0x3ebae */
        ingamemenu_draw_game_info(m, cx, cy - 0x2f);
                                            /* bl 0x3ea84 @0x3ebb8 */
    } else {
        x = cx - 0x78;                      /* subs r1,#0x78 @0x3ebce */
        if (idx2 == 0x23)                   /* cmp r3,#0x23 @0x3ebd0 */
            x = cx;                         /* ldr r1,[r7] = CX
                                             * @0x3ebd4 */
        if (m->draw_simple_text)            /* bl 0x622ac @0x3ebec:
                                             * r0 = HELP_EXP_0 + 385*idx2
                                             * ((i*3)<<7+i @0x3ebc0-c8),
                                             * r3=0xf0, [sp]=3,
                                             * [sp,4]=(idx2==0x23)
                                             * (rsbs/adcs @0x3ebd8-e0;
                                             * ERRATA §13.2: el contrato
                                             * decia (idx2==0)),
                                             * [sp,8]=0xf4bd85 */
            m->draw_simple_text(m->help_exp_0 ?
                                m->help_exp_0 + 385 * idx2 : 0,
                                x, cy - 0x2f, 0xf0, 3,
                                idx2 == 0x23, 0xf4bd85);
    }
    if (m->grp_set_color)                   /* pool @0x3ec98 (=0x7ba8d0)
                                             * @0x3ebf4-fc */
        m->grp_set_color(0x7ba8d0);
    page_total = (m->help_flag_106978 &&
                  *m->help_flag_106978 == 1) ? 0x25 : 0x24;
                                            /* ldrb [*(0x793e8)] == 1
                                             * @0x3ec08-c (ERRATA §13.1:
                                             * el contrato decia
                                             * *(0x13540c)) */
    if (tmp)                                /* sprintf blx 0x1ad34
                                             * @0x3ec32: "%d / %d"
                                             * @0x767f6 (0x379da + pc
                                             * 0x3ec1c, ambas ramas) */
        sprintf(tmp, "%d / %d", idx2 + 1, page_total);
    if (m->gl_draw_string)                  /* bl 0x6c414 @0x3ec3e:
                                             * r1=cx+2, r2=cy+0x61, r3=1 */
        m->gl_draw_string(tmp ? tmp : "", cx + 2, cy + 0x61, 1);
    if (m->grp_draw_image) {                /* F = *(0x79ebc) @0x3ec48 */
        const int32_t *f = m->ui_79ebc;

        if (f) {
            m->grp_draw_image(f[8], cx - 0x2b, cy + 0x61, 0, 0);
                                            /* bl 0x6964a @0x3ec54:
                                             * F[0x20], r1=cx-0x2b */
            m->grp_draw_image(f[9], cx + 0x1d, cy + 0x61, 0, 0);
                                            /* @0x3ec64: F[0x24],
                                             * r1=cx+0x1d */
        }
    }
    if (m->draw_cancel_button)              /* bl 0x60bdc @0x3ec68 */
        m->draw_cancel_button();
}

/* drawInGameMenuLostMemory @0x3cd6c (816 B, dynsym 0x3cd6d). */
void ingamemenu_draw_lostmemory(InGameMenu *m)
{
    int idx2 = (int8_t)m->g_10ea3d;         /* ldrb+sxtb @0x3cd7a-80 */
    int row0 = 6 * (idx2 / 6);              /* idivmod 0x6e9b8 @0x3cd84 +
                                             * muls #6, (u16) @0x3cd8e-94 */
    int cur = idx2 % 6;                     /* resto 0x6ea94 @0x3cd98-a4 */
    int w = m->scrwidth;                    /* r2 = *(0x1ec190) @0x3cdaa */
    int h = m->scrheight;                   /* ip = *(0x1ec18c) @0x3cdb0 */
    int cx = m->screen_a;                   /* r1 = *(0x1ec188) @0x3cdb8 */
    int cy = m->screen_b;                   /* r1 = *(0x1ec184) @0x3cdc8 */
    int x0 = cx - w / 2;                    /* sp[0x1c] @0x3cdb4-be */
    int y0 = cy - h / 2;                    /* sp[0x20] @0x3cdc4-ce */
    int y = 0x3a;                           /* movs r0,#0x3a @0x3ce18 */
    int i;
    const int32_t *f = m->ui_79ebc;         /* *(0x79ebc) @0x3cfc4 */

    if (m->draw_game_ui_box)                /* bl 0x61670 @0x3cddc:
                                             * r2=w, r3=h, [sp]=0,
                                             * [sp,4]=2 */
        m->draw_game_ui_box(x0, y0, w, h, 0, 2);
    if (m->draw_game_ui_width_box)          /* bl 0x61964 @0x3cdf0:
                                             * r0=x0+4, r1=y0+4, r2=0x8c,
                                             * r3=0, [sp]=0x11 */
        m->draw_game_ui_width_box(x0 + 4, y0 + 4, 0x8c, 0, 0x11);
    if (m->grp_set_color)                   /* pool @0x3d054 (=0xded7de)
                                             * @0x3cdf4-f6 */
        m->grp_set_color(0xded7de);
    if (m->gl_set_font_type)                /* movs r0,#2 @0x3cdfa */
        m->gl_set_font_type(2);
    if (m->draw_thick_string)               /* bl 0x61e82 @0x3ce0e:
                                             * "KEY_STR_239" @0x76561
                                             * (0x39753 + pc 0x3ce0e),
                                             * r1=x0+0x4a, r2=y0+0xe */
        m->draw_thick_string("KEY_STR_239", x0 + 0x4a, y0 + 0xe, 4);
    if (m->gl_set_font_type)                /* movs r0,#1 @0x3ce12 */
        m->gl_set_font_type(1);
    for (i = 0; i < 6; i++) {               /* r0=0..5 @0x3ce26-b2 */
        int abs_idx = row0 + i;             /* sp[0x3c] @0x3ce7a-c */
        int flag = m->g_110c50 ?
                   m->g_110c50[abs_idx] : 0;/* ldrb @0x3ce84 */
        char *tmp = m->tmp_10675c;          /* r4 = *(0x7922c) @0x3cea2 */

        if (m->grp_set_color)               /* pool @0x3d05c (=0x233145)
                                             * @0x3ce26-8 */
            m->grp_set_color(0x233145);
        if (m->grp_fill_box)                /* bl 0x69370 @0x3ce40:
                                             * r0=0x14, r1=y-3, r2=0xdc,
                                             * r3=0x15, [sp]=0, [sp,4]=2 */
            m->grp_fill_box(0x14, y - 3, 0xdc, 0x15, 0, 2);
        if ((uint16_t)i == (uint16_t)cur) { /* cmp @0x3ce52 */
            if (m->grp_set_color)           /* pool @0x3d060
                                             * (=0x4263a6) @0x3ce56-8 */
                m->grp_set_color(0x4263a6);
            if (m->grp_fill_box)            /* @0x3ce6c (mismos args) */
                m->grp_fill_box(0x14, y - 3, 0xdc, 0x15, 0, 2);
        }
        if (flag != 0) {
            if (m->grp_set_color)           /* i==cur ? 0xffc000
                                             * (pool @0x3d068) :
                                             * 0x298ad9 (@0x3d06c)
                                             * @0x3ce8c-98 */
                m->grp_set_color(i == cur ? 0xffc000 : 0x298ad9);
            if (tmp)                        /* strcpy blx 0x1ad28
                                             * @0x3ceae: r1 = *(0x79890)
                                             * + 0x29*abs (muls @0x3cea6) */
                strcpy(tmp, m->lm_names ?
                       m->lm_names + 0x29 * abs_idx : "");
            if (m->gl_draw_string)          /* bl 0x6c414 @0x3ceba:
                                             * r0=tmp, r1=0x82, r3=1 */
                m->gl_draw_string(tmp ? tmp : "", 0x82, y, 1);
        } else {
            if (m->grp_set_color)           /* i==cur ? 0xffc000 :
                                             * 0xae9c9c (pool @0x3d078)
                                             * @0x3cec0-cc */
                m->grp_set_color(i == cur ? 0xffc000 : 0xae9c9c);
            if (m->gl_draw_string)          /* bl 0x6c414 @0x3ceda:
                                             * "KEY_STR_191" @0x763b7
                                             * (0x394dd + pc 0x3ceda),
                                             * r1=0x8c, r3=1 */
                m->gl_draw_string("KEY_STR_191", 0x8c, y, 1);
            if (m->grp_draw_image) {        /* bl 0x6964a @0x3cef0:
                                             * r0 = *(gp+0xcc), r1=0x18,
                                             * r2=y-2, r3=0, [sp]=0 */
                int img = m->gp_792d4 ?
                    *(const int32_t *)((const char *)m->gp_792d4 +
                    0xcc) : 0;

                m->grp_draw_image(img, 0x18, y - 2, 0, 0);
            }
        }
        y += 0x25;                          /* adds r1,#0x25 @0x3cefa */
    }
    if (m->grp_set_color)                   /* pool @0x3d084 (=0x313958)
                                             * @0x3cf04-8 */
        m->grp_set_color(0x313958);
    if (m->grp_fill_box)                    /* bl 0x69370 @0x3cf28:
                                             * r0=cx+0xa (r4 = CX + 0xa
                                             * @0x3cf06-16), r1=0x28,
                                             * r2=w/2-0x14 (asrs #1 +
                                             * subs @0x3cf1a-22), r3=h-0x41,
                                             * [sp]=0, [sp,4]=2 (ERRATA
                                             * §13.5: el contrato decia
                                             * otra cosa) */
        m->grp_fill_box(cx + 0xa, 0x28, w / 2 - 0x14, h - 0x41, 0, 2);
    if (idx2 <= 0x1d) {                     /* cmp r3,#0x1d; bgt
                                             * @0x3cf34-6 */
        int flag = m->g_110c50 ?
                   m->g_110c50[idx2] : 0;   /* ldrb [r2,r3] @0x3cf3a */

        if (flag == 1) {
            char *tmp = m->tmp_10675c;

            (void)tmp;
            if (m->draw_simple_text) {      /* bl 0x622ac @0x3cf68:
                                             * r0 = *(0x79890)+0x29*idx2,
                                             * r1 = CX + CX/2 (asrs #1 +
                                             * adds @0x3cf46-8), r2=0x3c,
                                             * r3=w/2-0x50, [sp]=5,
                                             * [sp,4]=1 (r4 = flag),
                                             * [sp,8]=0xffc000 */
                m->draw_simple_text(m->lm_names ?
                                    m->lm_names + 0x29 * idx2 : 0,
                                    cx + cx / 2, 0x3c, w / 2 - 0x50,
                                    5, 1, 0xffc000);
            }
            if (m->draw_simple_text) {      /* @0x3cf92: r0 = *(0x79894)
                                             * + 433*idx2 ((i*3)<<4+i
                                             * @0x3cf72-c), r2=0x64,
                                             * [sp,8]=0xfff9d7 */
                m->draw_simple_text(m->lm_descs ?
                                    m->lm_descs + 433 * idx2 : 0,
                                    cx + cx / 2, 0x64, w / 2 - 0x50,
                                    5, 1, 0xfff9d7);
            }
        } else {
            if (m->grp_set_color)           /* pool @0x3d08c
                                             * (=0xfff9d7) @0x3cf98-9a */
                m->grp_set_color(0xfff9d7);
            if (m->gl_draw_string)          /* bl 0x6c414 @0x3cfae:
                                             * "KEY_STR_191" @0x763b7
                                             * (0x3940b + pc 0x3cfa8),
                                             * r1 = CX + CX/2, r2=cy
                                             * (*(0x79214) @0x3cfaa) */
                m->gl_draw_string("KEY_STR_191", cx + cx / 2, cy, 1);
        }
    }
    {
        int q = idx2 / 6;                   /* idivmod @0x3cfbe */
        int j;

        for (j = 0; j < 5; j++) {           /* r6=0..4 @0x3cfb4-d008 */
            if (m->grp_draw_sub_image && f) /* bl 0x69618 @0x3d000:
                                             * r0=0x6e+10*j, r1=0x11b,
                                             * r2=r3=6, [sp]=F[0x10],
                                             * [sp,4]=(j==q)?0:6,
                                             * [sp,8]=0, [sp,c]=0,
                                             * [sp,0x10]=1 (ERRATA
                                             * §13.5: AMBOS casos usan
                                             * F[0x10] como sprite) */
                m->grp_draw_sub_image(0x6e + 10 * j, 0x11b, 6, 6,
                                      f[4], j == q ? 0 : 6, 0, 0, 1);
        }
    }
    if (m->grp_draw_image && f) {           /* bl 0x6964a @0x3d01e:
                                             * F[0x98], r1=0x1e,
                                             * r2=0x8f<<1=0x11e, r3=4,
                                             * [sp]=1 */
        m->grp_draw_image(f[0x26], 0x1e, 0x11e, 4, 1);
        m->grp_draw_image(f[0x27], 0xeb, 0x11e, 4, 1);
                                            /* @0x3d02e: F[0x9c],
                                             * r1=0xeb */
    }
    if (m->draw_cancel_button)              /* bl 0x60bdc @0x3d032 */
        m->draw_cancel_button();
}

/* drawInGameMenuSelect @0x40534 (696 B, dynsym 0x40535). */
void ingamemenu_draw_select(InGameMenu *m)
{
    int cx = m->screen_a;                   /* r0 = [r4] @0x4054a */
    int cy = m->screen_b;                   /* r1 = [r6] @0x40552 */
    int x0 = cx - 0x6e;                     /* sp[0x30] @0x40568 */
    int y0 = cy - 0x50;                     /* sp[0x34] @0x4056e */
    const char *gp = (const char *)m->gp_792d4;
                                            /* r3 = *(0x792d4) @0x40582 */
    int i;

    if (m->draw_dark_background)            /* bl 0x401b4 @0x4053a:
                                             * r0 = heredado del caller
                                             * (modelado como 0) */
        m->draw_dark_background(0);
    if (m->draw_game_ui_box)                /* bl 0x61670 @0x4055c:
                                             * r0=cx-0xa0, r1=cy-0x78,
                                             * r2=0xa0<<1=0x140, r3=0xf0,
                                             * [sp]=[sp,4]=0 */
        m->draw_game_ui_box(cx - 0xa0, cy - 0x78, 0x140, 0xf0, 0, 0);
    if (m->grp_set_color)                   /* pool @0x407a4 (=0xc9ab76)
                                             * @0x40570-4 */
        m->grp_set_color(0xc9ab76);
    if (m->gl_set_font_type)                /* movs r0,#1 @0x40578 */
        m->gl_set_font_type(1);
    for (i = 0; i < 9; i++) {               /* sp[0x24]=0..8 @0x4058a-30 */
        int col = i % 3;                    /* idivmod 0x6ea94 @0x40598 */
        int row = i / 3;                    /* idivmod 0x6e9b8 @0x405ac */
        int rowy = y0 + 0x46 * row;         /* muls 0x46 @0x405b4-6 */
        int cellx = x0 + 0x6e * col;        /* muls 0x6e @0x405a0 */
        const char *name;

        if (m->grp_draw_sub_image && gp)    /* bl 0x69618 @0x405e2:
                                             * r0=cellx, r1=rowy,
                                             * r2=r3=0x24, [sp]=*(gp+0xb0),
                                             * [sp,4]=col*0x24,
                                             * [sp,8]=row*0x24,
                                             * [sp,c]=4, [sp,0x10]=0 */
            m->grp_draw_sub_image(cellx, rowy, 0x24, 0x24,
                                  *(const int32_t *)(gp + 0xb0),
                                  col * 0x24, row * 0x24, 4, 0);
        if (i == 7) {                       /* cmp r0,#7 @0x405ec */
            const void *st = m->get_cash_dungeon_play_struct ?
                m->get_cash_dungeon_play_struct() : 0;
                                            /* bl 0x50d90 @0x405f2 */

            if (st && (int8_t)*(const uint8_t *)st != 0)
                name = "Y_STR_15";          /* 0x76716 = KEY_STR_15+2
                                             * @0x40600-8 */
            else if ((int16_t)m->g_110a16 == 2)
                name = "STR_15";            /* 0x76718 = KEY_STR_15+4
                                             * @0x40606-e (st NULL ->
                                             * rama 0x40788, sustitucion
                                             * documentada) */
            else
                name = 0;                   /* 0x4077c: nombre */
        } else if (i == 6) {                /* cmp #6 @0x40774-6 */
            if (m->can_i_save && m->can_i_save())
                                            /* bl 0x34614 @0x4060c */
                name = 0;
            else
                name = "KEY_STR_2035";      /* 0x7671f @0x40616-8 */
        } else {
            name = 0;                       /* 0x4077c */
        }
        if (!name)                          /* 0x4077c: r0 = *(0x798b8)
                                             * + 0x10*i (lsls #4
                                             * @0x4077e; ERRATA: el
                                             * contrato decia 0x39*id) */
            name = m->char_name_798b8 ?
                   m->char_name_798b8 + 0x10 * i : 0;
        if (m->gl_draw_string)              /* bl 0x6c414 @0x40624:
                                             * r1=cellx, r2=cy-0x3c+
                                             * 0x46*row (r6 del grid),
                                             * r3=1 */
            m->gl_draw_string(name, cellx, cy - 0x3c + 0x46 * row, 1);
    }
    {
        int flag = m->coins_10efe8 ?
                   *(const uint8_t *)m->coins_10efe8 : 0;
                                            /* ldrb [*(0x79918)]
                                             * @0x40636 */
        int img = 0;

        if (flag == 1 && gp)                /* cmp #1 @0x4063c */
            img = *(const int32_t *)(gp + 0xb4);
        else if ((int8_t)flag == 2 && gp)   /* cmp (s8)#2 @0x40646 */
            img = *(const int32_t *)(gp + 0xb8);
        if (img && m->grp_draw_image)       /* bl 0x6964a @0x4065a:
                                             * r1=cx-0x6e, r2=cy-0x50,
                                             * r3=4, [sp]=0 */
            m->grp_draw_image(img, cx - 0x6e, cy - 0x50, 4, 0);
    }
    if (gp) {                               /* bloques de coins */
        int c1 = *(const int32_t *)(gp == 0 ? 0 :
                 (const char *)m->coins_10efe8 + 0xc0);
                                            /* ldr [r3,#0xc0]
                                             * @0x40662-6 */
        int c2 = *(const int32_t *)((const char *)m->coins_10efe8 +
                 0xc4);                     /* @0x406a0-a6 */
        int rem = m->g_10ead8 ? *m->g_10ead8 % 6 : 0;
                                            /* idivmod 6 @0x40674/0x406b2 */

        if (m->grp_draw_sub_image && c1 > 0 && rem <= 2)
                                            /* @0x4066a-9c: r0=cx-0x5c,
                                             * r1=cy-0x60, r2=8, r3=0x1e,
                                             * [sp]=*(gp+0xfc),
                                             * [sp,4]=0x1e, resto 0 */
            m->grp_draw_sub_image(cx - 0x5c, cy - 0x60, 8, 0x1e,
                                  *(const int32_t *)(gp + 0xfc),
                                  0x1e, 0, 0, 0);
        if (m->grp_draw_sub_image && c2 > 0 && rem <= 2)
                                            /* @0x406a8-da: r1=cy-0x1a,
                                             * [sp,8]=8 */
            m->grp_draw_sub_image(cx - 0x5c, cy - 0x1a, 8, 0x1e,
                                  *(const int32_t *)(gp + 0xfc),
                                  0x1e, 8, 0, 0);
    }
    if (m->grp_set_alpha)                   /* movs r0,#0x96 @0x406e0 */
        m->grp_set_alpha(0x96);
    if (m->grp_set_color)                   /* pool @0x407cc (=0x709f70)
                                             * @0x406ee-f0 */
        m->grp_set_color(0x709f70);
    if (m->grp_fill_box)                    /* bl 0x69370 @0x40704:
                                             * r0=5, r1=sh-0x1e, r2=0x96,
                                             * r3=0x1a, [sp]=0, [sp,4]=2 */
        m->grp_fill_box(5, m->scrheight - 0x1e, 0x96, 0x1a, 0, 2);
    if (m->grp_set_alpha)                   /* movs r0,#0x96 @0x40708 */
        m->grp_set_alpha(0x96);
    if (m->grp_set_color)                   /* pool @0x407cc otra vez
                                             * @0x4070e-10 */
        m->grp_set_color(0x709f70);
    if (m->grp_draw_box)                    /* bl 0x69468 @0x40722:
                                             * r0=5, r1=sh-0x1e, r2=0x96,
                                             * r3=0x1a, [sp]=0, [sp,4]=2 */
        m->grp_draw_box(5, m->scrheight - 0x1e, 0x96, 0x1a, 0, 2);
    {
        char *tmp = m->tmp_10675c;          /* r4 = *(0x7922c) @0x40734 */
        const char *gem = m->get_localized_string ?
            m->get_localized_string("Gem") : "Gem";
                                            /* bl 0x1cc74 @0x4072a:
                                             * "Gem" @0x7660b (0x35edf +
                                             * pc 0x4072c) */
        int sh = m->scrheight;

        if (tmp)                            /* sprintf blx 0x1ad34
                                             * @0x40740: "%s: %d"
                                             * @0x75e46 (0x3570a + pc
                                             * 0x4073c), r3 = *(0x110ae8)
                                             * @0x4073c-40 */
            sprintf(tmp, "%s: %d", gem, m->gold_79400 ? *m->gold_79400 : 0);
        if (m->grp_draw_image && gp)        /* bl 0x6964a @0x40754:
                                             * r0 = *(gp+0x114), r1=0xa,
                                             * r2=sh-0x1b, r3=0, [sp]=0 */
            m->grp_draw_image(*(const int32_t *)(gp + 0x114), 0xa,
                              sh - 0x1b, 0, 0);
        if (m->grp_set_color)               /* pool @0x407e0 (=0xadc6bd)
                                             * @0x40758-5a */
            m->grp_set_color(0xadc6bd);
        if (m->gl_draw_string)              /* bl 0x6c414 @0x40768:
                                             * r0=tmp, r1=0x23, r2=sh-0x19,
                                             * r3=0 */
            m->gl_draw_string(tmp ? tmp : "", 0x23, sh - 0x19, 0);
    }
    if (m->draw_cancel_button)              /* bl 0x60bdc @0x4076c */
        m->draw_cancel_button();
}

/* drawInGameMenuSetSystem @0x41f80 (312 B, dynsym 0x41f81). */
void ingamemenu_draw_setsystem(InGameMenu *m)
{
    /* rows = 4 paginas de sistema, 32 bytes cada una: el asm escribe 3
     * words ("KEY_" 0x4209c, "STR_" 0x420a0, pagina) y hace memset del
     * resto (0x14) @0x41f96-41fe2. rows[1]/rows[2] usan inmediatos
     * 0x32/0x33 ('2'/'3' + NULs). */
    char rows[4][32] = {
        "KEY_STR_187",
        "KEY_STR_2",
        "KEY_STR_3",
        "KEY_STR_188",
    };
    int bx = m->box[2];                     /* [r4,#8] @0x41ff4 */
    int by = m->box[3];                     /* [r4,#0xc] @0x41ff6 */
    int bw = m->box[0];                     /* [r4] @0x41ff8 */
    int bh = m->box[1];                     /* [r4,#4] @0x41ffa */
    int ybase = m->btn[4] + 8;              /* [r5,#0x10]+8 @0x41fe6-c */
    int i;

    if (m->draw_dark_background)            /* bl 0x401b4 @0x41ff0:
                                             * r0 = retorno del memset =
                                             * rows[3]+12 (sp+0x7c) */
        m->draw_dark_background(rows[3] + 12);
    if (m->draw_game_ui_box)                /* bl 0x61670 @0x42000:
                                             * [sp]=0, [sp,4]=2 */
        m->draw_game_ui_box(bx, by, bw, bh, 0, 2);
    if (m->draw_game_ui_box)                /* @0x4201e: r0=bx+0x27,
                                             * r1=by+0x29, r2=bw-0x4e,
                                             * r3=bh-0x42, [sp]=0,
                                             * [sp,4]=3 */
        m->draw_game_ui_box(bx + 0x27, by + 0x29, bw - 0x4e,
                            bh - 0x42, 0, 3);
    if (m->draw_game_ui_width_box)          /* bl 0x61964 @0x42032:
                                             * r0=bx+4, r1=by+4, r2=0x55,
                                             * r3=0, [sp]=0x11 */
        m->draw_game_ui_width_box(bx + 4, by + 4, 0x55, 0, 0x11);
    if (m->grp_set_color)                   /* pool @0x420ac (=0x94a6c4)
                                             * @0x42036-8 */
        m->grp_set_color(0x94a6c4);
    if (m->gl_set_font_type)                /* movs r0,#2 (r7=2)
                                             * @0x4203c-e */
        m->gl_set_font_type(2);
    if (m->draw_thick_string)               /* bl 0x61e82 @0x42050:
                                             * "KEY_STR_2" @0x75dd1
                                             * (0x33d81 + pc 0x42050),
                                             * r1=bx+0x2e, r2=by+0xe,
                                             * r3=4 */
        m->draw_thick_string("KEY_STR_2", bx + 0x2e, by + 0xe, 4);
    for (i = 0; i < 4; i++) {               /* r4=0..3 @0x42054-90 */
        int y = ybase + i * m->btn[8];      /* [r5,#0x20] @0x42058-e */

        if (m->draw_game_ui_width_box)      /* bl 0x61964 @0x42068:
                                             * r0=btn[3] ([r5,#0xc]),
                                             * r1=y, r2=btn[0], r3=0,
                                             * [sp]=0x10 */
            m->draw_game_ui_width_box(m->btn[3], y, m->btn[0], 0,
                                      0x10);
        if (m->grp_set_color)               /* pool @0x420b4 (=0xded7de)
                                             * @0x4206c-e */
            m->grp_set_color(0xded7de);
        if (m->gl_draw_string)              /* bl 0x6c414 @0x4208a:
                                             * r0=rows[i], r1=btn[5]
                                             * ([r5,#0x14]), r2=btn[2]+
                                             * btn[4]+8+i*btn[8]
                                             * ([r5,#8]+[sp,0xc]+r3),
                                             * r3=4 */
            m->gl_draw_string(rows[i], m->btn[5],
                              m->btn[2] + ybase + i * m->btn[8], 4);
    }
    if (m->gl_set_font_type)                /* movs r0,#1 @0x42092 */
        m->gl_set_font_type(1);
}
