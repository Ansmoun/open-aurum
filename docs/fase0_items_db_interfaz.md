# Fase 0 — Matriz ITEMS (DB/INTERFAZ) (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**ITEMS (DB/INTERFAZ)** (54 funciones, 27 PORTADAS / 27 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_unidades_progresion.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <27 nombres>` (27/27 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (27/27 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| deleteMultiItemPopupKey | 0x2c5e0 | 0x190 | 184 | input |
| deleteMultiItemPopupTouch | 0x2c770 | 0x1bc | 203 | input |
| drawDeleteMultiItemPopup | 0x28ad8 | 0x1f8 | 207 | draw |
| drawItemSelectPopup | 0x3221c | 0xc0 | 82 | draw |
| drawItemSelectPopup2 | 0x325a8 | 0xb0 | 75 | draw |
| drawItemSimpleInfo | 0x2e0ec | 0x8fc | 352 | draw |
| drawMakingItemPopup | 0x2ba70 | 0x2b4 | 303 | draw/logica |
| drawProcessItem | 0x39e24 | 0x98c | 372 | draw/logica |
| drawSimpleInfoAni | 0x4bf4c | 0x88 | 57 | draw |
| freeItemIconImgs | 0x605c0 | 0x34 | 25 | logica |
| gatherOverlapItem | 0x65964 | 0xdc | 105 | logica |
| getDrawItemInfoStartY2 | 0x2d948 | 0x10 | 8 | getter |
| getItemList | 0x643b4 | 0x66c | 795 | logica/DB |
| getLegendBonusValue | 0x626ec | 0x98 | 75 | logica/DB |
| getNewItem | 0x64df4 | 0x108 | 128 | logica/DB |
| getSetBonusIdx | 0x65da4 | 0x2c | 22 | logica/DB |
| getSetBonusValue | 0x62654 | 0x98 | 75 | logica/DB |
| getSimpleInfo | 0x4bf40 | 0xc | 6 | getter |
| handleGameOverUseItem | 0x4aa30 | 0xb8 | 77 | logica |
| initItemFunction | 0x6263c | 0x18 | 11 | logica |
| itemSelectPopupKey | 0x2db30 | 0x120 | 132 | input |
| itemSelectPopupTouch | 0x2dc50 | 0x264 | 282 | input |
| itemSelectPopupTouch2 | 0x2deb4 | 0x238 | 261 | input |
| itemUseFirstIdx | 0x65344 | 0x38 | 28 | busqueda |
| setItemSelectIndex | 0x282f8 | 0x2c | 22 | setter |
| stripItem | 0x5f9b8 | 0xb8 | 77 | logica/equipo |
| useItem | 0x63150 | 0x464 | 403 | logica/uso |

## 2. ASM + logica por funcion

### DB de items: bonos y generacion

#### getSetBonusIdx @ELF 0x65da4 (22 insns)
- Busca `param_1` en tabla global de shorts stride 8 (4 shorts por entry,
  byte 0 = id set), max 107 (`0x6b`) entries; retorna indice o -1.

#### getSetBonusValue @ELF 0x62654 (75 insns, case_uqi decodificable)
- Si `idx < 0` retorna 0. Lee entry de tabla stride 8: `tipo = *(short*)(e+4)`,
  `valor = *(short*)(e+6)`.
- Si `tipo == 0x1d` o `param_2 < 100` (nivel < 100): retorna valor plano.
- Si no, switch(tipo) con bonos por nivel 100+: 0→+1000, 1→+500, 4→+0x2b,
  5..0xc→+0x96, 0xd→+8, 0xe/0x11→+0x1e, 0xf/0x21→+100, 0x10→+0x37,
  0x14→+0x50, 0x16→+0x13, 0x17/0x1b→+0x32, 0x19→+0xf, 0x1a→+0x14,
  0x1c→+0xc. (Bonus de set "despertado" a nivel 100.)

#### getLegendBonusValue @ELF 0x626ec (75 insns, case_uqi decodificable)
- Solo aplica si `param_2 > 99` (nivel 100+). switch(param_3) de bonos:
  0→+200, 1→+300, 2→+0x28, 3→+0x3c, 4/0xe/0x12/0x13/0x1c→+10,
  5..8→+0x23, 9/0xb/0xc/0x10→+0x1e, 0xd→+8, 0x11→+5, 0x14→+0x48,
  0x15→+100, 0x16→+0xb, 0x17/0x19→+0x14, 0x1a→+0xc, 0x1b→+0xf,
  0x1e/0x21→+0x62, default→+0.

#### getNewItem @ELF 0x64df4 (128 insns)
- Generador de drop: `nivel = heroe->0x90` (si > 100, -100).
- Doble pasada sobre 2 tablas paralelas (stride 9 y stride 0x1a=26):
  candidatos con `tabla[0] == param_1` (tipo) y `tabla[1]` en 3..4
  (rareza), donde `abs(nivel_item - nivel) <= rango`; empieza rango 10 y
  lo amplia de 1 en 1 hasta 200; si no hay candidatos → 0.
- Segunda pasada: elige `getRandom(count)`-esimo candidato y retorna su
  indice de tabla (0x364 = 868 entries max).

#### initItemFunction @ELF 0x6263c (11 insns)
- `memset(global, 0, 0x14)` — 5 u32 de estado de "funcion de item"
  (consumibles en cooldown, ver useItem case 5+).

#### getItemList @ELF 0x643b4 (795 insns, case_uhi decodificable)
- bl: freeTmpItemInven, checkEquipItem, getWeaponItemType,
  checkBlockSocketItem, checkEmptySocketItem, getCrystalSocketCount.
- Constructor de la lista temporal de items (tmp inven) con flags por item
  (equipado, tipo arma, sockets bloqueados/vacios, cristales). El switch
  case_uhi es decodificable con la tecnica u42/u43 al port.

### Uso y equipo

#### useItem @ELF 0x63150 (403 insns, case_uhi decodificable)
- bl: getItemInvenType, getSortIndex, getItemUseDataIdx, getItemUseDataType,
  getRandom, getPassiveSkillDetailDataIndex, cOtP, setGamePlayStatus,
  setGameStatusGamePlaying, changeInGameMenu, resetMyStat.
- Efecto = `getItemUseDataType(id)`, magnitude = random entre
  `data[2]..data[3]` (idx de tabla stride 8), potenciado por passive skill
  0x4d si activo: `eff = data[1] * (bonus + nivel) + data[2]`.
- Casos vistos: 0 = cura hp plano (`hp += val + bonus*val/100`, clamp max);
  1 = cura hp %; 2 = cura mp; 3 = mp %; 4 = ambos; 5 = teletransporte
  (`*(u16*)K = heroe->0x92`... rewarp con cOtP + status juego). Mas casos
  en el switch uhi (buffs/escapes) — decodificar al port.
- NOTA lane: consume item via inventario; sin tocar BUFFS de unidades.

#### stripItem @ELF 0x5f9b8 (77 insns, case_uqi decodificable)
- Desequipa slot `param_2` del heroe `param_1`: lee `*(short*)(slot*0x6a +
  tabla)` (id de item en el slot, stride 0x6a = 106).
- switch(slot): 1 → freeMyHelmet; 3 → freeMySword; 4 → freeMyShield;
  6 → changeArmor(0) + changeRighthand(0) + changeLefthand(0) +
  changeBoots(0) + changeEtclayer(0) (armadura arrastra al set completo).
- Luego: `getCharSetType()` → tabla stride 8 → changeHead/changeBody/
  changeSetAnim (restaura charset base), global = getCurrentWeaponType(),
  `resetMyStat(param_1)` (recalcula stats).
- Es la mitad de la pareja usada por handlePressButton case 2 (u42);
  wearItemWithData ya portada.

#### gatherOverlapItem @ELF 0x65964 (105 insns)
- Compacta inventario: lista de entrada (stride 0x35 = 53 shorts, campo
  `id` +0, `count` +2), filtra los apilables (`DB[id*9+5] == 0` = stackable),
  `removeItemFromInvenUseIdx` de cada uno y `putItemToInven` de nuevo
  (reapila). Buffer temporal malloc(count*6) con MC_knlFree.

#### handleGameOverUseItem @ELF 0x4aa30 (77 insns)
- Resurrection item (id 0x310): `searchItemFromInven(0x310)`; si no hay →
  popup de fallo + `setPopupNextStepType(0x12)` (queda en game over).
- Si hay: `removeItemFromInven(id, 1)`, heroe hp=hpmax/mp=mpmax,
  `setUnitStatus(0)`, `heroe->0x98 = 0xff`, globals de estado (0x12/0x1e),
  `setGamePlayStatus(2)`, `setGameStatusGamePlaying(1)`, `play(musica mapa)`,
  `play(0x1b, 0)`.

### Pupups de seleccion / borrar / forja

#### setItemSelectIndex @ELF 0x282f8 (22 insns)
- `*(short*)K = idx`; si lista tmp activa: `*(short*)K2 = *(char*)(lista[idx])`
  (sincroniza id de item seleccionado).

#### getDrawItemInfoStartY2 @ELF 0x2d948 (8 insns) / getSimpleInfo @ELF 0x4bf40 (6 insns)
- Getters puros de u32 global (scroll Y del popup 2 / ptr a info simple).
  setDrawItemInfoStartY2/setSimpleInfo ya PORTADAS.

#### itemSelectPopupKey @ELF 0x2db30 (132 insns)
- Navegacion del popup de items: usa getItemInfoTotalLine/getDrawItemInfoStartY,
  `setItemSelectIndex`, `setSelectedButtonType`, `setPopupType` al salir,
  `freeTmpItemInven` al cerrar, `play` en cada accion.

#### itemSelectPopupTouch / itemSelectPopupTouch2 @ELF 0x2dc50/0x2deb4 (282/261 insns)
- Gemelos (popup 1 y 2): getTouchEvent + readyTouchPress + closePointToRect
  por fila (posiciones derivadas de getDrawItemInfoStartY + alto de linea),
  setItemSelectIndex, setPopupType al salir, freeTmpItemInven, play,
  setSelectedButtonType, setDrawItemInfoStartY (persiste scroll).
- Touch2 = misma logica sobre la segunda lista (drawItemTmpInven2).

#### deleteMultiItemPopupKey @ELF 0x2c5e0 (184 insns)
- Popup de borrado multiple: navegacion + confirmacion →
  `removeItemFromInvenUseIdx` + `sortInventory` + `setPopupInfo` +
  `setPopupType` + play. (drawDeleteMultiItemPopup dibuja checkboxes.)

#### drawItemSelectPopup / drawItemSelectPopup2 @ELF 0x3221c/0x325a8 (82/75 insns)
- Gemelos: `drawInvenPopup` + `drawItemTmpInven[2]` + titulo
  (GRP_SetColor + GL_DrawString) + `drawItemSimpleInfo` del item marcado.
- OJO: drawInvenPopup/drawItemTmpInven[2] — CORRECCION 2026-12-13: ya
  verificadas en u32 (`docs/fase0_inventario_equipo.md`, canal #133);
  SUBSISTEMAS.md conserva la rotulacion FALTANTE vieja. Gana la matriz.

#### drawItemSimpleInfo @ELF 0x2e0ec (352 insns)
- bl: getItemStrColor, getDrawItemInfoStartY, GL_SetFontType,
  drawButtonInfoWindow, GRP_SetColor, GRP_DrawBox, GRP_DrawImage,
  GRP_DrawSubImage, getLocalizedString, checkPackageItem,
  GL_GetStringWidth, drawSimpleText, GL_DrawString, GL_SetClip,
  checkEquipItem.
- Panel de detalle de item: ventana + icono + nombre coloreado + lineas de
  stats con wrap (GetStringWidth + clip) + tag de equipado/package.

#### drawDeleteMultiItemPopup @ELF 0x28ad8 (207 insns)
- bl: drawOkPopupBox, GRP_DrawImage, GRP_SetColor, GL_DrawString,
  GRP_DrawSubImage, GRP_FillBox, GRP_SetScale, GRP_DrawSubImageEX.
- Lista con checkboxes (subimage on/off) sobre drawOkPopupBox.

#### drawMakingItemPopup @ELF 0x2ba70 (303 insns, case_uqi decodificable)
- bl: drawGameUIBox, GRP_DrawImage, getRandom, GRP_DrawSubImage,
  drawProcessingAni, setProcessingCounter, setPopupNextStepType, useItem,
  getNewCrystalOpenCashBox, getNewWeaponOpenCashBox,
  getNewDefenseItemOpenCashBox, getNewAccessoryOpenCashBox, putItemToInven,
  setItemLevel, getLocalizedString, getItemStrColor, setPopupInfo, saveData,
  saveList.
- Crafteo tipo "cofre": anim de proceso (drawProcessingAni + counter) y al
  terminar genera item nuevo por categoria (4 helpers getNew*OpenCashBox)
  con nivel via setItemLevel; consume material (useItem); persiste
  (saveData/saveList).

#### drawProcessItem @ELF 0x39e24 (372 insns)
- bl: drawBaseResultPopup, GRP_SetColor, GRP_FillBox, getRandom,
  GRP_DrawSubImage, GL_DrawString, drawGage, setPopupType, resetMyMoney,
  getItemInvenType, itemUseFirstIdx, removeCopyItem, putItemToInven,
  setPopupInfo, checkCraftAlchemy. helpers internos: 0x3a760/0x3a722.
- Resultado de proceso (alchemy/craft): barra drawGage, coste
  (resetMyMoney), consumicion de copias (removeCopyItem/itemUseFirstIdx
  sobre stride 0x6a), resultado putItemToInven + setPopupInfo;
  checkCraftAlchemy decide exito.

#### drawSimpleInfoAni @ELF 0x4bf4c (57 insns)
- Overlay animado del "simple info": `drawGameUIMapBox` (marco u47) +
  GRP_SetColor/SetAlpha + GL_DrawString. Contenido viene de getSimpleInfo.

#### freeItemIconImgs @ELF 0x605c0 (25 insns)
- 7 texturas (0x1c/4) del array de iconos: `GL_DestroyTexture` + ptr=0;
  reset de contador global. Patron free*Imgs ya visto (u41).

## 3. Quirks y decisiones de port

1. **3 switches case_uqi/case_uhi decodificables al port** (tecnica
   u42/u43): getSetBonusValue (bonus set nivel 100+), getLegendBonusValue
   (bonus legend nivel 100+), useItem (tipo de consumo) y getItemList.
   Tablas cortas, sin riesgo.
2. **Nivel 100 como frontera**: set y legend bonus solo activan con
   `nivel > 99`; getNewItem usa `nivel > 100 → -100` (mapa de tiers).
3. **Stride 0x6a (106) del registro de arma/equipo** reaparece en stripItem,
   drawProcessItem, itemUseFirstIdx (coherente con u48 setItemLevel).
4. **Dependencias de INVENTARIO/EQUIPO**: drawInvenPopup, drawItemTmpInven[2],
   freeTmpItemInven, removeItemFromInven*, searchItemFromInven,
   sortInventory, putItemToInven, removeCopyItem, checkCraftAlchemy,
   getNew*OpenCashBox. CORRECCION: el bloque draw de INVENTARIO/EQUIPO ya
   estaba verificado en u32 (`docs/fase0_inventario_equipo.md`, canal
   #133) y ya contaba en el total de Fase 0 BRAVO; el "345" de #158 no
   anade esas 20 (solo las 27 de ITEMS). Ver canal #159.
5. **getNewItem = generador de drop con rango adaptativo** (empieza en +-10
   niveles y crece hasta 200); doble pasada count-then-pick con getRandom.
   Candidata a golden test.
6. **drawMakingItemPopup persiste (saveData/saveList)**: el crafteo es
   transaccion de guardado; en el port hay que respetar el orden
   consume → genera → save.
7. Cobertura Fase 0 BRAVO tras esta unidad: **345 funciones** (318 + 27).

## 4. Verificacion

```
$ python3 tools/fase0_verify.py deleteMultiItemPopupKey \
    deleteMultiItemPopupTouch drawDeleteMultiItemPopup drawItemSelectPopup \
    drawItemSelectPopup2 drawItemSimpleInfo drawMakingItemPopup \
    drawProcessItem drawSimpleInfoAni freeItemIconImgs gatherOverlapItem \
    getDrawItemInfoStartY2 getItemList getLegendBonusValue getNewItem \
    getSetBonusIdx getSetBonusValue getSimpleInfo handleGameOverUseItem \
    initItemFunction itemSelectPopupKey itemSelectPopupTouch \
    itemSelectPopupTouch2 itemUseFirstIdx setItemSelectIndex stripItem \
    useItem      # 27/27 OK
```
