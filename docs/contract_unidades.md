# CONTRACT — UNIDADES / PROGRESIÓN

Trazado 1:1 desde `extracted/lib/armeabi/libGameNDKLIB.so` (Ghidra = ELF + 0x10000).
Convención de anchors: `add rX, pc` → base = addr + 4 (sin alinear); `ldr rX, [pc, #imm]` → literal en ((addr+4) & ~3) + imm; literal negativo = base − (0x100000000 − lit).
Cada slot GOT citado se verificó leyendo su contenido en el binario (v2o: 2º LOAD 0x790c4..0x1062d4 → file off 0x780c4 + (vaddr − 0x790c4)).

## §1 Experiencia registrada, auto-loot y ciclo de vida básico

### setRegistExperience — 0x1d32c (Thumb)
- `r0 = value` → `strb r0, [m_bRegistExperience]`.
- Anchor: `add r3, pc` @0x1d332 → base 0x1d334; literal 0x5bf0a @0x1d338 → slot **0x7923e → 0x1066ae** (verificado).
- Callers: `initFunction` @0x22780, `loadOption` @0x4f18c.
- Semántica: flag global "experiencia registrada" persistida en options (loadOption/saveOption).

### getRegistExperience — 0x1d33c (Thumb)
- `ldrsh/ldrb r0, [m_bRegistExperience]` → return del byte 0x1066ae.
- Caller: `saveOption` @0x499a6.

### checkExperienceNotRegist — 0x1d34c (Thumb)
- **SIEMPRE return 0** (stub; cuerpo = `movs r0,#0; bx lr`).
- Callers: `fcn.000267b4` +0x732, `gameMenuPaint` @0x4213a y @0x42302.
- Interpretación: la rama "experiencia no registrada" de UI está desactivada; el flag m_bRegistExperience se persiste pero ninguna ruta de gameplay lo consulta vía esta función.

### initDropItem — 0x4eddc (Thumb)
- Memset de **stDropItem (0x1101e4)** — anchor: `ldr r3,[pc,#0x20]` @0x4edde → lit 0x2accc @0x4ee00; `add r3,pc` @0x4ede4 → base 0x4ede8 → slot **0x79ab4 → 0x1101e4** (verificado).
- Tamaño: **0x4ec bytes** (literal @0x4ee04) = **15 records × 0x54** exacto.
- Dentro del bucle de inicialización: rec[+0x00] = −1 (halfword), rec[+0x1c] = −1 (word) — sentinella "slot vacío".
- Termina con `bl setAutoLootState(0)`.
- Caller: `initFunction` @0x22746.

### setAutoLootState — 0x4edcc (Thumb)
- `r0 = value` → `strb r0, [m_bAutoLoot]`.
- Anchor (verificado con capstone): `ldr r3,[pc,#8]` @0x4edcc → lit 0x2ad22 @0x4edd8; `add r3,pc` @0x4edce → base 0x4edd2 → slot **0x79af4 → 0x1101e1** (verificado).
- Callers: `initDropItem` @0x4eddc, `checkAutoLootItem` @0x4f08e, `removeCopyItem` @0x62dae, `putItemToInven` @0x651f2, `+0x1` @0x119705.

### resetLCDInfo — 0x691c4 (Thumb)
- **SIEMPRE return 1** (`movs r0,#1; bx lr` — stub).

## §2 Búsqueda de unidades, pool y grupos

Estructura central: array de unidades en **directPoint (0x1119fc)** — 40 records de **0x1e0 bytes** (stride verificada: incrementos 0xe1+0xff). Campos del record: **+0x02** = type (halfword; valor ≤ 0xe = record vacío), **+0x92** = pos x (halfword, píxeles), **+0x94** = pos y (halfword). Helper **cPtO (0x60d10)** = `(s16)(v / 0x12)` — convierte píxeles a coords de tile (celda de 18 px).

### searchUnit — 0x491e4 (Thumb)
- Busca por **type**: barrido de 40 records; `ldrh r4,[rec+2]`; si `(s16)type <= 0xe` → trata como vacío (type=0); si `type == arg1` → return **rec base** (`directPoint + i*0x1e0`, `i*15<<5`); agotado → return 0.
- Anchor: `ldr r3,[pc,#0x34]` @0x491e6 → lit 0x3016e @0x4921c; `add r3,pc` @0x491ea → base 0x491ee → slot **0x7935c → 0x1119fc** (verificado; slot compartido con searchUnitByPos).
- Callers: `checkDialogHeadAndEmoticon` @0x4a286, 0x4a4e6, 0x4a5d2.

### searchUnitByPos — 0x49220 (Thumb)
- Busca por **posición**: barrido de 40 records; `cPtO(ldrsh [rec+0x92]) == arg1 && cPtO(ldrsh [rec+0x94]) == arg2` → return rec base; agotado → 0.
- Anchor: `ldr r3,[pc,#0x44]` @0x49222 → lit 0x30130 @0x49268; `add r3,pc` @0x49228 → base 0x4922c → slot **0x7935c → 0x1119fc** (verificado).
- Callers: `checkDialogHeadAndEmoticon` @0x4a2e2, 0x4a542, 0x4a62c.

### removeUnitFromGroup — 0x47d78 (Thumb)
- Args: (groupIdx, slot, doReturnUnit). Estructuras: **unitIndex (0x11181c)** = u32[(group*0x28)+slot] — 40 entradas por grupo; **unitIndexCount (0x111818)** = byte[groupIdx].
- Si `arg3 != 0`: `returnUnitToPool(unitIndex[group*0x28 + slot])`.
- Compactación: bucle desplaza a la izquierda `unitIndex[group*40 + j-1] = unitIndex[group*40 + j]` para j = slot+1..count-1 (stride u32); luego `unitIndexCount[group] = count-1` (byte).
- Anchors (verificados): `ldr r4,[pc,#0x58]` @0x47d7a → lit @0x47dd4; `add r4,pc` @0x47d80 → **GOT base 0x79eb4**; offset 0xfffff464 → slot **0x79318 → 0x11181c**; offset 0xfffff610 → slot **0x794c4 → 0x111818** (ambos verificados).
- Caller: `deleteGroupUnit` @0x490ea.

### returnUnitToPool — 0x46d64 (Thumb)
- Devuelve la unidad al pool: cadena de 12 frees con r0 = unidad (dirs verificadas por capstone): freeMyHead 0x58f80, freeMyBody 0x58fd8, freeMyHelmet 0x58f28, freeMySword 0x59030, freeMyShield 0x59084, freeMyArmor 0x59140, freeMyRighthand 0x59194, freeMyLefthand 0x591e8, freeMyBoots 0x5923c, freeMyEtclayer 0x59780, freeMyAnim 0x590d8, clearMyField 0x58cd8.
- Termina: `g_nFreeMemory (0x10670c) = 0` — anchor: lit 0x326a2 @0x46dbc; base 0x46db6 → slot **0x79458 → 0x10670c** (verificado).
- Callers: 0x22732, 0x22c52 (init), 0x470a4, 0x47a7a, 0x47d94 (removeUnitFromGroup), 0x49190, 0x53734, 0x5bd4a.

### setGameReadyStatus — 0x479e0 (Thumb)
- `r0` → byte **m_byGPlayReadyStatus (0x1101e0)** — anchor: lit 0x31fca @0x479ec; base 0x479e6 → slot **0x799b0 → 0x1101e0** (verificado).
- Callers: `setLoadType` +0x7c, `setGameStatusGamePlaying` +0xa2.

### resetMapBoard — 0x2366c (Thumb)
- Args: (mapBoard*, x, y). Escribe en el struct: byte **+0x5155** = x, byte **+0x5156** = y, halfword **+0x5158** = 0x12*x, halfword **+0x515a** = 0x12*y (literales directos leídos del pool: 0x5155/0x5158/0x5156/0x515a @0x2368c..0x23698 — offsets de struct, no GOT). Offsets corroborados por checkPositionMove (ldrsb [board+0x5155]) y setNewFreeMove (ldrsh [board+0x5158/+0x515a]).
- Termina con `bl clearUnitPosition (0x23624)`; caller `loadMap` @0x25c48.
- QUIRK: coord en bytes + copia en halfwords pre-multiplicada por 18 (el board guarda tile y pixel-sync).

## §3 Carga de campo, posiciones y unidad nueva

Grupos (corroborado aquí): `unitIndex (0x11181c)` = u32[3 grupos × 40], stride de grupo **0xa0**; `unitIndexCount (0x111818)` = byte[3] (grupo 0 = nuestros, 1 = enemigos, 2 = NPC/otros).

### clearFieldAllUnit — 0x47a54 (Thumb)
- Args: (mode). flag = `mode >= 1` (`subs r3,r0,#1; sbcs r0,r3` — verificado con capstone; ojo: r0 sigue siendo `mode` en el sbcs).
- Bucle de 3 grupos (stride 0xa0): **CORRECCION u532 (semántica invertida en esta línea)**: el grupo 0 se limpia cuando flag != 0 y se PRESERVA cuando flag == 0 (`bne 0x47a72` → bloque de borrado 0x47a82; `b 0x47a74` → salta a 0x47a98). El texto previo decía "si es el grupo 0 y flag != 0 → se preserva" — invertido. Callers corroboran: `updateGamePlaying` @0x55798 pasa mode=0 (preserva al grupo propio, limpia enemigos/NPC), `updateLoad` @0x22c8e pasa mode=1 (borra los 3 grupos). Si no: `returnUnitToPool(unitIndex[g][j])` para j < `(s8)unitIndexCount[g]` (ldrsb, leído UNA vez antes del bucle), luego `unitIndexCount[g] = 0` (byte).
- Termina: `spawnUnit (0x110020) = 0`.
- Anchors (verificados): unitIndex lit 0x318b6 @0x47aac, base 0x47a62 → slot **0x79318**; unitIndexCount lit 0x31a3a @0x47ab0, base 0x47a8a → slot **0x794c4**; spawnUnit lit 0x31edc @0x47ab4, base 0x47aa8 → slot **0x79984 → 0x110020**.
- Callers: `setLoadType` +0x62, `updateLoad` @0x22c8e, `updateGamePlaying` @0x55798.
- Semántica: **CORRECCION u532 (invertida)** — `mode == 0` limpia SOLO enemigos/NPC (preserva el grupo 0/nuestros); `mode != 0` limpia los 3 grupos.

### loadFieldEnemy — 0x47ab8 (Thumb)
- Args: (board*). Pone a 0 treinta halfwords: `for i in 0..29: *(s16*)(board + 0x523e + i*0xa) = 0` (literal directo 0x523e @0x47ad4 verificado; stride 0xa, cota 0x12c = 0x96<<1).
- Caller: `updateGamePlaying` +0xf0. Semántica: resetea el estado por-celda del campo enemigo (30 registros de 0xa con halfword de estado en +0).

### setAllUnitPosition — 0x474a0 (Thumb, ~0x12e bytes hasta el pool 0x475d0)
- Args: (board*). Dos bucles: grupo 2 (count byte `unitIndexCount[2]`, recs en `unitIndex + 0x140`) y grupo 1 (`unitIndexCount[1]`, `unitIndex + 0xa0`); por record: `setUnitMapObjPosition (0x235d0)(board, cPtO(rec+0x92), cPtO(rec+0x94), (s8)rec[0], sp0=1)`.
- Luego `checkGatePos (0x47364)(unitIndex[0])` — el héroe.
- Héroe: si `ldrsh[hero+0x92] >= 0` → x = cPtO(hero+0x92), y = cPtO(hero+0x94), type = (s8)hero[0]; si no → x = `(byte)board[0x5155] >> 1`, y = `(byte)board[0x5156] >> 1`. En ambos: `dropUnit (0x238cc)(board, x, y, type, sp0=1)`.
- Termina: `putEvent (0x245dc)(board, 2, 0, x, y)` con x/y = cPtO de la pos del héroe.
- Anchors (verificados): unitIndex lit 0x31e6c @0x475d0, base 0x474ac → slot **0x79318**; unitIndexCount lit 0x3200e @0x475d4, base 0x474b6 → slot **0x794c4**; literales de board 0x5155/0x5156 @0x475d8/@0x475dc.
- Callers: `runCutScene` +0x53a, `updateGamePlaying` +0xfc, `createEventBoss` @0x5c014.

### newGameUnit — 0x58c80 (Thumb) — PORTADA u529 (unitpool_new_game_unit)
- Args: (unit*, type). Inicializa un record de unidad nuevo:
  - words +0x14, +0x18, +0x1c, +0x20, +0x24, +0x28 = 1 (seis flags de capa/estado activos); byte +0x11 = 0.
  - bytes +0x2c = 1, +0x2d = 1, +0x2e = 0; byte +0x83 = 9; word +0x88 = 0, **WORD +0x8c = 0xa** (CORRECCION u529: el contrato decía "byte +0x8c = 0xa", pero el asm hace `str r5,[r4,#4]` @0x58caa — store de WORD que también deja a 0 los bytes +0x8d/+0x8e/+0x8f), bytes +0x96 = 0, +0x97 = 0; byte +0xc8 = 0xff.
  - byte +0x00 = type (arg2); halfword +0x90 = 1; words +0xc0 y +0xc4 = 0.
  - `comboCount (0x11c48c) = 0` (byte) — anchor: lit 0x20f70 @0x58cd4, base 0x58cbc → slot **0x79c2c → 0x11c48c** (verificado).
- Caller: `updateLoad` +0xba.

### setHeroStartPos — 0x58db4 (Thumb)
- Posición inicial del héroe: `unitIndex[0]` → halfword +0x92 = 0x120 (px), halfword +0x94 = 0x1c2 (px) — tiles (16, 25) con celda de 18 px; byte +0x97 = 4 (dirección); `nextFieldMap (0x110efc) = 1` (halfword).
- Anchors (verificados): unitIndex lit 0x2055a @0x58de0, base 0x58dbe → slot **0x79318**; nextFieldMap lit 0x2054e @0x58de4, base 0x58dda → slot **0x79328 → 0x110efc**.
- Caller: `setNewUnitAndItem` @0x4d92a.

### setUnitDirection — 0x58de8 (Thumb)
- `(unit, dir)` → `unit[0x97] = (byte)dir`. Helper de 2 instrucciones; callers @0x47910, 0x25390, 0x42670, 0x47474, 0x4bdfe, 0x54534+.

### Auxiliares geométricos (referencia)
- `withinRange (0x47ad8)` = `(a-c)² + (b-d)²` (distancia²).
- `closeUnitBetween (0x47b30 aprox)` / `closeUnitBetweenP` / `closeUnitBetweenO`: distancia² entre rec+0x92/+0x94 de dos records (con cPtO en la variante P).

## §4 Spawn de unidades-blade y layout de joypad (iPad)

### spawnMyUnit — 0x5b898 (Thumb, ~0x230 bytes)
- Spawnea las unidades invocadas por el blade equipado. Caller: `paintGame` @0x230fa.
- Gates: `selectBlade (0x7d808)` byte >= 0 Y `bladeCoolTimeCounter (0x11bbf4)` (s16) <= 0.
- Datos: `BLADE_SUMMON_DATA (0x100418)` — records de 0xa por blade; **u16 @`+selectBlade*0xa+2` = TIPO/MONSTER-ID pasado a `addNewUnit(tipo, 0)` @0x5b982 (verificado insn a insn: r0 = (s16)[sp,#0x10] @0x5b97e; corrección u-BM5.44 — la versión anterior de esta línea lo llamaba "nº de unidades", error)**. El NÚMERO de unidades a invocar es `(s8)(u8)getBladeDataValue(selectBlade, 1)` @0x5b8dc-ea/0x5b96c-70 (bound del loop @0x5ba54-5e); el coste por unidad es `getBladeDataValue(selectBlade, 8)` @0x5b8d6.
- Fase 1 — retirar unidades existentes del grupo 0: bucle hacia atrás sobre `unitIndex[0][i]` (count = byte unitIndexCount[0]); por cada una: `setDamagePrint(8, rec+0x92, rec+0x94+0x28, 8)` (cartel de daño "8") y `deleteUnit(0, (byte)rec[0])`. Luego `unitIndex[0](héroe)->+0x24 -= v` (descuento por unidad retirada).
- Fase 2 — invocar: `for i in 0..n-1: u = addNewUnit(tipo, 0)`; si ok: `resetOurUnitStat(u, s16@var)`, `dropUnit(fieldMap (0x116508), cPtO(hero+0x92), cPtO(hero+0x94), (byte)u[0], 0)`, `setUnitStatus(u, 0)`, `createParticleObject(u, 2, 1, 0, 0)`; stats desde `getBladeDataValue(selectBlade, k)`:
  - k=5 → u+0x1c = u+0x20 = v
  - k=3 → u+0x38 = u+0x40 = v
  - k=7 → u+0x83 = v (byte)
  - k=4 → u+0x70 = v (halfword)
  - k=6 → u+0x18 = v; **u+0x14 = v*v** (QUIRK: campo cuadrado, verificar semántica daño/HP en A/B)
  - k=0 → u+0x1d8 = u+0x1da = v (halfwords)
- Cierre: `bladeCoolTimeTotalCounter (0x7d806) = 0x12c` y `bladeCoolTimeCounter (0x11bbf4) = 0x12c` (halfwords; cooldown 300 frames).
- Anchors (TODOS verificados): GOT base r6 = **0x79eb4** (lit 0x1e610 @0x5ba74, base 0x5b8a4); slots: selectBlade 0x7958c, unitIndex 0x79318, bladeCoolTimeCounter 0x7989c, BLADE_SUMMON_DATA 0x795bc, unitIndexCount 0x794c4, fieldMap 0x79420, bladeCoolTimeTotalCounter 0x79898.

### resetJoyPad4iPad — 0x4fa8c (Thumb)
- Si `isPad()` (byte `g_bScreenScale (0x1ec180)` != 0): inicializa EN PARALELO `joypadData (0x10fe1c)` y `JOYPAD_DATA (0x10fe7c)` con la misma tabla de valores pero offsets propios de cada struct (QUIRK: layouts no idénticos, p.ej. el campo SCRHEIGHT−0x2d cae en +0x10 de joypadData y +0x1c de JOYPAD_DATA).
- Tabla: +0 = 0x50 (**CORRECCION u535: store WORD `str` @0x4faa6-8, no byte**); +4 = SCRHEIGHT−0x50; +8 = 1; +0xc = SCRWIDTH−0x3c; SCRHEIGHT−0x2d (ver arriba); +0x18 = SCRWIDTH−0xe6; 1 en +0x14/+0x20/+0x2c/+0x38/+0x44/+0x50/+0x5c; +0x24 = SCRWIDTH−0xa8; +0x28 = SCRHEIGHT−0x32; +0x30 = SCRWIDTH−0x93; +0x34 = SCRHEIGHT−0x69; +0x3c = SCRWIDTH−0x69; +0x40 = SCRHEIGHT−0x93; +0x48 = SCRWIDTH−0x32; +0x4c = SCRHEIGHT−0xa8; +0x54 = SCRWIDTH−0x32; +0x58 = SCRHEIGHT−0xd4; el resto de 1s como arriba. Los bytes "1" son las escalas que consume resetJoyPadTouchdata4iPad. **Añadido u535 (store completo verificado): JOYPAD_DATA +0x10 = SCRHEIGHT−0x3c** (`str r5,[r3,#0x10]` @0x4fac4), no listado antes.
- Termina `loadJoypadFromFile()` (sobreescribe si existe "joypadData" guardado). Caller: `initGamePlaying` @0x5399c.

### resetJoyPadTouchdata4iPad — 0x4fb5c (Thumb)
- Rellena `joypadTouchData (0x10fddc)`: 8 botones × par (w,h) en +0x00..+0x3e; cada tamaño = `calcScaledSize(GL_GetImage*([gamePlayingImg (0x11c670)+0xfc] o [+0x78]/[+0x50]/[+0x7c]), joypadData[+8/+0x14/+0x20/+0x2c/+0x38/+0x44/+0x50/+0x5c])`. **CORRECCION u535 (punteros exactos, verificados insn a insn):** los pares leen `gamePlayingImg[0x47]` (= `*(gpi+0x11c)`, es `[gpi+0xfc]+0x20`), `[0x1e]` y `[0x14]`; tras `adds r6,#4` @0x4fbc6 los pares 4-8 leen `gamePlayingImg[0x20]` (= `*(gpi+0x80)`, el "+0x7c" es relativo al puntero YA incrementado). Los getters GL_GetImage* son 0x6cc9a = `[img+0x14]` (width) y 0x6cc9e = `[img+0x18]` (height).
- Callers: `gameMenuPaint` @0x42746, `controlCustomTouch` @0x50376/0x5040c, `loadPlayingImgs` @0x60430.

## §5 Serialización de unidad (save/load)

Esquema EXACTO de la unidad serializada (write order = read order; offsets del record de unidad):

### writeDataUnit — 0x5a8f6 (Thumb)
Caller: `saveData` @0x4cff2.
1. s16 +0x02, s16 +0x04, u8 +0x06, u8 +0x07, s16 +0x08
2. u8 +0x0a..+0x11 (8 bytes consecutivos)
3. s32 +0x1c, +0x20, +0x24, +0x28
4. u8 +0x2c, +0x2d, +0x2e
5. s16 +0x30
6. s16 +0x6e, +0x70, +0x72, +0x74, +0x76, +0x78, +0x7a, +0x7c, +0x7e, +0x80 (10 halfwords consecutivos)
7. u8 +0x82, +0x83, +0x84
8. s32 +0x88, +0x8c
9. s16 +0x90, +0x92, +0x94
10. u8 +0x96, +0x97
11. s32 +0xc0, +0xc4
12. `writeDataBuff` × **11** — records de **0xc bytes** en unit +**0xdc** + i*0xc
13. `writeDataBuff` × **6** — unit +**0x160** + i*0xc
14. `writeDataBuff` × **4** — unit +**0x1a8** + i*0xc (cierre de 3 bloques buff/equipo, stride 0xc confirmado en los tres bucles)

### readDataUnit — 0x5aace (Thumb)
Caller: `loadData` @0x4da28. Espejo exacto del esquema anterior con `readDataShort/Byte/Int/Buff` (mismos offsets, mismo orden, mismos 3 bucles 0xc-stride en +0xdc/+0x160/+0x1a8).
- Recarga de capas visuales tras leer, con gate `campo != -1` (prueba `campo + 1 != 0`):
  - `(s16)[+4]` → loadMyAnim; `(s16)[+8]` → loadMyBody; u8 +0x07 → loadMyHead; +0x06 → loadMyHelmet; +0x0a → loadMySword; +0x0b → loadMyShield; +0x0c → loadMyArmor; +0x0d → loadMyRighthand; +0x0e → loadMyLefthand; +0x0f → loadMyBoots; +0x10 → loadMyEtclayer.
- Coherencia con el record: +0x02/+0x04 = posición, +0x06/+0x07 = helmet/head id, +0x08 = body id, +0x0a..+0x10 = sword/shield/armor/righthand/lefthand/boots/etclayer, +0x11 = ?, +0x92/+0x94 = pos px (no serializada aquí — se recalcula), +0x96/+0x97 = flags/dirección.

## §6 Retorno del héroe a pueblo (fin de dungeon)

### goBackTownHero — 0x55e24 (Thumb, ~0x130 bytes)
Caller: `gamePlayingPaint` +0x676 y `updateGamePlaying` @0x565f6 (ruta de salida de mapa).
1. `hero = unitIndex[0]`; `getCashDungeonPlayStruct (0x50d90)` → byte = 0; `endEvenPlayTime (0x261c8)`.
2. `nextFieldMap (0x110efc) = 0`; `cOtP (0x60d04)(0x1b)` → hero+0x92 = px(27); `cOtP(0x23)` → hero+0x94 = px(35) (posición de entrada del pueblo, tiles 27/35 ×18).
3. `setUnitStatus (0x58df0)(hero, 0)`; `specialBattleNumber (0x110a1f) = 0xff` (byte); **hero+0x1c = hero+0x20 y hero+0x24 = hero+0x28** (HP/MP actuales = máximos — curación al volver).
4. `mapType = (s16)MAP_DATA (0xbe2d6)[(s16)currentFieldMap (0x110efe)]` (records de 0x24, type en +0):
   - type ∈ {5, 2, 6} (pueblo/seguro): `pigMapStatus (0x110a16) = 0`; `questData (0x110dae)[0x14a] = 0`; `lastAskedQuest (0x110af4) = 0xa5`; `removeQuestReceiveData (0x46ca4)(0xa5)`; si type == 6 → `checkDefenseMode (0x53bb4)`.
   - otro (dungeon): **penalización de salida** — `myMoney (0x110aec) = myMoney/5` vía `resetMyMoney (0x60e54)(money/5, 1)`; y `hero->+0x88 += hero->+0x88 / (-10)` (i.e. campo −10%, idiv por −10 verificado).
5. Reconvocar al grupo: `for i = 1; i < (s8)unitIndexCount[0]; i++` (ldrsb — count con signo): `rec = unitIndex[0][i]`; `rec->+0xc9 = (byte)hero[+0xca]`; `rec->+0xcc = (s32)hero[+0xd0]`; `setUnitStatus(rec, 0)`.
6. `setGamePlayStatus (0x22850)(2)`; `setGameStatusGamePlaying (0x4a8c4)(0)`; `play (0x58a20)(0x1b, 0)`; `loadAutosaveFlag (0x106738) = 1` (byte).
- Anchors (TODOS verificados): GOT base r5 = **0x79eb4** (lit 0x24084 @0x55f50, base 0x55e30); slots: unitIndex 0x79318, nextFieldMap 0x79328, specialBattleNumber 0x79398, MAP_DATA 0x79508, currentFieldMap 0x79324, myMoney 0x79380, unitIndexCount 0x794c4, pigMapStatus 0x7953c, questData 0x7949c, lastAskedQuest 0x7937c, loadAutosaveFlag 0x793e4.
- QUIRK: el count del grupo 0 se lee como byte CON signo (ldrsb) en la condición del bucle.

## §7 Dibujo de drops en el mapa

### drawDropItem — 0x4eb48 (Thumb, ~0x244 bytes, pool 0x4ed8c)
Caller: `drawMap` @0x23c38. Arg: (unit* hero) — se usa solo para el gate de etiqueta.
- Bucle sobre **stDropItem (0x1101e4)**: 15 records de 0x54 (stride 0x54, cota literal 0x4ec @0x4edc8 — verificado).
- Skip: `ldrsh [rec+0] == -1` (vacío).
- Blink de expiración: si `rec->+0x18 (word) <= 0x13`, solo dibuja cuando `g_nGameCounter (0x1ea100) & 1` (bit0, `lsls #0x1f` + bmi — verificado).
- Posición de pantalla: `sx = rec->+4 - (s16)fieldMap[0x519e]`, `sy = rec->+8 - (s16)fieldMap[0x51a0]` (scroll de cámara en halfwords del struct fieldMap).
- Ramas por id:
  - **id == -2 (oro)**: etiqueta `sprintf(tmpBuffer (0x10675c), "%d %s", rec->+0xc, getLocalizedString("KEY_STR_190"))`; sombra `GRP_DrawImage (0x6964a)(itemShadow (0x11bb70), sx, sy-2, 4)`; icono `GRP_DrawSubImage (0x69618)(gamePlayingImg[+0xfc]->+0xe4, sx-8, sy-0xf, 0x10, 0xf)`; color fijo 0xf7f1ed.
  - **id == 0x311 (cupón)**: sombra + `GRP_DrawImage(gamePlayingImg[+0xfc]->+0x18, sx, sy)`; sin etiqueta de item.
  - **item normal**: nombre en `rec+0x22` (buffer in-record); `getImageStringLength (0x61e64)`; sombra; icono = `itemIconImg (0x11c5ec)[ (s8)ITEM_DATA (0xeeaf0)[id*9+8] << 2 ]` dibujado con `GRP_DrawSubImage(icono, sx-9, sy-0x12, 0x12, 0x12)` (sub-y = `(s8)ITEM_DATA[id*9+3] * 0x12`).
- Etiqueta (si `withinRange (0x47ad8)(hero+0x92, hero+0x94, rec+4, rec+8) <= 0x384` — 900 px²): `GRP_SetColor(0) (0x69228)` + `GRP_SetAlpha(0x64) (0x69230)` + `GRP_FillBox (0x69370)`; color del texto = `getItemStrColor (0x29b40)((s8)id)` (rareza); `GL_DrawString (0x6c414)(texto, sx, sy+2, 1)`.
- Anim de recogida: `rec->+0x14 (word)` decrementa; si `< 0` → wrap a 0x19 (25); si `<= 2` → frames de parpadeo `GRP_DrawImage(gamePlayingImg[(0xa - r2) << 2], sx, sy, 4, sp0=1)`.
- Anchors (TODOS verificados): GOT base r6 = **0x79eb4** (lit 0x2b360 @0x4ed8c, base 0x4eb54); slots: stDropItem 0x79ab4, g_nGameCounter 0x79250, fieldMap 0x79420, gamePlayingImg 0x792d4, itemIconImg 0x792dc, ITEM_DATA 0x792e0, tmpBuffer 0x7922c.
- Estructura del record stDropItem (0x54): +0x00 id (s16; -1 vacío, -2 oro), +0x04 x (word), +0x08 y (word), +0x0c cantidad (word), +0x10 id byte, +0x14 anim counter (word), +0x18 expiración (word), +0x22 nombre (string).
- CORRECCIONES u538 (portado 1:1, verificado con capstone + pool crudo + strings):
  1. **Sombra**: el slot GOT es **0x79af0** (lit 0xfffffc3c @0x4eda4; `ldr r0,[r3]` @0x4ebd8/0x4ec74), no 0x792d4 — faltaba en la lista de anchors. Es la global itemShadow, cargada de `res/img/shadow/shadow_sitem.png` por el loader 0x60288 (bl @0x60310, fmt @0x772c2; el vecino 0x7998c carga shadow_normal.png).
  2. **Icono oro**: UNA deref — `*(gamePlayingImg + 0xe4)` = `gpi[0x39]` (adds r3,#0xe4; ldr @0x4ebf0-f2). El `[+0xfc]->` del contrato sobra: el +0xfc pertenece al cupón.
  3. **Icono cupón**: UNA deref — `*(gamePlayingImg + 0xfc + 0x18)` = `*(gpi + 0x114)` = `gpi[0x45]` (adds r3,#0xfc; ldr [r3,#0x18] @0x4ec90-92), no `[+0xfc]->+0x18` (dos derefs).
  4. **Color de texto item normal/cupón**: `getItemStrColor((s8)rec->+0x10)` — byte f10 (ldrb @0x4eb82, sp+0x3c; = ITEM_DATA[id*9+1] al crear el drop), NO `(s8)id` (ldr [sp,#0x3c] @0x4ed28).
  5. **FillBox oro**: `x = sx + (id - len/2)` — el asm reutiliza el registro de id (-2) como offset de centrado (subs r0,r2,r0 con r2=[sp+0x20]=id @0x4ec3e); equivale a `sx - len/2 - 2` (rama normal @0x4ed18-1a).
  6. Los skips (id == -1 @0x4eb68 y blink @0x4eb80) saltan TAMBIÉN el tail de anim (b 0x4ed72): la anim solo corre en records dibujados. El frame de parpadeo usa `t` = valor ORIGINAL de rec->+0x14 (antes del decremento).
  7. Strings verificados: "KEY_STR_190" @0x75b09, "%d %s" @0x75b40; color fijo 0xf7f1ed = pool @0x4edb8 (ldr r0,[pc,#0x164] @0x4ec52); campo cupón 0x311 = pool @0x4edbc.

## §8 Creación del héroe (nueva partida)

### setNewUnitAndItem — 0x4d76c (Thumb, ~0x1f6 bytes, pool 0x4d964)
Caller: `updateGamePlaying` @0x5577c. Sin args (usa globals de selección de clase).
1. `hero = addNewUnit (0x46df8)(0, 0)`.
2. `heroID (0x11c5a1) = (byte)selectUnitId (0x10ee00)` (clase elegida).
3. Stats base: `CLASS_BASE_STAT_DATA (0x100460)` — records de **0xc** por clase: rec[+0] → `heroStr1 (0x11c59c)`, rec[+2] → `heroDex1 (0x11c596)`, rec[+4] → `heroInt1 (0x11c590)`, rec[+6] → `heroVit1 (0x11c58a)` (halfwords; orden STR/DEX/INT/VIT dentro del record).
4. Disponibilidad de equipamiento (17 flags, byte step 3): `for k in 0..0x10: v = (byte)ITEM_EQUIP_AVAILABLE_DATA (0x1ea104)[class + k*3]; heroItemEquipAvailable (0x11c4e1)[k] = (v==0 ? 1 : v==1 ? 0 : sin cambio)` — **QUIRK: invierte el flag** (0↔1).
5. Detalle de equip: `(byte)ITEM_EQUIP_DETAIL_DATA (0x100496)[class + 0]` → `heroItemEquipDetail (0x11c4df)[0]` y `[class + 3]` → `[1]`, con la MISMA inversión (0→1, 1→0).
6. Equipo inicial por clase: `CLASS_BASE_ITEM_DATA (0xed3ea)` — records de **0xe** (14 bytes); para cada campo ≥ 0: `putItemToInven (0x65178)(id, 1, 0)` → `searchItemIdx (0x62784)(mainItemInven (0x123b4a), (s8)mainInvenMaxSize[0])` → `wearItem (0x5fa70)(hero, inv, slot)`:
   - rec[+0] → slot 3 (espada); rec[+4] → slot 6 (armor); `freeMyShield` antes; rec[+2] → slot 4 (shield); rec[+6] → slot 1 (helmet).
7. `resetMyStat (0x5d174)(hero)`; `hero+0x1c = hero+0x20`, `hero+0x24 = hero+0x28` (HP/MP = máx); `setHeroStartPos (0x58db4)`.
8. `initRankingScore (0x1dce8)((s8)currentSavePos (0x110a20)[0])`; `loadGemDataFromFile (0x4d510)()`; `shareLoadData (0x4d668)()`; `initUnitAllBuffInfo (0x569a0)(hero)`.
9. Cutscene fade: `cutSceneEffectAlpha (0x106995) = 1` (byte), `cutSceneEffectColor (0x106990) = 0` (word), `cutSceneEffectAlphaValue (0x10698c) = 0xff` (halfword).
- Anchors (TODOS verificados): GOT base r4 = **0x79eb4** (lit 0x2c734 @0x4d964, base 0x4d780); 18 slots: selectUnitId 0x79860, heroID 0x794a4, heroStr1 0x79708, CLASS_BASE_STAT_DATA 0x79a9c, heroVit1 0x79720, heroInt1 0x79718, heroDex1 0x79710, ITEM_EQUIP_AVAILABLE_DATA 0x79aa0, heroItemEquipAvailable 0x795a4, ITEM_EQUIP_DETAIL_DATA 0x79aa4, heroItemEquipDetail 0x795a8, CLASS_BASE_ITEM_DATA 0x79aa8, mainItemInven 0x792e8, mainInvenMaxSize 0x792f8, currentSavePos 0x7927c, cutSceneEffectAlpha 0x79480, cutSceneEffectColor 0x79484, cutSceneEffectAlphaValue 0x79488.
- Callers aux confirmados: addNewUnit 0x46df8, putItemToInven 0x65178, searchItemIdx 0x62784, wearItem 0x5fa70, resetMyStat 0x5d174, initRankingScore 0x1dce8, loadGemDataFromFile 0x4d510, shareLoadData 0x4d668, initUnitAllBuffInfo 0x569a0.

## §9 — resetOurUnitStat (0x5ad1a) — stats derivados por nivel

Firma (desde capstone, `bl 0x5ad1a` en spawnMyUnit 0x5b898 y setNewUnitAndItem vía addNewUnit): `resetOurUnitStat(UnitRecord* unit, int level)`; r0 = unit, r1 = level.

**Gate** (0x5ad24): `if ((s16)unit[+0xa6] != 0)` (halfword) → salta SOLO al clamp final (HP cur ≤ max, MP cur ≤ max, 0x5ae92..0x5aea6). Si == 0 (unidad recién creada/respawn) → reinicializa stats.

**Reset de campos (nivel base)** — bytes +0xda/+0xdb = 0; word +0x20 = word +0x28 = 10 (HP/MP máx base); words +0x34/+0x38/+0x3c/+0x40 = 1; words +0x44..+0x60 (8 words) = 0; halfwords +0x64/+0x66/+0x68/+0x6a = 0; +0x70 = 1; +0x78/+0x7a/+0x7c = 1; +0x7e/+0x80 = 0; **halfword +0x90 = level** (0x5ad92: `strh r5,[r0,#0x12]` con r0 = unit+0x7e).

**Selector por clase** (0x5ad96..0x5adaa): `r0 = (s8)unit[+0x82]` (byte de clase del record: r0 = unit+0x7e, `adds r0,#4`, `ldrb` — resuelve la duda previa: NO es +0x94, es **+0x82**); `clase−1; if ((u8)(clase−1) <= 3)` → `bl 0x6e990` (`__gnu_thumb1_case_uqi`, case table de 4 bytes en 0x5adaa: bytes `02 0C 0D 13` → dests 0x5adae/0x5adc2/0x5adc4/0x5add0) que además escribe `0x12c` (300) en `unit[+0x68]` (halfword, 0x5adae). Salida del switch: (r6, r7, sp4, sp8) multiplicadores iniciales:
- clase 1 → 0x5adae: r7 = level, r6 = 0, sp4 = 0, sp8 = 0.
- clase 3 → 0x5adc4: r7 = r6 = 0 (0x5adca), sp8 = 0, sp4 = level.
- clase 4 → 0x5add0: r6 = 0, r7 = 0 (0x5add6), sp8 = level, sp4 = 0.
- default (clase 0 o >4, 0x5adda): r6 = r7 = 0x12c; sp4 = sp8 = 0x12c.
- clase 2 → dest 0x5adc2 (`b 0x5ade2`) heredaría r6/r7 del flujo común (punteros): **HIPÓTESIS** — clase 2 no ocurre en la práctica o el case table apunta a otro byte; verificar con A/B visual (contract_jni).

**Fórmulas (idiv = `__aeabi_idiv` 0x6e9b8)** — con L = level:
- `A = 3*L`; `B = (27*L)/10 + A + 20` (0x5adec..0x5adfa: r0 = 0x1b*L, idiv 10; r3 = A + 0x14 + r0); `HPmax = B − L/10 − 10` (0x5adfc..0x5ae02) → `unit+0x1c = unit+0x20 = HPmax` (0x5ae08: dos `str` word).
- `MPmax = ((L+2) * (25*L + 0x32)) / 10 + 0x64` (0x5ae04..0x5ae18: r0 = 0x19*L + 0x32; r2 = L+2; r2*r0; idiv 10; + 0x64) → sp+0x14. Almacenamiento de MPmax en `+0x24/+0x28`: **HIPÓTESIS** (simétrico a HP; no visto explícito en el trozo desensamblado, verificar con A/B).
- `X = MPmax / ((3*L)/0x28 + 5)` (0x5ae1c: idiv(A, 0x28) → r1 = r0+5; idiv(MPmax, r1)) → sp+0x10.
- `DEF = ((B * (18*L + 0x24)) / 10 + 0x64) / 0x28` (0x5ae28..0x5ae38: r0 = 0x12*L + 0x24; r0 = B*r0; idiv 10; +0x64; idiv 0x28).
- `unit+0x38 = unit+0x40 = X + DEF`; `unit+0x34 = unit+0x3c = X + DEF − L − 3` (0x5ae44/0x5ae50: subs r0,r5; subs r0,#3).
- Halfwords: `unit+0x70 = 0`; `+0x78 = 0x50`; `+0x7c = 5`; `+0x7e = 0x64` (0x5ae62..0x5ae74).
- Multiplicador final `k = idiv(DEF, 0x64)` (0x5ae78, r1 = 0x64): `unit+0x4c = r7*k`; `unit+0x48 = sp4*k`; `unit+0x50 = r6*k`; `unit+0x44 = sp8*k` (0x5ae7c..0x5ae94). Los 4 stats derivados = base_de_clase * DEF/100.
- Clamp final: `if (unit+0x1c > unit+0x20) unit+0x1c = unit+0x20;` ídem +0x24/+0x28 (0x5ae92..0x5aea6).

**Funciones contiguas identificadas** (para SUBSISTEMAS): 0x5aeb4..0x5aef8 = reset de globals (limpia una batería de punteros/flags); 0x5af28 = reset por pares (no trazadas aún, FALTANTES).

- Anchors: case table @0x5adaa (bytes leídos del desensamblado capstone), idiv 0x6e9b8 (blx), case_uqi 0x6e990 (bl). Caller: spawnMyUnit 0x5b898 (fase 2, tras addNewUnit); también llamado desde el flujo de respawn de unidades.
- Callers verificados: `grep resetOurUnitStat` → spawnMyUnit 0x5b898, setNewUnitAndItem 0x4d76c (via addNewUnit 0x46df8 → 0x5ad1a).

## §10 — drawHeroInfo (0x3b07c..0x3b5c8, 0x54c bytes) — tarjeta de info del héroe — u188 (CERRADO trazado 1:1, sin port)

`void drawHeroInfo(s16 x /*r0*/, s16 y /*r1*/)` (capstone completo, 2 pools internos 0x3b3f8..0x3b44c y 0x3b59c..0x3b5c4; GOT base r4 = 0x3b088 + 0x3ee2c @0x3b3f8 = **0x79eb4**, verificada; pc para `add rd,pc` = addr+4 SIN alinear — regla ya validada en statUpgradeTouch, contract_ingamemenu §10). El PDC muestra un `arg_10h` pero es un artefacto: el código NUNCA lee un tercer argumento de pila (verificado 0x3b07c..0x3b5c8); el slot [sp+0x10] se calcula localmente.

**Callers**: NO hay `bl` a 0x3b07c en todo el mapeo (barrido 0x10000..0x8f000, verificado) ni word 0x3b07c/0x3b07d en datos; es símbolo FUNC GLOBAL exportado en .dynsym (readelf #1201, size 1356). HIPÓTESIS: invocado por el despachador de menús vía tabla (mismo patrón indirecto que drawStatUpgrade/statUpgradeTouch en gameMenuPaint) o sin uso en esta build.

**Globals (todas resueltas por GOT + validadas con readelf)**: héroe r7 = \*unitIndex (\*[GOT 0x79318] → 0x11181c); inGameStatus = (u8)\*[0x10ea41] (\*[GOT 0x793d4]); heroInfo = \*[0x10e98b] (\*[GOT 0x79728], byte selector, ya citado en globals.md fila 0x10e989); heroSpellPower \*[GOT 0x797c0] → 0x11c57e; heroHPSucking \*[0x797b8] → 0x11c57c; heroMPSucking \*[0x797c4] → 0x11c57a; heroEXPGainPlus \*[0x797c8] → 0x11c576; heroGoldGainPlus \*[0x797bc] → 0x11c578; tmpBuffer \*[GOT 0x7922c] → 0x10675c; CX = \*(0x1ec188) (\*[0x79210]), CY = \*(0x1ec184) (\*[0x79214]).

**Prólogo (0x3b07c..0x3b0c8):** switch sobre `(u8)heroInfo[0]`: **0 → caso C (0x3b0ca), 1 → caso A (0x3b24c), 2 → caso B (0x3b3b0), otro → return sin dibujar (0x3b598)**. Desplazamientos por modo: si inGameStatus ∈ {0,1} → `off = 0x5f` ([sp+0x14], separación de columnas) y `off2 = 0x38` ([sp+0x1c], desplazamiento de valores); si no → 0/0. HIPÓTESIS: inGameStatus 0/1 = dentro de partida vs menús.

**Común a los 3 casos (solo cambian offsets y fuentes de datos):**
1. `GRP_SetColor (0x69228)(0xffffff)`; `GL_DrawString (0x6c414)(HERO_INFO_TITLE + (s8)heroInfo[0]*0x10, titulo_x, CY−0x2a si inGameStatus==0 / CY+0x2c si no, 1)`. HERO_INFO_TITLE @0xb8cec = 3 entradas × 16 bytes = ["KEY_STR_23", "KEY_STR_24", "KEY_STR_223"] (elfread). titulo_x: caso C = CX−0x46, caso A = CX, caso B = CX+0x46 — tres tarjetas escalonadas horizontalmente.
2. `GRP_SetColor(0xffec4a)`; `GL_DrawString("INFO:" @0x764eb, CX+0x6f, CY−0x1d / CY+0x39, 2)` (elfread: la cadena es `INFO:#`, el render corta en el terminador).
3. `GRP_SetColor(0x6ea2c9)`; loop j=0..5 de etiquetas: `GL_DrawString(RIGHT_STATi + j*0x10, j≤2 ? arg1+3 : arg1+3+off, j≤2 ? yc : yc−0x3f, 0)` con cursor `yc` arrancando en arg2+5 y `yc += 0x15` por iteración — neto: columnas 1 y 2 a las mismas 3 alturas y0, y0+0x15, y0+0x2a (y0 = arg2+5). Arrays de 6 × 16 bytes verificados con elfread: RIGHT_STAT0 @0xb8c8c = [KEY_STR_163, KEY_STR_133, "명중", "크리티컬", "치명타", "방패막기"], RIGHT_STAT1 @0xb8c2c = ["스킬 증폭", "스킬 가속", "화염 저항", "냉기 저항", "독 저항", "전기 저항"], RIGHT_STAT2 @0xb8bcc = [KEY_STR_2053, KEY_STR_2055, "HP리젠", "MP리젠", "EXP증가", "골드증가"] (las claves KEY_STR_* las resuelve GL_DrawString; NOTA: existe además un símbolo RIGHT_STAT @0xb8d1c de 56 bytes inmediatamente después de HERO_INFO_TITLE).
4. `GRP_SetColor(0x2c99bd)`; valores: `sprintf` (blx PLT 0x1ad34) sobre tmpBuffer con "%d" @0x74e30 (casos A/B) o "%d-%d" @0x75ec5 (caso C), luego `GL_DrawString(tmpBuffer, valor_x, valor_y, 2)`. Columnas de valores: x1 = arg1+off2+0x18, x2 = x1+off. Filas: y0 = arg2+5, y0+0x15 = arg2+0x1a, y0+0x2a = arg2+0x2f.

**Valores por caso (héroe = \*unitIndex):**
- **Caso C (heroInfo[0]==0, "stats de combate")**: 1. `sprintf("%d-%d", (s16)hero[+0x34], (s16)hero[+0x38])` → (x1,y0); 2. (s16)hero[+0x70] → (x1,y0+0x15); 3. (s16)hero[+0x78] → (x1,y0+0x2a); 4. (s16)hero[+0x7c] → (x2,y0); 5. (s16)hero[+0x7e] → (x2,y0+0x15); 6. (s16)hero[+0x80] → (x2,y0+0x2a).
- **Caso A (heroInfo[0]==1, "skills/resistencias")**: 1. (s16)\*heroSpellPower (0x11c57e; misma stat que usa skillHitUnit @0x62818 como base del bloque 0x53, globals.md fila 0x11c57e) → (x1,y0); 2. (s16)hero[+0x66] → (x1,y0+0x2a); 3. (s16)hero[+0x64] → (x2,y0); 4. (s16)hero[+0x68] → (x2,y0+0x15); 5. (s16)hero[+0x6a] → (x2,y0+0x2a). **QUIRK: 5 valores para 6 etiquetas — la fila 2 de la columna 1 (etiqueta "스킬 가속" en y0+0x15) se queda SIN valor** (ningún sprintf cae en esa celda, verificado 0x3b30a..0x3b3ae).
- **Caso B (heroInfo[0]==2, "regen/bonus")**: 1. (s16)\*heroHPSucking → (x1,y0); 2. (s16)\*heroMPSucking → (x1,y0+0x15); 3. (s8)hero[+0x2c] (ldrsb) → (x1,y0+0x2a); 4. (s8)hero[+0x2d] (ldrsb) → (x2,y0); 5. (s16)\*heroEXPGainPlus → (x2,y0+0x15); 6. (s16)\*heroGoldGainPlus → (x2,y0+0x2a).

**Interpretación (HIPÓTESIS, verificar por A/B visual según contract_jni.md):** heroInfo[0] selecciona una de 3 tarjetas de info del héroe (0 = combate: HP par "%d-%d" + precisión/crítico/daño crítico/bloqueo según etiquetas coreanas; 1 = amplificación/velocidad de skill + resistencias elemental/estado; 2 = regeneración HP/MP + bonus EXP/oro). Los offsets de unidad citados (+0x34/+0x38, +0x64/+0x66/+0x68/+0x6a, +0x70/+0x78/+0x7c/+0x7e/+0x80, +0x2c/+0x2d) quedan fijados por dirección; el significado exacto de cada campo se contrasta con resetOurUnitStat (§9), que escribe varios de ellos. Strings, tamaños de arrays y símbolos verificados con elfread + readelf (.dynsym: HERO_INFO_TITLE 48 B, RIGHT_STAT0/1/2 96 B, heroHPSucking/heroSpellPower OBJECT 2 B).

## §11 — selectHeroTouch (0x3a7b0..0x3a91a) — touch del selector de héroe — u188 (CERRADO trazado 1:1, sin port)

`void selectHeroTouch(void)` (capstone completo 0x3a7b0..0x3a91a, 1 pool 0x3a91c..0x3a934; GOT base r4 = 0x3a7c6 + 0x3f6ee @0x3a91c = **0x79eb4**). Caller (PDC): `openPaint` @+0x310. Nombres de globals/símbolos validados con readelf (.dynsym): selectHeroIdx 0x10e998 (1 B), dialogImgNumber 0x7d110 (1 B), tmpHeroUnit 0x10ea94 (ptr, 4 B), selectUnitId 0x10ee00 (1 B), SCRWIDTH = \*(0x1ec190) (\*[GOT 0x791f8]), setLoadType 0x22884, setGameStatusGameMenu 0x29eac, addNewUnit 0x46df8, deleteUnit 0x4911c, loadDialogHeadImg 0x4a0b8, freeDialogHeadImg 0x4a09c.

Prólogo: `getTouchEvent (0x22e24)` → r5 = struct touch; `readyTouchPress (0x22d60)` ≠ 0 → return. CY = \*(0x1ec184) (\*[GOT 0x79214]), SCRWIDTH = \*(0x1ec190) (\*[GOT 0x791f8]). Cuatro rects vía `closePointToRect (0x22fac)` (0/1):

1. **Flecha derecha (0x3a7ee)**: rect (SCRWIDTH−0x4b, CY+0x32, 0x28, 0x28). Hit → `idx = (s8)selectHeroIdx`: si idx ≤ 1 → `selectHeroIdx = idx+1`; si idx == 2 → `selectHeroIdx = 0`; otro valor → sin cambio. Luego **bloque común** (0x3a840).
2. **Flecha izquierda (0x3a812)**: rect (SCRWIDTH−0xf5, CY+0x32, 0x28, 0x28). Hit → `idx = (u8)selectHeroIdx`: si idx == 0 → `= 2`; si 1 ≤ idx ≤ 0x7f → `= idx−1`; idx ≥ 0x80 → sin cambio (comparación por `idx<<24` signo). Luego **bloque común**.
3. **Barra de confirmación (0x3a882)**: rect (SCRWIDTH−0xf0, CY+0x6e, 0xc8, 0x20). Hit → `dialogImgNumber = 0`; `freeDialogHeadImg()`; si `*tmpHeroUnit != 0` → `deleteUnit(0, (s8)unit[0])` + `*tmpHeroUnit = 0`; luego `selectUnitId = (u8)selectHeroIdx` (0x3a8ca) y `setLoadType(1)` (0x22884, r0 = 1). Return.
4. **Esquina superior derecha (0x3a8d2)**: rect (SCRWIDTH−0x1f, 0, 0x1f, 0x1f) — QUIRK: la y sale de r6, que el camino de ejecución dejó en 0 (resultado del test del botón 3 reutilizado; el rect queda anclado a y=0, coherente con una esquina). Hit → `dialogImgNumber = 0`; `freeDialogHeadImg()`; si `*tmpHeroUnit != 0` → `deleteUnit(0, (s8)unit[0])` + `*tmpHeroUnit = 0`; luego `setGameStatusGameMenu(8)` (0x29eac) y `play(0x1c, 0)` (0x58a20). Return. (Es el "cancelar/volver"; el botón 3 no reproduce sonido.)

**Bloque común de selección (0x3a840..0x3a880, tras flecha izq/der):**
1. `dialogImgNumber = (u8)selectHeroIdx` (0x3a846); `loadDialogHeadImg()` (0x4a0b8).
2. Si `*tmpHeroUnit (0x10ea94) != 0`: `deleteUnit(0, (s8)(*tmpHeroUnit)[0])` y `*tmpHeroUnit = 0` (0x3a856..0x3a862).
3. `addNewUnit(6 * (s8)selectHeroIdx, 0)` (0x46df8; r0 = idx*6, r1 = 0) → nueva unidad de preview; `*tmpHeroUnit = r0`; y se pone a 0 `unit[+0xc9]` y `unit[+0x82]` (strb 0 @0x3a87c/0x3a87e).

**Interpretación (HIPÓTESIS, verificar por A/B visual según contract_jni.md):** pantalla de selección de héroe con preview en vivo: las flechas ciclan selectHeroIdx ∈ {0,1,2} y regeneran la unidad de preview con tipo `idx*6` (los 3 héroes son los tipos 0/6/12 — coincide con la nota previa de SUBSISTEMAS "charIdx = sel*6" emulada en rayapp.c), mostrando su retrato via dialogImgNumber + loadDialogHeadImg; la barra inferior confirma (selectUnitId = selectHeroIdx + setLoadType(1), sin volver al menú) y la esquina superior derecha cancela (setGameStatusGameMenu(8) + sonido 0x1c). unit[+0xc9] y unit[+0x82] a 0 en la preview (flags de estado inicial; +0x96/+0xc9 son estado/flags en combate según contract_combate §21-§22).

## §12 — drawSelectHero (0x40adc..0x40c88) — dibujo del selector de héroe — u188 (CERRADO trazado 1:1, sin port)

`void drawSelectHero(void)` (capstone completo, 1 pool 0x40c8c..0x40cc8; GOT base r4 = 0x40ae8 + 0x393cc @0x40c8c = **0x79eb4**). Caller (PDC): `openPaint` @+0x30c — mismo despachador que selectHeroTouch (§11, @+0x310). Todos los símbolos validados con readelf (.dynsym): drawDarkBackground 0x401b4, drawGameUIWidthBox 0x61964, drawThickString 0x61e82, drawUnit 0x5c83c, drawSimpleText 0x622ad, drawCancelButton 0x60bdc, GRP_DrawImage 0x6964a, GRP_DrawSubImage 0x69618, GRP_SetColor 0x69228, GL_SetFontType 0x6c278, GL_DrawString 0x6c414, drawGameUIBox 0x61670; globals: dialogHeadImg \*[GOT 0x798bc] → 0x11085c (ptr, 4 B), SCRHEIGHT = \*(0x1ec18c) (\*[0x79200]), SCRWIDTH = \*(0x1ec190) (\*[0x791f8]), CY = \*(0x1ec184) (\*[0x79214]), selectHeroIdx \*[0x796ac] → 0x10e998, HERO_STR \*[0x797a4] → 0xb7e4c (48 B = 3×16), tmpHeroUnit \*[0x796b4] → 0x10ea94, HERO_FEATURE_STRING \*[0x798c0] → 0x100241 (471 B = 3×0x9d), baseImg \*[0x792bc] → 0x11c7b4 (OBJECT 200 B).

1. **Retrato (0x40adc..0x40afa)**: `GRP_DrawImage(\*dialogHeadImg, 0, SCRHEIGHT, 6, 1)` — QUIRK: y = SCRHEIGHT (borde inferior); HIPÓTESIS: el retrato se ancla/escala desde abajo o queda fuera de clip (A/B visual).
2. `drawDarkBackground()` (0x40afe).
3. **Caja de título**: `drawGameUIWidthBox(0, 0x14, 0xd2, 0, 0x11)` (0x40b0e; 5º arg por pila = 0x11).
4. **Título**: `GRP_SetColor(0x94a6c4)`; `GL_SetFontType(3)`; `GL_DrawString("KEY_STR_5" @0x76738, 0x69, 0x1e, 4)`; `GL_SetFontType(2)`.
5. **Panel principal**: `drawGameUIBox (0x61670)(SCRWIDTH−0xfa, CY−0x64, 0xdc, 0xc8, 0, 0)` (0x40b50; y guardado en [sp+0x20]).
6. **Nombre del héroe**: `GRP_SetColor(0xef7d6b)`; `drawThickString (0x61e82)(HERO_STR + (s8)selectHeroIdx*0x10, SCRWIDTH−0x8c, CY−0x4b, 4)` (0x40b80; HERO_STR = [KEY_STR_261, KEY_STR_262, KEY_STR_263], elfread).
7. **Preview de unidad (0x40b84..0x40b96)**: si `*tmpHeroUnit != 0` → `drawUnit (0x5c83c)(*tmpHeroUnit, SCRWIDTH−0x8c, CY−0x14, 0)`.
8. **Rasgos**: `GL_SetFontType(1)`; `drawSimpleText (0x622ac)(HERO_FEATURE_STRING + 0x9d*(s8)selectHeroIdx, SCRWIDTH−0xe6, CY−0xa, 0xb4, [sp]=5, [sp+4]=0, [sp+8]=0xceb67b)` (0x40bc6; entries = ["HERO_0","HERO_1","HERO_2"], elfread; stride 0x9d verificado con el tamaño .dynsym 471).
9. **Decoración**: `GRP_DrawImage(\*(baseImg+0x98), SCRWIDTH−0xe1, CY−0x64+0xaa = CY+0x46, 4, 1)` y `GRP_DrawImage(\*(baseImg+0x9c), SCRWIDTH−0x37, CY+0x46, 4, 1)` (0x40be4/0x40bf8).
10. **Selector de 3 pestañas (loop 0x40bfc..0x40c4a, i = r4 = 0..2, x = SCRWIDTH−0xa4 + i*0xf)**: `GRP_DrawSubImage (0x69618)(x, CY+0x46, 6, 6, img=\*(baseImg+0x10), sub_x = ((s8)selectHeroIdx − i == 0) ? 0 : 6, sub_y = 0, 4, 1)` — el sub-offset se calcula con el idioms `subs/sbcs/rsbs/ands #6` (0x40c0c..0x40c1a): máscara 6 salvo pestaña seleccionada (frame 0 de una tira de marcos de 6 px). HIPÓTESIS: indicador de héroe seleccionado.
11. **Barra inferior**: `drawGameUIWidthBox(SCRWIDTH−0xf0, CY−0x64+0xd2 = CY+0x6e, 0xc8, 0, 0xf)` (0x40c5c).
12. **Texto de confirmación**: `GRP_SetColor(0xded7de)`; `GL_SetFontType(3)` (r7 = 3, valor del contador al salir del loop — verificado, corrige el PDC que decía 1); `GL_DrawString("KEY_STR_6" @0x76742, SCRWIDTH−0x8c, CY−0x64+0xe2 = CY+0x7e, 4)`; `GL_SetFontType(2)`; `drawCancelButton()` (0x60bdc).

Coordenadas de los rects de selectHeroTouch (§11) consistentes con este dibujo: flechas en SCRWIDTH−0x4b/−0xf5 a CY+0x32, barra confirmar (SCRWIDTH−0xf0, CY+0x6e, 0xc8, 0x20) = la caja del punto 11, esquina sup-der (SCRWIDTH−0x1f, 0, 0x1f, 0x1f) = drawCancelButton.

## PENDIENTES


## 16. createNewUnitImage 0x434e4 (152 B) — u244 / CORREGIDO y PORTADO u539

dynsym #1303 (0x434e5, 152 B). Creador de texturas sub-imagen a partir
de un recurso de atlas. **CORRECCION u539 (capstone insn-a-insn)**: el
trazado u244 de abajo invirtió los args y leyó mal el count; la
semántica correcta (coincide con `docs/c05_fase2_retrazado.md:3524`):

```
createNewUnitImage(img /*r0*/, res /*r1*/, texOut /*r2*/):
FILE_GetResourceData 0x6c20c(res /*r1 de entrada*/, &buf /*sp[0x24]*/) @0x434f4;
T     = UTIL_ByteToInt 0x6bd74(buf, 0);       @0x434fc  (BE s32 @buf[0] —
                                               es el OFFSET del header, NO el count)
count = UTIL_ByteToShort 0x6bd9e(buf, T);     @0x43506  → sp[0xc] (cota del bucle, BE s16)
cw    = UTIL_ByteToShort(buf, T+2);           @0x43510  → sp[0x10] (celda X)
ch    = UTIL_ByteToShort(buf, T+4);           @0x4351a  → sp[0x14] (celda Y)
tabla = buf + T + 6;                           @0x4351e (r5)
for (i = 0; i < count; i++) {                  @0x43522-72
    w_i = UTIL_ByteToShort(buf, tabla+0);      @0x43528  → r6
    h_i = UTIL_ByteToShort(buf, tabla+2);      @0x43532  → sp[0x18]
    __aeabi_idivmod 0x6ea94(i, 5) @0x4353c → r1 = i%5;
    r2 = (i%5) * sp[0x10] (cw)                 @0x43548  → sp[0x1c]
    __aeabi_idiv 0x6e9b8(i, 5) @0x4354e → r0 = i/5;
    GL_CreateSubTextureByImage 0x6cab4(
        r0 = texOut — AVANZA 4 por sprite (adds r7,#4 @0x4356a), se pasa
             el PUNTERO al slot, no el valor;
        r1 = img (el r0 de entrada, ldr [sp,#8] @0x43554);
        r2 = sp[0x1c] = (i%5)*cw;
        r3 = sp[0x14] * (i/5) = ch*(i/5)       @0x4355a;
        sp[0] = w_i, sp[4] = h_i)              @0x43566;
    tabla += 4;                                @0x43544
}
MC_knlFree 0x6bfc4(buf);                        @0x43574 (r0 = buf, ldr @0x4356e)
```

Es decir: rejilla de 5 columnas — sprite i en ((i%5)*cw, (i/5)*ch) con
tamaño (w_i, h_i) leído del recurso. Erratas del trazado u244 original
(dejado abajo como registro): llamaba "n" al ByteToInt y lo usaba de
count (el count real es el primer s16 del header en buf+T); invertía
r0/r1 (el recurso es r1, no r0; el img va a GL_ como r1); y citaba
ambiguamente la fórmula de sy. 10 callers bl @0x436fa, 0x438fa,
0x43af8, 0x43d18, 0x43f56, ... (openPaint/gameMenu región 0x43xxx).
Port: `atlas_create_new_unit_image` en atlas.c/h (u539, hooks FILE_/
UTIL_/GL_/MC_); golden tests/createnewunitimage_test.py 4 casos.

--- trazado u244 original (con erratas, ver arriba) ---

```
createNewUnitImage(res /*r0*/, img /*r1*/, texOut /*r2*/):
FILE_GetResourceData 0x6c20c(res, &buf /*sp[0x24]*/) @0x434f4;
n   = UTIL_ByteToInt 0x6bd74(&buf);            @0x434fc  (2 s16 = 1 int)
fw  = UTIL_ByteToShort 0x6bd9e(&buf, tabla+2); @0x43506  → sp[0xc]
fh  = UTIL_ByteToShort(&buf, tabla+4);         @0x43510  → sp[0x10]
tabla = tabla+6;
for (i = 0; i < n; i++) {                       @0x43522-72
    x = UTIL_ByteToShort(&buf, tabla+0);        @0x43528  → r6
    y = UTIL_ByteToShort(&buf, tabla+2);        @0x43532  → sp[0x18]
    sx = i / 5;                                  /* blx __aeabi_idiv 0x6e9b8, r1=5 */
    sy = (i * (sp[0x10]=fh)) / 5;                /* blx __aeabi_idivmod 0x6ea94 @0x4353c
                                                    r1 = i*fh (muls r2,r1,r2 con r1=5?? NO:
                                                    r2 = 5*sp[0x10]; luego idiv(i, 5) @0x4354e) */
    GL_CreateSubTextureByImage 0x6cab4(r0 = img /*r7*/, r1 = x + sx*??,
        ...) @0x43566  (args: r0=img (r7), r1=i*?? — trazado exacto:
        r3 = sp[0x14](fh) * r0(i/5)?? @0x4355a; r2 = sp[0x1c] = 5*sp[0x10];
        sp[0]=x, sp[4]=y);
    tabla += 4; texOut += 4 (r7 += 4);           @0x43544-50, @0x4356a
}
MC_knlFree 0x6bfc4(&buf);                        @0x43574
```

Grid 5 columnas confirmado: sx = i/5, sy involucra fh*5 (alto de celda
*5 filas?? el cálculo exacto de sy: sp[0x1c] = 5*fh? (muls r2,r1,r2 con
r1=5 y r2=sp[0x10]) y sy = ... — el A/B del golden en el port
desambiguará la fórmula final; trazado de registros citado). 10 callers
bl @0x436fa, 0x438fa, 0x43af8, 0x43d18, 0x43f56, ... (openPaint/gameMenu
región 0x43xxx, desbloqueo de las pantallas de boot).
