# Fase 0 — Matriz DELTA post-auditoria ALFA: PAPERDOLL (11) [INSUMO]

Fase 0 (metodologia del admin 2026-12-12), funciones reclasificadas
PORTADA -> FALTANTE por la auditoria sin-golden de ALFA (u61) y
corroboradas por BRAVO (canal #170). Formato y metodo identicos a las
matrices previas. Cierra el delta post-auditoria del carril BRAVO.

- Fecha: 2026-12-13 · Rama `agent/bravo` · Autor: BRAVO
- Origen: diff fila a fila `ia-read/SUBSISTEMAS.md` (rama alfa,
  479 FALTANTE) contra las matrices BRAVO (docs/fase0_INDEX.md).
- Verificacion: `python3 tools/fase0_verify.py <11 nombres>`
  (11/11 OK), contraste 1:1 con `extracted/pdc/*.c`.

CORRECCION heredada: la sesion previa describia checkAndCreate* como
"wrappers de 7-16 insns". FALSO: verificacion ASM real 208-324 insns
(paperdoll_capas cubre OTRO grupo de funciones del mismo nombre de
familia). Esta matriz las documenta 1:1.

## 1. Resumen (11/11 verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| checkAndCreateEtclayer | 0x44874 | 0x1e0 | 227 | paperdoll/capa |
| checkAndCreateHead | 0x43778 | 0x1b8 | 208 | paperdoll/capa |
| checkAndCreateLefthand | 0x44410 | 0x200 | 243 | paperdoll/capa |
| checkAndCreateSetAndAnim | 0x44a9c | 0x294 | 324 | paperdoll/anim |
| checkAndCreateShield | 0x43d94 | 0x200 | 243 | paperdoll/capa |
| checkAndCreateSword | 0x43b78 | 0x1d4 | 222 | paperdoll/capa |
| checkDialogHeadAndEmoticon | 0x4a100 | 0x58c | 367 | dialogo/jt-logica |
| freeObject | 0x47330 | 0x34 | 25 | paperdoll/pool |
| loadMyAnim | 0x59120 | 0x10 | 7 | wrapper |
| loadMySword | 0x59074 | 0x10 | 7 | wrapper |
| loadObject | 0x472a4 | 0x8c | 64 | paperdoll/pool |

## 2. Logica por funcion (contraste 1:1 con pdc)

### Familia checkAndCreate<capa> (patron comun, 6 funciones)

Si el puntero de la capa `tabla_objetos[param_1] == 0` (no creada):

1. `malloc(tamano_struct)` + memset 0; guarda en
   `tabla[param_1]` (tabla global de punteros por capa, 4 B/slot).
2. `FILE_GetResourceData(<literal de ruta, pool>, &buffer)`.
3. Parseo del recurso: byte 0 = formato; si `== 1` el header es
   `u16 cuenta` en +1 y los offsets son relativos (`3 + u16 *
   salto`); sino el formato es por bloques: cada entry es
   `[u8 n][u16 tam][tam bytes...]` y se saltan `n` bloques.
4. Se avanza hasta la entry `tabla_ids[param_1*2]` (id de sprite de
   la capa para esa unidad) saltando las previas.
5. `struct[0] = cuenta_de_frames` (byte); por frame:
   nombre de sprite copiado a la zona de nombres del struct
   (offset y stride por capa, tabla abajo); si formato != 1,
   padding con 0xff hasta el stride.
6. `MC_knlFree(buffer)`.
7. `sprintf(ruta_img, fmt1, id)`; `sprintf(ruta_pal, fmt2, id)`
   (algunas capas eligen entre 2 pares de formatos por umbral del
   id); `img = createChangePaletteImage(ruta_img, ruta_pal,
   tabla_ids[param_1*2 + 1])` (paleta = segundo byte del par);
   `createNewUnitImage(img, ruta_img, struct + 4)`; 
   `clearLocalBitmap(img)`.

Si ya existe (`!= 0`): no hace nada (return). Canario de stack al
final (`__stack_chk_fail`).

Parametros por capa:

| Capa | struct | nombres @ | stride nombre | umbral sprintf | bl |
|---|---|---|---:|---|---|
| Head | 0x148 | +0x94 | 5 | (1 par) | FILE_GetResourceData, MC_knlFree, createChangePaletteImage, createNewUnitImage, clearLocalBitmap |
| Sword | 0x1fc | +0x124 | 3 | (1 par) | idem Head |
| Shield | 0x154 | +0xc4 | 3 | id < 0x21 | idem Head |
| Lefthand | 0x164 | +0xcc | 3 | id < 0xe | idem Head |
| Etclayer | 0x1f0 | +0x11c | 3 | id < 0xe | idem Head |
| SetAndAnim | 0x8b0 | (2 tablas, ver abajo) | — | (sin imagen) | FILE_GetResourceData x2, MC_knlFree x2 |

#### checkAndCreateSetAndAnim @ELF 0x44a9c (324 insns)
Variante SIN creacion de imagen: struct 0x8b0 y DOS recursos:
- Recurso 1 (anim base): igual parseo; `struct[0] = cuenta`;
  nombres/frames en `struct + 2` con **stride 0xb (11)**; si
  formato != 1, padding 0xff hasta 0xb. El indice del recurso es
  `param_1` DIRECTO (loop `i < param_1`, no id de tabla).
- Recurso 2 (anim de arma?): `struct[1] = cuenta`; segunda tabla
  en `struct + 0x388` con **stride 0x42 (66)**; mismo parseo y
  padding 0xff. Indice tambien = param_1 directo.

#### Wrappers (7 insns cada uno, sin canario)
- `loadMyAnim @0x59120`: si `*(short*)(unidad + 4) >= 0` ->
  `checkAndCreateSetAndAnim()`.
- `loadMySword @0x59074`: si `*(char*)(unidad + 10) >= 0` ->
  `checkAndCreateSword()`.
  (Gate 1:1: capa valida = id >= 0; offsets +4 short / +10 byte
  del registro de unidad, coherentes con el save de unidad de
  fase0_delta_mapa_unidades.md.)

#### checkDialogHeadAndEmoticon @ELF 0x4a100 (367 insns)
`(param_1 = idx de actor del dialogo)`. Sin jumptables (todo
if/else, Ghidra ok). Dos fases:

Fase 1 — tipo de cabeza: lee `*(short*)(tabla_ids + param_1*2)`
y lo mapea a un byte de tipo: 0 -> `*global_cabeza` (valor
actual); 0x11 -> 4; 0x12 -> 5; 0x14 -> 6; 0x15 -> 7; 0xf -> 3;
otro -> 0xff.

Fase 2 — comandos de emoticon por NOMBRE de comando (primeros 9
chars del string del dialogo, `strncpy(buf, cmd, 9)` +
`strcmp2`): DOS ramas gemelas segun un modo global (`== 2` y
else), con el mismo esqueleto:
- Comandos "estandar" (5-6 literales strcmp2 por rama, distintos
  por rama): si match -> `contador_global = 10` y codigo de
  emoticon cVar4 = 2/3/4/5/6/8.
- Comando especial (literal propio de cada rama): lee +10 (4
  chars) del string: si coincide con literal "unit" -> 
  `searchUnit(id_del_actor)`; si coincide con otro literal (2
  chars en +0xf y +0x12 del string -> 2 atoi) ->
  `searchUnitByPos(x, y)`; si encontro unidad ->
  `*(u8*)(unidad + 200) = 0xff` (flag de emoticon pendiente) y
  cVar4 = -1.
- Sin match en nada -> cVar4 = -100 y `local_5x = 0x9c` (0x9c =
  156: probablemente frames de espera/ciclo).
- Si `*tipo_cabeza < 0x80` -> `loadDialogHeadImg()` (cabeza
  valida -> cargar imagen de cabeza).
- Si estado 2 y `cVar4 != -1`: re-busca la unidad por literal
  (+10 == "unit" -> searchUnit(id); +10 == otro literal ->
  searchUnitByPos(atoi(+0xf), atoi(+0x12))) y si encuentra ->
  `setEmoticionType(unidad, cVar4)`.
- Si estado NO 2/1 (local_5x == 0x9c): `calculTextImage(str,
  global, 0x2d)` (texto normal del dialogo, 0x2d = 45).
- bl: strcmp2 xN, searchUnit, searchUnitByPos, loadDialogHeadImg,
  setEmoticionType, calculTextImage, atoi (helper).

Nota: `calculTextImage` aparece SOLO en la rama else (modo != 2);
en la rama `== 2` ese tramo va a LAB_0005a63e solo desde el gate
`1 < local_5c - 1U` fallido — es decir, texto via calculTextImage
cuando el estado no es ni 1 ni 2, en ambas ramas.

#### freeObject @ELF 0x47330 (25 insns)
Libera el pool de objetos de mapa: recorre 0x91 (145) slots de
stride 0x10 (16 B, struct con puntero en +4); si `slot+4 != 0` ->
`freeImageGameObject(slot)`; al final `*global = 0` (contador).
bl: freeImageGameObject.

#### loadObject @ELF 0x472a4 (64 insns)
`(flags, recargar)` -> carga los objetos del mapa actual:
- Si `recargar != 0`: pase 1 — por cada slot i de 0x91 (145):
  si `flags[i] == 0` y `pool[i].ptr(+4) != 0` ->
  `freeImageGameObject()` (descarga los no pedidos).
- Pase 2: por cada i de 0x91: si `flags[i] != 0`: si
  `pool[i].ptr == 0` -> `newGameObject(slot, i, flags_base, 0,
  param_4)`; luego `loadImageGameObject(slot)` (carga o recarga).
- Pase 3: memset 0 de 0x1e (30) bytes de una tabla global (flags
  de objetos leidos). bl: freeImageGameObject, newGameObject,
  loadImageGameObject.
- Pool stride 0x10, capacidad 0x91 = 145 slots (coherente con
  freeObject).

## 3. Quirks y decisiones

- **CORRECCION de inventario de sesion**: checkAndCreate* NO son
  wrappers (208-324 insns); los wrappers son loadMyAnim/loadMySword
  (7 insns). fase0_paperdoll_capas.md documenta la FAMILIA por
  patron; esta matriz fija los parametros EXACTOS por capa
  (struct/nombres/stride/umbral) verificados 1:1.
- **Formato de recurso con 2 variantes** (byte 0): formato 1 =
  header u16 + offsets relativos (u16 * salto); formato 2 = bloques
  `[n][tam][datos]` encadenados con padding 0xff. El port debe
  soportar ambos (el binario decide por dato, no por capa).
- **Doble sprintf con umbral por capa** (Shield 0x21, Lefthand/
  Etclayer 0xe): dos pares de formatos de ruta (id bajo vs alto).
  Los literales de formato quedan en el pool — resolver direcciones
  al portar (xref del pool de cada capa).
- **SetAndAnim**: 2 tablas (stride 0xb @+2 y stride 0x42 @+0x388,
  counts en +0/+1), indexadas por param_1 directo, sin imagen.
  0x8b0 = 2224 B = 1 + 1 + (0x388 - 2) + 66*N -> tabla 1 hasta
  0x388 y tabla 2 de stride 66 desde 0x388 (respetar tamaños).
- **checkDialogHeadAndEmoticon**: dos ramas gemelas (modo 2 vs
  resto) con LITERALES DE COMANDO DISTINTOS por rama — los 6
  comandos estandar + 3 literales de busqueda son pares distintos;
  NO unificar sin extraer los literales (strcmp2 con DAT del pool,
  resolver en el port). Flag de emoticon en unidad +200 (0xc8).
  Tipo de cabeza 0xff = invalido (gate < 0x80 para cargar img).
- **Pool de objetos de mapa: 145 slots x 16 B** (0x91/0x10),
  puntero en +4, flags globales de 30 bytes (0x1e) al final.
- **loadMyAnim gate +4 (short) / loadMySword gate +10 (byte)**:
  offsets del registro de unidad; coinciden con el formato de save
  de unidad (u58: offsets 6..0x10 capas) — el +4 es el campo de
  set/anim y +10 la mano derecha... el binario manda: +4 short y
  +10 byte tal cual.
- **Dependencias PORTADAS ya existentes** (no verificar aqui):
  FILE_GetResourceData, MC_knlFree, createChangePaletteImage,
  createNewUnitImage, clearLocalBitmap, freeImageGameObject,
  newGameObject, loadImageGameObject, strcmp2, searchUnit,
  searchUnitByPos, loadDialogHeadImg, setEmoticionType,
  calculTextImage.

## 4. Comando de verificacion

```
python3 tools/fase0_verify.py checkAndCreateEtclayer \
  checkAndCreateHead checkAndCreateLefthand \
  checkAndCreateSetAndAnim checkAndCreateShield \
  checkAndCreateSword checkDialogHeadAndEmoticon freeObject \
  loadMyAnim loadMySword loadObject
```

Exit 0, 11/11 OK (ejecutado 2026-12-13; salida completa en
/tmp/fase0_delta_paperdoll.txt).
