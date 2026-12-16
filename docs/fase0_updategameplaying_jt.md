# Fase 0 — Decodificación manual: jumptables de updateGamePlaying (@0x55718)

Pieza M4 (CERRADA — B-M4/B-M4.2 2026-12-16, verificada por ALFA A-V13
byte-level 100%): re-trazado del jumptable de
`updateGamePlaying` y flujo de pantallas con direcciones ELF. Método como
`docs/fase0_handlepressbutton_jt.md` / `docs/fase0_gamemenupaint_jt.md`.

- Fecha: 2026-12-16 · Autor: BRAVO · Rama `agent/bravo`
- Función: `updateGamePlaying` @ELF **0x55718** (0x70c B = 1804; dynsym
  `0x55719` size 1804; INDEX 0x65718). Verificación automática:
  `python3 tests/updategameplaying_jt_test.py` (golden del driver).

## 1. Doble dispatch sobre el byte de modo (0x110f01) y el paso de loader (0x10674c)

Prologue (0x55718..0x55730):

- `push {r4-r7,lr}` @0x55718; `sub sp, #0x1c` @0x55724.
- `ldr r5,[pc,#0x260]` @0x5571a → pool 0x5597c = 0x24790; `add r5,pc`
  @0x55720 (PC = 0x55724) → r5 = **0x79eb4** (base de tabla GOT, misma del
  resto del binario).
- `ldr r3,[pc,#0x260]` @0x5571c → pool 0x55980 = 0xfffff4c0 (−0xb40);
  `ldr r3,[r5,r3]` @0x55722 → GOT **0x79374** → valor **0x110f01** (verificado
  elfread) = `modo de updateGamePlaying` u8 (globals.md :187; escrito por
  `setGameStatusGamePlaying` @0x4a8c4: 0=loader, 1=playing, 2=diálogo).
- `ldrsb r0,[r3]` @0x55726 → **modo = (s8)*0x110f01** (con signo).

### Dispatch A — modo (0x5572a..0x55741)

- `cmp r0, #6` @0x5572a; `bls 0x55730` @0x5572c; default `b 0x55df4`
  @0x5572e (epílogo puro).
- `bl 0x6e9a4` @0x55730 = `__gnu_thumb1_case_uhi` (helper verificado
  0x6e9a4..0x6e9b7, 20 B, size dynsym 20: `ldrh` sobre tabla u16 en lr). lr = 0x55734 = **tabla A**
  (u16 ×7, 0x55734..0x55741): `07 00 0b 02 e4 02 60 03 60 03 5c 02 35 03`
  (leído del binario). Destino = 0x55734 + 2*tabla[modo]:

| modo | destino ELF | handler |
|---:|---|---|
| 0 (loader) | 0x55742 | cae al **dispatch B** (paso del loader) |
| 1 (playing) | 0x55b4a | tick de juego (§3) |
| 2 (diálogo) | 0x55cfc | diálogo (§4) |
| 3 | 0x55df4 | epílogo (return sin hacer nada) |
| 4 | 0x55df4 | idem caso 3 (misma entrada) |
| 5 | 0x55bec | popups/vibración (§5) |
| 6 | 0x55d9e | fin de cutscene (§6) |
| >6 (default) | 0x55df4 | epílogo |

### Dispatch B — paso del loader (0x55742..0x55758)

- `ldr r3,[pc,#0x240]` @0x55742 → pool 0x55984 = 0xfffff524 (−0xadc);
  `ldr r3,[r5,r3]` @0x55746 → GOT **0x793d8** → valor **0x10674c** (verificado)
  = `paso del loader` u8 (globals.md :166).
- `ldrsb r0,[r3]` @0x55748; `subs r0, #1` @0x5574c; `cmp r0, #7`
  @0x5574e; `bls 0x55754`; default `b 0x55b40` @0x55752 (**cola**: paso++).
- `bl 0x6e9a4` @0x55756; lr = 0x5575a = **tabla B** (u16 ×8,
  0x5575a..0x55769): `08 00 2a 00 37 00 3f 00 45 00 52 00 5a 00 39 01`.
  Destino = 0x5575a + 2*tabla[paso−1]:

| paso | destino ELF | handler (primeras llamadas ELF) |
|---:|---|---|
| 1 | 0x5576a | reset de mundo: `clearAllUiEffects 0x4b4b4` @0x5576a, `getGameReadyStatus 0x479f0` @0x5576e; si 0: `setNewUnitAndItem 0x4d76c` @0x5577c; si no: `loadData 0x4d9b0` @0x5578a; luego `freeObject 0x47330` @0x5578e, `clearDropItem 0x4e038` @0x55792, `clearFieldAllUnit 0x47a54` @0x55798, `clearMapTile 0x23300` @0x557a0 → cola 0x55b40 |
| 2 | 0x557ae | (setup, bls @0x557b8/0x557bc) `loadMap 0x25b6c` @0x557c2 → cola |
| 3 | 0x557c8 | `loadTile 0x23358` @0x557d2 → cola |
| 4 | 0x557d8 | `loadGamePlayingImgs 0x606a0` @0x557de → cola |
| 5 | 0x557e4 | `loadObject 0x472a4` @0x557f2, `eventGateCheck 0x24658` @0x557f8 → cola |
| 6 | 0x557fe | `loadFieldEnemy 0x47ab8` @0x55808 → cola |
| 7 | 0x5580e | instalación: `setAllUnitPosition 0x474a0` @0x55814, `setCamera 0x23fe4` @0x5582c, `updateCamera 0x24098` @0x55832, `setCanUseSkillMap 0x4f3e0` @0x55846, `shopItemSet 0x65f80` @0x55854, `getRandom 0x6baf4` @0x55870, `putEvent 0x245dc` @0x55886, `checkHaveEvent 0x24640` @0x5588c → `runEvent 0x276e0` @0x55896, `questEmoticonCheck 0x24e74` @0x5589c, `createDetailMiniMap 0x394e0` @0x558a2/a8 (×2), `setSimpleInfo 0x4bf24` @0x558bc, `resetKill 0x5aeb4` @0x558d0, `resetGrenade 0x4b9d8` @0x558ea, `checkMoreFieldSpawn 0x55204` @0x558ee, bucle de drops (`cPtO 0x60d10` @0x55944/0x55952, `dropUnit 0x238cc` @0x55966) → cola @0x55978 |
| 8 | 0x559cc | arranque: `checkAutoLootItem 0x4f070` @0x559d4, `setGameStatusGamePlaying 0x4a8c4` @0x559da, `checkNewFreePowerDungeon 0x49f5c` @0x559de, `putNewAlert 0x4b350` @0x559ea, `getCashDungeonPlayStruct 0x50d90` @0x559ee/0x559fa (×2), `setGamePlayStatus 0x22850` @0x55a04, `setGameStatusGamePlaying 0x4a8c4` @0x55a0a, `startEventPlayTime 0x261a8` @0x55a12, `putEvent 0x245dc` @0x55a3a/0x55a62; rama especial de modo 2: `addNewUnit 0x46df8` @0x55aa2, `dropUnit 0x238cc` @0x55ad8, `setUnitStatus 0x58df0` @0x55ae0; autosave: `canISave 0x34614` @0x55afa, `saveData 0x4cfb8` @0x55b1c, `saveList 0x494b4` @0x55b20, `play 0x58a20` @0x55b28, `settingDisplayTxt 0x48ff8` @0x55b32 |
| 0 / >8 (default) | 0x55b40 | **cola**: `ldrb r3,[r4]` (r4 = ptr a 0x10674c en sp,#0xc), `adds r3,#1`, `strb r3,[r4]` @0x55b40-0x55b46, `b 0x55df4` → paso++ y return |

## 2. Nota de pools

Los "bl" salvajes 0x55980..0x559c8 y 0x55e00..0x55e20 son **literal pools**
(12 words GOT, p. ej. 0x55988 = 0xfffff3a8 → GOT 0x79b0c → 0x10fdcc), NO
instrucciones. El desensamblado lineal los marca; las ventanas por handler
arriba evitan la zona.

## 3. modo=1 playing — 0x55b4a..0x55bea (tick de juego)

- `isAlert 0x4b30c` @0x55b4a; si alerta → `b 0x55d86` (rama de diálogo de
  alerta, comparte cola con modo 2).
- `checkHaveEvent 0x24640` @0x55b5c; `runEvent 0x276e0` @0x55b68 (si hay
  evento) → return.
- `updateOurLeader 0x54f78` @0x55b6e; bucle de unidades: `updateOurUnit
  0x5bacc` @0x55b84 (loop k=1..count, verificado contract_combate.md :2017).
- `updateKill 0x5b078` @0x55b92, `updateDrawWar 0x4eec4` @0x55b96,
  `updateCamera 0x24098` @0x55b9c, `runEvent 0x276e0` @0x55ba2 (segunda
  pasada de eventos).
- `updateMissile 0x53bb8` @0x55bb2, `updateGrenade 0x525ec` @0x55bb8.
- Bucle de spawn: `updateEnemyParty 0x54710` @0x55bcc (loop, blt @0x55bd8),
  `checkMoreFieldSpawn 0x55204` @0x55bda.
- Cierre: `updateDamagePrint 0x46734` @0x55bde, `updateCriticalPrint 0x46bd4`
  @0x55be2, `updateAllSkillObject 0x6b990` @0x55be6 → `updateAllEffectObject
  0x67060` @0x55df0 → epílogo 0x55df4.

## 4. modo=2 diálogo — 0x55cfc..0x55d8e

- Dos ramas simétricas (u258/u259, ya trazadas en contract_events.md :780):
  `nextDialogSetting 0x4a6b8` @0x55d24/0x55d60, `putEvent 0x245dc`
  @0x55d3e/0x55d7a, `setGameStatusGamePlaying 0x4a8c4` @0x55d4a/0x55d86 →
  return (0x55df4). El render del diálogo NO vive aquí: `paintGame2`
  dibuja el box (0x22ec5, portado).

## 5. modo=5 — 0x55bec..0x55cfa (popups/vibración)

- Saltos condicionales a 0x55df4 (return) @0x55bf6/0x55c04.
- `searchItemFromInven 0x6295c` @0x55c0a; `setPopupInfo 0x2b334` @0x55c24/
  0x55c4a/0x55c62; `setPopupNextStepType 0x277d8` @0x55c50.
- `stopVib 0x60ca0` @0x55c6a, `resetCutSceneAlphaEffect 0x466a4` @0x55c6e,
  `clearAllUiEffects 0x4b4b4` @0x55c72 (caller ya documentado, u84).

## 6. modo=6 — 0x55d9e..0x55df2 (fin de cutscene)

- `updateUnitActionCount 0x58ecc` @0x55db2 (bucle, blt @0x55dae),
  `updateCamera 0x24098` @0x55dba, `checkRunCutScene 0x25274` @0x55dbe,
  `runCutScene 0x252c8` @0x55dce; `MC_knlFree 0x6bfc4` @0x55dde (libera
  la cutscene); `updateAllEffectObject 0x67060` @0x55df0 → epílogo.

## 7. Epílogo compartido

0x55df4: `add sp, #0x1c` @0x55df4; `pop {r4-r7, pc}` @0x55df6. Es destino de
A3, A4, default de A, default de B (tras paso++), y de los saltos cortos de
A1/A2/A5/A6. Literal pool 0x55df8..0x55e23 (12 words GOT).

## 8. Conclusión de flujo de pantallas

La máquina de pantallas completa es: `updateGame` @0x230d8 (12 B, dispatcher
por gameStatus global) → `updateGamePlaying` (este doc) para los estados de
partida, con **modo** 0=loader (cola de 8 pasos), 1=playing (tick), 2=diálogo,
3/4=no-op, 5=popups, 6=fin de cutscene. `paintGame2` @0x22ec5 es el render
espejo (portado). Los 8 pasos del loader 1..8 son la cadena
reset→loadMap→loadTile→loadImgs→loadObject+eventGate→loadFieldEnemy→
install (cámara/shop/eventos/drops)→arranque (status/eventtime/autosave),
cada paso termina en la cola paso++ @0x55b40 — idéntico a la cola replicada
en `port/src/zone.c`/rayapp.c (orden rayapp.c-106744).

## 9. Cuerpos de handlers (retrazado [C05], B-M4.2)

> **REV. 2 (A-V11, cross-check ALFA)**: la rev. 1 de esta sección citaba
> 8 direcciones de llamada que NO corresponden al binario (mezcla con
> addrs Ghidra/otras funciones) y fusionaba los dos cuerpos de A5.
> Corregido contra dynsym + desensamblado insn-a-insn (los nombres son
> los de dynsym, addr dynsym − 1 bit Thumb).

Trazado de los cuerpos internos de cada handler (evidencia: desensamblado
`/tmp/bm4_handlers.asm` + literales pc-rel resueltos con
`(insn&~2)+4+imm` → word → slot = 0x79EB4+off → contenido; fórmula Thumb
literal pool estándar). Todos los slots viven en el anclaje GOT r5=0x79EB4.

### 9.1 B1 — reset (0x5576a..0x557c0)
- `clearAllUiEffects 0x4b4b4` (r0=modo*0x110f01, slot GOT 0x7925c→0x10edf1).
- `getGameReadyStatus 0x479f0` (bl @0x5576e; CORRECCIÓN A-V11: 0x43c98
  era erróneo) → si 0: `setNewUnitAndItem 0x4d76c`; si 1: `loadData
  0x4d9b0` con (s8)*slot (bifurcación @0x55770-82, ambos convergen).
- Después: `freeObject 0x47330` (@0x5578e), `clearDropItem 0x4e038`
  (@0x55792), `clearFieldAllUnit 0x47a54` (@0x55798), `clearMapTile
  0x23300` (@0x557a0, CORRECCIÓN A-V11; las 4 direcciones previas eran
  erróneas), slot loader (0x79458→0x10670c) = 0 @0x557aa (ldr @0x557a8,
  nit A-V17) → cola 0x55b40.

### 9.2 B2/B3/B4 — carga de mapa/tiles/imágenes (0x557c2..0x557fa)
- B2: `loadMap 0x25b6c` (args de 0x79458/0x79420). B3: `loadTile 0x23358`.
  B4: `loadGamePlayingImgs 0x606a0` + `loadObject` no aquí — B4 solo imgs.
- Los tres: slot 0x79458→0x10670c = paso++ vía cola; sin bifurcaciones.

### 9.3 B5/B6 — objetos y enemigos de campo (0x557fc..0x5580c)
- B5: `loadObject 0x472a4` + `eventGateCheck 0x24658` (r0 resultado gate).
- B6: `loadFieldEnemy 0x47ab8`. Ambos → cola paso++.

### 9.4 B7 — install/unidad (0x5580e..0x55822)
- `setAllUnitPosition 0x474a0`; luego `setCamera 0x23fe4` con
  (u, 2, -1, (s8)*slot) y `updateCamera 0x24098` (r0 = GOT 0x79318→0x11181c,
  struct cámara).

### 9.5 B8 — arranque (0x559cc..0x559f0)
- paso loader = 8 (strb @0x559d2, slot GOT 0x79368→0x110f05);
  `checkAutoLootItem 0x4f070` (@0x559d4); `setGameStatusGamePlaying(1)
  0x4a8c4` (@0x559da); `checkNewFreePowerDungeon 0x49f5c` (@0x559de) →
  si truthy: `putNewAlert(1,0x15) 0x4b350` (@0x559ea). SIEMPRE al final:
  `bl getCashDungeonPlayStruct 0x50d90` (@0x559ee — OMITIDO en la rev.
  previa de esta sección, detectado en A-V11).

### 9.6 A1 — tick playing (0x55b4a..0x55d86)
- `isAlert 0x4b30c` → si alerta: modo=3 (escritura modo*0x110f01 vía
  0x7925c, `b 0x55d86` @0x55d1a — el tick de playing ABORTA ese frame).
- `checkHaveEvent 0x24640` → si evento: `runEvent 0x276e0` y abort.
- `updateOurLeader 0x54f78`; loop `updateOurUnit 0x5bacc` sobre
  (s8)*r6[0] (GOT 0x794c4→0x111818, array unidades propias).

### 9.7 A5 — popups de loot (0x55bec..0x55c80) — CORREGIDO (A-V11;
### coincide con B-F5.7/rev.127 de ESTADO-BRAVO y fase0_boot_dungeons_otros §11)
- Contador (s32)*(GOT 0x79394→0x110a34) DECREMENTA (0x55bf8-bfa); si
  <= 0 → epílogo 0x55df4; al valer 5 (@0x55c6a) o 0xa (@0x55c00):
  - **hit 5** (0x55c6a-80, CUERPO PROPIO — no searchItemFromInven):
    `stopVib 0x60ca0` + `resetCutSceneAlphaEffect 0x466a4` +
    `clearAllUiEffects 0x4b4b4` + `initUnitAllBuffInfo(**GOT
    0x79318) 0x569a0`.
  - **hit 0xa** (0x55c06-68): `searchItemFromInven(0x310) 0x6295c`
    (0xc4<<2 @0x55c06-8) → si !=0: `setPopupInfo(0,-1,str@0x215ca+pc)
    0x2b334` + *(GOT **0x79238**) = 0 (@0x55c30, NO 0x79400) +
    `setPopupNextStepType(0x11) 0x277d8`; si ==0: **(GOT
    0x79400→0x110ae8) > 1 ? `setPopupInfo(0x11,…)` +
    `setPopupNextStepType(0x12)` : `setPopupInfo(0x12,…)` +
    `setPopupNextStepType(0x13)` (0x55c34-68). Literales 0xfff9d7/
    0xf03300 pasan directos como 4º arg de setPopupInfo.

### 9.8 A6(6) — fin de cutscene (0x55d9e..0x55dde) — CORREGIDO (A-V11.4)
- Loop i < (s8)(*(GOT **0x794c4**)→0x111818)[2] (@0x55d9e-dae; la rev. 1
  atribuía el loop al slot 0x79318→0x11181c, que es el ARG de
  updateUnitActionCount): por unidad del array `updateOurUnit`-familia
  0x55d8c; al salir: `updateUnitActionCount(*(0x79318→0x11181c)) 0x58ecc`
  (@0x55db0-b2) + `updateCamera 0x24098` + `checkRunCutScene 0x25274` →
  `runCutScene((s8)*(GOT 0x794e0)) 0x252c8` (@0x55dce, slot 0xfffff62c);
  `MC_knlFree 0x6bfc4` libera la cutscene (@0x55dde).

### 9.9 A2(2) — countdown de diálogo (0x55cfc..0x55d4e)
- Byte countdown (GOT 0x799f0→0x110950) con preset 0x14 si *(0x110951)==2
  (GOT 0x799ec, lectura @0x55d02). Al llegar 0: `nextDialogSetting
  0x4a6b8` → `putEvent(2,6,9) 0x245dc` (literal @0x55d36) +
  `setGameStatusGamePlaying` vía GOT 0x79378→0x110f00. Slot
  0x799e8→0x110938 = estado de cierre del diálogo.

Todo lo anterior verificado contra el desensamblado del binario; sin
inferencia no soportada. Coincide con la cola replicada en port/src/zone.c.
