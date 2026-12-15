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
