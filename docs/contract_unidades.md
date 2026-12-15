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

## PENDIENTES

- setItemLevel 0x63bb0: trazado parcial (inventario §, ver contract_inventario §PENDIENTES); bucles de gemas/bonos 0x63e8e..0x64224 sin cerrar (case tables @0x63eac, @0x63fd2, @0x640e0; literal 0xfffffec8 @0x64228). Llamado desde setItem 0x6425a, getDropItem 0x4e92e, drawMakingItemPopup 0x2bc4e. Cerrarlo en §2 de este contract o derivarlo a contract_items según la estructura de ITEM_OPTION_DATA que domina.
