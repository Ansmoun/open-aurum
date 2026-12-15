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

## 2. PENDIENTES

1. u171: callers de addGem (0x49cd0) — grep en pdc al portear.
2. u171: HIPÓTESIS §1.5 (rol de "shareGData": espejo anti-tamper vs
   compatibilidad externa) — A/B contra el APK al portear.
3. u171: HIPÓTESIS §1.7 paso 3 (r5 = 0 en el reset de startGameInit) —
   verificar con capstone al portear.
4. u171: RESUELTO — encapData (0x4cd5c) y decapData (0x4d4a0) ya PORTADAS
   (pre-u119, save.c save_encap_data/save_decap_data; ver SUBSISTEMAS).
