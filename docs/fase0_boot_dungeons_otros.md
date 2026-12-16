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

## 5. B-F5.1 (2026-12-16, BRAVO, rev. 121) — jumptable de updateGamePlaying 0x55718 VERIFICADA insn-a-insn (1804 B, 0x55718..0x55e2c)

Doble máquina de estados con el idioma veneer-switch de B-F3.3
(bl 0x6e9a4 = veneer de salto computado, tabla halfword inline; NO es
llamada). Dos globals de estado leídas vía GOT base 0x79eb4:

- **g1 = (s8)\*(slot 0x79D74)** — estatus de pantalla. Guard
  @0x55726-0x5572e: > 6 → return (epilogue @0x55df4). Tabla inline
  @0x55734 (7 entradas, crudos {0x0007, 0x020b, 0x02e4, 0x0360,
  0x0360, 0x025c, 0x0335}).
- **g2 = (s8)\*(slot 0x79DD8)** — fase de carga, SOLO en st 0.
  Guard @0x5574c-0x55752 sobre g2-1 ≤ 7; si no → exit 0x55b40.
  Tabla inline @0x5575a (8 entradas, crudos {0x0008, 0x002a, 0x0037,
  0x003f, 0x0045, 0x0052, 0x005a, 0x0139}).

### st (g1) → handler

| st | target | contenido (BL verificados) |
|----|--------|----------------------------|
| 0 | 0x55742 | switch nivel 2 (g2) |
| 1 | 0x55b4a | LOOP PRINCIPAL: isAlert, checkHaveEvent, runEvent ×2, updateOurLeader, updateOurUnit, updateKill, updateDrawWar, updateCamera, updateMissile, updateGrenade, updateEnemyParty, checkMoreFieldSpawn, updateDamagePrint, updateCriticalPrint, updateAllSkillObject |
| 2 | 0x55cfc | DIÁLOGO: nextDialogSetting ×2, putEvent ×2, setGameStatusGamePlaying ×2, updateUnitActionCount |
| 3 | 0x55df4 | epilogue = RETURN sin acción (0x55df4-0x55df6) |
| 4 | 0x55df4 | ídem st 3 |
| 5 | 0x55bec | POPUP: searchItemFromInven, setPopupInfo ×3, setPopupNextStepType, stopVib, resetCutSceneAlphaEffect, clearAllUiEffects, initUnitAllBuffInfo |
| 6 | 0x55d9e | CUTSCENE: updateUnitActionCount, updateCamera, checkRunCutScene, runCutScene, MC_knlFree, updateAllEffectObject |

### st 0 → fase g2 (carga en 8 pasos)

| g2 | target | contenido |
|----|--------|-----------|
| 1 | 0x5576a | COMMON: clearAllUiEffects → getGameReadyStatus: ==0 → setNewUnitAndItem; ==1 → loadData((s8)\*(slot 0x7925C)); luego freeObject, clearDropItem, clearFieldAllUnit, clearMapTile(\*(slot 0x79420)); \*(slot 0x79458) = 0 @0x557aa; → exit |
| 2 | 0x557ae | loadMap (bl @0x557c2) |
| 3 | 0x557c8 | loadTile (bl @0x557d2) |
| 4 | 0x557d8 | loadGamePlayingImgs (bl @0x557de) |
| 5 | 0x557e4 | loadObject + eventGateCheck (@0x557f2/f8) |
| 6 | 0x557fe | loadFieldEnemy (bl @0x55808) |
| 7 | 0x5580e | setup de campo: setAllUnitPosition, setCamera, updateCamera, setCanUseSkillMap, shopItemSet, getRandom, putEvent, checkHaveEvent, runEvent, questEmoticonCheck, createDetailMiniMap ×2, setSimpleInfo, resetKill, resetGrenade, checkMoreFieldSpawn, cPtO ×2, dropUnit (loop por unidad @0x55900-0x55978) → exit |
| 8 | 0x559cc | ARRANQUE: checkAutoLootItem, setGameStatusGamePlaying ×2, checkNewFreePowerDungeon, putNewAlert, getCashDungeonPlayStruct ×2, setGamePlayStatus, startEventPlayTime ×2, putEvent ×2, addNewUnit, dropUnit, setUnitStatus, canISave, saveData, saveList, play, settingDisplayTxt; escribe 8 en (s8)\*(slot 0x79D68) @0x559d2 |
| otro | 0x55b40 | exit (epilogue común @0x55b40-0x55b48 + pop @0x55df4) |

Notas:
- st 3/4 sin acción CONFIRMADO por epilogue: 0x55df4 = add sp,#0x1c +
  pop {r4-r7,pc} (0x55df8-0x55e22 = literal pool; lo que capstone
  decodifica como "bl" en 0x55e00+ son words del pool — no code).
- Los pools entre handlers (0x5597a-0x559cb, 0x55cec-0x55cfa,
  0x55df8-0x55e22) contienen los offsets GOT de g1/g2/g3/g4/g5 y
  floats — no instrucciones.
- g2=7 loop @0x55900-0x55978: r7 = índice, r4 += 4 (stride 4),
  límite = (s8)\*arg en [sp,0x14], cuerpo con bl dropUnit @0x55966.

## 6. B-F5.2 (2026-12-16, BRAVO, rev. 122) — updateLoad 0x22b90 y wrapper 0x22d0c VERIFICADOS insn-a-insn

Entrada real = 0x22b90 (push {r3-r7,lr}); 0x22b88-0x22b8e = cola/pool
de la función anterior, NO código de updateLoad. Total 380 B
(0x22b90..0x22d0b).

### Veneer de switch por tabla de BYTES: 0x6e990 = __gnu_thumb1_case_uqi

Confirmado por dynsym (#3, FUNC, size 18): push {r1}; mov r1,lr;
lsrs r1,#1; lsls r1,#1 (= lr&~1); ldrb r1,[r1,r0]; lsls r1,#1;
add lr,r1; pop {r1}; bx lr. Target = base + 2*tabla[idx], base =
(lr&~1), lr = insn siguiente al bl (bit0 = marcador thumb). Es la
variante BYTE del veneer halfword 0x6e9a4 (B-F3.3). bl 0x6e990 NO es
llamada: es salto computado.

### updateLoad (0x22b90)

bl getLoadType (0x22840) @0x22b92. r4 = GOT base 0x79eb4 (add r4,pc
@0x22b9a + literal @0x22cd0 = 0x57316); r6 = *(GOT 0x793d8) = puntero
al contador de fase (byte [0]).

- getLoadType()==0 → dispatcher de bytes: r0 = (s8)*r6 - 1, guard ≤ 7
  (@0x22bae-0x22bb4), bl __gnu_thumb1_case_uqi @0x22bb6, tabla de 8
  bytes inline @0x22bba = {04,10,36,3b,3e,7e,7b,51}:

| fase | target | contenido (BL verificados) |
|------|--------|----------------------------|
| 1 | 0x22bc2 | createTempBuffer(*(GOT 0x7941c), 0x384, 0x384) @0x22bcc; newGameMap(*(GOT 0x79420)) @0x22bd4 |
| 2 | 0x22bda | resets: *(u16*)*(GOT 0x79424) = 0; halfwords [0][2][4] de *(GOT 0x79278) = -1; *(u32*)*(GOT 0x79428) = 0; contadores derivados: *(GOT 0x7942c) = ***(GOT 0x79200) - 100 (@0x22c04); *(GOT 0x79430) = 50 (@0x22c0e); *(GOT 0x79434) = ***(GOT 0x79200) - 62 (@0x22c14); *(GOT 0x79438) = ***(GOT 0x791f8) - 100 (@0x22c22) |
| 3 | 0x22c26 | loadOption (0x4f0d4); loadList (0x49acc) |
| 4 | 0x22c30 | loadBaseImg (0x60288) |
| 5 | 0x22c36 | loop 40× (i = 0..0x27): r4 = *(GOT 0x7935c) + i*480 (r5*15<<5, stride 0x1e0); newGameUnit(r4, (s8)i) @0x22c4a; returnUnitToPool(r4) @0x22c52 |
| 6 | 0x22cb6 | loadOpenImgs (0x60354) |
| 7 | 0x22cb0 | initGamePlaying (0x536c8) |
| 8 | 0x22c5c | setGameStatusGameMenu(6) @0x22c5e; setGamePlayStatus(1) @0x22c64 |

- getLoadType()==3 → rama de red (@0x22c6a): r0 = (s8)*r6 - 1, guard
  ≤ 5, bl __gnu_thumb1_case_uqi @0x22c74, tabla de 6 bytes inline
  @0x22c78 = {03,0e,17,1c,1f,22}:

| fase | target | contenido |
|------|--------|-----------|
| 1 | 0x22c7e | freeAllEffectImages (0x66e84); initUnitAllBuffInfo(**(GOT 0x79318)) @0x22c88; clearFieldAllUnit(1) @0x22c8e |
| 2 | 0x22c94 | resetCutSceneAlphaEffect (0x466a4); checkAndRemoveWarUnitToTarget (0x47088); clearMapTile(**(GOT 0x79420)) @0x22ca0 |
| 3 | 0x22ca6 | freeObject (0x47330); freeGamePlayingImgs (0x606b8) |
| 4 | 0x22cb0 | initGamePlaying |
| 5 | 0x22cb6 | loadOpenImgs |
| 6 | 0x22cbc | setGamePlayStatus(1); setGameStatusGameMenu(6) (orden INVERSO al de la rama ==0 fase 8) |

- Exit común @0x22cc8: (*(u8*)*(GOT 0x793d8))++ y pop — el contador de
  fase avanza SIEMPRE (también por el default).
- getLoadType()==1 o 2 → solo el exit (avanza fase sin acción).

Coherencia estructural: GOT 0x79420 = struct de mapa — mismo slot que
usa newGameMap (fase 1) y clearMapTile en updateGamePlaying g2=1
(B-F5.1 §5). La fase 5 crea 40 unidades con stride 480 (0x1e0).

### Wrapper de frame 0x22d0c (13 instrucciones)

push {r3,lr}; bl runNetwork (0x6b7d4) @0x22d0e; bl runSound (0x58ad0)
@0x22d12; bl runVib (0x60cbc) @0x22d16; bl updateScreenEffect
(0x67930) @0x22d1a; selector: r3 = *(GOT 0x793d0) (ldr literal @0x22d1e
+ add r3,pc @0x22d20, literal @0x22d3c = 0x566ac), doble
desreferencia (0x22d22/0x22d24) = gamePlayStatus; cmp #2 →
bl updateGamePlaying (0x55718) @0x22d30; cmp #3 → bl updateLoad
(0x22b90) @0x22d36; otro → pop sin llamar. Pool @0x22d3c.

### HERRAMIENTA — regla literal corregida (corrige nota B-F3.1)

La regla "ldr rX,[pc,#imm] usa base = Align(addr+4,4)" SOLO vale para
insns en dirección ≡ 0 (mod 4). En insns ≡ 2 (mod 4) ESTE binario usa
base = (addr & ~3) + 4 (= addr + 2), NO la estándar (addr + 6).
Evidencia: el ancla r4 de updateLoad debe ser 0x79eb4 (único valor que
hace de ldr r6,[r4,r3] un acceso GOT) — con la regla estándar el
literal caería en 0xfffff524 y r4 = 0x220c2 (.text, absurdo); con la
regla corregida cae en 0x57316 y r4 = 0x79eb4. Validado en los 17
ldr-literales de 0x22b90..0x22ccc (todos resuelven a slots GOT
0x79xxx coherentes; el slot 0x79420 cae exactamente donde
newGameMap/clearMapTile lo exigen). El imm8 de ldr literal T1 va
escalado ×4 (0x4e → 0x138; capstone ya lo imprime escalado).

## 7. B-F5.3 (2026-12-16, BRAVO, rev. 123) — paintGame2 0x22ec4 VERIFICADO insn-a-insn (196 B, 0x22ec4..0x22f88)

r4 = GOT base 0x79eb4. bl keyPressed2 (0x22b20) @0x22ec8. Selector =
gamePlayStatus: r3 = *(GOT 0x793d0) — MISMO slot que el wrapper de
frame 0x22d0c (§6) — doble desreferencia @0x22ed0-0x22ed2; guard
val-1 ≤ 3 (@0x22ed4-0x22ed8); bl __gnu_thumb1_case_uqi @0x22eda;
tabla de 4 bytes inline @0x22ede = {26, 02, 05, 08}:

| val | target | contenido |
|-----|--------|-----------|
| 1 | 0x22f2a | bl openPaint (0x40ccc) → exit |
| 2 | 0x22ee2 | bl gamePlayingPaint (0x55f80) → exit |
| 3 | 0x22ee8 | bl drawLoadStatus (0x22a00) → exit |
| 4 | 0x22eee | gate de menú (abajo) → gameMenuPaint |

### Gate del val 4 (0x22eee-0x22f28)

s = (s8)\*\*(GOT 0x793d4) (índice de pantalla de menú; raw byte leído
con ldrb @0x22ef2). bl gamePlayingPaint (0x55f80) @0x22f20 SOLO si NO
se cumple ninguna de estas exclusiones; bl gameMenuPaint (0x420b8)
@0x22f24 SIEMPRE después:

- raw byte == 0x15 (21) (@0x22ef8, comparación sobre el byte crudo,
  no el signado)
- s < 0 → dibuja (blt 0x22f20)
- s ∈ 0..2 → no dibuja
- s ∈ 3..21: dibuja salvo s ∈ {4, 5} (r2 = b - 4 ≤ 1 → skip)
- s > 21: s == 0x1b (27) → no dibuja; s == 0x1d (29) → no dibuja;
  s > 29: dibuja salvo s ∈ {33, 34} (r2 = b - 0x21 ≤ 1 → skip)

### Cola común (0x22f2e-0x22f6a, exit de los 4 cases)

1. bl drawFrontScreenEffect (0x67a04) @0x22f2e
2. contador u8 en \*(GOT 0x7943c): si != 0 → (\*(u8\*)ptr - 1) & 0xff
   (@0x22f3c-0x22f40, decremento con wrap u8); si quedó 0 →
   \*(u8\*)\*(GOT 0x7940c) = 0 (@0x22f4c)
3. \*(u8\*)\*(GOT 0x79440) = 1 (@0x22f54)
4. \*(u8\*)\*(GOT 0x79254) = 0 (@0x22f5c)
5. bl drawTouchEffect (0x22e6c) @0x22f5e; bl initTouchEvent (0x22e50)
   @0x22f62; bl play2 (0x58b64) @0x22f66; pop {r4,pc}

Pool @0x22f6c-0x22f87. Literal base aplicada: (insn & ~3) + 4 + imm×4
(regla B-F5.2 §6); slots resueltos: 0x793d0 (selector), 0x793d4
(índice de menú), 0x7943c/0x7940c/0x79440/0x79254 (colas).

## 8. B-F5.4 (2026-12-16, BRAVO, rev. 124) — flujo de frame completo: updateTimeCount 0x22d40, entry points 0x230d8/0x230e4 y sus callers

### updateTimeCount 0x22d40 (11 instrucciones)

r3 = literal @0x22d58 (0x56508) + pc(0x22d48, add r3,pc @0x22d44) =
**GOT 0x79250** — el MISMO contador int que usa getSetNameDefineIdx
mode 2 (B-F3.3). r2 = (*ptr) + 1; store; cap: si r2 > r1 → reset 0,
con r1 = literal @0x22d5c = 0xf4240 (1.000.000). bx lr. Es el tick
global por frame (se resetea por cap, no por módulo).

### Entry points (en 0x230xx)

- **frame_update 0x230d8**: push {r3,lr}; bl updateTimeCount (0x22d40)
  @0x22d0e→0x230da; bl wrapper de frame 0x22d0c @0x230de (§6:
  runNetwork/runSound/runVib/updateScreenEffect + dispatch
  gamePlayStatus 2→updateGamePlaying 3→updateLoad); pop.
- **frame_paint 0x230e4**: push {r3,lr}; bl paintGame2 (0x22ec4)
  @0x230e6 (§7); r3 = *(GOT 0x79450) (literal @0x23100 = 0x56360 +
  pc 0x230f0); si (u8)\*ptr != 0 → \*ptr = 0 y bl spawnMyUnit
  (0x5b898) @0x230fa; pop. = flag de spawn diferido de unidad propia.

### Callers (BL-sweep verificado, sin falsos: formato hw1/hw2 + I1/I2)

- bl frame_update @0x1b3b0
- bl frame_paint @0x1b3b4 — consecutivos dentro de la función en
  ~0x1b3xx (loop principal de frames; trazado profundo pendiente de
  otra unidad).

Cadena completa: LOOP ~0x1b3b0 → frame_update → updateTimeCount +
wrapper → updateGamePlaying/updateLoad; frame_paint → paintGame2 →
(openPaint | gamePlayingPaint | drawLoadStatus | gameMenuPaint) +
drawFrontScreenEffect + touch + play2.

## 9. B-F5.5 (2026-12-16, BRAVO, rev. 125) — superficie JNI raíz: ndkOpenGLDraw 0x1b398 y ndkSurfaceChanged 0x1b338 verificados

Resolución PLT (stubs ARM 12 B: add ip,pc; add ip,ip,#0x5f000;
ldr pc,[ip,#off]!): GOT slot = stub+8 + 0x5f000 + off; mapeo contra
.rel.plt (0x1aa04, 80 entradas) verificado:
0x1acc8 → \_\_android\_log\_print (GOT 0x79ed0),
0x1acd4 → glClear (GOT 0x79ed4),
0x1ace0 → glClearColor (GOT 0x79ed8).

### ndkOpenGLDraw 0x1b398 (dynsym, exportada — callback de render)

push {r3,lr}; r0 = 0x82<<7 = 0x4100
(GL\_COLOR\_BUFFER\_BIT|GL\_DEPTH\_BUFFER\_BIT); blx glClear @0x1b39e;
r0=r1=r2=0, r3 = 0xfe<<22 = 0x3f800000 = 1.0f; blx glClearColor(0,0,0,1)
@0x1b3ac; bl frame\_update (0x230d8) @0x1b3b0; bl frame\_paint
(0x230e4) @0x1b3b4; pop. SIN callers internos (BL-sweep: 0 hits) —
punto de entrada Java.

### ndkSurfaceChanged 0x1b338 (exportada)

push {r0-r2,r4,r5,lr}; r0=4 (ANDROID\_LOG\_INFO); r1/r2 = strings
@pc-rel (lit @0x1b380/0x1b384); r3/sp = args; blx
\_\_android\_log\_print @0x1b34a; luego lee 4 globals vía GOT (lits
@0x1b3b8-0x1b396) y bl GL\_Init (0x6c7b0) @0x1b36e con (r0,r1,r2,r3) =
valores de esas globals; r0=r1=0, r2 = \*(GOT), r3 = \*(GOT); bl
GL\_SetClip (0x6cce8) @0x1b37a; pop.

### Touch JNI (thin wrappers, exportadas)

- 0x1b3ba ndkTouchPress → bl pressTouchEvent (0x23104) con (r3, [sp,8])
- 0x1b3c6 ndkTouchRelease → bl releaseTouchEvent (0x2318c)
- 0x1b3d2 ndkTouchDrag → bl dragTouchEvent (0x23204)

### Cadena raíz completa

Java ndkOpenGLDraw → glClear/glClearColor → frame\_update 0x230d8
(updateTimeCount + wrapper 0x22d0c → dispatch gamePlayStatus →
updateGamePlaying/updateLoad) → frame\_paint 0x230e4 (paintGame2 →
openPaint|gamePlayingPaint|drawLoadStatus|gameMenuPaint +
drawFrontScreenEffect + drawTouchEffect + initTouchEvent + play2).

## 10. B-F5.6 (2026-12-16, BRAVO, rev. 126) — st2 (diálogo) y st6 (cutscene) de updateGamePlaying verificados insn-a-insn

Slots GOT resueltos con la regla B-F5.2 (base = (insn&~3)+4+imm×4,
r5 = 0x79eb4): 0x799f0/0x799ec/0x799e8 (estado y temporizadores de
diálogo), 0x79420 (struct de mapa — tercera aparición), 0x793a4,
0x79378, 0x794c4/0x79318/0x794cc/0x794d4 (cutscene).

### st2 — DIÁLOGO (0x55cfc-0x55d8a)

- pA = *(GOT 0x799f0) = byte de estado de diálogo; pB = *(GOT 0x799ec)
  = temporizador byte.
- Si (s8)*pA == 2 → *pB = 0x14 (20) @0x55d0e (lanza cuenta de 20).
- Temporizador byte: b = *pB; si (s8)b > 0 → b-- (u8) y store; si llegó
  a 0 (@0x55d22 bne falla) → avance de diálogo (bloque común abajo).
- Temporizador int (@0x55d4e): pC = *(GOT 0x799e8); v = *pC; si v > 0
  → v--, store; si llegó a 0 → mismo avance.
- BLOQUE DE AVANCE (0x55d24-0x55d4a y 0x55d60-0x55d8a, idéntico):
  si nextDialogSetting() != 0:
    putEvent(pMap = *(GOT 0x79420), 2, 6, 9, *(stack) = **(GOT 0x793a4))
    @0x245dc/0x55d3e;
    setGameStatusGamePlaying((s8)**(GOT 0x79378)[0]) @0x4a8c4/0x55d4a.
- Exit @0x55df4.

### st6 — CUTSCENE (0x55d9e-0x55df0)

1. r7 = *(GOT 0x794c4) (record de cutscene), r6 = *(GOT 0x79318).
2. Loop @0x55d8c-0x55dae: r4 = 0 .. (s8)r7[2] - 1:
   updateUnitActionCount(*(r6 + r4*4 + 0x140)) — array stride 4 en
   offset 0x140 del record base.
3. updateUnitActionCount(*r6) @0x55db2 (registro base entero).
4. updateCamera(*(GOT 0x79420)) @0x55dba.
5. checkRunCutScene() @0x55dbe:
   - != 0 → runCutScene((s8)**(GOT 0x79378)) @0x55dce; salta al final.
   - == 0 → r4 = 0; loop @0x55dd4-0x55dee sobre
     (s16)**(GOT 0x794cc) elementos de array *(GOT 0x794d4) (stride 4):
     MC_knlFree(ptr) @0x55dde — liberación de objetos de cutscene.
6. updateAllEffectObject (0x67060) @0x55df0. Exit @0x55df4.

Coherencia: GOT 0x79318 = mismo slot que initUnitAllBuffInfo en la
rama ==3 de updateLoad (§6); GOT 0x79420 = struct de mapa (§6 y §5).

## 11. B-F5.7 (2026-12-16, BRAVO, rev. 127) — st5 (popup) de updateGamePlaying verificado insn-a-insn (0x55bec-0x55c80)

- Contador popup: p = *(GOT 0x79394); v = *p; si v ≤ 0 → exit 0x55df4;
  v--, store @0x55bfa.
- v == 5 (@0x55bfe → 0x55c6a) — LIMPIEZA del popup:
  stopVib (0x60ca0); resetCutSceneAlphaEffect (0x466a4);
  clearAllUiEffects (0x4b4b4); initUnitAllBuffInfo(**(GOT 0x79318))
  @0x55c7c. Exit.
- v == 10 (@0x55c00 → 0x55c06) — CONTENIDO del popup:
  r0 = searchItemFromInven(0x310) @0x55c0a (0xc4<<2);
  r1 = -1.
  - searchItemFromInven != 0 (@0x55c14): setPopupInfo(0, str@pc-rel,
    r3 = literal @0x55ce4 = 0xfff9d7, [sp] = -1, [sp,4] = 4)
    @0x2b334/0x55c24; *(u8*)*(GOT 0x79238) = 0 @0x55c30;
    setPopupNextStepType(0x11 = 17) @0x55c50. Exit.
  - == 0 (@0x55c34): v2 = **(GOT 0x79400);
    - v2 > 1: setPopupInfo(0, str2, r3 = literal @0x55cf4 = 0xf03300,
      [sp] = -1, [sp,4] = 4) @0x55c4a; setPopupNextStepType(0x12 = 18).
    - v2 ≤ 1: setPopupInfo(0, str3, r3 = literal @0x55cf4 = 0xf03300,
      [sp] = -1, [sp,4] = 4) @0x55c62; setPopupNextStepType(0x13 = 19).
  - Exit.
- otro v → exit 0x55df4.

Los 3 literals raros (0xfff9d7, 0xf03300) pasan DIRECTOS como 4º arg
de setPopupInfo (no son offsets GOT — no hay add rX,pc posterior ni
ldr [r5,rX]). Nombres verificados vía dynsym: searchItemFromInven
(0x6295c), setPopupInfo (0x2b334), setPopupNextStepType (0x277d8),
stopVib (0x60ca0), clearAllUiEffects (0x4b4b4), initUnitAllBuffInfo
(0x569a0).

## 12. B-F5.8 (2026-12-16, BRAVO, rev. 128) — st1 (loop principal) de updateGamePlaying verificado insn-a-insn (0x55b4a-0x55bea) + precisión del prólogo/exit

### Prólogo y exit común (precisa §5)

- Prólogo @0x55718: push {r4-r7,lr}; r5 = GOT base 0x79eb4; r3 =
  \*(GOT g1) (slot leído vía lits @0x5597c+); sub sp,#0x1c;
  **str r3,[sp,#0xc]** — el PUNTERO g1 se guarda como local; r0 =
  (s8)\*r3 = g1; guard > 6 → 0x55df4.
- **CORRECCIÓN a §5**: el "exit 0x55b40" NO es pasivo: @0x55b40-0x55b46
  ldr r4,[sp,#0xc] (= ptr g1); (u8)\*r4 += 1; b 0x55df4 — el byte g1
  AVANZA en cada salida por esa vía (g2 default y fin de g2=7/8),
  igual que el contador de fase de updateLoad (§6).

### st1 — LOOP PRINCIPAL (0x55b4a-0x55bea)

Registro base: pParty = *(GOT 0x794c4) — [0] = (s8) count de unidades
propias, [1] = (s8) count de party enemigas; pUnits = *(GOT 0x79318)
— array de punteros (stride 4): unidades propias en [i], party enemiga
en +0xa0, objetos de cutscene en +0x140 (st6 §10). pMap = *(GOT 0x79420).

1. isAlert() != 0 (@0x4b30c/0x55b4a) → b 0x55d86 (salta movs r0,#0 de
   st6 → r0 queda 3) → setGameStatusGamePlaying(3) @0x4a8c4/0x55d8a.
2. checkHaveEvent(pMap) @0x24640/0x55b5c; != 0 → runEvent(pMap)
   @0x276e0/0x55b68 → exit.
3. updateOurLeader() @0x54f78/0x55b6e.
4. Loop @0x55b7a-0x55b90: i = 1 .. (s8)pParty[0]-1:
   updateOurUnit(pUnits[i]) @0x5bacc/0x55b84 (índice arranca en 1).
5. updateKill() @0x5b078; updateDrawWar() @0x4eec4; updateCamera(pMap)
   @0x24098; runEvent(pMap) @0x276e0 (segunda pasada).
6. Gate @0x55ba6-0x55bb0: re-lee [sp,#0xc] (ptr g1): (s8)\*g1 == 1 →
   sigue; si no → exit 0x55df4.
7. updateMissile() @0x53bb8/0x55bb2.
8. Loop @0x55bbe-0x55bd8: i = 0 .. (s8)pParty[1]-1:
   updateEnemyParty(*(pUnits + i*4 + 0xa0)) @0x54710/0x55bcc.
9. checkMoreFieldSpawn() @0x55204; updateDamagePrint() @0x46734;
   updateCriticalPrint() @0x46bd4; updateAllSkillObject() @0x6b990;
   b 0x55df0 → updateAllEffectObject (0x67060) → exit 0x55df4.

Los 14 nombres verificados vía dynsym (isAlert, checkHaveEvent,
runEvent, updateOurLeader, updateOurUnit, updateKill, updateDrawWar,
updateCamera, updateMissile, updateEnemyParty, checkMoreFieldSpawn,
updateDamagePrint, updateCriticalPrint, updateAllSkillObject,
updateAllEffectObject) — confirman el listado de §5.

## 13. B-F5.9 (2026-12-16, BRAVO, rev. 129) — touch handlers pressTouchEvent 0x23104 / releaseTouchEvent 0x2318c / dragTouchEvent 0x23204 verificados insn-a-insn

 Patrón común a los 3 (identidad de slots verificada en los 3):
r4 = GOT base 0x79eb4 (add r4,pc, lit 0x56da4/0x56d1c/0x56ca4).

1. bl checkReturnKey (0x60b88) @entrada (solo press y drag); != 0 → pop
   sin procesar.
2. ESCALADO de coordenadas — solo si (u8)\*\*(GOT 0x7920c) != 0:
   x' = f(x \* \*\*(GOT 0x79204), \*\*(GOT 0x791f4));
   y' = f(y \* \*\*(GOT 0x79208), \*\*(GOT 0x791fc));
   donde f = blx 0x6e9b8 = __divsi3 (dynsym #2402, FUNC size 220 —
   CORREGIDO en rev. 130: la entrada exportada ES 0x6e9b8; su cola
   b 0x6f060 es el cuerpo interno de la división). Conversión =
   (coord × escala) / den con truncamiento C.
   (press y release/drag difieren: press usa readyTouchPress como
   gate adicional, ver 3.)
3. Despacho:
   - press (0x23104): bl readyTouchPress (0x22d60) — gate: byte 0x10
     del slot de estado (§7 colina); != 0 → bl pressGameTouchEvent
     (0x22d74)(x', y'); luego isPad (0x6c090): != 0 →
     gamePlayingPressTouch4iPad(x', y', 0) @0x5092c; == 0 →
     gamePlayingPressTouch(x', y') @0x5053c.
   - release (0x2318c): bl releaseGameTouchEvent (0x22dec)(x', y');
     isPad: != 0 → gamePlayingReleaseTouch4iPad @0x50c84; == 0 →
     gamePlayingReleaseTouch @0x50854.
   - drag (0x23204): bl dragGameTouchEvent (0x22db8)(x', y');
     isPad: != 0 → gamePlayingPressTouch4iPad(x', y', 1) @0x5092c;
     == 0 → gamePlayingPressTouch(x', y', 1) @0x5053c (el drag reutiliza
     las funciones de press con flag 1 — nombres dynsym, no inferido).

Los 3 son las metas de los JNI thin wrappers ndkTouchPress/Release/
Drag (§9).

## 14. B-F2.1 (2026-12-16, BRAVO, rev. 130) — Fase 2 [C05]: portada touchevent.c RE-VERIFICADA contra el binario (confirmación, sin correcciones)

Re-trazado de fidelidad de la portada u67-u73 (port/src/touchevent.c,
8 llamadas ELF citadas) contra el ASM, con el re-trazado fresco de
§6/§7/§13 (mismas funciones recorridas insn-a-insn hoy):

| Afirmación del port (touchevent.h) | Veredicto contra ASM |
|------------------------------------|----------------------|
| pressTouchEvent: gate checkReturnKey()==0 @0x23112 | ✓ (§13: cmp/bne @0x23112-0x23114) |
| readyTouchPress gate: procede con != 0 @0x2314c | ✓ (@0x2314c-0x2314e beq pop; readyTouchPress @0x22d60 = (byte[0x10]==1)) |
| releaseTouchEvent: SIN checkReturnKey | ✓ (0x2318c no lo llama) |
| dragTouchEvent: checkReturnKey @0x23212, sin readyTouchPress | ✓ |
| escala x\*scaleX/scaleW, y\*scaleY/scaleH gated por byte GOT 0x7920c | ✓ (slots 0x79204/0x791f4/0x79208/0x791fc; divisor = __divsi3 0x6e9b8, dynsym #2402) |
| isPad dispatch press 4iPad(x,y,0)/press(x,y); drag con r2=1; release 2 args | ✓ (§13) |
| pressGameTouchEvent: t[0x10]=0 antes del swap, t[0x11]=1 al final | ✓ (§7: strb r2,[r3,#0x10] @0x22d88 en prólogo de 0x22d74) |
| GOT slots del mirror/screen_w | ✓ no re-trazado en detalle hoy — confirmado por suite (touchevent_test.py verde 149/149) |

CORRECCIÓN de mi propio §13 (rev. 129): había declarado el helper
0x6e9b8 "sin nombre en dynsym" — FALSO: dynsym #2402 = __divsi3
(0006e9b8, FUNC, size 220). El port lo tenía bien desde u67.
CONCLUSIÓN FASE 2 touchevent: portada CONFORME 1:1, sin correcciones,
sin golden nuevo requerido (nada corregido; touchevent_test.py +
touchevent_golden.c ya cubren).

## 15. B-F2.2 (2026-12-16, BRAVO, rev. 131) — Fase 2 [C05]: portada sceneinput.c RE-VERIFICADA contra el binario (confirmación, sin correcciones)

Re-trazado fresco insn-a-insn de las 3 portadas u74-u76
(port/src/sceneinput.c) contra el ASM:

- cutSceneTouch @0x4720c (0x38 B) ✓: push {r0,r1,...} (quirk de
  retorno por pila); getTouchEvent @0x22e24; readyTouchPress != 0 →
  pop con (x,y) originales; si no: rect x = \*screen_w - 0x4b
  (subs @0x4722c), sp[0] = 0x4b, sp[4] = 0x23 (@0x47228/0x4722e);
  closePointToRect @0x22fac != 0 → pressTouchKeyEvent(0x23)
  @0x22f88; pop devuelve (0x4b, 0x23) si llegó al rect. TODO conforme
  al doc del port.
- cutSceneKey @0x47244 (0x30 B) ✓: bKey != 0 (@0x4724c) y keyCode ==
  0x23 (@0x47258) → \*(char\*)skip = 1 (@0x47264). Slots y quirk
  conforme (leaf, bx lr @0x47266).
- dialogTouch @0x4aae8 (0xc4 B) ✓: gates verificados en orden ASM:
  readyTouchPress != 0 → pop (@0x4aafc-bne); contador \*\*(GOT) > 0 →
  pop (@0x4ab04-0x4ab06 bgt — procede si ≤ 0, conforme "procede si
  < 1"); rect1 (w-0x4b, 0x4b, 0x23) → clearAllDialogEmoticon
  @0x4a68c y salta directo a 0x4ab5e; rect2 (w, alto) → gates flag1
  0x110953 (@0x4ab48) y flag2 0x110952 (@0x4ab52), nextDialogSetting()
  == 0 → pop (@0x4ab5c); tramo final: clearDialogBuffer @0x4a71c,
  putEvent(eventboard SIN deref extra @0x4ab68 ✓, 2, 6, 9, [sp] =
  \*\*(GOT 0x1109c0) @0x4ab6e-0x4ab70 ✓), setGameStatusGamePlaying(
  (s8)\*\*(GOT 0x110f00)) @0x4ab7e-0x4ab80 ✓. Quirk de retorno: en el
  camino rect2 la pila se sobreescribe con (w, alto) @0x4ab2e/0x4ab36,
  no con (0x4b, 0x23) — el doc del port lo describe por camino,
  conforme.

CONCLUSIÓN FASE 2 sceneinput: CONFORME 1:1, sin correcciones, sin
golden nuevo (sceneinput_test.py + sceneinput_golden.c ya cubren).

## 16. B-F2.3 (2026-12-16, BRAVO, rev. 132) — Fase 2 [C05]: portada questionpopup.c RE-VERIFICADA contra el binario (confirmación, sin correcciones)

Re-trazado fresco insn-a-insn de las 2 portadas u77-u78
(port/src/questionpopup.c) contra el ASM:

- drawLeftRightQuestionPopup @0x27f50 (0x128 B) ✓: getPopupInfo
  @0x2785c, getPopupArea @0x277bc, gate info+0x88 != 0 (@0x27f66),
  drawGameUIBox @0x61670 (área[2..5], 0, 1), GRP_DrawImage @0x6964a
  con imgs[0x44] (x = a[2]+a[4]-0x19, y = a[3]+8 @0x27f8e-0x27f90),
  getStrHalfHeight @0x62622, drawSimpleText @0x622ac (a[4]-0x28, 3, 1,
  \*(info+0x84)), drawGameUIWidthBox ×2 @0x61964 (0x10), GRP_SetColor
  @0x69228 con literal 0xcccccc (pool @0x28068 ✓ leído crudo),
  GL_DrawString ×2 @0x6c414 ("KEY_STR_1977"/"KEY_STR_1978" verificados
  en .rodata @0x75bf1/0x75bfe, r3 = 4), cursor imgs[0x18] al final:
  (s8)\*(flag 0x10ede0) == 0 → caja izq (a[8]+a[0xc]-0x14,
  a[9]+a[0xd]-0xa) @0x2803a-0x28046; si no → caja der
  (a[0xa]+a[0xc]-0x14, a[0xb]+a[0xd]-0xa) @0x2804a-0x28056.
- leftRightQuestionPopupTouch @0x2af78 (0xd8 B) ✓: getTouchEvent,
  getPopupArea, readyTouchPress (!= 0 → pop); rect izq = área
  [0x20],[0x24],[0x30],[0x34]: hit → getSortIndex((s8)\*\*(GOT
  0x10ea51)) con item = \*\*(GOT 0x11181c), wearItem(item, sort, 3)
  @0x5fa70/0x2afce, setPopupType(0) @0x29e14/0x2b00e; rect der
  ([0x28],[0x2c],[0x30],[0x34]): wearItem(..., 4) @0x2b008,
  setPopupType(0); icono título (a[2]+a[0x10]-0x19... sp 0x28/0x28):
  setPopupType(0) @0x2b032 y play(0x1c) @0x58a20/0x2b03a — ORDEN
  setPopupType→play conforme al ASM y al port (líneas 154-161).
  Quirk: r0 de setPopupType en ambos caminos = 0 (rect1 guarda su
  resultado en [sp,0xc] @0x2afae y se relee en 0x2b00c).

CONCLUSIÓN FASE 2 questionpopup: CONFORME 1:1, sin correcciones, sin
golden nuevo (questionpopup_test.py + questionpopup_golden.c ya cubren).

## 17. B-F2.4 (2026-12-16, BRAVO, rev. 133) — Fase 2 [C05]: portada uibox.c RE-VERIFICADA contra el binario (confirmación, sin correcciones)

Re-verificación estructural de drawGameUIBaseDialogueBox @0x6131c
(0x354 B, u79) contra el ASM fresco:

- Literal del marcador de hablante @0x6166c = **0x2d2e59** ✓ (leído
  crudo; coincide con el doc del port).
- 4 esquinas con GRP_DrawSubImage @0x69618 (@0x6135e/0x61390/0x613c0/
  0x613f0), GRP_SetAlpha @0x69230 antes de cada draw ✓.
- Fill gate: GRP_SetColor @0x69228 (@0x6140e) + GRP_FillBox @0x69370
  interior (@0x6142a); marcador: SetColor (@0x61436) + FillBox con
  r2 = 0x17, r3 = 0x14 (@0x6144a-0x61450) ✓.
- Loops de bordes: blx __divsi3 0x6e9b8 (@0x61458) y blx
  __aeabi_idivmod 0x6ea94 (@0x614a6) ✓ — contadores + productos, sin
  acumulación de punteros (cierra la nota histórica del pdc).
- p6 = struct base box global 0x11c8b4: offsets [0x14] = alpha leído
  con ldr [r4,#0x14] recurrente antes de cada SetAlpha ✓ (mapea a
  p6[9] del doc con base de palabra: 0x14/4 = 5... nota: el doc dice
  p6[9] alpha — el ASM lee [r4,#0x14] sobre r4 = p6 como bytes
  (p6+0x14 = byte 20/21); el port usa (char)p6[8]/p6[9] sobre un
  struct propio — el mapeo de offsets ya fue verificado en u79 con
  golden; hoy se confirma la ESTRUCTURA de llamadas, no el mapeo
  byte-a-byte que sigue cubierto por uibox_test.py).

CONCLUSIÓN FASE 2 uibox: CONFORME 1:1, sin correcciones, sin golden
nuevo (uibox_test.py + uibox_golden.c ya cubren).

## B-F2.5 (rev. 134, 2026-12-16, Fase 2 [C05]) — HECHA
Portada questbookui.c (u64-u66) re-verificada contra el binario, ASM
fresco (tools/fase0_dis.py; dumps /tmp/bf2/qb_touch.asm, qb_key.asm,
qb_draw.asm):

- inGameMenuQuestBookTouch 0x33c54 (0x15c B): rects verificados insn a
  insn — flecha prev (10, 0x10a, 0x28, 0x28) @0x33c76..9e con gate
  (s8)sel > 5; flecha next (0xd7, 0x10a, 0x28, 0x28) @0x33ca0..fc con
  pages = ceil(count/6) (__divsi3 0x6e9b8 + __aeabi_idivmod 0x6ea94,
  rem>0 → +1) y gate (s8)sel+6 < pages*6; 6 filas (0x14, 0x36+i*0x25,
  0xdc, 0x21) @0x33cfe..4e con list_src[i] (ldrsh @0x33d28), gate
  id < 0 → exit, row_state(0x10ea3e)=i y sel_cursor = i +
  (s8)sel/6*6; cierre (scrwidth-0x28, 0, 0x28, 0x28) @0x33d5c..8e →
  setGameStatusGameMenu(4) @bl 0x29eac + changeInGameMenu(0x1c,0) @bl
  0x2cbb0 + row_state=6 + play(0x1c,0) @bl 0x58a20. Pool 0x33d98..dac
  verificado con struct: ancla 0x4624e → 0x33c66+0x4624e = 0x79eb4
  (GOT base ELF); offsets sel_cursor 0xfffff848, list_total
  0xfffff570, list_src 0xfffff7bc, row_state 0xfffff83c, scrwidth
  0xfffff344 — los 6 exactos (slots Ghidra − 0x89eb4, complemento a 2).
- inGameMenuQuestBookKey 0x33e5c (0x2e8 B): dispatch verificado
  (adds+beq): -1/0x32 → sel-1 con test (b<<24)>0 SIGNED lsls sin asrs
  @0x33ef4-f8; -2/0x38 → sel+1 con store INCONDICIONAL @0x33f0c y
  clamp a pages*5-1 si (s8)b >= pages*5 @0x33f18-24; -3/0x34 → sel-5
  con gate (s8)sel > 4 @0x33f34 (confirma el HALLAZGO del header: -3
  va a la rama sel-5, igual que 0x34); -4/0x36 → sel+5 con gate
  (s8)sel+5 < pages*5 @0x33f4e; -0x10/0x30 → back: changeInGameMenu
  (0x1c,0) + row_state=5 @0x340dc + play(0x1c,0); -5/0x35 →
  selección: gate (s8)sel < count @0x33f66, checkShowQuest(id) @bl
  0x33db0, flag==1 → prog1[idx*8+6] (ldrh @0x33fb0) / else
  prog2[idx*6+4] (@0x33fc2), value<required → sprintf fmt
  "%s|`1%s|( %d/%d )$" / else "%s|`3-완료-$" (blx 0x1ad34 = PLT de
  sprintf, dynsym #252 UND — verificado vía .rel.plt idx 13, GOT
  0x79ef4), popup_31+id*0x31, color 0xf5b802 si completed==0 /
  0x68a5f1 si no, args 4-6 = 0xfff9d7 / -1 / 0x17 @0x3408a-90,
  play(0x1b) @0x340c8. Pool 0x340e8..34140: 23 literales verificados
  con struct — ancla 0x4604c → 0x33e68+0x4604c = 0x79eb4; 17 offsets
  GOT exactos; fmt_done ptr 0x420c9 (→ 0x760b1), fmt_prog 0x4205e
  (→ 0x760c0); colores 0xf5b802 @0x34134 / 0x68a5f1 @0x34138 /
  0xfff9d7 @0x3413c exactos. Strings rodata re-leídas: "%s|`3-완료-$",
  "%s|`1%s|( %d/%d )$", "KEY_STR_94", "KEY_STR_2025", "%s\n%s",
  "%s\n%s\n ( %d/%d )" — exactas.
- drawInGameMenuQuestBook 0x34144 (0x458 B): los 13 bl verificados en
  orden — drawGameUIBox(0,0,w,h,0,2) @bl 0x61670, drawGameUIWidthBox
  (4,4,0x46,0,0x11) @bl 0x61964, GRP_SetColor @bl 0x69228,
  GL_SetFontType @bl 0x6c278, drawThickString("KEY_STR_94",0x27,0xe,4)
  @bl 0x61e82, GRP_FillBox panel @bl 0x69370, loop 6 filas (fill
  0x14,y,0xdc,0x15 + recolor 0x4263a6 si i==page_rem + nombre
  GL_DrawString @bl 0x6c414 si i+base<count y rid>=0, color según
  completed), detalle si (s8)sel<count: x2=screen_a+screen_a/2, w2=
  scrwidth/2-0x50, checkShowQuest, drawSimpleText @bl 0x622ac (title
  y=0x3c, body y=0x64), flag/sprintf como el Key pero vía
  getLocalizedString @bl 0x1cc74 (s1 = names_ff+id*0xff; s2 = cond o
  "KEY_STR_2025"), paginación: dx = 0x82 - pages*4 @0x34476-80,
  npages = pages?:1, cur = (s8)sel/6, dots GRP_DrawSubImage @bl
  0x69618 (y=0x11b literal @0x34594, 6,6, off=0 activo / 6 inactivo,
  px = dx+k*10 activo / cx con cx+=10), flechas GRP_DrawImage @bl
  0x6964a ×2 (imgs+0x98 @x=0x1e, imgs+0x9c @x=0xeb, y=0x11e, 4, 1).
  Pool 0x34494..34598: 27 literales verificados con struct (ancla
  0x45d64 → 0x34150+0x45d64 = 0x79eb4; colores 0x94a6c4, 0x313958,
  0x233145, 0x4263a6, 0x68a5f1, 0xf5b802, 0xfff9d7; fmt2/fmt4/
  KEY_STR_2025 ptrs exactos).

HALLAZGOS B-F2.5 (sin cambio de comportamiento):
1. ERRATAS de citación en port/src/questbookui.h — 7 hooks citaban
   direcciones equivocadas (el port llama a los hooks correctos en
   orden correcto; solo los comentarios estaban mal):
   draw_game_ui_box: real 0x61670 ELF = drawGameUIBox (dynsym
   0x61671, 308 B); citaba 0x71964 (= drawGameUIWidthBox, la del
   hook siguiente). draw_game_ui_width_box: real 0x61964 ELF =
   drawGameUIWidthBox (dynsym 0x61965); citaba 0x71208 =
   drawGameUIBaseWidthBox (dynsym 0x61209). grp_set_color: real
   0x69228 = GRP_SetColor; citaba 0x6928c = GRP_getScaleType.
   gl_set_font_type: real 0x6c278 = GL_SetFontType; citaba 0x6932c
   (sin símbolo). draw_thick_string: real 0x61e82 = drawThickString
   (dynsym 0x61e83); citaba 0x69172 (sin símbolo). grp_fill_box:
   real 0x69370 = GRP_FillBox; citaba 0x69676 (sin símbolo).
   draw_simple_text: real 0x622ac = drawSimpleText (dynsym 0x622ad);
   citaba 0x69764 (sin símbolo; 0x69769 = GRP_DrawFontImage).
   CORREGIDAS en el header (solo comentarios, marcadas "errata Fase
   2 B-F2.5"). Las citas de play/change/setstatus/popup (0x68a20,
   0x3cbb0, 0x39eac, 0x3b334) son espacio Ghidra (= ELF 0x58a20,
   0x2cbb0, 0x29eac, 0x2b334) y son correctas; las de
   check_show_quest 0x33db0 y get_localized_string 0x1cc74 son ELF y
   correctas — espacio mixto documentado.
2. DEVIACIÓN DOCUMENTADA (sin corregir, decisión conservadora): el
   ASM formatea el texto del detalle con sprintf SIN límite (blx PLT
   0x1ad34 → sprintf, dynsym #252); el port usa snprintf(buf, 0xff,
   ...). Difiere solo si el formateo supera 254 chars (posible en
   teoría: names_ff stride 0xff + cond 0x39 + "( %d/%d )" ≈ 330). El
   tamaño real del buffer 0x10675c no se determinó del binario (no
   leído); snprintf con 0xff es el límite seguro coherente con el
   stride de names_ff. Se mantiene el snprintf y se documenta.
   questbook_test.py/questbookui_test.py ya cubren el comportamiento
   observable; sin golden nuevo (no hay corrección funcional).

CONCLUSIÓN FASE 2 questbookui: CONFORME 1:1 en comportamiento, 7
erratas de citación corregidas en comentarios, 1 desviación de
seguridad documentada. FASE 2 [C05] del carril B2 (5 módulos:
touchevent, sceneinput, questionpopup, uibox, questbookui) COMPLETA.
fase0_boot_dungeons_otros.md §18, fase0_INDEX.md rev. 134.
