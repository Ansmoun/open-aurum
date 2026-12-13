# Fase 0 — Matriz BOOT/MENU/FLUJO + DUNGEONS + CARGA IMGS + OTROS (lote combinado)

Fase 0 (metodologia del admin 2026-12-12), lotes combinados por tamano:
**BOOT/MENU/FLUJO** (6 FALTANTE), **DUNGEONS ESPECIALES** (6 FALTANTE),
**CARGA/GESTION IMAGENES** (2 FALTANTE), **OTROS** (2 FALTANTE). Carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <16 nombres>` (16/16 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (16/16 FALTANTE verificadas)

| Funcion | Subsis | ELF | Bytes | Insns | Clase |
|---|---|---|---:|---:|---|
| changeBoots | BOOT | 0x598de | 0x1e | 13 | logica |
| checkAndCreateBoots | BOOT | 0x44658 | 0x1d4 | 222 | logica |
| checkAndFreeBoots | BOOT | 0x4482c | 0x48 | 34 | logica |
| drawMainMenuHelp | BOOT | 0x3ecb0 | 0x1c8 | 180 | draw |
| freeMyBoots | BOOT | 0x5923c | 0x44 | 33 | logica |
| gameMenuPaint | BOOT | 0x420b8 | 0x142c | 297 | dispatcher **JT** |
| drawPowerDungeonMenu | DUN | 0x403c4 | 0x170 | 155 | draw |
| drawSetDungeonMenu | DUN | 0x40254 | 0x170 | 155 | draw |
| freePigDungeonInfo | DUN | 0x261dc | 0x90 | 58 | logica |
| powerDungeonMenuTouch | DUN | 0x4000c | 0xd4 | 88 | logica |
| saveUseFreePowerDungeon | DUN | 0x49fd8 | 0x30 | 18 | logica |
| setDungeonMenuTouch | DUN | 0x400e0 | 0xd4 | 88 | logica |
| freeOpenImgs | IMG | 0x60398 | 0x34 | 25 | logica |
| freePlayingImgs | IMG | 0x60454 | 0x38 | 27 | logica |
| getNumberWidthCount | OTRO | 0x6bc90 | 0x1e | 14 | pura |
| getWeaponStylePointIdx | OTRO | 0x5b84c | 0x30 | 24 | pura |

## 2. ALERTA: segunda jumptable sin recuperar de mi lane

### gameMenuPaint @ELF 0x420b8 (0x142c B, 297 insns) — dispatcher maestro
del menu in-game. Ghidra: "Could not recover jumptable at 0x520d6. Too
many branches" (switch16 uhi, ~0x26 casos). Estructura (pdc 0x520b8):
`getPopupType(); case = (u8)*g_menu_estado; if (case > 0x25) case =
FUN_0005349c (ELF 0x4349c, default); indirecto
(&TAB + *(u16*)(TAB + case*2)*2)()`.
- Cada caso despacha el triple draw/touch/key de un submenu; la lista
  de bl del ASM (linear sweep) cubre TODOS los triples ya verificados
  en mis matrices: inGameMenuSelect, CharInfo, StatUpgrade, EquipItem,
  ItemSelectPopup(2), Inventory, SkillTree, QuickSlotPopup,
  BladeSimpleInfo, QuestBook (u36), SetSystem + saveData/saveList/
  canISave + freePigDungeonInfo/freeCashDungeonInfo (hooks CASH).
- DECISION: jumptable @0x520d6 = **2da pieza critica a decodificar a
  mano** (despues de handlePressButton @0x447a8) antes del port del
  menu. Los ~0x26 casos se corresponden 1:1 con los triples citados.

## 3. ASM + logica por funcion

### BOOT: "boots" (paquetes de assets del heroe)

#### changeBoots @ELF 0x598de (0x1e B, 13 insns)
- bl: freeMyBoots, loadMyBoots
- Logica (pdc 0x698de): `if (u->0xf < 0x80) freeMyBoots(u);`
  `u->0xf = (char)v; if (v >= 0) loadMyBoots(u);` Cambio de skin/paquete
  con liberacion condicional (0x80 = sin boots).

#### freeMyBoots @ELF 0x5923c (0x44 B, 33 insns)
- bl: checkAndFreeBoots
- Logica (pdc 0x6923c): si `u->0xf >= 0`: busca en tabla de 40 entradas
  (`0x4b00 / 0x1e0`) la primera con `type != u->0` Y `0xf == u->0xf`
  (compartida por otro heroe); si NO hay compartida ->
  `checkAndFreeBoots()`; `u->0xf = -1`. Refcount manual por igualdad de
  skin.

#### checkAndFreeBoots @ELF 0x4482c (0x48 B, 34 insns)
- bl: GL_DestroyTexture, MC_knlFree
- Logica (pdc 0x5482c): por indice: si `boots[idx] != 0`: libera hasta
  0x46 (70) texturas (`ptr[1 + i*4]`), `MC_knlFree(boots[idx])`,
  slot = 0.

#### checkAndCreateBoots @ELF 0x44658 (0x1d4 B, 222 insns)
- bl: FILE_GetResourceData, MC_knlFree, createChangePaletteImage,
  createNewUnitImage, clearLocalBitmap
- Logica (pdc 0x54658): carga perezosa: `malloc(0x1f0)` + memset;
  `FILE_GetResourceData` del paquete; formato v1 (`hdr==1`: u16 count +
  entries byte-length) vs v0 (iterativa); recorre partes por heroe
  (`count_table[idx*2]`), copia nombres a offsets `0x11c + i*3` del
  struct y crea imagenes con cambio de paleta
  (createChangePaletteImage/createNewUnitImage). Parser de resource
  binario 1:1 — portar contra ASM (pdc con artifacts de signo).

#### drawMainMenuHelp @ELF 0x3ecb0 (0x1c8 B, 180 insns)
- bl: drawGameUIWidthBox, GRP_SetColor, GL_SetFontType, GL_DrawString,
  drawGameUIBox, GRP_SetAlpha, GRP_FillBox, drawGameInfo, drawSimpleText,
  GRP_DrawImage, drawCancelButton
- Logica (pdc 0x4ecb0): pantalla de ayuda del menu principal: caja
  principal + widthbox de titulo, texto localizado con
  `GL_SetFontType`, columnas de controles via `drawGameInfo` (el
  overlay de 6 filas verificado en u40), imagen ilustrativa y
  `drawCancelButton`. Reutiliza piezas ya portadas.

### DUNGEONS ESPECIALES

#### drawPowerDungeonMenu / drawSetDungeonMenu @ELF 0x403c4 / 0x40254
(0x170 B, 155 insns CADA UNA — gemelas exactas)
- bl: drawDarkBackground, drawGameUIBox, GRP_SetColor, GL_SetFontType,
  GL_DrawString, drawSimpleText, GRP_DrawBox, getLocalizedString,
  drawGameUIWidthBox, drawCancelButton
- Logica (pdc 0x503c4 / 0x50254): mismo layout: fondo oscuro, caja UI,
  titulo localizado, caja de descripcion, 1 caja de opcion + boton
  cancelar. Difieren solo en strings/ids de localizacion. Port: un
  helper con params.

#### powerDungeonMenuTouch / setDungeonMenuTouch @ELF 0x4000c / 0x400e0
(0xd4 B, 88 insns — gemelas)
- bl: getTouchEvent, readyTouchPress, closePointToRect, setPopupInfo,
  setGamePlayStatus, setGameStatusGamePlaying, play
- Logica (pdc 0x5000c): tap en `(w-100, h+0x4b, 200, 0x23)` (caja
  inferior): popup de confirmacion con texto condicional a 3 flags
  (coste/entradas); tap en `(w-0x1f, 0, 0x1f, 0x1f)` (cancelar):
  `setGamePlayStatus(2); setGameStatusGamePlaying(1); play(0x1b, 0)`.
  Retorna popup params.

#### freePigDungeonInfo @ELF 0x261dc (0x90 B, 58 insns)
- bl: setUnitStatus, removeQuestReceiveData, endEvenPlayTime,
  setPopupType, setGamePlayStatus, setGameStatusGamePlaying
- Logica (pdc 0x361dc): salida de dungeon especial: restaura pos del
  heroe (`u->0x92/0x94` desde globals), `setUnitStatus(u, 0)`, reset de
  contadores (0 y `u->0x14a = 0`), constante `0xa5` a global de estado,
  `removeQuestReceiveData(); endEvenPlayTime(); setPopupType(0);
  setGamePlayStatus(2); setGameStatusGamePlaying(0)`.

#### saveUseFreePowerDungeon @ELF 0x49fd8 (0x30 B, 18 insns)
- bl: getCurrentTime, saveJoypad2File
- Logica (pdc 0x59fd8): `getCurrentTime()` a 3 globals + flag 0 y
  `saveJoypad2File()` — persiste el uso del dungeon gratis (cooldown
  por fecha).

### CARGA/GESTION IMAGENES (tablas de texturas)

#### freeOpenImgs @ELF 0x60398 (0x34 B, 25 insns)
- bl: GL_DestroyTexture · 7 slots (0x1c = 7*4) + reset de puntero.

#### freePlayingImgs @ELF 0x60454 (0x38 B, 27 insns)
- bl: GL_DestroyTexture · 74 slots (0x128 = 74*4) + reset. Gemelos del
  patron freeEmoticonImgs (u39); llamados por freeGamePlayingImgs
  (u40).

### OTROS

#### getNumberWidthCount @ELF 0x6bc90 (0x1e B, 14 insns)
- bl: ninguno (`__divsi3` inline)
- Logica (pdc 0x7bc90): cuenta digitos decimales de `n` con bucle de
  division (`n = n/10` hasta 0). El `n-1|n` inicial es artifact del
  pdc; semantica = longitud decimal. Pura (golden).

#### getWeaponStylePointIdx @ELF 0x5b84c (0x30 B, 24 insns)
- bl: ninguno · epilogo tail-branch `b 0x5b088` (helper/comun fuera de
  INDEX — artifact anotado, verificar dato vs logica al portar)
- Logica (pdc 0x6b84c): `w = *g_weapon; if (w < 0) return -1;`
  `return table[w] + w * 5;` Indice de punto de anclaje del estilo de
  arma (tabla por arma + stride 5). Pura.

## 4. Quirks y decisiones para el port

1. **gameMenuPaint @0x520d6**: 2da jumptable critica (con
   handlePressButton @0x447a8). Decodificar tabla uhi de ~0x26 casos
   desde el ELF antes del port del menu in-game.
2. Boots: refcount manual (freeMyBoots busca skin compartida), parser
   de resource v0/v1 — portar contra ASM.
3. Menus de dungeon: gemelas draw/touch (155/88 insns) — helper
   parametrizado en port; salida freePigDungeonInfo restaura estado de
   juego completo (incluye constante 0xa5 y removeQuestReceiveData).
4. free*Imgs: mismo patron loop+GL_DestroyTexture; sizes 7/74/9 slots.
5. getWeaponStylePointIdx y updateAllPet (u39) terminan en tail-branch
   a helpers fuera de INDEX — probable padding/comun del pool; no
   portar como llamadas.
