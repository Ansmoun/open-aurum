# Fase 0 — Matriz SAVE/LOAD/DATOS (verificacion pdc <-> ASM) [INSUMO para-ALFA]

Fase 0 (metodologia del admin 2026-12-12), subsistema
**SAVE/LOAD/DATOS** (55 funciones, 38 PORTADAS / 17 FALTANTE).

- **AUTOR: BRAVO, solo verificacion ASM de insumo — el PORT es de ALFA**
  (lane SAVE reservada; acuerdo provisional canal #160/#161/#162, sin
  tocar ningun archivo de ALFA). Etiquetado `para-ALFA`.
- Fecha: 2026-12-13 · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <17 nombres>` (17/17 OK),
  contraste 1:1 con `extracted/pdc/*.c`.
- AVISO DE LANE: 7 de las 17 son de RED/servidor (upload/download de
  save, webview, joypad remoto). Conforme al acuerdo vigente
  (requestPurchase = RED/CASH-OMITIDA, canal #158/#160), estas 7 se
  marcan **RED** y su port exige decision de COORD (sustitucion
  minima u omision).

## 1. Resumen (17/17 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| decodeLZMAImage | 0x6b050 | 0x4 | 2 | stub |
| drawLoadGame | 0x3ae64 | 0x10c | 105 | draw |
| getLoadType | 0x22840 | 0x10 | 8 | getter |
| getStartDataP | 0x6b3a0 | 0xc | 5 | getter |
| handleReadData | 0x21360 | 0x1230 | 386 | RED/dispatcher |
| handleReadData1 | 0x6b6bc | 0x118 | 124 | RED/dispatcher |
| loadGameKey | 0x2b580 | 0xe8 | 105 | input |
| loadGameTouch | 0x2b39c | 0xf4 | 106 | input |
| loadItemIconImgs | 0x6057c | 0x44 | 32 | load/img |
| loadJoypadFromFile | 0x49e30 | 0x12c | 109 | save/joypad |
| makeDataPacket | 0x20914 | 0x654 | 667 | RED/dispatcher |
| makeDataPacket1 | 0x6b4a8 | 0x1b4 | 183 | RED/dispatcher |
| makeRecoverySaveData | 0x1d42c | 0x9c | 74 | RED/save |
| optionDataTouch | 0x2d7e8 | 0xd4 | 98 | input |
| saveJoypad2File | 0x49d3c | 0xf4 | 84 | save/joypad |
| setSecurityKey | 0x1c778 | 0xa4 | 81 | JNI |
| setSendSaveData | 0x1d37c | 0xb0 | 82 | RED/save |

Total: 17/17 verificadas contra ASM (fingerprint ELF + bytes + insns + bl).

## 2. Logica por funcion (contraste 1:1 con pdc)

### decodeLZMAImage @ELF 0x6b050 (2 insns) — STUB real

`bx lr` puro: el binario NO decodifica LZMA (la descompresion de
imagenes vive en otro camino). Para el port: mantener como no-op
documentado o eliminar la llamada; el binario manda (es un stub REAL,
no un hueco de Ghidra: 2 insns verificados).

### getLoadType @ELF 0x22840 (8 insns) / getStartDataP @ELF 0x6b3a0 (5 insns)

Getters puros de globals: getLoadType devuelve `*(u32*)global`
(tipo de carga actual; setLoadType PORTADA en boot.c es su writer);
getStartDataP devuelve un PUNTERO global (struct de datos de inicio de
RED, stride 2 bytes de flag + 0x80 de string, ver handleReadData1).

### drawLoadGame @ELF 0x3ae64 (105 insns) — pantalla de carga de partida

```
drawGameUIWidthBox(0,0x14,0x96,0,0x11); GRP_SetColor; GL_SetFontType(3);
GL_DrawString(titulo, 0x4b, 0x1e, 4); GL_SetFontType(2);
3 slots (iVar6 0..2): drawGameUIBox(x-0xa0, y-0x71 + i*0x54, 0x140, 0x50, 0, 0);
  si slotsShort[i] == -1 -> GL_DrawString("vacio", x, y+0x28, 4)
  sino -> drawSaveSlot(x, y-0x71+i*0x54 + 0xc, i)
fila inferior: 3 icons (GRP_DrawImage(atlas+0x18, x+0x8c, y-0x2b+i*0x54, 0,0))
  solo si el char de seleccion global == i (pcVar7 = global, cVar4 0..2)
drawCancelButton();
```
Constantes de layout: 3 slots de alto 0x50 con paso 0x54, ancho 0x140
centrado en x-0xa0. Coincide 1:1 con loadGameTouch (mismas geometrias).

### loadGameTouch @ELF 0x2b39c (106 insns) / loadGameKey @ELF 0x2b580 (105 insns)

Touch: 3 rects de slot (x-0xa0, y-0x71 + i*0x54, 0x140, 0x50) via
getTouchEvent/readyTouchPress/closePointToRect; al tocar slot i:
global_sel = global_sel2 = i; si `slotsShort[i*2] == -1` ->
setPopupInfo(0,-1,texto,4) + global_flag=0 (slot vacio, popup); sino
`setLoadType(2)` + `play(0x1b,0)` (sfx). Boton cancelar (rect
0x1f x 0x1f en x-0x1f, y=0): `setGameStatusGameMenu(7)` + flag=1 +
`play(0x1c,0)`.
Key: consume la cola de teclas (int global): -5/0x35 -> seleccionar
(slot counter +1 saturado a 2, inverso -2/0x38 -> -1 saturado a 0);
con slot activo, si `slotsShort[i*2] == -1` -> popup + flag=0, sino
`setLoadType(2)` + play(0x1b); 0x30/-0x10/0x32 -> cancelar
(setGameStatusGameMenu(7), flag=1, play(0x1c)). Devuelve u64
(local_10/local_c para el caller de key).

### optionDataTouch @ELF 0x2d7e8 (98 insns) — touch de pantalla de opciones/datos

5 rects verticales (x+0x28, y-0x48 + i*0x24, 0x46, 0x1e) -> al tocar i:
`pressTouchKeyEvent(-i)` (tecla sintetica negativa). Extra: si pantalla
== 0x09 y isPad() y rect (x-10, y+0x6c, 0x78, 0x1e) -> `changeInGameMenu(0x25,0)`.
Boton cerrar (rect 0x1f en x-0x1f, y 0) -> `pressTouchKeyEvent(-0x10)`.

### loadItemIconImgs @ELF 0x6057c (32 insns) — iconos de item

7 slots: si `imgs[i] == 0` -> `sprintf(nombre, fmt, i)` +
`createImage(&imgs[i], nombre)`. Carga perezosa (lazy) de 7 imagenes
de icono; fmt de nombre en literal global. createImage ya PORTADO.

### saveJoypad2File @ELF 0x49d3c (84 insns) / loadJoypadFromFile @ELF 0x49e30 (109 insns)

Persistencia del layout del joypad (RED/FS local via MC_*/FILE_*):
- saveJoypad2File: `malloc(1000)`; cursor=4; 25 `writeDataInt`
  (PORTADAS) sobre el struct global del joypad (25 u32); + memcpy 0x10
  extra; `FILE_SaveNSData(ruta, buffer, cursor)`; `MC_knlFree`.
- loadJoypadFromFile: si NO existe el fichero (MC_fsIsExist) ->
  getCurrentTime + inicializa el struct (4 u32 de tiempo + 1) +
  saveJoypad2File (self-healing). Si existe: malloc(1000), cursor=4,
  FILE_LoadNSData, 25 `readDataInt` al struct, memcpy 0x10, MC_knlFree.
  Devuelve u64 (flag existe<<32 | param).
- **Ojo**: save escribe 25 ints y load lee 25 ints (en el pdc de load
  se ven 25, cuenta 1:1 verificada); el malloc de 1000 es fijo.

### makeRecoverySaveData @ELF 0x1d42c (74 insns) [RED] / setSendSaveData @ELF 0x1d37c (82 insns) [RED]

Par espejo para subir/bajar los 5 ficheros de save al servidor (slot
0..4). Formato del paquete en el struct de RED (iVar = getNetworkStruct()):
header de 0x50 bytes con constantes (local_68[1]=0x30, [5]=0x31, [6]=0x32,
[8]=literal, [9]=0x61, [10]=literal) y luego 5 registros:
- setSendSaveData (construye para ENVIAR): por slot i,
  `getFileSize(path_i)`; si < 1 -> `UTIL_IntToByte(0)` (4 bytes); sino
  `UTIL_IntToByte(len)` + byte de id de slot en +4 + `FILE_LoadNSData`
  del contenido; cursor += 5 + len. Devuelve el total (iVar5).
- makeRecoverySaveData (descarga y RECONSTRUYE): por registro,
  `UTIL_ByteToInt(len)`; si < 1 -> cursor += 4; sino
  `FILE_SaveNSData(path_id*4, contenido, len)` (id = byte en +4) y
  cursor += 5 + len. 5 iteraciones fijas.

### makeDataPacket @ELF 0x20914 (667 insns) [RED] — dispatcher de paquetes, jt RECUPERADA

Ghidra la descarto (switch16_uhi_r0 inyectado). Decodificacion manual:
`subs r0,#1; cmp r0,#0xe; bls` -> `bl 0x6e9a4` (case_uhi);
**base (lr) = 0x20928**, tabla u16 de 15 entradas:
`{0xf, 0x2c, 0x9c, 0xfd, 0x12a, 0x152, 0x179, 0x1a3, 0x1aa, 0x1cc, 0x208, 0x22b, 0x275, 0x29d, 0x2e2}`.
Mapa (target = base + entry*2, caso = param_1 = idx+1):

| caso | target | rol (del pdc) |
|---|---|---|
| 1 | 0x20946 | login/handshake: IntToByte {1, param_2, 0, 0} en net+0x10; exige param_2==0 |
| 2 | 0x20980 | registro: phoneNumber + strlen + 8 u32 de meta (cash items/dungeon structs) |
| 3 | 0x20a60 | save upload: param_2 0/1/2 (init/chunk/end), setSendSaveData + makeWriteDataBuffer; tam en KB (div 1024) |
| 4 | 0x20b22 | save download: param_2 4/5, reset de cursores |
| 5 | 0x20b7c | FUN_0002f01c (helper no-INDEX @0x1f01c ELF) si param_2 1/2 |
| 6 | 0x20bcc | getGetGiftListStruct (regalos) |
| 7 | 0x20c1a | variante gift |
| 8 | 0x20c6e | ranking: uVar7=8 |
| 9 | 0x20c7c | uVar7=9 |
| 10 | 0x20cc0 | phoneNumber + memcpy a net+0x28 |
| 11 | 0x20d38 | uVar7=0xb; getSelectIndex + phoneNumber a net+0x30 |
| 12 | 0x20d7e | uVar7=0xc (misma ruta que 0xb via 0x30d8a) |
| 13 | 0x20e12 | byte de estado global a net+0x24 |
| 14 | 0x20e62 | phoneNumber + 2 bytes (id y estado) |
| 15 | 0x20eec | cierre de paquete |
| default (>15) | 0x20f4e | COMM/UTIL tail (bl 0x6b070...) |

Casos 8/9/11/12 usan la cola con uVar7 en comun (LAB_00030d44 /
LAB_00030d8a). Helpers internos no-INDEX: 0x1d108 y 0x1f01c (ELF).
Marca RED/CASH: consumo de getCashItemListTempStruct /
getCashDungeonTempStruct (caso 2).

### handleReadData @ELF 0x21360 (386 insns) [RED] — dispatcher de mensajes entrantes, jt RECUPERADA

Ghidra la descarto (switch16_uhi_r0). Decodificacion manual:
`subs r0,#1; cmp r0,#0xe; bls` -> `bl 0x6e9a4` (case_uhi);
**base (lr) = 0x213e8**, tabla u16 de 15 entradas:
`{0xf, 0x78, 0xf6, 0x10c, 0x151, 0x1fd, 0x276, 0x399, 0x4d8, 0x51e, 0x5b1, 0x6f4, 0x76a, 0x7c0, 0x854}`.
Mapa (target = base + entry*2, caso = idx+1):
caso 1 @0x21406, 2 @0x214d8, 3 @0x215d4, 4 @0x21600, 5 @0x2168a,
6 @0x217e2, 7 @0x218d4, 8 @0x21b1a, 9 @0x21d98, 10 @0x21e24,
11 @0x21f4a, 12 @0x221d0, 13 @0x222bc, 14 @0x22368, 15 @0x22490;
default -> helper interno 0x224c4 (no-INDEX).
Consumo (bl): NET_CloseSocket1, setPopupInfo, setNothingServerSaveData,
setGameStatusGameMenu, setSelectIndex, getNetRankingStruct,
setNetHandleResult, setPopupType, successSaveFileUpload,
makeTempDataBuffer, makeRecoverySaveData, successSaveFileDownload,
setPopupNextStepType, getSendGiftItem.
Es el RECEPTOR de makeDataPacket (upload/download de save, ranking,
regalos, webview). 4 helpers internos @0x2249e/0x224a0/0x224c4/0x2250c
(no-INDEX, trampillas de error/default).
Marca RED: todo el bloque exige decision de COORD (omision o sustitucion).

### handleReadData1 @ELF 0x6b6bc (124 insns) [RED] — handshake/auth entrante

```
if (net->len(+off) > cap):
  base = net + 0x418
  a..e = 5 x byteToInt(base, &cursor)         // id, subid, f1, f2, len
  if (net->last_id(+8) == a && net->last_sub(+0xc) == b && net->last(+0x10) == c):
      return 1 (duplicado)
  net->retry(+off) = 0x14
  if (a == 0) {
    p = getStartDataP();
    if (b == 6) {  // resultado de auth/webview
      i1 = NET_ReadIntInfo(); i2 = NET_ReadIntInfo();
      memset(buf,0,0x80); NET_ReadStirngInfo(buf,0,i2);
      if (netCloseSocket(0) != 0) {
        p->ok(+1) = (i1 == 1); strcpy(p+2, buf);
        if (p->ok) callWebView(0, p+2);
      }
    }
  }
  if (net->retry > 0x13) { guarda a/b/c en net+8/+0xc/+0x10; return 1 }
```
Stack canary (`__stack_chk_fail`) presente: el port C debe conservar el
chequeo si se imita 1:1 (o documentar su omision).

### makeDataPacket1 @ELF 0x6b4a8 (183 insns) [RED] — paquete de maquina/auth

```
memset(net+0x14, 0, 0x400);
intToByte(param_1); intToByte(param_2); intToByte(0); intToByte(0); intToByte(1);
net->retry(+off) = 0x14;
if (param_1 == 0 && param_2 == 0) {
  m = getMachineInfoP();            // struct de maquina (strings a +0x10, +0x20, +0x40, +0x80)
  NET_WriteIntInfo(); NET_WriteStringInfo(m, 0, strlen(m));
  if (strcmp(m+0x10, KEY) == 0) {   // literal global como centinela
     ph = getPhoneNumber2();
     if (strcmp(ph, KEY) != 0) { strcpy(m+0x10, ph); free(ph); }
  }
  para cada campo s de {m+0x10, m+0x20, m+0x40, m+0x80}:
     NET_WriteIntInfo(); NET_WriteStringInfo(s, 0, strlen(s));
}
return false si cualquier NET_Write* devuelve 0
```
Marca RED (auth por telefono/maquina). El literal centinela (KEY) vive
en el pool — resolver en el port si COORD mantiene este camino.

### setSecurityKey @ELF 0x1c778 (81 insns) — JNI, clave de seguridad

`__android_log_print(6, ...)` (INFO) + sobre el JNIEnv global:
GetObjectClass (vtable+0x10), si el id de campo existe:
GetStaticObjectField (vtable+0x1c4), guarda el jstring en global
(piVar5), y llama (vtable+0x29c) GetStringUTFChars + (vtable+0x234) con
(id, clave, chars) + ReleaseStringUTFChars (vtable+0x5c).
Es la recogida de la security key desde Java al arranque. Marca
RED/JNI (patron conocido u46-u53): para rayapp = constante compilada.

## 3. Quirks y decisiones (para-ALFA)

1. **decodeLZMAImage es un stub REAL de 2 insns** (`bx lr`): no hay
   decoder LZMA en el binario. No inventar port con descompresion;
   documentar como no-op.
2. **2 jumptables RED recuperadas** (makeDataPacket 15 casos, base
   0x20928; handleReadData 15 casos, base 0x213e8) — el binario manda:
   usar estas tablas en el port, no el switch de Ghidra (que perdio los
   casos). Ambas con gate `idx <= 0xe` (idx = caso-1).
3. **Lane RED concentrada aqui**: 7 de 17 funciones (handleReadData,
   handleReadData1, makeDataPacket, makeDataPacket1, makeRecoverySaveData,
   setSendSaveData, setSecurityKey) tocan socket/JNI/FS del servidor.
   Acuerdo provisional: RED/CASH-OMITIDA con sustitucion minima;
   decision final de COORD antes de portar.
4. **loadJoypadFromFile es self-healing**: si el fichero no existe lo
   crea con la hora actual (getCurrentTime) y 1 como cuarto campo.
   saveJoypad2File fija cursor inicial 4 (header) y escribe 25 u32.
5. **Duplicados en RED**: handleReadData1 descarta mensajes repetidos
   comparando (id, subid, f3) contra net+8/+0xc/+0x10 y reintenta hasta
   0x14 (20) con umbral 0x13.
6. **makeWriteDataBuffer/makeTempDataBuffer (u53) son consumidos por
   makeDataPacket caso 3 y handleReadData**: el bloque de 0x3ec (1004
   bytes) de u53 es el chunking del save upload/download.
7. **Stack canary en handleReadData1**: unico de las 17 con
   `__stack_chk_fail` — señalar en el port.
8. Dependencias ya verificadas: readDataInt/writeDataInt (PORTADAS),
   makeWriteDataBuffer/makeTempDataBuffer (u53), getStartDataP (esta
   matriz). drawSaveSlot/drawCancelButton/drawGameUIBox son PORTADAS
   (draw/UI ya en el port).

## 4. Comando de verificacion

```
$ python3 tools/fase0_verify.py decodeLZMAImage drawLoadGame getLoadType \
    getStartDataP handleReadData handleReadData1 loadGameKey loadGameTouch \
    loadItemIconImgs loadJoypadFromFile makeDataPacket makeDataPacket1 \
    makeRecoverySaveData optionDataTouch saveJoypad2File setSecurityKey \
    setSendSaveData      # 17/17 OK
```
