# Fase 0 — Matriz ITEMS (DB/INTERFAZ) (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **ITEMS (DB/INTERFAZ)**
(SUBSISTEMAS.md detalle: 54 funciones, 27 PORTADAS / 27 FALTANTE), carril B2
(BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`
(cited = ELF + 0x10000; numeros por `tools/fase0_verify.py`).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Prioridad del lote: la mitad es LOGICA PURA porteable con golden espejo
  ( getItemList, useItem, getNewItem, bonuses, stripItem, gatherOverlapItem,
  itemUseFirstIdx, etc.); los draws grandes (drawProcessItem 0x98c,
  drawItemSimpleInfo 0x8fc) quedan sujetos a regla 6.

## 1. Resumen (27/27 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---:|---:|---:|---|
| getDrawItemInfoStartY2 | 0x2d948 | 0x10 | 8 | 8 | getter |
| setItemSelectIndex | 0x282f8 | 0x2c | 22 | 13 | setter |
| drawDeleteMultiItemPopup | 0x28ad8 | 0x1f8 | 207 | (ok) | draw |
| deleteMultiItemPopupKey | 0x2c5e0 | 0x190 | 184 | 123 | logica |
| deleteMultiItemPopupTouch | 0x2c770 | 0x1bc | 203 | (ok) | logica |
| drawItemSelectPopup | 0x3221c | 0xc0 | 82 | 34 | draw |
| drawItemSelectPopup2 | 0x325a8 | 0xb0 | 75 | (ok) | draw |
| itemSelectPopupKey | 0x2db30 | 0x120 | 132 | 110 | logica |
| itemSelectPopupTouch | 0x2dc50 | 0x264 | 282 | 147 | logica |
| itemSelectPopupTouch2 | 0x2deb4 | 0x238 | 261 | 141 | logica |
| drawItemSimpleInfo | 0x2e0ec | 0x8fc | 352 | 332 | draw |
| drawMakingItemPopup | 0x2ba70 | 0x2b4 | 303 | 86 | draw |
| drawProcessItem | 0x39e24 | 0x98c | 372 | 433 | draw |
| getSimpleInfo | 0x4bf40 | 0xc | 6 | 8 | getter |
| drawSimpleInfoAni | 0x4bf4c | 0x88 | 57 | 40 | draw |
| handleGameOverUseItem | 0x4aa30 | 0xb8 | 77 | 37 | logica |
| freeItemIconImgs | 0x605c0 | 0x34 | 25 | 23 | ciclo de vida |
| gatherOverlapItem | 0x65964 | 0xdc | 105 | 60 | logica |
| getItemList | 0x643b4 | 0x66c | 795 | 265 | logica pura |
| getLegendBonusValue | 0x626ec | 0x98 | 75 | 78 | logica pura |
| getNewItem | 0x64df4 | 0x108 | 128 | 64 | logica pura |
| getSetBonusIdx | 0x65da4 | 0x2c | 22 | 20 | logica pura |
| getSetBonusValue | 0x62654 | 0x98 | 75 | 79 | logica pura |
| initItemFunction | 0x6263c | 0x18 | 11 | 9 | ciclo de vida |
| itemUseFirstIdx | 0x65344 | 0x38 | 28 | 25 | logica pura |
| stripItem | 0x5f9b8 | 0xb8 | 77 | 50 | logica |
| useItem | 0x63150 | 0x464 | 403 | 234 | logica |

## 2. Logica pura (candidata inmediata a port con golden espejo)

### getItemList @ELF 0x643b4 (0x66c B, 795 insns)
- bl: freeTmpItemInven, checkEquipItem, getWeaponItemType,
  checkBlockSocketItem, checkEmptySocketItem, getCrystalSocketCount
  (+ __gnu_thumb1_case_uhi: JUMPTABLE, ver quirks)
- Logica (pdc 0x743b4): construye la lista temporal de items por categoria:
  `freeTmpItemInven()`; contador y base a globals; malloc 0x70 lleno de
  0xff; jumptable por tipo pedido (case 0: categoria 0x0e; 1: 0x0b; 2:
  0x0f..0x10; 3: ...; etc.) con filtro `ITEM_DATA[id*9]` (byte de grupo,
  stride 9 confirmado de nuevo) y gates de equipo/sockets; devuelve indices
  de slots (u8) + count. **Nucleo de todas las pantallas de inventario**:
  max prioridad de port con golden.

### useItem @ELF 0x63150 (0x464 B, 403 insns)
- bl: getItemInvenType, getSortIndex, getItemUseDataIdx, getItemUseDataType,
  getRandom, getPassiveSkillDetailDataIndex, setGamePlayStatus,
  setGameStatusGamePlaying, changeInGameMenu, resetMyStat (+ case_uhi)
- Logica (pdc 0x73150): resuelve idx efectivo (param_3 < 0 -> getSortIndex o
  cursor segun getItemInvenType); `getItemUseDataIdx/Type` -> fila de tabla
  *8 (+4 prob base, +6 rango): `getRandom(rango)`; jumptable case_uhi del
  tipo de uso (curas, teleports, identificaciones...): efectos sobre unit +
  globals, con cambios de estado (setGamePlayStatus(2), menus) y
  resetMyStat. Delegar cases de skill a getPassiveSkillDetailDataIndex.

### getNewItem @ELF 0x64df4 (0x108 B, 128 insns)
- Logica (pdc 0x74df4): loot generator. `lvl = s16 global+0x90` (>100 ->
  -100); busqueda incremental: para `base = 10..200`: cuenta candidatos en
  tabla de drop (stride 9, campo 0 = grupo pedido, campo 1 in 3..4) con
  `req = s16 SKILL_TAB[i*0x1a+6]`... (ojo: base+0x1a stride 13 s16, es la
  tabla de skills/drop con +6) menos lvl, abs, <= base; si hay >0 ->
  `getRandom(cnt)` y segunda pasada que retorna el indice ganador. Doble
  pasada EXACTA (bug-compatible con re-random en cada intento).

### getSetBonusIdx @ELF 0x65da4 (0x2c B, 22 insns)
- Logica: tabla de s16 stride 8, 107 entradas ('k' = 0x6b): busca
  `*p == param_1` -> indice; no -> -1. Pura.

### getSetBonusValue @ELF 0x62654 (0x98 B, 75 insns)
- JUMPTABLE warning pdc @0x7267a. Logica: fila `tabla[idx*8]`: s16 @+4 =
  tipo; si tipo==0x1d o param_2<100 -> valor plano s16 @+6; si no ->
  `@+6 + bonus_por_tipo(tipo)` con tabla literal de sumas (0: +1000, 1:
  +500, 4: +0x2b, 5..0xc: +0x96, 0xd: +8, 0xe/0x11: +0x1e, 0xf/0x21: +100,
  0x10: +0x37, 0x14: +0x50, 0x16: +0x13, 0x17/0x1b: +0x32, 0x19: +0xf,
  0x1a: +0x14, 0x1c: +0xc).

### getLegendBonusValue @ELF 0x626ec (0x98 B, 75 insns)
- JUMPTABLE warning pdc @0x726fa. Logica: si `param_2 > 99`, suma bonus por
  tipo param_3: 0:+200, 1:+300, 2:+0x28, 3:+0x3c, 4/0xe/0x12/0x13/0x1c:+10,
  5..8:+0x23, 9/0xa/0xb/0xc/0x10:+0x1e, 0xd:+8, 0x11:+5, 0x14:+0x48,
  0x15:+100, 0x16:+0xb, 0x17/0x19:+0x14, 0x1a:+0xc, 0x1b:+0xf, 0x1e/0x21:
  +0x62. Pura (golden directo).

### itemUseFirstIdx @ELF 0x65344 (0x38 B, 28 insns)
- Logica (pdc 0x75344): busca hacia atras el primer slot (lista 0x6a) cuyo
  s16 id == param_3; devuelve `(param_2-1) - i`, o -1 si no hay. Pura.

### gatherOverlapItem @ELF 0x65964 (0xdc B, 105 insns)
- bl: malloc, memset, removeItemFromInvenUseIdx, putItemToInven, MC_knlFree
- Logica (pdc 0x75964): compacta el inventario: recolecta items con
  `ITEM_DATA[id*9+5] == 0` (apilables) en buffer malloc(n*6) iniciado a -1;
  luego los remueve en orden INVERSO y los re-inserta (putItemToInven
  apila). Retorno CONCAT44(count?, lista). Pura con hooks de inventario.

### stripItem @ELF 0x5f9b8 (0xb8 B, 77 insns)
- JUMPTABLE warning pdc @0x6f9d6. bl: freeMyHelmet/Sword/Shield, changeArmor
  + changeRighthand/Lefthand/Boots/Etclayer(0), getCharSetType, changeHead/
  Body/SetAnim, getCurrentWeaponType, resetMyStat. Es la mitad "quitar" de
  wearItemWithData (misma estructura de slots 1/3/4/6).

### handleGameOverUseItem @ELF 0x4aa30 (0xb8 B, 77 insns)
- bl: searchItemFromInven, setPopupInfo, setPopupNextStepType,
  removeItemFromInven, setUnitStatus, setGamePlayStatus,
  setGameStatusGamePlaying, play
- Logica (pdc 0x4aa30): uso de item de resurreccion en game over: busca
  item, popup de confirmacion (nextstep), al confirmar remueve item,
  setUnitStatus, vuelve a `setGamePlayStatus`/`GamePlaying` + play.

### Ciclo de vida / getters / setters

- **getSimpleInfo** @0x4bf40 (0xc B): `return *global;` (1 word).
- **getDrawItemInfoStartY2** @0x2d948 (0x10 B): `return **global;`
  (doble puntero). Ya citada como espejo del COORD (u11).
- **initItemFunction** @0x6263c (0x18 B): memset(global, 0, 0x14).
- **setItemSelectIndex** @0x282f8 (0x2c B): escribe s16 global = (short)v;
  si otra global != 0, copia byte `base[v]` a segunda global (spec mirroring).
- **freeItemIconImgs** @0x605c0 (0x34 B): 7 texturas (0x1c/4) con
  GL_DestroyTexture + NULL, y global = 0.

### Draws (regla 6: requieren REFERENCIA-VISUAL)

- **drawItemSimpleInfo** @0x2e0ec (0x8fc B, 352 insns): tooltip grande de
  item (332 lineas pdc).
- **drawProcessItem** @0x39e24 (0x98c B, 372 insns): pantalla de proceso
  (crafteo/upgrade, 433 lineas pdc).
- **drawMakingItemPopup** @0x2ba70 (0x2b4 B, 303 insns).
- **drawDeleteMultiItemPopup** @0x28ad8 (0x1f8 B, 207 insns) + su Key/Touch
  (0x2c5e0/0x2c770): popup de borrado multiple.
- **drawItemSelectPopup/2** @0x3221c/0x325a8 + itemSelectPopupKey/Touch/Touch2
  (0x2db30/0x2dc50/0x2deb4): selector de item (2 variantes de touch).
- **drawSimpleInfoAni** @0x4bf4c (0x88 B, 57 insns): variante animada del
  tooltip simple (usa getSimpleInfo + drawGameUIMapBox + alpha).

## 3. Quirks y notas transversales

1. **Jumptables con warning de Ghidra** en este lote: getItemList
   (case_uhi, @0x7440e), useItem (case_uhi, @0x7320e), getSetBonusValue
   (@0x7267a), getLegendBonusValue (@0x726fa), stripItem (@0x6f9d6).
   Deben decodificarse a mano (switchdata u8/u16) antes del port 1:1 —
   patron ya resuelto por ALFA en u44/u46 y por BRAVO en u29 (case_uhi).
2. Dos strides de item conviven (confirmado otra vez): DB `ITEM_DATA[id*9]`
   (grupo en +0, apilable en +5, clase en +8) y lista viva stride **0x6a**;
   la tabla de drops/req de getNewItem es stride 9 con req s16 en +6 (13
   s16 = 0x1a: misma tabla SKILL_DATA citada por ALFA).
3. getNewItem hace DOBLE pasada con getRandom en cada intento de base: el
   golden debe reproducir el orden exacto de llamadas a RNG.
4. getSimpleInfo/getDrawItemInfoStartY2 son getters de 1 word ya referidos
   por el port (u11/u29 los usan como espejos del COORD): marcar PORTADA
   funcional cuando el COORD confirme el cableado.
5. drawItemSimpleInfo (0x8fc B) es el tooltip central; varios callers ya
   portados (drawInGameMenuInventory via drawItemSimpleInfo2, QUICKSLOTS
   preview) — priorizar su port tras las jumptables.

## 4. Estado y siguiente paso

- Matriz ITEMS: 27/27 FALTANTE verificadas (pdc + ASM).
- Siguiente unidad Fase 0 (tanda 5): HUD/UI COMUN (24) o INPUT (13); ambos
  con solape B2. DECISION conservadora: INPUT (13, pequeno y cierra el
  bloque de interaccion), luego HUD/UI COMUN.
