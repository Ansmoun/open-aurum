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
