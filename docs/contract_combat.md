# Contrato: combate núcleo melee (M2a)

Direcciones: Ghidra; ELF = Ghidra − 0x10000; base de slots GOT = **0x89eb4**
(Ghidra; loadMap computa `DAT_00035e70 + 0x35b7c`). Los bloques compartidos
que el pdc lista como `FUN_0005xxxx/0006xxxx` son **direcciones ELF
directas** dentro de `normalHitUnit` (epílogos y colas compartidas); los
números de bloque tipo `0x524cc` NO son Ghidra+0x10000.

Port: `port/src/combat.{h,c}`. CLI: `melee <mapId> [flags]` (antes `attack`,
renombrado por colisión con el modo paperdoll). Test:
`tests/attack_test.py` (modelo Python independiente, 9 escenarios A-H).

## 1. Tipos de unidad y héroe

- `u16 @0xa6`: **0 = party** (líder + miembros), **1 = enemigo**, **2 = NPC**.
- `isHeroUnit @0x68d48` = `u[0] == *(byte*)0x89318` — "es la unidad líder",
  no "es el jugador". `local_20` (variable de normalHitUnit) = atacante
  miembro de party NO líder (`!isHeroUnit && type == 0`).
- Listas del pool (unit_index, 4 B por entrada — divergencia host 64-bit
  documentada en unitpool.c): base/`counts[0]` = nuestros; `+0xa0`/
  `counts[1]` = enemigos. Tipo 0 ataca la lista de enemigos
  (hitSwordAttack); tipo 1 busca en la nuestra (searchCloseTargetInsideRange).

## 2. normalHitUnit @0x61634 (ELF 0x51634, prólogo push {r4-r7,lr})

Orden exacto (verificado con capstone; el pdc pierde un retorno):

1. **Gates** (return silencioso): `s16@0x02 < 0` (atacante u objetivo),
   `u16@0xa6 del objetivo == 2` (NPC), `status @0x96 del objetivo == 4`.
2. `isHeroUnit` / `local_20`; **ramo no-héroe con `leader_count > 0` →
   print(7, px−0xf, py, −1) + RETURN — TERMINAL** (asm 0x516d2 →
   0x524de → 0x5180c → epílogo 0x524c6 `return r4`). El pdc de Ghidra
   mostraba continuación: es un artefacto del bloque compartido.
3. **Esquiva**: héroe → `decideRun(s16@0x80 del objetivo)`; no-héroe →
   derivada de buffs: `kind = *(s16*)(combo_unit + 0x1a8)`; si `kind >= 0`
   y `tbl9[kind*9] == 9` → `s16@0x80` del objetivo; tablas NULL → 0.
   `decideRunByRandomRate` (ELF 0x6bb80) **consume rand_less(10000)
   SIEMPRE** antes de decidir. Esquiva → print(7) + return.
4. **Puntería**: no-héroe → `decideRun(s16@0x78 atacante)`, fallo →
   print(4) + return; luego `local_20 && !canBossDamage` → print(7).
   Héroe → `getEnemyType(objetivo) != 3` → level-diff:
   `diff = nivel_obj − nivel_att`; diff≥0xb → −0x5a; ≥7 → −0x32;
   ≥4 → −0x1e; ≥1 → −10; <1 → sin cambio; clamp [10, 0x5f]; fallo →
   print(2) + return; luego `!canBossDamage` → print(7).
5. **Stats** (mode-flag byte 0x89b48; 0 = físico): roll
   `rand_less(s_max − s_min + 1) + s_min` con par (0x34, 0x38); modo 1 usa
   (0x3c, 0x40) (`s_max = s_max0` si mode ≠ 0). Skills 0x2f..0x52 →
   getSkillDetailDataValue: deuda (tablas NULL → sin efecto).
6. **Defensa**: `u8@0x6c del objetivo == 0` → `dmg -= s16@0x70`, min 1;
   `≠ 0` → **dmg = 1 fijo**.
7. **Crítico**: `chance = max((s16@0x7c) >> 2, 2)`; crítico →
   `dmg += dmg * s16@0x7e / 100`.
8. **elementDamage @0x575e0**: modo 0 pares e@0x48↔r@0x66, e@0x44↔r@0x64,
   e@0x4c↔r@0x68, e@0x50↔r@0x6a (modo 1: @0x58/@0x54/@0x5c/@0x60);
   cada par `max(e + e*r/−300, 0)` (divisor DAT_00057660 = **−300**,
   división con truncado a 0, clamp `x & ~(x>>31)`).
9. `hp (i32 @0x1c) -= dmg`; **prints** (`setDamagePrint @ELF 0x466c0`):
   - !crit && tipo objetivo != 1 → (1, px, py)
   - !crit && tipo == 1 → blade hook + (0, px, py−0xf)
   - crit && !local_20 → (1, px, py)
   - crit && local_20 → (0, px, py−0xf)
10. **Protección kind-10**: `attacker[0x12] == 0xa && isHeroUnit(target) &&
    hp < 1` → `u16@0x1c = 1, u16@0x1e = 0` (no muere).
11. **Muerte** (`hp < 1`): `u16@0xa0 del ATACANTE = 0` (param_1+0x50
    shorts). `local_20`: objetivo ya en status 4 → return; `!isBoss` →
    `get_reward` + `put_event(2, 0xb, 7, charIdx)` (M2d); `set_status(4)`.
    `!local_20`: `isHeroUnit(target) && weapon_idx != 1` →
    `set_game_status(5)` (game over); `set_status(4)`.
12. **Sobrevive (flinch)**: `u16@0xb8 = 6`, `u16@0xbe = (s8)attacker[0x11]`.
    `!local_20` → status != 0xb → `set_status(5)`. `local_20` → `!isBoss &&
    getEnemyType == 0` → `decideRun(0)` (= false, consume RNG) →
    `set_status(5)`; else `setBaseWeaponEffect` (deuda M2b);
    weaponType6 → `searchAndSetEnemyTarget` (deuda M2b).

Retorno: 1 por el cuerpo; las salidas tempranas devuelven 0 en el port
(el original devuelve 1 por el epílogo compartido; los llamadores ignoran
el valor).

## 3. hitSwordAttack @0x63f04 y commonAct @0x64070

- **hitSwordAttack**: tipo 0 → lista de enemigos (`+0xa0`, counts[1]);
  tipo != 0 → sub-bloque weaponType6 (`*(short*)(*(short**)0x89324 * 0x24 +
  *(int*)0x89508) == 6`: rompe armadura del objetivo marcado u16@0xa2,
  daño 1 fijo + particle + game status 0x11; con tablas NULL se salta) +
  lista base, counts[0]. Filtro por víctima: `status != 4 &&
  closeUnitBetween ≤ *(int*)(atacante+0x14)` (rango²).
- **commonAct**: rama líder (`type==0 && u[0]==leader_idx`) → gate
  weapon-s16 0x899a8 ≥ 0 → combo/arma (**M2b**; con −1 no-op fiel).
  No-líder: `target = u16@0xa0==1 ? pool + u16@0xa2*0x1e0 (&= −(status!=4))
  : NULL`; `attackType = s16 CHAR_DATA[charIdx*0x1a+2]` (== 1 → putMissile,
  deuda M2b); else → hitSwordAttack; `u16@0xae = (u16)CHAR_DATA[...+0x10]`;
  `if u[0x96] != 4 → set_status(0)`.
- **unitWarMove @0x64808** (move.c): case 2 → commonAct + return;
  case 3 → set_status(0) y cae al movimiento; case 4 → return;
  status 0/1/3 con `attack_pending == 1` → searchSwordUnitAttack
  (`set_unit_attack_direction + set_status(2) + setCombo + cola`) +
  pending = 0; else resetCombo (@0x5b980, portado en unidad 1 M2b) →
  movimiento.

## 4. addHit @0x6afa4 / addKill @0x6af28

- **addHit**: `combo_counter++`, `combo_byte = 6`; `kind = s16@combo_unit +
  0x13e`; `kind >= 0 && tbl9[kind*9] < 5` → jumptable @ELF 0x5afe0 =
  [3,5,3,5,5]: casos {0,2} → byte 8; {1,3,4} → byte 0xb + return; default →
  `max_combo = old`, `v = (short)(old+1) − 1`, `combo_max_tbl[héroe] = v`
  si mayor (`flag_f = 0xf` si v > 1); `old > 0` → `flag_10 = 10`,
  `hit_last = hit_cur` si distinto. **NO cableado dentro de
  normalHitUnit en M2a**: su ruta real pasa por la varianza de arma M2b
  (`bl addHit` @ELF 0x52510 solo alcanzable desde rutas de varianza).
- **addKill**: `kill_count_tbl[héroe]++`; `kill_prev == hit_cur` →
  streak++ (`flag_f = streak`, `flag_10 = 0xf` si > 1); else
  `kill_prev = hit_cur`, streak = 1. `updateCashDungeonMonsterTotalCount`:
  deuda M2d. Guard del port: `combo_hero_idx` se acota a [0,4) (el
  original confía en el global 0x899a4).

## 5. Globals runtime (base GOT 0x89eb4, valores de fichero)

| Slot (Ghidra) | Campo | Fichero | Escritor |
|---|---|---|---|
| 0x89318 | líder idx (byte u[0]) | 0 | runtime (party) |
| 0x89320 | leader-count | 0 | runtime |
| 0x89324 | ptr weapon-type (short idx) | 0 | runtime (equipo) |
| 0x89354 | gate dir | 0 | no encontrado |
| 0x89370 | cola espada (byte) | 0 | searchSwordUnitAttack → 0 |
| 0x89490 | tabla dir de golpe | 0 | **no encontrado** (0 hits de literal) |
| 0x894a4 | combo idx | 0 | M2b |
| 0x894c4 | counts[4] | 0 | addNewUnit |
| 0x89508 | structs arma ×0x24 | 0 | runtime |
| 0x895c0 | combo_unit (unidad) | 0 | runtime |
| 0x895cc | skill_use_tbl (0x62×0x1a, short@+4 = kind) | 0 | runtime |
| 0x899a0 | boss_damage_status (4) | 0 | runtime |
| 0x899a4 | combo_hero_idx (s8) | 0 | runtime |
| 0x899a8 | weapon-s16 (−1 = sin arma) | 0 | runtime |
| 0x899b8 | char_data ptr | CHAR_DATA | init |
| 0x89a70 | sword_active | 0 | searchSwordUnitAttack → 1 |
| 0x89b48 | mode-flag stats (byte) | 2 | **no encontrado** (port init 0) |
| 0x89b4c..0x89b58 | tablas varianza héroe | 0 | runtime (M2b) |
| 0x8926c | combo_max_tbl[4] | 0 | addHit |
| 0x89268 | kill_count_tbl[4] | 0 | addKill |
| 0x892e0 | tbl9 (9 B por kind) | 0 | runtime |
| 0x878b4 | buff_index_tbl (7 B) | 0 | runtime |
| 0x89250 / 0x89c5c | hit_cur / hit_last | 0 | runtime |
| 0x89c48/0x89c4c/0x89c50 | combo counter/byte/max | 0 | addHit |
| 0x89c54/0x89c58 | combo flag_f/flag_10 | 0 | addHit |
| 0x89c38 | kill_streak (u16) | **1** | addKill |
| 0x89c34/0x89c3c/0x89c44 | kill_prev/flag_f/flag_10 | 0 | addKill |
| 0x8996c | pool setDamagePrint (0x14 × 0xc) | 0 | setDamagePrint (hook) |

## 6. Campos de combate del record (0x1e0)

hp i32 @0x1c, max @0x20, mp @0x24/0x28; stats i32 @0x34/0x38 (físico) y
@0x3c/0x40 (modo 1); elementos i32 @0x44/0x48/0x4c/0x50 (rama a) y
@0x54..0x60 (rama b); resists u16 @0x64/0x66/0x68/0x6a; defensa u16 @0x70
(leída como s16), flag byte @0x6c; hit u16 @0x78; crítico @0x7c (>>2, min
2), mult @0x7e; esquiva u16 @0x80; nivel u16 @0x90; px/py u16 @0x92/0x94;
kind byte @0x12; status byte @0x96; dir @0x97; charIdx s16 @0x02;
rango² i32 @0x14, rango i32 @0x18; target-válido u16 @0xa0, target idx
u16 @0xa2; type s16 @0xa6; flinch timers u16 @0xb8/@0xbe.

**Fix de layout (esta sesión)**: `UnitStat` (unitstat.h) declaraba campos
contiguos; al superponerlo al record crudo (`(UnitStat *)record`) escribía
`status_96` en +0x08 (slot body del paperdoll) en vez de +0x96. Ahora
lleva padding explícito con asserts de compilación en unitstat.c
(`offsetof == 0x12/0x14/0x96/0xa6/0xac/0xae/0xb8/0xc9/0xca/0xcc/0xd0`,
`sizeof == 0xd4`). Afectaba a unitpool (dropUnit), rayapp y todo hook de
status sobre records.

## 7. Deuda

- **M2b (combo/arma) — unidades 1 y 2a RESUELTAS (ver §8 y §9)**: queda la
  IA de ataque enemigo (status 2 de updateEnemyUnitCommon @0x64260,
  unidad 2b), tabla dir 0x89490 (escritor no encontrado; el port la inyecta
  por CLI/tests), varianza héroe (floats junto a 0x89b4c..58 — el port usa
  siempre el camino recto modo 0), addHit cableado en normalHitUnit,
  setBaseWeaponEffect (muerto con decideRun(0)=false),
  searchAndSetEnemyTarget. Hooks pendientes de cuerpo real (unidad 3,
  skillHitUnit @0x62818): flyMeToTheMoon @0x5778c, shootGrenade @0x5ba0c,
  setShake @0x58124, attackEnemyInRect @0x632e0 / attackEnemyInCircle
  @0x631bc (hoy log de golden).
- **Skills**: putMissile/updateMissile PORTADOS (ver §11); blade
  PORTADO (ver §12); quedan getSkillDetailDataValue de
  0x2f/0x30..0x38/0x3c/0x51 en los callers skillHitUnit/normalHitUnit
  (sin efecto con tablas NULL) y el llamador de updateMissile (probable
  puntero de funcion; no resuelto en el binario, no se cablea al loop).
- **Blade (§12)**: getBladeDataValue dispatcher COMPLETO (casos 0-9)
  PORTADO 1:1 (agent-alfa u30, ver §12); tablas *(0x895bc)/(*(0x897f0)/
  *(0x897f8)/(*(0x89550)/(*(0x89c04)/(*(0x89590)/(*(0x8956c)/
  (*(0x8958c)/(*(0x899b8) pobladas en runtime
  (slots a 0 en el ELF, escritor no resuelto) -> NULL en rayapp;
  setBaseWeaponEffect @0x57712 PORTADO (u31, unitstatus.c
  unitstatus_set_base_weapon_effect; cableado en rayapp via bl_bwe y
  en el call site de normalHitUnit @0x623d8).
- **M2c (AI enemiga)**: solo queda la jumptable de updateGamePlaying (M4);
  searchAndSetEnemyTarget @0x57b80 ya está portada (enemyai.c,
  enemyai_search_target) y la cadena de ataque enemigo está verificada 1:1
  (ver §10).
- **M2d (drops)**: getRewardFromTarget, updateCashDungeonMonsterTotalCount.
- **Presentación (hooks)**: setDamagePrint pool 0x8996c (hook → HUD/CLI),
  setGameStatusGamePlaying (hook), setPopupInfo/play/checkDefenseMode
  (no-op), deleteUnit (hook).
- **Divergencias documentadas**: retorno 0 en salidas tempranas (original
  1, llamadores lo ignoran); print del líder TERMINAL según asm (pdc lo
  perdió); `unit_index` guarda pool-idx de 4 B (host 64-bit); en raylib el
  héroe (líder) no daña en M2a (rama líder no-op sin arma — fiel al
  binario); el fin visual del ataque por frames (`frame_ac/6 >= nf →
  set_status 0`) es aproximación hasta M2b.

## 8. M2b unidad 1: combo de arma del líder (PORTADO 1:1)

Port en `port/src/combat.{h,c}`; golden en `tests/combo_test.py` via CLI
`paperdoll <root> combo <fn> [k=v ...]` (setcombo/reset/special/update/
commonact/movemap/movep/checkpos). Tablas y punteros runtime (slots GOT
base 0x89eb4; 0x89eb8 para getNextComboType) se modelan NULL-ables: NULL =
neutro (convención M2a). Mapa de slots completo en docs/globals.md §1
(filas marcadas "M2b unidad 1 (RESUELTO)").

- **cPtO @0x70d10**: `px / 0x12` (división C, truncado hacia 0);
  inversa c_otp = `tile*0x12 + 9`.
- **getNextComboType @0x5b6f0**: `b = tblC[wcs]`; bit7 activo → fila
  `tblD[(hero2*5 + wcs)*0x14 + cursor]`, limite `(s8)tblA[hero2*5+wcs]`,
  cursor `cur != limit-1 ? cur+1 : 0`, devuelve `(s8)b`; inactivo →
  `tblC[wcs] = 0xff`, cursor 0, devuelve `(s8)b`. Tabla NULL → 0.
- **setCombo @0x5b76c**: no-op con hero < 0 o líder/tblA/tblB NULL;
  `s16@0xac = 0`; `sum_a = Σ u8 tblA[hero + k*5]` (column-major, k <
  (s8)cidx, wrap u8); `next = getNextComboType()`;
  `base = ((s8)cidx*5 + hero)*10`; `sum_b1` = Σ tblB[base+i] sin bit7 con
  `i < next - sum_a` (exclusivo); `sum_b2` igual con `i <= next - sum_a`
  (inclusivo); `delay(0x89a5c) = sum_b2`; `s16@0xac = weapon_combo_short =
  (s8)sum_b1`. El pdc tenía la fila transpuesta (`count*5+hero`); el asm
  manda: `hero*5 + count`.
- **resetCombo @0x5b980**: hero < 0 → nada; `tblC[0] = 0; next = 0xff;
  weapon_combo_short = -1; herotbl[hero] = 0xff; flag_89a60 = 0`.
- **checkSpecialComboKey @0x5b87c**: idx fuera [0,4] o herotbl[idx] ≤ 0x7f
  → nada. idx == 2: exige special_gate (0x89440) y flag_89a60 == 0 →
  `herotbl[2] = (cidx ≤ 2) ? casos[cidx] : flag_89a60` con casos
  @0x8786c = {1,3,5,7}. Resto: flag_89a64 activo → nada; sword_queue
  (0x89370) == 0 → keygate (0x8940c, s8) > 0 activa flag_89a64; si no:
  `sword_queue = flag_89a64; state2(0x8936c) = 8`; next < 0x80 → nada;
  dir líder (u8@0x97 como s8) == want_dir (0x89a68) → `herotbl[idx] =
  flag_89a64` y `flag_89a64 = 1` (la rama dir-igual @0x5b91c escribe
  `[r1,r2]` y cae con `b @0x5b91e` en @0x5b93e `movs r3,#1; strb
  r3,[r0]`, r0 = &0x89a64); else `s16@0xac = (s8)delay`.
  Índices (auditado tras objeción BRAVO #16): @0x5b880-86 carga
  `r4 ← **(0x894a4)` = combo_idx y @0x5b888-8c `r2 ← **(0x899a4)` =
  combo_hero_idx; checks (s8)<0 / >4 / herotbl≤0x7f, dispatch
  (`adds r0,r2` @0x5b8a2) y escrituras `[r1,r2]` @0x5b8d2/0x5b91c usan
  hero; solo `case_tbl` @0x5b8d0 se indexa con cidx (`[r3,r4]`).
- **updateCombo @0x5be14**: líder NULL → no-op. `state(0x89368) == 8 ||
  gate(0x89a6c) == 0` → `gate = 0; weapon_combo_short++`;
  checkSpecialComboKey; `s16@0xac < (s8)delay` → return;
  setUnitAttackDirection (no-op sin gate); hero > 4 → return;
  `mask = 1 << hero`: `mask & 0x1b` → flag_89a64 == 0 → set_status(0) y
  return, si no flag_89a64 = 0; else (solo idx 2 llega: `(mask<<29) < 0`
  exige mask == 4; idx 3/4 dan 0) → special_gate ≠ 0 → herotbl[2] > 0x7f
  → set_status(0) y return, si no
  flag_89a60 = 1; luego setCombo. Estado != 8 con gate ≠ 0 → set_status(0).
- **checkPositionMoveO @0x33728**: bordes fuera → 0; margen interior
  (ty/tx < 1 o ≥ w-1/h-1 → 0) SOLO si ocupante tiene bit7 CLEAR y ≠ 0x7f
  (`mvns r7,r7; lsls #0x18; bpl`) y el que se mueve tiene a6 == 1;
  transitable si kind (u8@0x12) == 6 o flag tile (+0xd) == 0; epílogo
  @0x337d0-0x337f8: o == -1 u o == unit_idx → 1; occ == 0x7f → 0;
  ldrsh units+occ*0x1e0+0xa6 == 2 → 0; si no → flag5 != 0 (fix por
  deep-audit de BRAVO #28: antes retornaba 1 en los dos casos de
  bloqueo; golden checkpos_7f/a6_2 ampliados).
- **moveMapP @0x6a12c**: removeUnitPosition @0x33598 inline (libera celda
  si ocupante == u[0]) + `px += dx; py += dy` + setUnitMapObjPosition
  @0x235d0; devuelve 1 si cambió de tile.
- **moveMapSword @0x6a1c0**: pre-chequeo del medio paso
  (`px + dt[dir*2]*0x12`) contra el board: ocupante > 0x7f y
  !checkPositionMoveO → return; paso final `dx = step*dt[dir*2],
  dy = step*dt[dir*2+1]` (step = (s8)accion) con checkPositionMoveO →
  moveMapP. Sin dir_tbl/board → no-op.
- **Rama líder de ACTION_ATTACK_commonAct @0x64090** (antes no-op):
  `weapon_combo_short < 0 || action_tbl NULL` → return;
  `entry = (cidx*5 + hero)*0x58 + wcs`; `action_byte = tbl[entry]`;
  action == 0 → `trace_cnt = 0`; si no: `dir = (action & 0x80) ?
  getRotateDirection(dir, 4) @0x60dfe : u[0x97]`; si trace_flag == 0:
  registra dir + (px,py) en trace[cnt] y `cnt < 9 → cnt++`;
  moveMapSword(u, dir, (s8)action); hitWeaponAttack @0x6340c (unidad 2a,
  ver §9); updateCombo; `put_event(2, 0, cPtO(px), cPtO(py))`.

Evidencia: asm 0x5b6f0..0x5bec2, 0x64090..0x64194, 0x6a12c..0x6a2a2,
0x33728 (Ghidra = ELF + 0x10000); golden VERDE (26 comprobaciones,
espejo Python independiente).

## 9. M2b unidad 2a: hitWeaponAttack @0x6340c (PORTADO 1:1)

`combat_hit_weapon_attack(env)` en `port/src/combat.c`, llamado directo desde
la rama lider de commonAct (reemplaza el hook de la unidad 1). Prologo:
sin lider o `weapon_combo_short < 0` o tabla de acciones (0x89b70) NULL
-> return; `entry = (cidx*5 + hero)*0x58 + wcs`; `entry < 0` -> return;
`createAttackEffect(u, cidx*5 + hero)` @0x32fec (hook EFFECT);
`*(*(int*)0x89b48) = 0` (mode-byte).

- **action = (s8)tbl[0x89b70 + entry]**: `< 0` -> return; `> 1`: `!= 2` ->
  return; `== 2` -> jumptable @0x6366e (helper `__gnu_thumb1_case_uqi`
  @0x7e990, casos `[3,5,9,5,5]`): hero 0 -> `setShake(2,2)` @0x58124,
  hero 1/3/4 -> `setShake(4,4)`, hero 2 -> return sin shake; hero fuera de
  0..4 -> return.
- **action 0/1**: `mode-byte = action`; record de area por hero
  (guard `bhi` `(s8)hero > 4` unsigned antes de los tres switches):
  jt1 @0x634c0 casos `[3,5,7,31,33]` -> tablas s8[7] 0x89b4c (hero 0),
  0x89b50 (hero 1), 0x89b54 (hero 3), 0x89b58 (hero 4); hero 2 ->
  0x634ce: tabla s16 stride 0xe @0x89b74 y `*(int*)0x89b78 = 0x1081`.
  Indice = `(s8)next` (negativo -> record 0, divergencia conservadora:
  OOB en el original). Campos: [0]=shape, [1]=mode2, [2]=mult, [3]=w,
  [4]=h, [6]=fly (s16: 0,2,4,6,8,0xc).
- **Posicion**: `x,y = u[0x92]/u[0x94]`; si `mult != 0` y dir_tbl (0x89490)
  no NULL: `x += mult*dt[dir*2]; y += mult*dt[dir*2+1]` (mult == 0 o tabla
  NULL salta el offset — divergencia documentada); `shape == 0` ->
  `setHitNewPos(&x,&y,&w,&h,dir)` @0x673e8 (dirs 2/6 intercambian w/h y
  centran; ya portado en M2a).
- **mode2 == 0** (busqueda single-target,
  `searchCloseTargetInsideRange(..., shape)` @0x5bbe8, strict = shape):
  `cidx == 2` (unsigned) -> rama grenada: `shootGrenade(found, (s8)**0x89a70,
  0)` @0x5ba0c (hook GRENADE, arg = env->sword_active); retorno `!= 0` ->
  `setShake(4,4)`. Si no: `found` -> `normalHitUnit @0x61634` +
  `flyMeToTheMoon(u, found, fly)` @0x5778c (hook FLY).
- **mode2 == 1** (area): shape 0 -> `attackEnemyInRect(u, x, y, w, h, fly,
  -1)` @0x632e0; shape 1 -> `attackEnemyInCircle(u, x, y, w, fly, -1)`
  @0x631bc (hooks AREARECT/AREACIRCLE; cuerpos reales en unidad 3 cuando
  exista skillHitUnit @0x62818).
- **SFX** (jt3 @0x6364e casos `[3,5,7,3,5]`, tras el guard de hero):
  `play(sfx[hero], 0)` con `sfx = {0xd, 0xe, 0xf, 0xd, 0xe}` (hook SOUND).

Tablas NULL -> no-op neutro (convencion M2a). Golden: `tests/combo_test.py`
ampliado (34 comparaciones CLI + 2 de espejo puro) con escenarios de shake
por hero, rect/circle con mult + setHitNewPos, tabla s16 del hero 2,
grenada, SFX por hero y no-ops (wcs<0, action<0, action>2).

Evidencia: asm 0x6340c..0x63682; jumptables 0x634c0 / 0x6364e / 0x6366e
recuperadas de los bytes del ELF (pdc tenia las tres sin resolver y leia
`next` como indice del switch de shake en 0x6366e — el indice real es
`hero` en las tres); slots GOT base 0x89eb4: 0x89318 lider, 0x899a8 wcs,
0x894a4 cidx, 0x899a4 hero, 0x89a54 next, 0x89b48 mode-byte,
0x89b70 acciones, 0x89b4c/50/54/58 + 0x89b74/78 area, 0x89490 dir_tbl,
0x89a70 grenada (Ghidra = ELF + 0x10000).

## 10. M2b unidad 2b: IA de ataque enemigo — auditoria (YA PORTADA 1:1 en M2c)

La rama status 2 de updateEnemyUnitCommon @0x64260 ya estaba portada en
`port/src/enemyai.c` (enemyai_update, caso st == 2) y el cableado completo
existe en rayapp.c. Verificacion contra asm (unidad 2b de M2b):

- @0x645a8: `getMiniDirectionOld(u[0x97])` @0x70d20; largo del bloque de
  ataque = `getArrayDataLength(anim_tbl[charIdx*4] + (mini+8)*0x42 + 0x388)`
  @0x55d30 (el port usa el hook equivalente `attack_anim_len` ->
  `paperdoll_block_frames(pd, 2, mini)`, documentado en M2c);
  `len < 1` -> return; `idivmod(u[0xac], len)` (blx @0x7ea94);
  resto `== len-1` -> `ACTION_ATTACK_commonAct(u)` @0x64070 (0x645ec).
- La rama no-lider de commonAct NO llama a hitWeaponAttack: @0x641f4 llama
  `hitSwordAttack` @0x63f04 (portada en M2a); hitWeaponAttack @0x6340c solo
  se invoca desde la rama lider @0x64162. El port respeta esta division
  (enemyai -> combat_action_attack_common_act -> combat_hit_sword_attack).
- Unidad 2a completa el lado lider: los golpes del lider ahora ejecutan
  hitWeaponAttack (EFFECT/SFX/shake/area) dentro del mismo commonAct.

Sin cambios de codigo: la auditoria no encontro divergencias.

## 11. M2b unidad 3: sistema de misiles (PORTADO 1:1)

`port/src/skill.{h,c}` (SkillEnv + hooks). Record de misil: 10 shorts
(0x14 B) en el array *(int*)0x89a38 (15 slots, 300 B): [0]=id (-100 libre,
-50 impacto en curso, -1 teledirigido), [1]=px, [2]=py, [3]=p2 (<<1 si
p5), [4]=target idx (-1 = recto), [5]=shooter idx, [6]=ttl, [7]=0xe (paso
por tick), [8]=dir, [9]=cnt.

- **searchMissileSlot @0x5b4d0**: primer slot con [0] == -100 (cmp #0x64
  negado), 15 slots stride 0x14; -1 si no hay.
- **clearMissile @0x5b494**: slot[0] = 0xff9c en los 15.
- **putMissile @0x5b4f8**: QUIRK del binario: el indice devuelto por
  searchMissileSlot (bl @0x5b50c) se IGNORA y siempre se escribe el slot
  0. Campos: [0]=id; [3]=p2 (&0xffff, <<1 si p5 != 0, asm 0x5b522 lsls
  #0x11); [1]/[2]=px/py del shooter (u[0x92]/u[0x94]); [4]=target ?
  (s8)target[0] : -1; [5]=(s8)shooter[0]; [6]=ttl (id==-1: p5 ? 0xb4 :
  u16 u[0x18]; si no 1000 = 0xfa<<2 @0x5b560); [7]=0xe; [8]=dir
  (target == -1: (s8)shooter[0x97] @0x5b596; si no getTargetDirection
  @0x70da2 con (shooter.px, shooter.py, target.px, target.py)); [9]=0.
- **getTargetDirection @0x70da2** (4 args; el pdc de 6 era espurio):
  x2==x1 -> (dy<0)<<2; x2<x1 -> 1 / 3-(dy==0) si dy<1; x2>x1 -> 7 /
  6-(dy!=0) si dy<1.
- **updateMissile @0x63bb8**: gate **(char**)0x893a0 (pausa) != 0 ->
  return. Por slot: id==-50 -> cnt++ y >2 libera; id!=-100 -> cnt++ y:
  target==-1 (recto): step = min(speed, ttl) (asm: ttl-speed si
  speed>ttl), ttl -= speed, ttl<1 libera, si no px += (s8)dt[dir*2]*step,
  py += (s8)dt[dir*2+1]*step (dir_tbl = *(int*)0x89490; NULL -> sin
  movimiento, deuda compartida con hitWeaponAttack); target!=-1
  (teledirigido): dx/dy contra px/py del target (pool *(int*)0x8935c);
  si speed < |dx|: px += signo(dx)*speed; elif |dy| <= speed: IMPACTO
  (rama asimetrica del asm, verificada contra pdc): id!=-1 ->
  normalHitUnit(shooter, target); id==-1 -> (mapa tipo 6 && target u[+2]
  == 0x112 && shooter u[0xa6]==1: golpe de boss: setDamagePrint(1,...,1),
  hp(int u+0x1c)-1, muerte -> setUnitStatus(4) + deleteUnit(2, idx) +
  setGameStatusGamePlaying(0x11) + setPopupInfo(0,-1,0x871c3,0xfff9d7,-1,1)
  + play(0xc) + checkDefenseMode; luego decideRun(0x28) ->
  createParticleObject(px, py-0xf, 1, 7, 0); slot liberado) — si no:
  normalHitUnit; r==0 libera; r!=0 y shooter u[0xa6]==0: id=-50, snap
  px/py al target y flyMeToTheMoon(shooter, target, 0x12); a6!=0 libera;
  cnt=0. Fuera del impacto: si speed < |dy|: py += signo(dy)*speed;
  ttl -= speed; ttl<1 libera.
- **Llamador de putMissile**: rama no-lider de commonAct @0x641e2:
  putMissile(-1, attack_type(=1), target|NULL, attacker, 0) cuando
  CHAR_DATA[charIdx*0x1a+2] == 1 (target NULL si u[0xa0]!=1 o muerto).
  Cableado en combat_action_attack_common_act via env->skill.

Hooks (NULL = no-op): setDamagePrint, setUnitStatus, deleteUnit,
setGameStatusGamePlaying (0x11), setPopupInfo (constantes asm 0x871c3 /
0xfff9d7), play, checkDefenseMode, createParticleObject,
decideRunByRandomRate (rng_decide_rate), flyMeToTheMoon (deuda M2b),
normalHitUnit (combat_normal_hit_unit). Slots GOT base 0x89eb4: 0x893a0
pausa (doble puntero; el port usa el byte directo), 0x89a38 array,
0x8935c units, 0x89324 map id, 0x89508 map data, 0x89490 dir_tbl.

Golden: `tests/skill_test.py` (15 escenarios CLI, espejo Python
independiente): getTargetDirection (4 casos), put recto/teledirigido/p5,
update recto (2 ticks), ttl agotado, impacto homing (NHIT + -50 + FLY
0x12 + snap), acercamiento, -50 expira, ttl 0, search y clear. La rama
boss (mapa tipo 6 + 0x112) no es alcanzable en el golden: el CLI no
engancha cur_map_id/map_data.

Evidencia: asm 0x5b494..0x5b600, 0x63bb8..0x63edc, 0x70da2 (Ghidra = ELF
+ 0x10000); updateMissile sin llamador directo (scan BL del .text y pdc
sin xrefs: probable puntero de funcion) -> no se cablea al loop, igual
que la tabla dir 0x89490.

## 12. M2b unidad 4: habilidades de blade (PORTADO 1:1)

port/src/blade.{h,c}. Llamador de setBladeSkillEffect resuelto por scan
BL del .text: UNA llamada desde normalHitUnit @0x622b6 (ya portada en
M2a; hook `set_blade_skill_effect` del CombatEnv, hoy cableado en
rayapp.c con g_blenv).

- **getBladeDataValue @0x6809c (dispatcher COMPLETO, casos 0-9)**:
  prologo idx < 0 -> -1 (@0x680a4-08), nivel (s8)*(0x89550)[idx] <= 0 ->
  -1 (@0x680aa-b8); type = u16 de rec *(0x8956c)[0x14*idx + lvl - 1]
  @0xe (@0x680bc-c8, stride 0x10); (u32)which > 9 -> 0 (@0x680d0-d4).
  Dispatch por tabla de halfwords EMBEBIDA en 0x680dc..0x680f0 (thunk
  bl 0x7e9a4: target = 0x680dc + 2*hw[case]; casos 0..9 -> 0x680f0/
  0x681b0/0x68158/0x68206/0x682ac/0x6831e/0x683a4/0x68420/0x68498/
  0x684b0). Comunes: acc u8 = suma de bonus *(0x89590)[idx*3+k] donde
  (s8)slot *(0x89c04)[idx*3+k] == which, con &= 0xff por paso.
  - caso 0 @0x680f0: (s16)type*10 + 0x2fc + (s8)acc*0x190.
  - caso 1 @0x681b0: (s8)acc (sin +1). Caso 2 @0x68158: (s8)acc + 1.
  - caso 3 @0x68206: x = (s16)((s8)acc + type); r6 = (x*27)/10;
    r6 += (s16)(x/30) * (s16)(x/5) + 3x; r4 = (r6*18 + 0x69 + 0xff)/10;
    retorno r4 + (r4*30)/100. Helper blx 0x7e9b8 = __aeabi_idiv
    (veneer ARM; division con signo TRUNCANDO A CERO — mirror con tdiv,
    no floor). Caso 4 @0x682ac: recursion getBladeDataValue((s8)
    *(0x8958c)[0], 3); base = (res*4)/10 + 5; + (s8)acc*5.
  - caso 5 @0x6831e: v = (s16)((s8)acc + type); (18*(v+2)^2)/10 + 0x64.
  - casos 6 @0x683a4 / 7 @0x68420: base = (s16)sub[(s16)blade_tbl
    [idx*10+2]*0x1a + (4 o 6)] con sub = *(0x899b8); + (s8)acc*10;
    clamp superior 0xc8 (caso 6) / 0xf (caso 7).
  - caso 8 @0x68498: (s16)blade_tbl[idx*10+4] + (lvl-1)*15.
  - caso 9 @0x684b0: (s16)type.
  Golden: 13 casos nuevos bdv_c0..bdv_cneg (48 checks en blade_test).
- **getBladeSkillValue @0x684cc**: v = getBladeDataValue(idx, 2)
  (bl @0x684d2, r1 = 2); tipo = s16 blade_tbl[idx*10+8] @0x684e6;
  case_uqi @0x684ee (lr 0x684f2): 0 -> v*2+5 (@0x684f6), 1 ->
  (v+1)*5 (@0x684fe cae a 0x68508), 2/5 -> v*5 (@0x68508), 3/4 ->
  v*10 (@0x68502), default (>5) -> 0 (@0x684ea-ec).
- **setBladeSkillEffect @0x68518**: busca fila i en 6x10 con
  s16(fila+2) == s16(rec+2) (@0x6852e-46; el loop NO corta: ultimo
  match gana); sin match -> return (@0x6854c). tipo = u16(fila+8)
  @0x68558; v = getBladeSkillValue(i) @0x6855a (r0 = match).
  tipo 2 @0x685a2: leader->0x24 += v con clamp s16 a leader->0x28
  (cmp ble @0x685b0-b4) + setDamagePrint(0xe, s16(leader+0x92),
  (s16)(u16(leader+0x94)-0xf), v) @0x685f4 (bl 0x566c0; los "7 args"
  del pdc son el truco push {r0,r1,r2} + str r5,[sp,#4] @0x68528 — el
  callee solo usa 4 args). tipo 5 @0x685cc: igual con 0x1c/0x20 y
  print 0xf. tipo 1 @0x68570: isBoss (bl 0x57778) o getEnemyType
  (bl 0x6b44c) != 0 -> return; decideRunByRandomRate(v) (bl 0x7bb80)
  == 0 -> setUnitStatus(target,5) (bl 0x68df0) @0x68598, si no
  setBaseWeaponEffect(target,0x22) (bl 0x57712) @0x6858e. Retorno:
  r0 = param_1, r1 = blade_tbl (pop {r0,r1,r2,...} con sp+4
  sobreescrito).
- **getActiveSkillDetailDataIndex @0x669b8**: tabla *(0x897f0), id
  s16 @0, stride 0xe; 63 comparaciones (r0 != 0x3f @0x669d0: filas
  0..62); -1 si no esta.
- **getPassiveSkillDetailDataIndex @0x669e0**: tabla *(0x897f8), id
  s8 @0 (ldrsb @0x669ec), stride 5; 35 comparaciones (r0 != 0x23);
  -1 si no esta.
- **getSkillDetailDataValue @0x6757c**: tipo = s8
  skill_type[idx*0x1a] (tabla *(0x895cc)) @0x67588-8e. tipo 0:
  i = getActiveSkillDetailDataIndex(idx) (bl @0x67598, r0 = idx);
  i < 0 -> 0; fila = *(0x897f0) + i*0xe; retorno base*s16@6 + s16@8.
  tipo 1: i = getPassiveSkillDetailDataIndex(idx); i < 0 -> 0; fila =
  *(0x897f8) + i*5; retorno base*s8@1 + s8@2 (@0x675d0-da, asrs).
  otros -> 0.

Divergencias defensivas (documentadas): guard idx < 0 en
getSkillDetailDataValue y getBladeSkillValue (el asm leería OOB);
tablas NULL = no-op neutral (buscador sin match, bdv -> 1).

Golden: `tests/blade_test.py` (28 escenarios CLI, espejo Python
independiente): bdv (negativo/lvl0/base/mejoras/saturacion u8), bsv
(tipos 0/1/2/5/3/4/6/0xffff), eff (sin match, tipo 2 con clamp, tipo
5, tipo 1 con boss/etype/run 0/run 1, tipo 3, ultimo match gana), gai
(fila 0/62/63/no presente), gpi, sdv (tipo 0 con indice -1, tipo 1
negativos, tipo 2, tipo -128). make 0 warnings; suite completa 0 FALLA.

Evidencia: asm 0x669b8..0x669f8, 0x6757c..0x675e0, 0x6809c..0x680c8 +
0x68158..0x681ae, 0x684cc..0x68510, 0x68518..0x685fa (Ghidra = ELF +
0x10000); scan BL con decodificador thumb BL (J1/J2/I1/I2) propio.

### 12.1 Getters de skill activa (u33, PORTADO 1:1)

- **getActiveSkillRequireMp @0x675f0**: tipo = s8 SKILL_DATA[id*0x1a]
  (tabla *(GOT 0x795cc) -> 0xe339e, 98 filas x 0x1a); tipo == 1 -> 0.
  i = getActiveSkillDetailDataIndex(id) (bl @0x675fa->0x669b8, r0 = id);
  i < 0 -> 0. mp = s16 ACTIVE_SKILL_DETAIL_DATA[i*0xe + 2] * lvl +
  s16 @4 (@0x6761e-28). Si (s8)mySkillLevel[0x4c] > 0 (mySkillLevel
  *(GOT 0x795ec) -> 0x11c37f, 98 B .bss): add = (s8)addSkillLevel[0x4c]
  (addSkillLevel *(GOT 0x797ec) -> 0x11c31d, 98 B .bss);
  v = getSkillDetailDataValue(0x4c, my+add) (bl @0x6764e, r0 = 0x4c
  fijo); mp += (mp*v)/-100 (blx __aeabi_idiv @0x67658 con r1 = -0x64,
  division truncante). Sin nivel de la skill 0x4c no hay descuento.
- **getActiveSkillDetailDataTotalCounter @0x6772c**: flag = u8
  SKILL_DATA[id*0x1a + 4]; flag == 0 -> 0; tipo = (s8)u16 @0; tipo == 1
  -> 0. i = getActiveSkillDetailDataIndex(id); i < 0 -> 0. cnt = s16
  ACTIVE[i*0xe + 0xa] * lvl + s16 @0xc (@0x57762-6c); flag != 1 -> cnt.
  flag == 1: mismo descuento con la skill 0x4e (mySkillLevel[0x4e] +
  addSkillLevel[0x4e], v = getSkillDetailDataValue(0x4e, my+add), cnt
  += (cnt*v)/-100 @0x57796-a4). Callers: ninguno via BL Thumb (UI de
  skills no portada).
- **getMovingSkillIndex @0x66a04**: busca id (s8) en MOVING_SKILL_DATA
  @0xdd00c (130 B = 26 filas x 5, id s8 @0, tabla *(GOT 0x79bcc),
  valor estatico en fichero); devuelve el indice 0..25 o -1. Sin
  callers via BL.

Globals nuevas (docs/globals.md): punteros GOT 0x795cc (SKILL_DATA),
0x795ec (mySkillLevel), 0x797ec (addSkillLevel), 0x79bcc
(MOVING_SKILL_DATA); mySkillLevel/addSkillLevel en .bss (runtime;
NULL en el port = nivel 0, estado inicial).

Golden: `tests/blade_test.py` +7 escenarios (arm tipo1/basico/desc,
atc flag0/basico/desc, gmi ok/miss); espejo Python independiente con
tdiv. gamedata_test valida MOVING_SKILL_DATA contra el ELF (77
tablas). make 0 warnings; suite completa 0 FALLA.

- **getBladeSkill @0x68608** (u34): prologo (s8)*unitIndexCount <= 1 ->
  0 (unitIndexCount *(GOT 0x794c4) -> 0x111818, 3 B .bss). id = s16
  unitIndex[1][2] (unitIndex *(GOT 0x79318) -> 0x11181c, 480 B .bss:
  array de punteros a unidad; charIdx u16 @2). Busca en blade_tbl la
  ULTIMA fila con id s16 @2 == id (6 filas, stride 0xa; el loop corre
  las 6 sin cortar); sin match -> 0; tipo u16 @8 != type -> 0; si no
  (s16)getBladeSkillValue(fila) (bl @0x68662). Callers: 6 via BL
  (0x30328, 0x51bce, 0x51e60, 0x52c6e, 0x550c2, 0x550cc ELF; UI/juego
  sin portar: sin wiring). Golden: bsk x5 (count1/match/tipo/miss/last).

### 12.2 searchCloseTarget @0x5bb3c (u35, PORTADO 1:1)

`unsigned char *combat_search_close_target(env, origin)` en combat.c
(combat_search_close_target). Devuelve ptr a unidad del pool o NULL.

- side = s16 origin[0xa6] (ldrsh @0x4bb56 sobre origin + *0x1e0:
  `directPoint[(s8)origin[0]] + 0xa4` + ldrsh r1=2 -> 0xa6). side == 1 ->
  lista base (unitIndex, count = (s8)unitIndexCount[0]); resto ->
  lista enemigos (unitIndex + 0xa0, count = (s8)unitIndexCount[1]).
  Mismo reparto que searchCloseTargetInsideRange @0x5bbe8.
- best_d init = 0xf4240 (1000000, literal @0x4bbe4) = COMBAT_INIT_RANGE2.
- Por candidato array[i] (ldr [r4] @0x4bb8c): slot vacio si (s8)u[0] ==
  -1 (ldrsb + adds #1 + beq @0x4bb8e-94; mas estricto que el
  `>= 0x80` de insideRange); estado (s8)u[0x96] == 4 -> skip.
- d = closeUnitBetween(origin, u) (bl @0x4bba6 -> 0x47b52; r0 = origen,
  r1 = candidato cargado en la cabeza del bucle); d < best_d ->
  best = (s8)u[0], best_d = d.
- best < 0 -> NULL; si no directPoint + best*0x1e0 (lsls #4 / subs /
  lsls #5 = best*480 @0x4bbc8-d0).

Globals: reutiliza directPoint *(0x1119fc), unitIndex *(0x11181c),
unitIndexCount *(0x111818) (ya en docs/globals.md; sin global nueva).
Callers: 0 via BL Thumb (scan completo del ELF); los 9 usos del pdc
(attackEnemyUsingSkill, updateChaseEnemyPos, hitWeaponAttack,
setUnitAttackDirection, updateMovingToEnemyPos, setSummonBuff,
setSkillAllAffectedBuff, updateGolemCanonPos) llegan por zonas sin
portar; sin wiring hoy. Divergencia host 64-bit: entradas de lista de
4 B con pool-idx (ver unitpool.c).

Golden: `tests/attack_test.py` +5 escenarios S1-S5 (find=2 con src=:
enemigo cercano/lejos, status 4, slot vacio u[0] = 0xff); espejo
independiente sim.search_close con listas base/+0xa0 y counts[0]/[1].

### 12.3 Pool de objetos de skill (u36, PORTADO 1:1 en skill.c)

Globals (.bss, resueltos con pc-relative): pool *(0x89e38) -> 0x1e8b04
(50 records de 0x5c = 0x11f8 B; dword 0 = idx asignado o -1), counts
*(0x89e3c) -> 0x1e8a3c (u32 por record), contador activo *(0x89e40) ->
0x1e8a38 (int), byte *(0x89e44) -> 0x1e8a37; y el byte de mapa
*(0x89afc) -> 0x11018c. Struct SkillObjEnv (NULL = no-op neutro).

- **initSkillObject @0x7b838**: memset(pool, 0, 0x11f8) (blx @0x6b84a
  ELF) y por record dword0 = -1 (str r6 = -1 @0x6b85a) + counts[i] = 0
  (stm r3!, {r5=0}); active = 0 (str @0x6b86c), flag = 0 (strb
  @0x6b874). Tamano literal 0x11f8 (pool @0x6b87c ELF).
- **getSkillObject @0x7b88c**: primer record con dword0 < 0 (cmp/bge
  @0x6b898-a ELF); lo marca con su indice (str r2, [r1, r2*0x5c]) y
  devuelve el record; 0 si los 50 estan ocupados (cmp r2, #0x32).
  Caller: spawnMyUnit @0x7b8b8 (bl 0x6b8c2 ELF; zona sin portar).
- **releaseAllSkillObjects @0x7b928**: igual que init pero SIN memset
  (caller: clearAllUiEffects @0x5b4ca, bl 0x4b4ca ELF).
- **getCurrentSkillCount @0x7b974** / **getPstSkillObject @0x7b984**:
  devuelven el int activo / el puntero a counts; 0 callers via BL.
- **checkCanUseSkillMap @0x5f440**: devuelve *(u8*)*(0x89afc) (4
  instrucciones); callers UI skills + useSlot @0x5f548.

Golden: `tests/skill_test.py` +9 escenarios so_* (get sin libres/
primero/segundo/ultimo, init/rel con semilla sucia, cnt/pst/cu) con
espejo SkillObj independiente. CLI `skobj <fn>` con semillas f=/c=/a=/
b=/cu= y dump R/CNT/FL.

### 12.4 Prints de dano/critico (u37, PORTADO 1:1 en hud.c)

Globals (.bss): pool de dano *(0x8996c) -> 0x11009c (20 records de
0xc = 0xf0 B) y pool de criticos *(0x89970) -> 0x110024 (10 records de
0xc = 0x78 B). Record: [0]=tipo (0xff libre), [2]=x s16, [4]=y s16,
[6]=ttl u8, [8]=valor u32. Struct HudPrintEnv (NULL = no-op neutro).
El dibujo (drawDamagePrint @0x567c8 / drawCriticalPrint @0x58c50)
queda como hook de presentacion (faltante visual).

- **setDamagePrint @0x566c0**: primer record con [0] > 0x7f; [2] = x,
  [4] = y - 0x28 (y - 0x14 si tipo 2/4/7/9), [6] = 8 (5 si tipo 9),
  [8] = valor.
- **updateDamagePrint @0x56734**: barrido que CORTA en el primer
  (s8)[0] < 0; y -= 6 salvo tipo > 9 o bit de la mascara literal
  0x301 (tipos 0/8/9 no suben, DAT @0x467c4 ELF); ttl--; si el u8 baja
  con high bit -> libera ([0] = 0xff) y desplaza la cola (copia de
  0xc SIN los bytes de padding 1/3/5/7), ultimo record [0] = 0xff
  (pool[0xe4]).
- **initDamagePrint @0x56b80 / initCriticalPrint @0x56b68**: [0] = 0xff
  en 20/10 records; initDamagePrint encadena initCriticalPrint
  (bl 0x46b78 ELF).
- **setCriticalPrint @0x56ba0**: como setDamagePrint pero sin ajuste
  de y y ttl = 10.
- **updateCriticalPrint @0x56bd4**: como updateDamagePrint sin mascara
  ni ajuste de y; cola hasta el record 8, pool[0x6c] = 0xff.

Wiring rayapp (u37): cenv_print llama hud_set_damage_print sobre
pools estaticos (g_printenv) y hud_init_damage_print en el arranque
(sustituye al placeholder DMG %d del HUD).

Golden: `tests/hud_test.py` +11 escenarios dp_* (dset tipos 1/2/9,
lleno, dupd mascara/fijo/shift/cascada, init, cset, cupd) con espejo
PrintPool independiente. CLI `dprint <fn>` con semillas d=/c= y dump
D/C.

### 12.5 hitTargetByLauncher @0x62560 (u38, PORTADO 1:1)

`void skill_hit_target_by_launcher(const SkillEnv *env, int px, int py,
int range2, int fly)` (skill.c). Asm @0x52560 ELF:

- count = (s8)unitIndexCount[1] @0x52574 (via *(GOT 0x894c4) ->
  0x111818): numero de enemigos.
- atacante = units[unitIndex[0]] @0x52576-7e (via *(GOT 0x89318) ->
  0x11181c): el lider (slot 0 de la lista base).
- enemigos: unitIndex + 0xa0, u32 pool-idx por entrada.
- Filtro por enemigo: slot vacio ((s8)u[0] == -1) o muerto
  (u[0x96] == 4) se salta.
- withinRange(px, py, u.x@0x92, u.y@0x94) <= range2
  (bl 0x47ad8; cmp r0, r2; bgt skip @0x525b6-ba) -> normalHitUnit(att,
  u) (bl 0x51634) + flyMeToTheMoon(att, u, fly) (bl 0x4778c, r2 =
  [sp,#8] = 4o arg).

Quirk del binario: NO hay chequeo de null de los hooks (se invocan
siempre); el port los hace no-op neutros por convencion. Los hooks
normalHitUnit/flyToTheMoon ya existian en SkillEnv (misiles u3).

Golden: `tests/skill_test.py` +5 escenarios htl_* (en radio, fuera de
radio, status 4, slot vacio, count 0) con espejo Htl independiente.
CLI `skill htl` con semillas cu=/ui=I:V/px=/py=/r2=/fly= y u= para los
records de unidad.

getBossStatusGuardOff @0x6c068 (u38): `int
boss_get_status_guard_off(const unsigned char *flag)` (boss.c). Asm
@0x5c068 ELF: 4 instrucciones, devuelve el byte *(0x11c43f) via
*(GOT 0x89c9c). NULL = 0 por convencion del port.

### 12.6 getRotateDirection @0x70dfe (u39, golden)

Ya portado como `move_rotate_direction(dir, step)` (move.c, wrap 0..7).
Se anade golden directo: CLI `skill rdir rd=<dir> rn=<delta>` ->
`RDIR %d`, con 10 casos en `tests/skill_test.py` (wrap +, wrap -,
(s8) truncado, idempotencia). Espejo: normalizacion (dir+delta) a
0..7 con aritmetica de char (mismo contrato que @0x60dfe ELF).

### 12.7 hitElementDamage @0x57664 (u40, PORTADO 1:1)

`int combat_hit_element_damage(int a, int b, int c, int d, int elem)`
(combat.c). Asm @0x47664 ELF: el elemento es el 5o argumento (byte con
signo en [sp,#0xc]); jump table via `__gnu_thumb1_case_uqi`
(bl 0x6e990) sobre (elem - 1) con rango 0..3:

- 1 -> a * 3, 2 -> c * 3, 3 -> b * 3, 4 -> d * 3, resto -> 0
  (r5 = 0 por defecto y bhi del rango).

Nota: el orden de casos NO es (a,b,c,d) secuencial; 2 y 3 estan
cruzados en el binario (r2 = 3er arg, r1 = 2do arg).

Golden: `tests/attack_test.py` +7 escenarios helem_* (4 elementos,
default 0 y 5, negativo). CLI `helem <a> <b> <c> <d> <elem>`.

### 12.8 Buffs de unidad: updateSkillBuff @0x67dd8 (u41, PORTADO 1:1)

- **initBuffStruct @0x7ba6c** (ELF 0x6ba6c, 7 instr): `skill_init_buff`
  (skill.c) — [0] = 0, [4] = -1, [8] = 0. Nota: ya existia como static
  en mystat.c (initUnitAllBuffInfo u?); skill.c aporta la copia publica
  para el par update. Mismo cuerpo 1:1.
- **updateBuffStruct @0x7ba7a** (ELF 0x6ba7a, 16 instr):
  `skill_update_buff` — si [0] != 0: cnt ([4] i32)++; si cnt >= max
  ([8] i32) -> initBuffStruct. (bl 0x6ba6c @0x6ba8e).
- **updateSkillBuff @0x67dd8** (ELF 0x57dd8, 34 instr):
  `skill_update_buffs(u, delete_pet)` — barrido con stride 0xc:
  11 records @+0xdc (bl 0x6ba7a x11 @0x57de0-f0), 6 records @+0x160
  (@0x57df8-34: si [0] != 0 y [0x164+i] == [0x168+i] - 1 ->
  deletePet(i) (bl 0x5bd10 @0x57e1c) ANTES del update) y 4 records
  @+0x1a8 (@0x57e36-50). deletePet @0x6bd10 queda como hook
  (`void (*)(int idx)`) fuera del modulo (toca unit pool global).

Golden: `tests/skill_test.py` +4 escenarios buff_* (init, upd, upd
con expiracion, upd inactivo, unit con DELPET). CLI
`buff <init|upd|unit> [b=OFF:VAL[:W]]... [n=TICKS]` con dump de los
21 records (B <grupo><i> <activo> <cnt> <max>) y linea DELPET.

### 12.9 set/getWeaponEffectDataIndex @0x76d50/0x76d60 (u42, PORTADO 1:1)

`void combat_set_weapon_effect_data_index(unsigned int *slot, int v)` /
`int combat_get_weapon_effect_data_index(const unsigned int *slot)`
(combat.c). Asm: set = 4 instr (str @0x66d56), get = 4 instr (ldr
@0x66d66); ambos via *(GOT 0x79da4) -> int @0x7f694 (.data, valor
inicial 0; vecinos 0x7f690 = 3, 0x7f698 = 1: tabla de efectos).

Golden: `tests/attack_test.py` +4 casos weff_*. CLI `weff <v>`.

### 12.10 setWeaponDamageEffect @0x58d38 (u43, PORTADO 1:1)

`void combat_set_weapon_damage_effect(const CombatEnv *env,
const unsigned char *stats, const unsigned char *fx,
const unsigned short *wtype_tbl, const unsigned char *effbit_tbl,
int kind, int elem)` (combat.c). Asm ELF 0x48d38..0x48fa8 (190 instr;
jumptable via __gnu_thumb1_case_uqi inyectado por Ghidra).

- `stats` (param_1): record de stats i32; `fx` (param_2): record con
  resistencias s16 (0x66/0x64/0x68/0x6a) y x/y (0x92/0x94).
- kind (param_3) == 0 -> stats 0x58/0x54/0x5c/0x60; resto ->
  0x48/0x44/0x4c/0x50. elem (param_4) == 0 -> auto: cada stat se escala
  v + v*r/-300 (DAT_00058fa0 = 0xfffffed4, trunc) y gana el maximo
  (a<1 -> 0; luego b/c/d estrictos -> 4/1/2; si ninguno supera -> 3).
- eff = (s16)wtype_tbl[kind==0 ? 0xd4 : 0x9f] (ldrh+asrs @0x48d56;
  *(GOT 0x795c0) -> 0x11e872, .bss runtime: offset 0x13e = record 3
  campo 0 y 0x1a8 = record 4 campo 0 del inventario de equip, stride
  0x6a); eff < 0 -> return.
- bit = (u8)effbit_tbl[eff*9] (ldrb @0x48e34; *(GOT 0x792e0) ->
  0xeeaf0, byte 0 del record de 9; bit > 8 -> return); mask = 1<<bit.
- Grupos: mask & 0x180 (bits 7/8) -> y exacto, tipos 9 / 0xd / 0x13 /
  0xc / 0x12 (elem 0/1/2/3/4); mask & 0x70 (bits 4-6) ->
  setShake(4,4) + y-0xf, tipos 8 / 0xd / 0x11 / 0xc / 0x10; mask & 0xf
  (bits 0-3) -> y-0xf, tipos 7 / 0xd / 0xf / 0xc / 0xe; sin bit ->
  return. Cierre: createParticleObject(x, y, 1, type, 0) (hooks
  particle/set_shake del env; NULL = no-op neutro).
- Sin llamadores BL directos en el binario (se invoca via puntero;
  literal 0x48d39 en la tabla de descriptores @ELF 0x5b18). Cableado
  real llegara con skillHitUnit @0x62818 (u44).

Golden: `tests/attack_test.py` +24 casos wdeff_* (grupos A/B/C con t2
real 0xeeaf0 y sinteticos, auto-deteccion kind 0/1, resistencias con
division trunc, stats negativos, x/y negativos, eff<0, bit>8, sin bit,
param_1 nulo). CLI `wdeff <kind> <elem> <stats_hex> <fx_hex> <t1_hex>
<t2_hex>` (stats_hex "0" = record nulo).

### 12.11 skillHitUnit @0x62818 (u44, PORTADO 1:1)

`void combat_skill_hit_unit(CombatEnv *env, const struct BladeEnv *benv,
unsigned char *attacker, int skill, int detail_base, unsigned char
*target)` (combat.c). Asm ELF 0x52818..0x531a0 (449 instr). Dano de
skill activa: gates, esquiva, punteria, buffs 0x2d..0x53, detalle de
skill, elementos, absorb/barrera, muerte/survive y tail del heroe.

- Gates (0x52830..0x52866): `(s16)u1[2] < 0`, `(s16)u2[2] < 0`,
  `(s16)u2[0xa6] == 2` (NPC), `(s8)u2[0x96] == 4` (muerto) -> return.
- hero = `u1[0] == leader_idx` (isHeroUnit @0x68d48); nonhero invierte.
- Esquiva no-heroe (0x5287c..0x528d0): local_28 = `(s16)u1[0xa6] == 0`;
  gate global `*(int*)0x11bba8 > 0` -> print 7 (px-0xf); eff =
  `(s16)combo_unit[0x1a8]` (el mismo slot que u43; GOT 0x795c0 ->
  0x11e872), GUARD `eff >= 0` verificado en asm (`cmp r3,#0; blt
  0x528d0` @0x528a6-aa); si `tbl9[eff*9] == 9` (ldrsb, GOT 0x792e0 ->
  0xeeaf0) -> rate = `(s16)u2[0x80] / 2` trunc (`lsrs #31; adds; asrs
  #1` @0x528c2-c8). hero: rate 0. decideRun(rate) consume RNG SIEMPRE;
  cierto -> print 7.
- Punteria (0x528ec..0x529ba, solo local_2c = local_28|hero != 0 y
  getEnemyType(u2) != 3): diff = `(s16)u2[0x90] - (s16)u1[0x90]`;
  escalera diff<1 -> acc, <4 -> -10, <7 -> -0x1e, <0xb -> -0x32, else
  -0x5a; clamps (>0x5f -> 0x5f; <5 -> 5); decideRun(acc): cierto y
  !canBossDamage (boss_damage_status NULL -> 1) -> print 7; falso ->
  print 2 (ambos px-0xf).
- Stats base: local_40 = `(s32)u1[0x34]`, local_38 = `(s16)u2[0x70]`,
  iVar13 = `(s32)u1[0x38]` (0x529bc..).
- Buffs de ataque 0x2f/0x31/0x35 (checkActivatedSkillBuff u1; nivel
  skill_buff_lvl = hero ? (s8)my[k]+(s8)add[k] : 1): v =
  getSkillDetailDataValue(k, lvl); iVar13 += iVar13*v/100 y local_40 +=
  local_40*v/100 (division trunc).
- 0x37 (0x52e00 aprox): idx = getUnitAffectedBuffIndex(0x37)
  (bidx[0], s8; -1 si tabla NULL -> u[0x19c] espejado); si
  `u1[idx*0xc+0x1a8] != 0` y nivel no-heroe: v; ambos += v/-100.
- 0x51 (heroe): nivel my+add > 0 y `(s32)u1[0x1c] < max*40/100` ->
  ambos += v/100.
- Defensa 0x30/0x32 (checkActivatedSkillBuff u2, nivel no-heroe):
  local_38 += local_38*v/100. 0x38 (byte u2[idx*0xc+0x1a8], nivel
  heroe): local_38 += v/-100. 0x3c: idem y `getBladeSkillValue(4) > 0`
  -> local_38 += bs/-100.
- 0x52 (no-heroe): si u2 es heroe, nivel = my+add; nivel <= 0 -> skip;
  si `(s32)u2[0x1c] <= max*40/100` -> local_38 += v/100.
- 0x2d (0x52cf0..0x52d2c): si activo en u1 con nivel heroe,
  decideRun(v) cierto -> local_3c = iVar13; falso -> local_3c =
  `(iVar13 + local_40) >> 1` (asrs, floor); inactivo -> media.
- Detalle de la skill (0x52d30..3e): v = getSkillDetailDataValue(skill,
  detail_base); local_40 = local_3c * v / 100 (trunc).
- 0x53 (heroe, 0x53170..0x5318e): r4 = `(s16)skill_party_stat`
  (0x11c57e, GOT 0x797c0); nivel > 0 y hp < max*40/100 -> r4 += r4*v/100;
  local_40 += local_40*r4/500 (0xfa<<1, asm 0x53186).
- Fluctuacion (0x52d96..9e): dmg = 1; si `u2[0x6c] == 0` -> dmg =
  local_40 + getfluctuantNumber(local_40/20) - local_38; dmg <= 0 -> 1.
- Elementos (0x52dbc..0x52e34): stat_pair_mode (0x11c574, GOT 0x79b48)
  0 -> e = u1 0x48/0x44/0x4c/0x50, resto -> 0x58/0x54/0x5c/0x60;
  sp10 = dmg + elementDamage(e, resistencias s16 u2 0x66/0x64/0x68/
  0x6a, divisor -300).
- 0x34 ABSORBE (0x52e36..0x52f16): si activo en u2 y decideRun(v):
  `u1[0x1c] -= sp10` (robo); print tipo hero?1:0 en (u1.x, u1.y) con
  sp10; si u1 muere y status != 4: heroe -> mapid != 1 ->
  setGameStatus(5); no-heroe !boss -> getReward + putEvent(2,0xb,7,
  (s16)u1[2]); setUnitStatus(u1, 4); efecto 0xb0 (frame primero) y
  return.
- 0x36 BARRERA (0x52f18..0x52f9c): si activo en u2 y `(s32)u2[0x24] >
  0` y decideRun(v): absorbe en u2[0x24] (u32, un solo `str`:
  parcial resta, total store 0 y barrier = 0); efecto 0xb2; el print
  muestra sp10 completo. Print tipo: hero -> 0; resto -> local_28 ? 0
  : 1.
- Muerte (0x52fa0..0x5308e): `u1[0xa0]` u16 = 0; atacante enemigo
  (local_2c == 0): u2 heroe y mapid != 1 -> setGameStatus(5);
  setUnitStatus(u2, 4). Party: status != 4 -> !boss -> getReward +
  putEvent(2,0xb,7,(s16)u2[2]); setUnitStatus(u2, 4).
- Survive (0x53090..0x53114): `u2[0xb8]` u16 = 6 (strh) y `u2[0xbe]` =
  (s8)u1[0x11] (strh); enemigo: status 0xb -> return; setUnitStatus(u2,
  5). Party: !boss -> et(u2) == 0 -> status 5; mapa tipo 6
  (`MAP_DATA[mapid*0x24] == 6`, GOT 0x79508 -> 0xbe2d6) y et(u2) == 4
  y searchAndSetEnemyTarget(u2, 1, *(int*)0x7cd78 = 0x3e04, GOT
  0x79b64) -> status 3; sfx = `(s16)skill_use_tbl[skill*0x1a+0xa]`
  (GOT 0x795cc -> SKILL_DATA 0xe339e) >= 0 -> play(sfx).
- Tail del heroe (0x5312e..0x53184): pick byte 0x110a39 (GOT 0x7938c):
  si `(s8)*pb < 0` y u2 status 4 -> skip; si `>= 0` y roster unit
  (`0x1119fc + (s8)*pb*0x1e0`, GOT 0x7935c) vivo y et == 1 -> skip;
  resto `*pb = u2[0]`; `*pb < 0x80` -> byte 0x110a38 (GOT 0x79390) =
  0x14.

Globals nuevas (docs/globals.md): 0x11c57e (skill_party_stat),
0x11bba8 (miss-gate, GOT 0x79320), 0x10ee20 (max-dmg por kind, GOT
0x79270), 0x110a39/0x110a38 (pick/gate bytes), 0x110efe (curFieldMap,
GOT 0x79324: gate mapid != 1), 0x7cd78 (rango de search, GOT 0x79b64),
0x795cc (SKILL_DATA: sfx s16@+0xa).

Golden: `tests/attack_test.py` +55 casos skhit_* (4 gates, miss-gate,
esquiva con rate trunc/eff<0/fija, punteria escalera+clamps, dano base
con detalle, invulnerable, clamp 1, elementos ambos stat_pair_mode,
negativos con fluct trunc, buffs 0x2f/0x31/0x35/0x37/0x51/0x30/0x32/
0x38/0x3c/0x52/0x2d/0x53 con selectores heroe/no-heroe y gates de hp,
absorb con muerte heroe/enemigo/mapid, barrera parcial/rota/decide 0,
muerte heroe/enemigo/boss, flinch b8/be, survive status 0xb y
enemigo, mapa tipo 6 + et 4 con search a6 0/1, SFX positivo/negativo,
tail write/skip/pick negativo y maxdmg). CLI `skhit <skill> <base>
[flags]` (a=/t=/seed=/set=/herostat=/missgate=/kindbyte=/pick=/
range2=/mapid=/mtype=/spmode=/leader= y tablas hex t9/combo/skilluse/
bidx/my/adl/st/ad/pd/bt/lv/sl/bn). Espejo independiente en Python
(SkitSim + skhit_mirror) con el mismo LCG.

## 13. skill.c: useSkill @0x67674 (u45, PORTADO 1:1)

`int skill_use(const SkillUseEnv *env, const struct BladeEnv *benv,
unsigned char *u, int skill)` (skill.c/skill.h). Asm ELF
0x57674..0x5770c (48 instr; Ghidra 0x67674). Hook `make_skill_effect`
(modela makeSkillEffect @0x66cd0, aun no portada -> u46; NULL = no-op
neutro, igual que el resto de hooks del env).

- Evidencia de literales GOT (anchor r5 = 0x2282e + 0x57686 = 0x79eb4):
  SKILL_DATA kind -> slot 0x795cc -> 0xe339e (coincide con u44);
  my_lvl -> 0x795ec -> 0x11c37f; add_lvl -> 0x797ec -> 0x11c31d;
  pick_byte -> 0x79a78 -> 0x110a0c (DISTINTO del 0x110a39 de
  skillHitUnit, GOT 0x7938c); gate_byte_a -> 0x79368 -> 0x110f05;
  gate_byte_b -> 0x7936c -> 0x110f04.
- Gates de entrada: `(s8)u[0x96] == 0xb` -> return 0 (cmp/blt
  @0x57686..0x5769e ELF); `(s16)SKILL_DATA[skill*0x1a+4] == 1` ->
  return 0 (ldrsh + cmp @0x57690..0x5769e).
- Camino del heroe (`u[0] == leader_idx`, isHeroUnit @0x68d48): MP via
  getActiveSkillRequireMp (portada en blade.c, u33; tabla my/add con
  nivel s8 por skill): `mp > (int)u[0x24]` -> return 0 ANTES de
  escribir u[0x98] (asm bgt @0x576c0..0x5770a); resto con clamp a 0
  (camino de resta alcanzable solo con mp negativo, asm @0x576c6..ca).
- Escrituras comunes: `u[0x98] = (u8)skill` (strb @0x576cc);
  `*0x110a0c = u[0]` (strb @0x576da via *(GOT 0x79a78)).
- No-heroe: return 0 tras las escrituras (el skill queda "armado" en
  u[0x98]/pick pero sin cambiar status).
- Heroe (continua): si `(s8)*0x110f05 != 8` -> ambos bytes gate = 8,
  orden 0x110f05 primero (strb @0x576f2) y 0x110f04 despues (strb
  @0x576f8); `setUnitStatus(u, 0xb)` (bl 0x58df0; port unitstat.c:
  reset u16@0xac si cambia, status escrito, is_hero -> pause_byte=0);
  `makeSkillEffect(u)` (bl 0x56cd0 -> hook); return 1 SOLO en este
  camino.

Globals nuevas (docs/globals.md): 0x110a0c (pick byte de useSkill, GOT
0x79a78), 0x110f04 (gate byte_b, GOT 0x7936c); 0x110f05 (gate byte_a,
GOT 0x79368) ampliada con el uso de useSkill. my/add lvl ya estaban
documentados en la seccion 12.1 (0x11c37f / 0x11c31d via GOT
0x795ec/0x797ec).

Golden: `tests/attack_test.py` +11 casos usk_* (gate casting 0xb,
gate kind==1, MP insuficiente/exacto/suficiente, MP con nivel 2,
descuento 0x4c del active row, no-heroe con PICK/U98 escritos y RC 0,
gates set/ya-8, pick byte previo). CLI `useskill <skill> [flags]`
(a=/set=/leader=/pick=/gatea=/gateb=/skilluse=/my=/adl=/st=/ad=; hooks
`usk_set_status` -> STATUS y `usk_make_effect` -> SKILLEFFECT; salida
RC/MP/U98/PICK/GATES). Espejo independiente en Python (UskSim +
usk_mirror + usk_require_mp copia propia de require_mp con descuento
0x4c).

## 14. skill.c: makeSkillEffect @0x66cd0 (u46, PORTADO 1:1)

`void skill_make_effect(const SkillFxEnv *env, unsigned char *u)`
(skill.c/skill.h). Asm ELF 0x56cd0..0x56d70 (48 instr; Ghidra
0x66cd0). Env `SkillFxEnv` con SkillObjEnv (pool u36), tablas y hook
`play` (NULL = no-op neutro).

- Evidencia de literales GOT (anchor r5 = 0x227ec + 0x56ce6 = 0x79ed2;
  convencion base = lit + instr_siguiente_del_add): SKILL_DATA ->
  slot 0x795cc -> 0xe339e; tbl0x12 -> 0x79bf8 -> 0xd9a66; moving ->
  0x79bcc -> 0xdd00c; boom dir -> 0x79490 -> 0x7d8c0; multiobj ->
  0x79bd0 -> 0xd91a8; contador -> 0x79e40 -> 0x1e8a38; array ->
  0x79e3c -> 0x1e8a3c.
- skill = (s8)u[0x98] (ldrsb @0x56cd4); count =
  getMultiObjectCount(skill) @0x66a28: tabla 4 x {s16 skill, s16
  count} stride 8 (ldrsh @0x56a38), fallback 1 (movs r0,#1
  @0x56a4a); midx = getMovingSkillIndex(skill) @0x66a04: 26 filas de
  5 B, byte 0 como s8 (ldrsb @0x56a10), -1 si no esta (rsbs
  @0x56a1e). PORT UNICO en skill.c; blade_get_moving_skill_index
  delega (u33).
- sfx = (s16)SKILL_DATA[skill*0x1a+8] (ldrsh @0x56cf8): OJO +8, no
  +0xa como el sfx de skillHitUnit (u44, campo distinto de la misma
  tabla); >= 0 -> play(sfx, 0) (bl 0x58a20).
- Loop i en 0..count-1: dir = getDivideDirection((s8)u[0x97], count,
  i) @0x70e16 (ELF 0x60e16): si count == 3, dir = (dir+1)&0xff y paso
  3 (@0x60e20..26); si no paso = 8/count (__divsi3 @0x60e4e, trunc);
  suma (idx >= 0 ? idx : 0)*paso (mvns/asrs #31/ands @0x60e28..2e) y
  envuelve a 0..7 con aritmetica de char (@0x60e32..48).
- objeto = createSkillObject(x, y, dir, skill, caster, p6) @0x7b8b8
  (ELF 0x6b8b8): record via getSkillObject (bl 0x6b88c, u36); lo
  anade al array con el contador (gate < 0 @0x6b8d2 y nuevo > 0x32
  @0x6b8e4 -> NULL, con el contador YA incrementado y el record
  marcado); inicializa +4 skill, +8 caster, +0xc dir, +0xd 0,
  +0x10/0x14 y +0x20/0x24 x/y, +0x28 -1, +0x2c p6, +0x30 0 (byte) y
  +0x34..+0x58 -1 (10 words, loop @0x6b90e..16). x/y = (s16)u[0x92]/
  u[0x94] (ldrsh @0x56d24/8), caster = (s8)u[0] (ldrsb @0x56d2c),
  p6 = (s16)tbl0x12[skill*0x12] (ldrsh @0x56d38). Los args de pila
  del asm son +0x20 = caster y +0x24 = p6 (el pdc de Ghidra los
  desplaza una posicion).
- objeto NULL -> corte del loop (beq 0x56d6e); obj[0xd] = (u8)i
  (strb @0x56d48); si midx >= 0 y moving_tbl[midx*5+3] == 2 (ldrb
  @0x56d5a; solo el skill 2 en la tabla real) -> setBoomerangInitPos
  @0x66c94 (ELF 0x56c94): d = rotate(dir, 1) (bl 0x60dfe; paso 0x96,
  o 0x69 si d < 0, lsls #31/bpl @0x56ca2..a6); +0x18 = +0x10 +
  paso*(s8)tbl[d*2] y +0x1c = +0x14 + paso*(s8)tbl[d*2+1] (GOT
  0x79490 -> 0x7d8c0, pares s8 dx/dy).

Globals nuevas (docs/globals.md): 0x79bf8 (skillDescTable 0xd9a66,
fila ya existente ampliada con el uso como p6), 0x79bd0 (multiobj
0xd91a8), 0x79490 (dir de boom 0x7d8c0). 0x1e8a38/0x1e8a3c (u36)
ampliadas con el uso de createSkillObject; 0xdd00c (A3 u33) igual.

Golden: `tests/attack_test.py` +15 casos skeff_* (basico, multiobj
real con skills 5/37/40/43 count 8, fallback count 1, count 3
sintetico con dir+1 y paso 3, dir negativa con wrap char (255 -> 7 y
count 3 -> 0,3,6), sfx < 0 sin SFX, boom con tabla real de 26 filas
(skill 2, byte@3 = 2) y dir 3/6, no-boom (skill 5, byte@3 = 0), pool
lleno busy=50, contador 0x32 (spill counts[50] -> pool[0] con
puntero), busy parcial, x/y/caster negativos, p6 por tbl0x12). CLI
`skilleffect <skill> [set=] [skd=/mo=/mv=/t12=/bdt=HEX] [busy=]
[cnt=]`; los globals del pool se mapean con mmap MAP_FIXED_NOREPLACE
en sus direcciones originales (0x1e8000..0x1ea000: flag 0x1e8a37,
contador 0x1e8a38, array 0x1e8a3c, pool 0x1e8b04) para que el valor
derramado por el desborde del array sea determinista y positivo como
en el binario. Espejo independiente en Python (SkeffSim +
skeff_mirror/skeff_create_object/skeff_divide_direction/
skeff_boomerang).

## 15. skill.c: movers de objetos de skill (u47, PORTADO 1:1)

Bloque de 10 funciones sobre los records de 0x5c del pool de objetos
de skill (campos usados: dword 4 = skill, byte 0xc = dir, 0x10/0x14 =
pos base x/y, 0x18/0x1c = pos actual x/y, 0x20/0x24 = pos de dibujo,
dword 0x28 = contador, dword 0x2c = limite, dword 0x34 = indice de
effect object):

- mathCos @0x6bc40 / mathSin @0x6bc68 (ELF 0x5bc40/0x5bc68): wrap de
  UNA vuelta (a < 0 -> a += 359 @0x6bc44..6; si no, a > 359 ->
  a -= 360, subs #0x69 + #0xff @0x6bc50..2) y return (s16)tbl[a]
  (ldrsh @0x6bc5c, offset a*2). Tablas: cos *(GOT 0x79e48) ->
  0xb7a8c, sin *(GOT 0x79e4c) -> 0xb77bc (360 s16, escala 1024;
  cos[0]=1024, cos[90]=0, sin[90]=1024). Port: `skill_math_cos` /
  `skill_math_sin` (tabla NULL -> 0 neutro).
- getEffectObjectUsingIndex @0x66bcc (ELF 0x56bcc): devuelve base +
  idx*0x2c (muls #0x2c @0x66bce; base = *(GOT 0x79d8c) -> 0x130a84).
  Port: `skill_get_effect_object` (devuelve puntero, no int).
- freeEffectObjectUsingIndex @0x66b68 (ELF 0x56b68): en el record
  escribe [0x24] = [0x28] - 1 (@0x66b74..8). NO marca el indice en
  el record (leak 1:1; el caller decide). Port:
  `skill_free_effect_object`.
- deleteMovingEffectObject @0x67074 (ELF 0x57074): gates
  (unsigned)(skill - 0x15) > 0x14 (@0x5707c), d = (s8)
  del_delay_tbl[skill - 0x15] (tabla 0x778d2, 21 s8; d == 0 out),
  rec[0x28] != d out, rec[0x34] < 0 out, effect object con dword
  8 < 0 out -> freeEffectObject(rec[0x34]). Reales de la tabla:
  skills 0x15/0x25/0x26/0x29 -> 12/15/18/12, resto 0. Port:
  `skill_delete_moving_effect_object`.
- updateBaseMovingPos @0x66d80 (ELF 0x56d80): gate skill == 0x1b &&
  rec[0x2c] - 4 <= rec[0x28] && rec[0x34] >= 0 ->
  freeEffectObject(rec[0x34]) y RETURN sin mover (@0x56d9c..a0, b
  directo al pop). Si no: desplazamiento comun. Port:
  `skill_update_base_moving_pos`.
- updateStraightPauseMovingPos @0x66ddc (ELF 0x56ddc): r =
  (rec[0x28] - delay) % 3 (idivmod @0x56dea, resto en r1) -> r > 0
  out (residuo con signo C: negativo NO corta); rec[0x28] >=
  rec[0x2c] - 3 out (@0x56df6); desplazamiento comun. Port:
  `skill_update_straight_pause_moving_pos`.
- updateRighthandRotationMovingPos @0x66e34 (ELF 0x56e34): d = 0; si
  (unsigned)(skill - 0x14) <= 0x16 -> d = (s8)rh_delay_tbl[skill -
  0x14] (tabla 0x778bb, 23 s8; lit 0x56eb0 + add pc 0x56e50 + #7);
  r = (rec[0x28] - delay) % d (idivmod con DIVISOR d @0x56e56, NO
  % 3 como straightPause; el pdc de Ghidra pierde ese arg) -> r > 0
  out; rec[0x28] >= rec[0x2c] - d out; desplazamiento ABSOLUTO
  (rec[0x20] = rec[0x10] + speed*dx @0x56e90, no +=) y giro
  rec[0xc] = getRotateDirection((s8)dir, 1) (bl 0x60dfe con r1 = 1
  @0x56ea2, wrap a 0..7). Reales: skill 0x14 -> d=2, 0x2a -> d=3.
  d == 0 (skill fuera de rango) no ocurre en el juego; el port
  evita la division (trata resto 0). Port:
  `skill_update_righthand_rotation_moving_pos`.
- updateBoomerangPos @0x66eb4 (ELF 0x56eb4): dy = rec[0x1c] -
  rec[0x14], dx = rec[0x18] - rec[0x10]; c = mathCos(-10) y s =
  mathSin(-10) (indices 349: 1005 / -195); rec[0x18] = rec[0x10] +
  ((dx*c - dy*s) >> 10) (@0x56ee6..ec) y rec[0x1c] = rec[0x14] +
  ((s*dx + c*dy) >> 10) (@0x56f04..c, reevaluando cos/sin como el
  asm); rec[0x20] += (nuevo 0x18 - viejo 0x20)/10 y rec[0x24] +=
  (nuevo 0x1c - viejo 0x24)/10 (idiv trunc @0x56f10/1e, viejos
  leidos ANTES de cada store). Port: `skill_update_boomerang_pos`.
- updateMeteorPos @0x67170 (ELF 0x57170): d = rec[0x28] - delay;
  d > 4 out (@0x5717a). d == 0: idx = (s8)rec[0xc]*2, rec[0x18] =
  rec[0x10] + speed*tbl[idx], rec[0x20] = rec[0x18] + 0xaa,
  rec[0x1c] = rec[0x14] + speed*tbl[idx+1], rec[0x24] = rec[0x1c] -
  0x8c (@0x5718c..aa). Resto (d != 0, INCLUIDO negativo):
  rec[0x20] += -(d*16) - d (= -17d @0x571ae..b6), rec[0x24] +=
  d*0xe y deleteMovingEffectObject(rec) (@0x571c4). Port:
  `skill_update_meteor_pos`.

Desplazamiento comun (base/straightPause/righthand): bit 0 del dir
(diagonal) -> speed = speed*0x46/100 (lsls #0x1f/bpl @0x56da2 + idiv
@0x56dac; NO es dir & 0x80); idx = (s8)dir*2 y rec[0x20] +=
speed*(s8)tbl[idx], rec[0x24] += speed*(s8)tbl[idx+1] con la tabla
de pares s8 *(GOT 0x79490) -> 0x7d8c0. GOT slots verificados: base
lit 0x56dd8 + 0x56dbc, straightPause lit 0x56e30 + 0x56e14,
righthand lit 0x56eb0 + 0x56e88, meteor lit 0x571cc + 0x5718a (todos
-> 0x79490).

NOTA de verificacion: el desensamblado previo de la sesion tenia 2
decodificaciones erróneas en righthand (asrs #0x17 en 0x56e80 cuando
los bytes crudos 00 16 dan asrs #0x18, y r1 = x+speed*dx en la
llamada a 0x60dfe cuando movs r1,#1 @0x56e94 deja r1 = 1); ambas se
re-verificaron byte a byte antes de transcribir.

Golden: `tests/attack_test.py` +36 casos skmv_* (base par/impar con
escala 70% en diagonales, dir 7, speed negativo, gate 0x1b con free
y return sin mover / ventana no alcanzada / idx < 0; straightPause
residuo/ventana/move y residuo negativo que NO corta; righthand
residuo/ventana, skill 0x2a (d=3), fuera de rango (d=0); boomerang
con cos(-10)/sin(-10) reales y aproximacion /10 con signos; meteor
init dir 1/5 (+0xaa/-0x8c), caida con delete disparado (cnt == delay
de tabla) y sin el, gate d>4 y d negativo; mathSin/mathCos wrap
negativo (+359), >359 (-360) y en rango; get/free effect objects y
deleteMovingEffectObject directo con sus 4 gates). CLI `skmove <op>
[flags]` con ops base/sp/rh/boom/met/sin/cos/geteo/freeeo/del,
tablas bdt= (con 16 B de margen previo con los bytes reales
0x7d8b0..f para indices negativos de dir), cos=/sin= (360 s16),
rh=/del= (s8) y eo= (4 records de 0x2c); set=OFF:VAL[:2|4] escribe
bytes/words/dwords del record. Espejo independiente en Python
(SkmSim + skm_mirror/skm_step/skm_delete/skm_boom/skm_met con tablas
reales COS_REAL/SIN_REAL/RH_REAL/DEL_REAL y modulo con signo C).

Siguiente (u48): movers con pool (updateMovingToEnemyPos @0x56f28,
updateUnitMovingForward @0x56f88, updateChaseEnemyPos @0x570b0,
updateGolemCanonPos @0x57268, updateShurikenAttakPos @0x57354;
updateRandomRotationMovingPos @0x571d0 usa RNG + static) +
dispatcher updateSkill @0x67bc4 + createSkillEffect @0x66b5c +
setSkillBuff @0x67b18 + attackEnemyUsingSkill @0x67418.

## 16. skill.c: movers con pool (u48, PORTADO 1:1)

Segundo bloque de movers (ELF 0x56f28..0x573de): 6 funciones que
ademas de desplazar el record tocan el pool de unidades (directPoint
*(GOT 0x7935c) -> 0x1119fc, records de 0x1e0), el board (fieldMap
*(GOT 0x79420) -> 0x116508) y la busqueda de objetivos
(searchCloseTargetInsideRange @0x4bbe8, ya portada en combat.c).
Firma comun: (rec, delay?, speed?) con unidad = pool + (u32)rec[8]*0x1e0.

- updateMovingToEnemyPos @0x56f28: R = 100 si isHeroUnit @0x58d48
  ((s8)unidad[0] == (s8)**(GOT 0x79318) lider, doble
deref @0x58d4e/54) sino *(GOT 0x791f8)
  (movs r3,#0x64 + bne @0x56f42..52); cnt = rec[0x28] - delay,
  cnt > 0 out (@0x56f54); t = searchCloseTargetInsideRange(unidad,
  rec[0x20], rec[0x24], R, R, 1) (bl 0x4bbe8 @0x56f64); si t:
  rec[0x20] = (s16)t[0x92], rec[0x24] = (s16)t[0x94] (ldrsh
  @0x56f6c..7c). Port: `skill_update_moving_to_enemy_pos`.
- updateUnitMovingForward @0x56f88: dir2 = (s8)rec[0xc]*2; px/py =
  (s16)unidad[0x92/0x94]; dx/dy = (s8)tbl[dir2/dir2+1] con
  *(GOT 0x79490) -> 0x7d8c0; nx = px + speed*dx, ny = py + speed*dy
  (@0x56fb8..d4); cPtO @0x60d10 = (short)(x/0x12); si
  checkPositionMoveO(board, cPtO(nx), (s8)unidad[0], cPtO(ny), 0)
  == 0 out (bl 0x23728 @0x56ff4); removeUnitPosition @0x33598 del
  tile viejo (cPtO(px), cPtO(py)); escribe (u16)nx en unidad[0x92] y
  (u16)ny en unidad[0x94] (strh @0x5702c/30);
  setUnitMapObjPosition @0x235d0 (force 0, bl @0x57050, releyendo
  unidad[0x94] del pool) y rec[0x20]/[0x24] = (s16)unidad[0x92/0x94]
  (@0x57054..60). Port: `skill_update_unit_moving_forward`
  (unitpool.c: `unitpool_remove_unit_position` publicada para
  reutilizarla; antes era static de deleteUnit).
- updateChaseEnemyPos @0x570b0: R como mvenemy; t = search(unidad,
  rec[0x20], rec[0x24], R, R, 1) (@0x570e8); px/py = rec[0x20/0x24]
  guardados ANTES (@0x5710e..16); si t: dir = getTargetDirection
  @0x60da2 (bl @0x57104), bit 0 -> speed = speed*0x46/100 (idiv
  @0x57136..3c), desplazamiento ABSOLUTO rec[0x20] = px +
  speed*(s8)tbl[dir*2] y rec[0x24] = py + speed*(s8)tbl[dir*2+1];
  SIEMPRE deleteMovingEffectObject(rec) al final (@0x5715c), tambien
  sin objetivo. Port: `skill_update_chase_enemy_pos`.
- updateRandomRotationMovingPos @0x571d0: si rec[0x28] == 0
  (@0x571da) -> contador static @0x11bbe8 = 0 (str @0x571e6) y
  shuffle @0x6bd4a(tabla static 0x7d114, 8) (bl @0x571ea); r7 =
  rec[0x28] - delay < 0 out (@0x571f0, bmi); x = rec[0x28] &
  0x80000001 (lit 0x57258): x >= 0 -> x != 0 out (@0x571f6..204);
  x < 0 -> ((x-1) | -2) + 1 != 0 out (equivale a pasar solo con el
  bit 0 claro); rec[0x28] > 0xf out (@0x57206, signed: 0x80000002
  pasa); dir = (u8)tabla[contador] con offset contador*4 (lsls #2 +
  ldrb @0x57214..16) y contador++ (@0x57218..1a); escala bit 0 y
  desplazamiento ABSOLUTO rec[0x20] = rec[0x10] + speed*
  (s8)tbl[(s8)dir*2], rec[0x24] = rec[0x14] + ... (@0x5722c..4c).
  Tabla 0x7d114: 8 dwords {0..7} (contenido inicial del fichero;
  en 0x7d134 empieza "KEY_STR_178" y el juego nunca la pasa porque
  counter <= 7 por los gates). Port:
  `skill_update_random_rotation_moving_pos` (statics C
  skill_randrot_tbl/skill_randrot_cnt; corte de bytes usa
  contador*4, verificado en asm: NO tabla[contador] plano).
- shuffle @0x6bd4a: Fisher-Yates sobre dwords: i = n-1..0 (subs r4
  en el body, subs r5,#4 para el puntero), j = getRandom(i) y swap
  tbl[i] <-> tbl[j] (r5 = -4*(n-i) apunta a tbl[i] via tbl+4n+r5).
  Port: `skill_shuffle(tbl, n, get_random)`.
- getRandom @0x6baf4 (HOOK): xorshift con tabla de 16 dwords
  @0xb777c + contador @0x1e8cfc (state = (state+15) & 0xf); para
  n > 0 retorna |urand() % n| (idivmod @0x6ea94 + (r1+r3)^r3 = abs
  @0x6bb6c..70); para n <= 0 retorna 0 (movs r0,#0 @0x6bb50 + ble
  @0x6bb54). getRandom/urand YA estan portados 1:1 (rng.c: rng_get,
  rng_state_tab @0xb777c + rng_state_idx + urand lrand48 x3): los
  movers los consumen via el hook SkillFxEnv.get_random
  `int (*)(int)` (patron rand_less del repo) para poder inyectar
  determinismo en tests; el driver CLI usa un LCG (s =
  s*1103515245 + 12345; v = s >> 16; n <= 0 -> 0, n > 0 -> v % n)
  identico al LCG.rand_less del espejo Python.
- updateGolemCanonPos @0x57268: r7 = rec[0x28] - delay; R como
  mvenemy (@0x57288..92). r7 == 0: rec[0x20] = (s16)unidad[0x92] +
  0x5a*(s8)tbl[8] y rec[0x24] = (s16)unidad[0x94] + (s8)tbl[9]*0x5a
  (ldrsb/ldrb [r2,#8/#9] sobre *(GOT 0x79490) @0x572a0..c0; con la
  tabla real pares[8]=0, pares[9]=-1 -> py-90). r7 == 6: t =
  search(unidad, (s16)unidad[0x92], (s16)unidad[0x94], R, R, 1)
  (@0x572de); sin t: rec[0x18] = px unidad, rec[0x1c] = py, rec[0x24]
  = py, rec[0x20] = px, rec[0x24] = py (0x572e6..f4); con t: rec[0x18]
  = (s16)t[0x92], rec[0x24] = (s16)t[0x94], rec[0x20] = (s16)t[0x92],
  rec[0x24] = (s16)t[0x94] (rec[0x1c] NO se toca y rec[0x24] se
  escribe dos veces). r7 == 0xa: rec[0x20] = rec[0x18], rec[0x24] =
  rec[0x1c] - *(GOT 0x79200) y rec[0xc] = 0 (@0x5730a..22);
  0xb <= r7 <= 0x10: rec[0x24] += *(GOT 0x79200)/6 (idiv trunc
  @0x5732a..3a). Port: `skill_update_golem_canon_pos`.
- updateShurikenAttakPos @0x57354: r1 = rec[0x28] - delay. r1 == 0 o
  8: rec[0x20] = (s16)unidad[0x92] + 0x32 y rec[0x24] =
  (s16)unidad[0x94] - 0x64 (@0x57376..a2). r1 == 3: rec[0x20] =
  (s16)unidad[0x92] y rec[0x24] = (s16)unidad[0x94] + 0x3c
  (@0x57390..a2). (unsigned)(r1 - 9) <= 8 (@0x573a8): escala bit 0
  del dir (rec[0xc]) y desplazamiento INCREMENTAL rec[0x20] +=
  speed*(s8)tbl[(s8)dir*2], rec[0x24] += speed*(s8)tbl[(s8)dir*2+1]
  (@0x573ac..dc). Port: `skill_update_shuriken_attak_pos`.

Modelo neutro (convencion u46/u47): tablas/punteros NULL -> no-op;
range_ptr NULL -> sin busqueda; range2_ptr NULL -> pasos golem
0xa/0xb..0x10 neutros; get_random NULL -> shuffle no-op.

Slots GOT verificados (convencion: lit = (ldr+4)&~3 + imm; slot =
lit_word + add_pc_addr + 4): TODOS los 6 movers usan pool slot
0x7935c (contenido 0x1119fc = directPoint), dir table 0x79490
(contenido 0x7d8c0, ya documentada en u46), board 0x79420 (contenido
0x116508 = fieldMap), fallback de radio 0x791f8 (DOBLE deref: el slot
apunta a un puntero; mvenemy/chase/golem con r7 == 6) y golem canon
0x79200 (r7 == 0xa y 0xb..0x10, offset negativo desde la base
0x79eb4). Nota de calculo: la primera estimacion 0x78ff8 para el
radio era erronea (leida de un add pc desalineado); 0x791f8 es el
slot correcto y 0x78ff8 esta FUERA de PT_LOAD (no legible del
fichero, no importa: es un slot GOT).

Dispatcher updateSkill @0x57bc4 PORTADO en u49: ver seccion 17.
Pendientes pendientes de ese bloque: createSkillEffect @0x56b5c (312
B), setSkillBuff @0x57b18 (172 B), attackEnemyUsingSkill @0x57418
(356 B) y play @0x58a20 (getRandom/urand ya portados en rng.c):
hoy entran como hooks SkillFxEnv (create_skill_effect/set_skill_buff/
attack_enemy/play) que el dispatcher invoca y el driver CLI imprime;
portarlos sera u50+.

Golden: `tests/attack_test.py` +34 casos skmv48_* (mvenemy heroe con
R=100 que ignora rng=1 / gate cnt>0 / no-heroe con lista enemiga /
sin objetivo; uforward movimiento con tablero real / bloqueo por
flag / por ocupante / margen de NUESTROS solo con ocupante simple /
sin margen para el resto / dir negativa / speed negativo; chase
diagonal escalada 70% / recto / sin objetivo con delete siempre /
delete real skill 0x15; randrot secuencia n=9 pares/impares con LCG
seed 7 / mask 0x80000001 con bit31 claro-impares / delay < 0 /
x28 > 0xf / init con delay; golem r7 0/6 con y sin objetivo (rec[0x1c]
solo sin t)/0xa/0xb..0x10/fuera; shuriken r1 0/8/3, ventana 9..17
par/impar, fuera y negativo; shuffle determinista con seed). CLI
`skmove` extendido con ops mvenemy/uforward/chase/randrot/golem/
shuriken (10-15): pool de 3 unidades (u[0] = i), board 20x20
(ocupantes 0xff), flags uw=IDX:OFF:VAL[:W], occ=/flg=/ucnt=/ulst=/
rng=/rng2=/ldr=/unit=/n= (repite con rec[0x28]++)/seed= y salida
R + EO + U (posiciones de las 3 unidades). Espejo independiente
Skm48Pool/skm48_* con el mismo LCG.

## 17. skill.c: dispatcher updateSkill (u49, PORTADO 1:1)

updateSkill @0x57bc4 (ELF 0x57bc4, 532 B): recorre un frame del
record de skill de 0x5c. Port: `skill_update_skill(env, rec)`.

- Entrada: skill = rec[4] (i32), cnt = rec[0x28] (i32) CAPTURADO una
  vez en la entrada (r6 @0x57bd6; los movers no lo ven), unidad =
  pool + (u32)rec[8]*0x1e0 (sp[0xc], se usa para mv<0, sync de eo y
  setSkillBuff); delay = (s16)tbl0x12[skill*0x12+2] y arg =
  (u16)tbl0x12[skill*0x12+4] (GOT 0x79bf8 -> 0xd9a66, filas de 0x12;
  extraidas como SKILL_DESC_TABLE en gamedata.h, la misma tabla que
  skill_desc de bossanim_tables.h); mv = getMovingSkillIndex @0x56a04
  (busca el s8 skill en MOVING_SKILL_DATA 0xdd00c, filas de 5 B:
  skill, delay s8, speed s8, op s8, sound s8).
- createSkillEffect(rec, cnt) @0x56b5c se llama SIEMPRE (bl @0x57c04)
  antes de la rama de mv. Hook `SkillFxEnv.create_skill_effect`.
- mv < 0 (sin fila): rec[0x20] = (s16)unidad[0x92], rec[0x24] =
  (s16)unidad[0x94] (@0x57c0c..1e).
- mv >= 0: fila mv*5 de 0xdd00c; mdelay = (s8)row[1], speed =
  (s8)row[2], op = (s8)row[3], sound = (s8)row[4]. cnt < mdelay ->
  salta a los effect objects (blt @0x57c46); cnt == mdelay y sound
  >= 0 -> play(sound, 0) @0x58a20 (bl @0x57c54, hook `play` con v=0);
  op <= 0xa -> jump table __gnu_thumb1_case_uqi @0x6e990 (tabla de
  bytes @0x57c70: 06 0b 10 14 19 1e 23 28 2d 32 37 -> target =
  0x57c70 + 2*b[i]): base(r1=speed)/sp(r1=mdelay,r2=speed)/boom/
  rh(r1=mdelay)/met(r1=mdelay)/mvenemy(r1=mdelay)/uforward(r2=speed,
  r1 ignorado)/chase(r2=speed)/randrot(r1=mdelay)/golem(r1=mdelay)/
  shuriken(r1=mdelay). Ghidra pierde el arg r2 (speed).
- Bucle de effect objects (r5 = i, r7 = rec + 4*i; condicion re-leida
  cada vuelta @0x57d64: i < (s8)rec[0x30]): slot = rec[0x34+4*i];
  slot < 0 -> SALE del bucle a los gates (@0x57cec blt); eo =
  getEffectObjectUsingIndex @0x66bcc (base 0x130a84 + idx*0x2c);
  eo[8] >= 0 -> sync eo[0xc] = rec[0x20], eo[0x10] = rec[0x24],
  eo[0x1c] = (s16)unidad[0x92], eo[0x20] = (s16)unidad[0x94]
  (@0x57d48..5e); eo[8] < 0 -> REMOVE sin free: shift-down slots[j]
  = slots[j+1] para j en i..count-2, slots[count-1] = -1 y
  rec[0x30]-- (@0x57cf8..46). Quirk 1:1 del asm: tras el remove
  ejecuta i++ y r7 += 4 igualmente (@0x57d60..62), de modo que el
  slot desplazado a la posicion i NO se procesa en esta vuelta.
- Gate setSkillBuff: cnt == rec[0x2c] (ldr @0x57d74, re-leido tras
  los movers) y (s16)SKILL_DATA[skill*0x1a+4] != 0 (GOT 0x795cc ->
  0xe339e, ldrsh @0x57d88) -> setSkillBuff(unidad, skill) @0x57b18.
  Hook `SkillFxEnv.set_skill_buff`.
- Gate attackEnemyUsingSkill: delay > 0, cnt >= delay y (a16 =
  (s16)arg: a16 > 0 -> (cnt - delay) % a16 == 0 via idivmod @0x6ea94
  @0x57dae..b6; a16 <= 0 -> cnt == delay) -> attackEnemyUsingSkill
  @0x57418 (bl @0x57dc0). Hook `SkillFxEnv.attack_enemy`.

Golden: `tests/attack_test.py` +15 casos skmv49_* (mv=-1 con copia de
posicion y gate con resto != 0; base con cnt == mdelay; ATK con
modulo y con arg 0; boom + ATK; chase/golem/shuriken con ATK
corporado; SBUFF con skill 44 y negativo con skill 0; purga con el
quirk del shift; sync de eo observado via salida EOS; slot -1;
PLAY con tabla moving inyectada mvh=; repeticion n=5). Driver
`skmove` op 16 updskill: tablas reales del binario (MOVING_SKILL_DATA
0xdd00c + SKILL_DESC_TABLE 0xd9a66 + SKILL_DATA 0xe339e, extraidas en
gamedata.h) con overrides HEX mvh=/t12h=/skdh=, hooks CSE/PLAY/SBUFF/
ATK impresos y salida R + EO + EOS + U. Espejo Skm49Sim/skm49_*
(reutiliza los movers espejo de u46-u48).
