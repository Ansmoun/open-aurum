# Contrato: sistema de unidades y paperdoll (verificado)

Estado: verificado contra decompilado + listado + .got/.data del binario.
Fuentes: `drawNormalSizeUnit` @Ghidra 0x54d50, `checkAndCreate*` @0x53590-0x54a60,
`checkAndFree*`, `setUnitImageNumber` @0x69290, `drawScalingUnit` @0x55100,
`createChangePaletteImage`, `createNewUnitImage`, `drawUnit` (pendiente exacto).

## 1. Ancla de globals

Casi todas las funciones de unidades resuelven sus globals vía un literal pool
con el mismo ancla: `rX = *(Ghidra 0x89EB4)` (ELF 0x79EB4, .got). Los literales
negativos son offsets desde ese ancla: `global = 0x89EB4 + word_negativo`.

## 2. Estructura Unit (480 B, lo esencial)

| offset | tipo   | campo                                     |
|--------|--------|-------------------------------------------|
| +0x00  | u16    | typeId / clase de dibujo                  |
| +0x02  | u16    | charIdx (índice en charImageDefine, stride 0x16) |
| +0x04  | u16    | setname (= charImageDefine[charIdx].u16[0]) |
| +0x06  | u8     | helmet image id (índice de traje)         |
| +0x07  | u8     | head image id                             |
| +0x08  | u16    | body image id (SHORT, -1 = sin cuerpo)    |
| +0x0a  | u8     | sword image id                            |
| +0x0b  | u8     | shield image id                           |
| +0x0c  | u8     | armor image id                            |
| +0x0d  | u8     | righthand image id                        |
| +0x0e  | u8     | lefthand image id                         |
| +0x0f  | u8     | boots image id                            |
| +0x10  | u8     | etclayer image id                         |

Regla de visibilidad: id == -1 (o < 0) → la parte no se dibuja.
(Muerto: sword/shield se ponen a -1 y el juego los "dropea" — confirmado por el usuario.)

## 3. Definición de arquetipo

- `charImageDefine` @ELF 0x7a00c: array stride 0x16 (11 u16).
  `[charIdx] = { setname u16, variantes por parte u16: helmet@+2, head@+4,
  body@+6(sin uso en búsqueda), sword@+8, shield@+10, armor@+12, rh@+14,
  lh@+16, boots@+18, etc@+20 }`.
- `setPartyDefine` @ELF 0x7b8f8: array stride 0x14 (10 u16) indexado por
  `setname`: `{ helmet, head, body, sword, shield, armor, rh, lh, boots, etc }`.
  Son los ids originales (valores "setParty") de cada parte para ese arquetipo.

## 4. setUnitImageNumber @0x69290 (resolución de trajes)

Para cada parte:
1. Toma el valor original de `setPartyDefine[setname]`.
2. Busca en la **tabla de pares** del slot una entrada `(orig, variante)`
   tal que `entry.orig == setParty[parte]` y
   `entry.variante == charImageDefine[charIdx].u16[parte+1]`.
   Longitudes de tabla (verificadas por geometría, §5): helmet 40, head 55,
   body 172 (stride 4), sword 61, shield 47 (escaneo hasta 63), armor 83,
   rh 63, lh 48, boots 46, etc 44.
3. Si hay match: `unit.slot = índice de la entrada` (id de traje).
   Si no: queda el valor original de setPartyDefine.
4. Luego llama `loadMy<Slot>(unit)` si `unit.slot != -1` → wrapper de
   `checkAndCreate<Slot>(id)` (carga perezosa).

`checkMonsterCostumeStatus(charIdx)` desvía a tablas alternativas de monstruo
(stride 0x1a) para charIdx de monstruo.

## 5. Globals por slot (Ghidra = ELF+0x10000; todos en .got, R_ARM_RELATIVE)

Por slot hay 3 globals. Verificado con addends de la .got (od fileoff=vaddr-0x1000):

| slot (unit off) | ptrArray (.bss) | counts (.data) | pares (fileId,variante) | n pares |
|---|---|---|---|---|
| helmet +6  | Ghidra 0x898e0 → .bss 0x10f82c | 0x8993c → ELF 0x7cc67 (14 B) | 0x7cc75 (u8×2) | 40 |
| head +7    | 0x898e8 → 0x10f750 | 0x89938 → 0x7cbc2 (55 B) | 0x7cbf9 (u8×2) | 55 |
| body +8    | 0x898f0 → 0x10f4a0 | 0x89934 → 0x7c89e (116 B) | 0x7c912 (u16×2, stride 4) | 172 |
| sword +0xa | 0x898f8 → 0x10f3ac | 0x8994c → 0x7c7e7 (61 B) | 0x7c824 (u8×2) | 61 |
| shield +0xb| 0x89900 → 0x10f2f0 | 0x89954 → 0x7c75a (47 B) | 0x7c789 (u8×2) | 47 |
| armor +0xc | 0x89908 → 0x10f1a4 | 0x89940 → 0x7c67d (55 B) | 0x7c6b4 (u8×2) | 83 |
| rh +0xd    | 0x89910 → 0x10f0a8 | 0x89950 → 0x7c5e6 (25 B) | 0x7c5ff (u8×2) | 63 |
| lh +0xe    | 0x89918 → 0x10efe8 | 0x89958 → 0x7c572 (20 B) | 0x7c586 (u8×2) | 48 |
| boots +0xf | 0x89920 → 0x10ef30 | 0x89944 → 0x7c504 (18 B) | 0x7c516 (u8×2) | 46 |
| etc +0x10  | 0x89928 → 0x10ee80 | 0x89948 → 0x7c49c (16 B) | 0x7c4ac (u8×2) | 44 |

- `counts[]` (u8, N entradas): número de FRAMES del fileId i (helmet: 13×12
  frames + 10 en el fileId 13).
- `pares[]`: entrada i = (fileId, variante de paleta) del traje i.
  - u8 slots: `(u8 fileId, u8 variante)` stride 2; variante por defecto = 255.
  - Body: `(u16 fileId, u16 variante)` stride 4; defecto = 0xffff.
- **Longitudes verificadas por geometría**: cada tabla de pares termina
  exactamente donde empieza la siguiente (body 172×4 B → 0x7cbc2 = head counts;
  helmet 40×2 B → 0x7ccc5 + padding, luego strings). Coinciden con los límites
  de búsqueda de setUnitImageNumber: helmet 0x28, head 0x37, body 0xac,
  sword 0x3d, shield 0x3f (holgado; real 47), armor 0x53, rh 0x3f, lh 0x30,
  boots 0x2e, etc 0x2c.
- **Sistema de variantes**: los ids ≥ N (N = nº de files) son variantes de
  paleta del mismo fileId. Helmet: trajes 14-39 = files 0-12 con variantes
  1/2. Body: identidad hasta 114; 115+ = (15,1..5), (16,1..4), (17..30,1..3),
  (61,1..3), (62,1..3), (69,1..3), (111,1..3), (15,5).
- Los 3 héroes usan ids ≤ N con mapeo identidad → nuestro port actual
  (realcount indexado directo) es exacto para datos vanilla.
- `ptrArray[traje]` (stride 4): puntero al bloque en memoria; 0 = cargar
  (checkAndCreate lo rellena; checkAndFree lo libera y pone 0).

Layout .data contiguo por slot (ascendente): etc → boots → lh → rh → armor →
shield → sword → body → head → helmet, y a continuación de helmet pares
(0x7ccc8) una tabla de strings "000100", "000500", "000700", "000800",
"000900", "001900", "002900", "003800" (8 entradas de 16 B, sin clasificar).

## 6. Bloques en memoria (checkAndCreate*)

`checkAndCreate<Slot>(traje)`: si `ptrArray[traje] == 0`:
1. `malloc(size)` y memset 0.
2. `FILE_GetResourceData("res/specialSave/<slot>DefineData.dat")` — define file
   compartido del slot con los records (parse verificado; el índice dentro del
   define file viene de la tabla de pares / fileId).
3. Copia los records del fileId en `block + recOffset`, stride `recStride`.
4. `block[0] = nRecords` (u8).
5. `sprintf(png, "res/<slot>Image/<slot>Image_%d.png", fileId);`
   `sprintf(dat, "res/<slot>Data/<slot>Data_%d.dat", fileId);`
6. `img = createChangePaletteImage(png, dat, variante)` (variante de paleta).
7. `createNewUnitImage(img, png, block + 4)` → handle de imagen en block+4.
8. `clearLocalBitmap(img)`.

Format strings verificadas en ELF: 0x769aa "res/specialSave/bodyDefineData.dat",
0x769cc "res/bodyData/bodyData_%d.dat", 0x769e9 "res/bodyImage/bodyImage_%d.png",
0x7698c "res/headImage/headImage_%d.png", etc. (patrón idéntico por slot).

| slot | malloc (block) | recOffset | recStride | max records |
|---|---|---|---|---|
| helmet | 0x58  | 0x34  | 3  | 12 |
| head   | 0x148 | 0x94  | 5  | 36 |
| body   | 0x764 | 0x14C | 19 | 82 |
| sword  | 0x1fc | 0x124 | 3  | 72 |
| shield | 0x154 | 0xC4  | 3  | 48 |
| armor  | 0x98  | 0x58  | 3  | 21 |
| rh     | 0x164 | 0xCC  | 3  | 50 |
| lh     | 0x164 | 0xCC  | 3  | 50 |
| boots  | 0x1f0 | 0x11C | 3  | 70 |
| etc    | 0x1f0 | 0x11C | 3  | 70 |

Cabecera de bloque: `+0 = nRecords (u8)`, `+4 = handle de imagen (u32)`,
resto = área de trabajo (parseada en cada draw según el slot).

## 7. drawNormalSizeUnit @0x54d50

Firma (r0..): `drawUnit(unit, x, y, frameHelmet, frameHead, frameBody,
frameSword, frameShield, frameArmor, frameRh, frameLh, frameBoots, frameEtc,
zconfig)`.

Flujo:
1. `bodyId = (short)unit[+8]`; si < 0 → thunk FUN_000554ae (lazy create) y relee.
2. `block = ptrArray_body[bodyId]`; si 0 → lazy create.
3. `if (frameBody >= counts_body[pares_body[bodyId].fileId])` → out-of-range →
   lazy/clamp (thunk). Lo mismo para las 9 partes restantes, cada una con sus
   3 globals: si frame >= count → la parte no se dibuja ese frame.
4. `zorderTable = *(Ghidra 0x8995c)` (ELF 0x7cfac) y por stage 0..3:
   `switch(zorderTable[zconfig*4 + stage])` → ordena el dibujado de las partes
   (case 0 = body/head primero, etc.). Cada case dibuja las partes con
   `block + frame*recStride + campo` y el unit type decide offsets extra.

Los frames por parte provienen del record de setNameDefine del frame actual
(rec+2..rec+0xC = 11 índices: helmet, head, body, sword, shield, armor, rh,
lh, boots, etc + 1 más), como ya se portó en paperdoll.c.

## 8. setUnitStatus @0x68df0 / updateUnitActionCount @0x68ecc / spawnBossMonster @0x6ccb4 (PORTADO, Sesion 5e)

Port: `port/src/unitstat.{h,c}` + CLI `unitstat` + golden
`tests/unitstat_test.py` (8642 checks, 0 fallas; referencia Python
independiente).

### 8.1 setUnitStatus @0x68df0
- Si el status cambia -> `*(u16 *)(unit+0xac) = 0` (frame a 0); luego
  `unit[0x96] = status` (byte con signo).
- **status 5** (muerte/inactividad): solo si `*(s16 *)(0xac) == 0`:
  - `b = unit[0xc9]` (modo de tinte); si b no es 2 ni 4:
    `unit[0xca] = b` (backup), `unit[0xd0] = unit[0xcc]` (backup de tinte).
    Si b < 8: `mask = 1 << b`; si `(mask & 0xb9) != 0` (bits 0,1,3,4,5,7) ->
    `unit[0xc9] = 4`, `unit[0xcc] = 0xFFFFFF` (DAT_00068ec8, tinte neutro);
    elif `(mask & 6) != 0` (b==1; b==2 ya excluido) -> `unit[0xc9] = 2`,
    `unit[0xcc] = 10`; b==6 (o >=8) -> sin cambio.
- **status 4 o 0xb**: si `isHeroUnit(unit)` -> `**(char **)0x893A0 = 0`
  (byte de pausa global a 0); luego si status==4 && `unit[0x12] == 10` &&
  `decideRunByRandomRate(0x5a)` -> `*(int *)(unit+0x14) = 0`.
- **status 0x2d**: si `unit[0xcc] == 0xFFFFFF` -> `unit[0xc9] = 0`.
- Otros status: solo escriben 0x96 (y reset de frame si cambio).

### 8.2 updateUnitActionCount @0x68ecc
- `frame = (u16)(frame + 1)` en +0xac; si `frame > 0x752f` (29999) -> 0.
- Si `**(char **)0x893A0 == 0` (byte de pausa) y `*(s16 *)(0xa6) != 2`:
  decrementar `*(s16 *)(0xae)` y `*(s16 *)(0xb8)` si > 0.

### 8.3 spawnBossMonster @0x6ccb4
- `bossId = *(s16 *)(unit+2)`.
- 0x6F -> `spawnMonster(unit, 0x91, 3)`; 0x70 -> `(0xEA, 3)`; 0x71 ->
  `(0xEA, 4)` SOLO si el byte @`*(0x89C80)` esta en {0,1,2}; resto ->
  `(0xEA, 5)`.
- **CORRECCION al pdc**: el pseudocodigo sugiere 5 args para spawnMonster
  (con pcVar4/param_4), pero el asm (`bl 0x4926c`) solo carga r0,r1,r2:
  `spawnMonster(unit, evento, cantidad)`; el resto es basura de registro.
- spawnMonster @0x4926c (PORTADO, Sesion 5e-2, ver §9): cuenta unidades con
  `byte@0xd9 != 0` entre las primeras `*(char *)(*(0x111818) + 1)`, y
  mientras esa cuenta < `**(char **)0x7D03A` (cap global) crea unidades
  con `addNewUnit(evento, 1)`, las coloca en cPtO(unit+0x92/0x94),
  `dropUnit`, `setUnitStatus(nueva, 10)` y `nueva[0xd9] = 1`.
  El cap se compara contra el conteo INICIAL (no re-cuenta, asm 0x492c4).

## 9. unitpool (PORTADO, Sesion 5e)

Port: `port/src/unitpool.{h,c}` + CLI `unitpool` + golden
`tests/unitpool_test.py` (1729 checks, 0 fallas; referencia Python
independiente). Detalle completo con evidencia asm en hallazgos §20.10.

### 9.1 Funciones
- `cPtO @0x60d10` = `(short)(pixelX / 0x12)`; `cOtP @0x60d04` =
  `(short)(tile*18 + 9)`.
- `getUnitFromPool @0x46dc0`: pool `directPoint **(0x1119fc)`, 40
  unidades (0x28), stride 0x1E0, byte 0xD8 = used; devuelve el primer
  slot libre o -1.
- `addNewUnit @0x46df8`: slot libre -> idx en slot 0, kind via
  `setEnemyUnitType`, pos pixel via cOtP, mode 0, enlaza en
  `spawnUnit **(0x110020)`.
- `setEnemyUnitType @0x596f4`: `kind = (u8)*(u16*)&CHAR_DATA[id*0x1a]`.
- `getEnemyType @0x5b44c`: tabla 11 B @0x778E7 = {0,0,0,1,1,1,2,4,0,3,3};
  kind>0xA -> -1.
- `checkPositionMoveO @0x23728`: valida tile en el board (layout §9.2);
  restriccion de interior para enemigos solo con ocupante unidad plana
  (bit7 del ocupante apagado; asm 0x23770 `mvns/lsls/bpl`).
- `setUnitObjPosition @0x58d94` / `setUnitMapObjPosition @0x235d0`:
  escriben 0x92/0x94 y el tile logico.
- `dropUnit @0x238cc`: espiral de 4 bordes (sup izq->der, izq arr->abajo,
  inf izq->der, der arr->abajo), radios 1..4, aritmetica u16 con wrap.
- `spawnMonster @0x4926c`: cap = `**(char **)0x7D03A` comparado contra el
  conteo INICIAL (no re-cuenta tras cada spawn, asm 0x492c4); crea
  `addNewUnit(evento,1)`, coloca en cPtO(unit+0x92/0x94), dropUnit,
  setUnitStatus(nueva,10), `nueva[0xd9]=1`.

### 9.2 Layout del board (base `fieldMap **(0x116508)`)
- flag walkable: `+0xD + x*0x33 + y`.
- ocupante: `+0x4728 + x*0x33 + y` (el ldr suma +4 al desreferenciar).
- w byte @+0x5155; h byte @+0x5156.
- 0xFF = vacio; `idx|0x80` = objeto solido (writer aun no localizado;
  el port usa zona guardia a cero -> bloquean con `strict != 0`).

### 9.3 Globals
- `unitIndexCount *(0x111818)`: byte[0] = party count (+1 al crear);
  byte[1] = conteo de enemigos.
- `unitIndex *(0x11181c)`: lista de enemigos en +0xa0.
- `maxEnemySpawn **(0x7d03a)`; `spawnUnit **(0x110020)`;
  `spawnMonsterCount **(0x10ff9a)`.

### 9.4 Hooks pendientes de port real (no-op en unitpool)
- `setUnitImageNumber @0x59290` (tablas de monstruo stride 0x1a).
- `setNpcUnitType @0x59724`; `setOurUnitType @0x5975c`.
- `setMyStat @0x5fda8` y `resetMyStat @0x5d174`: PORTADOS (ver 11 y 12).

## 11. setMyStat @0x5fda8 (PORTADO, Sesion 5e-2)

- Port: `port/src/mystat.{h,c}`, CLI `mystat`, golden `tests/mystat_test.py`
  120/0. Evidencia completa en hallazgos §20.11.
- param_2 == 0 -> heroe/nueva partida: hp = 0x95, mp = 0x4f, party globals
  (10 u16 @0x11c570...) a 0, u[0x83] = 8, u[0x90] = 1.
- param_2 != 0 -> enemigo: elemento desde MAP_DATA (+0x16 normal / +0x18
  hardcore; 5 -> tmpElement; mapa = nextFieldMap si dungeon_play[0] != 0,
  si no currentFieldMap), u[0x83] = (u8)u16@CHAR_DATA[rec+6], nivel =
  (s8)MAP_DATA[map+8] normal / (s16)MAP_DATA[map+0xa]+0x46 hardcore, exp
  por kind con rama cubica para nivel >= 30 (den = lvl*5-0x3a).
- initUnitAllBuffInfo @0x569a0: 11 structs @0xdc + 6 @0x160 + 4 @0x1a8
  (stride 0xc: [0]=0, i32@4=-1, i32@8=0).

## 12. resetMyStat @0x5d174 (FASE A PORTADA, Sesion 5e-2)

- Port: `port/src/resetstat.{h,c}`, CLI `resetstat`, golden
  `tests/resetstat_test.py` 82/0. Evidencia completa en hallazgos §20.11.
- Preámbulo: r2 = (s16)u16@[0xa6]; si != 1, r2 = FUN_0006d95e(u)
  (HOOK, extraout_r2). [0x34..0x40] = r2, [0x44..0x60] = 0,
  u16 0x70/0x78/0x7a/0x7c = (u16)r2, 0x64/0x66/0x68/0x6a/0x7e/0x80 = 0.
- Nivel: base del mapa ACTUAL ((s8)map[8], hardcore (u16)map[8]+0x46);
  switch por maptype del mapa SIGUIENTE (1 = cambio de clase via
  BLADE_DUNGEON_DATA, 2/4/5 = party_lvl + nxt[8] (+ wave5 en 5), 4
  salta si (s8)u[0x12] == 0xa); maptype 6 del mapa ACTUAL fuerza nivel =
  waveLevel (0x10fdbe) y u[0x83] = 2. Cap 199 solo en la rama comun
  (maptype 1/2/5) y maptype 4.
- exp: sin rama cubica (a diferencia de setMyStat); kind 3/4/5/7 ->
  20*(lvl-1), 6 -> 50*(lvl-1), 8 -> 4*(lvl-1), 9/10 -> 0, resto ->
  5*(lvl-1); nivel 1 -> 2 (9/10 -> 0).
- Formulas de clase (kinds 0-10, jumptable uhi @0x5d424): completas en
  hallazgos §20.11. Cuarteto de elementos [0x48]/[0x44]/[0x4c]/[0x50] =
  def*sVar37/sVar6/sVar5/sVar25/100.
- Hooks pendientes: FUN_0006d95e @0x5d95e y tail LAB_0006d91e @0x5d91e
  (equipo/inventario: CHAR_DATA u16@rec+2 check, hp*4/5 via div(v,-5),
  getItemWeaponStyle, struct heroe 0x11e872 weapon@0x9f/shield@0xd4,
  ITEM_DATA, CLASS_BASE_STAT_DATA).

## 13. Pendientes

- El run `16 17 18 19 1a 1b 00 00 | 01 02 03 04 00 00 | 05..0a | 0b..10 | 11..14`
  en vaddr 0x7d930 sin clasificar (región de tablas de monstruo / KEY_STR).
- Resolver literales restantes de setUnitImageNumber (DAT_00069554-0x696f0)
  para clavar las direcciones de las tablas de monstruo (stride 0x1a).
- drawScalingUnit y drawUnit (tipos especiales) para completar render.
- Implementar createChangePaletteImage (aplicación de variante de paleta
  sobre el atlas) cuando se porten los trajes ≥ N.
