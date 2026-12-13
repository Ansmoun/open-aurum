# Fase 0 — Matriz UNIDADES/PROGRESION (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**UNIDADES/PROGRESION** (117 funciones, 82 PORTADAS / 35 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_mapa_movimiento.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <35 nombres>` (35/35 OK),
  contraste 1:1 con `extracted/pdc/*.c`.
- NOTA rotulacion: SUBSISTEMAS.md lista `setHeroStartPos` en 0x58de8; el
  INDEX/binario la resuelve a **ELF 0x58db4** (0x58de8 es `setUnitDirection`
  PORTADA). Gana el binario.

## 1. Resumen (35/35 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| checkAndRemoveWarUnitToTarget | 0x47088 | 0x38 | 27 | logica/pool |
| checkExperienceNotRegist | 0x1d34c | 0x4 | 2 | stub |
| clearUnitPosition | 0x23624 | 0x48 | 36 | logica/mapa |
| closeUnitBetweenO | 0x47b22 | 0x30 | 24 | pura |
| closeUnitBetweenUP | 0x47cd0 | 0x2c | 22 | pura |
| destroyMonster | 0x49338 | 0x38 | 26 | logica/pool |
| drawAlphaUnit | 0x5ca54 | 0x4c | 37 | draw |
| drawDropItem | 0x4eb48 | 0x284 | 271 | draw |
| drawHeroInfo | 0x3b07c | 0x54c | 406 | draw |
| drawStatUpgrade | 0x30990 | 0x320 | 319 | draw |
| drawUnitHalo | 0x46eb8 | 0x84 | 63 | draw |
| getAutoLootState | 0x4ee08 | 0x10 | 8 | getter |
| getDropItem | 0x4e7f8 | 0x1b8 | 169 | logica/loot |
| getRegistExperience | 0x1d33c | 0x10 | 8 | getter |
| goBackTownHero | 0x55e24 | 0x15c | 149 | logica |
| handleLootDropItem | 0x4e9b0 | 0x68 | 49 | logica/loot |
| handleRemoveDropItem | 0x4ee18 | 0xac | 81 | logica/loot |
| initDropItem | 0x4eddc | 0x2c | 21 | logica/loot |
| initUnitUseSummon | 0x56964 | 0x1e | 14 | logica/pool |
| removeUnitFromGroup | 0x47d78 | 0x68 | 49 | logica/pool |
| resetJoyPad4iPad | 0x4fa8c | 0xd0 | 102 | input |
| resetJoyPadTouchdata4iPad | 0x4fb5c | 0x108 | 100 | input |
| resetLCDInfo | 0x691c4 | 0x4 | 2 | stub |
| resetOurUnitStat | 0x5ad1a | 0x192 | 192 | logica/stats |
| returnUnitToPool | 0x46d64 | 0x5c | 34 | logica/pool |
| searchUnit | 0x491e4 | 0x3c | 30 | busqueda |
| searchUnitByPos | 0x49220 | 0x4c | 36 | busqueda |
| setRegistExperience | 0x1d32c | 0x10 | 8 | setter |
| setHeroStartPos | 0x58db4 | 0x34 | 26 | logica |
| spawnMyUnit | 0x5b898 | 0x1fc | 229 | logica/summon |
| statUpgradeTouch | 0x30cb0 | 0x1e0 | 213 | input |
| updateChaseEnemyPos | 0x570b0 | 0xc0 | 91 | logica/IA |
| updateEnemyParty | 0x54710 | 0xf8 | 115 | logica/IA |
| updateMovingToEnemyPos | 0x56f28 | 0x60 | 46 | logica/IA |
| updateUnitMovingForward | 0x56f88 | 0xec | 109 | logica/IA |

## 2. ASM + logica por funcion

### Experiencia registrada (trio global)

#### set/getRegistExperience, checkExperienceNotRegist @ELF 0x1d32c/0x1d33c/0x1d34c
- set/get = accessor de 1 byte global. `checkExperienceNotRegist` =
  `return 0` **STUB en el propio binario** (registro de experiencia
  deshabilitado; el juego original nunca la activa).

#### resetLCDInfo @ELF 0x691c4
- `return 1` **STUB en el binario** (2 instrucciones). Marcar tal cual.

### Loot / drops (pool stride 0x54)

#### initDropItem @ELF 0x4eddc (21 insns)
- Pool de N slots (N = const global / 0x54) en un buffer global: cada slot
  empieza `id = 0xffff` (u16 en +0) y `particle idx = -1` (i32 en +0x1c);
  `setAutoLootState(0)`.

#### getAutoLootState @ELF 0x4ee08 (8 insns)
- Getter de 1 byte global (setter ya PORTADA en inventory.c).

#### handleLootPickup (handleLootDropItem) @ELF 0x4e9b0 (49 insns)
- Recorre el pool (stride 0x54): `withinRange(x, y, slot.x, slot.y) < 0x385`
  (distancia cuadrada < 901) y `getDropItem(slot, 0)` → marca recogido; si
  flag global `> 0x7f`, `play(0x1e, 0)`. Retorna "hubo loot".

#### handleRemoveDropItem @ELF 0x4ee18 (81 insns)
- Si flag de tick global activo (1 frame): lo consume (0) y recorre pool:
  slot con id != 0xffff → `counter (+0x18) -= 1`, marca flag=1.
  - AutoLoot ON y `counter % 0x14 == 0` (cada 20 ticks): `getDropItem(slot, 1)`
    + `createParticleObject(id, y-0x12, 1, 1, 0)`.
  - `counter < 0`: expira → `id = 0xffff`; si particle >= 0:
    `freeParticleObjectUsingIndex` + `part = -1, -1`.

#### getDropItem @ELF 0x4e7f8 (169 insns)
- Dispatch por `slot.id`:
  - `-1`/NULL → no-op.
  - `-2` = oro: si `*(short*)(heroe*0x24 + K) == 1` suma a contador gema;
    si no, suma al dinero y `settingDisplayTxt(sprintf("%d %s"))` con
    `getLocalizedString`.
  - `id == CONST` (gema): si `*gems <= max`: `setSimpleInfo(msg)`, `*gems += 1`,
    `saveGemData()`.
  - resto = item: `putItemToInven(id, 1, tier, ...)`;
    - ret 3 (nivel insuficiente) y ret 4 (inventario lleno): mensajes rojos
      (con gate `counter % 0xdc == 0` si param_2, para no spamear).
    - ok: `settingDisplayTxt(nombre, getItemStrColor(tier))`; si es arma
      (`getWeaponItemType != -1`): `setItemLevel` + `strncpy(nombre, 0x32)`
      en el registro del arma (stride 0x6a, offset +0x2a).
- Al final: `slot.id = -1`, retorna 1; libera particle ligada si >= 0.

### Pool de unidades (stride 0x1e0, 40 slots)

#### searchUnit @ELF 0x491e4 (30 insns)
- Busca por `id` (u16 en +2 del slot): `(v < 0xf) → 0` (ids < 15 colapsan a 0);
  comparacion contra param_1; retorna `base + i*0x1e0` o 0 (max 0x28 slots).

#### searchUnitByPos @ELF 0x49220 (36 insns)
- Busca por `cPtO(slot->0x92) == x && cPtO(slot->0x94) == y`; mismo pool
  0x1e0 x 0x28; retorna ptr o 0.

#### returnUnitToPool @ELF 0x46d64 (34 insns)
- `freeMy{Head,Body,Helmet,Sword,Shield,Armor,Righthand,Lefthand,Boots,
  Etclayer,Anim}` (familia u44) + `clearMyField` (u47) + reset de un global
  u32 a 0. Es la contraparte EXACTA de getUnitFromPool (PORTADA).

#### destroyMonster @ELF 0x49338 (26 insns)
- Recorre array de ptrs en `global+0xa4` hasta `count-1`:
  `setUnitStatus(u, 4)` (estado 4 = muerto).

#### removeUnitFromGroup @ELF 0x47d78 (49 insns)
- Grupos indexados por `param_1` (count de `*(char*)(K + param_1)`), slots
  de 4 bytes, 0x28 por grupo. Si `param_3`: `returnUnitToPool(slot)`;
  desplaza los ptrs siguientes una posicion a la izquierda; `count--`.

#### checkAndRemoveWarUnitToTarget @ELF 0x47088 (27 insns)
- `for i < *(char*)(global+1)`: `returnUnitToPool(ptrs[i])` (array en
  `global+0xa0`); luego `count = 0`. Limpieza del grupo "war".

#### initUnitUseSummon @ELF 0x56964 (14 insns)
- 6x `initBuffStruct(u + i*0xc + 0x160)` — 6 slots de buff de 0xc bytes en
  +0x160. Depende de initBuffStruct (BUFFS, lane ALFA): dejar referenciada.

### Geometria unidad (variantes de closeUnitBetween ya PORTADA)

#### closeUnitBetweenO @ELF 0x47b22 (24 insns)
- `dx = u->0x92 - x; dy = u->0x94 - y; dist2 = dx*dx + dy*dy;`
  `return dist2 <= r*r` (con la aritmetica de signo_thumb; resultado 0/1).

#### closeUnitBetweenUP @ELF 0x47cd0 (22 insns)
- Igual pero `param_4` ya es dist2 precalculada (comparacion u32 directa).

### Posiciones / inicio

#### clearUnitPosition @ELF 0x23624 (36 insns)
- 2 pasadas identicas sobre la rejilla del mapa: `fila (stride 0x33) x
  columnas` (limites = 2 campos del struct), poniendo `0xff` en cada byte.
- Rejilla de ocupacion de unidades: 0xff = vacio. Doble pasada redundante
  en el binario (port: 1 pasada, documentado).

#### setHeroStartPos @ELF 0x58db4 (26 insns)
- `heroe->0x92 = 0x120; heroe->0x94 = 0x1c2; heroe->0x97 = 4; *(u16*)K = 1`.
- Spawn inicial del heroe (direccion 4).

#### goBackTownHero @ELF 0x55e24 (149 insns)
- Vuelta al pueblo: apaga flag cash-dungeon (`getCashDungeonPlayStruct`=0),
  `endEvenPlayTime`, heroe a tile (0x1b, 0x23) (`cOtP`), `setUnitStatus(0)`,
  hp/mp actuales = maximos (0x1c=0x20, 0x24=0x28).
- Segun tipo de mapa actual (tabla `tipo[i]*0x24`): tipo 5/2/6 → limpia
  quest UI (`removeQuestReceiveData`, u16s a 0 / 0xa5) y si tipo 6
  `checkDefenseMode()`; si no, PENALIZACION: `resetMyMoney(*K/5, 1)` y
  `exp -= exp/10` (division por 0xfffffff6 = -10).
- Compagnones: copia alpha (0xc9) y alpha val (0xcc) del heroe + status 0.
- Cierra: `setGamePlayStatus(2)`, `setGameStatusGamePlaying(0)`,
  `play(0x1b, 0)`, flag de transicion = 1.

### IA de movimiento (familia update*Pos, enlaza con u47)

#### updateMovingToEnemyPos @ELF 0x56f28 (46 insns)
- Unidad objetivo = `pool[param_1->8]` (stride 0x1e0); `paso = 100` si es
  heroe (`isHeroUnit`), si no velocidad global.
- Si `counter(0x28) - param_2 < 1`: paso efectivo = 1 y busca
  `searchCloseTargetInsideRange(unidad, x, y)`: si halla, copia
  target->0x92/0x94 a `0x20/0x24` del efecto de movimiento. Retorna (paso,
  unidad).

#### updateChaseEnemyPos @ELF 0x570b0 (91 insns)
- Igual seleccion de unidad y rango (100 o global); si hay target:
  `getTargetDirection(x, y, t->0x92, t->0x94)` y avanza
  `x += paso * tabla[dir*2]` con direccion PAR → paso normal, IMPAR →
  `paso*0x46/100` (diagonal al 70%, mismo factor de u44/u47). Al final
  `deleteMovingEffectObject(param_1)`.

#### updateUnitMovingForward @ELF 0x56f88 (109 insns)
- Mueve la unidad del pool apuntada por `param_1->8`: nueva pos = tile +
  `param_3 * tabla[0xc*2]` (tabla dx/dy compartida de u47); si
  `checkPositionMoveO(..., 0)` ok → `removeUnitPosition` + escribe tile +
  `setUnitMapObjPosition(..., 0)` + copia a `0x20/0x24`. Si no cabe, no
  mueve (sin rebote).

#### updateEnemyParty @ELF 0x54710 (115 insns)
- Gate: si `*(char*)K1 == 0` o `*K2 == tipo` retorna (pausa global / filtro).
- `updateUnitActionCount(u)`; switch por `u->0x12` (tipo):
  - `6` → `updateBossUnit(u)`.
  - `< 6` o `> 10` → `updateSkillBuff(u)` (BUFFS, lane ALFA) +
    `updateEnemyUnitCommon(u)` (PORTADA).
  - status `0x96 == 4` (muriendo): si `0xac == 1` →
    `setDamagePrint(9, x, y, 8)`; si `0xac > 5`: si tipo `0x0a` y
    `closeUnitBetween(u, target) <= u->0x14` → `normalHitUnit`;
    luego `deleteUnit(1, tipo)` (explosion al morir).
  - status `0x96 == 5` y `0xac < 4`: si `0xac == 3 && 0xc9 == 4` →
    `0xc9 = 0` (flash de spawn).
  - resto → `setUnitStatus(u, 0)`.

### Stats / summon

#### resetOurUnitStat @ELF 0x5ad1a (192 insns, case_uqi decodificable al port)
- Si `u->0xa6 != 0` solo clampa hp/mp al max. Si no, reset completo:
  `0xda/0xdb = 0`, hp=mp=10, atk/def=1 x4, u32s 0x44..0x60 = 0, u16s a
  0/1 (0x70=1, 0x78/0x7a/0x7c=1), `0x90 = param_2`.
- `switch (u->0x82)` (clase): case 1 → `0x68 = 300` (y param_2 a STR);
  case 2 → `0x6a = 300` (param_2 a AGI... campos 0x48/0x4c/0x44/0x50
  reciben reparto); case 3 → `0x66 = 300`; case 4 → `0x64(+100 dec) = 300`;
  default → todo a 0. Mapea STR/AGI/VIT/ENE.
- Formulas (param_2 = nivel):
  - `hp = (p*0x1b/10 + p*3 - p/10) + 10`; hp max (0x20) y actual (0x1c).
  - `mp = p` (0x28/0x24).
  - `atk = ((p+2)*(p*0x19+0x32)/10 + 100) / (p*3/0x28 + 5)
           + ((p+2)*(p*0x12+0x24)/10 + 100)/0x28` (0x40/0x38).
  - `def = atk - p - 3` (0x3c/0x34).
  - `0x70=0, 0x78=0x50, 0x7c=5, 0x7e=100`; `0x48/0x4c/0x44/0x50` =
    ratio * reparto de la clase.

#### spawnMyUnit @ELF 0x5b898 (229 insns)
- Summon del heroe via blade data: `cost = getBladeDataValue(id, 8)`,
  `count = getBladeDataValue(id, 1)`, `hp = getBladeDataValue(id, 9)`,
  `tipo = *(short*)(K + id*10 + 2)`.
- Si `cost <= heroe->0x24` (dinero) y count >= 1: elimina las unidades
  previas del grupo (setDamagePrint(8) + deleteUnit(0)), resta cost; por
  cada count: `addNewUnit(tipo, 0)` → `resetOurUnitStat(u, hp)` →
  `dropUnit(K, cPtO(heroe->0x92), cPtO(heroe->0x94), ..., 0)` →
  `setUnitStatus(0)` → `createParticleObject(x, y, 1, 0, 0)`; stats extra
  de blade data (getBladeDataValue(id, 5) a 0x20/0x1c...).

### Draw de unidades/paneles

#### drawAlphaUnit @ELF 0x5ca54 (37 insns)
- `u->0xc9 = 3` (modo alpha), `u->0xcc = 100` (valor), `drawUnit(u, x -
  scroll_x, y - scroll_y, -1)`, `u->0xc9 = 0`. Scroll = 2 u16 de global.

#### drawUnitHalo @ELF 0x46eb8 (63 insns)
- Halo bajo la unidad: si `u->id2 - 0x53 < 0x16` (22 tipos), tabla s8 de
  indice de halo; si != -1: pulso de alpha con
  `(frame + *global) % 0x14`: `r < 10 ? r*10 + 100 : 300 - r*10` (100..290);
  `GRP_SetAlpha` + `GRP_DrawImageEX(halos[idx+6], x, y, 4)`.

#### drawHeroInfo @ELF 0x3b07c (406 insns)
- bl: SOLO `GRP_SetColor` + `GL_DrawString`. Panel de info del heroe en
  pantalla de juego: loop de lineas de texto (nombre/nivel/hp/mp) con
  colores fijos. Portable 1:1 con la familia de texto ya portada.

#### drawStatUpgrade @ELF 0x30990 (319 insns)
- bl: drawGameUIBox, GRP_SetColor, GL_DrawString, GRP_SetScale,
  GRP_DrawImageEX, GRP_DrawSubImageEX, GRP_DrawImage. Pantalla de reparto
  de puntos de stat: caja UI + iconos escalados + textos. Todo del
  repertorio ya portado.

#### drawDropItem @ELF 0x4eb48 (271 insns)
- bl: getLocalizedString, getImageStringLength, GRP_DrawImage,
  GRP_DrawSubImage, withinRange, GRP_SetColor, GRP_SetAlpha, GRP_FillBox,
  getItemStrColor, GL_DrawString. Icono del item en el suelo + nombre con
  color de tier + barra de timer (FillBox) + texto localizado para oro;
  `withinRange` para culling fuera de pantalla.

### Input / joypad iPad

#### resetJoyPad4iPad @ELF 0x4fa8c (102 insns)
- Gate `isPad()`. Layout del joypad: tamano base 0x50; posiciones relativas
  a pantalla (`W-0x3c`, `H-0x2d`, `W-0xe6`, `W-0xa8`, `H-0x32`, `W-0x93`,
  `H-0x69`, `H-0x50`, `W-0x32`, `H-0x93`, `W-0x69`, `H-0xd4`, `H-0xa8`),
  flags de visibilidad (1) y `loadJoypadFromFile()`.
- Mismo struct de joypad que el ya portado (u40 gamePlayingPressTouch).

#### resetJoyPadTouchdata4iPad @ELF 0x4fb5c (100 insns)
- Para 6 sprites del atlas de joypad (offsets 0x11c, 0x78, 0x50, 0x80 x5):
  `calcScaledSize(GL_GetImageWidth/Height(img), escala_del_slot)` y guarda
  los 12 resultados (w,h) en el struct de touchdata (stride de escalas
  0x8/0x14/0x20/0x2c/0x38/0x44/0x50/0x5c).

### Pantalla de subida de stats (input)

#### statUpgradeTouch @ELF 0x30cb0 (213 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, resetMyStat,
  setPopupType, play. Zonas de toque para +STR/+AGI/+VIT/+ENE
  (`resetMyStat`), cierre con setPopupType y sonido. Patron touch estandar.

## 3. Quirks y decisiones de port

1. **2 stubs REALES del binario**: `checkExperienceNotRegist` (return 0) y
   `resetLCDInfo` (return 1). Port: reproducir el stub tal cual (no es
   sustitucion, es el comportamiento original).
2. **setHeroStartPos @0x58db4** (SUBSISTEMAS errata 0x58de8). Anotado;
   binario gana.
3. **Pool de unidades**: 40 slots x 0x1e0; id u16 en +2; ids < 0xf colapsan
   a 0 en searchUnit (quirk a respetar). Rejilla de ocupacion stride 0x33
   (51) compartida con checkGatePos (u47).
4. **Pool de drops**: stride 0x54; id u16 +0 (0xffff vacio), counter i32
   +0x18, particle i32 +0x1c; expiracion = counter < 0; autoLoot cada
   20 ticks (0x14) con particula.
5. **Factor 0x46/100 (70%)**: aparece otra vez (updateChaseEnemyPos diagonal,
   u44 mano derecha, u47 tabla de pasos). Constante central del motor.
6. **Dependencias lane ALFA**: `initBuffStruct`/`updateSkillBuff` (BUFFS) y
   `updateBossUnit` (BOSS) son referenciadas por initUnitUseSummon /
   updateEnemyParty. Verificadas como bl; su port NO se hace aqui.
7. **resetOurUnitStat**: switch case_uqi decodificable al port con la
   tecnica de u42/u43 si hace falta (4 casos + default, tabla corta).
8. **goBackTownHero**: penalizacion exacta al morir/salir sin quest:
   dinero `/5` y exp `-10%` (division por -10); tipos de mapa 5/2/6
   (quest/defensa) NO penalizan.
9. Cobertura Fase 0 BRAVO tras esta unidad: **318 funciones** (283 + 35).

## 4. Verificacion

```
$ python3 tools/fase0_verify.py checkAndRemoveWarUnitToTarget \
    checkExperienceNotRegist clearUnitPosition closeUnitBetweenO \
    closeUnitBetweenUP destroyMonster drawAlphaUnit drawDropItem \
    drawHeroInfo drawStatUpgrade drawUnitHalo getAutoLootState \
    getDropItem getRegistExperience goBackTownHero handleLootDropItem \
    handleRemoveDropItem initDropItem initUnitUseSummon \
    removeUnitFromGroup resetJoyPad4iPad resetJoyPadTouchdata4iPad \
    resetLCDInfo resetOurUnitStat returnUnitToPool searchUnit \
    searchUnitByPos setRegistExperience setHeroStartPos spawnMyUnit \
    statUpgradeTouch updateChaseEnemyPos updateEnemyParty \
    updateMovingToEnemyPos updateUnitMovingForward      # 35/35 OK
```
