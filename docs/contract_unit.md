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
   Límites de búsqueda (iteraciones): helmet 0x28, head 0x37, body 0xac,
   sword 0x53, shield 0x3f, armor 0x30, rh 0x2e, lh 0x2c, boots ?, etc ?
   (revisar; los hallados en el decompilado).
3. Si hay match: `unit.slot = índice de la entrada` (id de traje).
   Si no: queda el valor original de setPartyDefine.
4. Luego llama `loadMy<Slot>(unit)` si `unit.slot != -1` → wrapper de
   `checkAndCreate<Slot>(id)` (carga perezosa).

`checkMonsterCostumeStatus(charIdx)` desvía a tablas alternativas de monstruo
(stride 0x1a) para charIdx de monstruo.

## 5. Globals por slot (Ghidra = ELF+0x10000; todos en .got, R_ARM_RELATIVE)

Por slot hay 3 globals. Verificado con addends de la .got (od fileoff=vaddr-0x1000):

| slot (unit off) | ptrArray (.bss) | counts (.data) | fin counts/ini pares | pares (u8/u16) |
|---|---|---|---|---|
| helmet +6  | Ghidra 0x898e0 → .bss 0x10f82c | 0x8993c → ELF 0x7cc67 (14 B) | 0x7cc75 | 0x7cc75 (14×2 B) |
| head +7    | 0x898e8 → 0x10f750 | 0x89938 → 0x7cbc2 (55 B) | 0x7cbf9 | 0x7cbf9 (55×2 B) |
| body +8    | 0x898f0 → 0x10f4a0 | 0x89934 → 0x7c89e (116 B) | 0x7c912 | 0x7c912 (u16×2, stride 4) |
| sword +0xa | 0x898f8 → 0x10f3ac | 0x8994c → 0x7c7e7 (61 B) | 0x7c824 | 0x7c824 (61×2 B) |
| shield +0xb| 0x89900 → 0x10f2f0 | 0x89954 → 0x7c75a (47 B) | 0x7c789 | 0x7c789 (47×2 B) |
| armor +0xc | 0x89908 → 0x10f1a4 | 0x89940 → 0x7c67d (55 B) | 0x7c6b4 | 0x7c6b4 (55×2 B) |
| rh +0xd    | 0x89910 → 0x10f0a8 | 0x89950 → 0x7c5e6 (25 B) | 0x7c5ff | 0x7c5ff (25×2 B) |
| lh +0xe    | 0x89918 → 0x10efe8 | 0x89958 → 0x7c572 (20 B) | 0x7c586 | 0x7c586 (20×2 B) |
| boots +0xf | 0x89920 → 0x10ef30 | 0x89944 → 0x7c504 (18 B) | 0x7c516 | 0x7c516 (18×2 B) |
| etc +0x10  | 0x89928 → 0x10ee80 | 0x89948 → 0x7c49c (16 B) | 0x7c4ac | 0x7c4ac (16×2 B) |

- `counts[]` (u8, N entradas): número de FRAMES del fileId i.
- `pares[]`: entrada i = (fileId, variante) del traje i.
  - Slots pequeños (helmet, head, sword, shield, armor, rh, lh, boots, etc):
    2 B por entrada: `u8 fileId, u8 variante` (255 = variante por defecto).
  - Body: 4 B por entrada: `u16 fileId, u16 variante` (0xffff = defecto).
    Verificado: los primeros 22+ pares de body son identidad `(i, 0xffff)`.
- `ptrArray[traje]` (stride 4): puntero al bloque en memoria; 0 = cargar
  (checkAndCreate lo rellena; checkAndFree lo libera y pone 0).

Layout .data contiguo por slot: `[counts (N bytes)][pares (N×2 o N×4)]`,
terminando exactamente donde empieza el siguiente. Confirmado con helmet:
counts 0x7cc67 (14 B: doce 0x0c y un 0x0a... verificar valor por valor),
pares 0x7cc75 = (0,255),(1,255),...,(13,255).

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

## 8. Pendientes

- Extraer bytes exactos de counts y pares de todos los slots (direcciones
  arriba) a `port/src/tables.h` y validar contra los realCount ya extraídos.
- El run `16 17 18 19 1a 1b 00 00 | 01 02 03 04 00 00 | 05..0a | 0b..10 | 11..14`
  tras los pares de body (0x7c936+) sin clasificar — posible tabla de grupos
  de animación de body. Investigar con el parse de bodyDefineData.dat.
- Resolver literales restantes de setUnitImageNumber (DAT_00069554-0x696f0)
  para clavar las direcciones de las tablas de monstruo (stride 0x1a).
- drawScalingUnit y drawUnit (tipos especiales) para completar render.
