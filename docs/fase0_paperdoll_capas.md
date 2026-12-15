# Fase 0 — Matriz PAPERDOLL/OBJETOS ESCENA — capas del heroe (51 funciones)

Fase 0 (metodologia del admin 2026-12-12), subsistema **PAPERDOLL**
(87 funciones, 22 PORTADAS / 65 FALTANTE) — unidad 1 de 2: familia de
capas/costume (51 funciones). La unidad 2 (efectos/particulas/objetos,
14 funciones) va en `docs/fase0_paperdoll_efectos.md`. Carril B2 (BRAVO).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py` (51/51 OK), contraste
  1:1 con `extracted/pdc/*.c`.

## 1. Arquitectura de la familia (patron unico, 9 capas)

El paperdoll es un sistema de 9 capas con pool de texturas por capa y
offset fijo en el struct del heroe. Para cada capa L existe:

- `change<L>(u, v)`: `if (u->off < 0x80) freeMy<L>(u); u->off = v;
  if (v >= 0) loadMy<L>(u);` (offset de capa: sword/shield/body/anim
  `0x8`-`0xa`?, armor `0xc`, head `0xe`?, helmet `0x10`?, boots `0xf`,
  righthand/lefthand/etclayer el resto). Identico al verificado en
  boots (u41, offset 0xf).
- `loadMy<L>(u)`: wrapper 7 insns -> `checkAndCreate<L>(layer_id)`.
- `freeMy<L>(u)`: refcount por igualdad de skin (misma tecnica que
  freeMyBoots u41: busca en tabla de 40 entradas stride 0x1e0 otra
  unidad con misma capa; si nadie la comparte ->
  `checkAndFree<L>()`), y pone `u->off = -1`.
- `checkAndCreate<L>(idx)`: parser de resource 1:1 (mismo fingerprint
  que checkAndCreateBoots u41): `malloc(0x1f0)` + memset;
  `FILE_GetResourceData`; formatos v0/v1; copia nombres a
  `0x11c + i*3`; `createChangePaletteImage/createNewUnitImage`;
  `clearLocalBitmap`. Tamanos 206-243 insns.
- `checkAndFree<L>(idx)`: libera hasta 70 texturas (0x46) +
  `MC_knlFree` + slot 0 (34 insns). Excepcion: `checkAndFreeSetAndAnim`
  solo `MC_knlFree` (15 insns, sin texturas).

| Capa | change | loadMy | freeMy | checkAndCreate | checkAndFree |
|---|---|---|---|---|---|
| Sword | 0x59824 | 0x59074 | 0x59030 | 0x43b78 | 0x43d4c |
| Shield | 0x597c4 | 0x590c8 | 0x59084 | 0x43d94 | 0x43f94 |
| Body | 0x597e4 | 0x59020 | 0x58fd8 | 0x43978 | 0x43b30 |
| Anim | 0x59804 | 0x59120 | 0x590d8 | (SetAndAnim) | (SetAndAnim 0x44d30) |
| Armor | 0x59884 | 0x59130 | 0x59140 | 0x43fdc | 0x441ac |
| Head | 0x59864 | 0x58f70 | 0x58f80 | (usa Helmet 0x4357c) | 0x43930 |
| Helmet | 0x59844 | 0x58f70 | 0x58f28 | 0x4357c | 0x43730 |
| Boots | (u41 0x598de) | (u41) | 0x5923c | (u41 0x44658) | (u41 0x4482c) |
| Righthand | 0x598a2 | 0x59184 | 0x59194 | 0x441f4 | 0x443c8 |
| Lefthand | 0x598c0 | 0x591d8 | 0x591e8 | 0x44410 | 0x44610 |
| Etclayer | 0x598fc | 0x59280 | 0x59780 | 0x44874 | 0x44a54 |

(Head comparte load con Helmet: `loadMyHead` y `loadMyHelmet` apuntan
al mismo `checkAndCreateHelmet` — verificado.)

## 2. Funciones no triviales

#### setHeroCharSetNumber @ELF 0x46cf4 (0x70 B, 55 insns)
- bl: getBodyCostumeImgIdx
- Logica (pdc 0x56cf4): para 15 heroes (loop 0xf): lee char id ->
  `id * 0x16` en tabla de sets; `set = tabla[...]` (short);
  `img_idx = getBodyCostumeImgIdx(short(set*0x14+4), byte(set+6))`;
  guarda `set`, `img_idx` (psVar3[2]) y un byte del entry
  (`*(char*)(img*0x14+2)`) en struct de render de 4 shorts por heroe.
  Tablas: stride 0x16 (22) de sets y 0x14 (20) de body entries.

#### getBodyCostumeImgIdx @ELF 0x5993c (0x40 B, 29 insns)
- bl: ninguno
- Logica (pdc 0x6993c): busqueda lineal en tabla de 172 entradas
  (0x2b0/4) de pares `(short, short)`; retorna indice; si no esta ->
  default `DAT_00069978`. Pura salvo tabla global.

#### getCostumeImgNo @ELF 0x5991c (0x20 B, 15 insns)
- Logica (pdc 0x6991c): `v < 0 ? 0 : tabla[v * 0x1a + 4]` (char).
  Tabla de costumes stride 0x1a (26).

#### getBootsCostumeImgNo @ELF 0x5999c y gemelas
(0x10 B, 8 insns: getRighthandCostumeImgNo 0x5997c,
getLefthandCostumeImgNo 0x5998c, getEtclayerCostumeImgNo 0x599ac)
- Logica: `if (v > 0xe) v = v - 0x25;` (los ids > 14 son costumes que
  mapean a slot base restando 0x25) y retorno como char. Cuatro gemelas
  exactas. Puras (golden).

#### getMultiObjectCount @ELF 0x56a28 (0x2c B, 22 insns)
- bl: ninguno
- Logica (pdc 0x66a28): busca `id` en tabla de 4 pares `(short,short)`
  (stride 8); retorna count; default 1. Pura.

#### showHideObject @ELF 0x45e28 (0xe8 B, 110 insns)
- bl: ninguno
- Logica (pdc 0x55e28): visibilidad por capa/entry: recorre capas
  (stride 0x66) y entries por capa; con `param_3 == 0` BUSCA el par
  `(layer, entry)` en lista de excepciones (max 4) y escribe el valor
  de visibilidad `param_2` en `obj + off`; con `param_3 != 0` hace lo
  inverso (des-oculta y libera el slot de la lista poniendo -1).
  Sistema de excepciones de render con 4 slots.

#### updateRighthandRotationMovingPos @ELF 0x56e34 (0x80 B, 61 insns)
- bl: getRotateDirection
- Logica (pdc 0x66e34): posicion de la mano derecha al rotar/mover:
  tabla de factores por frame (`(x-0x14) < 0x17` -> signed char de
  tabla); division/modulo del delta Y; ajuste por tipo de capa
  (`armor < 0x80` flag) con `param_3 * 0x46 / 100` (70%). Geometria de
  swing del arma — portar contra ASM.

## 3. Quirks y decisiones para el port

1. Patrón de capas 100% uniforme: en port, generar las 9 capas desde
   una tabla (layer_id, offset, tabla, stride) en vez de 9x5 funciones
   copiadas — PERO mantener offsets/behaviors 1:1.
2. Refcount de texturas por igualdad de skin (freeMy*), no contador:
   buscar gemela con misma capa antes de liberar.
3. checkAndCreate*: parser de resource v0/v1 compartido con boots —
   un solo parser parametrizado en port.
4. setHeroCharSetNumber: tablas de sets (stride 0x16) y body entries
   (stride 0x14) — extraer del ELF al port.
5. showHideObject: lista de excepciones de 4 slots — estado global.
