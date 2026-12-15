# Fase 0 — Matriz TIENDA/ALQUIMIA/CRAFT (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**TIENDA/ALQUIMIA/CRAFT** (36 funciones, 27 PORTADAS / 9 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_forja.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <9 nombres>` (9/9 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (9/9 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| crystalEquipPopupSelect | 0x2b7d0 | 0xb8 | 78 | logica/craft |
| crystalEqupInvenQuestionPopupKey | 0x2ae4c | 0x12c | 132 | input |
| crystalEqupInvenQuestionPopupTouch | 0x2ad0c | 0x140 | 130 | input |
| crystalExtractSelect | 0x2b754 | 0x7c | 55 | logica/craft |
| drawCrystalEqupInvenQuestionPopup | 0x28078 | 0x128 | 136 | draw |
| drawGemShop | 0x3fc30 | 0x214 | 232 | draw |
| gemShopTouch | 0x3fe44 | 0x1c8 | 196 | input |
| getItemIdInShop | 0x65dd0 | 0x130 | 142 | logica/DB |
| shopItemReset | 0x65f00 | 0x80 | 58 | logica/DB |

## 2. ASM + logica por funcion

### Gemas: engaste y extraccion (pareja)

#### crystalEquipPopupSelect @ELF 0x2b7d0 (78 insns)
- Engasta la gema seleccionada en el item del inventario principal:
  `idx = getMainInvenItemIndex()`; registro stride 0x6a (u49/u50); fuente
  de la gema: tabla A si flag global == 1, tabla B si no.
- Recorre sockets (u16 en +6, count = `*(char*)(rec+4)`): primer socket
  `< 0` (libre) → `socket = id_gema_tmp` (del registro fuente), 
  `removeCopyItem(gema)` (consume la copia), `setPopupInfo(exito)`.
- Si flag == 1: `resetMyStat(heroe)` (los bonos de gema afectan stats).
  `play(0x1b, 0)`.
- Es la pareja de crystalExtractSelect; completa el ciclo de sockets junto
  con checkEmptySocketItem/checkBlockSocketItem (PORTADAS).

#### crystalExtractSelect @ELF 0x2b754 (55 insns)
- Extrae TODAS las gemas del item: por cada socket `>= 0`:
  `putItemToInven(gema, 1, 0, ...)` + `socket = 0xffff`; luego
  `removeItemFromInven(material, 1)` (consume el extractor),
  `setPopupInfo(exito)`, `play(0x1b, 0)`.

#### crystalEqupInvenQuestionPopupKey/Touch @ELF 0x2ae4c/0x2ad0c (132/130 insns)
- Popup de confirmacion "¿equipar/extraer?" previo: navega/toquea; al
  confirmar: `freeTmpItemInven` + `checkEmptySocketItem` + `setPopupType`
  + `getItemList` (u49) + play. Touch usa `getPopupArea` para las zonas.
- getPopupArea = struct de rect de popup ya conocido (draw*Popup family).

#### drawCrystalEqupInvenQuestionPopup @ELF 0x28078 (136 insns)
- bl: getPopupInfo, getPopupArea, drawGameUIBox, GRP_DrawImage,
  getStrHalfHeight, drawSimpleText, drawGameUIWidthBox, GRP_SetColor,
  GL_DrawString. Caja de pregunta centrada con getPopupArea + icono +
  texto simple (altura via getStrHalfHeight). Todo portado.

### Tienda de gemas (cash shop UI)

#### drawGemShop @ELF 0x3fc30 (232 insns)
- bl: getBoxUIInfo, getButtonUIInfo, getSelectIndex, drawGameUIBox,
  GL_SetFontType, drawGameUIWidthBox, GRP_SetScale, GRP_DrawImageEX,
  GRP_SetColor, drawThickString, drawGameUIGemItemBoxIphone (u50!),
  drawGameUIActiveBox, drawCancelButton, GRP_SetAlpha, GRP_DrawBox,
  getLocalizedString, GL_DrawString, GRP_DrawImage.
- Reutiliza drawGameUIGemItemBoxIphone verificado en u50 — dependencia
  interna resuelta.

#### gemShopTouch @ELF 0x3fe44 (196 insns)
- bl: getTouchEvent, getBoxUIInfo, getButtonUIInfo, readyTouchPress,
  closePointToRect, setSelectIndex, getSelectIndex, setPopupInfo,
  **requestPurchase**, setGamePlayStatus, setGameStatusGamePlaying,
  setUnitStatus, changeInGameMenu.
- Seleccion de gema + compra: la compra real pasa por `requestPurchase`
  (pago real Android) → **RED/CASH-OMITIDA** (decision Ansmoun ya en
  SUBSISTEMAS): en el port el touch queda wired a popup informativo sin
  requestPurchase, igual que el resto de flujos cash omitidos.

### Stock aleatorio de tienda

#### getItemIdInShop @ELF 0x65dd0 (142 insns)
- Generador de stock: `tier = nivel_heroe(0x90) / 15` (mapa de tiers de
  15 niveles); `high = (tier+1)*15 + getRandom(7)`; `low = tier*15 -
  getRandom(2) - 2` (clamp >= 0); si `high >= 100` → rango fijo [0x5a, 99].
- Doble pasada sobre DB stride 9 (u49) filtrando `(tipo, subtipo)` y
  `low <= DB[+6] <= high`; count-then-pick con getRandom; default = const
  global (item vacio). Misma tecnica que getNewItem (u49).

#### shopItemReset @ELF 0x65f00 (58 insns)
- Resetea 2 flags y VACIA 2 listas de items de tienda (stride 0x35
  elements = 0x6a bytes por slot): `id = 0xffff` en cada slot, count de
  cada lista en global. Pareja de shopItemSet (PORTADA).

## 3. Quirks y decisiones de port

1. **gemShopTouch depende de requestPurchase** (cash real): categoria
   RED/CASH-OMITIDA ya decidida por Ansmoun. Port: sustitucion MINIMA
   documentada (popup informativo), como el resto de flujos RED.
2. **getItemIdInShop y getNewItem comparten tecnica** (tier por nivel/15,
   doble pasada count-then-pick, DB stride 9): golden compartible.
3. **Ciclo de gemas completo verificado**: engaste (crystalEquipPopupSelect)
   ↔ extraccion (crystalExtractSelect) ↔ sockets (PORTADAS u11-u13) ↔
   boxes (drawGameUIGemItemBoxIphone u50) ↔ shop (u51). Solo falta el gate
   cash de compra.
4. **shopItemReset usa stride 0x35 shorts = 0x6a bytes** por slot: el
   registro de item (0x6a) aparece una vez mas — constante central.
5. **crystalEquipPopupSelect con resetMyStat condicional** (flag == 1):
   al port hay que replicar la condicion exacta (solo cuando la gema va al
   item del heroe, no al almacen).
6. Cobertura Fase 0 BRAVO tras esta unidad: **365 funciones** (356 + 9).
   Con esto, TODOS los subsistemas asignados a B2 (lane BRAVO) estan
   verificados; quedan en el mapa: COMBATE/SKILLS (59), BUFFS (17),
   BOSS (3), SAVE (17) — pendientes de confirmacion de COORD (lane ALFA).

## 4. Verificacion

```
$ python3 tools/fase0_verify.py crystalEquipPopupSelect \
    crystalEqupInvenQuestionPopupKey crystalEqupInvenQuestionPopupTouch \
    crystalExtractSelect drawCrystalEqupInvenQuestionPopup drawGemShop \
    gemShopTouch getItemIdInShop shopItemReset      # 9/9 OK
```
