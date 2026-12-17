# Contract ITEMS (DB/INTERFAZ) — lane ALFA

Convenciones: direcciones ELF (= Ghidra − 0x10000). Trazado Thumb 1:1 con
trace.py; slots resueltos por pool literal con ancla GOT r4 = 0x79eb4
(slot = 0x79eb4 + literal con signo); bisect de INDEX.txt SIEMPRE en
Ghidra (ELF + 0x10000).

Estructura de datos transversal: records de items **stride 0x6a**
(mainItemInven; gate de validez = (s16)record+0 >= 0 — ver
contract_inventario/contract_save). Índices de item por pestaña en tablas
u8 apuntadas por globals dedicadas (§1).

## 1. drawItemSelectPopup 0x3221c + drawItemSelectPopup2 0x325a8 — u218 (CERRADO 1:1)

Pareja de popups de selección de item (grid + info del record marcado).
v1 = 0x3221c..0x3223e cuerpo, pools hasta 0x322d8 (33 B); v2 =
0x325a8..0x325c6, pools hasta 0x32654 (29 B). Gemelas estructuralmente:
misma secuencia, distinta geometría y grid (drawItemTmpInven 0x31f3c vs
drawItemTmpInven2 0x322dc).

Firma observada: `drawItemSelectPopup*(records)` — r0 = base de records
stride 0x6a elegida por el caller. En handleItemInvenPopup 0x3e4ac caso
0x11 (@0x3e530..46): si `*(u8*)[slot 0x796e4] == 1` → records =
**0x11e872** (slot 0x795c0; la tabla que lee readDataItem en
contract_save), si no → **0x123b4a** (slot 0x792e8). En gameMenuPaint
0x420b8 el r0 es el residual de la llamada previa (0x2c92c
changeWeaponPopupSelect / 0x4349c interno).

Callers (barrido BL):
- drawItemSelectPopup (4): handleItemInvenPopup 0x3e4ac @0x3e546,
  handleForge 0x41d30 @0x41ed2, gameMenuPaint 0x420b8 @0x42240 y @0x428f2.
- drawItemSelectPopup2 (1): gameMenuPaint 0x420b8 @0x42220 (seguida
  inmediata de itemSelectPopupTouch2 0x2deb4 @0x42224, itemSelectPopupKey
  0x2db30 @0x42228 y 0x28324 @0x4222c — el clúster del popup 2).

### 1.1 Flujo común 1:1

1. Geometría: `drawInvenPopup 0x29b30(x, y, w, h)` — v1: (screen_a − 0x8c,
   screen_b − 0x8c, 0x118, 0x5a) @0x32240; v2: (0, screen_b − 0x96,
   0x104, 0x64) @0x325c4. screen_a = *(0x1ec188) (slot 0x79210, doble
   indirección), screen_b = *(0x1ec184) (slot 0x79214) — mismos globals
   H/V de setPopupPos (globals.md 0x1ec184/88).
2. Grid: `drawItemTmpInven 0x31f3c(records, screen_a − 0x64,
   screen_b − 0x62, tab, 0)` @0x3225e (v1) / `drawItemTmpInven2 0x322dc
   (records, 0x1e, screen_b − 0x6c, tab, 0)` @0x325e0 (v2; x fijo 0x1e).
   `tab = (s8)*(u8*)0x10ea4f` (slot 0x79638; byte de pestaña, mismo que
   indexa las tabs de forja en globals.md 0x11c948).
3. Título: `GRP_SetColor 0x69228(0xadd2ed)` @0x32264/@0x325e6 y
   `GL_DrawString 0x6c414("KEY_STR_184" @0xb89fc [slot 0x797d4],
   screen_a, screen_b − 0x82, 1)` @0x32274 (v1) / `GL_DrawString(str,
   0x78, screen_b − 0x8c, 1)` @0x325f6 (v2; x fijo 0x78).
4. Info del record marcado, gated:
   a. `P = *(0x11c948)` (slot 0x796e0) @0x3227c/@0x325fe; si 0 → out.
   b. `Q = *(0x11c93c)` (slot 0x79608) @0x32288/@0x3260a y
      **`*(0x11c948) = Q`** @0x3228a/@0x3260c — reasignación de la lista
      actual en CADA draw (g11c93c = fuente, g11c948 = lista vigente que
      leen los touch/key del clúster).
   c. `idx = Q[(s8)*0x10ea4f]` (ldrb + sign-extend) @0x32290/@0x32612;
      si (s8)idx < 0 → out.
   d. `rec = records + 0x6a*idx` @0x3229a/@0x3261e; si `(s16)rec[0] < 0`
      → out (gate de record vacío).
   e. `drawItemSimpleInfo 0x2e0ec(rec, screen_a − 0x8c, screen_b − 0x34,
      0)` @0x322b2 (v1) / `drawItemSimpleInfo(rec, 0, screen_b − 0x34,
      0)` @0x32634 (v2).

### 1.2 Quirks

1. v1 centra la caja en screen_a; v2 ancla x = 0 / 0x1e / 0x78 fijos y
   solo usa screen_b (popup lateral/inferior).
2. La copia g11c93c → g11c948 (paso 4b) se ejecuta solo si el valor
   VIEJO de g11c948 era != 0: primera apertura sin lista previa no
   replica la fuente.
3. GRP_SetColor(0xadd2ed) afecta al GL_DrawString del título (residual
   para el resto).
4. v1 repite el slot 0x79608 dos veces seguidas (@0x32286 y @0x32288) —
   segunda lectura es la que produce Q.

Globals usadas: 0x1ec188/0x1ec184 (screen_a/b, existentes), 0x10ea4f
(pestaña, existente), 0x11c948/0x11c93c (lista actual / fuente — ya
citadas en globals.md u24/u27 con roles de forja/question popup; aquí
segundo uso confirmado como listas del popup de selección), 0xb89fc
("KEY_STR_184", slot 0x797d4), 0x796e4 (byte selector de tabla DB, nuevo).

## 2. itemSelectPopupKey 0x2db30 — u219 (CERRADO 1:1)

ELF 0x2db30..0x2db9d (109 B) / G 0x3db30, INDEX "itemSelectPopupKey 109".
Teclado del popup de selección de item (pareja de §1). Callers (barrido
BL, 5): handleItemInvenPopup 0x3e4ac @0x3e552, handleForge 0x41d30
@0x41eda, gameMenuPaint 0x420b8 @0x42228/@0x42248/@0x428fa.

### 2.1 Flujo 1:1

1. `totalLine = getItemInfoTotalLine 0x2d968()` @0x2db32 → r5;
   `startY = getDrawItemInfoStartY 0x2cb90()` @0x2db3a → r0.
2. Gate: `*(u8*)0x1066f8` (draw_flag del popup, slot 0x79254) == 0 → out
   (@0x2db46..4a).
3. `key = *(int*)0x1066f4` (slot 0x79258) @0x2db50 — switch por búsqueda
   binaria; pares (-1/0x32, -2/0x38, -3/0x34, -4/0x36, -5/0x35,
   -0x10/0x30), idénticos a inGameMenuCharInfoKey (globals.md 0x1066f4):
   - **-1 / 0x32 (scroll abajo)** @0x2db94: si totalLine <= 3 → out;
     `startY = min(startY + 0x14, 0x3e)` → `setDrawItemInfoStartY
     0x29e04(startY)` @0x2dc0e.
   - **-2 / 0x38 (scroll arriba)** @0x2dba0: si totalLine <= 3 → out;
     `startY = max(startY − 0x14, 0x7a − 0x14*totalLine)` →
     setDrawItemInfoStartY (el suelo 0x7a − 20·líneas deja ver la última).
   - **-3 / 0x34 (anterior)** @0x2dbba: `cnt = (s8)*(u8*)0x11c941` (slot
     0x796d8); si <= 0 → out. `sel = *(u8*)0x10ea4f` (slot 0x79638);
     `*0x10ea4f = (sel != 0) ? sel−1 : (u8)(cnt−1)` (ciclo) @0x2dbde;
     luego `setDrawItemInfoStartY(0x3e)` (reset scroll) @0x2dc0c.
   - **-4 / 0x36 (siguiente)** @0x2dbe2: mismo cnt gate; `*0x10ea4f =
     (sel == cnt−1) ? 0 : sel+1` @0x2dc0a; setDrawItemInfoStartY(0x3e).
   - **-5 / 0x35 (confirmar)** @0x2dc14: `setItemSelectIndex
     0x282f8((s8)*0x10ea4f)` @0x2db1c y `setSelectedButtonType
     0x29b7c(0x11)` @0x2dc22; SIN reset de scroll; out directo.
   - **-0x10 / 0x30 (cerrar)** @0x2dc28: `setPopupType 0x29e14(0)` +
     `freeTmpItemInven 0x638dc()` + `play 0x58a20(0x1c, 0)` @0x2dc36.

### 2.2 Semántica / quirks

1. 0x11c941 = contador (s8) de records usables del popup (ya citado en
   globals.md u27 como contador del question popup crystal-equip: mismo
   almacen, tercer uso) y 0x10ea4f = índice seleccionado (el mismo byte
   que §1 usa como "tab": en el popup es el CURSOR, no la pestaña —
   refinamiento de §1.1 paso 2: el grid dibuja con el cursor).
2. Los scrolls (-1/-2) solo actúan con totalLine > 3 (si la info cabe, no
   hay scroll); el rango válido es [0x7a − 0x14·totalLine, 0x3e].
3. Confirmar (-5/0x35) no resetea el scroll; cambiar de record (-3/-4) sí
   (vuelve a 0x3e).
4. Cerrar libera el grid temporal (freeTmpItemInven) y suena play(0x1c).

## 3. itemSelectPopupTouch 0x2dc50 — u220 (CERRADO 1:1)

ELF 0x2dc50..0x2dce2 (146 B) / G 0x3dc50, INDEX "itemSelectPopupTouch 146".
Touch del popup de selección v1 (§1). Callers (barrido BL, 4):
handleItemInvenPopup 0x3e4ac @0x3e54e, handleForge 0x41d30 @0x41ed6,
gameMenuPaint 0x420b8 @0x42244/@0x428f6.

### 3.1 Flujo 1:1

1. `t = getTouchEvent 0x22e24()` → r4; `L = getItemInfoTotalLine()`;
   `startY = getDrawItemInfoStartY()` → [sp,0x14].
2. `setItemSelectIndex 0x282f8(-1)` @0x2dc6c — deselección preventiva al
   entrar en procesado táctil (el key handler NO la hace).
3. Si `t->[+0x14] == 1` (int) → `*(int*)0x10e97c = startY` @0x2dc7e
   (memoria del scroll entre aperturas; pareja nueva 0x10e978/0x10e97c,
   0x10e978 sin leer aquí).
4. `readyTouchPress 0x22d60()` != 0 → out.
5. Siete rects con isTouchInBox 0x22fac (tx=t->[0], ty=t->[4]), en orden:
   - **Info fila 1** (x = screen_a−0x64, y = screen_b+0xa, 0xb4×0x1e):
     hit → si L <= 3 out; `setDrawItemInfoStartY 0x29e04(min(startY+0x14,
     0x3e))` = scroll abajo (igual que key −1/0x32).
   - **Info fila 2** (mismo x, y = screen_b+0x28, 0xb4×0x1e): hit → mismo
     gate; `setDrawItemInfoStartY(max(startY−0x14, 0x7a−0x14*L))` = scroll
     arriba (igual que key −2/0x38). NOTA: fila 1 (arriba) baja y fila 2
     (abajo) sube — mapeo cruzado tal cual el binario.
   - **Cerrar** (x = SCRWIDTH−0x1e [slot 0x791f8 → g1ec190], y =
     [sp+0xc] = ret del rect fila 2 = 0 — CORRECCIÓN u526: el 4º arg
     del isTouchInBox es el ret del rect ANTERIOR, no screen_b−0x1e;
     asm @0x2dd06-1e; con defaults queda la esquina sup. derecha,
     0x1e×0x1e): hit → setPopupType([sp+0xc] = 0 — QUIRK del mismo
     slot), freeTmpItemInven(), play(0x1c, [sp+0xc] = 0) (igual que
     key −0x10/0x30); out.
   - **Confirmar** (x = screen_a−0x32, y = screen_b+0x5d, 0x64×0x1e): hit
     → setItemSelectIndex((s8)*0x10ea4f) + setSelectedButtonType(0x11)
     (igual que key −5/0x35); out.
   - **Página −5** (CORRECCIÓN u526: x = screen_b−0x4f, y =
     screen_a−0x96 — ejes INTERCAMBIADOS vs este contrato; asm
     @0x2dd70-7e: r1 = [sp+0x10] = S2 (0x1ec184) para x y r2 = [r5] =
     S1 (0x1ec188) para y; con 480×320 la y = 384 queda fuera de
     pantalla, quirk de reutilización de registros; 0x28×0x1e): hit →
     cnt = (s8)*0x11c941, gate <= 0; CORRECCIÓN u526: `sel == 0 →
     cnt−1` (como key −3); si no, `(s8)sel > 4 → sel−5`, y `(s8)sel
     <= 4 → (u8)[sp+0x14]` = ret del rect Confirmar (siempre 0 en
     este camino — el contrato decía literal 0; asm @0x2ddb4-c0);
     strb a 0x10ea4f; cae al reset de scroll.
   - **Página +5** (x = screen_a+0x6e, y = screen_b−0x96, 0x28×0x1e): hit
     → cnt gate; target = (u8)(cnt−1); si (s8)sel == target →
     `*0x10ea4f = (u8)[sp+0x18] = 0x84` — byte bajo de &g1ec184 cargado
     por error desde la pila (QUIRK/BUG del binario; hipótesis: la fuente
     quería 0); si no → `sel' = min(sel+5, cnt−1)` (bucle cmp sel+4 vs
     target). Cae al reset de scroll.
   - **Grid 5 celdas** (x0 = screen_a−0x6e, y0 = screen_b−0x63, 0x28×0x23,
     stride x 0x2d, i = 0..4): primer hit i → `sel' = 5*(sel/5) + i`
     (división __divsi3 0x6e9b8 con divisor 5 del propio contador del
     bucle — el r1=5 sale del (s8) del índice al salir); si
     (s8)sel' < cnt → strb a 0x10ea4f.
6. Coda común (no cerrar/confirmar): `setDrawItemInfoStartY(0x3e)`
   @0x2de8e..90 (reset de scroll en cambio de página/celda); out.

### 3.2 Quirks

1. setItemSelectIndex(−1) preventivo solo en el touch (paso 2).
2. Mapeo cruzado de las filas de info (arriba=abajo, abajo=arriba).
3. BUG de página +5 con sel ya en el último record: escribe 0x84 en el
   cursor (byte bajo de un puntero tomado de la pila). Anotado como tal,
   NO corregido en port.
4. El divisor 5 de la selección de grid viaja en r1 desde el (s8) del
   índice del bucle — patrón exacto verificado (halfwords 0x0629/0x1609
   u8/s8-extend del índice al salir del bucle).

## 4. itemSelectPopupTouch2 0x2deb4 — u221 (CERRADO 1:1) — PORTADA u528

ELF 0x2deb4..0x2e0d2 (140 B) / G 0x3deb4, INDEX "itemSelectPopupTouch2
140". Touch del popup v2 (§1, gemelo de §3). Caller ÚNICO (barrido BL):
gameMenuPaint 0x420b8 @0x42224, en el clúster popup 2 (tras
drawItemSelectPopup2 y antes de itemSelectPopupKey). PORTADA en u528:
`ingamemenu_item_select_popup_touch2` (ingamemenu.c), golden
tests/itemselectpopup_test.py modo touch2; 5 CORRECCIONES al §4.1
anotadas in situ abajo (rects info x=0x14 y h=0x1e; Cerrar y=ret
anterior; Página−5 w/h y rama sel==0; Página+5 h=0x28 y wrap escribe
(u8)L, no 0; grid último hit + gate sel<=0).

### 4.1 Flujo 1:1

Idéntico en estructura a §3.1 con geometría v2:

1. t/L/startY; `setItemSelectIndex(−1)` preventivo @0x2ded0.
2. Si `t->[+0x14] == 1` → `*(int*)0x10e980 = startY` @0x2dee2 (slot de
   scroll PROPIO de v2; v1 usa 0x10e97c — pareja 0x10e978/7c/80).
3. readyTouchPress != 0 → out. Siete rects (x,y,w,h = r2,r3,[sp],
   [sp+4] — CORRECCIONES u528 marcadas):
   - **Info fila 1** (x = **0x14 fijo**, y = screen_b+0xa, **0xf0×
     0x1e**): scroll abajo min(startY+0x14, 0x3e), gate L > 3.
     **CORRECCION u528**: el contrato decía x = screen_b y 0xf0×0x14;
     el asm reasigna r2 = 0x14 @0x2df06 tras leer S2 (el "doble uso"
     de screen_b solo alimenta la Y) y el alto es 0x1e ([sp+4]
     @0x2defa), no 0x14.
   - **Info fila 2** (x = **0x14 fijo**, y = screen_b+0x28, **0xf0×
     0x1e**): scroll arriba max(startY−0x14, 0x7a−0x14*L). Mismas
     **CORRECCIONES u528** que fila 1. Mismo mapeo cruzado que §3.
   - **Cerrar** (x = SCRWIDTH−0x1e [slot 0x791f8 verificado], y =
     **ret del rect fila 2 = 0** — **CORRECCION u528: el contrato
     decía y = screen_b; es el mismo quirk de registro que §3**,
     0x1e×0x1e): setPopupType(ret fila 2) + freeTmpItemInven +
     play(0x1c, ret fila 2).
   - **Confirmar** (x = 0x5a FIJO, y = screen_b+0x5d, 0x64×0x1e):
     setItemSelectIndex((s8)*0x10ea4f) + setSelectedButtonType(0x11).
   - **Página −5** (x = ret Confirmar = 0, y = 0x55, **0x1e×0x28** —
     **CORRECCION u528: el contrato decía 0x28×0x1e**): cnt gate;
     **ramas completas**: `sel == 0 → cnt−1` (el contrato la omitía),
     `(s8)sel <= 4 → (u8)[sp+0xc] = ret Confirmar (= 0, quirk igual
     que §3)`, si no `sel' = sel−5`.
   - **Página +5** (x = 0xe6, y = 0x55, **0x28×0x28** — **CORREC-
     CION u528: el contrato decía 0x28×0x1e**): cnt gate; target =
     (u8)cnt−1; si (s8)sel == target → **`*0x10ea4f = (u8)[sp+0x10] =
     (u8)L`** — **CORRECCION u528: el contrato afirmaba que [sp+0x10]
     contiene 0; contiene el ret de getItemInfoTotalLine (0x2d968)
     leído en el prólogo @0x2dec2, es decir L**. El 0x84 de v1 sigue
     siendo un artefacto de pila, pero v2 NO escribe 0: la "confirma-
     ción" de la hipótesis §3.2.3 queda SIN efecto práctico; si no →
     sel' = min(sel+5, cnt−1).
   - **Grid 5 celdas** (x = 0x19 + 0x2d*i, y = screen_b−0x71, 0x28×
     0x23): sel' = 5*(sel/5) + i — divisor EXPLÍCITO: r6 = 5 al salir
     del bucle y `adds r1, r6` @0x2e0aa antes de __divsi3. **Gate
     adicional (s8)sel <= 0 sin coda @0x2e0a2** (no documentado).
     **CORRECCION u528**: el store del hit es INCONDICIONAL en cada
     celda (str @0x2e086, sin guard de primer hit) → gana el ÚLTIMO
     hit (irrelevante aquí: rects disjuntos, 0x2d > 0x28, pero el
     contrato no lo explicita).
4. Coda: setDrawItemInfoStartY(0x3e) en los caminos de página/celda.

### 4.2 Diferencias vs v1 (§3)

x de cerrar/confirmar/páginas/grid: v1 ancla todo a screen_a; v2 usa
valores fijos (0x5a, 0, 0xe6, 0x19+0x2d·i) o screen_b, y sus rects de
info son 0xf0×0x14 (v1 0xb4×0x1e). El wrap de página +5 escribe 0 aquí
(frente al 0x84 de v1) — misma fuente, distinto residual de pila.

## 5. checkCardItem 0x64a20 + isCardAll 0x64fdc + getNewItem 0x64df4 — u222 (CERRADO 1:1)

Subsistema de cartas sobre dos tablas paralelas: anim entries de 9 B en
**0xeeaf0** (slot 0x792e0; entry[0] (s8) kind, entry[1] u8 type) y records
de 0x1a B en **0xe7bc2** (slot 0x795f0; campo (s16)+6 = "valor de ventana",
la tabla de getItemIdInShop — globals.md 0xe7bc2). Ambas con 868 pares
(0x5828/0x1a = 868; 0x364 = 868).

### 5.1 checkCardItem 0x64a20 (7 halfwords, 0x64a20..0x64a2e)

`checkCardItem(kind)` = `((u8)(kind − 0x11)) <= 1` — TRUE solo para kind
0x11/0x12 (cmp r2=1 vs (u8)(r0−0x11) + adcs @0x64a2c). **Sin callers BL**
(barrido exacto 0): probablemente vía puntero o código muerto (hipótesis
anotada, sin verificar).

### 5.2 isCardAll 0x64fdc..0x64ffc (16 halfwords)

`isCardAll()` → base = *(slot 0x79314) = **0x120646** (nuevo global, tabla
stride 0x6a de 0x27c0/0x6a = **99 records**); loop r2 = 0..0x27c0 paso
0x6a: si `(s16)[base+r2] < 0` → return 0; agotado → return 1 (@0x64ff6).
Es "¿todos los 99 records de 0x120646 están ocupados?". Callers (2):
checkEvent 0x34890 (PORTADA) @0x34c0c y @0x34c18.

### 5.3 getNewItem 0x64df4..0x64ee8 (63 halfwords)

`getNewItem(kindByte)` → puntero o 0. Callers (3): getNewWeaponOpenCashBox
0x64efc (FALTANTE) @0x64f5a/@0x64f92/@0x64fb6.

1. `count = (u16)[ *(0x11181c) + 0x90 ]` (slot 0x79318) @0x64e06; si
   (s16)count > 0x64 → `count = (u16)(count − 0x64)` @0x64e10 (wrap único).
2. Bucle exterior (tolerancia `r6`, empieza en 0xa, +1 por intento, tope
   0xc8 = 200 intentos; agotado → return 0 @0x64ee2):
   - Barrido paralelo (r1 = anim +9·i, r2 = e7bc2 +0x1a·i, i < 868):
     match si `(s8)anim[i][0] == kindByte` && `anim[i][1] − 3 <= 1`
     (type ∈ {3,4}) @0x64e3a..44 && `r6 >= |(s16)e7bc2[i].field6 − count|`
     @0x64e52..62 (abs por asrs/eors + adcs carry). `r3` = nº matches.
   - Si r3 > 0: `pick = rand_n(r3) + 1` @0x64e7e (0x6baf4 = rand_n, u198)
     → [sp,0x14] (1-based).
   - Segundo barrido idéntico (mismas condiciones); cada match incrementa
     r3'; al alcanzar r3' == pick → **return &e7bc2[i].field6** (r1,
     @0x64ee4) — selección uniforme aleatoria entre los matches.
   - Si el segundo barrido no alcanza pick (raro) → reintento exterior.

Semántica: elige al azar un par (anim, shop-record) cuyo kind coincida con
el pedido, sea de type 3/4, y cuyo valor de ventana esté a tolerancia
creciente (10 → 200) del contador count = *(raiz+0x90) (con wrap −100 si
>100); devuelve el puntero al campo valor del record elegido.

Globals nuevas: 0x120646 (tabla cards 99×0x6a, via slot 0x79314), count en
raiz+0x90 (via slot 0x79318 → g11181c).

## 6. stripItem 0x5f9b8 + drawSimpleInfoAni 0x4bf4c — u223 (CERRADO 1:1)

### 6.1 stripItem 0x5f9b8..0x5fa62 (49 halfwords + cola; G 0x6f9b8)

`stripItem(unit, slot)`. Callers (barrido BL, 4): runResult 0x362ec
@0x3741a, handlePressButton 0x4477c @0x44962, wearItem 0x5fa70 @0x5fc1c,
wearItemWithData 0x65e0 @0x665f2.

1. Guards: slot (r1) >= 0 y `(s16)[ 0x11e872 + 0x6a*slot ] >= 0`
   (slot 0x795c0 → tabla DB de items de §1/u218 @0x5f9ca-cе) — el ítem
   debe existir; si no → return @0x5fa60.
2. Switch `(u8)(slot−1) <= 5` vía __gnu_thumb1_case_uqi 0x6e990 (bl
   @0x5f9d6; tabla u8 en 0x5f9da, target = base + 2·off):
   - slot 1 (off 0x07) → freeMyHelmet 0x58f28(unit) @0x5f9ea.
   - slot 3 (off 0x20) → freeMySword 0x59030(unit) @0x5fa1c.
   - slot 4 (off 0x03) → freeMyShield 0x59084(unit) @0x5f9e2.
   - slot 6 (off 0x0b) → changeArmor 0x59884(unit, 0) @0x5f9f4 y POR
     FALLTHROUGH changeRighthand 0x598a2(0), changeLefthand 0x598c0(0),
     changeBoots 0x598de(0), changeEtclayer 0x598fc(0) — desequipa los 5.
   - slot 2 y slot 5 (off 0x23 ambos) → SIN handler, caen al tramo común
     (igual que default slot 0/>6: bhi @0x5f9d4).
3. Tramo común @0x5fa20: `idx = getCharSetType 0x5b19c(unit)`; si >= 0:
   r7 = *(GOT 0x79970) = **g110024** (tabla charSet, records 8 B) + 8·idx:
   `changeHead 0x59864(unit, (s8)[r7+2])` @0x5fa38,
   `changeBody 0x597e4(unit, (s16)[r7+4])` @0x5fa42,
   `changeSetAnim 0x59804(unit, (s16)[r7+0])` @0x5fa4a; luego
   `currentWeaponType = (u8)getCurrentWeaponType 0x5b338(unit)` → strb a
   *(GOT 0x799a0) = **g11c448** @0x5fa58; `resetMyStat 0x5d174(unit)`
   @0x5fa5c. Return.

Semántica: quita el equipo del slot pedido (liberando texturas de
sword/shield/helmet o desequipando la ropa), refresca head/body/anim del
charSet vigente y recalcula stats.

### 6.2 drawSimpleInfoAni 0x4bf4c..0x4bfca (39 halfwords; G 0x5bf4c)

Popup animado de "info simple". Caller ÚNICO (barrido BL): drawWarStat
0x5bfd4 @0x4c70e.

1. `s = getSimpleInfo 0x5bf40()` → r4 (struct con texto inline y timer
   int en +0x40). `t = s->[+0x40]`; si <= 0 → return.
2. Si t > 0x1e (30): `s->[+0x40] -= 1` y return (fase de espera sin draw).
3. Draw (t <= 30): `byte = (s8)tbl8[t + 0x2e]` @0x77840 (tabla rodata de
   offsets) @0x4bf70; `y = 0x41 − byte/2` @0x4bf78; alpha r6 = 0xcc, pero
   si t <= 3 → `r6 = 0x32*t` con clamp ≤ 0x64 @0x4bf7e..86 (fade-in).
   `drawGameUIWidthBox 0x61964(screen_a − 0x7d, y, t, byte, [sp]=r6)`
   @0x4bf96 (PORTADA); `GRP_SetColor 0x69228(0xefddb1)` @0x4bfa2;
   `GRP_SetAlpha 0x69230(r6)` @0x4bfb0 (r6 = 0xff si t > 3 @0x4bfac);
   `GL_DrawString 0x6c414(s, screen_a, 0x41, 4)` @0x4bfbc.
4. `s->[+0x40] -= 1` @0x4bfc0 siempre que t > 0.

Semántica: banner de info simple que espera 30 frames y sube/desvanece
durante 30 más (offset desde tabla 0x77840+0x2e, alpha 0x32·t → 0x64/0xff).

## 7. drawMakingItemPopup 0x2ba70..0x2bcd8 (167 halfwords; G 0x3ba70) — u224 (CERRADO 1:1)

Popup de FABRICACIÓN (craft) en curso + COMPLETACIÓN del craft. Caller
ÚNICO (barrido BL re-verificado esta unidad): handleItemInvenPopup 0x3e4ac
(G 0x4e4ac) bl @0x3e5d2. NOTA de base: los callee de esta sección se
resolvieron con bisect en base Ghidra (INDEX = ELF+0x10000) — la sesión
anterior los tenía con la base equivocada; aquí todos son matches EXACTOS
de INDEX salvo los helpers.

GOT: r5 = 0x79eb4 (ancla estándar). Slots usados: 0x79210→0x1ec188 (CX),
0x79214→0x1ec184 (CY), 0x792d4→0x11c670, 0x795e4→0x10eb0d (selector),
0x792dc→0x11c5ec (itemIconImg), 0x792e0→0xeeaf0 (ITEM_DATA, records 9 B),
0x795e0→0x10eb10 (contador), 0x79624→0x10ea58 (record seleccionado),
0x79318→0x11181c (raíz), 0x792fc→0xf69ad (namebase KEY_STR, stride 0x2d),
0x792e4→0x123b49 (count cat 0), 0x792e8→0x123b4a (records 0x6a cat 0),
0x795f0→0xe7bc2 (ITEM_OPTION_DATA, stride 0x1a), 0x7927c→0x110a20,
0x792f8→(no usada), literal de teclas: 0x75d72 "KEY_STR_123",
0x75d7e "%s %s", 0x75d84 "KEY_STR_1957" (offsets de pool + pc).

### 7.1 Fase de dibujo (frames 0..29)

1. `drawGameUIBox 0x61670(CX−0x50, CY−0x3a, 0xa0, 0x75, 0, 1)` @0x2ba9a
   (PORTADA; caja 160×117 centrada en screen_a/screen_b).
2. `GRP_DrawImage 0x6964a(*(0x11c6fc), CX, CY−0x19, 4, 0)` @0x2bab4 —
   imagen de marco/fondo (entry +0x8c de la tabla playing 0x11c670).
3. Selector `sel = (s8)*(0x10eb0d)` (ldrsb @0x2babe); si `sel−1 <= 3`
   (unsigned, @0x2bac2-c6) → switch vía `__gnu_thumb1_case_uqi 0x6e990`
   @0x2bac8 con `getRandom 0x6baf4` (PORTADA): r6 = id aleatorio de
   ITEM_DATA dentro del rango del tipo de fabricación:
   - sel==0: `r6 = getRandom(0x38) + 0x284` @0x2bad0-da;
   - sel==1: `r6 = getRandom(0x13e)` @0x2bae2-e6 (0x9f<<1);
   - sel==2: `r6 = getRandom(0x98) + 0x13e` @0x2baea-f4;
   - sel==3: `r6 = getRandom(0x65) + 0x1d6` @0x2baf8-b02 (0xeb<<1);
   - sel==−1 u otro: r6 = 0 (movs inicial @0x2ba7c, sin random).
   Rangos de id: cristal 0x284..0x2bb, arma 0x0..0x13d, defensa
   0x13e..0x1d5, accesorio 0x1d6..0x23a.
4. `GRP_DrawSubImage 0x69618(CX, CY−0x19, ITEM_DATA + 9*r6, 0x12,
   *(0x11c5ec+0x20), 0x12*(s8)[ITEM_DATA+9*r6+3], 0, 4, 0)` @0x2bb3a —
   icono del item aleatorio (entry +0x20 de itemIconImg 0x11c5ec como
   textura; offset vertical del record campo +3 (s8) × 0x12).
5. `drawProcessingAni 0x61c98(CX, CY+0x19)` @0x2bb44 (PORTADA
   popupdraw.c).
6. Contador: `r3 = *(0x10eb10) + 1; *(0x10eb10) = r3` @0x2bb4c-50; si
   `r3 <= 0x1d` (29) → RETURN @0x2bb56. Los primeros 29 frames SOLO
   dibujan (animación de fabricación con icono aleatorio parpadeante).

### 7.2 Fase de completación (contador >= 30)

Gate: `if (*(0x10ea58) == 0) return` @0x2bb5e-62 — exige record
seleccionado (inven_sel_rec). Luego:

7. `setProcessingCounter 0x27c00(0)` @0x2bb66 y
   `setPopupNextStepType 0x277d8(0)` @0x2bb6c (ambos con r0 = r7 = 0;
   reset del estado de processing; setProcessingCounter sigue FALTANTE,
   setPopupNextStepType PORTADA popup.c).
8. `useItem 0x63150((s16)[*(0x10ea58)], *(0x11181c), −1)` @0x2bb80 —
   CONSUME el material: id = (s16) del record seleccionado, raíz =
   *(0x11181c) (la misma cuyo +0x90 guarda el count compartido), r2 = −1
   (rsbs @0x2bb72-4). (PORTADA u143.)
9. Switch de producción sobre `sel` de nuevo (ldrsb @0x2bb88, case_uqi
   @0x2bb90): getNewCrystalOpenCashBox 0x64d9c / getNewWeaponOpenCashBox
   0x64efc / getNewDefenseItemOpenCashBox 0x64f6c /
   getNewAccessoryOpenCashBox 0x64f9c (todas OMITIDAS red — el id lo da
   el servidor); default → r6 = 0. r6 = id del item nuevo.
10. `r7 = (s16)r6` @0x2bbb0-4;
    `putItemToInven 0x65178((s16)id, 1, (s8)ITEM_DATA[id*9+1])` @0x2bbc6
    (PORTADA) — inserta el item nuevo (tipo del record ITEM_DATA +1).
11. SOLO si `sel != 1` (@0x2bbd6-8; las armas saltan el bloque de nivel):
    - `rec = 0x123b4a + 0x6a*((s8)*(0x123b49) − 1)` @0x2bbda-f4 — el
      ÚLTIMO record de la categoría 0 (el recién insertado; el count
      byte 0x123b49 se incrementó en putItemToInven). Hipótesis anotada
      como tal: putItemToInven añade al final de la categoría 0.
    - `id2 = (s16)rec[0]` (ldrsh @0x2bbf8); opción =
      `(u16)ITEM_OPTION_DATA[id2*0x1a + 6]` (ldrh [r3,#6] @0x2bc0c).
    - `count = (s16)*(u16*)(*(0x11181c) + 0x90)` @0x2bc12-1c (el count
      compartido de u222). Nivel: si `count > 99` → `lvl = opción`;
      si no → `lvl = max(count, opción)` (cmp/bge @0x2bc2c-36);
      `lvl = (u16)(lvl + 5)` @0x2bc42-4a.
    - `setItemLevel 0x63bb0(rec, id2, (s8)ITEM_OPTION_DATA[id2*0x1a+2],
      lvl)` @0x2bc4e (ENTENDIDO contract_inventario §6).
    - `*(u16*)(rec + 0x10) = count` (strh @0x2bc5e).
    - Nombre: `sprintf 0x1ad34(rec + 0x2a, "%s %s",
      getLocalizedString 0x1cc74("KEY_STR_123" @0x75d72),
      getLocalizedString(0xf69ad + 0x2d*id2))` @0x2bc70-94 — la 2ª
      getLocalizedString recibe la CLAVE KEY_STR del namebase 0xf69ad
      (stride 0x2d, ver u212) indexada por el id. sprintf es match
      EXACTO de INDEX (la sesión anterior lo llamaba "veneer strcat":
      CORREGIDO).
12. Común (también sel==1, @0x2bc98): `color = getItemStrColor 0x29b40(
    (s8)ITEM_DATA[id*9+1])` @0x2bca4 (PORTADA);
    `setPopupInfo 0x2b334("KEY_STR_1957" @0x75d84, 0xffffff,
    0xf69ad + 0x2d*id, (s16)id, 3, color)` @0x2bcc0 ([sp]=(s16)id,
    [sp+4]=3) — popup de resultado con nombre y color del item nuevo.
13. Coda: `saveData 0x4cfb8((s8)*(0x110a20))` @0x2bccc (PORTADA zone.h;
    el byte 0x110a20 reutilizado como slot/flag de guardado) +
    `saveList 0x494b4()` @0x2bcd0 (PORTADA). Return.

Quirks:
- La completación corre CADA FRAME desde el frame 30 mientras el gate
  *(0x10ea58) != 0: el reset del estado debe venir de fuera (el caller
  handleItemInvenPopup u otra vía debe limpiar 0x10ea58/0x10eb10;
  HIPÓTESIS anotada, no verificada en esta unidad).
- sel==1 (arma) se salta TODO el bloque de nivel/nombre del record
  (11): el arma nueva no recibe setItemLevel ni nombre compuesto aquí.
- r6=0 en selector inválido produce putItemToInven(0, 1, ...): caso
  degenerado que el flujo real nunca alcanza (sel siempre 0..3 aquí).
- El id mostrado durante la animación (random) y el id producido (del
  servidor vía getNew*OpenCashBox OMITIDA red) NO están relacionados.

### 7.3 Addendum u228: setProcessingCounter 0x27c00..0x27c0e (8 hw) — ENTENDIDO

`*(0x10eb10) = r0` via `r3 = *(GOT 0x795e0); *r3 = r0; bx lr`
(trazado 0x27c00: ldr r3 [pc,#8] = 0x519da + pc → 0x795e0; ldr r3,[r3];
str r0,[r3]). Es el RESET del contador de §7.1: drawMakingItemPopup lo
llama con 0 @0x2bb66 tras superarse el frame 29 → el ciclo de fabricación
se repite CADA 30 FRAMES (corrige el quirk "cada frame" de §7.2), y
handleItemInvenPopup lo llama @0x3e722 (2º caller, blsweep). setPopupNextStepType 0x277d8
(0) en la misma secuencia resetea el next-step 0x10eb0c.

## 8. drawItemSimpleInfo(rec /*r0*/, x /*r1*/, y /*r2*/, compact /*r3*/) 0x2e0ec..0x2e9b0 (2284 B código + pools hasta 0x2e9e8; dynsym 0x2e0ed size 2300) — u266 (CERRADO trazado 1:1, sin port)

- Tooltip simple de item. rec = record de 0x6a (mainItemInven/stash/equip):
  +0 s16 id, +0xc s8 count, +0x12 s8 grade, +0x14/+0x16 s16, +0x18..0x1c
  5 slots de gem (s8, -1 vacío), +0x1e s16, +0x2a nombre inline.
- GOT base r6 = 0x79eb4 (pool 0x4bda6 @0x2e3d8, `add r6,pc` @0x2e10a).
  Slots: gamePlayingImg 0x792d4→0x11c670, itemIconImg 0x792dc→0x11c5ec,
  ITEM_DATA 0x792e0→0xeeaf0, tmpBuffer 0x7922c→0x10675c, ITEM_NAME
  0x792fc→0xf69ad (stride 0x2d), ITEM_DESC 0x79300→0xf0974 (= fin de
  ITEM_DATA; stride 0x99), frame counter 0x79250→0x1ea100, unitIndex
  0x79318→0x11181c, inven_sel_rec_ptr 0x79624→0x10ea58, tabla nombres
  grupo 0x79784→0xee716 (stride 0x1d), tabla stats 0x79788→0xee1a4
  (stride 0x29), tabla nombres grade 0x7978c→0xb7dfc (stride 0x10),
  SKILL_KOREAN_NAME 0x79790→0xe24b0 (stride 0x27), SET_BONUS_TABLE
  0x79794→0xe76e6 (107×8B, u196), SET_ITEM_DATA 0x79798→0xe7a3e,
  tabla 0x7979c→0xe751e (stride 8), T 0x797f0→0xdd19e (stride 0x1a),
  0x797f4→0xdfbba, 0x797f8→0xdd0ee, 0x797fc→PASSIVE_SKILL_TREE_DATA,
  0x79800→ACTIVE_SKILL_TREE_DATA, SCRWIDTH 0x791f8→0x1ec190, SCRHEIGHT
  0x79200→0x1ec18c. Literales: −0x284 (pool 0x2e9b4), 0x283 (pool
  0x2e9d4), colores 0x303c58/0xbbf9ff/0xff7e69/0xff0000/0x7c9db0,
  máscara 0x10f y 0x3e00/0xf0 (pool 0x2e420).
- sp clave: sp30=x, sp24=y, sp4c=h (0xac si compact==0, si no 0xe0),
  sp48=maxLines (3 o 6), sp38=color, sp20=startY (cursor Y, se incrementa
  0x14 por línea), sp34=x+0x14 (col izq), sp28=x+0x104 (col der, x+5+0xff),
  sp50=y+startY, sp3c=ITEM_DATA, sp44=T (0xdd19e), sp5c=x+0xf,
  sp58=y+0x36, sp1c/sp2c/sp50/sp54/sp5c/sp60/sp64/sp68/sp6c temporales.
- Flujo insn-a-insn:
  1. @0x2e0f6-100: `color = getItemStrColor((s8)rec[0x12])` (bl 0x29b40) →
     sp38. @0x2e102: `startY = getDrawItemInfoStartY()` (bl 0x2cb90) → sp20.
  2. @0x2e10c-20: compact==0 → h=0xac, maxLines=3; si no h=0xe0, maxLines=6.
     GL_SetFontType(2) @0x2e124.
  3. @0x2e12e: `drawButtonInfoWindow(x, y, compact, (compact!=0)?6:0)`
     (bl 0x29b9c; r3 = compact si ==0, 6 si no — literal del binario).
  4. @0x2e132-68 (marco interior): GRP_SetColor(0x303c58);
     GRP_DrawBox(x+9, y+0x36, 0x106, h-0x5e, 0, 2) @0x2e154;
     GRP_DrawBox(x+0xa, y+0x37, 0x104, h-0x60, 0, 2) @0x2e16c.
  5. @0x2e17e-86: GRP_DrawImage(*(gamePlayingImg+0x8c), x+0xc, y+0x16, 0).
  6. @0x2e18a-c6 (icono): id = (s16)rec[0];
     icon = *(u32*)(itemIconImg + 4*(s8)ITEM_DATA[9*id+8]);
     GRP_DrawSubImage(x+0xf, y+0x18, 0x12, 0x12, icon, 0x12*(s8)ITEM_DATA[9*id+3], 0, 0, 0).
  7. @0x2e1ca-258 (nombre, línea 1): GRP_SetColor(color);
     count = (s8)rec[0xc]; r7 = tmpBuffer:
     - count > 0: sprintf(tmpBuffer, "+%d %s" @0x75ddb, count,
       getLocalizedString(rec+0x2a)) @0x2e1e4-f2.
     - si no: si checkPackageItem(id) (bl 0x666bc) != 0 →
       strcpy(tmpBuffer, ITEM_NAME + 0x2d*id) @0x2e206-21a; si no →
       strcpy(tmpBuffer, rec+0x2a) @0x2e214-16.
     getLocalizedString(tmpBuffer) → GL_GetStringWidth(s, 2, 0) @0x2e228;
     w > 0xe1 → drawSimpleText(tmpBuffer, x+0x2d, y+0xf, 0xe1, 5, 0, color)
     @0x2e248; si no → GL_DrawString(tmpBuffer, x+0x2d, y+0x19, 0) @0x2e254.
  8. @0x2e258-74: GRP_SetColor(0xbbf9ff);
     GL_SetClip(x+0x14, y+0x3e, 0x104, 0x14*maxLines).
  9. @0x2e27a-96: GL_SetFontType(1); g = (s8)ITEM_DATA[9*id+0] (byte 0);
     strcpy(tmpBuffer, *(0x79784)=0xee716 + 0x1d*g) — tabla de nombres por
     grupo, stride 0x1d.
  10. @0x2e29a-b2: GL_DrawString(tmpBuffer, x+0x104, y+startY, 2) (nombre
      del grupo alineado a la derecha).
  11. @0x2e2b6-c8: `ok = checkEquipItem(id)` (bl 0x63b3c) → sp1c; ok==0 →
      bloque N (paso 15).
  12. @0x2e2ce-396 (stat principal): T = *(0x797f0) = 0xdd19e → sp44;
      catA = (s16)T[0x1a*id + 0xc]; si catA == 3 → fmt "%s:%d - %d"
      @0x75e0b con getLocalizedString(pasos siguientes) y rec[0x14],
      rec[0x16] @0x2e33e-58; si no:
      v = (s16)T[0x1a*id + 8]; row = *(0x79788)=0xee1a4 + 0x29*v;
      g2 = (s8)ITEM_DATA[9*id+0]:
      - g2 == 9: sprintf(tmpBuffer, "%s:%d %s %d" @0x75ded,
        getLocalizedString(row), (s16)rec[0x14],
        getLocalizedString("KEY_STR_28" @0x75de2), (s16)rec[0x16])
        @0x2e300-26.
      - g2 != 9: sprintf(tmpBuffer, "%s:%d" @0x75df9,
        getLocalizedString(row), (s16)rec[0x14]) @0x2e328-38.
      GL_DrawString(tmpBuffer, x+0x14, y+startY, 0) @0x2e35c-64.
  13. @0x2e368-86 (grade): strcpy(tmpBuffer, *(0x7978c)=0xb7dfc +
      0x10*(s8)rec[0x12]); GL_DrawString(tmpBuffer, x+0x104,
      y+startY+0x14, 2) @0x2e37a-88.
  14. @0x2e38e-3d6 (categoría→KEY_STR): gb = (u8)ITEM_DATA[9*id+0];
      si gb > 0xd → KEY_STR_108 @0x2e430; si no: bits = 1<<(s8)gb;
      (bits & 0x10f) → "KEY_STR_105"; (bits & 0x3e00) → "KEY_STR_106";
      (bits & 0xf0) → "KEY_STR_107"; si no → "KEY_STR_108"
      (strings @0x75e16/22/2e/3a). GL_DrawString(KEY_STR_10x, x+0x14,
      y+startY+0x14, bits) @0x2e43a.
  15. @0x2e43e-94 (nivel requerido): sp20 = startY+0x28;
      GRP_SetColor(0xbbf9ff); lvl = (s16)*(*unitIndex + 0x90);
      si lvl < (s16)rec[0x10] → GRP_SetColor(0xff0000) @0x2e45e;
      GL_SetFontType(1); sprintf(tmpBuffer, "%s: %d" @0x75e46,
      getLocalizedString("KEY_STR_109" @0x75bbd), (s16)rec[0x10])
      @0x2e46c-80; GL_DrawString(tmpBuffer, x+0x14, y+startY+0x28, 0)
      @0x2e484-94.
  16. @0x2e498-534 (límite de uso): cat2 = (s16)T[0x1a*id + 0]; cat2 < 0 →
      paso 17. lim = equiplimitvalue(cat2, (s16)rec[0x10]) (bl 0x66afc);
      GRP_SetColor(0xbbf9ff); si (cat2-0x19) <= 3 → tabla case_uqi
      (bl 0x6e990 @0x2e4cc) con 4 casos: ptr = *(0x797f4/797f8/797fc/79800)
      → si (s16)*ptr < lim → GRP_SetColor(0xff0000) @0x2e4f8;
      sprintf(tmpBuffer, "%s %s %d" @0x75e59, getLocalizedString("KEY_STR_110"
      @0x75e4d), getLocalizedString(*(0x79788)=0xee1a4 + 0x29*cat2), lim)
      @0x2e500-28; GL_DrawString(tmpBuffer, x+0x104, y+startY+0x28, 2)
      @0x2e52c-34.
  17. @0x2e538-5c8 (gems): filled = nº de i en [0,5) con (s8)rec[0x18+i] != -1
      @0x2e53a-52; GRP_SetColor(color); sp28 = 3 (contador de líneas);
      para i en [0, filled): sp20 += 0x14; gg = (s8)rec[0x18+i];
      - gg == 0x1d: sprintf(tmpBuffer, "%s + 1Lv" @0x75e62,
        getLocalizedString(*(0x79790)=0xe24b0 + 0x27*(s16)rec[0x1e]))
        @0x2e582-a6.
      - si no: sprintf(tmpBuffer, "%s +%d" @0x75e6b,
        getLocalizedString(*(0x79788)=0xee1a4 + 0x29*gg), (s16)rec[0x1e])
        @0x2e5a8-c4.
      GL_DrawString(tmpBuffer, x+0x14, y+sp20, 0) @0x2e5c8-d4; rec avanza
      2 (sp2c += 2) por iteración.
  18. @0x2e5ec-6ec (set bonus): si (s8)ITEM_DATA[9*id+1] (byte 1) != 3 →
      paso 19. setTypeId = getSetItemTypeId() (bl 0x639f0) → sp50;
      setIdx = getSetBonusIdx() (bl 0x65da4) → sp54;
      entry = *(0x79794)=0xe76e6 + 8*setIdx + 2 (sp1c); sp6c = 0xe76e6 +
      4*setTypeId + 2; loop (cond @0x2e6d2-ea sobre sp2c/sp28/setIdx y
      (s16)*sp6c): e = (s16)entry[2]... cuerpo:
      - sp20 += 0x14; sp2c += 1;
      - e == 0x1d: sprintf(tmpBuffer, "(%dPcs)%s +1Lv" @0x75e72,
        (s16)entry[0], getLocalizedString(*(0x79790)=0xe24b0 +
        0x27*(s16)entry[4])) @0x2e644-68.
      - e != 0x1d: sprintf(tmpBuffer, "(%dPcs)%s +%d" @0x75e81,
        (s16)entry[0], getLocalizedString(*(0x79788)=0xee1a4 +
        0x29*(s16)entry[2]), getSetBonusValue((s16)entry[0], (s16)rec[0x10])
        (bl 0x62654)) @0x2e66e-9c.
      r4 = (u16)entry[0]; si r4 > equipSetItemTypeCount(setTypeId)
      (bl 0x65d30) → GRP_SetColor(0x7c9db0) @0x2e6b6, si no GRP_SetColor(color);
      GL_DrawString(tmpBuffer, x+0xf, y+sp20, 0) @0x2e6bc-c8; entry += 8.
  19. @0x2e6ee-702: nDesc = (s16)T[0x1a*id + 0x18]; nDesc <= 0 → epílogo
      (paso 21).
  20. @0x2e704-900 (descripción/detalle, loop por línea): sp38 = rec;
      sp1c = 0; sp44 = &*(gamePlayingImg)+0xc4 (dirección 0x11c670+0xc4);
      sp20 += 0x19. Loop (cond @0x2e87e-8c: mientras (s8)sp1c < (s8)rec[4]):
      sp28 += 1 (línea total); GRP_DrawImage(*(0x11c670+0xc4), x+0x14,
      y_line-5, 0) @0x2e77a-82 (y_line = y+sp20); cnt = (s16)rec[6]:
      - cnt < 0 @0x2e78c-78e → GRP_SetColor(0xff7e69); GL_DrawString(
        "KEY_STR_194" @0x75e8f (STRING RAW, sin getLocalizedString — QUIRK),
        x+0x37, y_line, 0) @0x2e852-64.
      - cnt >= 0: icono @0x2e790-c6: sp2c = y_line+5;
        icon = *(u32*)(itemIconImg + 4*(s8)ITEM_DATA[9*id+8]);
        GRP_DrawSubImage(x+0x1e, y_line+5, 0x12, 0x12, icon,
        0x12*(s8)ITEM_DATA[9*id+3], 0, 4, 0).
        Línea de stats @0x2e7c8-842: wt = getWeaponItemType(id) (bl 0x63894);
        idx = (u16)(rec[6] + (-0x284)) (rec[6]-0x284 truncado u16):
        - wt == 0: row = (s16)(*(0xe751e + 8*idx));
          sprintf(tmpBuffer, "%s +%d" @0x75e6b,
          getLocalizedString(*(0x79788)=0xee1a4 + 0x29*row),
          (s16)(*(0xe751e + 8*idx + 2))) @0x2e7e0-0a.
        - wt == 1: base = 0xe751e + 8*idx;
          sprintf(tmpBuffer, "%s +%d" @0x75e6b,
          getLocalizedString(*(0x79788)=0xee1a4 + 0x29*(s16)(*(base+4))),
          (s16)(*(base+6))) @0x2e818-42.
        (wt != 0/1 → sin sprintf.)
        GL_DrawString(tmpBuffer, x+0x37, y_line, 0) @0x2e846-64.
      Tail: sp20 += 0x14; sp1c++ (u8); sp38 += 2 (rec avanza 2/iteración:
      línea i lee (s16)rec[6+2i]).
  21. @0x2e890-900 (no equipable / paquete): sp28 = 2; r3 = *(0x79624) =
      *(0x10ea58) (record seleccionado actual); si == 0 → epílogo;
      si checkPackageItem((s16)*r3) != 0 @0x2e8a6:
      drawSimpleText(getPackageItemExplanation(rec) (bl 0x66808), x+0x14,
      y+sp20+0x14, 0xf0, 5, ok(=0), color) @0x2e8ae-c8;
      si no: did = (s16)rec[0]; si did > 0x283 → did -= 0x284 @0x2e8d2-da;
      drawSimpleText(ITEM_DESC(0xf0974) + 0x99*did, x+0x14,
      y+sp20+0x14, 0xf0, 5, 0, color) @0x2e8dc-fc; sp28 = 2 @0x2e900.
  22. Epílogo @0x2e902-9b0: setItemInfoTotalLine(sp28) (bl 0x2d958);
      si sp28 > maxLines Y (*(u32*)0x1ea100 & 6) == 0 @0x2e90c-1a:
      startY = getDrawItemInfoStartY(); r7 = (maxLines - sp28)*0x14 + 0x3e;
      startY <= 0x3d → GRP_SetScale(-5); GRP_DrawSubImageEX(x+0x8c, y+0x3b,
      0x2e, 0x23, *(0x11c670+0x68), 0, 0, 1, 7, 1) @0x2e932-5a (flecha
      abajo); startY > r7 → GRP_SetScale(-5); GRP_DrawSubImageEX(x+0x8c,
      y+0x36+h-0x63, 0x2e, 0x23, *(0x11c670+0x6c), 0, 0, 7, 7, 1)
      @0x2e95e-90 (flecha arriba); GRP_SetScale(0) @0x2e994.
      GL_SetClip(0, 0, SCRWIDTH, SCRHEIGHT) @0x2e99a-aa; return.
- NOTA tabla T (*(0x797f0) = 0xdd19e): aquí se accede con stride 0x1a y
  campos +0 (s16 cat), +8 (s16 row de stats), +0xc (s16, ==3 especial),
  +0x18 (s16 nº líneas). contract_combate.md documenta 0x797f0 → 0xdd19e
  como ACTIVE_SKILL_DETAIL_DATA con stride 0xe — DISCREPANCIA de stride
  entre documentos; el acceso observado aquí (0x1a) es insn-verificado.
- NOTA strings: formatos en rodata 0x75ddb..0x75e92 ("+%d %s", "%s:%d %s %d",
  "%s:%d", "%s:%d - %d", "%s: %d", "%s %s %d", "%s + 1Lv", "%s +%d",
  "(%dPcs)%s +1Lv", "(%dPcs)%s +%d") y claves KEY_STR_28/105/106/107/108/
  109/110/194.

## 9. drawProcessItem(x /*r0*/, y /*r1*/) 0x39e24..0x39e25+2443 (ELF; dynsym 0x39e25 size 2444; Ghidra 0x49e24) — u267 (CERRADO trazado 1:1, sin port)

- Handler del popup de PROCESO de items (forja/mejora, fundir, gemas,
  cristal, usar). Conmuta por el id (s16) del struct de proceso.
- GOT base r5 = 0x89eb4 Ghidra (pool 0x40078 @0x3a11c, `add r5,pc`
  @0x39e38); slots usados (var = valor almacenado, convención Ghidra):
  procStructPtr 0x79734→0x10ea54, tmpBuffer 0x7922c→0x10675c,
  0x79854→0xb89ec, 0x79858→0xb89ac, ITEM_DATA 0x792e0→0xeeaf0,
  itemIconImg 0x792dc→0x11c5ec, 0x79838→0x106754, 0x79620→0xcb5de,
  0x796fc→0x10ea3d, 0x79618→0xcb600, 0x792f8→0x123b48 (count byte),
  0x792e8→0x123b4a (base ptr lista inv actual), 0x794a8→0x122e06,
  0x7961c→0x122e08, 0x79310→0x120644, 0x79314→0x120646,
  workRecPtr 0x79834→0x11cc42, 0x79760→0x10e9d0, 0x7985c→0x10e9cc,
  0x796f8→0x10ea40 (modo 1=equip 2=stash), 0x796e4→0x10ea92,
  0x795c0→0x11e872 (equip inv base), 0x7927c→0x110a20 (byte para
  saveData), unitIndex 0x79318→0x11181c, tabla T 0x795f0→0xe7bc2,
  inven_sel_rec_ptr 0x79624→0x10ea58, 0x796cc→0x10ea51,
  0x792e4→0x123b49, 0x7934c→0x10673c.
- Strings (direcciones ELF): "KEY_STR_206"@0x763c3 (id 0x8a),
  "KEY_STR_207"@0x763cf (0x84), "KEY_STR_208"@0x763db (0x83),
  "KEY_STR_1970"@0x763e7, "KEY_STR_1944"@0x763f4 (éxito fundir),
  "KEY_STR_1945"@0x76401 (fallo fundir), "KEY_STR_1947"@0x7640e (éxito
  mejora A), "KEY_STR_1912"@0x7641b, "KEY_STR_1949"@0x76428 (fallo
  mejora), "KEY_STR_1948"@0x76435 (éxito mejora B), "KEY_STR_1950"
  @0x76442, "KEY_STR_1951"@0x7644f. Literales r3 de setPopupInfo:
  0xfff9d7 (pass-through crudo). Tablas de tasa: TBL_UP_A @ELF 0x777fd
  (base 0x777dc+0x21, 14 s8: 3,4,5,8,11,17,23,29,35,50,55,60,75,100),
  TBL_UP_B @ELF 0x7780b (base+0x2f, 10 s8: 3,4,5,8,11,17,23,29,35,50).
- Estructura de proceso *(u32*)0x10ea54 → sp1c: +0 s16 id de proceso
  (0x2b usar, 0x83 ?, 0x84 mejorar, 0x8a fundir, 0x8b cristal, 0x8c
  engastar, 0x8d ?). workRec = *(u32*)0x11cc42 (workRecPtr): +0 s16 id,
  +4 u8 estado (0..3), +0xc u8 nivel de mejora, +0xe/+0x14/+0x16 u16
  stats de mejora, +0x12 s8 grade.
- Flujo insn-a-insn:
  1. @0x39e32: `drawBaseResultPopup(x, y, 0xb4, 0x53)` (bl 0x29b20;
     r2=0xb4, r3=0x53).
  2. @0x39e36-46: sp1c = *(u32*)0x10ea54; tmpBuffer = *(0x10675c) → r4;
     id = (s16)*sp1c. Switch id:
     - 0x8a → strcpy(tmpBuffer, "KEY_STR_206") @0x39e62;
     - 0x84 → strcpy(tmpBuffer, "KEY_STR_207") @0x39e68;
     - 0x83 → strcpy(tmpBuffer, "KEY_STR_208") @0x39e74;
     - 0x8d → strcpy(tmpBuffer, *(char**)0xb89ec) @0x39e7a;
     - 0x2b → strcpy(tmpBuffer, *(char**)0xb89ac) @0x39e80;
     - otros → sin título.
  3. @0x39e8a-a4: GRP_SetColor(0x97745b); GRP_FillBox(x+0x3e, y+0x20,
     0x14, 0x14, 0, 1).
  4. @0x39ea8-f0 (icono aleatorio): idx = (s16)getRandom(0x364);
     GRP_DrawSubImage(x+0x41, y+0x23, 0x12, 0x12, sp0=*(u32*)(itemIconImg
     + 4*(s8)ITEM_DATA[9*idx+8]), sp4=0x12*(s8)ITEM_DATA[9*idx+3],
     sp8..0x10=0).
  5. @0x39ef4-f0a: GRP_SetColor(0xadd2ed); GL_DrawString(tmpBuffer,
     x+0x5a, y+9, 1).
  6. @0x39f0a-46 (gage animado): r6 = *(u32*)0x106754; g =
     __aeabi_idiv(0x6f*(s8)*r6, 0x14); drawGage(x+0x1f, y+0x3a, 0x73, g)
     (bl 0x39d50); (*r6)++ (u8); si (s8)*r6 <= 0x14 → return
     (sub_3a760 = `add sp,#0x2c; pop {r4-r7,pc}`); si no setPopupType(0)
     @0x29e14.
  7. Dispatch @0x39f4a-7c (id re-leído de sp1c): 0x84→0x3a32e (mejora);
     0x2b→sub_3a722 (usar, luego epílogo); 0x83→0x3a636; 0x8b→0x3a08c
     (cristal); 0x8c→0x39f7e (engastar); 0x8a→0x3a1ce (fundir); resto→
     return.
  8. CASO 0x8c engastar @0x39f7e-a8a: r2 = *(u32*)0xcb5de; r6 = *(u32*)
     0x10ea3d; resetMyMoney((s8)r2[(s8)*r6], 1) (bl 0x60e54; r0=valor,
     r1=1 — firma insn: resetMyMoney(r0,r1)). sp1c=r6; sp18=r7=*(u32*)
     0xcb600. Loop r4=0..2 (@0x39f9c): rec = 0xcb600 + 0xe*(s8)*sp1c
     (record 0xe del slot seleccionado); par según r4: r4=0 → (rec[2],
     rec[4]); r4=1 → (rec[6], rec[8]); r4=2 → (rec[0xa], rec[0xc])
     (u16). r6id = (s16)par0; sp20 = (s16)par1; si r6id < 0 → siguiente.
     t = getItemInvenType(r6id) (bl 0x62930): t==0 → r1 = *(u8*)0x123b48,
     inv = *(u32*)0x123b4a; t==1 → r1 = *(u8*)0x122e06, inv = *(u32*)
     0x122e08; t==2 → r1 = *(u8*)0x120644, inv = *(u32*)0x120646; otro →
     r1=0, inv=0. idx = itemUseFirstIdx(inv, r1, r6id) (bl 0x65344);
     rec2 = inv + 0x6a*idx; rec2[2] (u16 count) -= sp20 (u16 wrap);
     si (s16)rec2[2] <= 0 → removeCopyItem(r6id) (bl 0x62d60).
     Tras el loop @0x3a038-68: rec = 0xcb600 + 0xe*(s8)*sp1c; id2 =
     (s16)rec[0]; si ITEM_DATA[9*id2+1] (byte 1) == 0 → n =
     (getRandom(0x64) > 0x59) ? 2 : 1 (movs r2,#2; si rnd<=0x59 → r2=1);
     si no n = 2 (r2 intacto del bne). putItemToInven(id2, 1, n)
     (bl 0x65178). setPopupInfo(0, -1, "KEY_STR_1970", 0xfff9d7, 1)
     @0x3a070-82 (sp0=-1, sp4=1, r3=0xfff9d7 literal). checkCraftAlchemy()
     (bl 0x283b0). → return.
  9. CASO 0x8b cristal @0x3a08c-cc: sp1c = *(u32*)0x10ea3d; sp18 =
     *(u32*)0xcb600. Loop r4=0..2 igual al caso 0x8c (pares rec[2/4],
     rec[6/8], rec[0xa/0xc] de 0xcb600+0xe*(s8)*sp1c); r6id = (s16)par0,
     sp20 = (s16)par1; si r6id >= 0 (@0x3a0d4-3a186): loop r7 (u16)
     0..sp20-1 @0x3a0da-186: idx = itemUseFirstIdx(*(u32*)0x120646,
     (s8)*(u32... ldrsb r1,[r3] con r3=*(u32*)0x120644 — r1=(s8)*0x120644,
     r6id) → rec2 = 0x120646-deref + 0x6a*idx; rec2[2] -= 1 (u16 wrap);
     si <= 0 → removeCopyItem(r6id). Si r6id < 0 → siguiente r4.
     Tras loop @0x3a19c-c4: id2 = (s16)*(0xcb600 + 0xe*(s8)*sp1c);
     putItemToInven(id2, 1, 0); setPopupInfo(0, -1, "KEY_STR_1970",
     0xfff9d7, 1); checkCraftCrystal() (bl 0x2834c). → return.
  10. CASO 0x8a fundir @0x3a1ce-32c: r6 = *(u32*)0x10e9cc; id = (s16)*r6;
      resultId = getMeltingResutItemId(id) (bl 0x65d04) → sp20. r7 =
      *(u32*)0x10e9d0; inv = *(u32*)0x123b4a (sp18); targetId = (s16)
      *(inv + 0x6a*(s8)*r7); rate = getMeltingResultRate(id, targetId)
      (bl 0x65bf8) → sp24. *(s16*)0x10e9cc = 0 (limpia selección);
      removeCopyItem(targetId); removeItemFromInven(id, 1) (bl 0x6301c).
      n1 = (s16)*(inv + 0x6a*(s8)*r7 + 0x10)/0x1e + 1 (__aeabi_idiv);
      n2 = rate/0x14; r3 = (u8)(n1+n2); si r3 == 1 → r3 = 2; r6b = (s8)r3.
      r7b = (u8)((r6b>=0 ? r6b : r6b-1... insn: lsrs r0,r6,#0x1f; adds
      r0,r0,r6; asrs #1) = r6b/2 redondeo a +inf, byte). getRandom(0x364)
      → r0; r6c = r6b & 0x80000001 (literal @0x3a4e4); si negativo →
      fixup (r6 = ((r6-1) | -2) + 1); r7c = r7b + r6c + rnd (byte).
      - Éxito @0x3a286-2ce: si r7c == 0 → getRandom(0x64): si > 0x32 →
        r7 = 1, si no → fallo (0x3a2de). Si (s8)r7 > 0: n = (s8)r7;
        putItemToInven(resultId, n, 0); t1 = getLocalizedString(
        "KEY_STR_1944"); t2 = getLocalizedString(ITEM_NAME + 0x2d*
        resultId) (ITEM_NAME = *(0x792fc), stride 0x2d); sprintf(
        tmpBuffer, t1, t2) (blx 0x1ad34); setPopupInfo(0, -1, tmpBuffer,
        0xfff9d7, 1).
      - Fallo @0x3a2de: setPopupInfo(0, -1, "KEY_STR_1945", 0xfff9d7, 1).
      @0x3a2f2-fe: saveData((s8)*(u32*)0x110a20); saveList() (bl 0x494b4);
      *(u8*)0x10e9d0 = 0xff; si searchItemFromInven((s16)*(u32*)0x10e9cc)
      == 0 (bl 0x6295c) → setGamePlayStatus(4) (bl 0x22850);
      changeInGameMenu(2, 1) (bl 0x2cbb0). play(0x1c, 0) (bl 0x58a20).
      → return.
  11. CASO 0x84 mejorar @0x3a32e-634: r6 = *(u32*)0x11cc42 (workRec);
      lvl = (s8)workRec[0xc]; tasa: lvl<=3 → 0x64; 3<lvl<=0xb →
      (u8)(247*lvl + 127) (insn: ((lvl*31)<<3) - lvl + 0x7f, truncado
      u8); 0xb<lvl<=0xd → 0x19; lvl>0xd → 0xa. grade = ITEM_DATA[9*(s16)
      *sp1c... insn: r3 = (s16)*r6? no — @0x3a35a-6a: r3 = ITEM_DATA +
      9*(s16)*r6?? lectura: ldrsh r3,[r6] (id de workRec) → r3 =
      ITEM_DATA + 9*id; grade = (u8)ITEM_DATA[9*id] (byte 0). invbase =
      *(u32*)0x123b4a (r7); sp18 = tasa; sp20 = *(u32*)0x10e9d0.
      - grade <= 8 (rama A) @0x3a37e: si getRandom(0x64) > tasa → FALLO A
        @0x3a3e2: targetId = (s16)*(invbase + 0x6a*(s8)*sp20); si
        targetId == 0x31c (796) → sin downgrade; lvl2 = (s8)workRec[0xc];
        si lvl2 <= 5 → sin downgrade; s14 = (u16)workRec[0xe]; s14h =
        (u16)workRec[0x14] → r4; s16v = (u16)workRec[0x16] → sp24.
        Si lvl2 <= 0xa: d = (u16)(s8)TBL_UP_B[lvl2-2] (base ELF 0x7780b);
        workRec[0xc] = lvl2-1; workRec[0xe] -= d; workRec[0x14] -= d;
        workRec[0x16] = sp24 - d. Si lvl2 > 0xa (@0x3a43a): workRec[0xc]
        = 0; workRec[0x14] = (u16)workRec[0x14] - s14; workRec[0x16] =
        sp24 - s14; workRec[0xe] = 0. Popup fallo: setPopupInfo(0, -1,
        "KEY_STR_1949", 0xfff9d7, 1) @0x3a44a/3a52a.
        ÉXITO A @0x3a388: workRec[0xc] = (u8)(lvl+1); d = (lvl2-2 <= 0xd)
        ? (u16)(s8)TBL_UP_A[lvl2-2] : 0 (base ELF 0x777fd, 14 entradas,
        lvl2 = nuevo nivel); workRec[0xe] += d; workRec[0x14] += d;
        workRec[0x16] += d; name = getLocalizedString("KEY_STR_1947");
        sprintf(tmpBuffer, name, (s16)d); setPopupInfo(0, -1, tmpBuffer,
        0xfff9d7, 2) @0x3a3d6-98e.
      - grade > 8 (rama B) @0x3a456: si getRandom(0x64) > tasa → FALLO B
        @0x3a49a: targetId == 0x31c → sin downgrade; lvl2 <= 5 → sin
        downgrade; s14 = (u16)workRec[0xe]; s14h = (u16)workRec[0x14];
        si lvl2 > 0xa (@0x3a520): workRec[0xc] = 0; workRec[0x14] =
        s14h - s14; workRec[0xe] = 0 (NO toca 0x16 — diferencia con rama
        A); si no: workRec[0xc] = lvl2-1; workRec[0xe] -= 2;
        workRec[0x14] -= 2. Popup fallo ídem.
        ÉXITO B @0x3a460: workRec[0xc]++; workRec[0xe] += 2;
        workRec[0x14] += 2; name = getLocalizedString("KEY_STR_1948");
        sprintf(tmpBuffer, name, 2); setPopupInfo(0, -1, tmpBuffer,
        0xfff9d7, 2) @0x3a484-8e.
      - Común @0x3a542-66: invbase = *(u32*)0x123b4a; idx = *(u8*)0x10e9d0;
        rec = invbase + 0x6a*idx; rec[2] (u16) -= 1; si <= 0 →
        removeCopyItem((s16)*rec).
      - Reparto @0x3a568-614: modo = *(u8*)0x10ea40 (r3 = *(u32*)0x10ea40,
        ldrb r2,[r3]): modo == 1 → equip: r7 = *(u32*)0x10ea92; e =
        *(u32*)0x11e872 + 0x6a*(s8)*r7; setItem(e, (s16)workRec[0],
        (s8)workRec[0x12]) (bl 0x64230); memcpy(e, workRec, 0x6a)
        (blx 0x1ad04); saveData((s8)*0x110a20); saveList(); → 0x3a616.
        modo == 2 → stash/inven: idx2 = searchEmptyIdx(invbase, (s8)
        *(u8*)0x123b48) (bl 0x627ae, r0=invbase=*(u32*)0x123b4a); r4 =
        invbase + 0x6a*idx2; setItem(r4, (s16)workRec[0], (s8)workRec[0x12]);
        memcpy(r4, workRec, 0x6a); (*(u8*)0x123b49)++; saveData((s8)
        *0x110a20); saveList(); *(s16*)(invbase + 0x6a*idx2) = -1
        (@0x3a612 strh r1,[r7,r0], r1=-1 — INSNS verbatim; interpretación
        dudosa: escribe -1 sobre el id recién copiado, anotado tal cual,
        sin inferir); *(u8*)0x123b49 = count-1 (insns @0x3a608-14:
        ldrb r3,[r4]; r3 += -1; strh -1,[r7,r0]; strb r3,[r4]).
      - Epílogo común @0x3a616-34: sub_5d174(*(u32*)0x11181c) (bl 0x5d174
        — sin nombre en dynsym; cf. resetMyStat del epílogo u265 §13.1);
        *(s16*)0x10ea54 = 0; *(u8*)0x10ea3d = 0; *(u8*)0x10e9d0 = 0xff;
        → return.
  12. CASO 0x83 @0x3a636-720: *(s16*)0x10ea54 = 0; rnd = getRandom(0x64);
      invbase = *(u32*)0x123b4a; idx = (s8)*(u32*)0x10e9d0; rec = invbase
      + 0x6a*idx; st = (u8)rec[4]: st==0 → (rnd<=0x32 → 1; 0x33..0x5f → 2;
      resto → 3); st==1 → (rnd<=0x46 → 2; resto → 3); st==2 → 3 (y otros
      → 3). rec[4] = nuevo estado. Luego cap: T = *(u32*)0xe7bc2 (tabla
      stride 0x1a); max = (s16)T[0x1a*id + 0x18] (id = (s16)*rec); si
      id > max → rec[4] = (u16)T[0x1a*id + 0x18]. sp1c = rec.
      @0x3a6b6-d6: r6st = (u8)rec[4]; r3 = *(u32*)0x10ea58; idSel = (s16)
      *r3; removeItemFromInvenUseIdx(idSel, 1, (s8)*(u32*)0x10e9d0)
      (bl 0x62f88); saveData((s8)*0x110a20); saveList();
      setGamePlayStatus(4); changeInGameMenu(2, 1); name =
      getLocalizedString("KEY_STR_1950"); sprintf(tmpBuffer, name, (s8)
      r6st); setPopupInfo(0, -1, tmpBuffer, 0xfff9d7, 2) @0x3a708-1c.
      → return.
  13. sub_3a722 (caso 0x2b usar) @0x3a722-5e: id = (s16)*(*(u32*)0x10ea58);
      useItem(id, *(u32*)0x11181c, -1) (bl 0x63150); *(s16*)0x10ea54 =
      0x2c; saveData((s8)*0x110a20); saveList(); si *(u8*)0x10673c != 0 →
      sortInventory(0) (bl 0x629d8).
  14. Epílogo global sub_3a760 @0x3a760-2: `add sp,#0x2c; pop {r4-r7,pc}`
      (return puro — todas las llamadas bl 0x3a760 son returns).
- NOTAS: (a) los casos 0x8c/0x8b leen records de 0xe bytes del array
  base 0xcb600 indexado por (s8)*(u32*)0x10ea3d — layout u16 pairs
  (id,count)x3; (b) 0x31c (796) es un id centinela que bloquea el
  downgrade en mejora; (c) las tablas TBL_UP_A/B están en rodata ELF
  0x777fd/0x7780b (valores anotados arriba); (d) llamada al caso 0x2b:
  tras bl sub_3a722 el binario compara r3 (#id) otra vez — r3 se asume
  preservado por el callee (compilado mismo TU); (e) los literales r3 =
  0xfff9d7 pasados crudos a setPopupInfo se anotan tal cual.
