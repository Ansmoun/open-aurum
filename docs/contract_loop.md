# Contract LOOP PRINCIPAL/JUEGO — trazados 1:1 (lane ALFA)

Subsistema LOOP PRINCIPAL/JUEGO de `ia-read/SUBSISTEMAS.md`. Trazado propio
capstone (`tools/fase0_dis.py`) sobre `extracted/lib/armeabi/libGameNDKLIB.so`
(ELF = Ghidra − 0x10000). Corroborado contra el análisis Fase 0 de BRAVO
(`docs/fase0_loop_principal.md`, verificado con `tools/fase0_verify.py`).
Convención de anchors: `add rX, pc` lee PC = addr + 4 SIN alinear;
`ldr rX, [pc, #imm]` → literal en ((addr + 4) & ~3) + imm; slot GOT resuelto
leyendo su word (v2o: 2º LOAD 0x790c4..0x1062d4 → file off = vaddr − 0x10000).

## 1. Flujo de juego: pause/resume/destroy/setGameSpeed — u252 (CERRADO trazado 1:1, sin port)

### pauseGameInfo — 0x225ac (2 B, dynsym #387 `pauseGameInfo` 0x225ad size 2)
- Cuerpo completo: `bx lr`. **Stub NO-OP** (1 insn, verificada).
- El pause/resume real vive en el flujo de estado (paintGame2/updateGame2,
  PORTADAS). Nada que portear.

### resumeGameInfo — 0x225ae (2 B, dynsym #388)
- Cuerpo completo: `bx lr`. **Stub NO-OP** (1 insn, verificada).

### destroyGameInfo — 0x225a2 (10 B, dynsym #386, 4 insns)
- `push {r3, lr}` @0x225a2; `movs r0, #1` @0x225a4; `bl 0x6b2a0` @0x225a6;
  `pop {r3, pc}` @0x225aa.
- 0x6b2a0 = **NET_CloseSocket1** (dynsym #145, Thumb 0x6b2a1, 60 B). Equivalente
  a tail-call `NET_CloseSocket1(1)` — solo cierre de socket de red.
- Clasificación: hook de teardown de la partida, lado RED → **OMITIDA (red)**
  (decisión Ansmoun 2026-12-01); el calle es OMITIDA-red, la wrapper se queda
  ENTENDIDA-sin-port como hook. Corroborado `docs/fase0_loop_principal.md` §2.

### setGameSpeed — 0x4f0a0 (52 B, dynsym #1610, pool 0x4f0d0..0x4f0d4)
- Prólogo: `push {lr}`; `subs r0, #1`; `cmp r0, #4`; `bhi 0x4f0cc` (pop) —
  gate `1 <= v <= 5` (unsigned, fuera de rango NO escribe).
- Switch `__gnu_thumb1_case_uqi` (`bl 0x6e990` @0x4f0ae): tabla de 5 bytes en
  0x4f0b2 = `0b 09 07 05 03` (leídos del binario, elfread). El helper hace
  `lr += 2*tabla[r0]` con base lr = 0x4f0b2 → destinos:
  - v=1 → 0x4f0c8: `movs r2, #0x46` (70)
  - v=2 → 0x4f0c4: `movs r2, #0x37` (55)
  - v=3 → 0x4f0c0: `movs r2, #0x28` (40)
  - v=4 → 0x4f0bc: `movs r2, #0x19` (25)
  - v=5 → 0x4f0b8: `movs r2, #0x0a` (10)
- Destino: `ldr r3, [pc, #0x24]` @0x4f0a8 → pool 0x4f0d0 = 0x2a28e;
  `add r3, pc` @0x4f0aa (base 0x4f0ae) → slot **GOT 0x7933c** → valor
  **0x106744** (verificado elfread) = **`gameSleepTime`** (dynsym #405:
  OBJECT 2 B @0x106744). Cierre: `strh r2, [r3]` @0x4f0ca → *(s16)0x106744 = delay.
- **Semántica**: velocidad de juego = delay de frame en halfword
  `gameSleepTime`: {70, 55, 40, 25, 10} para v 1..5 (menor = más rápido).
  Fuera de 1..5: sin efecto.
- **CORRECCIÓN de identificación**: `docs/globals.md` fila 0x106744 la describía
  como el s16 de spawn del loader (1→2, strh @0x55a4a). Verificado insn-a-insn:
  el paso 8 del loader (0x55a3e..0x55a50) usa OTRO slot — `ldr r3,[pc,#0x258]`
  @0x55a3e → pool 0x55c98 = 0xfffff688 → GOT **0x7953c** → **0x110a16**
  (pigMapStatus/charIdx Select, dynsym) — NO 0x106744. 0x106744 es
  `gameSleepTime` y su escritor verificado es setGameSpeed. Fila corregida in
  situ en globals.md.
- **IMPACTO EN EL PORT (RESUELTO — ORDEN rayapp.c-106744)**: `port/src/zone.c`
  replica el bloque 1→2 / ==2 sobre el par, y `rayapp.c` lo cableaba a la
  dirección 0x106744 — el binario usa 0x110a16. REWIRE u264: campo renombrado
  a `p_110a16` (zone.h/zone.c) y wiring `z->p_110a16 = (short*)&g_z_110a16`
  en rayapp.c (storage compartido con el env de eventtime `g_ztenv`, igual
  que el binario: updateEventPlayTime escribe *(u16*)*(GOT 0x7953c)).
  Verificación: make all sin warnings + zone_test 20 OK + bootconfirm 7/7 +
  bootload 4/4.
- Callers: `loadOption` bl @0x4f13e (tras leer el byte de opciones; rama
  `cmp r0, #0; ble` — solo aplica si el valor leído > 0). Handlers de menú vía
  tabla (ver `docs/fase0_gamemenupaint_jt.md`).

## 2. getProcessingType — 0x27c20 (20 B, dynsym, pool 0x27c30) — u252 (CERRADO, getter 1:1)

- `ldr r3, [pc, #0xc]` @0x27c20 → pool 0x27c30 = 0x519be; `add r3, pc`
  @0x27c22 (base 0x27c26) → slot **GOT 0x795e4** → **0x10eb0d**.
- `ldrb r0, [r3]`; `lsls r0, #0x18`; `asrs r0, #0x18` → **return (s8)*0x10eb0d**
  (byte de processing type, sign-extend).
- Par exacto de `setProcessingType` 0x27c10 (PORTADA, strb al MISMO slot
  0x795e4 → 0x10eb0d — verificado pool 0x27c1c = 0x519ce → slot 0x795e4) y de
  `setProcessingCounter` 0x27c00 (PORTADA, slot 0x795e0 → 0x10eb10, u228).
- Consumidor documentado: drawMakingItemPopup lee el type como selector de
  fabricación 0/1/2/3 (globals.md fila 0x10eb0d, u224).

## 3. freeGamePlayingImgs — 0x606b8 (28 B, dynsym 0x606b9) — u252 (CORREGIDO u286)

**CORRECCIÓN u286 (capstone + dynsym, insn-a-insn)**: la versión u252
decía "6 bl alfamilia free\* (freePlayingImgs 0x60454, freeCombatEffectImgs
0x604d0, freeEmoticonImgs 0x60548, freeItemIconImgs 0x605c0,
freeSkillIconImgs 0x60638, freeTmpImgs 0x6066c)". El binario real
(0x606a0..0x606b6) es `push {r3, lr}` + **5 bl a los LOAD** + `pop {r3, pc}`:

1. `bl 0x603cc` = **loadPlayingImgs** (dynsym; 74 imgs lazy, ver
   contract_map §6.6)
2. `bl 0x6048c` = **loadCombatEffectImgs** (17 imgs)
3. `bl 0x60504` = **loadEmoticonImgs** (9 imgs)
4. `bl 0x6057c` = **loadItemIconImgs** (7 imgs, contract_save §5)
5. `bl 0x605f4` = **loadSkillIconImgs** (3 imgs)

- Sin freeTmpImgs (0x6066c existe pero NO es llamada desde aquí).
- El nombre dynsym "freeGamePlayingImgs" es engañoso: el cuerpo es un
  (re)cargador de las imágenes de partida (los load\* son lazy-load
  sprintf+createImage, contract_map §6.6). Los free\* son funciones
  separadas llamadas desde otros puntos.
- PORTADA en u286: `zone_free_game_playing_imgs(ZoneLoadImgsEnv*)` en
  port/src/zone.c (5 loaders inyectados como hooks + log de orden).
  Golden: tests/gpi_golden.c + gpi_test.py.

## 4. initDefenseMode — 0x53b04 (0xb0 B, dynsym, pool 0x53b80..0x53bb2) — u252 (CERRADO trazado 1:1, sin port)

- GOT base r3 = *(0x53b80) + 0x53b10 = 0x263a4 + 0x53b10 = **0x79eb4** (verificada).
- Sin bl: todo vía pool (verificado 0x53b04..0x53b7e).

Secuencia (todas las slots verificadas con elfread + dynsym):

1. `*(s16)0x10fdc2 = 0` — **waveSpawnCount** (pool 0x53b84 → GOT 0x79b94).
2. `*(s16)0x10fdc0 = 0` — **waveSpawnIndex** (pool 0x53b88 → GOT 0x79a80).
3. `*(s16)0x10fdbe = 1` — **waveLevel = 1** (pool 0x53b8c → GOT 0x79b98).
4. Copia de mapa: `ldr r0,[pool 0x53b90]` → GOT 0x79324 → **0x110efe**
   (currentFieldMap, fuente); `ldr r1,[pool 0x53b94]` → GOT 0x79530 →
   **0x10fdb8** (b4MapNumber, destino); `ldrh/strh` →
   **b4MapNumber = (s16)currentFieldMap**.
5. Posición del héroe: `r1 = *(pool 0x53b98 → GOT 0x79318) = *(unitIndex
   0x11181c)` = héroe; `b4HeroXPos (0x10fdb6, pool 0x53b9c → GOT 0x79534) =
   (s16)hero[+0x92]`; `b4HeroYPos (0x10fdb4, pool 0x53ba0 → GOT 0x79538) =
   (s16)hero[+0x94]`.
6. Key de búsqueda: `r6 = (s8)*(pool 0x53ba4 → GOT 0x79598 → 0x110a1e
   crystalDungeonNumber, ldrsb)` − 10.
7. Bucle de tabla (r2 = offset byte, step 0xe; límite por **LDR literal
   directo** `ldr r1,[pc,#0x3c]` @0x53b6e → pool 0x53bac = **0x1324** — NO es
   GOT: el pool ES el dato): tabla **0xb94e0** (pool 0x53ba8 → GOT 0x795a0),
   `r1 = r2 + tabla`. Por record: `key = (s16)[rec+0]` (ldrsh r5=0); si
   `key == r6`: `val = (s16)[rec+2]` (ldrh + lsls/asrs 16 = (s16)); si
   `val + 1 != 0` (beq salta si val == −1) → `r0 = val` (se queda con el
   ÚLTIMO match válido).
8. Cierre: `r0 += 1`; `strh r0, [*(pool 0x53bb0 → GOT 0x79a84 → 0x10fdba)]` →
   **waveSpawnTotalNumbers = índice + 1**.

Estructura de la tabla (volcada completa con elfread/pyelftools):
**0xb94e0..0xba804 = 0x1324 B = 350 records × 0xe**:
`[s16 grupo][s16 índice oleada][s16 itemId][s16 id2][s16 −1][s16 −1][s16 N]`.
7 grupos × 50 records exactos (grupos 0..6 = crystalDungeonNumber − 10); por
grupo, índice corre 0..(n−1) y el resto del record es relleno (−1,−1,−1) —
65 records de relleno en total; el grupo 6 llena los 50 (índice 0..49).
`waveSpawnTotalNumbers` = nº de oleadas del dungeon de cristal actual.
Semántica: prepara el modo defensa (oleadas) del dungeon de cristal: resetea los
contadores de oleada a 0/0/1, guarda mapa y posición del héroe (los mismos
slots que freePigDungeonInfo restaura, u246 — es su escritor), y fija el total
de oleadas desde la tabla.

- Caller: ÚNICO `bl 0x53b04` @0x562fc (barrido BL exacto S/I1/I2 sobre PT_LOAD,
  decodificador completo de 25 bits — dentro de updateGamePlaying 0x55718,
  PORTADA; par con checkDefenseMode 0x53bb4, PORTADA en combat.c).

## PENDIENTES

- (PREGUNTA al COORD, ref rayapp.c/zone.c) Rewire del par 1→2/==2 del paso 8
  del loader a 0x110a16 (ver §1 setGameSpeed — corrección).
- gamePlayingPressTouch/ReleaseTouch (+2 gemelos iPad) y handlePressButton:
  unidades siguientes de esta cola.
