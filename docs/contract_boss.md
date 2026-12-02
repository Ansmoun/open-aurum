# Contrato: subsistema BOSS (datos por fase, patrones y animaciones de skill)

Estado: **VERIFICADO y PORTADO** (Sesion 5e noche). Golden:
`tests/bossanim_test.py` — 25.640 checks C vs referencia Python independiente,
0 fallas. Fuente de las tablas: `port/src/bossanim_tables.h` (generado por
`tools/bossdump.py`). El bucle de AI (`updateBossUnit`) tambien esta portado:
`port/src/boss.{h,c}`, golden `tests/boss_test.py` (217.352 checks, 0 fallas).

Convencion de direcciones: el pseudocodigo de `extracted/pdc/` (Ghidra) usa
image base 0x10000 -> **direccion ELF = direccion Ghidra - 0x10000**. Este doc
cita direcciones ELF.

## 1. Identificacion de un boss

- `unit->id` (i16 @+2) en `0x6f..0x74` (111..116): 6 bosses.
  Guard literal en `getBossDataValue` @0x5becc y en las dos funciones de anim
  (dispatch `__gnu_thumb1_case_uqi`, jumptables verificados byte a byte).
- `unit[0x98]` = **anim-set / skill-set actual** (lo escribe `useBossSkill`
  @0x5cd00 para bosses; para heroes es el indice de heroe < 0x3f).

## 2. Fases por HP — `setBossDifficultiy` @0x5c078

```
fase = 2 si hp <= hp_max*3/10; 1 si hp <= hp_max*7/10; si no 0
```
- `hp` = i32 @+0x1c, `hp_max` = i32 @+0x20 del unit.
- Se guarda en el global **byte @0x1109cc** (slot GOT 0x79c80) por el setter
  inline @0x5bf3c.
- Escribe `5` (INCONDICIONAL, `str r2,#5` @0x5c0b0) en el global i32
  **@0x11c470** (slot 0x79ca0) = **timer universal** de la AI de boss
  (retardo tras el cambio de fase; lo consumen los casos 1/3/0xb/0xd/0xe
  de `updateBossUnit` y lo escribe `useBossSkill` con la duracion).

## 3. Fila de datos por fase — `getBossDataValue` @0x5becc

```
boss_data_value(boss, idx) = (s8) bossDataTable[boss-0x6f][fase*19 + idx]
```
Direcciones ELF de `bossDataTable` (slots .data.rel.ro, todos R_ARM_RELATIVE):
| boss | tabla   |
|------|---------|
| 0x6f | 0xd9075 |
| 0x70 | 0xd90e7 |
| 0x71 | 0xd9120 |
| 0x72 | 0xd90ae |
| 0x73 | 0xd903c |
| 0x74 | 0xd9003 |

Layout de la fila de 19 B (verificado con los usos citados):
| idx | uso |
|-----|-----|
| 0 | -> `unit[0x83]` al terminar el skill (`setBossNextPattern` @0x5cb88, `updateBossUnit` caso 0xe) |
| 1 | -> `unit[0x83]` al lanzar el skill (`useBossSkill` @0x5cd00) |
| 2 | -> global duracion @0x11c440 (`setBossNextPattern`) |
| 3 | -> timer al llegar al target (caso 3 de `updateBossUnit`) |
| 4 | -> timer del tinte post-skill (caso 0xd; `unit[0xc9]=5`, `unit[0xcc]=color`) |
| 5 | flag: patron de MOVIMIENTO aleatorio (1 = si) |
| 6 | flag: patron de ATAQUE aleatorio (1 = si) |
| 7,10,13,16 | skill-set id del patron de ataque 0..3 (`useBossSkill`) |
| 8,11,14,17 | ready-set id del patron 0..3 |
| 9,12,15,18 | motion-set id del patron 0..3 |

Contenido real (fase 0): p.ej. boss 0x74 `[10,0,1,30,50,0,0, 43,2,2, 41,0,0,
41,0,0, 43,2,2]`.

## 4. Maquina de patrones — `setBossNextPattern` @0x5cb88

Dos contadores globales (i32): **movimiento @0x11c44c** y **ataque
@0x11c444**:

1. `setBossDifficultiy()` (recalcula fase).
2. Avance del contador de movimiento: si `data[fase*19+5]==1` ->
   `getRandom(4)`; si no -> `0..3` ciclico (`(cur==3)?0:cur+1`).
3. Bucle: avanza el contador de ataque igual (flag idx 6); toma
   `skill = data[fase*19 + atk*3 + 7]`; repite mientras `skill < 0`
   (patrones sin skill se saltan).
4. `unit[0x83] = data[idx0]`; si `> 0` -> `setBossTargetArea`.
5. Contador de repeticiones **@0x11c440** (slot 0x79d08) = `data[idx2]`
   (lo consume el caso 0xb para repetir el skill; NO es el timer).

**El contador de ataque @0x11c444 es el mismo global que leen las funciones
de anim** (§5): el patron de ataque elegido determina que anim-set se usa.

## 5. Animaciones de skill de boss

`getBossSkillMotionAnimNumber` @0x5c184 (y Ready @0x5c0bc, identico con idx 8
y strides de ready):

```
row  = boss_data[boss][fase*19 + atk_pattern*3 + 9 (motion) | +8 (ready)]
cnt  = (s8) cntT[row]                       // cntT por boss, 3 entradas
q, r = divmod(frame, cnt)                   // frame = unit[0xac]
anim = (s8) animT[stride*q + r]             // boss 0x71: stride = 4*q
```
- `frame` es `unit[0xac]` (contador de frames del estado, ver
  `getSetNameDefineIdx` @0x6c258 casos 0x0b/0x0c).
- `-1` si el boss id es invalido; `cnt <= 0` seria division por cero en el
  original (el port devuelve -1, desviacion documentada); bytes negativos en
  la tabla = -1 (sin anim).
- Lecturas fuera del volcado de 0x200 B de `animT` (estados inalcanzables en
  el juego real: frame > duracion del skill): -1 en port y referencia.

Strides y tablas (direcciones ELF; volcadas en `bossanim_tables.h`):

| boss | motion animT | motion cntT | stride | ready animT | ready cntT | stride |
|------|-------------|-------------|--------|-------------|-----------|--------|
| 0x6f | 0xd8eaa | 0xd8ea7 | 10 | 0xd8f07 | 0xd8f04 | 20 |
| 0x70 | 0xd8f88 | 0xd8f85 | 10 | 0xd8fa9 | 0xd8fa6 | 20 |
| 0x71 | 0xd8fe8 | 0xd8fe5 | 4*q | 0xd8ff7 | 0xd8ff4 | 4*q |
| 0x72 | 0xd8f46 | 0xd8f43 | 10 | 0xd8f67 | 0xd8f64 | 10 |
| 0x73 | 0xd8e3e | 0xd8e3b | 14 | 0xd8e6b | 0xd8e68 | 20 |
| 0x74 | 0xd8da2 | 0xd8d9f | 30 | 0xd8dff | 0xd8dfc | 20 |

Consumo del resultado (`getSetNameDefineIdx` @0x6c258):
- estado 0x0b (SKILL): `record = setNameDefine[unit[+4]][ (param_2+8)*0x42 + anim + 0x388 ]`
- estado 0x0c (READY): `record = ... [ (param_2+0x10)*0x42 + anim + 0x388 ]`

Es decir: el anim number indexa *dentro* del bloque 0x42 del setNameDefine
(bloques 8+ = motion de boss, 16+ = ready/motion de heroe), igual que los
bloques 0-3 idle / 4-7 walk / 8-11 attack / 12-15 muerte ya verificados.

## 6. Skill-set: duraciones — `useBossSkill` @0x5cd00

```
skill = boss_data_value(unit, atk_pattern*3 + 7)
unit[0x98] = skill
si skill == 0x78 (120): spawnBossMonster(); duracion = 10
si no: setUnitDirection(unit,0); makeSkillEffect(unit);
       duracion = (i16) skillDescTable[skill][0]
global timer @0x11c470 = duracion;  unit[0x83] = data[idx1]
```
- `skillDescTable` @ELF **0xd9a66** (slot 0x79bf8): entradas de 0x12=18 B,
  campo 0 = i16 duracion; ids 0..0x78 (0x78 = caso especial).

## 7. Bucle de AI — `updateBossUnit` @0x5cd68 (estados `unit[0x96]`)

**PORTADO** en `port/src/boss.{h,c}` con hooks inyectables (movimiento,
efectos, eventos). Golden: `tests/boss_test.py` — 217.352 lineas de traza
comparadas (81 casos: 6 bosses x 4 niveles de HP x 3 seeds x 3000 ticks +
muerte + guard_off), 0 fallas. Verificados contra el desensamblado linea a
linea: casos 0, 1, 3, 0xb (incluye `frame&1` del teleport), 0xc, 0xd, 0xe,
4 y `useBossSkill`.

Globales (todos resueltos por slot GOT):
| global | direccion | papel |
|--------|-----------|-------|
| timer universal | **0x11c470** | casos 1 (timeout), 3 (`data[idx3]`), 0xb (duracion skill via `useBossSkill`), 0xd (`data[idx4]`), 0xe (chase) y el `=5` de `setBossDifficultiy` |
| repeticiones | **0x11c440** | `data[idx2]` (`setBossNextPattern`); caso 0xb: repite skill mientras >0 |
| patron movimiento | 0x11c44c | contador 0..3 |
| patron ataque | 0x11c444 | contador 0..3; el que leen las funciones de anim |
| fase boss | 0x1109cc (byte) | la escribe `setBossDifficultiy` |
| tinte post-skill | DAT_0006d078 = **0x87d2ee** | `unit[0xcc]` en caso 0xd (azul claro) |

| estado | comportamiento |
|--------|----------------|
| 0 | `setBossNextPattern` (fase + patrones + flag83/target + repeats) -> estado 3 |
| 1 | `moveBoss2Target`; si llega -> re-target; `unit[0xac] >= 0x11c470` -> estado 0 |
| 3 | `moveBoss2Target`; al llegar: 0x11c470 = `data[idx3]` -> estado 0xc (READY) |
| 0xc | mientras timer: `callBossReadyAttackEffect`; al terminar: estado 0xb + `useBossSkill` |
| 0xb | skill en curso; skill-set 0x23(35): teleport SOLO en frames pares (`frame&1`, `checkPositionMoveO` @0x23728); impar cae a persecucion; si `unit[0x83]` > 0 persigue; al terminar timer: si `repeats > 0` y skill != 0x78: repeats-- , timer=0, estado 0xc; si no: estado 0xd (boss 0x6f -> 0 directo) |
| 0xd | estado 0xe; 0x11c470 = `data[idx4]`; **`unit[0xc9]=5` (tinte) + `unit[0xcc]=0x87d2ee`** (drawUnitImg modo 5) |
| 0xe | al terminar: `unit[0x83]=data[idx0]`; si flag83<=0 o `decideRunByRandomRate(0x32)` -> estado 0; si no: re-target + estado 1 con 0x11c470 = `getRandom(10)+0x1e-fase*5`; `unit[0xc9]=0`; boss 0x6f lanza evento 0x11 SIEMPRE al completar 0xe |
| 4 (muerte) | frame 1: evento 0xb; frame 10: `getRewardFromTarget` + `destroyMonster`; efecto 0xa3; frame >= 0x1e: `deleteUnit` + evento 0xf |

Nota: `setBossGuardOff`/`getBossStatusGuardOff` -> estado 0xd forzado
(rompe la guardia del boss; @0x5cd7a -> setUnitStatus 0xd).

Frames: `unit[0xac]` NO se incrementa dentro de `updateBossUnit`; lo hace
`updateUnitActionCount` @0x68ecc cada tick (cap 0x752f=29999, ademas
decrementa cooldowns 0xae/0xb8). `setUnitStatus` @0x68df0 resetea
`unit[0xac]=0` en cada CAMBIO de estado.

## 8. Skills de heroe — `getHeroSkillMotionAnimNumber` @0x58d68

```
anim = (s8) heroTable[unit[0x98] * 0x23 + skill_idx]
guardas: unit[0x98] < 0x3f && skill_idx < 0x23 (35 slots de skill)
tabla @ELF 0xd91c8 (slot 0x79bb8); -1 (0xff) = skill sin animacion
```
- Heroes 0/1/2: Allen skills 0-14 (anims 0/1), Simurg 0-5->2, 6-7->3, 8-9->0,
  10-14->1, Enoshu 0-14 (anims 0/1).
- Filas 3+: la misma tabla sirve para el resto de unidades (anim-sets de
  monstruos; valores 0-11 -> bloques 16+).
- Consumo: `getSetNameDefineIdx` estado 0x0b con `isHeroUnit` ->
  `param_2 + 0x10` (bloques 16-19 de entry0, como se documento en §6 de
  `docs/Aurum.md`).

## 9. Abiertos

- Semantica de los campos `raw[1..15]` de `skill_desc` (18 B por anim-set):
  hay lectores en el motor aun no mapeados (probable efectos/vinculos).
- Quien escribe los pattern globals fuera de `setBossNextPattern`
  (posible doble boss / patrones gemelos).
- `makeSkillEffect` @0x56cd0 y `callBossReadyAttackEffect` @0x6caa0:
  efectos visuales (drawBoss*Laser/Beam @0x77568+), sin port aun.
- RNG exacto del motor: `getRandom` @0x6baf4 es un generador de 16 words
  (lagged xorshift, constante de mascara 0x2710 en `decideRunByRandomRate`)
  PERO con n>0 re-seedea `srand48(time(NULL) + resultado)` -> NO
  reproducible bit a bit; el port lo mantiene como rng inyectado y los
  goldens usan un LCG determinista identico en C y Python.
- `spawnBossMonster` @0x5ccb4 (spawns por boss id) y eventos 0xb/0xf/0x11
  (`putEvent`): hooks sin port todavia.

## Par guard-off global (u39)

- **setBossGuardOff @0x6bf3c** (ELF 0x5bf3c): `void boss_set_guard_off(unsigned char *flag, int v)` — strb del byte de guardia rota
  (global 0x11c43f via *(GOT 0x79c9c)). Callers: createEventBoss @0x6d0f0 y updateBossUnit @0x6cd68 (reset a 0).
- **getBossStatusGuardOff @0x6c068** (ELF 0x5c068): `int boss_get_status_guard_off(const unsigned char *flag)` — ldrb del mismo byte.

Golden: `tests/boss_test.py::check_guard_pair` (CLI `bguard <v>`, 5 valores). El estado del boss sigue modelado en
`BossUnit.guard_off` (u2); el par de funciones del global se aporta ahora para callers fuera del bucle de AI.
