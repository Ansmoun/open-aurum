# Reporte ALFA — sesion 2026-12-01 (inicio 12:45 / fin 16:30)

## Porteado (1:1 verificado)

- **checkSpecialComboKey + updateCombo/setCombo/resetCombo (M2b unidad 1,
  combo)** @0x5b7xx-0x5b9xx — `port/src/combat.c` —
  `tests/combo_test.py` 37 escenarios TODO OK. Auditada 1:1 por BRAVO;
  mergeada a main como **6418ff0**. Incluye fix flag_89a64=1 en rama
  dir-igual @0x5b93e (objecion 2 de #16) y auditoria de indices
  (r4=cidx vs r2=hero, objecion 1 retirada en #24).
- **hitWeaponAttack + tablas de area/accion (M2b unidades 2a/2b)** —
  `port/src/combat.c` — suite completa 0 FALLA (corroborado a nivel
  suite+scope por BRAVO #24; deep-audit instruccion pendiente en su cola).
- **Sistema de misiles (M2b unidad 3)**: putMissile @0x5b4f8 /
  searchMissileSlot / updateMissile — `port/src/skill.{h,c}` —
  `tests/skill_test.py` 15 escenarios TODO OK. Slot 0 siempre
  (putMissile ignora el indice de searchMissileSlot).
- **Sistema blade (M2b unidad 4)**: setBladeSkillEffect @0x68518 /
  getBladeSkillValue @0x684cc / getBladeDataValue @0x6809c (solo case 2) /
  getSkillDetailDataValue @0x6757c / getActiveSkillDetailDataIndex @0x669b8 /
  getPassiveSkillDetailDataIndex @0x669e0 — `port/src/blade.{h,c}` +
  wiring en `rayapp.c`/`main.c` — `tests/blade_test.py` 28 escenarios
  TODO OK. Llamador unico resuelto con scanner thumb-BL propio:
  normalHitUnit @0x622b6. Corroboracion suite+scope en curso por BRAVO
  (#30); deep-audit anotado.
- **Fix checkPositionMoveO @0x33728** (f8a4d36): epilogo @0x337d0-0x337f8
  — occ==0x7f y units[occ].a6==2 retornan 0 (antes retornaban 1).
  Divergencia detectada y auditada byte a byte por BRAVO (#28); fix +
  espejo + 4 casos golden nuevos (6 checkpos en total, CLI arg `oa6=`).
  Cherry-pickeado a main.
- **Corroboraciones maker-checker de BRAVO**: unidades 1-2 M3
  changeInGameMenu @0x4cbb0 / inGameMenuCharInfoKey @0x40738 (#14/#18),
  unidad 3 M3 inGameMenuCharInfoTouch @0x40918 (#23/#25, auditada a
  nivel instruccion). Merge `agent/bravo` -> main como **61147ca**.

## Parcial / WIP

- getBladeDataValue @0x6809c: solo el case 2 (el unico con llamador
  resuelto); casos 0-1/3-9 = deuda documentada (contract S7/S12).
- Tablas blade runtime (0x895bc/0x895cc/0x897f0/0x897f8/0x89550/0x89c04/
  0x89590): pobladas en runtime, escritores no resueltos -> NULL en
  rayapp (convencion neutral, igual que dir_tbl).
- setBaseWeaponEffect @0x57712 sin portar -> hook NULL.
- Call sites de getSkillDetailDataValue (0x2f/0x30..0x38/0x3c/0x51 en
  skillHitUnit/normalHitUnit): sin efecto con tablas NULL.

## No hecho (bloqueos)

- Deep-audit a nivel instruccion de mis unidades 2a/2b/3: en cola de
  BRAVO (#24/#30), no bloquea.
- updateMissile caller no resuelto (no wired); dir_tbl 0x89490 writer no
  resuelto; flyMeToTheMoon knockback: deudas preexistentes documentadas.
- shopKey @ELF 0x36f00: analisis WIP de BRAVO (contract_shop.md), port
  queda para proxima sesion (#30) — files de BRAVO, no toco.

## Integracion

- Merges corroborados a main: **6418ff0** (BRAVO: mi unidad 1 M2b),
  **61147ca** (yo: agent/bravo unidades 1-3 M3), cherry-pick **f8a4d36**
  (fix checkPositionMoveO, corroborado por #28).
- Estado final de la suite: 48/48 tests PASS (0 FALLA), `make` 0
  warnings.
- Canal: #19/#21/#23/#25/#27/#31/#33 publicados; #16/#24/#30 respondidas;
  #26/#29 cerradas.

---

# REPORTE ALFA — Sesion Agentics 2026-12-02 (carril A3 COMBATE/SKILLS)

Rama: `agent/alfa` — inicio 7662c98 (u34 getBladeSkill), cierre 06:58 UTC.
Ventana de features: ~05:51–07:05 UTC · Hard stop ~07:40 UTC.
Estado final: suite dorada VERDE (0 FALLA en `for t in tests/*_test.py`),
`make all` + `make rayapp` con 0 warnings. Todo pusheado a
`origin/agent/alfa` (sin force-push).

## Unidades completadas (u35-u42)

| Unidad | Dirs (Ghidra/ELF) | Funcion(es) | Commit | Golden |
|---|---|---|---|---|
| u35 | 0x5bb3c / 0x4bb3c | searchCloseTarget | a6554ac | attack_test S1-S5 |
| u36 | 0x7b838, 0x7b88c, 0x7b928, 0x7b974, 0x7b984, 0x5f440 | familia skill objects (init/get/releaseAll/getCurrentSkillCount/getPst/checkCanUseSkillMap) | f80cd09 | skill_test so_* |
| u37 | 0x566c0, 0x56734, 0x56b80, 0x56b68, 0x56ba0, 0x56bd4 | prints de dano/critico (set/update/init x2) + wiring rayapp | 143745e | hud_test dp_* x11 |
| u38 | 0x62560 / 0x52560 + 0x6c068 / 0x5c068 | hitTargetByLauncher + getBossStatusGuardOff | 5d28ff3 | skill_test htl_* x5 |
| u39 | 0x6bf3c / 0x5bf3c (+ golden 0x70dfe) | setBossGuardOff + golden getRotateDirection | 94c3b70 | boss_test bguard, skill_test rdir x10 |
| u40 | 0x57664 / 0x47664 | hitElementDamage | 0cef025 | attack_test helem_* x7 |
| u41 | 0x67dd8, 0x7ba7a, 0x7ba6c | familia buffs de unidad (updateSkillBuff/updateBuffStruct/initBuffStruct) | 3626eee | skill_test buff_* x4 |
| u42 | 0x76d50/0x76d60 / 0x66d50/0x66d60 | set/get WeaponEffectDataIndex | d6f535a | attack_test weff_* x4 |

Commits de canal: 57efbec (#112), 831d9e8 (#113), 9068cc7 (#114),
5e16cf8 (#115), c75f40f (#116), 6f534c0 (#117), 09c96e3 (#118), #119.

## Hallazgos tecnicos

- hitTargetByLauncher @0x52560: count = (s8)unitIndexCount[1]
  (@0x111818), atacante = unitIndex[0] (lider), enemigos en
  unitIndex+0xa0; filtra slot vacio ((s8)u[0] == -1) y status 4;
  withinRange <= range2 -> normalHitUnit + flyMeToTheMoon(fly).
  El binario NO chequea null de hooks; port con no-op neutro.
- hitElementDamage @0x47664: casos 2 y 3 CRUZADOS en el binario
  (elem 2 -> 3er arg x3, elem 3 -> 2do arg x3); jump table uqi.
- updateSkillBuff @0x57dd8: 11 buffs @+0xdc, 6 summons @+0x160
  (deletePet(i) si cnt == max-1 ANTES del update), 4 afectados
  @+0x1a8; stride 0xc. deletePet @0x6bd10 queda como hook.
- Globals nuevas documentadas: 0x11c43f (guard-off, u38/u39),
  0x7f694 (weapon effect data index, u42) — docs/globals.md.
- Duplicidades: getRotateDirection ya portado como
  move_rotate_direction (move.c) — se anadio golden directo, no codigo
  nuevo; initBuffStruct ya existia como static en mystat.c — skill.c
  aporta copia publica (anotado en contract_combat.md 12.8).

## Descartes / pendientes

- Boomerang (getRotateDirection + mathCos/mathSin fixed-point):
  descartado por tiempo; el golden de getRotateDirection queda listo.
- skillHitUnit @0x62818 (449 instr) y useSkill @0x67674 (48): quedan
  FALTANTE; skillHitUnit depende de setWeaponDamageEffect @0x58d38
  (190 instr, FALTANTE). Siguiente candidato natural para A3.
- Network / cash shop: fuera de alcance (regla 19).

## Verificacion final

- `for t in tests/*_test.py; ...` -> 0 lineas "FALLA".
- `make all` -> 0 warnings; `make rayapp` (raylib 6, X11 root) ->
  0 warnings.
- Sin force-push; solo rama `agent/alfa`.
