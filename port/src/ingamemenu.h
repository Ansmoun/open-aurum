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
 * Unidad 4 (inGameMenuEquipItemKey @0x4571c, ELF 0x3571c): dispatcher de
 * keycode de la pantalla Equip (misma familia de globals que la unidad
 * 5: inGameMenuItemInvenKey @0x4543c (ELF 0x3543c): dispatcher keycode de
 *    la lista de items. Pre-bloque @0x45446..aa: elige lista activa segun
 *    *(s8*)0x10ea3a (0=records 0x123b4a, 1=stuff 0x122e08, 2=card
 *    0x120646) y uvar5 = (s8)*count/4 (division C truncada) & 0xff.
 *    Dispatch @0x454ac..d0 (misma forma que la unidad 4): kc -1/0x32
 *    cursor-4, -2/0x38 cursor+4, -3/0x34 cursor-1, -4/0x36 cursor+1
 *    (limites = (s8)uvar5>>2 -1/-4), -5/0x35 select (id = *(s16*)(base
 *    + (s8)cur*0x6a); id>=0 -> eddc=1 + binfo=0 + diy=0x3e + ptr; SIN
 *    play), -0x10/0x30 change(0x1c)+play(0x1c), 0x23 pagina+0x10,
 *    0x2a pagina-0x10, 0x31 sortAllItemInven(0), 0x33 cicla tab
 *    (0->1->2->0) + reset cur/3e. Epilogo de cursores @0x455e2..f2:
 *    0x10ea3e = (cur & 0x8000000f >= 0) ? cur & 0xf : cur % 16 (C).
 *    Ancla GOT r4 = word(ELF 0x356d4) + 0x45446 = 0x79eb4 (misma ancla
 *    de la unidad 4).
 *
 * Unidad 6 (inGameMenuItemInvenTouch @0x45d14, ELF 0x35d14): dispatcher
 *    de touch de la lista de items. Pre-bloque @0x45d1e..4a: r7 = records
 *    activos segun (s8)0x10ea3a (0=0x123b4a slot 0xfffff434, 1=0x122e08
 *    slot 0xfffff768, 2=0x120646 slot 0xfffff460, otro -> r7 = 0);
 *    readyTouchPress @0x32d60 (bl 0x45d4a) = (touch[0x10] != 0) ->
 *    return. Loop 1 @0x45d54..dd8: 3 tabs (0x72+i*0x2d, 0x1b, 0x28,
 *    0x28); hit -> 0x10ea3a = i, base = base_i, 0x10ea51 = 0,
 *    0x10ea3e = 0, id = ldrsh [base] (id<0 -> return SIN play), cola
 *    comun @0x45ed8..f8. Boton ordenar @0x45ddc..fa: (0xa, 0x1b, 0x28,
 *    0x28) -> sortAllItemInven(0) (r0 = residuo sp[0x14] = retval 0 del
 *    ultimo closePointToRect del loop 1). Rejilla 4x4 @0x45dfe..e82: 16
 *    celdas ((i&3)*0x32+0x21, (i>>2)*0x28+0x65, 0x23, 0x23); hit ->
 *    0x10ea3e = i, cur = (u8)(i + ((s8)cur/16 trunc)*16) escrito en
 *    0x10ea51/4e/50, gate 0x10ea3b==1 (cmp byte @0x45e62), id>=0 -> cola
 *    comun. Pagina -0x10 @0x45e84..fa: ry = isPad() ? *(0x1ec184)+0x78 :
 *    0x11a (bl 0x7c090 @0x45e84), rect (0xb, ry-0x14, 0x28, 0x28); hit
 *    -> si (s8)cur <= 0xf return; cur = (u8)(cur-0x10); id>=0 -> cola.
 *    Pagina +0x10 @0x45efc..f72: rect (0xd1, ry-0x14, 0x28, 0x28); hit
 *    -> count segun tab (invalido -> count = 0 via movs r2,#0 @0x45f38);
 *    si (s8)cur >= (s8)count-0x10 return; cur = (u8)(cur+0x10); id>=0 ->
 *    cola. Boton salir @0x45f74..b4: rect (scrwidth-0x24, screen_b -
 *    (scrheight>>1)+4, 0x1f, 0x1f) (slots 0xfffff344/0xfffff360/
 *    0xfffff34c -> 0x1ec190/0x1ec184/0x1ec18c); hit -> setGamePlayStatus
 *    (4) @bl 0x32850 + changeInGameMenu(0x1c,0) @bl 0x3cbb0 (r1 = r6 = 0,
 *    subs r6,r0,#0 @0x45f24) + play(0x1b,0) @bl 0x68a20. Sin hit: gate
 *    eddc==1 @0x45fbc..e + id>=0 -> buttonInfoWindowTouch2(*(0x1ec188)+
 *    0xa, 0x1e) @bl 0x45fde (0x1ec188 = screen_a via slot 0xfffff35c).
 *    Ancla GOT r4 = word(ELF 0x35fe8) + 0x45d26 = 0x79eb4 (misma ancla
 *    de las unidades 4/5).
 *
 * Unidad 7 (inGameMenuStashKey @0x4c3a4, ELF 0x2c3a4): dispatcher keycode
 *    de la pantalla Stash (almacen). Pre-bloque @0x4c3a6..12: misma lista
 *    activa que la unidad 5 segun (s8)0x10ea3a y uvar2 = (u8)((s8)*count
 *    / 4) (division C truncada; tab invalido -> r5 = 0, uvar2 = 0).
 *    Gates @0x4c414..42: status(0x10eddc)==1 -> buttonInfoWindowKey
 *    @0x450f4; 0/2 siguen; bKey==0 -> return; *0x10eddc = 0 (str @0x4c43e)
 *    y kc = *(int*)0x1066f4. Dispatch @0x4c444..a2: kc 0x30/-0x10 ->
 *    LAB_0004c6bc (0x10ea3e = 0x10ea51 = 0x10ea4d = 0 +
 *    setGameStatusGamePlaying(1) @0x5a8c4 + setGamePlayStatus(2)
 *    @0x32850 + play(0x1c,0)); -3/0x34 -> cursor-1; -5/0x35 -> select;
 *    -4/0x36 -> cursor+1 (limite A = (s8)uvar2*4 - 1 via lsls24/asrs22
 *    @0x4c59a..a0); -2/0x38 -> cursor+4 (limite A = (s8)uvar2*4 - 4
 *    @0x4c4f6..fc); -1/0x32 -> cursor-4 ((s8)cur > 3); 0x23 -> pagina
 *    +0x10; 0x2a -> pagina -0x10; 0x31 -> sortAllItemInven(1) (movs r0,#1
 *    @0x4c718); 0x33 -> ciclo tab gated por *(u8*)0x10e989 != 0
 *    (0->1->2->0, otro sin escritura) + 0x10ea3e = 0x10ea51 = 0;
 *    0x39 -> toggle *(u8*)0x10e989 = !v y 0x10ea3b = (nuevo==0) ? 2 : 1
 *    (rsbs/adcs/adds @0x4c726..36) + 0x10ea51/4d/3e/3d = 0. Cursores
 *    DUALES: gate 0x10ea3b (u8): 1 = cursor A (0x10ea51, epilogo ->
 *    0x10ea3e), 2 = cursor B (0x10ea4d, epilogo -> 0x10ea3d), otro ->
 *    return. Limites B DIFFERENTES de A: +1 B = ((s8)0x11ebc2/4)*4 - 1
 *    (asrs/lsrs/adds/asrs+lsls#2 @0x4c5ca..d6), +4 B = (s8)0x11ebc2 - 4
 *    (@0x4c51e, sin division); 0x11ebc2 = stashInvenMaxSize.
 *    Epilogo comun @0x4c566..7e (A) / @0x4c5e2..fe (B): dest =
 *    (u8)((s8)cur % 16) (mascara 0x8000000f + fixup, mismo patron que la
 *    unidad 5). Select @0x4c600..66: id = ldrsh [base + (s8)cur*0x6a]
 *    (A: base del tab; B: **(GOT 0x7977c) = 0x11ebc4 stashItemInven);
 *    id<0 -> return SIN play; si no eddc=1 + *(int*)0x10ea58 = base +
 *    0x6a*(s8)cur (B: literal 0x11ebc4 + off) + setButtonInfoIndex(0)
 *    @0x39b5c + setDrawItemInfoStartY(0x3e) @0x39e04 (0x10eaf8, NO
 *    0x3cba0). Paginas SIN epilogo: +0x10 gated por (s8)cur >= (s8)count
 *    - 0x10 (A: count por tab de ENTRADA; B: (s8)0x11ebc2); -0x10 gated
 *    por (s8)cur <= 0xf. Ancla GOT r3 = word(ELF 0x3c66c) + 0x4c3ae =
 *    0x89eb4 (misma ancla de las unidades 4/5/6).
 *
 * Unidad 8 (inGameMenuStashTouch @0x4c808, ELF 0x3c808): dispatcher touch
 *    de la pantalla Stash. Pre-bloque @0x4c80c..3e: misma lista activa
 *    que la unidad 5 segun (s8)0x10ea3a; readyTouchPress @0x32d60 (bl
 *    0x4c83e) -> return. Boton stash @0x4c856..b6: rect (*(0x1ec188)-
 *    0x55, 0, 0x50, 0x1e) -> 0x10e989 = 0, 0x10ea3b = 2, zeros de
 *    0x10ea51/4d/3e/3d, id = ldrsh [0x11ebc4] (id<0 -> return),
 *    *(int*)0x10ea58 = 0x11ebc4 (simbolico), eddc = 1, cola biw(0) +
 *    setDrawItemInfoStartY2(0x3e) @0x3cba0 (0x10eaf0). Boton lista A
 *    @0x4c8b8..94a: rect (*(0x1ec188)+5, 0, 0x50, 0x1e) -> 0x10ea3b = 1,
 *    0x10e989 = 1, zeros de los 4 cursores, id = ldrsh [base del tab]
 *    (base 0 si tab invalido: el original dereferea NULL, el port
 *    retorna), eddc = 1, cola, ptr = base + 0x6a*(s8)0x10ea51. Loop tabs
 *    @0x4c94c..9e2 gateado por 0x10ea3b == 1: 3 tabs (0x72+i*0x2d, 0x1b,
 *    0x28, 0x28); hit -> tab = i, 0x10ea51 = 0, 0x10ea3e = 0, id >= 0 ->
 *    cola + ptr. Rejilla A @0x4c9e4..a7e (gate 1) y B @0x4ca80..ade
 *    (gate 2): 16 celdas ((i&3)*0x32+0x21, (i>>2)*0x28+0x65, 0x23,
 *    0x23); A: 0x10ea3e = i y cur = (u8)(i + ((s8)cur/16 trunc)*16) en
 *    0x10ea51 (SOLO 0x10ea51, sin 0x10ea4e/50 a dif. de la unidad 6);
 *    B: 0x10ea3d = i y cur en 0x10ea4d, base stash 0x11ebc4; id<0 ->
 *    return; si no ptr + eddc = 1 + cola. Orden @0x4cade..fa: (0xa,
 *    0x1b, 0x28, 0x28) -> sortAllItemInven(1) (movs r0,#1 @0x4caf4, NO
 *    residuo de pila). Pagina -0x10 @0x4cafc..4cbe y +0x10
 *    @0x4cbe0..cc74: ry = isPad() ? *(0x1ec184)+0x78 : 0x11a (bl 0x7c090
 *    @0x4cafc/0x4cbe0), rects (0xb/0xd1, ry-0x14, 0x28, 0x28); cada una
 *    con variante A (gate 1: limite <= 0xf / >= (s8)count-0x10 con count
 *    por tab de ENTRADA) y B (gate 2: count = (s8)0x11ebc2); id>=0 ->
 *    ptr + eddc = 1 + cola. Boton salir @0x4ccb6..ce4: rect
 *    (*(0x1ec190)-0x28, 0, 0x28, 0x28) (ldm r5! relee touch) ->
 *    setGamePlayStatus(2) @0x32850 + play(0x1b, 0) (r1 = retval 0 del
 *    rect anterior) + *(u8*)0x10edf1 = 2. Cola sin hit @0x4cce6..d34:
 *    gate eddc==1; id = ldrsh [0x11ebc4 + 0x6a*(s8)0x10ea4d] si gate==2,
 *    si no [base + 0x6a*(s8)0x10ea51]; id<0 -> return; si no
 *    buttonInfoWindowTouch2(*(0x1ec188)+0xa, 0x1e) @bl 0x45924
 *    @0x4cd32. Ancla GOT r4 = word(ELF 0x3cb10) + 0x4c81a = 0x89eb4
 *    (misma ancla de las unidades 4/5/6/7).
 *
 * Unidad 9 (inGameMenuEquipItemTouch @0x46034, ELF 0x36034..0x36172):
 *    dispatcher touch de la pantalla equip-item. readyTouchPress (bl
 *    0x46042) -> return. Rejilla 3x3: i = 0..8 con i == 4 SKIPPED (centro
 *    sin rect); x = (i%3)*0x29 + xoff + 0x3e (xoff = 0 en filas i<3,
 *    (s8)rodata[0x877dc+i+0xc] = -32/0/+32 en i=3..5, bytes ELF
 *    0x777eb..ed), y = (i/3)*0x2c + 0x3c, 0x22 x 0x28 (closePointToRect
 *    @0x32fac). Slot = i (i<=4) o i-1 (i>4); hit -> 0x10ea3e = slot (u8)
 *    @0x460c0, 0x10ea58 = 0x11e872 + slot*0x6a (base *(GOT 0x795c0),
 *    misma del unidad 4); id<0 -> getItemList @0x743b4 + setPopupType(0xb)
 *    @0x39e14; si no eddc = 1 + setButtonInfoIndex(0) +
 *    setDrawItemInfoStartY2(0x3e) @0x3cba0 + reescritura de 0x10ea58;
 *    ambos caminos -> play(0x1b,0) @0x46136. Boton salir @0x4610e..32:
 *    rect (*(0x1ec190)-0x28, 0, 0x28, 0x28) -> setGamePlayStatus(4)
 *    @0x32850 + changeInGameMenu(0x1c,0) @0x3cbb0 + play(0x1b,0). Cola
 *    sin hit @0x46140..6c: gate eddc==1; id = ldrsh [0x11e872 +
 *    0x6a*(s8)(u8)*0x10ea3e]; id<0 -> return; si no
 *    buttonInfoWindowTouch2(*(0x1ec188)+0xa, 0x1e) @bl 0x45924. Ancla
 *    GOT r4 = word(ELF 0x36174) + 0x46044 = 0x89eb4 (misma ancla de las
 *    unidades 4/5/6/7/8).
 * 2 mas el status 0x10eddc). Ancla GOT r4 = word(ELF 0x35904) + 0x35726
 * = 0x79eb4 (semantica ADD Rd, PC = instr+4 sin alinear; ver contrato
 * SS8). Jumptables case_uqi: jt1 @ELF 0x357ba (lr=0x357ba; targets
 * 0x357c2 sel+5 / 0x357c6 sel-3 / 0x357ca sel-2 / 0x357ce =1), jt2
 * @ELF 0x357e6 (targets 0x357ee sel-5 / 0x357f2 sel+3 / 0x357f6 sel+2
 * / 0x357fa =6). Los 2 movs de cursor (-3/0x34 y -4/0x36) usan mascaras
 * 0xE0/0x18/0x07 con sbcs (quirk: la rama 0x18 del UP y del DOWN producen
 * AMBOS el swap 3<->4; bug-compatible con el binario, ver contrato SS8).
 *
 * Unidad 11 (handleItemInvenPopup @0x4e4ac, ELF 0x3e4ac..0x3e820):
 *    dispatcher del popup de item del inventario (llamado indirectamente
 *    desde gameMenuPaint @0x420b8 con (u16)popup type y arg 0). Retorno
 *    CONCAT44(local_1c, local_20) = (r1<<32)|r0: push {r0,r1} @0x4e4ac
 *    guarda param_1/param_2 en [sp]/[sp,#4] y los caminos los reescriben
 *    (-1 / 1 / spc4). type > 0x1c (cmp/bhi @0x4e4b4) -> drawBasePopup
 *    @0x3b2d8. case_uhi @0x7e9a4, tabla u16 @ELF 0x3e4be (lr = 0x4e4be;
 *    target = 0x4e4bf + e*2): 0->0x4e4f8 (delega u5/u6), 4->0x4e66e
 *    (questionPopup), 5->0x4e5d2, 0xa->0x4e5d8, 0xc->0x4e510,
 *    0xd->0x4e502, 0x10->0x4e51e, 0x11/0x12->0x4e52c (itemSelect),
 *    0x1b/0x1c->0x4e5e6, resto -> 0x4e81c (drawBasePopup). case_uqi
 *    @0x7e990 del nextStep, tabla u8 @ELF 0x3e700 (lr = 0x4e700; target
 *    = tabla + e*2; entradas 26 90 90 90 05 0a 14 19 1e): 0->0x4e74c
 *    (useItem), 4..7->setPopupType(5)+setProcessingType(1..4)+
 *    setProcessingCounter(0), 8->0x4e73c (putPackageItemToInven),
 *    1..3/9..0xff -> epilogo. Caso 0x11/0x12: base = 0x11e872 si
 *    type==0x11 && (s8)0x10ea92==1, si no 0x123b4a; cristal via
 *    ITEM_DATA @0xeeaf0 (tabla[id*9]: 0x12 -> crystalEquipPopupSelect,
 *    0x1e && id==0x315 -> crystalExtractSelect) y checkFullInven(0x284,
 *    (s16)getCrystalSocketCount(idx*0x6a + 0x123b4a)) == 2 elige
 *    KEY_STR_1907/4 vs KEY_STR_2003/1 (colores 0xfff9d7 / 0xf03300).
 *    Caso 0x1b: gems -= 9 + count += 0x10 + shareSaveData +
 *    saveGemData. Caso 0x1c: backup prev*GemShop 0x7cdb8/9 +
 *    setGamePlayStatus(4) + change(0x22,1) + *(byte*)0x10e988 = 1.
 *    Ancla GOT r4 = word(ELF 0x3e780) + 0x4e4b6 = 0x89eb4 (misma ancla
 *    de las unidades 4..10).
 *
 * Sin inventar: los campos usan el nombre g_<addr> de la global original;
 * lo no verificable al 100% esta marcado como AVISO/PENDIENTE en
 * docs/contract_ingamemenu.md.
 */
#ifndef INGAMEMENU_H
#define INGAMEMENU_H

#include <stdint.h>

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
    uint8_t g_10edf1;            /* estado de salida del touch del stash
                                  * (unidad 8: = 2 en el boton salir) */
    int draw_item_info_start_y;  /* 0x10eaf8 m_nDrawItemInfoStartY: espejo
                                  * local del setter @0x39e04 (unidad 4);
                                  * inventory.c tiene el getter espejo de
                                  * la MISMA global (inven_get_draw_item_
                                  * info_start_y); el cableado entre
                                  * modulos es tarea del COORDINADOR */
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

    /* espejos de la unidad 11 (handleItemInvenPopup @0x3e4ac ELF); son
     * globals de otros subsistemas (cristales/gems/status): el port las
     * lleva como espejo local y el cableado entre modulos es tarea del
     * COORDINADOR (mismo patron que draw_item_info_start_y @0x10eaf8). */
    uint8_t g_10ea92;            /* obj.crystalEquipInven (u8; gate == 1
                                  * del caso 0x11) */
    uint8_t g_10ede0;            /* confirm del questionPopup (u8; lo
                                  * escriben questionPopupKey @0x2b1f8 y
                                  * los popups; u29 lo lee y lo cera) */
    int g_110ae8;                /* contador de gems (s32; addGem @0x49cd0
                                  * suma; u29 caso 0x1b resta 9) */
    int g_106758;                /* game status (s32; keyPressed2 lo
                                  * consulta @0x22b2c) */
    uint8_t g_123b48;            /* count (s8) del tab0 de records
                                  * 0x123b4a (dueno: inventory.c; u29
                                  * caso 0x1b le suma 0x10) */
    uint8_t g_7cdb8;             /* prevMenuStatusGemShop (u8; backup
                                  * del estado antes del gem shop) */
    uint8_t g_7cdb9;             /* prevGameStatusGemShop (u8) */

    int box[6];                  /* m_stUIBoxArea @0x10eac0 */
    int btn[9];                  /* m_stUIButtonArea @0x10ea9c */
    int select_index;            /* 0x10ea98 m_nSelectIndex */
    int button_info_index;       /* 0x10eb04 m_nButtonInfoIndex */
    int scroll_start_y2;         /* 0x10eaf0 m_nScrollStartY2 */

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
    int is_pad;                  /* isPad() @0x7c090 (bl 0x45e84/0x45efc,
                                  * unidad 6); 0 = no pad (unidad 3:
                                  * shop.h lleva el mismo patron). */

    /* structs externas inyectables (espejos de bytes) */
    const uint8_t *hero;         /* struct heroe @0x11e872 (lee i16+0x13e) */
    const uint8_t *rec_123b4a;   /* records @0x123b4a (lee i16 en +0) */
    const uint8_t *cnt_123b48;   /* **(0x123b48): count (s8) de rec_123b4a */
    const uint8_t *cnt_122e06;   /* **(0x122e06): count (s8) lista stuff */
    const uint8_t *base_122e08;  /* **(0x122e08): records stuff (i16 en +0) */
    const uint8_t *cnt_120644;   /* **(0x120644): count (s8) lista card */
    const uint8_t *base_120646;  /* **(0x120646): records card (i16 en +0) */
    const uint8_t *cnt_11ebc2;   /* **(0x11ebc2): stashInvenMaxSize (u8,
                                  * leido como s8); cursor B de la unidad 7 */
    const uint8_t *base_11ebc4;  /* **(0x11ebc4): stashItemInven (64 records
                                  * de 0x6a, i16 id en +0); base del select B */
    const uint8_t *s1;           /* struct plantilla @0xbaa1a (0xb0 bytes) */

    /* inyectables de la unidad 2 (inGameMenuCharInfoKey @0x40738):
     * en el original son dobles indirecciones GOT (**slot). */
    const uint8_t *bkey_1066f8;  /* **(0x1066f8): byte bKey (0 = sin tecla) */
    const int *keycode_1066f4;   /* **(0x1066f4): int keyCode */
    const void *unit_index_11181c; /* contenido de 0x11181c: ptr a word
                                    * cuyo [0] es la unit lider
                                    * (ldr r2,[r3] @0x307ec). */
    const uint8_t *touch_1066d0; /* *(0x1066d0) (GOT 0x7932c): struct touch
                                  * del motor (int x @+0, int y @+4,
                                  * byte estado @+0x10); la leen los
                                  * helpers 0x22e24/0x22d60 (unidad 3). */

    /* inyectables de la unidad 11: */
    const uint8_t *item_data_eeaf0; /* ITEM_DATA (GOT 0x792e0 -> 0xeeaf0):
                                  * tabla de 9 bytes por item; u29 lee
                                  * [id*9] (tipo 0x12 cristal / 0x1e
                                  * extracto) en el caso 0x11. */
    const uint8_t *work_mem;     /* memoria apuntada por *(int*)0x10ea58
                                  * (el record de trabajo del menu):
                                  * u29 lee la word en +0 (i16 id en la
                                  * mitad baja) tras comprobar != 0. */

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

    /* hooks de la unidad 4 (bl directos en @0x3571c) */
    void (*button_info_window_key)(void);          /* @0x450f4 (bl 0x45736);
                                                    * ya portado en shop.c
                                                    * como hook de ShopEnv */
    void (*get_item_list)(void);                   /* @0x743b4 (bl 0x458b0);
                                                    * AUN NO PORTEADO
                                                    * (SUBSISTEMAS.md) */
    void (*set_draw_item_info_start_y)(int y);     /* @0x39e04 (bl 0x458c8);
                                                    * escribe 0x10eaf8 */

    /* hooks de la unidad 5 (bl directos en @0x3543c) */
    void (*sort_all_item_inven)(int with_stash);   /* @0x75b78 (bl 0x45684;
                                                    * r0 = 0 via movs @0x454d6);
                                                    * portado en inventory.c
                                                    * (cableado COORDINADOR) */

    /* hooks de la unidad 6 (bl directos en @0x45d14) */
    void (*button_info_window_touch2)(int a, int b); /* @0x45924 (bl 0x45fde;
                                                    * r0 = *(int*)0x1ec188+0xa
                                                    * @0x45fda..dc, r1 = 0x1e);
                                                    * ya portado en shop.c
                                                    * como hook de ShopEnv */

    /* hook de la unidad 7 (bl directos en @0x4c3a4) */
    void (*set_game_status_game_playing)(int v);   /* @0x5a8c4 (bl 0x4c6d2
                                                    * en el camino 0x30/-0x10
                                                    * con r0 = 1);
                                                    * portado en zone.c
                                                    * (zone_set_game_status) */

    /* hooks de la unidad 11 (bl directos en @0x4e4ac); en el original son
     * funciones de main.c/popup.c/popupdraw.c/inventory.c/save.c/
     * selecthero.c ya portadas o FALTANTE (SUBSISTEMAS.md); el cableado
     * es tarea del COORDINADOR. Hooks de valor devuelven 0 si NULL. */
    void (*hp_draw_question_popup)(void);          /* @0x37ab0 */
    void (*hp_question_popup_touch)(void);         /* @0x37b84 */
    int (*hp_question_popup_key)(void);            /* @0x3b1f8 */
    void (*hp_draw_base_popup)(void);              /* @0x3b2d8 */
    int (*hp_get_selected_button_type)(void);      /* @0x39b8c */
    int (*hp_get_popup_next_step_type)(void);      /* @0x377e8 */
    void (*hp_set_processing_type)(int t);         /* @0x37c10 */
    void (*hp_set_processing_counter)(int c);      /* @0x37c00 */
    int (*hp_get_item_inven_type)(int id);         /* @0x72930 */
    int (*hp_get_sort_index)(int idx);             /* @0x730d4 */
    int (*hp_remove_item_from_inven_use_idx)(int id, int cnt,
                                             int sort); /* @0x72f88 */
    int (*hp_use_item)(int id, uintptr_t unit, int a3); /* @0x73150 */
    void (*hp_put_package_item_to_inven)(int a1);  /* @0x769dc */
    void (*hp_draw_making_item_popup)(void);       /* @0x3ba70 */
    void (*hp_draw_left_right_question_popup)(void); /* @0x37f50 */
    void (*hp_left_right_question_popup_touch)(void); /* @0x3af78 */
    void (*hp_left_right_question_popup_key)(void);  /* @0x3b050 */
    void (*hp_draw_delete_multi_item_popup)(void);   /* @0x38ad8 */
    void (*hp_delete_multi_item_popup_touch)(void);  /* @0x3c770 */
    void (*hp_delete_multi_item_popup_key)(void);    /* @0x3c5e0 */
    void (*hp_draw_quick_slot_popup)(void);          /* @0x4e324 */
    void (*hp_quick_slot_popup_touch)(void);         /* @0x3aa58 */
    void (*hp_quick_slot_popup_key)(void);           /* @0x3a874 */
    void (*hp_draw_crystal_equp_inven_question_popup)(void); /* @0x38078 */
    void (*hp_crystal_equp_inven_question_popup_touch)(void); /* @0x3ad0c */
    void (*hp_crystal_equp_inven_question_popup_key)(void);   /* @0x3ae4c */
    void (*hp_crystal_equip_popup_select)(void);     /* @0x3b7d0 */
    void (*hp_crystal_extract_select)(void);         /* @0x3b754 */
    void (*hp_draw_item_select_popup)(int base);     /* @0x4221c; r0 =
                                                      * addr simbolica
                                                      * 0x11e872/0x123b4a */
    void (*hp_draw_cancel_button)(void);             /* @0x70bdc */
    void (*hp_item_select_popup_touch)(void);        /* @0x3dc50 */
    void (*hp_item_select_popup_key)(void);          /* @0x3db30 */
    int (*hp_get_item_select_index)(void);           /* @0x38324 */
    void (*hp_free_tmp_item_inven)(void);            /* @0x738dc */
    int (*hp_get_main_inven_item_index)(void);       /* @0x38334 */
    int (*hp_get_crystal_socket_count)(uintptr_t rec); /* @0x7436c; r0 =
                                                      * 0x123b4a + idx*0x6a */
    int (*hp_check_full_inven)(int a1, int cnt);     /* @0x75074; a1 =
                                                      * 0x284 (644) */
    void (*hp_share_save_data)(void);                /* @0x5cf18 */
    void (*hp_save_gem_data)(int gems);              /* @0x5cf0c */

    /* string rodata que el original pasa a setPopupInfo @0x308ae
     * (pool 0x30910 + pc): "KEY_STR_1955" en ELF 0x75ed2. */
#define INGAMEMENU_STR_KEY_1955 0x75ed2

    /* strings rodata de la unidad 11 (add r2,pc): setPopupInfo msg. */
#define INGAMEMENU_STR_KEY_1905 0x76587  /* caso 0x11 @0x4e57e */
#define INGAMEMENU_STR_KEY_1907 0x76594  /* caso 0x12 full @0x4e5a6 */
#define INGAMEMENU_STR_KEY_1911 0x75dc4  /* caso 1 remove @0x4e6ea */
#define INGAMEMENU_STR_KEY_1994 0x76183  /* caso 4 useItem @0x4e774 */
#define INGAMEMENU_STR_KEY_2003 0x76150  /* caso 0x12 !full @0x4e5c8 */
#define INGAMEMENU_STR_KEY_2019 0x765a1  /* caso 0x1b gems @0x4e632 */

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

    /* registro de llamadas de la unidad 4 (para golden) */
    int biw_key_count;           /* llamadas a buttonInfoWindowKey @0x450f4 */
    int get_item_list_count;     /* llamadas a getItemList @0x743b4 */
    int sort_all_item_inven_count; /* llamadas a sortAllItemInven @0x75b78 */
    int sort_all_item_inven_param; /* r0 de la ultima llamada (0 = unidad 5,
                                    * 1 = unidad 7 kc 0x31 @0x4c718) */

    /* registro de llamadas de la unidad 6 (para golden) */
    int biw_touch2_count;        /* llamadas a buttonInfoWindowTouch2 */
    int biw_touch2_a;            /* r0 = *(int*)0x1ec188 + 0xa */
    int biw_touch2_b;            /* r1 = 0x1e */

    /* registro de llamadas de la unidad 11 (para golden) */
    int hp_iit_count;            /* inGameMenuItemInvenTouch via caso 0 */
    int hp_iik_count;            /* inGameMenuItemInvenKey via caso 0 */
    int hp_dqp_count;            /* drawQuestionPopup @0x37ab0 */
    int hp_dbp_count;            /* drawBasePopup @0x3b2d8 */
    int hp_qpt_count;            /* questionPopupTouch @0x37b84 */
    int hp_qpk_count;            /* questionPopupKey @0x3b1f8 */
    int hp_sbt_count;            /* getSelectedButtonType @0x39b8c */
    int hp_gns_count;            /* getPopupNextStepType @0x377e8 */
    int hp_pty_count;            /* setProcessingType @0x37c10 */
    int hp_pty_arg;              /* r0 de la ultima llamada */
    int hp_pcf_count;            /* setProcessingCounter @0x37c00 */
    int hp_pcf_arg;              /* r0 de la ultima llamada */
    int hp_git_count;            /* getItemInvenType @0x72930 */
    int hp_gsi_count;            /* getSortIndex @0x730d4 */
    int hp_riu_count;            /* removeItemFromInvenUseIdx @0x72f88 */
    int hp_riu_id;               /* r0 = (s16)**(0x10ea58) */
    int hp_riu_cnt;              /* r1 = 1 */
    int hp_riu_sort;             /* r2 = (s8) sort */
    int hp_riu_ret;              /* r0 de vuelta */
    int hp_use_count;            /* useItem @0x73150 */
    int hp_use_id;               /* r0 = (s16)**(0x10ea58) */
    int hp_use_unit;             /* r1 = *(int*)0x11181c */
    int hp_use_a3;               /* r2 = -1 (rsbs) */
    int hp_use_ret;              /* r0 de vuelta */
    int hp_ppi_count;            /* putPackageItemToInven @0x769dc */
    int hp_ppi_arg;              /* r0 = **(int*)0x10ea58 (word) */
    int hp_dmi_count;            /* drawMakingItemPopup @0x3ba70 */
    int hp_dlr_count;            /* drawLeftRightQuestionPopup @0x37f50 */
    int hp_lrt_count;            /* leftRightQuestionPopupTouch @0x3af78 */
    int hp_lrk_count;            /* leftRightQuestionPopupKey @0x3b050 */
    int hp_ddm_count;            /* drawDeleteMultiItemPopup @0x38ad8 */
    int hp_dmt_count;            /* deleteMultiItemPopupTouch @0x3c770 */
    int hp_dmk_count;            /* deleteMultiItemPopupKey @0x3c5e0 */
    int hp_dqs_count;            /* drawQuickSlotPopup @0x4e324 */
    int hp_qst_count;            /* quickSlotPopupTouch @0x3aa58 */
    int hp_qsk_count;            /* quickSlotPopupKey @0x3a874 */
    int hp_dce_count;            /* drawCrystalEqupInvenQuestionPopup */
    int hp_cet_count;            /* crystalEqupInvenQuestionPopupTouch */
    int hp_cek_count;            /* crystalEqupInvenQuestionPopupKey */
    int hp_cps_count;            /* crystalEquipPopupSelect @0x3b7d0 */
    int hp_cxs_count;            /* crystalExtractSelect @0x3b754 */
    int hp_dis_count;            /* drawItemSelectPopup @0x4221c */
    int hp_dis_arg;              /* r0 = 0x11e872 o 0x123b4a */
    int hp_dcb_count;            /* drawCancelButton @0x70bdc */
    int hp_ist_count;            /* itemSelectPopupTouch @0x3dc50 */
    int hp_isk_count;            /* itemSelectPopupKey @0x3db30 */
    int hp_gis_count;            /* getItemSelectIndex @0x38324 */
    int hp_fti_count;            /* freeTmpItemInven @0x738dc */
    int hp_gmi_count;            /* getMainInvenItemIndex @0x38334 */
    int hp_gcs_count;            /* getCrystalSocketCount @0x7436c */
    int hp_cfi_count;            /* checkFullInven @0x75074 */
    int hp_ssd_count;            /* shareSaveData @0x5cf18 */
    int hp_sgd_count;            /* saveGemData @0x5cf0c */
    int hp_sgd_arg;              /* r0 = 0x110ae8 tras el -9 */
    int hp_ret_lo;               /* r0 de vuelta (local_20) */
    int hp_ret_hi;               /* r1 de vuelta (local_1c) */

    /* pendientes (el original llama a funciones de otros modulos) */
    int pending_play_status;      /* setGamePlayStatus @0x32850 (0=nada) */
    int pending_game_menu_status; /* setGameStatusGameMenu @0x39eac */
    int pending_game_playing_status; /* setGameStatusGamePlaying @0x5a8c4
                                      * (0=nada; unidad 7 exit r0 = 1) */
};

InGameMenu *ingamemenu_init(void);
void ingamemenu_free(InGameMenu *m);

/* changeInGameMenu @0x3cbb0 (1:1): state = nuevo estado, init = 2o arg. */
void ingamemenu_change(InGameMenu *m, int state, int init);

/* inGameMenuCharInfoKey @0x40738 (Ghidra; ELF 0x30738), unidad 2. */
void ingamemenu_charinfo_key(InGameMenu *m);

/* inGameMenuCharInfoTouch @0x40918 (Ghidra; ELF 0x30918), unidad 3. */
void ingamemenu_charinfo_touch(InGameMenu *m);

/* inGameMenuEquipItemKey @0x4571c (Ghidra; ELF 0x3571c), unidad 4. */
void ingamemenu_equip_item_key(InGameMenu *m);

/* inGameMenuItemInvenKey @0x4543c (Ghidra; ELF 0x3543c), unidad 5. */
void ingamemenu_item_inven_key(InGameMenu *m);

/* inGameMenuItemInvenTouch @0x45d14 (Ghidra; ELF 0x35d14), unidad 6. */
void ingamemenu_item_inven_touch(InGameMenu *m);

/* inGameMenuStashKey @0x4c3a4 (Ghidra; ELF 0x2c3a4), unidad 7. */
void ingamemenu_stash_key(InGameMenu *m);

/* inGameMenuStashTouch @0x4c808 (Ghidra; ELF 0x3c808), unidad 8. */
void ingamemenu_stash_touch(InGameMenu *m);

/* inGameMenuEquipItemTouch @0x46034 (Ghidra; ELF 0x36034), unidad 9. */
void ingamemenu_equip_item_touch(InGameMenu *m);

/* getEquipPosX @0x50e90 / getEquipPosY @0x50eb4 (Ghidra; ELF 0x30e90/
 * 0x30eb4), unidad 10. */
int ingamemenu_get_equip_pos_x(int px, int d, int sel);
int ingamemenu_get_equip_pos_y(int py, int d, int sel);

/* handleItemInvenPopup @0x5e4ac (Ghidra; ELF 0x3e4ac), unidad 11.
 * Retorno CONCAT44(local_1c, local_20) = (r1 << 32) | r0: lo = estado
 * de salida (param_1 o -1), hi = param_2 o 1/4. */
uint64_t ingamemenu_handle_item_inven_popup(InGameMenu *m, int type,
                                            int param2);

#endif
