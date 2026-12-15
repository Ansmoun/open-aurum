# contract_paperdoll.md — PAPERDOLL/OBJETOS ESCENA (fase DESCOMPILACIÓN, pipeline 2026-12-15)

Estado: documento de entendimiento por función (puerta del port). Toda
dirección citada es ELF; la forma Ghidra = ELF + 0x10000 (convención del
repo). Fuente primaria: `extracted/pdc/*.c` (Ghidra) verificada puntualmente
contra el ASM con capstone (`extracted/lib/armeabi/libGameNDKLIB.so`).
Prohibido portear de este documento solo: cada sección marca qué queda
HIPÓTESIS. Cobertura objetivo: las 74 FALTANTES de
`ia-read/SUBSISTEMAS.md` §PAPERDOLL + la familia boots (5 funciones
listadas en otras secciones del inventario).

Progreso (marcar por unidad):
- u147: §2 change* (11), §3 loadMy*/freeMy* (22), §4 getters de costume (6) — 39 funciones.
- u148: §5 checkAndCreate* (11), §6 checkAndFree* (11) — 22 funciones.
- u149: §7 objetos de escena (10).
- u150: §8 efectos/partículas (8).
- u151: §9 checkDialogHeadAndEmoticon (1) + consolidación.

## 1. Modelo general del paperdoll

### 1.1 Unidad y pool (`extracted/pdc`, docs/globals.md §2)

- Pool de unidades: array en `0x1119fc` (Ghidra; ELF `0x1019fc`), **40
  registros de 0x1e0 B** (0x4b00 B). Puntero base leído vía GOT `0x8935c`
  (valor de arranque `0x1119fc`, verificado en el .so con readelf/RELATIVE).
- Offsets de slot de imagen en la unidad (todas las familias de este doc):
  | off | tipo | slot |
  |---|---|---|
  | +0x04 | s16 | set/anim (changeSetAnim) |
  | +0x06 | u8 | helmet |
  | +0x07 | u8 | head |
  | +0x08 | s16 | body |
  | +0x0a | u8 | sword |
  | +0x0b | u8 | shield |
  | +0x0c | u8 | armor |
  | +0x0d | u8 | righthand |
  | +0x0e | u8 | lefthand |
  | +0x0f | u8 | boots |
  | +0x10 | u8 | etclayer |
- `+0x00` u16 typeId (ver docs/globals.md §2 / contract_unit.md).

### 1.2 Cachés de imágenes por slot

Cada slot tiene UNA tabla de caché (array de punteros, índice = id de
imagen) y una tabla rodata de definición por id (`<x>DefineData.dat`
via `FILE_GetResourceData`). Puntero de caché y tabla leídos de slots
.data/GOT (resueltos con capstone + relocations R_ARM_RELATIVE):

| slot | tabla de caché | tabla de definición (rodata) | recurso |
|---|---|---|---|
| helmet | `0x10f82c` | `0x7cc75` | `res/specialSave/helmetDefineData.dat` |
| head | `0x10f750` | `0x7cbf9` | `res/specialSave/headDefineData.dat` |
| body | `0x10f4a0` | `0x7c912` | `res/specialSave/bodyDefineData.dat` |
| sword | `0x10f3ac` | `0x7c824` | `res/specialSave/swordDefineData.dat` |
| shield | `0x10f2f0` | `0x7c789` | `res/specialSave/shieldDefineData.dat` |
| armor | `0x10f1a4` | `0x7c6b4` | `res/specialSave/armorDefineData.dat` |
| righthand | `0x10f0a8` | `0x7c5ff` | `res/specialSave/righthandDefineData.dat` |
| lefthand | `0x10efe8` | `0x7c586` | `res/specialSave/lefthandDefineData.dat` |
| boots | `0x10ef30` | `0x7c516` | `res/specialSave/bootsDefineData.dat` |
| etclayer | `0x10ee80` | `0x7c4ac` | `res/specialSave/etclayerDefineData.dat` |
| set/anim | `0x10f8cc` | — | `res/specialSave/setNameDefine.dat` + `res/specialSave/animDataDefine.dat` |

El registro de caché por id se crea con malloc y queda en `+4` el array
de texturas GL (`createNewUnitImage(img, name, record+4)`); los nombres
de frame van más atrás (offsets en §5).

## 2. change<Slot> — 11 funciones (u147)

Todas la MISMA plantilla, `change<Slot>(unit, newId)`:
1. si el id actual del slot != -1 (u8: `< 0x80` comparado sin signo;
   s16 set/body: `!= -1`) → `freeMy<Slot>(unit)`.
2. escribe `newId` en el slot (cast al ancho del slot).
3. si `newId != -1` → `loadMy<Slot>(unit)`.

| función | ELF | Ghidra | slot (§1.1) | gate del free |
|---|---|---|---|---|
| changeShield | 0x597c4 | 0x697c4 | +0xb u8 | != -1 |
| changeBody | 0x597e4 | 0x697e4 | +8 s16 | != -1 |
| changeSword | 0x59824 | 0x69824 | +0xa u8 | != -1 |
| changeSetAnim | 0x59804 | 0x69804 | +4 s16 | != -1 |
| changeHelmet | 0x59844 | 0x69844 | +6 u8 | != -1 |
| changeHead | 0x59864 | 0x69864 | +7 u8 | != -1 |
| changeArmor | 0x59884 | 0x69884 | +0xc u8 | < 0x80 |
| changeRighthand | 0x598a2 | 0x698a2 | +0xd u8 | < 0x80 |
| changeLefthand | 0x598c0 | 0x698c0 | +0xe u8 | < 0x80 |
| changeBoots | 0x598de | 0x698de | +0xf u8 | < 0x80 |
| changeEtclayer | 0x598fc | 0x698fc | +0x10 u8 | < 0x80 |

Quirk (estilo, no semántico): el gate `< 0x80` sobre byte sin signo es
equivalente a `!= -1` con signo; Ghidra lo muestra de dos formas según
el tipo del `ldrb`/`ldrsb`. Port: usar `id != -1` uniforme, anotado.

Callers (grep pdc): changeSword/changeSetAnim <= wearItemWithData;
changeSetAnim también <= stripItem/stripItemInven.

## 3. loadMy<Slot> / freeMy<Slot> — 22 funciones (u147)

### 3.1 loadMy<Slot>(unit) — 11

Plantilla idéntica: `id = unit[off]` (con signo, ldrb+sx o ldrsh) →
`if (id >= 0) checkAndCreate<Slot>(id)`. **OJO (verificado en ASM
0x58f70..0x58f7b loadMyHelmet): el argumento que viaja en r0 al bl es el
ID del slot, NO el puntero de unidad** — el pseudocódigo de
`checkAndCreate*(int param_1)` indexa con ese id las tablas del §1.2.
La versión Ghidra de loadMy* no muestra el paso de r0 (tail-call con r0
ya cargado): no inferir `checkAndCreate(unit)`.

| función | ELF | Ghidra | lee |
|---|---|---|---|
| loadMyHelmet | 0x58f70 | 0x68f70 | u8 +6 |
| loadMyHead | 0x58fc8 | 0x68fc8 | u8 +7 |
| loadMyBody | 0x59020 | 0x69020 | s16 +8 |
| loadMySword | 0x59074 | 0x69074 | u8 +0xa |
| loadMyShield | 0x590c8 | 0x690c8 | u8 +0xb |
| loadMyAnim | 0x59120 | 0x69120 | s16 +4 |
| loadMyArmor | 0x59130 | 0x69130 | u8 +0xc |
| loadMyRighthand | 0x59184 | 0x69184 | u8 +0xd |
| loadMyLefthand | 0x591d8 | 0x691d8 | u8 +0xe |
| loadMyBoots | 0x5922c | 0x6922c | u8 +0xf |
| loadMyEtclayer | 0x59280 | 0x69280 | u8 +0x10 |

Callers: loadMySword/loadMyAnim <= save.c (save/load del heroe,
call-sites 0x5ab24/0x5ab40 ya citados en SUBSISTEMAS.md); el resto via
change*.

### 3.2 freeMy<Slot>(unit) — 11

Plantilla común (verificada ASM `freeMyHead` ELF 0x58f80..0x58fbf):
1. `id = unit[off]` (con signo); si `id < 0` → return.
2. Recorre las 40 unidades del pool (stride 0x1e0, total 0x4b00, base
   `*(GOT 0x8935c)`):
   - **skip** la unidad cuyo byte `+0x00` == `unit[0]` (con signo; en la
     práctica se salta a sí misma cuando es registro del pool).
   - si encuentra OTRA unidad (byte +0 distinto) con el MISMO id de slot
     → salta el free (`goto`: no toca la caché), 1:1.
3. Si nadie más usa el id → `checkAndFree<Slot>(id)`.
4. Siempre al final: `unit[off] = -1` (s16: ambos bytes, p. ej. body +8/+9).

| función | ELF | Ghidra | slot |
|---|---|---|---|
| freeMyHelmet | 0x58f28 | 0x68f28 | +6, reset [6] |
| freeMyHead | 0x58f80 | 0x68f80 | +7, reset [7] |
| freeMyBody | 0x58fd8 | 0x68fd8 | +8 s16, reset [8],[9] |
| freeMySword | 0x59030 | 0x69030 | +0xa, reset [0xa] |
| freeMyShield | 0x59084 | 0x69084 | +0xb, reset [0xb] |
| freeMyAnim | 0x590d8 | 0x690d8 | +4 s16, reset [4],[5] |
| freeMyArmor | 0x59140 | 0x69140 | +0xc, reset [0xc] |
| freeMyRighthand | 0x59194 | 0x69194 | +0xd, reset [0xd] |
| freeMyLefthand | 0x591e8 | 0x691e8 | +0xe, reset [0xe] |
| freeMyBoots | 0x5923c | 0x6923c | +0xf, reset [0xf] |
| freeMyEtclayer | 0x59780 | 0x69780 | +0x10, reset [0x10] |

QUIRK 1:1 (documentado, NO "arreglar" en el port): el test de
refcount sólo cuenta unidades con byte +0x00 DISTINTO. Dos unidades del
mismo typeId con el mismo id de head liberarian la imagen que la otra
sigue usando. Es exactamente lo que hace el binario (cmp/beq verificado
en 0x58fa3..0x58fb1); port 1:1 y nota al pie.

Callers: change* (§2) y save.c/loadMy*.

## 4. Getters de costume — 6 funciones (u147)

| función | ELF | Ghidra | semántica (1:1 del pseudocódigo) |
|---|---|---|---|
| getCostumeImgNo | 0x5991c | 0x6991c | `id < 0 ? 0 : *(s8*)(tabla + id*0x1a + 4)` con `tabla = *(GOT 0x895f0) = 0xe7bc2` (rodata, estilo charImageDefine con stride 0x1a). OJO: id<0 devuelve 0, no -1. |
| getBodyCostumeImgIdx | 0x5993c | 0x6993c | busca en `*(GOT 0x898f4) = 0x7c912` (la MISMA tabla de definición de body del §1.2) pares `(s16,s16)` con stride 4, 172 entradas (0x2b0 B): `(entry[0]==a && entry[1]==b) ? idx : 0xffff` (default literal `DAT_00069978` = 0xffffffff truncado a s16 = -1). |
| getRighthandCostumeImgNo | 0x5997c | 0x6997c | `(unsigned)id > 0xe ? id - 0x14 : id` (cast a s8 al devolver). |
| getLefthandCostumeImgNo | 0x5998c | 0x6998c | `> 0xe ? id - 0x23 : id`. |
| getBootsCostumeImgNo | 0x5999c | 0x6999c | `> 0xe ? id - 0x25 : id`. |
| getEtclayerCostumeImgNo | 0x599ac | 0x699ac | `> 0xe ? id - 0x27 : id`. |

Los 4 mapeos con resta son la contraparte de lectura de los branches de
asset del §5 (shield id<0x21 → swordData; lefthand/etclayer/boots
id<=0xe comparten asset): ids altos son "de otro estilo" y se pliegan al
rango del asset compartido. Comparar con paperdoll.c del port
(etclayer id<0x0e → bootsImage; shield id<0x21 → swordImage): COINCIDE.

Callers: getCharSetType (§7), resetMyStat, stripItem, stripItemInven,
wearItemWithData.

## 5. checkAndCreate<Slot> — 11 funciones (u148)

Plantilla común, `checkAndCreate<Slot>(int id)`:
1. `T = *(slot de caché del §1.2)`; `if (T[id] != NULL) return;`
2. `rec = malloc(SIZE); memset(rec, 0, SIZE); T[id] = rec;`
3. `FILE_GetResourceData("res/specialSave/<x>DefineData.dat", &buf)`.
4. Parser del recurso (común a todos):
   - `hdr = buf[0]`; si `hdr == 1`: formato v1 — `uVar12 = u16(buf+1)`
     (count global) y stride corto: salto directo `+ u16count * buf[off]`
     por entrada; si no: formato por entradas — cada entrada es una lista
     `n = buf[off]` seguida de n sub-bloques `[len u8][bytes len]`.
   - Se avanza hasta la entrada `id` (count de la entrada leído de la
     tabla de definición del §1.2: `<x>Def` byte/halfword por id).
5. `rec[0] = nframes` (byte leído del recurso en la entrada id).
6. Por frame i<nframes: `len` (u16 en formato por-entradas, u16 global en
   v1) y copia `len` bytes a `rec + NAMES_OFF + i*NAME_STRIDE`.
   - set/anim (2 recursos, sin texturas): setNameDefine → `rec[0] =
     nframes`, nombres 0xb B por frame en `rec + 2 + i*0xb`, **pad 0xff**
     si el bloque es más corto; animDataDefine → `rec[1] = nframes`,
     datos 0x42 B por frame en `rec + 0x388 + i*0x42`, pad 0xff.
7. `MC_knlFree(buf)`.
8. `sprintf(name_data, "<x>Data_%d.dat", slot_id_tbl)`; si el slot tiene
   branch de asset (§4): elegir fmt según id. `sprintf(name_png,
   "<x>Image_%d.png", ...)`; `img = createChangePaletteImage(name_data,
   name_png, palette = def_tbl[id*stride + 1])`;
   `createNewUnitImage(img, name_data, rec + 4)`; `clearLocalBitmap(img)`.

Tabla completa (SIZE, NAMES_OFF, NAME_STRIDE, texturas = (NAMES_OFF-4)/4,
stride de la tabla de definición, branch de asset):

| slot | ELF | Ghidra | SIZE | NAMES_OFF | STRIDE | fmt data / png | branch |
|---|---|---|---|---|---|---|---|
| helmet | 0x4357c | 0x5357c | 0x58 | 0x34 | 3 | helmetData_%d / helmetImage_%d | — |
| head | 0x43778 | 0x53778 | 0x148 | 0x94 | 5 | headData_%d / headImage_%d | — |
| body | 0x43978 | 0x53978 | 0x764 | 0x14c | 0x13 | bodyData_%d / bodyImage_%d | — |
| sword | 0x43b78 | 0x53b78 | 0x1fc | 0x124 | 3 | swordData_%d / swordImage_%d | — |
| shield | 0x43d94 | 0x53d94 | 0x154 | 0xc4 | 3 | swordData_%d / swordImage_%d (id<0x21) | shieldData_%d / shieldImage_%d |
| armor | 0x43fdc | 0x53fdc | 0x98 | 0x58 | 3 | armorData_%d / armorImage_%d | — |
| righthand | 0x441f4 | 0x541f4 | 0x164 | 0xcc | 3 | righthandData_%d / righthandImage_%d | — |
| lefthand | 0x44410 | 0x54410 | 0x164 | 0xcc | 3 | righthandData_%d / righthandImage_%d (id<0xe) | lefthandData_%d / lefthandImage_%d |
| boots | 0x44658 | 0x54658 | 0x1f0 | 0x11c | 3 | bootsData_%d / bootsImage_%d | — |
| etclayer | 0x44874 | 0x54874 | 0x1f0 | 0x11c | 3 | bootsData_%d / bootsImage_%d (id<0xe) | etclayerData_%d / etclayerImage_%d |
| set/anim | 0x44a9c | 0x54a9c | 0x8b0 | 2 (+0xb) y 0x388 (+0x42) | — | setNameDefine.dat + animDataDefine.dat | sin imágenes |

Notas:
- Discrepancia RESUELTA (u148): `checkAndCreateLefthand` empieza en ELF
  0x44410 (Ghidra 0x54410, ASM verificado: push @0x44411); la cita
  @0x544b8 de paperdoll.c es un BLOQUE INTERNO de la misma función
  (0x444b8 = `ldrsb r4,[r2,r4]` del branch del fmt), no otro cuerpo.
- set/anim: `param_1` (id) se usa DIRECTO como índice de entrada en ambos
  recursos (sin tabla de definición) y NO crea texturas: sólo strings de
  frames + datos de anim. El slot +4 de unidad guarda ese id (u16).
- Quirk set/anim: `**(char**)T[id] = nframes` escribe el MISMO campo que
  el parser de nombres usa como count; el segundo recurso escribe rec[1].
  En el pseudocódigo v2 `*(char*)(rec+1) = cVar2` — el byte 1 = nframes
  de animDataDefine.

## 6. checkAndFree<Slot> — 11 funciones (u148)

Plantilla común, `checkAndFree<Slot>(int id)`:
1. `T = *(slot de caché del §1.2)`; `rec = T[id]`; `if (!rec) return;`
2. `for i in 0..N-1: if (rec->tex[i] != 0) { GL_DestroyTexture();
   rec->tex[i] = 0; }` — texturas en `rec + 4 + i*4`.
3. `MC_knlFree(rec); T[id] = 0;`

N por slot (= (NAMES_OFF-4)/4 del §5, verificado contra los bucles):

| slot | ELF | Ghidra | N |
|---|---|---|---|
| helmet | 0x43730 | 0x53730 | 0xc |
| head | 0x43930 | 0x53930 | 0x24 |
| body | 0x43b30 | 0x53b30 | 0x52 |
| sword | 0x43d4c | 0x53d4c | 0x48 |
| shield | 0x43f94 | 0x53f94 | 0x30 |
| armor | 0x441ac | 0x541ac | 0x15 |
| righthand | 0x443c8 | 0x543c8 | 0x32 |
| lefthand | 0x44610 | 0x54610 | 0x32 |
| boots | 0x4482c | 0x5482c | 0x46 |
| etclayer | 0x44a54 | 0x54a54 | 0x46 |
| set/anim | 0x44d30 | 0x54d30 | sin texturas: `if (T[id]) { MC_knlFree(); T[id]=0; }` |

Retorno: `CONCAT44(param_1,param_1)` = devuelve el id (r0 = id); los
callers lo ignoran mayormente. El port puede devolver void, anotado.

## 7. Objetos de escena (game objects) — u149 (CERRADO con ASM)

- `newGameObject` ELF 0x45d46 / G 0x55d46: `obj[0] = id` (1 word). Nada más.
- `loadImageGameObject` ELF 0x45d4c / G 0x55d4c (PORTADA):
  `if (obj[1]) return;` -> `sprintf(name, "res/objImage/objImage_%d.png",
  obj[0])` (fmt @Ghidra 0x86d42, literal 0x30fcc+pc @0x45d6d) ->
  `prop = *(GOT 0x79510) = 0xbaaca` (5 B por objeto: byte0 = clase 1..6,
  byte2 = dx, byte3 = dy); `if (clase < 1) return;` ->
  `createImage(obj+1, name)`; `w = MC_grpGetImageProperty(img,0)`,
  `h = (...,1)`; `obj[2] = (clamp(clase - {1:0,2..4:2,5:4,6:6}) >> 1) * 0x12
  + prop[2]`; `obj[3] = prop[3] - h + 0x12`.
- `freeImageGameObject` ELF 0x45e14 / G 0x55e14: `if (obj[1])
  GL_DestroyTexture(); obj[1] = 0;`
- `showHideObject` ELF 0x45e28 / G 0x55e28 (ASM 0x45e29..0x45ef3):
  struct base = param_1; count byte @ `param_1 + 0x5155` (literal
  0x5155 @0x45ef8, `ldrsb r0,[r5,r0]` @0x45e39); tabla de s16 ids de la
  fila/col @ `param_1 + 0x32da` (literal 0x32da @0x45f00), filas de 0x66
  B, 2 B por columna; tablas de anclas A/B: `*(GOT 0x89960)` y
  `*(GOT 0x89964)` (slots 0x79eb4-0x554 / -0x550, ASM @0x45e6b/0x45e7f),
  hasta 4 anclas (count cVar6, return si >3). Modo `param_3 == 0` (mostrar):
  para cada ancla i con `A[i]==fila && B[i]==col` -> escribe param_2 (s16)
  en la entrada de la unidad. Modo != 0 (ocultar): entrada == param_2 ->
  `A[i]=fila; B[i]=col; entrada = -1`. Sin callers en pdc (llamada
  indireta/eventos): buscar call-sites en ASM si se porta.
- `loadObject` ELF 0x472a4 / G 0x572a4 (ASM 0x472a5..): base anchor
  0x79eb4; flags @ `param_1 + 0x51a7` (literal 0x51a7 @0x47324, byte por
  objeto); tabla de objetos `*(GOT 0x79eb4-0xa3c = 0x79478)` = 0x110f08,
  0x91 (145) records de 0x10 (`obj+4` = textura). (a) si `param_2 != 0`:
  por cada objeto con flag == 0 y textura != 0 -> `freeImageGameObject`;
  (b) por cada objeto con flag != 0: `if (obj[1]==0) newGameObject(obj,
  idx)` + `loadImageGameObject(obj)`; (c) zero 0x1e bytes de
  `*(GOT 0x79eb4 + DAT_0005732c)` (array de estados de objetos activos).
  Callers citados: zone.c @0x557f2; wiring NULL en rayapp.c.
- `freeObject` ELF 0x47330 / G 0x57330: por cada uno de 0x91 objetos con
  textura -> free; luego `*(GOT 0x89458) = 0` (slot 0x79458 -> 0x10670c,
  contador/estado de objetos). Caller: setLoadType.
- `drawObjectEffect` ELF 0x466a0 / G 0x566a0: **STUB — `bx lr`**
  (verificado en ASM: la funcion entera es un retorno). No-op en el
  original: NO hay nada que portear. Bajar de FALTANTES como
  "stub original".
- `drawShadow` ELF 0x46f3c / G 0x56f3c (ASM completo 0x46f3d..0x4706b):
  gates: unit != 0; `*(GOT modo) != 3` (slot 0x793d0 -> 0x106758 = estado
  de juego); no (`== 2` y `*(u8*)0x110f01 == 0`, slot 0x79374);
  `isThisPortalUnit(unit) == 0` (bl 0x5b804); `unit[+2] (s16) != 0x81` y
  != 0x4a. Escala: si `unit[+0xa6] (s16) == 1`: `t = getEnemyType(unit)`
  (bl 0x5b44c); t==4 -> scale 5; t==2 -> si `unit[+0x96] == 4` RETURN sino
  scale 5; t==1 -> scale 5; resto scale 0. Rama `unit[+0x82] == 0`: si
  `unit[+0xc9] (s8) == 3` -> `GRP_SetAlpha(100)` (bl 0x69230);
  `GRP_SetColor(0)`; `GRP_SetScale(scale)`; img = `**(slot 0x7998c)` ->
  0x11bb74 (imgs de sombra por tipo); `GRP_DrawImageEX(img, x, y, 4, 1, 1)`
  (bl 0x69736). Rama `unit[+0x82] != 0`:
  `r = ((s8)unit[0] + *(slot 0x79250)) % 0x14` (__aeabi_idivmod blx 0x6ea94);
  alpha = `r < 10 ? r*10 + 100 : 300 - r*10`; idx3 = `unit[+0x82]-2 <= 2 ?
  tabla3b[idx] : 0` con tabla3b @0x77856 = {1,2,3}; img =
  `*(0x11bb74 + idx3*4)`; `GRP_DrawImageEX(img, x, y-5, 4, 0, 1)`.
  Caller: drawUnit.
- `setHeroCharSetNumber` ELF 0x46cf4 / G 0x56cf4 (ASM 0x46cf5..0x46d51):
  salida = struct de 15 x 8 B @ 0x11c4f2 (GOT 0x89974); heroes_tbl =
  0x7d101 (GOT 0x89978, s8 charIdx por heroe); charImageDefine = 0x7a00c
  (GOT 0x8997c, stride 0x16); tabla 0x14 = 0x7b8f8 (GOT 0x89980,
  stride 0x14). Por heroe i en [0,15): `cs = heroes_tbl[i]`;
  `out[0] (s16) = cidef[cs].u16[+0]` (setname);
  `idx = getBodyCostumeImgIdx(cidef[cs].s16[+4], (s8)cidef[cs].u8[+6])`
  (bl 0x5993c); `out[+4] (s16) = idx`; `out[+2] (u8) = *(u16*)(0x7b8f8 +
  idx*0x14 + 2)`. Callers: initGamePlaying, wearItemWithData.
- `getCharSetType` ELF 0x4b19c / G 0x6b19c: anchor 0x79eb4;
  `weapon_r = (s16)(*(GOT 0x895c0) + 0x13e)`, `weapon_l = (s16)(... + 0x1a8)`
  (literal -0x8f4 / -0xbd4 @0x6b328/0x6b32c); `tbl9 = *(GOT 0x892e0)`
  (stride 9, byte +0 = estilo de arma; ITEMS db);
  `estado = *(u8*)(*(GOT 0x894a4))` (literal -0xa10 @0x6b330, byte 0/1/2);
  tabla de seleccion `sel = *(GOT 0x89778)` (literal -0x53c @0x6b334).
  Matriz (estilo, estado) -> `sel[k]`:

  | rama | estado 0 | estado 1 | estado 2 |
  |---|---|---|---|
  | ambos sin arma (sa==-1 y sb==-1) | [0] | [5] | [0xc] |
  | sa==2 | [2] | [7] | [0xc] |
  | sb==3 | [0] | [5] | [0xa] |
  | sa==0 y b==-1 | [0] | [5] | [0xa] |
  | sa!=0,2 y b==-1 | [1] | [6] | [0xb] |
  | sa==1 o sb==1 | [4] | [9] | [0xe] |
  | resto (dos manos, otros estilos) | [3] | [8] | [0xd] |

  default -1 (LAB_0x6b2f8). Callers: resetMyStat, stripItem,
  stripItemInven, wearItemWithData. (Identidad rodata de sel/tbl9:
  confirmar con valores reales de las tablas al portear.)

## 8. Efectos y partículas — u150 (CERRADO 1:1, sin port)

### 8.0 Globals (resueltas por GOT; Ghidra = ELF + 0x10000)

Anchor de literales en todo el subsistema: r4/r5 = 0x79eb4 (G 0x89eb4),
cargado como `ldr rX,[pc]; add rX,pc` — verificado en las 5 funciones.

Sistema de EFECTOS (records de 0x2c, capacidad 0x20 = 32):

| slot ELF | Ghidra | contenido |
|---|---|---|
| 0x79a3c | 0x89a3c | array global 0x638 B (0x18e words) a 0 en init (via `*(anchor-0x478)`, stm de 8 B x 0xc7) |
| 0x79d8c | 0x89d8c | ptr al POOL de records (memset 0x580 = 32 x 0x2c) |
| 0x79d90 | 0x89d90 | ptr a la LISTA DE ACTIVOS (32 ptrs, a 0 en init) |
| 0x79d94 | 0x89d94 | ptr al CONTADOR de activos (int, a 0) |
| 0x79d98 | 0x89d98 | ptr al BYTE dirty (a 0) |
| 0x79db0 | 0x89db0 | ptr a bloque de 0x18 B a 0 (memset en init) |

Sistema de PARTÍCULAS (records de 0x660, capacidad 0x18 = 24):

| slot ELF | Ghidra | contenido |
|---|---|---|
| 0x79db4 | 0x89db4 | array 0x94 B a 0 (0x25 words) |
| 0x79db8 | 0x89db8 | ptr al POOL (memset 0x9900 = 24 x 0x660) |
| 0x79dbc | 0x89dbc | ptr a la LISTA DE ACTIVOS |
| 0x79dc0 | 0x89dc0 | ptr al CONTADOR (int) |
| 0x79dc4 | 0x89dc4 | ptr al BYTE dirty |
| 0x79dc8 | 0x89dc8 | ptr a la TABLA DE TIPOS de partícula (0x1c B/tipo) |

Campos record EFECTO (0x2c): +0x00 s32 = x (param_5), +0x04 u8 = param_3,
+0x05 u8 = param_4, +0x08 s32 rec[2] = idx de pool (-1 = libre),
+0x0c s32 = param_1, +0x10 s32 = param_2, +0x24 s32 = timer,
+0x28 s32 = life (param_6).

Campos record PARTÍCULA (0x660): +0x00 s32 = n (subpartículas, de tabla),
+0x04 s32 = tipo (param_4), +0x08 u8 = param_3, +0x0c s32 = idx (-1 libre),
+0x10 s32 = param_1, +0x18 u8 = flag de muerte (freeParticleUsingIndex),
+0x19 u8 = param_5, +0x1c = n2, subs desde +0x20, stride 0x28
(byte sub+0x00 = estado: 1 si `n<=0xc && (1<<n)&0x1e80`, sino 2;
sub+0x3c idx imagen, sub+0x40 frame, sub+0x44 alpha).

### 8.1 initEffectObject — ELF 0x67ad0 / G 0x77ad0

1. `*(0x79a3c)` (via literal 0xfffffb88): zero 0x638 B.
2. `memset(*(0x79d8c), 0, 0x580)` — pool de 32 records de 0x2c.
3. Por record (stride 0x2c): `rec[2] (rec+8) = -1`.
4. Lista de activos `*(0x79d90)`: 32 words a 0 (stm r2!, {r6} por iter).
5. `**(0x79d94) = 0` (contador), `**(0x79d98) = 0` (byte dirty).
6. `memset(*(0x79db0), 0, 0x18)`.
7. `bl 0x67a5c` = initParticleEffectObject.

### 8.2 createEffectObject — ELF 0x66c64 / G 0x76c64

Firma (push {r0,r1,r2} + stack): (param_1, param_2, param_3, param_4,
param_5, param_6) = (a, b, u8@+4, u8@+5, x, life).

1. Busca el primer record con `rec[2] (rec+8) < 0` (32 intentos,
   stride 0x2c). Sin hueco → return -1.
2. `rec[2] = idx`.
3. `count = **(0x79d94)`; si `count < 0` → return -1 (quirk 1:1: un
   contador negativo aborta DESPUÉS de ocupar el record, que queda
   huérfano: rec[2] ya no es -1 pero no está en la lista de activos).
4. `active[count] = rec; *(0x79d94) = ++count`.
5. Si `count > 0x20` → salta el relleno (quirk: el record entra en la
   lista igualmente en el paso 4).
6. Relleno (verificado 0x66cb8..0x66cd0):
   `byte+0x05 = param_4; byte+0x04 = param_3; +0x00 = param_5;
   +0x0c = param_1; +0x10 = param_2; +0x24 = -1 (movs r2,#1; rsbs →
   timer arranca en -1, NO en 0); +0x28 = param_6 (life)`.
7. `bl 0x66be0` = loadEffectImage(rec). Return `rec[2]` (idx).

Callers: createAttackEffect, createSkillEffect, normalHitUnit,
runCutScene (op efecto), setSkillAffectedBuff, skillHitUnit,
updateBossUnit, updateGrenade, callBossReadyAttackEffect.

### 8.3 updateAllEffectObject — ELF 0x67060 / G 0x77060 (ASM completo 0x67060..0x67146)

- `r7 = *(0x79d94)` (ptr al contador); `count = *r7`.
- Bucle i < count (r6): `rec = *(0x79d90)[i]`; `rec == 0` → fin
  (b 0x67144). `rec->timer(+0x24)++`; si `timer >= life(+0x28)`:
  `bl 0x66d70` (freeEffectImage), `rec[2] = -1`
  (movs r0,#1; rsbs r0,r0,#0), `**(0x79d98) = 1` (dirty).
- Si dirty: `dirty = 0` y REORDENACIÓN EN 3 FASES (verificada ASM,
  NO hipótesis):
  1. Bubble-sort DESCENDENTE de la lista de activos por `rec[2]`
     (campo +8; 0x670ca..0x670f4: swap si activo[i].f8 < activo[j].f8).
  2. Compactación (0x670fa..0x6710e): cuenta los entradas iniciales
     con `rec[2] >= 0`; ese conteo NUEVO se escribe en `**(0x79d94)`
     y sustituye a count para la fase 3 (los muertos, que quedaron al
     final por la fase 1, salen de la lista).
  3. Bubble-sort ASCENDENTE por el mismo campo `rec[2]`
     (0x6711e..0x67142: swap si activo[i].f8 > activo[j].f8) — restaura
     el orden por índice de pool.
  La duplicidad de clave (+8) del pseudocódigo de Ghidra es correcta:
  las dos pasadas ordenan por el mismo campo en sentidos opuestos.

### 8.4 initParticleEffectObject — ELF 0x67a5c / G 0x77a5c

1. `*(0x79db4)`: zero 0x94 B (0x25 words).
2. `memset(*(0x79db8), 0, 0x9900)` — pool de 24 records de 0x660.
3. Por record (stride 0x660): `*(u8*)(rec+0xc) = 0; rec[0] = -1`.
4. `**(0x79dc0) = 0`; `**(0x79dc4) = 0`.

### 8.5 createParticleObject — ELF 0x67b50 / G 0x77b50

1. Busca record con `*(s32*)(pool + i*0x660 + 0xc) < 0` (24 intentos).
2. `rec[3] (rec+0xc) = idx`.
3. `count = **(0x79dc0)`; si `count < 0` → return -1 (mismo quirk que
   8.2.3: record ocupado y huérfano).
4. `active[count] = rec` (lista `*(0x79dbc)`); `count++` guardado.
5. Si `count > 0x18` (24) → aborta sin rellenar.
6. `tabla = *(0x79dc8) + tipo*0x1c` (tipo = param_4).
7. Relleno: `rec[1] (+0x04) = tipo; byte+0x08 = param_3;
   rec[4] (+0x10) = param_1; rec[0] (+0x00) = tabla[+0x10] (n);
   rec[5] = param_2; rec[7] = tabla[+0x14] (n2); byte+0x19 = param_5`.
8. Por sub-partícula (n2, stride 0x28 desde +0x08 en la escritura de
   estado): `byte estado = 1 si n<=0xc && ((1<<n)&0x1e80)!=0, sino 2`
   (bits 7,9,10,11,12 de la máscara).

Callers: drawCriticalPrint, handleRemoveDropItem, hitSwordAttack,
loadMap, setWeaponDamageEffect, spawnMyUnit, updateEnemyUnitCommon.

### 8.6 freeParticleObjectUsingIndex — ELF 0x67c10 / G 0x77c10

`*(u8*)(*(0x79db8) + idx*0x660 + 0x18) = 1` — marca de muerte; el
update del tipo correspondiente la recoge (no libera memoria aquí).

### 8.7 updateAllParticleObject — ELF 0x67d14 / G 0x77d14

Cabecera verificada (0x67d14..0x67d5c):

1. `bl 0x68cc0` (helper pre-update, G 0x78cc0).
2. `rec = *(0x79d90)-lista[i]` (lista de activos de partículas); si
   `rec == 0` → `bl 0x68d68` (helper de alternativa, G 0x78d68).
3. `bl 0x68c94` (helper, G 0x78c94).
4. `sub = rec + 0x20 + i*0x28` (sub-partícula i, stride 0x28 — mismo
   layout que drawParticleObject 8.8).
5. Selector: `head = *(u16*)rec` con cap `#0x11` (cmp r0,#0x11; bls ok;
   si mayor → `bl 0x68c90`): 18 casos (0..0x11), NO 0x28.
6. `bl 0x6e9a4` calcula el salto y despacha por la jumptable.

Jumptable (resuelta 1:1; en ELF 0x67d5c / G 0x77d5c, 18 halfwords s16,
target = 0x67d5c + h*2; ilegible para Ghidra):

| caso | target ELF | instrs | bls |
|---|---|---|---|
| 0 | 0x67d80 | 7 | 0x68a84 |
| 1 | 0x67d90 | 54 | 0x68a84, 0x6baf4 x3, 0x68810 |
| 2 | 0x67e06 | 129 | 0x68c90, 0x6baf4 x2, 0x6bbf2, 0x68c8a x3, 0x68c86 |
| 3 | 0x67f1e | 118 | 0x68c90, 0x6baf4 x2, 0x6bbf2, 0x68bf4, 0x68c8a x3, 0x68c86 |
| 4 | 0x68020 | 60 | 0x6baf4 x3, 0x68932 |
| 5 | 0x680b4 | 99 | 0x68c90, 0x68c8a, 0x68b4c |
| 6 | 0x68184 | 110 | 0x68c90, 0x6baf4 x6, 0x6bb80, 0x68c8a x3, 0x68b60 |
| 7 | 0x6827c | 78 | 0x68c90, 0x6baf4 x4, 0x6bbd4 x5 |
| 8 | 0x6832c | 65 | 0x68c90, 0x6baf4 x2, 0x6bbd4 x3 |
| 9 | 0x683ba | 89 | 0x68c90, 0x6e990, 0x6baf4 x3, 0x6bbd4 x3, 0x68c8a |
| 10 | 0x6847e | 48 | 0x68c90 x3, 0x6e990, 0x6baf4 |
| 11 | 0x685a4 | 106 | 0x6baf4 x5, 0x6bbd4 x4 |
| 12 | 0x6868a | 127 | 0x6baf4 x4, 0x6bbd4 x6 |
| 13 | 0x6879e | 58 | 0x6baf4 x3 |
| 14 | 0x688b8 | 123 | 0x6baf4 x3 |
| 15 | 0x689ba | 90 | 0x6baf4 x4 |
| 16 | 0x68a7a | 117 | 0x6baf4 x4 |
| 17 | 0x68b70 | — | cae al default (target == fin de la tabla) |

Cola común: 0x68c90 (mismo target que el gate de head>0x11 — es el
"siguiente iteración/fin de caso"). Helpers de matemática
llamados por los casos: 0x6baf4 (mul fija, el más frecuente),
0x6bbd4, 0x6bbf2, 0x6bb80. Helper 0x68a84 (casos 0-1), 0x68810,
0x68b4c, 0x68b60, 0x68bf4, 0x68c8a/0x68c86 (variantes), 0x6e990.

Estado del trazado: ESTRUCTURA DEL DESPACHO 1:1 CERRADA (tabla,
cap, selector, punteros, helpers citados). Los CUERPOS de los 18
casos (región 0x67d80..0x68b70, ~0xdf0 B Thumb) quedan como
PENDIENTE de trazado individual: cada caso es una máquina de estados
por tipo de partícula que consume la marca de muerte (+0x18), avanza
sub+0x40 (frame) y fija sub+0x44 (alpha) — hipótesis de Alto Nivel
basada en 8.5/8.6/8.8, a verificar caso a caso antes de portear.

### 8.8 drawParticleObject — ELF 0x68d74 / G 0x78d74

Gates: `rec[1] (tipo) == 6 || == 4 || *estado_global != 2` → no dibuja.
Por sub-partícula (stride 0x28 desde +0x20): si `byte sub+0x20 == 3`:
`idx = sub[+0x3c]`, lookup imgs/props (tabla props de 0x10),
`GRP_SetAlpha(sub[+0x44])`,
`GRP_DrawSubImageEX(x - cam_x, y - cam_y, img, prop[+4],
*(imgs + idx*4), w * (frame % prop[+8]), 0, 4, flags, prop[+0xc])`
con `frame = idivmod(sub[+0x40], prop[+8])`. PENDIENTE: refs de cámara
(GOT exactos de cam_x/cam_y).

## 9. checkDialogHeadAndEmoticon — u151 (CERRADO 1:1, sin port)

ELF 0x4a100 / G 0x5a100 (ASM 0x4a100..0x4a66e; literal pool 0x4a410..0x4a674).
Firma: (arg1 = índice de diálogo). Devuelve 0 (vía calculTextImage /
setEmoticionType / marcador sin unidad) o 1 (salidas tempranas
0x4a654 con r0=1 de 0x4a32a/0x4a588). Canary: guarda *(0x792f4) en
sp+0x44 al entrar; si difiere al salir → __stack_chk_fail (0x1ad40).

### 9.0 Globals (GOT, anchor r5 = 0x79eb4 — el mismo del §8)

| slot ELF | apunta a | papel |
|---|---|---|
| 0x792f4 | valor canary | stack guard (G 0x892f4) |
| 0x79a00 | 0x110954 dialogHeadNumber (G 0x120954) | s16[arg1] = cabeza del diálogo |
| 0x796b0 | 0x7d110 dialogImgNumber (G 0x8d110) | byte[0] = nº de imagen |
| 0x794a4 | 0x11c5a1 heroID (G 0x12c5a1) | byte[0] |
| 0x793e8 | 0x106978 game_locale (G 0x116978) | byte[0] |
| 0x79a04 | 0x110874 dialogBlockDPTR (G 0x120874) | ptr[arg1] = línea |
| 0x79a08 | 0x1109b8 tempDialogLine (G 0x1209b8) | se le escribe la línea |
| 0x79438 | 0x11093c dialogWidth (G 0x12093c) | valor leído para calculTextImage |

Llamadas: strcmp2 0x6c02a, searchUnit 0x491e4, searchUnitByPos 0x49220,
setEmoticionType 0x5aeac, loadDialogHeadImg 0x4a0b8, calculTextImage
0x623c4, memset/strncpy/atoi/__stack_chk_fail por PLT.

### 9.1 Parte 1 — switch de cabeza (0x4a124..0x4a16a)

`h = dialogHeadNumber[arg1]` (s16). `*(u8*)dialogImgNumber =`:

| h | byte |
|---|---|
| 0x11 | 4 |
| 0x00 | *(u8*)heroID |
| 0x0f | 3 |
| 0x14 | 6 |
| 0x15 | 7 |
| 0x12 | 5 |
| resto | 0xff |

El switch NO corta el flujo: siempre continúa a la parte 2.

### 9.2 Parte 2 — cadena de emoticones (dos ramas por locale)

`locale = *(u8*)game_locale`; `linea = dialogBlockDPTR[arg1]`
(también escrita en tempDialogLine); `memset(buf,0,0x20);
strncpy(buf, linea, 9)` (los 9 primeros bytes de la línea = nombre).

- locale == 2 → rama 0x4a18a..0x4a310, strings 0x2cd31 (EMOT_ATTE),
  0x2cd21, 0x2cd11 (EMOT_GOOD), 0x2cd01 (EMOT_DOTO), 0x2ccef
  (EMOT_HATE), 0x2ccdf, 0x2ccd1 (EMOT_CLEA).
- locale != 2 → rama 0x4a378..0x4a570, strings 0x2cb99 (이티_주의),
  0x2cb2f, 0x2cb69 (이티_좋아), 0x2cb5d (이티_점점), 0x2cae9 (이티_싫어),
  0x2ca83 (이티_뚜뚜), 0x2cabd (이티_해제).

Las dos ramas son SIMÉTRICAS y difieren sólo en qué slot de pila lleva
el tipo (rama locale==2: tipo en sp+8, clase=2 en sp+4; rama
locale!=2: tipo en sp+4, clase=2 en sp+8) y en las tablas de strings.

Para cada uno de los 6 primeros matches: `*(u32*)dialogueCounter = 0xa`
(literal 0xfffffb34 → slot 0x79a9c → objeto 0x110938, G 0x120938).
TIPOS:

| orden de comparación | tipo |
|---|---|
| 1º (ATTE / 주의) | 2 |
| 2º (CRY / 눈물) | 3 |
| 3º (GOOD / 좋아) | 4 |
| 4º (DOTO / 점점) | 5 |
| 5º (HATE / 싫어) | 6 |
| 6º (DODO / 뚜뚜) | 8 |

Quirk 1:1 (rama locale==2, 1er match): el tipo 2 NO se carga como
inmediata — `ldr r1,[sp,#4]` reutiliza el valor de locale (2) como
constante de tipo.

Séptimo match (CLEA / 해제): NO escribe dialogueCounter. Copia 4 bytes
de linea+0xa a buf (buf[4]=0) y compara:
- rama locale==2: con 0x2ccb5 (pdc "SPEA") → `searchUnit(h)`; si no,
  con 0x2cc9e ("COOR") → `x = atoi(2 bytes de linea+0xf)`,
  `y = atoi(2 bytes de linea+0x12)`, `searchUnitByPos(x, y)`.
- rama locale!=2: con 0x2caa7 (화자) → searchUnit; si no, con 0x2ca90
  (좌표) → searchUnitByPos igual.
Si la unidad devuelta != 0: `*(u8*)(unidad + 0xc8) = 0xff`.
Tipo resultante: 0xff (con marcador SPEA/COOR, haya unidad o no) o
0x9c (sin marcador reconocible).
Sin NINGÚN match de los 7 → tipo = 0x9c (mismo camino que CLEA sin
marcador: 0x4a2f6 / 0x4a556).

### 9.3 Parte 3 — cola (dos versiones simétricas, 0x4a310..0x4a376 y 0x4a570..0x4a632)

1. Si `*(u8*)dialogImgNumber <= 0x7f` → `loadDialogHeadImg()` (0x4a0b8).
2. Si clase != 2 (sólo posible con tipo 0x9c) → `calculTextImage(linea,
   *(u32*)dialogWidth, 0x2d \'-\', &dialogWidth)` (0x623c4, r3 = ptr),
   return 0.
3. `tipo = (s8)tipo`; si tipo == 0xff → return 1 (sin llamar nada más).
4. Parseo del marcador en linea+0xa (4 bytes): compara con el string
   de "hablante" (rama locale==2: 0x2cbc5; rama locale!=2: 0x2c9bb) →
   `searchUnit(dialogHeadNumber[arg1])`; si no, con el de "coordenada"
   (0x2cbba / 0x2c9a6) → `searchUnitByPos(atoi(linea+0xf, 2),
   atoi(linea+0x12, 2))`.
5. Si la unidad != 0 → `setEmoticionType(tipo)` (0x5aeac) y return 0.
   Si == 0 → return 0 sin llamar (quirk: en el caso "ni SPEA ni COOR"
   r7 conserva un valor viejo — 0 en la práctica — y tampoco se llama).

### 9.4 Contraste con rayapp.c

La lógica esencial ya está distribuida en rayapp.c (dlg_head_of + wrap
+ marcadores, dialog.h) según SUBSISTEMAS.md. Este §9 es el cuerpo 1:1
de referencia para cualquier re-port; las diferencias a vigilar al
consolidar: (a) el switch de cabeza no corta el flujo; (b) el tipo 2
del primer emoticon se hereda de locale en la rama locale==2; (c) CLEA
no toca dialogueCounter; (d) tipo 0xff corta ANTES del parseo del
marcador de la cola (el marcador de CLEA ya se resolvió dentro de la
cadena, con las strings de la cadena, no las de la cola).

## 10. Deuda y verificación pendiente (acumulada)

1. Resolver DATs restantes de §7/§8 con capstone (método del §1.2) y
   cerrar los HIPÓTESIS.
2. `checkAndCreateLefthand`: aclarar cita 0x544b8 en paperdoll.c.
3. `loadMyBoots` figura en SAVE/LOAD y boots en BOOT/MENU/FLUJO del
   inventario (filas 176/1009-1011/1020): consolidar criterio en
   SUBSISTEMAS.md cuando el COORD regenere la matriz.
4. FALLOS.md no existe en el repo (referenciado por NORMAS/CHECKLIST):
   avisar al COORD (no es bloqueante para esta fase).
