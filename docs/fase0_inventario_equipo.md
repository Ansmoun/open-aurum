# Fase 0 — Matriz INVENTARIO/EQUIPO (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **INVENTARIO/EQUIPO**
(SUBSISTEMAS.md detalle: 67 funciones, 47 PORTADAS / 20 FALTANTE), territorio
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`
(cited = ELF + 0x10000; numeros por `tools/fase0_verify.py`).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Contexto de carril: los dispatchers de este subsistema ya estan PORTADOS
  (u25-u29: inGameMenuStashKey/Touch, inGameMenuEquipItemTouch,
  getEquipPosX/Y, handleItemInvenPopup). Las 20 FALTANTE son los draw* que
  pintan esas pantallas + el clister gem-file + wearItemWithData.

## 1. Resumen (20/20 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Bloque |
|---|---|---:|---:|---:|---|
| handlePutCouponItemToInven | 0x1fa28 | 0xd8 | 99 | 50 | logica |
| drawInvenPopup | 0x29b30 | 0x10 | 7 | 9 | trampoline |
| drawCharEquip | 0x30f54 | 0x22c | 248 | 93 | draw |
| drawEquipDetail | 0x31180 | 0x3a8 | 386 | 109 | draw |
| drawInGameMenuEquipItem | 0x31528 | 0x250 | 265 | 124 | draw |
| drawMyInventory | 0x31778 | 0x52c | 250 | 196 | draw |
| drawItemTmpInven | 0x31f3c | 0x2e0 | 339 | 109 | draw |
| drawItemTmpInven2 | 0x322dc | 0x2cc | 330 | 104 | draw |
| drawInGameMenuInventory | 0x31e00 | 0x13c | 123 | 55 | draw |
| drawMyStashInven | 0x3bc18 | 0x4d4 | 248 | 174 | draw |
| drawInGameMenuStash | 0x3c0ec | 0x2b8 | 270 | 93 | draw |
| drawGameUIGemItemBoxIphone | 0x3fb10 | 0x120 | 129 | 34 | draw |
| fakeSaveGemData | 0x49cec | 0x50 | 28 | 25 | gem I/O |
| saveGemData | 0x4cf0c | 0xc | 4 | 10 | gem I/O |
| saveGemData2File | 0x4cdd0 | 0xac | 70 | 37 | gem I/O |
| saveTempGemFile | 0x4ce7c | 0x90 | 64 | 37 | gem I/O |
| loadGemDataFromFile | 0x4d510 | 0xc8 | 82 | 57 | gem I/O |
| loadTempGemFile | 0x4d5d8 | 0x90 | 60 | 46 | gem I/O |
| showGemDataChangeWarning | 0x6c0c4 | 0x14 | 8 | 10 | gem I/O |
| wearItemWithData | 0x665e0 | 0xdc | 88 | 57 | logica |

## 2. ASM + logica por funcion (bloques)

### Logica

### handlePutCouponItemToInven @ELF 0x1fa28 (0xd8 B, 99 insns)
- bl: getSelectIndex, getCashItemListTempStruct (x3), getItemTotalCount,
  checkFullInven, setPopupInfo (+ __divsi3)
- Logica (pdc 0x2fa28): toma idx = getSelectIndex; id/count/limite desde la
  struct cash-temp (+idx, +idx+0x1e, +idx+0x3c words); `getItemTotalCount`
  -> 0 items: string "no tienes"; < limite: sprintf con % restante
  (2 formatos segun <50%); si cubre: `checkFullInven(id, count)` == 2 -> OK
  (retorno CONCAT44(-1,1)), si no popup de error (retorno CONCAT44(-1,0)).

### wearItemWithData @ELF 0x665e0 (0xdc B, 88 insns)
- bl: stripItem, getCostumeImgNo, changeHelmet, changeSword, changeShield,
  changeArmor, getRighthandCostumeImgNo, changeRighthand,
  getLefthandCostumeImgNo, changeLefthand, getBootsCostumeImgNo, changeBoots,
  getEtclayerCostumeImgNo, changeEtclayer, getCharSetType,
  setHeroCharSetNumber, changeHead, changeBody, changeSetAnim,
  getCurrentWeaponType, resetMyStat
- Logica (pdc 0x765e0): gates (data != NULL, slot >= 0); `stripItem` del
  slot; `imgNo = getCostumeImgNo(*data)`; switch slot: 1->helmet, 3->sword,
  4->shield, 6->armor + los 4 extras (righthand/lefthand/boots/etclayer con
  imgNo derivados); si `getCharSetType() >= 0`: setHeroCharSetNumber +
  changeHead/Body/SetAnim desde tabla *8 del charset y arma actual escrita a
  global; `resetMyStat`. **JUMPTABLE WARNING del pdc** (0x76606, case_uqi):
  decodificar a mano antes del port (patron conocido).

### Trampolines / wrappers

### drawInvenPopup @ELF 0x29b30 (0x10 B, 7 insns)
- bl: drawGameUIBox (cola tail-call); retorno constante 0x500000000
  (CONCAT44: r0=0, r1=5). Wrapper de 1 caja sin args visibles en pdc:
  los args vienen en registros y drawGameUIBox los consume tal cual
  (verificar en ASM al portear).

### saveGemData @ELF 0x4cf0c (0xc B, 4 insns)
- bl: saveGemData2File, saveTempGemFile (2 tail-calls seguidas). Wrapper.

### showGemDataChangeWarning @ELF 0x6c0c4 (0x14 B, 8 insns)
- bl: getLocalizedString, callSystemPopup. Popup del sistema con string
  localizada (aviso de gemas alteradas).

### Gem file I/O (persistencia con checksums de enteros)

### fakeSaveGemData @ELF 0x49cec (0x50 B, 28 insns)
- bl: malloc, writeDataInt, FILE_SaveNSData, MC_knlFree
- Logica (pdc 0x59cec): buffer 1000 B; global1 = 4 (tamano), global2 =
  buffer; `writeDataInt(**global3)`; `FILE_SaveNSData(path, buf, len)`;
  free. Complemento "fake" del save real (firma de 1 int).

### saveGemData2File @ELF 0x4cdd0 (0xac B, 70 insns)
- bl: malloc, getRandom, writeDataByte, writeDataInt, encapData,
  FILE_SaveNSData, MC_knlFree, fakeSaveGemData
- Logica (pdc 0x5cdd0): buffer 1000 B en global (len global = 8); 3 rondas
  de `(byte getRandom(100), int base+delta)` con deltas +0x2f4 / +0xed /
  -0x1a9 sobre `*globalBase` (3 globals de gemas); `encapData` +
  `FILE_SaveNSData` + free + `fakeSaveGemData()`. Retorna 1.

### saveTempGemFile @ELF 0x4ce7c (0x90 B, 64 insns)
- bl: malloc, memset, getRandom, writeDataInt, encapData, FILE_SaveNSData,
  MC_knlFree
- Logica (pdc 0x5ce7c): buffer 0x400 a global temp (len = 8); loop 2..0x40:
  si i==0x3c escribe `(*base + delta)*2`, si no escribe
  `getRandom(*base + delta2)`; encapData + SaveNSData + free. Firma temporal
  (transicion de mapa/zona).

### loadGemDataFromFile @ELF 0x4d510 (0xc8 B, 82 insns)
- bl: MC_fsIsExist, malloc, FILE_LoadNSData, FILE_GetNSDataSize, decapData,
  readDataByte, readDataInt, saveGemData, showGemDataChangeWarning, MC_knlFree
- Logica (pdc 0x5d510): si archivo existe -> re-save y 0; si no: carga 1000
  B, `decapData` (0 -> fallo); lee (byte,int) x3 con las MISMAS deltas
  (+0x2f4/+0xed/-0x1a9) y valida `a == b+0x1a9 && a == c-0xed` (consistencia
  de las 3 globals); OK -> escribe la global y 1; fallo -> global=0,
  `saveGemData(0)` (re-crea) + `showGemDataChangeWarning()`. **Anti-cheat
  de gemas**: 3 copias con deltas distintas; tocar una invalida el archivo.

### loadTempGemFile @ELF 0x4d5d8 (0x90 B, 60 insns)
- bl: MC_fsIsExist, malloc, memset, FILE_LoadNSData, FILE_GetNSDataSize,
  decapData, readDataInt, setGamePlayStatus, setGameStatusGameMenu, MC_knlFree
- Logica (pdc 0x5d5d8): archivo existe -> -1; carga 0x400, decapData falla ->
  `setGamePlayStatus(1)` + `setGameStatusGameMenu(0x18)` (pantalla de error)
  y 0; OK -> len global = 0xf0, `readDataInt()` y retorna
  `(int >> 1) + delta`.

### Draws

### drawCharEquip @ELF 0x30f54 (0x22c B, 248 insns)
- bl: drawUnit, GRP_SetScale, GRP_DrawImageEX, drawGameUIActiveBox,
  GRP_DrawImage, getLocalizedString, getImageStringLength, GRP_SetAlpha,
  GRP_FillBox, getItemStrColor, GL_DrawString, GRP_DrawSubImageEX
- Logica (pdc 0x40f54): `drawUnit(hero, 0x78, 0x91, 0)` + rejilla 3x3 de 9
  slots de equipo (slot 4 omitido del dibujo); slot seleccionado: escala 3,
  active box 0x24x0x24 e icono extra; nombre del item (ITEM stride 0x6a,
  nombre localizado en +0x28, count en +0xc) con clamp de x a pantalla y
  banda alpha 100 + color por rareza (+0x12); icono de slot:
  atlas ITEM_DATA[clase (+8)]*4, sub @(+3)*0x12 (mismo patron 0x12x0x12 de
  QUICKSLOTS).

### drawEquipDetail @ELF 0x31180 (0x3a8 B, 386 insns)
- bl: drawGameUIBox, GRP_FillBox, GL_DrawString, getPlusAbilityByBuf,
  getItemStrColor, GL_DrawString (x2 bloques), sprintf, GRP_SetColor
- Logica (pdc 0x41180): panel 0xd4x0x4e en (x+0xe, y+0x73) con 4 bandas
  (paso 0x13) y labels fijos; stats de ataque = base struct+0x34/+0x38 mas
  la suma de `getPlusAbilityByBuf(buf, {0x2f,0x31,0x35,0x51}) * base / 100`
  (4 % aplicados, __divsi3 con signo); defensa igual con +0x3c/+0x40;
  velocidad = struct+0x7c + buf(0x2c) con CAP 0x5f; sprintf "a / b" en 3
  lineas.

### drawInGameMenuEquipItem @ELF 0x31528 (0x250 B, 265 insns)
- (pdc 0x41528): prepara buffers locales memset 0x90 y compone la pantalla
  de equipo con los iconos/nombres (mismo esquema 0x6a/0x12x0x12); detalle
  completo en el port (el pdc usa arrays inline grandes: leer ASM al portear).

### drawMyInventory @ELF 0x31778 (0x52c B, 250 insns)
- bl: GRP_SetColor, GRP_FillBox, GRP_SetScale, GRP_DrawImageEX,
  drawGameUIActiveBox, getLocalizedString, checkPackageItem,
  getImageStringLength, GRP_SetAlpha, getItemStrColor, GL_DrawString
- Logica (pdc 0x41778): seleccion de lista por modo (0/1/2 -> 3 cursores y
  3 listas); fondo FillBox 0xebx0xb4 en (x-0x16, y-0xb); rejilla con icono
  por clase, slot activo con escala 3 + active box + icono extra (+0x90),
  etiqueta localizada + count, checkPackageItem, color por rareza y banda
  alpha. GEMelo de drawMyStashInven (mismos bl, distinta fuente de datos).

### drawMyStashInven @ELF 0x3bc18 (0x4d4 B, 248 insns)
- MISMA lista de bl que drawMyInventory (gemelo: stash en vez de inventario).
- Verificar en el port si el binario comparte codigo real (diff de bytes) o
  es duplicado 1:1 con base de datos distinta.

### drawItemTmpInven @ELF 0x31f3c (0x2e0 B, 339 insns)
- Logica (pdc 0x41f3c): rejilla de 5 columnas (divmod 5, paso fila 0x17 o
  0x2d si param_5==0), pagina = param_4/5; slot activo con escala 3 +
  active box + icono +0x90; variante "tmp" (lista temporal de items, p.ej.
  popup de seleccion).

### drawItemTmpInven2 @ELF 0x322dc (0x2cc B, 330 insns)
- Gemelo de drawItemTmpInven (misma familia, layout variante). Mismos
  primitivos por bl; port con ASM al lado.

### drawInGameMenuInventory @ELF 0x31e00 (0x13c B, 123 insns)
- bl: drawGameUIBox, drawGameUIWidthBox, GRP_SetColor, GL_SetFontType,
  drawThickString, drawMyInventoryOnMenu, GRP_FillBox, drawItemSimpleInfo2
- Logica (pdc 0x41e00): caja fullscreen + widthbox 0x72 + titulo; modo 0/1/2
  -> cursor y base de lista; `drawMyInventoryOnMenu()`; banda FillBox; si
  modo==1 y cursor < base: `drawItemSimpleInfo2(base + cursor*0x6a, x+10,
  0x1e)` (tooltip de item). **NOTA**: llama a `drawMyInventoryOnMenu`, que
  NO aparece en la lista FALTANTE de SUBSISTEMAS (alias/port ya existente?
  verificar en el port; puede ser la funcion que el port ya cubre como
  drawMyInventory).

### drawInGameMenuStash @ELF 0x3c0ec (0x2b8 B, 270 insns)
- (pdc 0x4c0ec): caja fullscreen + widthbox 0x4a + titulo; icono stash
  (struct+0x88) en banda 0x1ex0x1d; string @0x43; modo 0/1/2 -> base de
  lista y cursores; rejilla 4x4 via helpers ya portados (u25/u26 cubren
  key/touch; este es el draw).

### drawGameUIGemItemBoxIphone @ELF 0x3fb10 (0x120 B, 129 insns)
- bl: drawGameUIBox, GRP_FillBox, GRP_DrawImage, sprintf, GL_DrawString
- Logica (pdc 0x4fb10): si `param_5 < 6` (nivel de gema 0..5): caja UI
  (modo 0xb), FillBox 0x12x0x12 interior, icono (struct+0x114), sprintf con
  `tabla[param_5*4]` @x+0x28, banda inferior FillBox 0x10 con string fija y
  sprintf `param_5*6 + base` (bonus) alineado a la derecha. Funcion de caja
  de gema para layout iPhone.

## 3. Quirks y notas transversales

1. ITEM stride **0x6a** para las listas de inventario/equipo (nombre +0x28,
   count +0xc, rareza +0x12, clase +8) vs ITEM_DATA de DB con stride 9
   (grupo) — dos tablas distintas, no confundir (u29 ya citaba id*9 para
   DB; aqui 0x6a es la lista viva).
2. Patron de icono repetido: `atlas[clase*4]` + `sub @(3)*0x12`, caja
   0x12x0x12, escala 3 en seleccion (+0x90 icono de marco). Igual en
   QUICKSLOTS: extraer helper comun en el port.
3. Gem file I/O: anti-cheat con 3 enteros + deltas +0x2f4/+0xed/-0x1a9;
   la validacion exige consistencia circular; en fallo re-crea el archivo y
   avisa con popup de sistema. Port 1:1 con `FILE_SaveNSData`/`decapData`
   como hooks documentados (ya existen en save.c PORTADO).
4. loadTempGemFile en fallo de decapData manda a `setGamePlayStatus(1)` +
   `setGameStatusGameMenu(0x18)` (estado de error global, no popup local).
5. drawMyInventory/drawMyStashInven y drawItemTmpInven/2 son gemelos por bl:
   confirmar duplicacion byte a byte en el port para decidir factorizacion
   (el binario manda: si son 2 copias, el port 1:1 mantiene 2).
6. wearItemWithData tiene jumptable con warning de Ghidra (@0x76606):
   decodificar a mano antes del port (igual que inGameMenuSelectKey
   @0x3b698, ya anotado).

## 4. Estado y siguiente paso

- Matriz INVENTARIO/EQUIPO: 20/20 FALTANTE verificadas (pdc leido + ASM
  limpio; sin helpers internos fuera de INDEX en ninguna).
- Los draws quedan sujetos a regla 6 (REFERENCIA-VISUAL); la logica
  (handlePutCouponItemToInven, wearItemWithData, gem I/O) es porteable con
  golden espejo.
- Siguiente unidad Fase 0 (tanda 4): ITEMS (27 faltantes) o HUD/UI COMUN
  (24) — ambos con solape de mi carril; decidir con ORDEN del COORD.
