# Fase 0 — Matriz DELTA post-auditoria ALFA: INVENTARIO (16) + ITEMS (6) [INSUMO]

Fase 0 (metodologia del admin 2026-12-12), funciones reclasificadas
PORTADA -> FALTANTE por la auditoria sin-golden de ALFA (u61/u62) y
corroboradas por BRAVO (canal #170). Formato y metodo identicos a las
matrices previas. Cierra el delta de INVENTARIO/EQUIPO e ITEMS del
carril BRAVO.

- Fecha: 2026-12-13 · Rama `agent/bravo` · Autor: BRAVO
- Origen: diff fila a fila `ia-read/SUBSISTEMAS.md` (rama alfa,
  479 FALTANTE) contra las matrices BRAVO (docs/fase0_INDEX.md).
- Verificacion: `python3 tools/fase0_verify.py <22 nombres>`
  (22/22 OK), contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (22/22 verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| addGem | 0x49cd0 | 0x1c | 12 | setter/global |
| checkEquipGroupTypeItem | 0x5d0c0 | 0x54 | 40 | logica/equipo |
| checkLefthandEquipGroupTypeItem | 0x5d144 | 0x30 | 24 | logica/equipo |
| checkRighthandEquipGroupTypeItem | 0x5d114 | 0x30 | 24 | logica/equipo |
| checkFullStashInven | 0x65644 | 0xc4 | 85 | logica/inventario |
| equipSetItemTypeCount | 0x65d30 | 0x74 | 55 | logica/sets |
| equiplimitvalue | 0x66afc | 0x5c | 43 | logica/limites |
| getEquipGroupItemId | 0x64cec | 0xb0 | 83 | loot/db |
| getEquipItemWithEnemyLevel | 0x64a34 | 0x2b8 | 338 | loot/db |
| getEquipPosY | 0x30eb4 | 0x24 | 17 | layout/jt |
| getInvenCooltimeCounter | 0x4f214 | 0x10 | 8 | getter/global |
| inGameMenuEquipItemKey | 0x3571c | 0x208 | 243 | input/menu |
| inGameMenuItemInvenKey | 0x3543c | 0x2e0 | 328 | input/menu |
| inGameMenuItemInvenTouch | 0x35d14 | 0x320 | 345 | input/menu |
| inGameMenuStashTouch | 0x3c808 | 0x564 | 374 | input/menu |
| searchItemFromStash | 0x65708 | 0x48 | 36 | logica/inventario |
| checkCardItem | 0x64a20 | 0x14 | 10 | logica/items |
| getFoodGroupItemId | 0x63a44 | 0xf8 | 121 | loot/db |
| getSetItemTypeId | 0x639f0 | 0x54 | 42 | logica/sets |
| isCardAll | 0x64fdc | 0x28 | 20 | logica/items |
| searchItemIdx | 0x62784 | 0x2a | 21 | logica/inventario |
| setItemInfoTotalLine | 0x2d958 | 0x10 | 8 | setter/global |

## 2. Logica por funcion (contraste 1:1 con pdc)

### INVENTARIO / EQUIPO (16)

#### addGem @ELF 0x49cd0 (12 insns)
`*global += param_1;` con cap duro: si `> 1000` -> `= 1000`.
Contador global de gemas (pool literal, sin bl).

#### checkEquipGroupTypeItem @ELF 0x5d0c0 (40 insns)
`(tipo)` -> busca el tipo en los 2 slots de mano del heroe:
- id derecha = `*(short*)(heroe + 0x13e)`, id izquierda =
  `*(short*)(heroe + 0x1a8)`; si `id < 0` -> slot vacio.
- Por cada id valido: `DB[id*9 + 0] == tipo` (stride 9 de la DB de
  items, byte 0 = tipo de equip). Retorna true si ALGUNA mano
  equipa un item de ese tipo.

#### checkRighthandEquipGroupTypeItem @ELF 0x5d114 (24 insns)
Idem pero SOLO slot derecho (`heroe + 0x13e`). Sin bl.

#### checkLefthandEquipGroupTypeItem @ELF 0x5d144 (24 insns)
Idem pero SOLO slot izquierdo (`heroe + 0x1a8`). Sin bl.

#### checkFullStashInven @ELF 0x65644 (85 insns)
`(id_item, cantidad)` -> ¿cabe en el inventario? Dos ramas:
- Si `DB[id*9 + 5] == 0` (item NO apilable): cuenta ocupacion con
  `searchItemFromInven()` + `getItemTotalCount(...)`; division
  `__divsi3(cantidad, stack)` + `__aeabi_idivmod` para redondear
  hacia arriba (resto != 0 -> cociente + 1). Si
  `ocupado + paquetes <= capacidad` -> 2 (cabe), sino 3 (no cabe).
- Si `DB[id*9 + 5] != 0` (apilable): solo compara
  `usado <= capacidad` -> 2 o 3.

#### equipSetItemTypeCount @ELF 0x65d30 (55 insns)
`(id_set)` -> cuenta piezas del set equipadas: recorre el registro
de equipo (8 slots, stride 0x6a, base + 0x350): por slot, si
`DB[+1] == 3` (item de set, leido como short[9] del slot) y
`getSetItemTypeId(id) == id_set` -> contador++. Despues, slot
extra: si `id_del_slot_8 == id_righthand (+0x13e)` y
`getSetItemTypeId(id) == id_set` y `DB[+1] == 3` -> contador-- (no
duplicar la pieza equipada). bl: getSetItemTypeId.

#### equiplimitvalue @ELF 0x66afc (43 insns)
`(idx, nivel)` -> valor limite de un equip segun nivel:
- `nivel < 0` -> 0.
- `nivel < 100` -> `*(short*)(tabla + idx*0x1a + 2)` (tabla de
  limites stride 0x1a = 26, campo +2).
- `nivel >= 100` -> fórmula por tipo (`tipo = DB[idx*9 + 0]`):
  - tipo == 9 (especial): `v = (nivel-1)*4; v = __divsi3(v,3);
    return __divsi3(v+10,3) + 1;`
  - resto: `return __divsi3((nivel-1)*4, 3) + 10;`
  Usa `__divsi3` (helper libgcc) en ambas ramas.

#### getEquipGroupItemId @ELF 0x64cec (83 insns)
`(grupo, tipo)` -> elige un equip aleatorio del grupo/tipo dado:
- Pasada 1: recorre la DB (stride 9, 0x364 = 868 entries) contando
  los que cumplen `checkEquipItem(DB[i+0]) != 0 && DB[i+1] == grupo
  && DB[i+2] == tipo`.
- Si hay 0 -> retorna default (literal global DAT).
- Pasada 2: `pick = getRandom(cuenta) + 1`, re-escanea con la MISMA
  condicion y retorna el id del pick-esimo. bl: checkEquipItem,
  getRandom.

#### getEquipItemWithEnemyLevel @ELF 0x64a34 (338 insns)
`(nivel_enemigo, tipo_equip)` -> elige un equip aleatorio cuyo rango
de nivel contenga al enemigo. La funcion mas grande del delta:
- Rango base por `nivel / 10` (via `__divsi3(nivel, 10)`):
  - 0 (nv 0-9): min = nv-2, max = nv+3.
  - 1 (nv 10-19): min = nv-2, max = nv+4.
  - >=2: `d = nivel/40` (via `__divsi3(nivel, -40)` truncada,
    equivalente a `-nivel/40` signado; para nv>=40 d = nv/40):
    min = nv - 1 - d, max = nv + 1 + nv/8 (shift aritmetico >>3).
- Caso nv 100-109 (`(nv-100) & 0xffff < 10`): min = nv - 100,
  max = nv + 1 + nv/8.
- Clamp: si max > 99 -> max -= 100 (wrap de rango); si min < 0 ->
  min = 0; si max < min -> min = 1, max = 100.
- Caso especial `tipo_equip == 3` (accesorio?): min = nv - 0x16
  (22), max = nv + 0xd (13); luego si max < 1 -> min=1; si
  `max >= 0x65` -> min = nv - 0x7a (122), max = nv - 0x57 (87);
  sino min = 1, max = 100.
- Filtro de familia: `r = getRandom(100)`; `quiero_arma = (r < 40)`
  (0x28); en el scan compara `getWeaponItemType(idx) == quiero_arma`.
- Filtro de grupo: `grupo = (tipo_equip > 1) ? tipo_equip : 0`.
- Pasada 1: cuenta en la DB (stride 9, 0x364 entries) los que
  cumplen `checkEquipItem(id) && DB[+1] == grupo && DB[+2] != -1 &&
  getWeaponItemType(idx) == familia && (min <= nivel_item <= max ||
  min2 <= nivel_item <= max2)`, donde nivel_item viene de una
  TABLA PARALELA stride 0xd (13 shorts = 26 B) leida en lockstep
  con la DB (campo +0).
- Pasada 2: `pick = getRandom(cuenta) + 1` y segunda pasada con la
  misma condicion; retorna el indice del pick-esimo; sin matches ->
  default (literal global DAT). bl: getRandom, checkEquipItem,
  getWeaponItemType.

#### getEquipPosY @ELF 0x30eb4 (17 insns) — JT CASE_UQI RECUPERADA
`(param_1, param_2, caso)` -> Y de layout del equip segun caso.
Ghidra la descarto (`case_uqi` no recuperada). ASM:
- Gate: `cmp r2,#3; bhi default` (default -> return 0, r0=0 desde
  el prologo).
- `bl 0x6e990` (__gnu_thumb1_case_uqi) en 0x30ec0; lr tras bl =
  0x30ec5 (con bit Thumb); **base = lr & ~1 = 0x30ec4; tabla u8 en
  [base + idx] = {02,04,07,07}; target = (lr + entry*2) & ~1 =
  base + entry*2** (verificado byte a byte: 02 04 07 07 en
  0x30ec4).
- Casos: **0** -> 0x30ec8: `return param_1 - 7`; **1** ->
  0x30ecc: `return param_1 + param_2 + 7`; **2 y 3** -> 0x30ed2:
  `return param_1 + (param_2 >> 1)` (asrs, shift aritmetico).

#### getInvenCooltimeCounter @ELF 0x4f214 (8 insns)
Getter puro: retorna `*global` (contador de cooltime del inventario). Sin bl.

#### inGameMenuEquipItemKey @ELF 0x3571c (243 insns) — 2 JT CASE_UQI RECUPERADAS
Input de teclado del menu de equipo. Gate inicial: estado de
`buttonInfoWindow` (si 1 -> `buttonInfoWindowKey()` y return; si
2/0 sigue; otro -> return) + flag de menu abierto.
- key 0x23 (abajo): `cursor = cursor < 2 ? cursor+1 : 0` (pdc:
  si era 2 -> 0, sino +1).
- key 0x34 (arriba): simetrico con tabla de anillo (ver jt B).
- key -1 / 0x36 (LAB 0x45850): mover cursor por el anillo de 8
  slots usando bitmask `1 << cursor` contra 0xe0 / 0x18 / 0x7
  (3 zonas: 5-7, 3-4, 0-2).
- key -2 / 0x38 (LAB 0x457d2): **JT case_uqi @0x457e2** (ver
  abajo): despacho por cursor 0..7.
- key -1 / 0x32 (LAB 0x457a6): **JT case_uqi @0x457b6** (ver
  abajo).
- key -0x10 / 0x30: `changeInGameMenu(0x1c,0,...)` + `play(0x1c)`
  (salir al menu padre).
- key -5 / 0x35 (LAB 0x45896): abrir info del item equipado:
  si `registro[cursor*0x6a] < 0` (slot vacio) ->
  `getItemList()` + `setPopupType(0xb)`; sino
  `setButtonInfoIndex(0); setDrawItemInfoStartY(0x3e)` y guarda
  puntero `registro + cursor*0x6a` (stride de registro 0x6a) +
  estado info = 1; `play(0x1b)`.
- **JT case_uqi #1 (key -1, bl 0x6e990 @0x357b6, base lr =
  0x357ba, tabla u8 @0x357ba = {04,04,04,06,08,08,0a,06},
  target = base + entry*2)**: movimientos del cursor (8 slots):
  0->5, 1->6, 2->7, 3->0 (subs 3), 4->2 (subs 2), 5->3 (subs 2),
  6->1 (literal), 7->4 (subs 3). Cuerpos: 0x357c2 (+5),
  0x357c6 (-3), 0x357ca (-2), 0x357ce (=1).
- **JT case_uqi #2 (key -2, bl 0x6e990 @0x357e2, base lr =
  0x357e6, tabla u8 @0x357e6 = {06,0a,08,08,06,04,04,04})**:
  movimientos inversos: 0->3 (+3), 1->6 (literal), 2->4 (+2),
  3->5 (+2), 4->7 (+3), 5->0 (-5), 6->1 (-5), 7->2 (-5).
  Cuerpos: 0x357ee (-5), 0x357f2 (+3), 0x357f6 (+2), 0x357fa (=6).
  bl: buttonInfoWindowKey, case_uqi x2, getItemList, setPopupType,
  setButtonInfoIndex, setDrawItemInfoStartY, changeInGameMenu, play.

#### inGameMenuItemInvenKey @ELF 0x3543c (328 insns)
Input de teclado del menu de inventario (SIN jumptables, todo if/else).
- Seleccion de pestana (var global 0/1/2) -> base de lista distinta
  (3 punteros); con pestana 2/1/0 usa offset/4 (>>2) para
  paginacion. `uVar5` = items por pestana (limite de cursor).
- Estado 1 -> `buttonInfoWindowKey()`.
- key 0x2a: pagina -16 (si cursor >= 0x10, cursor -= 0x10).
- key 0x23: pagina +16 (si cursor < paginas*16 - 16... pdc: si
  `cursor < (limite>>2 << 0x16 >> 0x16?) - 0x10` -> +0x10; el
  limite viene del tamaño de pestana).
- key 0x38: cursor +1 (si < limite-1). key 0x36: cursor -1 (si > 0).
- key -1: cursor +4 (con gate); key -2: cursor -4 (si cursor > 3).
- key 0x33: cicla pestana 0->1->2->0 y resetea cursor a 0.
- key 0x31: `sortAllItemInven()`.
- key -0x10 / 0x30: `changeInGameMenu(0x1c,...)` + `play(0x1c)`.
- key -5 / 0x35: abrir info: guarda cursor en 2 globals; si
  `registro[cursor*0x6a] < 0` -> return (slot vacio); sino
  estado=1, `setButtonInfoIndex(0)`, `setDrawItemInfoStartY(0x3e)`
  y guarda `registro + cursor*0x6a`.
- Al final comun: `*slot_sel = (char)(limit & mascara)` y guarda.
  bl: buttonInfoWindowKey, setButtonInfoIndex,
  setDrawItemInfoStartY, changeInGameMenu, play, sortAllItemInven.

#### inGameMenuItemInvenTouch @ELF 0x35d14 (345 insns)
Touch del menu de inventario (SIN jumptables):
- `getTouchEvent()` + gate pestana (0/1/2 -> lista distinta).
- `readyTouchPress()` != 0 -> return (touch en transicion).
- 3 rects de pestanas: `closePointToRect(x, y, 0x72 + i*0x2d, 0x1b,
  0x28, 0x28)` (x = 114, 157, 200; ancho/alto 40x40) -> cambia
  pestana, resetea cursor, y si el item bajo cursor es valido
  (`>= 0`) abre info (estado=1, setButtonInfoIndex(0),
  setDrawItemInfoStartY2(0x3e), ptr = lista + cursor*0x35).
- Rect ordenar: (10, 0x1b, 40, 40) -> `sortAllItemInven(0)`.
- Grid 4x4 de slots: 16 rects `((i&3)*0x32 + 0x21, (i>>2)*0x28 +
  0x65, 0x23, 0x23)` -> selecciona slot i (guarda i en global),
  cursor = i + (cursor>>4)*16 (pagina), y si pestana activa y item
  valido -> abre info (estado=1...).
- Scroll arriba/abajo: rects (0xb, y-0x14, 40, 40) y (0xd1, y-0x14,
  40, 40) con `y = isPad() ? pantalla+0x78 : 0x11a`; mueven pagina
  -16 / +16 del cursor y re-abren info si el item es valido.
- Boton cerrar: rect (x_menu-0x24, (alto - ancho/2) + 4, 0x1f,
  0x1f) -> `setGamePlayStatus(4)` + `changeInGameMenu(0x1c)` +
  `play(0x1b)`.
- Si info abierta y item valido: `buttonInfoWindowTouch2(x+10,
  0x1e)`. bl: getTouchEvent, readyTouchPress, closePointToRect,
  setButtonInfoIndex, setDrawItemInfoStartY2, sortAllItemInven,
  isPad, setGamePlayStatus, changeInGameMenu, play,
  buttonInfoWindowTouch2.

#### inGameMenuStashTouch @ELF 0x3c808 (374 insns)
Touch del almacen (stash). El mas grande del delta (0x564 B).
- `getTouchEvent()` + gate pestana -> lista (0/1/2).
- `readyTouchPress()` gate.
- 2 tabs de origen (inventario vs stash) con rects relativos a
  `x_menu`: `(x-0x55, 0, 0x50, 0x1e)` -> modo 0 (inventario);
  `(x+5, 0, 0x50, 0x1e)` -> modo 2 (stash); resetean cursores y
  abren info con la lista correspondiente.
- Modo 0 (stash activo): 3 pestanas (0x72 + i*0x2d, 0x1b, 40, 40)
  -> seleccion de pestana y apertura de info (ptr = lista +
  cursor*0x35 — stride de STASH 0x35 shorts = 0x6a B, igual que el
  registro); grid 4x4 de 16 slots con stride de cursor de pagina
  0x10; ordenar: `sortAllItemInven(1)` (modo 1 = stash).
- Modo 2 (inventario activo): grid 4x4 de 16 slots del inventario
  (ptr = registro + cursor*0x6a implicito via lista inv).
- Scroll arriba/abajo (0xb / 0xd1, y-0x14, 40, 40) con isPad gate.
- Boton cerrar: rect (x_menu-0x28, 0, 40, 40) ->
  `setGamePlayStatus(2)` + `play(0x1b)` + flag global = 2.
- Move entre stash e inventario: si info abierta y slot origen
  valido (`registro[id*0x6a] >= 0` en modo 2 o `lista[id*0x35] >= 0`
  en modo 0) -> continua el traspaso (parte final no descompilada
  limpiamente por Ghidra: rama con `iVar11 = *piVar9`). bl:
  getTouchEvent, readyTouchPress, closePointToRect,
  setButtonInfoIndex, setDrawItemInfoStartY2, sortAllItemInven,
  isPad.

#### searchItemFromStash @ELF 0x65708 (36 insns)
`(id)` -> puntero al slot del stash con ese id, o NULL: scan de
shorts con stride 0x35 (0x6a bytes = registro) hasta el contador
global de stash (`*(char*)global <= idx` -> NULL); retorna
`base + idx*0x35` (en shorts). Sin bl.

### ITEMS (6)

#### checkCardItem @ELF 0x64a20 (10 insns)
`(id)` -> `(u8)(id - 0x11) < 2`: ids de carta 0x11 y 0x12. Sin bl.

#### getFoodGroupItemId @ELF 0x63a44 (121 insns)
Elige una comida aleatoria compatible con el nivel del heroe:
- Lee el nivel/heroe: `*(u16*)(tabla + heroe*0x24 + 0xc)`.
- Pasada 1: recorre la DB (stride 9, 0x364) contando los que
  cumplen `DB[i+0] == 0x12` (tag comida) Y banda de hp:
  - nivel 1-15 (`(nv-1) < 0xf`): paridad `nv & 1` decide comparar
    `DB[i+2] == nv` (impar) o `DB[i+2] == nv-1` (par).
  - nivel < 0 -> break (sin match).
  - resto: `DB[i+2] == -1` (comida generica).
- Si hay matches: `pick = getRandom(cuenta) + 1`; pasada 2 con tag
  `0x19` (variante) y la MISMA banda; retorna el id del pick-esimo.
- Sin matches -> default (literal global DAT). bl: getRandom.

#### getSetItemTypeId @ELF 0x639f0 (42 insns)
`(id)` -> tipo de set (0-based) o -1/0:
- Si `DB[id*9 + 1] != 3` -> 0 (no es set... pdc inicializa cVar2=-1
  pero el return default es 0).
- Si es set: recorre tabla de rangos (stride 4: u16 inicio +
  u16 conteo, 29 rangos hasta 0x74 = 116 B); si
  `inicio <= id < inicio + conteo` -> indice del rango; si ninguno
  -> 0. Sin bl.

#### isCardAll @ELF 0x64fdc (20 insns)
Recorre el inventario completo (stride 0x6a, 0x27c0 = 10176 B =
150 slots) y retorna 0 si ALGUN slot tiene id (short en +0) < 0;
1 si todos validos. Sin bl. (150 slots x 0x6a = 0x27c0 exacto.)

#### searchItemIdx @ELF 0x62784 (21 insns)
`(lista, count, id)` -> indice del primer slot con ese id (-1 si
no esta): scan de shorts con stride 0x35. Sin bl.

#### setItemInfoTotalLine @ELF 0x2d958 (8 insns)
Setter puro: `*global = param_1` (lineas totales de la ventana de
info de item). Sin bl.

## 3. Quirks y decisiones

- **Stride de inventario/stash = 0x35 shorts = 0x6a bytes**: los
  scans (`searchItemIdx`, `searchItemFromStash`,
  `equipSetItemTypeCount`, `isCardAll`) avanzan en SHORTS (+0x35)
  sobre la misma memoria que los accesos por byte (+0x6a). El
  registro de items/equipo es la MISMA estructura (u44: stride
  0x6a). isCardAll confirma capacidad: 0x27c0 / 0x6a = 150 slots.
- **DB de items stride 9** (ya conocida, u44): byte +0 = tipo,
  +1 = grupo/flag (3 = set), +2 = sub-tipo/nivel, +5 = flag
  apilable. 868 entries (0x364).
- **checkFullStashInven retorna 2/3** (no bool): 2 = cabe,
  3 = no cabe; 2/3 son codigos de la maquina de estados del menu.
- **equiplimitvalue**: dos regimenes (nivel < 100 tabla stride
  0x1a campo +2; nivel >= 100 formula con `__divsi3`), tipo 9
  especial con doble division y +1 final. Depende de tabla global
  de limites (literal pool) — direccion pendiente de cruce con
  datos (igual que u44).
- **getEquipItemWithEnemyLevel**: la tabla paralela de niveles
  stride 0xd (13 shorts) se recorre en lockstep con la DB stride 9
  (26 B vs 9 B por entry — DOS tablas distintas en lockstep, no
  una). El divsi3 por -40 (0xffffffd8) es la division de Ghidra
  para `/40` con signo del compilador (min = nv - 1 - nv/40).
  Familia arma/no-arma 40% (0x28) via getWeaponItemType (dependencia
  PORTADA). Su tabla de rangos nv<=9 / nv<=19 / resto / nv 100-109
  es EXACTA (4 casos), no una formula continua.
- **getEquipPosY jt**: cuarta case_uqi de 4 entradas decodificada
  por BRAVO (con u50/u54/u55/u58 son **6 jumptables** en total);
  receta validada otra vez: base = lr & ~1 tras bl 0x6e990,
  target = base + entry*2, entrada u8 en [base + idx].
- **inGameMenuEquipItemKey**: las 2 jt que Ghidra perdio gobiernan
  el movimiento del cursor de 8 slots de equip. Los cuerpos son
  aritmetica +/-N o literal (sin saltos anidados) — portable 1:1
  con switch { 0: c+=5 ... }.
- **Anillo del cursor de equip (8 slots)**: jt A (key -1): 0->5,
  1->6, 2->7, 3->0, 4->2, 5->3, 6->1, 7->4; jt B (key -2): 0->3,
  1->6, 2->4, 3->5, 4->7, 5->0, 6->1, 7->2. No es un anillo
  trivial: refleja el layout fisico de slots en pantalla (2 col x
  4 filas con huecos). NO simplificar a +/-1.
- **Menus de inventario comparten esqueleto**: gate
  buttonInfoWindow (estado 1 -> delegar en buttonInfoWindowKey /
  buttonInfoWindowTouch2), 3 pestanas (0x72 + i*0x2d), grid 4x4
  ((i&3)*0x32 + 0x21, (i>>2)*0x28 + 0x65, 0x23, 0x23), scroll
  (0xb / 0xd1) con gate isPad (0x11a vs pantalla+0x78), pagina de
  16 (0x10), stride de slot 0x6a (inventario/registro) vs 0x35
  shorts (stash), y sonidos play(0x1b) al abrir info / play(0x1c)
  al cambiar de menu. El stash usa sortAllItemInven(1) y el
  inventario sortAllItemInven(0/void).
- **Dependencias PORTADAS ya existentes** (para el port, no
  verificar aqui): searchItemFromInven, getItemTotalCount,
  checkEquipItem, getWeaponItemType, getRandom, buttonInfoWindow*,
  closePointToRect, readyTouchPress, isPad, getTouchEvent,
  setGamePlayStatus, changeInGameMenu, play, sortAllItemInven,
  setPopupType, getItemList, setButtonInfoIndex,
  setDrawItemInfoStartY(2).
- **getFoodGroupItemId**: la banda de nivel usa paridad (nv impar
  busca DB[i+2]==nv, par busca nv-1) — quirk exacto del binario,
  NO redondear. Tag 0x12 (pasada 1) vs 0x19 (pasada 2) sobre la
  MISMA tabla: posible quirk del compilador (misma condicion
  constante propagada); el binario manda: usar 0x12 y 0x19 tal
  cual.

## 4. Comando de verificacion

```
python3 tools/fase0_verify.py addGem checkEquipGroupTypeItem \
  checkLefthandEquipGroupTypeItem checkRighthandEquipGroupTypeItem \
  checkFullStashInven equipSetItemTypeCount equiplimitvalue \
  getEquipGroupItemId getEquipItemWithEnemyLevel getEquipPosY \
  getInvenCooltimeCounter inGameMenuEquipItemKey \
  inGameMenuItemInvenKey inGameMenuItemInvenTouch \
  inGameMenuStashTouch searchItemFromStash checkCardItem \
  getFoodGroupItemId getSetItemTypeId isCardAll searchItemIdx \
  setItemInfoTotalLine
```

Exit 0, 22/22 OK (ejecutado 2026-12-13; salida completa en
/tmp/fase0_delta_inven_items.txt).
