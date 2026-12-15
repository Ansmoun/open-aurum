# Contract INVENTARIO/EQUIPO — trazado 1:1 (ALFA)

Puerta del port del subsistema INVENTARIO/EQUIPO (67 funciones: 15 portadas,
52 faltantes al 2026-12-15 u170). Reglas: binario manda sobre cualquier doc;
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

### 1.6 loadGemDataFromFile() — ELF 0x4d510 / G 0x5d510

Retorna 1 si cargó myGEM de "bladex.png", 0 si no:
1. Si MC_fsIsExist("bladex.png", 1) != 0 → saveGemData() (re-guarda el
   valor actual) y return 0. QUIRK verificado con capstone (beq @0x4d526):
   SOLO carga si el fichero NO existe; si existe, conserva y re-guarda.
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

## 3. PENDIENTES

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

