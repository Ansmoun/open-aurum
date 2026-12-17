# Contract INVENTARIO/EQUIPO — trazado 1:1 (ALFA)

Puerta del port del subsistema INVENTARIO/EQUIPO (67 funciones: 15 portadas,
12 faltantes al 2026-12-15 u174). Reglas: binario manda sobre cualquier doc;
toda función trazada cita su dirección (ELF; Ghidra = ELF + 0x10000); anchors
GOT resueltos con capstone (Thumb, `add rX,pc` → base = addr+4, slot = base +
lit; literales negativos = 0x100000000 − lit) y *slot inicial contrastado con
el binario (v2o = 0x780c4 + vaddr − 0x790c4 en el segundo LOAD).

## 1. Clúster gemas: myGEM y persistencia — u171 (CERRADO trazado 1:1, sin port)

8 funciones FALTANTES → ENTENDIDO: `addGem` (0x49cd0), `saveGemData`
(0x4cf0c), `saveGemData2File` (0x4cdd0), `saveTempGemFile` (0x4ce7c),
`fakeSaveGemData` (0x49cec), `loadGemDataFromFile` (0x4d510),
`loadTempGemFile` (0x4d5d8), `showGemDataChangeWarning` (0x6c0c4).

### 1.0 Slots y globals

| slot ELF | *slot / var | papel |
|---|---|---|
| 0x79400 | 0x110ae8 | myGEM (int; ya en u164/u166) |
| 0x7945c | 0x1109c4 | saveArray (ptr var → buffer de escritura de writeData*) |
| 0x79460 | 0x1109c8 | writePoint (int, cursor de escritura de writeData*) |

Strings de ficheros (rodata verificada): "bladex.png" @0x7592f (persistente
de gemas), "tempdata" @0x77147 (temporal de sesión), "shareGData" @0x76ea8
(espejo crudo), "KEY_STR_2042" @0x774c2 (texto del warning).

### 1.1 addGem(n) — ELF 0x49cd0 / G 0x59cd0

myGEM (0x110ae8, slot 0x79400) += n; si myGEM > 0xfa<<2 = 1000 (0x3e8) →
myGEM = 1000 (cap). Callers: pendiente de grep al portear (el pdc no lista
XREF de llamada).

**CORRECCION u522** (portado 1:1 en save.c `save_add_gem`): el retorno
r0 es la suma SIN cap (el store del cap @0x49ce4 escribe 0x3e8 en
memoria pero no toca r0).

### 1.2 saveGemData() — ELF 0x4cf0c / G 0x5cf0c

Wrapper: saveGemData2File() (§1.3) + saveTempGemFile() (§1.4), en ese orden.
Callers (bl): 0x229c8/0x229d6 (startGameInit), 0x232e0, 0x3e624, 0x4d416,
0x4d52a y 0x4d5b0 (loadGemDataFromFile), 0x4e890, 0x5623c, 0x564e6.

### 1.3 saveGemData2File() — ELF 0x4cdd0 / G 0x5cdd0

Persistencia ofuscada de myGEM en "bladex.png":
1. buf = malloc(0x3e8) (0xfa<<2); saveArray = buf; writePoint = 8
   (cabecera reservada de 8 bytes).
2. Escribe 4 pares (byte de ruido, int ofuscado), byte = getRandom(100)
   (0..99) vía writeDataByte/writeDataInt (PORTADAS):
   - (myGEM + 0x2f4)
   - (myGEM + 0xed)
   - (myGEM − 0xaa − 0xff) = (myGEM − 0x159)
   Redundancia anti-cheat: 3 codificaciones distintas del mismo valor.
3. encapData(saveArray, writePoint, 0) (r0=[saveArray], r1=[writePoint],
   r2=0).
4. FILE_SaveNSData("bladex.png", saveArray, writePoint) @0x6c214;
   MC_knlFree(buf) @0x6bfc4; fakeSaveGemData() (§1.5) @0x4ce64; return 1.

**CORRECCION u522** (portado 1:1 en save.c `save_save_gem_data_2_file`):
son 3 pares + 1 byte de ruido FINAL @0x4ce46 (pos = 8 + 3*5 + 1 = 24),
no "4 pares"; verificado insn a insn 0x4cdd0..0x4ce6a.

### 1.4 saveTempGemFile() — ELF 0x4ce7c / G 0x5ce7c

Copia temporal de myGEM en "tempdata":
1. buf = malloc(0x400) (0x80<<3); memset(buf, 0, 0x400); saveArray = buf;
   writePoint = 8.
2. Bucle i = 2..0x3f (62 ints):
   - i == 0x3c → writeDataInt((myGEM + 0x603) << 1)  [el int real, en el
     offset 240 del payload: (0x3c−2)*4 + 8 = 0xf0].
   - resto → writeDataInt(getRandom(myGEM + 0x5c7))  [ruido puro con tope
     dependiente de myGEM; bl getRandom 0x6baf4, writeDataInt 0x49470].
3. encapData(saveArray, writePoint, 0); FILE_SaveNSData("tempdata",
   saveArray, writePoint); MC_knlFree(buf); return 1.

### 1.5 fakeSaveGemData() — ELF 0x49cec / G 0x59cec

Espejo CRUDO de myGEM en "shareGData": buf = malloc(0x3e8); writePoint = 4;
saveArray = buf; writeDataInt(myGEM) (sin ofuscar ni ruido, un solo int);
FILE_SaveNSData("shareGData", saveArray, 4) @0x6c214; MC_knlFree(buf).
Llamada: saveGemData2File @0x4ce64 (tras el save principal). El nombre viene
del símbolo C++ residual "_Z15fakeSaveGemDatav" (rodata). HIPÓTESIS de rol:
fichero espejo/compartido para verificación externa o anti-tamper —
verificar al portear.

**CORRECCION u522** (portado 1:1 en save.c `save_fake_save_gem_data`;
slots verificados con pools: r5=writePoint 0x79460 @0x49d2c,
r4=saveArray 0x7945c @0x49d30): writePoint=4 hace que writeDataInt
escriba el int en buf[4..7], pero FILE_SaveNSData("shareGData", buf, 4)
guarda buf[0..3] — los 4 primeros bytes SIN escribir (malloc sin init).
El fichero NO contiene myGEM: es un fake/señuelo REAL (coherente con el
nombre del símbolo), no un espejo legible.

### 1.6 loadGemDataFromFile() — ELF 0x4d510 / G 0x5d510

Retorna 1 si cargó myGEM de "bladex.png", 0 si no:
1. Si MC_fsIsExist("bladex.png", 1) != 0 → saveGemData() (re-guarda el
   valor actual) y return 0. QUIRK verificado con capstone (beq @0x4d526):
   SOLO carga si el fichero NO existe; si existe, conserva y re-guarda.
   **ERRATA u523** (portado 1:1 en save.c `save_load_gem_data_from_file`):
   con la semantica cruda de MC_fsIsExist (0 ⇔ existe), beq @0x4d526 salta
   a la carga cuando r0 == 0, es decir cuando el fichero EXISTE. El paso 1
   es el correcto (no existe → re-guarda + return 0); la frase del quirk
   está invertida.
2. Si no existe: buf = malloc(0x3e8); writePoint = 8; saveArray = buf;
   FILE_LoadNSData("bladex.png", buf, 0x3e8); FILE_GetNSDataSize;
   decapData(buf, size). Si decap falla → return 0 sin tocar myGEM.
3. decap OK: secuencia (readDataByte [ruido], readDataInt)x3 →
   v1 = i1 − 0x2f4; v2 = i2; v3 = i3 + 0xaa + 0xff.
   - Si v1 == v3 Y (v2 − 0xed) == v1 → myGEM = v1; free; return 1.
   - Si no → myGEM = 0; free; saveGemData(); showGemDataChangeWarning()
     (§1.8); return 0. (Consistencia anti-cheat: 2 de 3 copias deben
     coincidir; verificación capstone de la cadena de comparaciones
     0x4d590..0x4d5a8.)

### 1.7 loadTempGemFile() — ELF 0x4d5d8 / G 0x5d5d8

Recupera myGEM del tempdata de sesión; retorna el valor (o −1):
1. Si MC_fsIsExist("tempdata", 1) != 0 → return −1.
2. buf = malloc(0x400); memset(buf, 0, 0x400); writePoint = 8; saveArray =
   buf; FILE_LoadNSData("tempdata", buf, 0x400); FILE_GetNSDataSize;
   decapData(buf, size).
   - decap == 0 (OK) → setGamePlayStatus(1) @0x22850 +
     setGameStatusGameMenu(0x18) @0x29eac (restaura la sesión "continue");
     return 0.
   - decap != 0 (fichero alterado/caído el encap) → writePoint = 0xf0
     (offset del int real, §1.4); readDataInt(); candidato =
     (i >> 1) − 0x603; free; return candidato.
   **ERRATA u523** (portado 1:1 en save.c `save_load_temp_gem_file`;
   verificado contra bne @0x4d62a y caller startGameInit 0x229b6-d0):
   las etiquetas están INVERTIDAS — decapData retorna 1 en exito, y el
   bne @0x4d62a (r4 != 0) lleva a la rama del candidato. Correcto:
   decap != 0 (OK) → candidato = (i >> 1) − 0x603; decap == 0 (fallo) →
   setGamePlayStatus(1) + setGameStatusGameMenu(0x18) + return 0. Solo
   asi el caller cuadra: candidato == myGEM cargado de bladex.png →
   continúa sin warning.
3. Caller verificado (startGameInit @0x229b6..0x229d0): r0 =
   loadTempGemFile(); si r0 != myGEM actual → myGEM = r5 (HIPÓTESIS: r5 = 0,
   reset; verificar al portear) + saveGemData() + showGemDataChangeWarning().
   Si igual → continúa sin warning.

### 1.8 showGemDataChangeWarning() — ELF 0x6c0c4 / G 0x7c0c4

callSystemPopup(getLocalizedString("KEY_STR_2042" @0x774c2)). Callers:
startGameInit @0x229cc, loadGemDataFromFile @0x4d5ba.

## 2. Clúster equip-group y cooltime de inventario — u172 (CERRADO trazado 1:1, sin port)

8 funciones FALTANTES → ENTENDIDO: `checkEquipGroupTypeItem` (0x5d0c0),
`checkRighthandEquipGroupTypeItem` (0x5d114), `checkLefthandEquipGroupTypeItem`
(0x5d144), `getEquipGroupItemId` (0x64cec), `checkInvenItemUse` (0x4f224),
`setInvenSameGroupTypeCooltime` (0x4f294), `setInvenCooltimeCounter`
(0x4f204), `getInvenCooltimeCounter` (0x4f214).

### 2.0 Slots y globals

| slot ELF | *slot / var | papel |
|---|---|---|
| 0x795c0 | 0x11e872 | equipItemInven (ya en u164; +0x13e arma derecha, +0x1a8 arma izquierda, s16) |
| 0x795c4 | 0x10ff9e | quickSlot: array de records de 0xa bytes (+0 tipo u8, +2 item s16, +6 contador/cooltime s16, +8 cooltime s16; 8 records: fin en base+0x50) |
| 0x79af8 | 0x110198 | m_nInvenCooltimeCounter (int) |
| 0x792e0 | 0xeeaf0 | ITEM_DATA (ya en u164): 868 items (0x364), stride 9 (0x1e84 bytes hasta 0xf0974); +0 group (sbyte), +1 group-exacto, +2 sub-type |

### 2.1 checkEquipGroupTypeItem(type) — ELF 0x5d0c0 / G 0x6d0c0

¿Hay un arma equipada del grupo `type`? Revisa ambas manos:
1. rh = (s16)equipItemInven[+0x13e]; si rh >= 0 y ITEM_DATA[rh*9] (byte +0,
   leído con ldrsb → con signo) == type → return 1.
2. Si no: lh = (s16)equipItemInven[+0x1a8]; si lh < 0 → return 0; si no →
   return (ITEM_DATA[lh*9] == type). (Extensión de signo verificada con
   capstone: lsls/asrs #16 @0x5d0ea-0x5d0ee.)
Callers: 6 en la zona de touch de equipo 0x5e9b8..0x5ef7a.

### 2.2 checkRighthandEquipGroupTypeItem(type) — ELF 0x5d114 / G 0x6d114

Solo mano derecha: rh = (s16)equipItemInven[+0x13e]; si rh >= 0 →
return (ITEM_DATA[rh*9] == type) (vía rsbs/adcs); si no → 0. Callers: 9 en
0x5ea04..0x5efc4.

### 2.3 checkLefthandEquipGroupTypeItem(type) — ELF 0x5d144 / G 0x6d144

Solo mano izquierda: lh = (s16)equipItemInven[+0x1a8]; misma lógica que §2.2.
Callers: 9 en 0x5ea36..0x5eff6.

### 2.4 getEquipGroupItemId(group, sub) — ELF 0x64cec / G 0x74cec

Elige al azar un item equipable del grupo (group, sub); devuelve su índice
(0..0x363) o 0xffff (-1):
1. Pasada 1 (puntero, stride 9, hasta ITEM_DATA + 0x1e84 = 0xf0974): cuenta
   (u32) los items con checkEquipItem(item[+0]) != 0 && item[+1] == group &&
   item[+2] == sub. (checkEquipItem PORTADA.)
2. Si count == 0 → return 0.
3. pick = getRandom(count) + 1 (1..count).
4. Pasada 2 (índice r5 = 0.., stride 9): devuelve el índice del pick-ésimo
   match; límite del bucle r5 == 0xd9<<2 = 0x364 (868 items ✓ consistente
   con el tamaño de la tabla); si se agota → return 0xffff.
Caller: setDropItemForEquip @0x4e418 (PORTADA).

### 2.5 checkInvenItemUse(itemIdx) — ELF 0x4f224 / G 0x5f224

¿Se puede usar el item `itemIdx`? Recorre los 8 records de quickSlot
(stride 0xa):
- record[+0] == 3 (slot vacío) → siguiente.
- slotItem = (s16)record[+2]; si ITEM_DATA[slotItem*9] ==
  ITEM_DATA[itemIdx*9] (mismo group) y (s16)record[+6] > 0 → return 0
  (cooltime activo en otro slot del mismo grupo).
- Si ningún slot del grupo está en cooltime: group = ITEM_DATA[itemIdx*9];
  si group == 0x1a → return (getInvenCooltimeCounter() <= 0) (truco
  (c | (c-1)) >> 31); si no → return 1.
Caller: fcn.000348a0 (+0x2be, +0x2f8).

### 2.6 setInvenSameGroupTypeCooltime(itemIdx) — ELF 0x4f294 / G 0x5f294

Aplica cooltime a los slots del mismo grupo:
1. Recorre quickSlot: si record[+0] != 3 y ITEM_DATA[record[+2]*9] ==
   ITEM_DATA[itemIdx*9] y (s16)record[+6] <= 0 → record[+6] = 0x3c (60);
   record[+8] = 0x3c; found = 1.
2. Si found y ITEM_DATA[itemIdx*9] == 0x1a y getInvenCooltimeCounter() == 0
   → setInvenCooltimeCounter(0x3c).
Caller: fcn.000348a0 (+0x318).

### 2.7 setInvenCooltimeCounter(v) / getInvenCooltimeCounter() — ELF 0x4f204 / 0x4f214 (G 0x5f204 / 0x5f214)

Setter/getter trivial de m_nInvenCooltimeCounter (0x110198, slot 0x79af8).
Callers del setter: quickSlotPopupKey @0x2a980, quickSlotPopupTouch @0x2ac2c,
setInvenSameGroupTypeCooltime @0x4f304, initGamePlaying @0x538dc,
updateOurLeader @0x55138. Del getter: checkInvenItemUse @0x4f276,
setInvenSameGroupTypeCooltime @0x4f2fa, updateOurLeader @0x5512e.

## 3. Clúster equip: posiciones, conteo de sets y límites — u173 (CERRADO trazado 1:1, sin port)

### 3.1 getSetItemTypeId(itemId) — ELF 0x639f0 (G 0x739f0)

Devuelve el id de SET del item (0..28) o 0xff si no es tipo set:

1. `type = (s8)ITEM_DATA[itemId*9 + 1]` (ITEM_DATA 0xeeaf0 vía slot
   0x792e0; stride 9, byte +1). Si `type != 3` → return 0xff
   (@0x63a04 cmp; @0x63a02 movs r3,0xff).
2. Recorre SET_ITEM_DATA (0xe7a3e vía slot 0x79798; 29 entradas de 4
   bytes: {s16 start, s16 count}; fin en offset 0x74, verificado en el
   binario: rangos contiguos 571..867): si `start <= itemId` y
   `itemId < start+count` → return índice de entrada (@0x63a24 blt).
   Si `start > itemId` → sigue (@0x63a1a bgt, tabla ordenada).
3. Tabla agotada → return 0 (@0x63a32 movs r3,0).

QUIRK: "no encontrado" devuelve 0, indistinguible del set 0 — solo
llega ahí si byte+1 == 3 y el id no cae en ningún rango.
Callers: equipSetItemTypeCount @0x65d52/0x65d78/0x65d82,
drawItemSimpleInfo @0x2e602, drawItemSimpleInfo2 @0x2ef38.

### 3.2 getEquipItemPosFromInvenItem(pItem) — ELF 0x639c4 (G 0x739c4)

`type = (u8)ITEM_DATA[(s16)pItem[0]*9 + 0]` (byte +0, sin signo aquí);
si `type > 0x10` → return 0xff; si no → return `(s8)POS_TABLE[type]`
con POS_TABLE @0x77a0e (rodata, literal directo sin slot; anchor:
`add r3,pc` @0x639dc → base 0x639e0 + 0x14008 = 0x779e8; +0x26):
`03 03 03 03 03 03 03 03 03 04 06 01 07 05 00 02 02` (17 entradas,
types 0x00..0x10). Valores 0..7 = índices de record de equipItemInven
(stride 0x6a, 8 records — mano derecha = record 3 @+0x13e, izquierda =
record 4 @+0x1a8, ver u172/§3.4). Types 0x00..0x08 → slot 3.
Callers: drawInGameMenuEquipItem @0x3165a (pasa el pos como arg2 de
getEquipPosX/Y).

### 3.3 getEquipPosX(baseX, w) / getEquipPosY(baseY, w), kind — ELF 0x30e90 / 0x30eb4 (G 0x40e90 / 0x40eb4)

Switch sobre `kind` (r2, u8) con tabla de bytes Thumb1
(`__gnu_thumb1_case_uqi` @0x6e990; `cmp r2,3; bhi` → return 0):

- getEquipPosX (tabla @0x30ea0, lr=0x30ea0): kind 0/1 → `baseX + (w
  asr 1)` (@0x30ea4); kind 2 → `baseX − 7` (@0x30eaa); kind 3 →
  `baseX + w + 7` (@0x30eae).kind > 3 → 0.
- getEquipPosY (tabla @0x30ec4, lr=0x30ec4): kind 0 → `baseY − 7`
  (@0x30ec8); kind 1 → `baseY + w + 7` (@0x30ecc); kind 2/3 → `baseY
  + (w asr 1)` (@0x30ed2). kind > 3 → 0.

Caller único de ambos: drawInGameMenuEquipItem @0x31660/0x3166e con
w = 0x18 (24 px) y kind = pos de §3.2: centra el icono en el hueco,
con offset −7/+7 según cuadrante.

### 3.4 equipSetItemTypeCount(setTypeId) — ELF 0x65d30 (G 0x75d30)

Cuenta cuántos records del set están equipados (return s8):

1. Recorre equipItemInven (0x11e872 vía slot 0x795c0; 8 records de
   0x6a, fin base+0x350): si `(s8)rec[+0x12] == 3` (equipado) y
   `getSetItemTypeId((s16)rec[+0]) == setTypeId` → count++ (u8).
2. Caso arma doble (@0x65d68): si `(s16)base[+0x1a8] ==
   (s16)base[+0x13e]` (misma arma en AMBAS manos) y
   `getSetItemTypeId(base[+0x1a8]) == setTypeId` (re-check) y
   `(s8)base[+0x150] == 3` (flag equipado de la mano DERECHA: 0x13e +
   0x12) → count−− (el set se contaba dos veces por la misma arma).

QUIRK: el conteo es u8 con wrap (lsls/lsrs 0x18) y el caso doble solo
comprueba el flag de la mano derecha (la izquierda se asume equipada
por la igualdad de ids). Callers: drawItemSimpleInfo @0x2e6a6,
drawItemSimpleInfo2 @0x2efdc, resetMyStat @0x5e558.

### 3.5 equiplimitvalue(itemId, kind) — ELF 0x66afc (G 0x76afc)

Valor de requisito del item según `kind` (return s16):

- `kind < 0` → return 0 (@0x66b00 blt).
- `kind <= 0x63` → return `(u16)ITEM_OPTION_DATA[itemId*0x1a + 2]`
  (ITEM_OPTION_DATA 0xe7bc2 vía slot 0x795f0; record 0x1a verificado:
  +0 s16 stat requerida, +2 u16 valor).
- `kind >= 100` → `req = (u8)ITEM_DATA[itemId*9 + 0]` (byte +0 vía
  slot 0x792e0); `base = ((kind−1)*4) / 3 + 0xa` (idiv @0x66b2e); si
  `req == 9` → `base = (base / 3) + 1` (segundo idiv @0x66b40); return
  base (u16).

HIPÓTESIS (kind >= 100): requisito escalado por nivel/estadística para
ciertos items (cat. 9 comprimida ÷3); verificar A/B contra el APK.
Callers: checkWearItemInven @0x282a6, checkWearItem @0x2b9be,
drawItemSimpleInfo @0x2e4ae, drawItemSimpleInfo2 @0x2eddc. En
checkWearItem: la stat del héroe (str/dex/vit/ene según
ITEM_OPTION_DATA[itemId*0x1a + 0] − 0x19, case_uqi) se compara con
este valor; menor → popup KEY_STR_1979/1980 y no equipa.

### 3.6 setItemSelectIndex(idx) — ELF 0x282f8 (G 0x382f8)

`m_nTempItemSelectIndex (0x10eafe, slot 0x79604) = (s16)idx`; si
`tmpItemInvenIdxDptr (0x11c93c, slot 0x79608) != 0` →
`m_nMainItemSelectIndex (0x10eafc, slot 0x7960c) = (s8)dptr[idx]`
(ldrsb — CON signo). Slots 0x79604/0x79608/0x7960c verificados en el
binario. Caller: solo sym.crystalExtractSelect zona +trans (pdc);
llamado desde itemSelectPopupKey @0x2dc1c, itemSelectPopupTouch
@0x2dc6c/0x2dd64, itemSelectPopupTouch2 @0x2ded0/0x2dfae.

### 3.7 getMainInvenItemIndex() — ELF 0x28334 (G 0x38334)

Return `(s16)m_nMainItemSelectIndex (0x10eafc)` vía slot 0x7960c
(literal 0x512d2 @0x28340, anchor base 0x2833a — verificado). Trivial.
Callers: crystalExtractSelect @0x2b756, crystalEquipPopupSelect
@0x2b7d2, handleItemInvenPopup +0xd6, gameMenuPaint +0x852.
(getItemSelectIndex 0x28324 ya PORTADA — shop.c.)

## 4. Clúster wear/strip y drops por nivel — u174 (CERRADO trazado 1:1, sin port)

### 4.1 checkWearItem(pItem, kind) — ELF 0x2b888 (G 0x3b888) — return 1 = se puede equipar

Gates sobre el item (s16)pItem[0] = id, (s16)pItem[0x10] = requisito de nivel,
kind = r1 ([sp,0x10] en el caller):

1. `id < 0` → 0 (@0x2b894 blt).
2. `getWeaponItemType(id) == 0` (es arma) → tipo de héroe: `t =
   ITEM_DATA[id*9 + 0]` (s8; vía heroID 0x11c5a1 → hero por clase);
   arma de OTRA clase (t 7..8 con héroe 2; t 4..5 resto) → popup
   KEY_STR_1979 → 0 (@0x2b8ac-0x2b8f4, case por heroID).
3. `kind == 4` → gates de skill dual (@0x2b8f4-0x2b958): arma de mano
   (t 4..5/6..8) exige mySkillLevel[0x42] (o [0x44]) > 0 Y mano derecha
   equipada ((s16)equipItemInven[+0x13e] >= 0) Y t en rango exigido
   (4..5 / 6..8 según skill); si no → popup KEY_STR_1979 → 0.
4. Nivel: `req = (s16)pItem[0x10]`; `req > 0` y `(s16)*(unitIndex[0]
   + 0x90) < req` → popup KEY_STR_1980 → 0 (@0x2b958-0x2b978).
5. `heroItemEquipAvailable[ITEM_DATA[id*9 + 0]] == 0` → 1 SIN checks
   (@0x2b98c beq; byte por tipo de item).
6. Requisito de stat (@0x2b990-0x2b9ca): `reqStat =
   (s16)ITEM_OPTION_DATA[id*0x1a + 0]`; `sel = reqStat − 0x19`;
   si `sel <= 3` (case_uqi @0x2b9a2, tabla @0x2b9a6 = {02,04,06,08}):
   `stat = (u16)*heroStat[sel]` (heroStr/heroDex/heroVit/heroEne por
   sel 0..3); `lim = equiplimitvalue(id, sel)` (§3.5); si `stat < lim`
   → popup KEY_STR_1979 → 0. Item sin reqStat válido → skip.
   QUIRK: el valor del case_uqi queda en r6 = (u32)(u16)(u8)sel y se
   pasa como arg1 de equiplimitvalue (= el itemId del §3.5) — 1:1
   verificado @0x2b9a6-0x2b9bc (lsls/lsrs 32); HIPÓTESIS: la intención
   era pasar el id del item (r6 se recicla); A/B al portear.
7. Éxito → 1 (r5=1 @0x2b984, épilogo @0x2b9fe).

Callers: changeWeaponPopupSelect @0x2c976, handlePressButton @0x347e0.

### 4.2 stripItemInven(unit, slot) — ELF 0x5f874 (G 0x6f874) — return 1 casi siempre

Desequipa el record `slot` de equipItemInven y lo mueve al inventario:

1. `slot < 0` → 1 sin hacer nada (@0x5f898 blt; r3=1 @0x5f896).
2. `id = (s16)equipItemInven[0x6a*slot] < 0` → 1 (@0x5f8ae blt;
   equipItemInven 0x11e872 vía slot 0x795c0).
3. `cur = (s8)*currentMainInvenSize (0x123b49)`; `max =
   (s8)*mainInvenMaxSize (0x123b48)`; `cur >= max` → 1 (@0x5f8c6 bge).
4. `empty = searchEmptyIdx(mainItemInven (0x123b4a), max)` (@0x5f892
   bl 0x627ae); `dst = mainItemInven + 0x6a*empty`.
5. `setItem(dst, 0x6a*slot, (s8)rec[0x12])` (@0x5f8de bl 0x64230) —
   QUIRK 1:1: el 2º arg es el offset 0x6a*slot, NO el id (queda con el
   residual de la búsqueda); irrelevante porque el `memcpy(dst, rec,
   0x6a)` de @0x5f8e8 SOBREESCRIBE el record completo.
6. `(*currentMainInvenSize)++` (byte) (@0x5f8ee-0x5f8f4).
7. Refresh visual por slot (case_uqi @0x5f8fa, tabla @0x5f8fe = {07,
   23, 20, 03, 23, 0b}, sobre slot−1): slot 1 → freeMyHelmet (0x58f28);
   slot 3 → freeMySword (0x59030); slot 4 → freeMyShield (0x59084);
   slot 6 → changeArmor+changeRighthand+changeLefthand+changeBoots+
   changeEtclayer (cadena 0x5f914-0x5f93c, todos con r1=0); slots 2/5
   → nada. Coincide con el mapping de §3.2/4.3 (3=mano dcha, 4=izda).
8. `(s16)equipItemInven[0x6a*slot] = −1` (@0x5f94e strh).
9. `cs = getCharSetType()`; `cs < 0` → return 0 (@0x5f956 blt; ÚNICO
   camino con 0); si no: `heroCharSet[cs]` (0x11c4f2): changeHead(unit,
   (s8)[cs*8+2]), changeBody(unit, (s16)[cs*8+4]), changeSetAnim(unit,
   (s16)[cs*8+0]), `*currentWeaponType (0x7d040) = (u8)
   getCurrentWeaponType()`, resetMyStat(unit) → return 1.

Callers: wearItem @0x5fb5a/0x5fb78/0x5fbb6/0x5fbea, fcn.000348a0 +0x86.

### 4.3 wearItemWithData(unit, rec, kind) — ELF 0x665e0 (G 0x765e0)

Equipa aplicando datos del record `rec` (0x6a bytes) + tipo de capa:

1. `rec == 0` o `kind < 0` → return sin hacer nada (@0x665e8/0x665ee).
2. `stripItem(unit, kind)` (@0x665f2 bl 0x5f9b8; libera la capa actual).
3. `costume = getCostumeImgNo((s16)rec[0])` (@0x665fa bl 0x5991c).
4. Cambio de capa por kind (case_uqi @0x66606, tabla @0x6660a = {08,
   32, 2e, 03, 32, 0d}, sobre kind−1): kind 1 → changeHelmet(unit,
   costume) (0x59844 @0x6661e); kind 3 → changeSword (0x59824 @0x6666a); kind 4 →
   changeShield (0x597c4 @0x66614); kind 6 → changeArmor (0x59884) +
   getRighthandCostumeImgNo→changeRighthand (0x5997c→0x598a2) +
   getLefthandCostumeImgNo→changeLefthand (0x5998c→0x598c0) +
   getBootsCostumeImgNo→changeBoots (0x5999c→0x598de) +
   getEtclayerCostumeImgNo→changeEtclayer (0x599ac→0x598fc); kinds 2/5
   → sin capa. MISMA tabla de slots que §4.2.
5. `cs = getCharSetType()`; `cs < 0` → return (@0x66672 blt);
   setHeroCharSetNumber(cs) (@0x66678 bl 0x46cf4, r0 = cs);
   changeHead(unit, (s8)heroCharSet[cs*8+2]), changeBody(unit,
   (s16)[+4]), changeSetAnim(unit, (s16)[+0]), `*currentWeaponType =
   (u8)getCurrentWeaponType()` (@0x666a0-0x666aa; slot 0x7d040),
   resetMyStat(unit).

QUIRK: a diferencia de §4.2, NO escribe −1 en el record origen (lo
hacen sus callers: stripItem interno / loadData / wearItem).
Callers: fcn.000348a0 +0xd2, loadData @0x4ddbc, wearItem @0x5fc6c.

### 4.4 getEquipItemWithEnemyLevel(level, kind, ...) — ELF 0x64a34 (G 0x74a34)

Elige un item equipable aleatorio cuya dificultad caiga en una banda
derivada del nivel del enemigo (para drops). return (s16) id o 0xffff.

1. Banda base por `tier = level / 10` (@0x64a3e idiv):
   tier 0 → min = level−2, max = level+3; tier 1 → min = level−2,
   max = level+4; tier >= 2 → min = level−1 + level/(−40) (= level−1−
   level/40), max = level+1 + level/8 (@0x64a68-0x64a86, literal).
2. Refino (@0x64a86-0x64ad8): si (u16)(level−100) <= 9 (level
   100..109) → min = level, max = level+1+level/8; si no: min > 99 →
   min −= 100; max > 99 → max −= 100; min < 0 → min = 0 (mvns/asrs
   @0x64ac2); min > max → (min, max) = (1, 100).
3. kind == 3 (@0x64ae6): min = level−22, max = level+13; si level > 22
   y max > 100 → cota doble (r7 = level−122, r6 = level−87, max = 100);
   si level <= 22 → min = 1, max = level+13. En el resto de kinds:
   r7 = min, r6 = max.
4. Clase de item: `cls = (kind == 3) ? 3 : 0` (@0x64b4e-0x64b58: r3 =
   kind−1 (u8); (u8)(kind−1) > 1 → cls = kind; kind 0/1/2 → 0, kind 3
   → 3). Coincide con el byte +1 de ITEM_DATA (0 normal, 3 set, §3.1).
5. Moneda: `r = getRandom(0x64)`; `wflag = (r <= 0x27) ? 1 : 0`
   (@0x64b60-0x64b76, adcs).
6. Barrido 1 (@0x64b8c-0x64c22): para id 0..0x363 (868 items), rec =
   ITEM_DATA + id*9 (slot 0x792e0), opt = ITEM_OPTION_DATA +
   id*0x1a + 6 (slot 0x795f0): cuenta candidatos si TODO: (a)
   checkEquipItem((s8)rec[0]) != 0; (b) rec[1] == cls; (c)
   (s8)rec[2] != −1; (d) getWeaponItemType(id) == wflag; (e)
   itemLv = (s16)opt[0] cumple (itemLv >= min) y (itemLv <= max o la
   doble cota de kind 3).
7. 0 candidatos → return 0xffff (@0x64c28, literal 0xffff @0x64ce8).
   Si no: `pick = getRandom(count) + 1` (@0x64c2a-0x64c3c); barrido 2
   idéntico (@0x64c3e-0x64cca, args por pila del caller: contador en
   [arg_8h], pick en [arg_10h], wflag/cls/opt por referencia) hasta
   alcanzar el pick-ésimo → return ese id; agotado → 0xffff.

HIPÓTESIS: banda = rango de dificultad de drop; kind = subselección
(normal vs set) + moneda de tipo de arma; A/B contra el APK.
Caller: setDropItemForEquip @0x4e422 (que copia a stDropItem 0x1101e4:
name strncpy 50 desde ITEM_NAME 0xf69ad + id*0x2d @+0x22, dptrs cPtO/
cOtP @+4/+8, ITEM_DATA[+1] @+0x10, ITEM_OPTION_DATA[id*0x1a+6] @+0x20,
+0x14 = 0x19, +0x18 = 0xf0).

### 4.5 handlePutCouponItemToInven() — ELF 0x1fa28 (G 0x2fa28) — validación pura

Valida canjear el coupon seleccionado del menú cash; NO mueve items:

1. `i = getSelectIndex()` (@0x1fa2a bl 0x28d80); `temp =
   getCashItemListTempStruct()` (@0x1fa30 bl 0x1fa18); `needed =
   temp[i]`, `itemId = temp[i+0x1e]`, `coupons = temp[i+0x3c]`
   (u32 cada uno, stride 4).
2. `total = getItemTotalCount(mainItemInven (0x123b4a, slot 0x792e8),
   (s8)*currentMainInvenSize (0x123b49, slot 0x792e4), 0x311)`
   (@0x1fa60 bl 0x65018) — el coupon es SIEMPRE el id 0x311.
   getItemTotalCount(arr, max, id): suma (s16)rec[2] de los records
   con (s16)rec[0] == id.
3. `total <= 0` → popup "쿠폰이 하나도 없네요~" @0x75168 → return 0.
4. `total < coupons` → `pct = total*100/coupons` (@0x1fa82 idiv);
   sprintf(tmpBuffer (0x10675c, slot 0x7922c), pct <= 0x31 ?
   "쿠폰이 %d장이나 모자라네요~" @0x75183 : "쿠폰 %d장만 더 있으면
   되겠네요~" @0x751a4, coupons − total) → popup → return 0.
5. `checkFullInven((s16)needed, (s16)itemId) != 2` → popup
   KEY_STR_2001 @0x751da → return 0; `== 2` → return 1 (sin consumo).

HIPÓTESIS: el consumo de coupons y la entrega del item los hace el
caller (gameMenuPaint +0xbee) tras el return 1; A/B al portear.

## 6. setItemLevel (0x63bb0) — generación de item con nivel y opciones — u184 (CERRADO trazado 1:1, sin port)

Firma (capstone 0x63bb0..0x64226, completo; PDC garbled en las case tables — resueltas leyendo los bytes crudos con elfread, convención `__gnu_thumb1_case_uqi` 0x6e990 verificada por desensamblado: `dest = lr + byte*2`, lr = bl+4, byte SIN signo):

`void setItemLevel(StItemGen* dst, s16 id, u8 arg3, s16 level)` — r0 = dst, r1 = id, r2 = arg3 (guardado en sp+8), r3 = level. Record dst: ≥ 0x57 bytes (0x2a + nombre 45).

**Globals (GOT base 0x79eb4, var_ch = 0x63bbe + lit 0x162f6 @0x63eb0):** ITEM_NAME = \*[0x792fc] (stride fijo **45** bytes/nombre), ITEM_OPTION_DATA = \*[0x795f0] (records 0x1a), ITEM_DATA = \*[0x792e0] (records 9), WEAPON_TYPE_OPTION_DATA = \*[0x79d7c] (lit 0xfffffec8 @0x64228), ARMOR_TYPE_OPTION_DATA = \*[0x79d80] (lit 0xfffffecc @0x6422c). Llamadas: strcpy (blx 0x1ad28), getRandom 0x6baf4, __aeabi_idiv 0x6e9b8, checkEquipItem 0x63b3c, getWeaponItemType 0x63894, getLegendBonusValue 0x626ec (FALTANTE), case_uqi 0x6e990. Callers: setItem 0x6425a, getDropItem 0x4e92e, drawMakingItemPopup 0x2bc4e.

**1. Cabecera:** `dst[+0x00] = (half)id`; `dst[+0x02] = 1`; `dst[+0x10] = (half)level` (0x63bc0); strcpy(dst+0x2a, ITEM_NAME + 45*id) (0x63bc8..0x63bd8: r1 = 45*id + \*[0x792fc]).

**2. Rango (dst+0x04, byte)** — si `id <= (word)\*[0x7a217]` (cmp r3,r2 @0x63bec, límite leído de GOT 0x7a217; PDC decía 0x363) y `(s16)ITEM_OPTION_DATA[id*0x1a + 0x18] > 0` (0x63bf0..0x63bfc):
- tipo = (u8)ITEM_DATA[id*9 + 1] (0x63c04); **tipo ∈ {3,4}** (subs #3, cmp #1, bhi @0x63c06-0a) → `dst[+4] = getRandom(3)`.
- si no: `r = getRandom(100)` (0x63c16):
  - **level ≤ 29** (ldrsh dst+0x10, cmp 0x1d @0x63c22): r ≤ 0x32 → rank 0; 0x33..0x50 → rank 1 (strb r5=1 @0x63c46); 0x51..0x62 → rank 2 (0x63c50); ≥ 0x63 → rank 3 (0x63c54).
  - **level ≥ 30**: r ≤ 0x28 → rank 0; 0x29..0x4b → rank 1; 0x4c..0x5f → rank 2; ≥ 0x60 → rank 3.
- fuera (id > límite u opt[+0x18] ≤ 0): rank 0 (0x63c58).

**3. Campos base:** dst+0x06/+0x08/+0x0a (half) = −1; +0x0c (byte) = 0; +0x0e (half) = 0 (0x63c5c..0x63c6a). `dst[+0x12] = (u8)arg3` (0x63c76); si `(s8)ITEM_DATA[id*9+1] <= 2` y `checkEquipItem((s8)ITEM_DATA[id*9]) == 0` → `dst[+0x12] = (u8)ITEM_DATA[id*9+1]` (0x63c7e..0x63c9e; si checkEquipItem ≠ 0 se conserva arg3).

**4. Opciones base de ITEM_OPTION_DATA** (r7 = ITEM_OPTION_DATA + id*0x1a, 0x63ca0..0x63cd8): dst+0x14 (half) = opt[+0xa]; dst+0x16 (half) = opt[+0xe]; dst+0x18 (byte) = (u8)opt[+0x10]; dst+0x19 (byte) = (u8)opt[+0x14]; dst+0x1a..+0x1d (4 bytes) = 0xff; dst+0x1e (half) = opt[+0x12]; dst+0x20 (half) = opt[+0x16]; dst+0x22/+0x24/+0x26/+0x28 (half) = 0.
- **Legend (dst+0x12 ∈ {3,4})** (0x63cda..0x63d04): `dst+0x1e = getLegendBonusValue((s16)opt[+0x12], level, (s8)dst[+0x12])`; `dst+0x20 = getLegendBonusValue((s16)dst[+0x20], level, (s8)dst[+0x19])`.

**5. Escalado arma/armor** — wtype = getWeaponItemType(id) (0x63d0c); lvl = (u16)level (r5).
- **wtype == 0 (arma)**: ajuste de tier por dst+0x12 (switch (s8)dst[+0x12]−1 ∈ 0..3, case table @0x63d26 = bytes `02 06 04 06`): type1 → lvl += 1 (0x63d2a); type2 → lvl += 3 (0x63d32); type3 → lvl += 2 (0x63d2e); type4 → lvl += 3 (0x63d32); otro → sin ajuste (bhi 0x63d38). Luego (0x63d38..0x63d62): `atk = lvl + 4*lvl/3 + 33 + 35*lvl*lvl/625` (r0 = 4*lvl/3 + 0x21 @0x63d3c..0x63d4a; r0 = 0x23*lvl²/0x271 @0x63d4c..0x63d52; r5 = suma, (u16)) → `dst[+0x16] = (half)atk` (0x63d62). Después switch por **subtype ITEM_DATA[id*9] ∈ 0..8** (ldrsb @0x63d64, cmp #8 bhi @0x63d68 → fuera; case table @0x63d74 = bytes `08 05 0a 0d 10 12 1f 2c 3b`, r3 = (s16)atk):
  - sub0 → 0x63d84: `dst[+0x14] = atk − atk/10` (90%).
  - sub1 → 0x63d7e: atk += 3*atk/100 → dst+0x16; `dst[+0x14] = atk − 15*atk/100` (85%).
  - sub2 → 0x63d88: atk += atk/50 → dst+0x16; `dst[+0x14] = atk − atk/20` (95%).
  - sub3 → 0x63d8e: atk += atk/20 → dst+0x16; dst+0x14 = 85% atk.
  - sub4 → 0x63d94: atk += 46*atk/100 → dst+0x16; dst+0x14 = 85% atk.
  - sub5 → 0x63d98: atk += 48*atk/100 → dst+0x16; dst+0x14 = 95% atk.
  - sub6 → 0x63db2: atk += 49*atk/100 → dst+0x16; `dst[+0x14] = atk − atk/5` (80%).
  - sub7 → 0x63dcc: atk += 27*atk/100 → dst+0x16; dst+0x14 = 85% atk.
  - sub8 → 0x63dea: atk += atk/25 → dst+0x16; dst+0x14 = 90% atk.
- **wtype == 1 (armor)** (0x63e0c..0x63e24): condición `(s8)ITEM_DATA[id*9] − 9 <= 7` (subtype 9..16); switch sobre subtype−9 (case table @0x63e2a = bytes `0d 04 27 27 27 21 1e 17`, 8 entradas):
  - sub9 → 0x63e44: `dst[+0x14] = lvl + 6`; `dst[+0x16] = lvl/10 + 5`.
  - sub10 → 0x63e32 (común): `dst[+0x14] = 9*lvl/10 + 4`; dst+0x16 = 0.
  - sub11/12/13 → 0x63e78: `dst[+0x14] = 6*lvl/10 + 3`; dst+0x16 = 0.
  - sub14 → 0x63e6c: `dst[+0x14] = (lvl + 10) * 2`; dst+0x16 = 0.
  - sub15 → 0x63e66: `dst[+0x14] = lvl * 10`; dst+0x16 = 0.
  - sub16 → 0x63e58: `dst[+0x14] = lvl/5 + 1`; dst+0x16 = 0.
- **wtype == −1 (no equipable)** → RETURN inmediato (0x63e96..0x63e9a: adds #1, beq 0x64224) — sin bono salvaje ni opciones.

**6. Bono salvaje por dst+0x12 ∈ {1..4}** (switch (s8)dst[+0x12]−1, table @0x63eac = `0e 1f 29 45`; fuera → skip 0x63f7e):
- type1 → 0x63ec8: `dst+0x14 += getRandom(dst+0x14/100)`; `dst+0x16 += getRandom(dst+0x16/100)` (cola común 0x63f5e..0x63f7c).
- type2 → 0x63eea: r7 = getRandom(3)+3; `dst+0x14 += getRandom(3*(s16)dst+0x14/100)`; `dst+0x16 += getRandom(3*(s16)dst+0x16/100)` (0x63f48: ×3 = lsls1+add, idiv 0x64).
- type3 → 0x63efe: `dst+0x14 += getRandom((s16)dst+0x14/50)`; `dst+0x16 += getRandom((s16)dst+0x16/50)` (idiv 0x32).
- type4 → 0x63f36: r7 = getRandom(3)+1; mismo ×3/100 que type2.
- (r7 queda = nº de dados, solo se reusa como contador de opciones abajo — no multiplica aquí.)

**7. Cap arma:** si wtype == 0 (0x63f80..0x63f86) y `(s16)dst[+0x14] >= (s16)dst[+0x16]` → `dst[+0x14] = dst[+0x16] − 1` (0x63f8a..0x63f9a).

**8. Conteo de slots ocupados** (0x63f9c..0x63fb6): `r6 = nº de k ∈ 0..4 con (s8)dst[+0x18+k] != −1` (QUIRK: escanea 5 de los 6 bytes de id; el +0x1d nunca se cuenta).

**9. Asignación de opciones aleatorias** — bound = (s8)dst[+0x12] (el TIPO manda: 1..4 slots); arma (wtype 0, loop 0x63fc6..0x640c0) usa WEAPON_TYPE_OPTION_DATA, armor (wtype 1, loop 0x640d2..0x641c8) usa ARMOR_TYPE_OPTION_DATA; por iteración i ∈ 0..bound−1:
- id de opción: switch (s8)dst[+0x12]−1: arma type1/2/3/4 → `getRandom(8/14/18/18)` (table @0x63fd4 = `02 04 06 06`); armor type1/2/3/4 → `getRandom(7/14/18/18)` (table @0x640e0 = `02 04 06 06`); otro tipo → r5 sin cambiar (bhi 0x63fea/0x640f6, i>0 reusa el id anterior — QUIRK).
- roll de valor: `n = (s16)dst[+0x10]/10 + 1`; `r7 = getRandom(n)`; `r7 = max(r7, n/2)` (0x63fea..0x64024 y 0x640f6..0x64130: redondeo hacia 0 con signo).
- dedupe: scan j ∈ 0..r6−1 (r6 = slots asignados; inicial = conteo §8) de `dst[+0x18+j]`: si ya existe `table[2*r5]` → ACUMULA: `dst[+0x1e+2j] += (s8)table[2*r5+1] * r7` (0x64062..0x64086 / 0x6416a..0x6418e; (u16)); si no existe → slot nuevo: `dst[+0x18+i] = (u8)table[2*r5]`; `dst[+0x1e+2i] = (u16)((s8)table[2*r5+1] * r7)`; si el valor da 0 → 1 (0x641f0..0x641f4 / 0x6421e..0x64220: lsls pone Z); r6++ solo en slot nuevo.

**10. Return** 0x64224 (sp += 0x24; pop r4-r7,pc).

**Interpretación de campos (HIPÓTESIS de nombres, ASM literal arriba):** +0x04 = rank (0..3); +0x10 = nivel requerido del item; +0x12 = clase de equipamiento (arma type1..4 / armor; determina nº de slots y pool); +0x14/+0x16 = par de stats (arma: min/max damage — el cap §7 es coherente con min < max; armor: defensa en +0x14 y 0 en +0x16); +0x18..+0x1d = 6 ids de opción (bytes), +0x1e..+0x29 = 6 valores (halfs); +0x2a = nombre (45). Subtipos arma 0..8 y armor 9..16 = columna 0 de ITEM_DATA (misma que usa getWeaponItemType/checkEquipItem).

- Anchors: GOT base 0x79eb4 (lit 0x162f6 @0x63eb0, base = 0x63bbe + lit — NO alinear, verificado); slots: ITEM_NAME 0x792fc, ITEM_OPTION_DATA 0x795f0, ITEM_DATA 0x792e0, WEAPON_TYPE_OPTION_DATA 0x79d7c, ARMOR_TYPE_OPTION_DATA 0x79d80; límite id = word \*[0x7a217]; 6 case tables leídas byte a byte (0x63d26, 0x63d74, 0x63e2a, 0x63eac, 0x63fd4, 0x640e0) y TODOS los dests verificados dentro de la función.

## 5. PENDIENTES

1. u171: callers de addGem (0x49cd0) — grep en pdc al portear.
2. u171: HIPÓTESIS §1.5 (rol de "shareGData": espejo anti-tamper vs
   compatibilidad externa) — A/B contra el APK al portear.
3. u171: HIPÓTESIS §1.7 paso 3 (r5 = 0 en el reset de startGameInit) —
   verificar con capstone al portear.
4. u171: RESUELTO — encapData (0x4cd5c) y decapData (0x4d4a0) ya PORTADAS
   (pre-u119, save.c save_encap_data/save_decap_data; ver SUBSISTEMAS).
5. u172: semántica del byte +0 de ITEM_DATA (group con ldrsb → con signo) y
   del umbral 0x1a en §2.5/§2.6 (¿grupo de consumibles?) — A/B contra el
   APK al portear.
6. u173: HIPÓTESIS §3.5 (kind >= 100: requisito escalado; cat. 9 ÷3) —
   A/B contra el APK al portear.
7. u173: QUIRK §3.1 colisión set 0 vs "no encontrado" en getSetItemTypeId
   — comprobar callers al portear (ninguno distingue hoy).
8. u173: confirmar callers de setItemSelectIndex (0x282f8) con capstone
   al portear (pdc lista 5 xrefs de popups de selección de item).
9. u174: HIPÓTESIS §4.1 paso 6 (r6 reciclado como arg1 de
   equiplimitvalue en checkWearItem) — A/B contra el APK al portear.
10. u174: HIPÓTESIS §4.4 (banda de drop; kind 3 doble cota) y §4.5
    (consumo del coupon en el caller gameMenuPaint +0xbee) — A/B.
11. u174: QUIRK §4.2 setItem(dst, 0x6a*slot, ...) tapado por memcpy —
    mantener 1:1 en el port y anotarlo.
12. u200: en drawItemInfo 0x5e592, tras llamar a getSetBonusValue hay un
    switch uqi INLINE sobre el mismo statId (@0x5e5a0..0x5e5a6, jumptable
    propia) — decidir al portear si es búsqueda de nombre de stat (rodata)
    o duplicado del cálculo; no trazado aún.


## 7. getSimpleInfo (0x4bf40, 12 B) + getSetBonusIdx (0x65da4..0x65dd0, 44 B) — u196 (CERRADO trazado 1:1, sin port)

**getSimpleInfo** (0x4bf40, .dynsym #1545): `return &m_stSimpleInfo` — `ldr r0,[pc,#4]` (pool 0x4bf48, pc=Align(0x4bf44,4) ABAJO) + `add r0,pc` (pc=0x4bf46) + `ldr r0,[r0]` con slot 0x79a74 → 0x11019c m_stSimpleInfo (68 B, .dynsym #1544). Devuelve el PUNTERO (una sola deref, no dos). Caller: 0x4bf4e, primera instrucción útil de drawSimpleInfoAni 0x4bf4c (FALTANTE vecino).

**getSetBonusIdx** (0x65da4, .dynsym #1028): `s8 getSetBonusIdx(s16 id /*r0*/)`.
Tabla en \*(0x79794) → 0xe76e6 (rodata): 0x6b = 107 entradas × 8 B; campo [0] = s16 comparado (dump inicial: {0,2,0,0x64},{0,3,1,0x32},{1,2,0x1b,0xa},{1,3,1,0x96} — HIPÓTESIS: {setIdx, slotIdx, statId, value}); loop r2 += 8 (stride 8, NO 4), r3 contador de 1 B (`lsls/lsrs 0x18` = (u8), trunc si >255 — inalcanzable con 107). Coincidencia → return (s8)r3; agotado → return (s8)0xff = −1. Callers (barrido BL): 0x2e608, 0x2ef3e (cluster drawItemInfo popup), 0x5e566.

## 8. getSetBonusValue (0x62654) + getLegendBonusValue (0x626ec) — u200 (CERRADO trazado 1:1, sin port)

Par de funciones de BONUS por estadística sobre el valor base; gemelas en
estructura (switch uqi de 0x22 entradas + gate de nivel > 99), distinta
tabla de incrementos.

### 8.1 getSetBonusValue(setIdx /*r0*/, level /*r1*/) — ELF 0x62654 / G 0x72654

Trazado capstone 0x62654..0x626ea completo:
1. `if (setIdx < 0) return 0` (0x62656..0x6265a: r3=0; blt 0x626e4 → return r3).
2. `rec = *(GOT 0x79794) + 8*setIdx` — **MISMA tabla que getSetBonusIdx
   (u196 §7): \*(0x79794) = 0xe76e6, 107 entradas × 8 B** (verificado con
   elfread: word @0x79794 = 0xe76e6). Layout por entry (8 B): [0] s16
   (comparado en getSetBonusIdx), [4] s16 statId, [6] s16 valor base.
3. `statId = (s16)rec[+4]` (ldrsh @0x62668); `if (statId == 0x1d) return
   (s16)rec[+6]` — stat 29 = SIN bonus (default path 0x626de: r2 = tabla +
   8*setIdx, r3 = ldrsh [r2+6]).
4. `if (level <= 0x63) return (s16)rec[+6]` (0x6266e: cmp #0x63, ble
   0x626de) — **QUIRK ASM literal: el bonus de set solo aplica con level
   > 99**; con level <= 99 devuelve el valor base sin incremento.
5. `base = (s16)rec[+6]` (0x62672-74); `if ((unsigned)statId > 0x21)
   return base` (0x62676-78: bhi 0x626e4).
6. switch (uqi 0x6e990, **jumptable @0x6267e = 0x22 bytes**, dest =
   0x6267e + b*2) sobre statId; incremento sobre base:

| statId | incremento | addr ELF |
|---|---|---|
| 0 | +1000 (movs 0xfa; lsls #2) | 0x626a0 |
| 1 | +500 (adds 0xf5 + adds 0xff, 2 insns porque 500 > 255) | 0x626a8 |
| 2,3,18,19,21,24,29,30,31,32 | +0 (cae al return) | 0x626e4 |
| 4 | +43 (0x2b) | 0x626ba |
| 5,6,7,8,9,10,11,12 | +150 (0x96) | 0x626d2 |
| 13 | +8 | 0x626be |
| 14,17 | +30 (0x1e) | 0x626c6 |
| 15 | +100 (0x64) | 0x626ce |
| 16 | +55 (0x37) | 0x626c2 |
| 20 | +80 (0x50) | 0x626ca |
| 22 | +19 (0x13) | 0x626d6 |
| 23,27 | +50 (0x32) | 0x626da |
| 25 | +15 (0xf) | 0x626ae |
| 26 | +20 (0x14) | 0x626b2 |
| 28 | +12 (0xc) | 0x626b6 |

  (los ids > 0x21 ya retornaron en el paso 5; los 0/1 con +1000/+500 son
  los stats "mayores" del set.)

**Callers** (barrido BL sobre PT_LOAD): 0x2e68c, 0x2efc2 (cluster
drawItemInfo popup — junto a getSetBonusIdx 0x2e608/0x2ef3e de u196; en
0x2efbe arg1 = ldrsh [record+0x10] = campo de nivel del item, resultado a
sprintf 0x1ad34), 0x5e592 (drawItemInfo interior; a continuación repite el
mismo switch uqi inline @0x5e5a6 — código duplicado, ver PENDIENTES).

### 8.2 getLegendBonusValue(base /*r0*/, level /*r1*/, statId /*r2*/) — ELF 0x626ec / G 0x726ec

Trazado capstone 0x626ec..0x62783 completo:
1. `if (level <= 0x63) return base` (0x626f0-2: ble 0x62782, r0 intacto) —
   mismo gate > 99.
2. `if ((unsigned)statId > 0x21) return base` (0x626f4-6: bhi 0x62780,
   0x62780 = adds r0,r3,#0).
3. switch (uqi, **jumptable @0x626fe = 0x22 bytes**) sobre statId;
   incremento sobre r3 = base (r0 es arg0, NO se recalcula):

| statId | incremento | addr ELF |
|---|---|---|
| 0 | +200 (0xc8) | 0x62720 |
| 1 | +300 (movs 0x96; lsls #1 = 0x12c) | 0x62726 |
| 2 | +12 (0xc) | 0x6272e |
| 3 | +15 (0xf) | 0x62734 |
| 4,14,18,19,28 | +8 | 0x6273a |
| 5,6,7,8 | +30 (0x1e) | 0x62740 |
| 9,10,11,12,16 | +5 | 0x62746 |
| 13 | +10 (0xa) | 0x6274a |
| 15,24,29,31,32 | +0 | 0x62780 |
| 17 | +72 (0x48) | 0x62750 |
| 20 | +100 (0x64) | 0x62756 |
| 21 | +40 (0x28) | 0x6275c |
| 22 | +60 (0x3c) | 0x62762 |
| 23,25 | +98 (0x62) | 0x62768 |
| 26,27 | +35 (0x23) | 0x6276e |
| 30,33 | +11 (0xb) | 0x62774 |

  (33 > 0x21 es INALCANZABLE — el paso 2 ya retornó; la entry de la
  jumptable es residuo, igual que la 15 en getSetBonusValue.)

4. `pop {pc}` (0x62782) — función hoja de 1 push.

**Callers** (barrido BL): 0x63cee y 0x63d00 — EXACTAMENTE los 2 que ya
citaba §6 (setItemLevel u184, paso Legend 0x63cda..0x63d04):
`dst+0x1e = getLegendBonusValue((s16)opt[+0x12], level, (s8)dst[+0x12])` y
`dst+0x20 = getLegendBonusValue((s16)dst[+0x20], level, (s8)dst[+0x19])`.
La tabla de incrementos es la que el paso Legend de setItemLevel venía
usando con la etiqueta HIPÓTESIS — ahora queda cerrada con direcciones.

**Diferencia getSet vs getLegend**: getSet lee {statId, base} de la entry
de tabla (arg0 = setIdx, sin acceso a statId externo) y usa SU tabla de
incrementos; getLegend recibe {base, statId} como args y usa la tabla de
Legend. Misma jaula (level > 99, statId 0..0x21), tablas distintas.

## 9. UI de inventario (lote 1/3): drawInvenPopup + drawInGameMenuInventory + drawGameUIGemItemBoxIphone — u248 (CERRADO trazado 1:1, sin port)

Tres FALTANTES de INVENTARIO/EQUIPO trazadas (2026-12-15 sesión 2).
Anchor GOT 0x79eb4. Draw: estructura completa + globals; detalle de
píxeles diferido regla 4 [G] (igual que contract_ingamemenu §13-15).

### 9.1 drawInvenPopup(x /*r0*/, y /*r1*/, w /*r2*/, h /*r3*/) — ELF 0x29b30 (G 0x39b30), 16 B

Wrapper trivial: `drawGameUIBox 0x61670(x, y, w, h, 0, 5)` — push
{r0,r1,r4,lr} reserva los slots de pila, sp[0]=0, sp[4]=5 @0x29b34-38,
bl @0x29b3a con r0-r3 intactos. Callers (blsweep): bl @0x32240 y
bl @0x325c4 — CORRECCIÓN u250: NO son una función estática; son
drawItemSelectPopup 0x3221c (192 B) y drawItemSelectPopup2 0x325a8
(176 B), ya ENTENDIDAS en u218 (contract_items §1).

### 9.2 drawInGameMenuInventory() — ELF 0x31e00 (G 0x41e00), 316 B (0x31e00..0x31f3c)

Caller ÚNICO: gameMenuPaint bl @0x42268 (blsweep). Inventario del menú
in-game con 3 pestañas.

```
anchor r4 = 0x79eb4
drawGameUIBox 0x61670(0, 0, *(0x1ec190), *(0x1ec18c), 0, 2)  @0x31e20
    (SCRWIDTH/GOT 0x791f8, SCRHEIGHT/GOT 0x79200 — pantalla completa)
drawGameUIWidthBox 0x61964(4, 4, 0x72, 0, sp0=0x11)          @0x31e30
GRP_SetColor 0x69228(0x94a6c4); GL_SetFontType 0x6c278(2);
drawThickString 0x61e82("KEY_STR_9"@0x75c15, 0x39, 0xe, 4)   @0x31e4a
GL_SetFontType(0);
switch ((s8)*0x10ea3a inventorySelectidx, GOT 0x79730):      @0x31e62-8c
    1 → size = (s8)*0x122e07 currentStuffInvenSize (GOT 0x794ac);
        arr  = 0x122e08 stuffItemInven (GOT 0x7961c)
    2 → size = (s8)*0x120645 currentCardInvenSize (GOT 0x794b0);
        arr  = 0x120646 cardItemInven (GOT 0x79314)
    0 → size = (s8)*0x123b49 currentMainInvenSize (GOT 0x792e4);
        arr  = 0x123b4a mainItemInven (GOT 0x792e8)
    otro → size = arr = 0
drawMyInventoryOnMenu 0x31ca4(0, 0x39, size, arr)            @0x31e98
    (dynsym drawMyInventoryOnMenu, 348 B — callee, r1=0x39 reciclado
    del drawThickString, verificado con pseudocódigo 65944+)
GL_SetFontType(1);
GRP_SetColor 0x69228(0x313958);
GRP_FillBox 0x69370(*(0x1ec188) + 0xa, 0x28, *(0x1ec190)/2 - 0x14,
    *(0x1ec18c) - 0x41, 0, 2)                                @0x31ecc
if ((s8)*0x10eddc (GOT 0x79704) == 1) {                      @0x31ed6
    idx = (s8)*0x10edec (GOT 0x7969c);
    if (idx < size)
        drawItemSimpleInfo2 0x2e9e8(0x6a, *(0x1ec188) + 0xa,
            arr + 0x6a*idx, 0x1e)                            @0x31ef4
}   (tooltip/detalle del item bajo el cursor; stride 0x6a por entrada)
```

QUIRK: drawMyInventoryOnMenu recibe r0=0 y r1=0x39 sin reasignar desde
GL_SetFontType(0)/drawThickString (reciclaje de registros, no parámetros
calculados). Nombres inventorySelectidx/current*InvenSize/*ItemInven =
etiquetas Ghidra coherentes con la semántica del switch (HIPÓTESIS de
denominación, trazado verificado).

### 9.3 drawGameUIGemItemBoxIphone(x, y, w, h, grade) — ELF 0x3fb10 (G 0x4fb10), 288 B (0x3fb10..0x3fc30)

C++ mangled `_Z26drawGameUIGemItemBoxIphoneiiiii` (5 ints; 5º arg en
[sp+0x30] dentro del cuerpo). Caller ÚNICO: bl @0x3fcf8 (función de
tienda de gems, bloque ITEMS/TIENDA). Caja de compra de gems IAP.

```
if (grade > 5) return;                                   @0x3fb1e-20
drawGameUIBox 0x61670(x, y, h, 0xb, 0, 0xb)              @0x3fb2e
    (OJO: r2 = h del argumento, r3 = 0xb fijo — QUIRK aparente del
    orden de args en la llamada original)
GRP_SetColor 0x69228(0xd3f39);
GRP_FillBox 0x69370(x+3, y+3, 0x12, 0x12, 0, 2)          @0x3fb4a
img = *(*(0x792d4) + 0xfc + 0x18)   // *(0x11c784), bss —
    base gamePlayingImg 0x11c670 (u245) + campo 0xfc + 0x18
GRP_DrawImage 0x6964a(img, x+2, y+2, 0, 0)               @0x3fb62
GRP_SetColor(0xffbe31);
tmp = *(0x7922c) = 0x10675c (tmpBuffer);
sprintf blx 0x1ad34(tmp, "%d Gems"@0x76603,
    *(GOT 0x79454 → 0xba994)[grade])                     @0x3fb82
    — tabla de precios en gems: [10, 22, 35, 62, 125, 260]
GL_DrawString 0x6c414(tmp, x+0x28, y+0xc, 3)             @0x3fb92
GRP_SetColor(0x27887c);
GRP_FillBox(x+3, y + h - 0x13, w - 6, 0x10, 0, 2)        @0x3fbb2
GRP_SetColor(0xd3f39);
GL_DrawString("Price"@0x75c1f, x+0xa, y-0xb, 3)          @0x3fbca
GRP_SetColor(0xd7ecff);
sprintf blx 0x1ad34(tmp, "$ %s"@0x7668d, 0xba970 + 6*grade)  @0x3fbe8
    — tabla de precios USD stride 6: "0.99","1.99","2.99","4.99",
    "9.99","19.99" (GOT 0x798b4 → 0xba970)
GL_DrawString(tmp, x + w - 0x12, y-0xb, 5)               @0x3fbfa
```

Los dos precios (gems y USD) salen de tablas .rodata estáticas alineadas
al grade 0..5; el gating inicial `grade > 5` es la única validación.

## 10. UI de inventario (lote 2/3): drawInGameMenuEquipItem + drawCharEquip + drawEquipDetail — u249 (CERRADO trazado 1:1, sin port)

Tres FALTANTES trazadas (2026-12-15 sesión 2). Draw regla 4 [G]:
estructura + globals + callers verificados por trazado propio; flujo
interno largo contrastado con pseudocódigo del admin (64228-64887,
64887-65010, 64496+). Anchor GOT 0x79eb4.

### 10.1 drawInGameMenuEquipItem() — ELF 0x31528 (G 0x41528), 592 B (0x31528..0x31778)

Caller ÚNICO: gameMenuPaint bl @0x421ea (blsweep). Pantalla "EQUIP" del
menú in-game.

```
memset(sp+0x78, 0, 0x90)  [PLT 0x1ad10]      @0x31532 — buffer local
    de nombres de slot; literales escritos por words: "NECK"
    (0x4b43454e@sp+0x78), "HEAD" (0x44414548@sp+0x88), "RING"
    (0x474e4952@sp+0x98), "R HA"+"ND" (0x41482052/0x444e@sp+0xa8/ac),
    "L HA"+"ND" (0x4148204c@sp+0xc8, 0x444e@sp+0xcc), +0xdc... — los 6
    nombres de hueco de equipo
bucle r5 = 0..9 (cmp #9 @0x31694, bne @0x31696): rellena las 10
    entradas del hueco seleccionado (vst2.16 @0x31690 — copia SIMD
    16-bit de los campos del item al buffer)
drawEquipDetail 0x31180(0xa, *(0x1ec184 CY) - (sp[0x18] >> 1) + 0x64)
    @0x316a8 (centrado vertical del panel de detalle)
drawCharEquip 0x30f54(0, 0)                  @0x316b0
GRP_SetColor 0x69228(0x313958); ... (fila inferior de stats desde
    sp[0x2c]/sp[0x28], pseudocódigo 64887+)
```

### 10.2 drawCharEquip() — ELF 0x30f54 (G 0x40f54), 556 B (0x30f54..0x31180)

Caller ÚNICO: drawInGameMenuEquipItem bl @0x316b0 (blsweep). Dibuja el
personaje con su arma equipada y el nombre del item del hueco.

```
hero = *(0x11181c) (GOT 0xfffff464 → slot 0x79418; unitIndex —
    verificado pool [0x31150])
drawUnit 0x?(0, 0x78, 0x91, 0) — héroe en (0x78, 0x91) (pseudocódigo
    64228+; dirección de drawUnit citada en port existente)
paginación: __aeabi_idivmod/__aeabi_idiv (blx 0x6ea94/0x6e9b8) por 3 —
    3 items por página del hueco (r6 = índice, gates r6-4 / r6-3)
    @0x30f80-bc
selected = (s8)*0x10ea3e inGameMenuSelectIdx (GOT 0xfffff83c →
    0x79678) @0x30fc4-ce
if (pageIdx != selected) → resaltar: GRP_SetScale 0x69241(3) +
    GRP_DrawSubImageEX 0x69669(0xca, 0x50, 0x12, 0x12, ...) — marco
    18x18 escalado x3 (pseudocódigo 64340+)
nombre del item: sprintf "+%d %s"@0x76?? sobre tmpBuffer 0x10675c
    (getLocalizedString 0x1cc74 de *(0x11e89c)), strcpy PLT;
    getImageStringLength 0x61e65; GRP_SetColor(0) + GRP_SetAlpha
    0x69230(0x64) + GRP_FillBox(0xbe, 0x33, *(0x106760), 0x10) —
    sombra; getItemStrColor 0x29b41 + GL_DrawString(tmp, 0xbe, 0x35, 1)
    (color por rareza del item)
img del item: *(GOT → 0x11c670 gamePlayingImg) base (pseudocódigo
    64360+: GRP_DrawImage del icono)
```

QUIRK: los "+" del nombre (sprintf "+%d %s") salen del nivel de mejora
del item; el hueco NO seleccionado se dibuja con scale 3 como marco de
selección (no al revés) — verificado contra pseudocódigo 64340-64360.

### 10.3 drawEquipDetail(x /*r0*/, y /*r1*/) — ELF 0x31180 (G 0x41180), 936 B (0x31180..0x31528)

Caller ÚNICO: drawInGameMenuEquipItem bl @0x316a8 (blsweep). Panel de
stats del héroe con bonuses del equipamiento.

```
hero = *(*(GOT 0x79318)) = *(*(0x11181c))  (r4 = unidad héroe,
    trazado propio @0x3118a-90)
drawGameUIBox 0x61670(x+0xe, y+0x73, 0xd4, 0x4e, 0, 3)      @0x311a0
GRP_SetColor 0x69228(0x313958);                             @0x311ba
GRP_FillBox 0x69370(x+0x1e, y+0x76, 0xb4, 0x10, 0, 1)       @0x311ce
labels (verificados con cstr, GL_DrawString):
    "R.ATK"@0x75f14 (x+0x46, y+0x78), "L.ATK"@0x75f1a (x+0x46, y+0x8b),
    "CRI"@0x75f20 (x+0x46, y+0x9e), "DMG"@0x75f24 (x+0x7d, y+0x9e),
    "DEF"@0x75f28 (x+0x46, y+0xb1), "HIT"@0x75f2c (x+0x7d, y+0xb1)
GRP_SetColor(0x2c99bd) + getPlusAbilityByBuf 0x58019(hero, 0x2f) por
    stat (pseudocódigo 64496+) — valores verdes si hay bonus
resto (0x31200..0x31528): lectura de stats del héroe + bonus de set
    (getSetBonusIdx/campos +0x?? de la unidad) y valores numéricos;
    trazado fino diferido al port (regla 4 [G], draw puro sin efectos
    sobre estado)
```


## 11. UI de inventario (lote 3/3): drawItemTmpInven + drawItemTmpInven2 — u250 (CERRADO trazado 1:1, sin port)

Las dos últimas FALTANTES de INVENTARIO/EQUIPO (2026-12-15 sesión 2).
Draw regla 4 [G]. Anchor GOT 0x79eb4. Son GEMELAS: el diff de sus
callees en pseudocódigo (66080-66461 vs 66555-66922) es vacío salvo el
nombre propio; difieren en literales de pool y en el popup que las
llama.

### 11.1 drawItemTmpInven(x, y, idx, ?, flags) — ELF 0x31f3c (G 0x41f3c), 736 B (0x31f3c..0x3221c)

5 argumentos s16 (r0-r3 + [sp+0x70] dentro del cuerpo). Caller ÚNICO:
drawItemSelectPopup 0x3221c bl @0x3225e (u218, contract_items §1).
Grid de 5 columnas del popup de selección de item.

```
anchor r4 = 0x79eb4 (pool 0x47f5e @0x321f4)
r7 = (s8)*(*(GOT 0xfffff828 → slot 0x796dc → 0x11c940))   @0x31f5e
sp[0x44] = (u8)*(*(GOT 0xfffff824 → slot 0x796e0 → 0x11c948)) @0x31f64
    (globals adyacentes a la lista Q 0x11c93c de u218 — página/índice
    del popup; denominación exacta HIPÓTESIS)
r5 = 0x17; if (arg1 == 0) r5 = 0x2d                       @0x31f5c-6c
page = __aeabi_idiv blx 0x6e9b8(arg3, 5)                  @0x31f72
    → r3 = page*5 (lsls#2 + adds) — 5 items por página
bucle principal (while @0x31f6a..0x32118, pseudocódigo 66080+):
    si el slot es el seleccionado (r5 == r2): GRP_SetScale 0x69241(3) +
    GRP_DrawImageEX 0x69736 + drawGameUIActiveBox 0x617a5(0x7d, 0xa,
    0x24, 0x24) — marco activo 36x36; si no, icono normal
    GRP_DrawSubImageEX 0x69669(0x7d, 0xa, 0x12, 0x12)
    checkWearItemInven 0x281a1(0x3496, -1): si el item NO se puede
    equipar → GRP_SetAlpha 0x69230(0x50) + GRP_SetColor(0xff0000) +
    GRP_FillBox(0x7d, 0xa, 0x19, 0x18) — velo rojo 50%
    drawImageNumber 0x6084d(cantidad, 0x8c, 0xf, 2) — contador del stack
    drawCharInfoBox 0x2fa9d(0x73, 0, 0x14, 0x14) en la rama con flag
    negativo (v < 0)
cierre: GRP_DrawSubImage x3 (0x1f,0x6,0x6 / -0x7d,0x1c,0xf,0xd /
    0x7d,0x1c,0xf,0xc) — flechas/bordes del popup (pseudocódigo
    66420-66461)
```

### 11.2 drawItemTmpInven2(x, y, idx, ?, flags) — ELF 0x322dc (G 0x422dc), 716 B (0x322dc..0x325a8)

Gemela de §11.1: mismos callee (diff vacío), misma estructura de gates
(r5 < r1, r5 == r2, v < 0, r3 == 0), mismas constantes de dibujo
(0x7d/0xa/0x24/0x12, scale 3, velo rojo). Caller ÚNICO:
drawItemSelectPopup2 0x325a8 bl @0x325e0 (u218). Difiere solo en
literales de pool pc-relativos (mismos destinos).

## 12. UI de inventario (lote 4): drawMyInventory + drawMyStashInven + drawInGameMenuStash — u262 (CERRADO trazado 1:1, sin port)

Función clave común: `drawItemEntryGrid` NO existe — el patrón grid+banner
se repite inline en drawMyInventory y drawMyStashInven con pequeñas
diferencias (se anotan las de cada una).

drawItemSimpleInfo2 (0x2e9e8) es la ventanita de info: ya entendida
(contract_inventario §9.2 / filas); aquí solo se citan sus llamadas.

### 12.1 drawMyInventory(x, y) 0x31778..0x31c6e (pool 0x31c70..0x31ca4)

Globals: inventorySelectidx (0x10ea3a, GOT 0x79730); pestaña 0 =
currentMainInvenSize (0x123b49, GOT 0x792e4) / mainInvenMaxSize (0x123b48,
GOT 0x792f8) / mainItemInven (0x123b4a, GOT 0x792e8); pestaña 1 =
currentStuffInvenSize (0x122e07, GOT 0x794ac) / stuffInvenMaxSize
(0x122e06, GOT 0x794a8) / stuffItemInven (0x122e08, GOT 0x7961c); pestaña 2
= currentCardInvenSize (0x120645, GOT 0x794b0) / cardInvenMaxSize
(0x120644, GOT 0x79310) / cardItemInven (0x120646, GOT 0x79314); otra
pestaña -> cur = max = 0, arr = NULL. selectItemIdx (0x10ea51, GOT
0x796cc); inGameMenuSelectIdx (0x10ea3e, GOT 0x796f0); tmpSkillId (0x10ea39,
GOT 0x79678); inventoryStatus (0x10ea3b, GOT 0x7972c); simpleInfoStatus
(0x10eddc, GOT 0x79704); tmpBuffer (0x10675c, GOT 0x7922c);
REAL_LCD_HEIGHT (0x1ec19c, GOT 0x791fc); CX/CY/SCRHEIGHT (0x1ec188/84/8c,
GOT 0x79210/14/00); baseImg (0x11c7b4, GOT 0x792bc); gamePlayingImg
(0x11c670, GOT 0x792d4); itemIconImg (0x11c5ec, GOT 0x792dc); ITEM_DATA
(0xeeaf0, GOT 0x792e0); ITEM_NAME (0xf69ad, GOT 0x792fc); myMoney
(0x110aec, GOT 0x79380). PLT: strcpy (via 0x1ad28), sprintf (via 0x1ad34).

1. switch (s8)*inventorySelectidx -> (cur, max, arr) (arriba).
2. `GRP_SetColor(0x2e466c)`; `GRP_FillBox(x-0x16, y-0xb, 0xeb, 0xb4, 0, 3)`.
3. Grid 4x4, i = 0..15: bx = x + 0x32*(i&3); by = y + 0x28*(i>>2); sx = bx+0x14,
   sy = by+0x14.
   - Marco: si (s8)*inventoryStatus == 1 && (s8)*tmpSkillId == i:
     `GRP_SetScale(r0)` con r0 RESIDUAL = x-0x16 (QUIRK binario, ver nota);
     `GRP_DrawImageEX(gamePlayingImg[0x24] ([+0x90]), sx, sy, 4, 0, 0)`;
     `drawGameUIActiveBox(sx, sy, 0x24, 0x24, 4, 0xc)` (0x617a4).
     Si no: `GRP_SetScale(3)`; `GRP_DrawImageEX(gamePlayingImg[0x23]
     ([+0x8c]), sx, sy, 4, 0, 0)`.
   - Banner del slot seleccionado (sólo en la rama del marco activo, con
     item = &arr[0x6a*(s8)*selectItemIdx]):
     - id = (s16)item[0]; id < 0 -> continuar loop.
     - *(s32*)simpleInfoStatus == 1 (lectura word) -> continuar loop.
     - ench = (s8)item[0xc]: ench > 0 -> `sprintf(tmpBuffer, "+%d %s"
       @0x75ddb, ench, getLocalizedString(item+0x2a))` (0x1cc74);
       si no: `checkPackageItem(item)` (0x666bc) != 0 ->
       `strcpy(tmpBuffer, ITEM_NAME + 0x2d*(s16)item[0])`; si no
       `strcpy(tmpBuffer, (char*)item + 0x2a)` (nombre inline).
     - w = getImageStringLength(tmpBuffer) (0x61e64) + 4; tx = sx, centrado:
       tx = max(sx - w/2, w/2); clamp: si tx + w/2 > *REAL_LCD_HEIGHT ->
       tx = *REAL_LCD_HEIGHT - w/2.
     - `GRP_SetColor(0)`; `GRP_SetAlpha(0x64)`; `GRP_FillBox(tx, by-0xf, w,
       0x10, 1, 1)`; `GRP_SetColor(getItemStrColor((s8)item[0x12]))`
       (0x29b40); `GL_DrawString(tmpBuffer, tx, by-0xf, 1)` (0x6c414).
   - Contenido (sólo si i < cur): idx = (s8)*selectItemIdx -
     (s8)*inGameMenuSelectIdx + i; item = &arr[0x6a*idx]; id = (s16)item[0];
     id < 0 -> continuar.
     - `checkWearItemInven(item, -1)` (0x281a0) == 0 -> velo:
       `GRP_SetAlpha(0x50)`; `GRP_SetColor(0xff0000)`;
       `GRP_FillBox(sx, sy, 0x19, 0x18, 4, 0)`.
     - `GRP_SetScale(3)`; img = itemIconImg[(s8)ITEM_DATA[9*id+8]];
       `GRP_DrawSubImageEX(sx, sy, img, img, sp0=img, sp4=0x12*(s8)
       ITEM_DATA[9*id+3], sp8=0, spC=4, sp10=0, sp14=0)` (0x69668).
     - n = (s16)item[2]; n > 1 -> `GRP_SetColor(0xaed4f3)`;
       `drawImageNumber(sx+0x23, sy+0x19, n, 2, 1, 0, 0, 1)` (0x6084c).
4. Capacidad: `GRP_SetColor(0xffffff)`; `sprintf(tmpBuffer, "%d/%d"
   @0x75ea1, cur, max)`; `GL_DrawString(tmpBuffer, 0xd7, *CY+0x72, 2)`.
5. Barra de pips (llenado, celdas de 16): cells = max/16, +1 si max>0,
   min 1; filled = cur/16, +1 si cur>0; x0 = 0x82 - (6*cells + 4*(cells-1))/2;
   y = *CY + 0x75. j = 0..cells-1, x = x0 + 0xa*j, img = baseImg[0x10]
   ([+0x10]): j >= filled -> `GRP_DrawSubImage(x, y, 6, 6, img, sp0=img,
   sp4=0xc, sp8=0, spC=0, sp10=1)` (0x69618, vacío); si no, j ==
   (s8)*selectItemIdx/16 -> sp4=0 (cursor); si no sp4=6 (lleno).
6. `GRP_DrawImage(baseImg[0x26] ([+0x98]), 0x1e, *CY+0x78, 4, 1)` (0x6964a);
   `GRP_DrawImage(baseImg[0x27] ([+0x9c]), 0xe6, *CY+0x78, 4, 1)`.
7. `drawGold(0xf0, *SCRHEIGHT - 0x19, *myMoney)` (0x30ed8).

NOTA QUIRK (paso 3, rama activa): GRP_SetScale recibe r0 sin recargar
(= x-0x16, residual de la preparación de GRP_FillBox). El factor real sería
(x-0x16)*0.1+1.0 — anotado tal cual el binario manda; en el port debe
replicarse el valor residual.

### 12.2 drawMyStashInven(x, y) 0x3bc18..0x3c0ac (pool 0x3c0b0..0x3c0ea)

Igual estructura que 12.1 con stash: currentStashInvenSize (0x11ebc3, GOT
0x7988c) / stashInvenMaxSize (0x11ebc2, GOT 0x79828) / stashItemInven
(0x11ebc4, GOT 0x7977c); selectStashItemIdx (0x10ea4d, GOT 0x79778);
inGameMenuSelectIdx2 (0x10ea3d, GOT 0x796fc). Diferencias:

1. Mismo fondo: `GRP_SetColor(0x2e466c)`; `GRP_FillBox(x-0x16, y-0xb, 0xeb,
   0xb4, 0, 3)`.
2. Grid 4x4 idéntico (bx/by/sx/sy iguales). Marco activo: gate
   (s8)*inventoryStatus == 2 && (s8)*inGameMenuSelectIdx2 == i; `GRP_SetScale
   (r0 residual x-0x16, mismo QUIRK)`; `GRP_DrawImageEX(gamePlayingImg[0x24],
   sx, sy, 4, 0, 0)`; `drawGameUIActiveBox(sx, sy, 0x24, 0x24, 4, 0xc)`.
   Rama normal: `GRP_SetScale(r0 residual x-0x16)` SIN recargar 3 (QUIRK:
   aquí ni la rama normal recarga; drawMyInventory sí usa 3);
   `GRP_DrawImageEX(gamePlayingImg[0x23], sx, sy, 4, 0, 0)`.
3. Banner del slot seleccionado (rama activa): item =
   &stashItemInven[0x6a*((s8)*selectStashItemIdx - (s8)*inGameMenuSelectIdx2
   + i)]; id < 0 -> seguir; *(s32*)simpleInfoStatus == 1 -> seguir; texto
   idéntico a 12.1 (+%d %s / ITEM_NAME 0x2d*id / inline +0x2a). Caja:
   `GRP_FillBox(tx, by-0x11, w+8, 0x10, 1, 1)`; texto `GL_DrawString
   (tmpBuffer, tx, by-0xf, 1)`; clamp tx idéntico (REAL_LCD_HEIGHT).
4. Contenido (i < (s8)*currentStashInvenSize): idx = (s8)*selectStashItemIdx
   - (s8)*inGameMenuSelectIdx2 + i; SIN checkWearItemInven (no velo);
   `GRP_SetScale(3)`; icono con la misma GRP_DrawSubImageEX de 12.1;
   drawImageNumber(0xaed4f3) si (s16)item[2] > 1.
5. Capacidad: `sprintf(tmpBuffer, "%d/%d", (s8)*currentStashInvenSize,
   (s8)*stashInvenMaxSize)`; `GL_DrawString(tmpBuffer, 0xd7, *CY+0x72, 2)`;
   color 0xffffff.
6. Pips: cells = (s8)*stashInvenMaxSize/16 (+1 si >0, min 1); filled =
   (s8)*currentStashInvenSize/16 (+1 si >0); x0 = 0x82 - 5*cells (SIN el
   -2 de 12.1); y = *CY + 0x75; cursor cell = (s8)*selectStashItemIdx/16;
   mismas 3 variantes de GRP_DrawSubImage (sp4 = 0 cursor / 6 lleno / 0xc
   vacío).
7. Cofres: `GRP_DrawImage(baseImg[0x26], 0x1e, *CY+0x78, 4, 1)`;
   `GRP_DrawImage(baseImg[0x27], 0xe6, *CY+0x78, 4, 1)`.
8. `drawGold(0xf0, *SCRHEIGHT - 0x19, *myMoney)`.

### 12.3 drawInGameMenuStash() 0x3c0ec..0x3c322 (pool 0x3c324..0x3c3a2)

Pantalla del menú STASH (caller gameMenuPaint). SCRWIDTH (0x1ec190, GOT
0x791f8); putMyInvenToStashStatus (0x10e989, GOT 0x79680, byte);

1. `drawGameUIBox(0, 0, *SCRWIDTH, *SCRHEIGHT, 0, 2)` (0x61670);
   `drawGameUIWidthBox(4, 4, 0x4a, 0, 0x11)` (0x61964).
2. `GRP_SetColor(0xded7de)`; `GL_SetFontType(2)` (0x6c278);
   `drawThickString("KEY_STR_186"@0x76549, 0x29, 0xe, 4)` (0x61e82);
   `GL_SetFontType(0)`.
3. `GRP_SetColor(0x283e5f)`; `GRP_FillBox(0x10, 0x1e, 0x1e, 0x1d, 0, 3)`;
   `GRP_DrawImage(baseImg[0x22] ([+0x88]), 0x1f, 1, 4, 1)`;
   `GRP_SetColor(0x173247)`; `GRP_FillBox(6, 0x3b, 0x46, 0x10, 0, 1)`;
   `GRP_SetColor(0x6991d0)`; `GL_DrawString("KEY_STR_185"@0x75f30, 0x29,
   0x43, 4)`.
4. sel = (s8)*inventorySelectidx -> cur/arr (main/stuff/card, igual que
   12.1; sin max).
5. `GL_SetFontType(0)`; CX = *CX; `drawGameUIWidthBox(CX-0x55, 6, 0x50, 0,
   0x10)`; `drawGameUIWidthBox(CX+5, 6, 0x50, 0, 0x10)`.
6. pestañas: si (s8)*putMyInvenToStashStatus == 0 -> `GRP_SetColor(0x01d8ff)`;
   `GL_DrawString("STASH"@0x76555, CX-0x2d, 0xa, 1)`; `GRP_SetColor
   (0x99b2da)`; `GL_DrawString("INVEN"@0x7655b, CX+0x2d, 0xa, 1)`;
   `drawMyStashInven(0x1e, 0x5f)`. Si no -> colores/strings invertidos
   (INVEN en 0x01d8ff a CX-0x2d, STASH en 0x99b2da a CX+0x2d) y
   `drawMyInventoryOnMenu()` (0x31ca4, PORTADA shop.c).
7. Separador: `GRP_SetColor(0x313958)`; `GRP_FillBox(*CX+0xa, *SCRWIDTH/2 -
   0x14, 0x28, *SCRHEIGHT - 0x41, 0, 2)`.
8. `GL_SetFontType(1)`; si *(s32*)simpleInfoStatus == 1:
   - *putMyInvenToStashStatus != 0 (ramo inventario): gate (s8)cur >
     (s8)*selectItemIdx && (s8)*inventoryStatus == 1 ->
     `drawItemSimpleInfo2(&arr[0x6a*(s8)*selectItemIdx], *CX + 0xa, 0x1e)`
     (0x2e9e8).
   - *putMyInvenToStashStatus == 0 (ramo stash): gate (s8)
     *currentStashInvenSize > (s8)*selectStashItemIdx && (s8)
     *inventoryStatus == 2 -> `drawItemSimpleInfo2(&stashItemInven
     [0x6a*(s8)*selectStashItemIdx], *CX + 0xa, 0x1e)`.
9. `drawCancelButton()` (0x60bdc).

## 13. changeWeaponPopupSelect + stuffPocketKey + getWeaponStylePointIdx — u265 (CERRADOS trazado 1:1, sin port)

### 13.1 changeWeaponPopupSelect(void) — ELF 0x2c92c..0x2cafc (pool 0x2cb00..0x2cb2e), 464 B

- GOT base r4 = 0x79eb4 (`add r4,pc` @0x2c934, pool 0x4d57c @0x2cb00).
- Globals: currentTmpInvenSize 0x11c941 (GOT 0x796d8, u8), unitIndex 0x11181c
  (GOT 0x79318, ptr), tmpItemInvenIdxDptr 0x11c93c (GOT 0x79608, char**),
  tmpItemIdxInven 0x11c948 (GOT 0x796e0, char*), selectTmpInvenItemIdx 0x10ea4f
  (GOT 0x79638), mainItemInven 0x123b4a (GOT 0x792e8, stride 0x6a),
  inGameMenuSelectIdx 0x10ea3e (GOT 0x796f0, u8 slot destino), ITEM_DATA 0xeeaf0
  (GOT 0x792e0), equipItemInven 0x11e872 (GOT 0x795c0; +0x13e s16 = id del arma
  equipada), mySkillLevel 0x11c37f (GOT 0x795ec; +0x42/+0x44 u8), heroID
  0x11c5a1 (GOT 0x794a4).
- Flujo insn-a-insn:
  1. @0x2c93c gate `(s8)currentTmpInvenSize <= 0` → epílogo 0x2cae4.
  2. @0x2c954-56: `arr = *tmpItemInvenIdxDptr; *(char**)0x11c948 = arr;`
  3. @0x2c95a-6c: `sel = (s8)*selectTmpInvenItemIdx; idx = (s8)arr[sel];
     item = &mainItemInven[0x6a*idx]; id = (u16)item[0]` (sp[8]).
  4. @0x2c976: `ok = checkWearItem(item, (s8)*inGameMenuSelectIdx)`
     (bl 0x2b888).
  5. @0x2c986-94: `ok == 0` → `resetMyStat(*unitIndex)` (bl 0x5d174),
     `freeTmpItemInven()` (bl 0x638dc), `play(0x1b, 0)` (bl 0x58a20) y RETURN
     (sin setPopupType).
  6. @0x2c980: `r5 = &inGameMenuSelectIdx` (0x10ea3e); `slot = (s8)*r5`.
  7. @0x2c99a-9d4 (slot==4): `st = getItemWeaponStyle((s8)ITEM_DATA[9*id])`
     (bl 0x638c0; **byte 0 del record**, verificado pool @0x2cb20 = 0xfffff42c
     → GOT 0x792e0 → 0xeeaf0, `ldrsb [r3=9*id, r7=ITEM_DATA]` @0x2c9ac; NO es
     +7). Si `st != 3`: `eqId = (s16)*(s16*)(equipItemInven+0x13e)` @0x2c9be;
     si `eqId >= 0 && getItemWeaponStyle((s8)ITEM_DATA[9*eqId]) == 2`
     @0x2c9ce → `inGameMenuSelectIdx = 3` (strb @0x2c9d4).
  8. @0x2c9e0-2ca56 (regla doble empuñadura clase 1): gates `(s8)*heroID == 1`
     (0x2c9e0), `slot == 4` (0x2c9e8), `(s8)mySkillLevel[0x44] > 0` (0x2c9f8),
     `eqId = (s16)equipItemInven[0x13e] >= 0` (0x2ca0a):
     - si `getItemWeaponStyle((s8)ITEM_DATA[9*id]) == 0` → slot = 3 (0x2ca28);
     - si no, si `getItemWeaponStyle((s8)ITEM_DATA[9*eqId]) == 0` (0x2ca40)
       **y** `getItemWeaponStyle((s8)ITEM_DATA[9*id]) == 1` (0x2ca50, segunda
       llamada sobre id) → slot = 3 (0x2ca56).
  9. @0x2ca58-2cacc (regla doble empuñadura clase 0): gates `(s8)*heroID == 0`
     (0x2ca5e), `slot == 4` (0x2ca68), `(s8)mySkillLevel[0x42] > 0` (0x2ca78),
     `eqId >= 0` (0x2ca88):
     - si `getItemWeaponStyle((s8)ITEM_DATA[9*id]) == 1` → slot = 3 (0x2caa4);
     - si no, si `getItemWeaponStyle((s8)ITEM_DATA[9*eqId]) == 1` (0x2cab8)
       **y** `getItemWeaponStyle((s8)ITEM_DATA[9*id]) == 0` (0x2cac6) →
       slot = 3 (0x2cacc).
  10. @0x2cace-2cae0: `wearItem(*unitIndex, (s8)arr[(s8)*selectTmpInvenItemIdx],
      (s8)*inGameMenuSelectIdx, (s8)*selectTmpInvenItemIdx)` (bl 0x5fa70; 4
      args: unidad, idx item, slot destino — puede ser el 3 forzado, sel en la
      lista tmp).
  11. Epílogo 0x2cae4 (compartido con early-exit): `setPopupType(0)`
      (bl 0x29e14), `resetMyStat(*unitIndex)`, `freeTmpItemInven()`,
      `play(0x1b, 0)`.
- Semántica: confirmación del popup de cambio de arma; el bloque 8/9 es la
  regla de doble empuñadura por clase (heroID 1 usa mySkillLevel+0x44, heroID 0
  usa +0x42): si el arma nueva y la equipada son de estilo compatible, el slot
  destino se fuerza a 3 (mano secundaria) antes de wearItem.

### 13.2 stuffPocketKey(void) — ELF 0x32658..0x32810, 440 B

- Globals: bKey 0x1066f8 (GOT 0x79254, u8), keyCode 0x1066f4 (GOT 0x79258,
  int), currentStuffInvenSize 0x122e07 (GOT 0x794ac, u8), g_10ea50 (GOT
  0x796ec, u8 cursor del stuff pocket), g_10ea54 (GOT 0x79734, s16; mismo
  campo u16 que el popup value de shop), g_10ea57 (GOT 0x797d8, u8),
  inGameMenuSelectIdx3 0x10ea3c (GOT 0x79738, u8), play 0x58a20.
- Flujo insn-a-insn:
  1. @0x32662: `r1 = (u8)currentStuffInvenSize`; @0x32666-6e: si
     `*(u8*)bKey == 0` → return.
  2. @0x32674: `kc = *(int*)keyCode`; @0x32676-78: `kc == -1` → bloque UP.
  3. Switch por cadena de cmp @0x3267a-326c6: `0x30`→CANCEL, `0x32`→UP,
     `0x34`→LEFT, `0x35`→TOGGLE, `0x36`→RIGHT, `0x38`→DOWN; negativos:
     `-2`→DOWN, `-3`→LEFT, `-4`→RIGHT, `-5`→TOGGLE, `-0x10`→CANCEL;
     default → return.
  4. UP @0x326c8 (-1/0x32): gates `(s8)currentStuffInvenSize > 0` (0x326ca-d2)
     y `*(s16*)0x10ea54 == 0` (0x326d4-de). `cur = *(u8*)0x10ea50`:
     `cur == 0` → `cur = currentStuffInvenSize - 1` (0x326ee-f0, wrap);
     `(s8)cur <= 4` → `cur = 0` (0x326fa-fc, store vía 0x32776);
     si no → `cur -= 5` (0x326fe). Return SIN play.
  5. LEFT @0x32748 (-3/0x34): mismos gates. `cur != 0` → `cur -= 1`
     (0x32766-76); `cur == 0` → `cur = currentStuffInvenSize - 1`
     (0x32770-76). Return SIN play.
  6. RIGHT @0x3277a (-4/0x36): mismos gates. `r0 = kc - 1`;
     `(s8)cur == kc-1` → `cur = 0` (0x327a2-aa); si no → `cur = (u8)(cur+1)`
     (0x327a4-a8). Return SIN play.
  7. DOWN @0x32704 (-2/0x38): mismos gates. `r0 = kc - 1`;
     `(s8)cur == kc-1` → `cur = 0` (0x3272a-30); si no:
     `(s8)cur + 4 >= kc-1` (0x3273a, r4 = (s8)cur+4) → `cur = (u8)(size-1)`
     (0x32732 + strb 0x32744); si no → `cur = (u8)(cur + 5)` (0x3273e).
     Return SIN play.
  8. TOGGLE @0x327ae (-5/0x35): si falla el gate `(s8)size > 0` → salta a
     0x327d0 → `play(0x1b, 0)`; si `*(s16*)0x10ea54 != 0` → `play(0x1b, 0)`;
     si no: `*(s16*)0x10ea54 = 1` (strh @0x327c6), `*(u8*)0x10ea57 = 0`
     (0x327c8-ce), `play(0x1b, 0)`.
  9. CANCEL @0x327d4 (-0x10/0x30): si `*(s16*)0x10ea54 == 0` →
     `*(u8*)inGameMenuSelectIdx3 (0x10ea3c) = 0` (strb @0x327e4);
     `play(0x1c, 0)` SIEMPRE (0x327e6-ea).
- Mapeo: -1/0x32 = arriba (fila −5, wrap 0→size−1, tope 0 si cur<=4);
  -3/0x34 = izquierda (−1, wrap a size−1); -4/0x36 = derecha (+1, o 0 si
  cur==kc−1); -2/0x38 = abajo (+5, o size−1 si a una fila del final); -5/0x35
  = seleccionar (0x10ea54=1 y limpia 0x10ea57); -0x10/0x30 = cancelar (limpia
  0x10ea3c si 0x10ea54==0).
- Nombres g_10ea50/g_10ea54/g_10ea57: 0x10ea50 ya documentado como cursor
  escrito en select/rejilla (contract_ingamemenu §"0x796ec → 0x10ea50");
  0x10ea57 solo se escribe 0 aquí (sin nombre previo).

### 13.3 getWeaponStylePointIdx(int v /*r0 se ignora*/) — ELF 0x5b84c..0x5b872 (dynsym 0x5b84d), 38 B

```
r3 = &g_p7a9a4 (pool 0x1e150 → 0x7a9a4, .data, word init 0xffffffff);
r0 = 0xff;
r3 = *(0x7a9a4);                      // puntero runtime (g_weapon de fase0)
v = *(u8*)r3;
si (s8)v < 0 → return -1 (0x5b86e: (s8)0xff);
base = *(0x79c6c) = 0x11c5a2;         // byte array adyacente a heroID 0x11c5a1
return (s8)(u8)(base[(s8)v] + 5*v);   // ldrb [base,(s8)v] + adds 5*v (u8) → (s8)
```
- Corrobora docs/fase0_boot_dungeons_otros.md §OTROS (`w = *g_weapon;
  if (w < 0) return -1; return table[w] + w*5` — índice de punto de anclaje
  del estilo de arma, tabla por arma + stride 5).
- g_11c5a2 y g_p7a9a4 sin nombre previo (adyacentes a heroID / puntero
  runtime init −1 en .data).
