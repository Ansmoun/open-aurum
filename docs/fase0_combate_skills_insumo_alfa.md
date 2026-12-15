# Fase 0 — Matriz COMBATE/SKILLS (verificacion pdc <-> ASM) [INSUMO para-ALFA]

Fase 0 (metodologia del admin 2026-12-12), subsistema
**COMBATE/SKILLS** (100 funciones, 41 PORTADAS / 59 FALTANTE).

- **AUTOR: BRAVO, solo verificacion ASM de insumo — el PORT es de ALFA**
  (lane COMBATE/SKILLS reservada; acuerdo provisional canal #160/#161, sin
  tocar ningun archivo de ALFA). Etiquetado `para-ALFA`.
- Fecha: 2026-12-13 · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <59 nombres>` (59/59 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (59/59 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| attackEnemyUsingSkill | 0x57418 | 0x164 | 166 | logica/ataque |
| bladeSimpleInfoKey | 0x32c9c | 0xac | 76 | input |
| bladeSimpleInfoTouch | 0x32d48 | 0x5c | 41 | input |
| callBossReadyAttackEffect | 0x5caa0 | 0x94 | 70 | logica/BOSS |
| checkCanUseSkillMap | 0x4f440 | 0x10 | 8 | getter |
| checkRegistQuickSlotSkill | 0x29974 | 0x30 | 23 | logica |
| createSkillEffect | 0x56b5c | 0x138 | 147 | logica/efectos |
| createSkillObject | 0x6b8b8 | 0x70 | 55 | logica/pool |
| createSkillScreenEffect | 0x56ad8 | 0x84 | 59 | logica/efectos |
| drawBladeSimpleInfo | 0x32810 | 0x48c | 404 | draw |
| drawBossCanonBeam | 0x67628 | 0x94 | 70 | draw |
| drawBossMardukBeam | 0x676bc | 0x248 | 265 | draw |
| drawBossSkillLaser | 0x67568 | 0xc0 | 89 | draw |
| drawCriticalPrint | 0x48c50 | 0xe8 | 108 | draw |
| drawDamagePrint | 0x467c8 | 0x3a0 | 322 | draw |
| drawGrenade | 0x4b5a8 | 0x78 | 58 | draw |
| drawInGameMenuSkillTree | 0x333f8 | 0x85c | 395 | draw |
| drawLaser | 0x67260 | 0x17c | 176 | draw |
| drawLaserEffect | 0x673dc | 0x18c | 179 | draw |
| drawMissile | 0x4b620 | 0xd0 | 102 | draw |
| drawRedRushBeam | 0x67158 | 0x38 | 26 | draw |
| drawSkillSimpleInfo | 0x32da4 | 0x654 | 352 | draw |
| drawYellowFocusBeam | 0x67190 | 0xd0 | 99 | draw |
| freeAttackEffectImages | 0x67038 | 0x28 | 19 | logica |
| freeCombatEffectImgs | 0x604d0 | 0x34 | 25 | logica |
| freeSkillIconImgs | 0x60638 | 0x34 | 25 | logica |
| getActiveSkillDetailDataTotalCounter | 0x5772c | 0x90 | 69 | getter/DB |
| getActiveSkillRequireMp | 0x575f0 | 0x84 | 63 | getter/DB |
| getBladeSkill | 0x58608 | 0x74 | 57 | getter/DB |
| getCurrentSkillCount | 0x6b974 | 0x10 | 8 | getter |
| getElementDamageType | 0x47698 | 0x46 | 34 | pura |
| getMovingSkillIndex | 0x56a04 | 0x24 | 18 | getter |
| getPstSkillObject | 0x6b984 | 0xc | 6 | getter |
| getSkillObject | 0x6b88c | 0x2c | 22 | logica/pool |
| hitElementDamage | 0x47664 | 0x34 | 25 | pura |
| hitTargetByLauncher | 0x52560 | 0x8c | 67 | logica/ataque |
| inGameMenuSkillTreeKey | 0x351fc | 0x240 | 267 | input |
| inGameMenuSkillTreeTouch | 0x35ab0 | 0x264 | 277 | input |
| initCriticalPrint | 0x46b68 | 0x18 | 12 | logica |
| initDamagePrint | 0x46b80 | 0x20 | 15 | logica |
| initSkillObject | 0x6b838 | 0x54 | 41 | logica/pool |
| loadAttackEffectImages | 0x66ebc | 0xa4 | 77 | logica |
| loadSkillIconImgs | 0x605f4 | 0x44 | 32 | logica |
| releaseAllSkillObjects | 0x6b928 | 0x4c | 38 | logica/pool |
| searchCloseTarget | 0x4bb3c | 0xac | 85 | busqueda |
| setBoomerangInitPos | 0x56c94 | 0x3c | 29 | logica/movimiento |
| setCriticalPrint | 0x46ba0 | 0x34 | 26 | setter |
| setWeaponDamageEffect | 0x48d38 | 0x270 | 299 | logica/efectos |
| skillHitUnit | 0x52818 | 0x9a4 | 191 | logica/dano |
| updateAllSkillObject | 0x6b990 | 0xdc | 103 | logica/pool |
| updateBoomerangPos | 0x56eb4 | 0x74 | 52 | logica/movimiento |
| updateCriticalPrint | 0x46bd4 | 0x84 | 66 | logica |
| updateDamagePrint | 0x46734 | 0x94 | 74 | logica |
| updateGolemCanonPos | 0x57268 | 0xec | 111 | logica/movimiento |
| updateGrenade | 0x525ec | 0x22c | 253 | logica/proyectil |
| updateMeteorPos | 0x57170 | 0x60 | 47 | logica/movimiento |
| updateShurikenAttakPos | 0x57354 | 0x94 | 73 | logica/movimiento |
| updateSkill | 0x57bc4 | 0x214 | 247 | dispatcher/movimiento |
| useSkill | 0x57674 | 0xb8 | 78 | logica/uso |

## 2. ASM + logica por funcion

### Dispatcher central de skills (corazon del subsistema)

#### updateSkill @ELF 0x57bc4 (247 insns, case_uqi decodificable)
- Por cada skill object activo (`getMovingSkillIndex` = tipo de
  movimiento): `createSkillEffect` + `play` en frames clave, y switch de
  movimiento que CONSUME todas las familias ya verificadas:
  - updateBaseMovingPos / updateStraightPauseMovingPos (u48),
    updateRandomRotationMovingPos (u48), updateRighthandRotationMovingPos
    (u44), updateBoomerangPos / updateMeteorPos / updateGolemCanonPos /
    updateShurikenAttakPos (esta unidad), updateMovingToEnemyPos /
    updateUnitMovingForward / updateChaseEnemyPos (u48).
- Al morir el efecto: `getEffectObjectUsingIndex` + `setSkillBuff`
  (BUFFS, ALFA) + `attackEnemyUsingSkill`.
- **ES el hub entre MOVIMIENTO (verificado) y BUFFS/ATAQUE (ALFA).**

#### useSkill @ELF 0x57674 (78 insns)
- Gate `isHeroUnit` + `getActiveSkillRequireMp` (coste MP); consume MP,
  `setUnitStatus` (estado de casteo) + `makeSkillEffect`.

#### attackEnemyUsingSkill @ELF 0x57418 (166 insns)
- Por forma de skill: `searchCloseTargetInsideRange` + `setHitNewPos` +
  `skillHitUnit`; variantes de area: `flyMeToTheMoon`,
  `attackEnemyInRect`, `attackEnemyInCircle`.

#### skillHitUnit @ELF 0x52818 (191 insns efectivas, 0x9a4 B)
- bl: isHeroUnit, decideRunByRandomRate, getEnemyType, setDamagePrint,
  canBossDamage; 5 helpers internos @0x5319c (branch tree de tipos de
  dano). Nucleo del calculo de dano de skill.

#### hitTargetByLauncher @ELF 0x52560 (67 insns)
- Proyectil lanzado: `withinRange` → `normalHitUnit` + `flyMeToTheMoon`.

### Movimiento de proyectiles (familia nueva, enlaza u47/u48)

#### updateBoomerangPos @ELF 0x56eb4 (52 insns)
- Trayectoria circular con `mathCos`/`mathSin` (boomerang: angulo avanza,
  radio fijo).

#### setBoomerangInitPos @ELF 0x56c94 (29 insns)
- Pos inicial del boomerang desde `getRotateDirection` (u47) de la unidad.

#### updateMeteorPos @ELF 0x57170 (47 insns)
- Caida: sin `bl` de fisica propia (pos calculada por campos) +
  `deleteMovingEffectObject` al terminar.

#### updateShurikenAttakPos @ELF 0x57354 (73 insns)
- Sin bl (todo aritmetica de campos): rotacion + avance hacia target.

#### updateGolemCanonPos @ELF 0x57268 (111 insns)
- Canon del golem: `isHeroUnit` (velocidad 100 o global) +
  `searchCloseTargetInsideRange`; apunta y dispara.

### Danho flotante (damage/critical print)

#### initDamagePrint/initCriticalPrint, setCriticalPrint,
#### updateDamagePrint/updateCriticalPrint @ELF 0x46b80/0x46b68/0x46ba0/0x46734/0x46bd4
- Pool de prints: init zeroiza (12/15 insns), set escribe valor+pos,
  update avanza vida/pos (sin bl). Pares llenos para el port.

#### drawDamagePrint @ELF 0x467c8 (322 insns, case_uhi decodificable)
- Numeros de dano con sprites (drawImageNumber) + variantes por tipo
  (color/escala/alpha/imagen). La case_uhi define el estilo por tipo de
  dano.

#### drawCriticalPrint @ELF 0x48c50 (108 insns)
- Critico: `setShake` (u46) + `createParticleObject` (u46) + numero
  escalado (GRP_SetScale/SetAlpha + DrawImageEX + drawImageNumber).

#### setWeaponDamageEffect @ELF 0x48d38 (299 insns, case_uqi decodificable)
- Efecto de impacto por tipo de arma: `setShake` + `createParticleObject`
  por caso; switch case_uqi sobre tipo de arma (DB).

### Elementos

#### getElementDamageType @ELF 0x47698 (34 insns, case_uqi) / hitElementDamage @ELF 0x47664 (25 insns, case_uqi)
- Mapeo elemento → tipo de dano y multiplicador por elemento. Ambas
  case_uqi cortas: tablas decodificables al port (golden directo).

### Efectos de skill (enlaza u46 EFECTOS)

#### createSkillEffect / createSkillScreenEffect @ELF 0x56b5c/0x56ad8
- createSkillScreenEffect: wrapper de `setScreenEffect` (u46).
- createSkillEffect: `createSkillScreenEffect` + `skipMakeEffect` (u46) +
  `getEffectTotalFrame` + `createEffectObject` (u46). Skills que pintan
  efectos de pantalla usan el MISMO pipeline de u46.

#### loadAttackEffectImages / freeAttackEffectImages @ELF 0x66ebc/0x67038
- Carga con `getWeaponEffectDataIndex` (u46) + createImage; libera con
  `freeEffectImagesByEffectType` (u46). Ciclo completo con el pool u46.

#### loadSkillIconImgs / freeSkillIconImgs / freeCombatEffectImgs @ELF 0x605f4/0x60638/0x604d0
- Iconos de skill: createImage xN; free = GL_DestroyTexture xN (patron
  freeItemIconImgs u49/free*Imgs u41).

### Pool de skill objects

#### initSkillObject / getSkillObject / createSkillObject @ELF 0x6b838/0x6b88c/0x6b8b8
- init: zeroiza campos del slot; get/create: busqueda de slot libre en el
  pool (create = get + init). Patron pool ya estandar (u48 unidades).

#### releaseAllSkillObjects / updateAllSkillObject / getCurrentSkillCount / getPstSkillObject @ELF 0x6b928/0x6b990/0x6b974/0x6b984
- release: recorre el pool liberando; updateAll: por cada activo llama
  `updateSkill`; getters puros de contador/ptr.

### Rayos y beams (jefes y skills)

#### drawLaser @ELF 0x67260 (176 insns)
- Linea de laser: `GRP_SetColor` + `decideRunByRandomRate` (parpadeo) +
  SubImage segmentada + `GRP_SetAlpha` + `GRP_DrawLine` (GRANATE: usa
  DrawLine, unico del pool).

#### drawLaserEffect @ELF 0x673dc (179 insns, case_uqi) / drawBossSkillLaser @ELF 0x67568 (89 insns)
- drawLaserEffect: variante por tipo (case_uqi) + drawLaser;
  drawBossSkillLaser: wrapper de drawLaser con params de boss.

#### drawRedRushBeam @ELF 0x67158 (26 insns) / drawYellowFocusBeam @ELF 0x67190 (99 insns, case_uqi)
- Beam rojo: flip + DrawImageEX puro (26 insns, trivial).
- Beam amarillo de focus: pulso de alpha + case_uqi de variante.

#### drawBossCanonBeam @ELF 0x67628 (70 insns) / drawBossMardukBeam @ELF 0x676bc (265 insns, case_uqi)
- drawBossCanonBeam: alpha + DrawImage/SubImage.
- drawBossMardukBeam: DISPATCHER de beams del boss Marduk (case_uqi):
  compone drawRedRushBeam / drawYellowFocusBeam / drawLaserEffect /
  drawBossSkillLaser / drawBossCanonBeam + escala/flip con
  getMiniDirectionOld. Helper interno recursivo @0x676bc.

### Granada / misil

#### updateGrenade @ELF 0x525ec (253 insns)
- Ciclo completo: `withinRange` + `closeUnitBetweenPoint` + `setShake`
  (u46) + `getEffectTotalFrame`/`createEffectObject` (u46) +
  `hitTargetByLauncher` + `getTargetDirection` + `getRandom` (dispersion).
- drawGrenade @0x4b5a8 (58 insns) / drawMissile @0x4b620 (102 insns):
  draw puros (DrawImage / SubImage con color).

### Targeting

#### searchCloseTarget @ELF 0x4bb3c (85 insns)
- Mas cercano por `closeUnitBetween` (PORTADA) sobre el pool; variante
  searchCloseTargetInsideRange ya usada por IA (u48).

### Arbol de skills / infos (UI)

#### drawInGameMenuSkillTree @ELF 0x333f8 (395 insns)
- Pantalla del arbol: cajas UI + thick + lista de skills con
  getBladeDataValue/getBladeSkillValue + drawBladeSimpleInfo + drawCancelButton.

#### inGameMenuSkillTreeKey/Touch @ELF 0x351fc/0x35ab0 (267/277 insns)
- Navegacion con buttonInfoWindowKey/Touch2 (familia buttonInfoWindow
  ya usada en popups), setButtonInfoIndex, setDrawItemInfoStartY[2],
  changeInGameMenu, play.

#### drawBladeSimpleInfo @ELF 0x32810 (404 insns) / drawSkillSimpleInfo @ELF 0x32da4 (352 insns)
- Ficha del arma (skills que otorga) y ficha de skill (activo con
  getActiveSkillDetailDataIndex / pasivo con getPassiveSkillDetailDataIndex,
  lane BUFFS). Ventana buttonInfoWindow2 + textos simples.

#### bladeSimpleInfoKey/Touch @ELF 0x32c9c/0x32d48 (76/41 insns)
- Cierre del popup: setPopupType + play (touch con getTouchEvent +
  readyTouchPress + closePointToRect).

### DB de skills

#### getActiveSkillRequireMp / getActiveSkillDetailDataTotalCounter / getBladeSkill @ELF 0x575f0/0x5772c/0x58608
- Todos via getActiveSkillDetailDataIndex + getSkillDetailDataValue (DB
  de skills, ya referenciada por makeSkillEffect); getBladeSkill =
  wrapper de getBladeSkillValue (DB del arma).

### Varios

#### checkCanUseSkillMap @ELF 0x4f440 (8 insns)
- Getter de 1 byte global (flag "skills permitidas en este mapa").

#### checkRegistQuickSlotSkill @ELF 0x29974 (23 insns)
- Sin bl: valida registro del skill en quickslot (campos de struct);
  QUICKSLOTS ya verificado (fase0_quickslots.md).

#### callBossReadyAttackEffect @ELF 0x5caa0 (70 insns)
- Aviso de ataque de boss: getBossDataValue (BOSS, ALFA) + frame total +
  createEffectObject (u46).

## 3. Quirks y decisiones de port (insumo para-ALFA)

1. **updateSkill es el hub**: consume 11 funciones update*MovingPos de
   u44/u47/u48 — ALFA no necesita re-derivarlas, ya estan verificadas
   1:1. El switch case_uqi de tipos de movimiento es decodificable con la
   tecnica u42/u43.
2. **5 jumptables case_uqi/case_uhi cortas decodificables al port**:
   drawDamagePrint (estilos), setWeaponDamageEffect (impacto por arma),
   getElementDamageType/hitElementDamage (elementos), drawLaserEffect,
   drawYellowFocusBeam, drawBossMardukBeam.
3. **Dependencias de lanes vecinas ya verificadas por BRAVO**:
   EFECTOS/PARTICULAS (u46: createEffectObject, setScreenEffect,
   skipMakeEffect, freeEffectImagesByEffectType, setShake),
   MOVIMIENTO (u47/u48), BOSS = solo getBossDataValue/canBossDamage
   (bl, sin port aqui), BUFFS = setSkillBuff +
   getPassiveSkillDetailDataIndex (bl, lane ALFA).
4. **drawLaser usa GRP_DrawLine**: unico draw del pool con linea — si el
   port de GRP no tiene DrawLine, es sustitucion MINIMA a documentar.
5. **checkCanUseSkillMap es getter de 1 byte** (flag por mapa): gate
   barato, no asumir logica.
6. **skillHitUnit tiene 5 helpers internos @0x5319c** (arbol de tipos de
   dano): al port, leerlos como bloques; el binario reusa el mismo helper
   para 5 saltos.
7. Cobertura Fase 0 BRAVO tras esta unidad: **424 funciones** (365 + 59).
   COMBATE/SKILLS queda 100% inventariado (41 PORTADAS + 59 FALTANTE).

## 4. Verificacion

```
$ python3 tools/fase0_verify.py attackEnemyUsingSkill bladeSimpleInfoKey \
    bladeSimpleInfoTouch callBossReadyAttackEffect checkCanUseSkillMap \
    checkRegistQuickSlotSkill createSkillEffect createSkillObject \
    createSkillScreenEffect drawBladeSimpleInfo drawBossCanonBeam \
    drawBossMardukBeam drawBossSkillLaser drawCriticalPrint drawDamagePrint \
    drawGrenade drawInGameMenuSkillTree drawLaser drawLaserEffect \
    drawMissile drawRedRushBeam drawSkillSimpleInfo drawYellowFocusBeam \
    freeAttackEffectImages freeCombatEffectImgs freeSkillIconImgs \
    getActiveSkillDetailDataTotalCounter getActiveSkillRequireMp \
    getBladeSkill getCurrentSkillCount getElementDamageType \
    getMovingSkillIndex getPstSkillObject getSkillObject hitElementDamage \
    hitTargetByLauncher inGameMenuSkillTreeKey inGameMenuSkillTreeTouch \
    initCriticalPrint initDamagePrint initSkillObject \
    loadAttackEffectImages loadSkillIconImgs releaseAllSkillObjects \
    searchCloseTarget setBoomerangInitPos setCriticalPrint \
    setWeaponDamageEffect skillHitUnit updateAllSkillObject \
    updateBoomerangPos updateCriticalPrint updateDamagePrint \
    updateGolemCanonPos updateGrenade updateMeteorPos \
    updateShurikenAttakPos updateSkill useSkill      # 59/59 OK
```
