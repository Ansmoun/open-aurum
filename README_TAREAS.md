# TAREAS — Qué falta por hacer (roadmap del port)

Objetivo: portar AurumBladeEX (`libGameNDKLIB.so`, ARM32/Thumb, NDK+JNI) a **C
limpio y legible**, subsistema por subsistema, con verificación contra el
binario original. Este documento es la guía operativa; `README_HECHO.md` es el
log de lo completado.

## Principios (no negociables)

1. **Nada de inferencia ciega ni "prueba y error" sin red.** Cada módulo del
   port nace del C decompilado (Ghidra) y se valida contra una prueba
   reproducible (render, test, o runtime con Frida).
2. Toda función porteada cita su dirección origen: `// drawUnitImg @0x70730`.
3. Discrepancia binario ↔ `docs/Aurum.md`: **gana el binario**, y se corrige el doc.
4. Cada subsistema debe poder probarse **offline en PC** (sin Android, sin GL:
   raster por software) antes de darlo por hecho.
5. Commits pequeños por subsistema; PRs draft mientras no haya golden tests.

## Hoja de ruta — milestones (M0-M9)

Modelo de referencia (proyectos de decompilación serios):

- **Cannonball** (OutRun): la lógica es limpia y los DATOS siguen siendo los
  originales — el port es un motor nuevo leyendo los mismos assets. Aquí ya
  es la regla: mapData/diaData/CHAR_DATA se leen tal cual.
- **DevilutionX** (Diablo): primero contratos (structs/offsets), luego
  "rebanada vertical" jugable; cada PR reemplaza una pieza y el juego sigue
  compilando. Es el loop que ya usamos (contrato → port → test).
- **sm64decomp / pokeemerald**: dashboard de progreso medible (% de
  funciones) y golden tests por módulo, no "a ojo". Aquí: % sobre las 1492
  funciones de `extracted/pdc/INDEX.txt`.
- **OpenGOAL** (Jak): cada milestone deja el juego EJECUTABLE y jugable en
  algún nivel; nunca un port que no arranca durante meses.
- **EasyRPG**: motor dirigido por datos y por eventos (lo que ya hace el
  subsistema event).

Milestones (cada uno = jugable/verificable en PC; sin GPU ni Android):

- [x] **M0 — Cimientos** (Sesiones 1-7): harness C99 + raster, paperdoll
      pixel-perfect, mapa+capa3+colisión, diálogos ES, eventos (putEvent/
      runEvent + checkNpcBox), movimiento del líder con velocidad real
      (unitWarMove/moveMap), unitpool, cámara, boss AI/anims, objdraw.
- [x] **M1 — NPCs** (Sesión 8): `setNpcUnitType @0x69724` real (u[0xa6]=2,
      kind de CHAR_DATA, sin setMyStat → velocidad 0 = estáticos, fiel al
      original; también `setOurUnitType @0x6975c` completo) + spawn de
      capa3: loop de loadMap @0x35b6c sobre capa3 (≥0x91 → tabla de
      triples, 0x101 records @Ghidra 0xd2f5c / ELF 0xc2f5c: [id_capa3,
      charIdx, type] → addNewUnit + setUnitObjPosition + celda a 0xFFFF;
      0xb7 → spawn points cap 20; 0xb4/0xb5 → objlist, ya portado en
      map.c) + `npc_register_occ` (setAllUnitPosition @0x574a0, loop tipo
      2). Verificado: los 278 mapas quedan cubiertos por la tabla estática
      (60 ids reales usados, 80 en tabla). Port `port/src/npc.{h,c}`, CLI
      `npc`, `tests/npc_test.py` 28/28 (referencia Python independiente).
      Fix colateral: unit_counts/unit_index del pool eran demasiado
      pequeños para 3 tipos (overflow detectado con ASan). Contrato:
      docs/contract_npc.md.
      Visual CERRADO (Sesión 8b): setUnitImageNumber @0x69290 completo en
      paperdoll.c (u[4..0x10]; rama monstruo checkMonsterCostumeStatus
      @0x68d1c, mask 0x7bf) + render de paperdolls por unidad en rayapp
      (caché por slot, arch -1 = nada, rombo solo si fallan los assets).
      Verificado con tests/npc_test.py (rama monstruo real, mapa 5).
- [ ] **M2 — Combate**: searchSwordUnitAttack + rama de ataque de
      unitWarMove (attack_pending, caseD_4), daño/hp (addHit/addKill),
      drops (`EQUIP_ITEM_DROPRATE_*`), spawnBossMonster. Tras M2 el juego
      es "caminar y pelear".
      **M2a CERRADO (Sesión 9)**: núcleo melee portado end-to-end
      (`normalHitUnit @0x61634` + órbita completa: elementDamage,
      withinRange, closeUnitBetween(Point), setHitNewPos,
      getTargetDirectionU, isBoss, canBossDamage, checkActivatedSkillBuff
      e índices de buff, decideRunByRandomRate (consume RNG SIEMPRE),
      searchCloseTargetInsideRange, setUnitAttackDirection,
      searchSwordUnitAttack, hitSwordAttack, ACTION_ATTACK_commonAct,
      addHit/addKill) + cableado en rayapp/move (on_attack_action /
      on_sword_attack) + **fix de layout de UnitStat** (offsets dispersos
      con asserts de compilación; antes escribía status @+0x08 y
      corrompía el record). Contrato `docs/contract_combat.md`; CLI
      `melee <mapId> [flags]`; `tests/attack_test.py` 9/9 (escenarios
      A-H). Queda M2b (combo/arma/varianza, rama líder de commonAct),
      skills (putMissile/blade), M2d (drops/rewards) — ver
      contract_combat §7.
- [ ] **M3 — UI in-game**: drawGameUIMapBox (barras hp/mp), inventario
      (itemicon, ITEM_DATA), skill tree (drawInGameMenuSkillTree @0x533f8),
      tienda (KAPRA_SERVICE_DATA).
      **AVANCE (Sesion 12)**: drawHPMPGage @0x37de2 PORTADO
      (`port/src/hud.{h,c}`, fill 2x6 desde playing_63.png, math idiv
      exacta, CLI `gage` + golden 10/10) + gauges HP/MP/nivel del lider
      integrados en el rayapp.
      **AVANCE (Sesion 13)**: drawWarStat @0x5bfd4 PORTADO COMPLETO
      (caja del lider 0x71717f/0x25252f α0x96, cara playing_15, retrato
      playing_64 α200 con blink <30% HP, barras right-aligned desde
      playing_65 HP/MP/3a, barra compacta de HP, buffs 8x8 playing_63,
      Lv desde u[0x90]) + drawNPCName @0x57eb0 (placas de nombre con
      filtro de distancia 0x1901 y focused por tiles DIRVEC,
      `port/src/npcname.{h,c}`) + drawMiniMap @0x51098 HUD +
      createDetailMiniMap @0x494e0 / drawDetailMiniMap @0x4d30c overlay
      con nombre del mapa (MAP_NAME @0xbad9f + KEY_STR,
      `port/src/minimap.{h,c}`) + infra de texto `port/src/uitext.{h,c}`
      (UiTextList: el texto NO va al canvas CPU, rayapp lo rasteriza ×2).
      CLI `npcname`/`minimap`/`warstat` + `tests/ui_test.py` 20/20
      (warstat con recompute pixel-exacto completo + sondas de color).
      Queda: marco real del gauge (caller corrompido en el pdc), numeros
      con sprites (drawImageNumber), quick-slots de skill
      (fcn.0003db36 lee u+0x1c..0x28), inventario/skill tree/tienda.
- [ ] **M4 — Pantalla principal y flujo**: jumptable de updateGamePlaying
      (máquina de estados), título → nueva partida (selectHeroTouch
      @0x4a7b0) → jugar, sin atajos de demo. Aquí muere el "demo hardcode"
      del rayapp (los 3 héroes/enemigos fijos pasan a venir de datos).
      **AVANCE (Sesion 13)**: máquina de estados en rayapp APP_TITLE →
      APP_SELECT_HERO → APP_PLAYING; título (drawMainMenu @0x39338:
      logo open_0 + menú KEY_STR_0..3, layout original ancla a
      screenW-0xe2 y desborda 480x320 → adaptación centrada documentada;
      navegación mainMenuKey @0x3a324, solo NEW GAME activo) y selección
      de héroe (drawSelectHero @0x50adc: nombre CHAR_NAME, preview
      paperdoll, 3 dots; confirm = charIdx = sel*6 como selectHeroTouch
      @0x4a7b0, que ya alimenta world_setup con datos reales). SFX de
      menú play(0x1b)/play(0x1c). Queda: jumptable de updateGamePlaying
      @0x65718 (productor BGM y estados 12+ reales), resto de entradas
      de menú (CONTINUE/ etc.), los compañeros sel*6+1/+2 siguen siendo
      spawn de demo.
- [ ] **M5 — Efectos**: partículas (createParticleObject), img/effects,
      emoticons, animaciones de skill (bloques 16-19 de entry0).
- [ ] **M6 — Audio**: BGM_LoadResource sobre sound/*.mp3 + SFX.
      **AVANCE (Sesion 13)**: `port/src/audio.{h,c}` (InitAudioDevice,
      BGM por UpdateMusicStream con pausa al abrir diálogo, SFX play(id)
      @0x68a20: ids <12 = BGM, 12..31 = SFX; 0x1b/0x1c = UI
      select/confirm) + audio_update() integrado al loop del rayapp.
      Queda: productor BGM real por mapa (jumptable de
      updateGamePlaying @0x65718; hoy track 0 provisional para el grupo
      1000 exterior) y wiring completo de SFX de juego.
- [ ] **M7 — Zonas (278 mapas)**: replay masivo con eventsim/move como
      golden batch por mapa; loadFieldEnemy, minimapa, portales/exits
      end-to-end.
- [ ] **M8 — Persistencia**: specialSave/load completos.
- [ ] **M9 — Validación Frida end-to-end**: comparativa runtime real
      (Redmi Note 11) vs port, mapa a mapa.

Herramienta transversal: **dashboard de progreso** — % de las 1492
funciones de `extracted/pdc/INDEX.txt` porteadas con test verde
(actualmente ~30 módulos). Práctica: cada milestone cierra con test
obligatorio + contrato actualizado; los hooks no-op restantes son la lista
de deuda explícita (resetMyStat fase B, handlers
26/27/30…; setUnitImageNumber ya es real, Sesión 8b).

## Fase 1 — Volcado masivo de pseudocódigo (base de trabajo)

- [x] Volcado completo: `extracted/pdc/` — 1492 funciones con nombre,
      0 fallos, con `INDEX.txt` (addr, nombre, líneas).
- [x] Formalizar el generador como `tools/dump_pdc.py` (ya no vive en /tmp;
      uso: `python3 tools/dump_pdc.py <so> <outdir>`).

## Fase 2 — Contratos por subsistema (extraer structs/formatos del decompilado)

Para cada módulo, primero el "contrato" (structs, offsets, formatos citando
direcciones), después el C limpio. Orden propuesto:

- [x] **image/atlas** — `createNewUnitImage` @0x534e4 (grid 5 columnas, par =
      tamaño (w,h)), `checkAndCreate<Slot>`, rutas por slot con excepciones
      lefthand<14→righthand y etclayer<14→boots (Sesiones 2-3).
- [x] **paperdoll** — modelo base completo VERIFICADO y porteado a C99
      pixel-perfect (`port/`, golden 19/19): idle/walk/attack × 4 dirs +
      muerte (Allen) + idle de Simurg y Enoshu (charIdx 1/2 via
      `charImageDefine`/`setPartyDefine`, `setUnitImageNumber` @0x69290);
      zorder, realCount, esqueleto 19 B, dropeo de espada/escudo al
      morir (el juego los suelta, confirmado por el usuario). Resuelto
      además (Sesión 5): variantes de paleta por héroe, flip (no existe,
      §17.5), `drawScalingUnit` y modos de `drawUnitImg` (§17). Queda:
      tintes 4/5/6 y texenv EX 2/3 (sin golden offline).
- [x] **map** — contrato completo verificado en `docs/contract_map.md`
      (Sesión 4): parseo exacto de `mapData_N.dat` (orden de capas y skips
      confirmado byte a byte), tiles 18x18 top-down (NO isométrico),
      composición del suelo en `createFullMap` @0x49aa4 (capa1 + overlay
      capa2 desde atlases `resultimage_%d`, 10 columnas), colisión via
      flags (loadTile + footprints de capa3), capa3 = lógica
      (objetos/portales/spawns). `loadEvent` y `drawMapObject` PORTADOS
      (Sesiones 5e: `port/src/objdraw.c` + contract_map §6.3; contract_map
      §6.5): drawMapObject cubre sombras, pulsos de alpha, humo e id 99;
      queda identificar los PNG de overlays (§6.4) y el origen de
      `tileInfo`.
- [x] **dialogs** — PORTADO Y VERIFICADO (Sesión 5): `port/src/dialog.{h,c}`
      + modo CLI `dialog` + `tests/dialog_test.py` (referencia Python
      independiente, 1256/1257 ok; EDIADATA93 = anomalía también presente en
      el binario). Formato real u16 LE documentado en `docs/Aurum.md` §7.2
      (corregido a favor del binario).
- [x] **events** — PORTADO (Sesion 6): `port/src/event.{h,c}` + modos CLI
      `events`/`eventsim` + `tests/event_test.py` (556/556 volcados
      identicos contra referencia Python independiente, 2374 records /
      278 mapas). loadEvent/putEvent/runEvent/checkEvent/runResult +
      searchDialogCheck/eventGateCheck/checkNpcBox; handlers de accion
      via EventHooks. Contrato: docs/contract_events.md. Queda: handlers
      26/27/30 (solo log) y quirk 0x9a..0x9f del handler 1 sin portar.
- [x] **boss** — PORTADO Y VERIFICADO (Sesion 5e noche): datos por fase
      (19 B/fase, umbrales 70%/30%) + maquina de patrones en
      `port/src/bossanim.{h,c}` (golden 25640/0) y AI `updateBossUnit
      @0x5cd68` en `port/src/boss.{h,c}` (golden 217352/0; timer
      0x11C470, repeticiones 0x11C440, teleport frame&1, RNG
      nondeterminista inyectable). Contrato: docs/contract_boss.md.
- [ ] **game logic (resto)** — ver milestones M2 (combate) y M3 (items/
      tienda) en la hoja de ruta: habilidades del héroe en combate,
      `ITEM_DATA`, `SKILL_DATA`, `EQUIP_ITEM_DROPRATE_*`,
      `KAPRA_SERVICE_DATA`, spawn de minions (`spawnBossMonster @0x5ccb4`).
- [ ] **audio** — `BGM_LoadResource`, `sound/` (WAV/OGC?).
- [ ] **UI / input / save** — menús (`drawInGameMenuSkillTree` @0x533f8, …),
      touch, `specialSave` restante.

## Fase 3 — Harness offline en PC

- [x] `port/` en C99 compilable en x86 (Makefile; binario `build/paperdoll`).
- [x] Loader de assets: `.dat` (atlas/define/setname/animdata), PNG (stb_image),
      tablas del ELF (`port/src/tables.h`), mapData (`port/src/map.c`),
      diálogos (`port/src/dialog.c`).
- [x] Raster por software: subimágenes con alpha idéntica a PIL
      (`port/src/raster.c`); escalado nearest (`canvas_blit_scaled`, Sesión 5).
      Pendiente: tintes (modos 4/5/6), texenv EX (2/3).
- [x] `main()` de demo: cargar Allen, recorrer estados × direcciones × frames,
      volcar PPM (con celdas 80×80 y recorte idéntico al original); modos
      `dialog`, `map`, `mapfull`, `scaled`.

## Fase 4 — Golden tests (la "prueba satisfactoria" automatizada)

- [ ] Renders de referencia del port: Allen/Simurg/Enoshu, idle/walk/attack/muerte,
      4 direcciones, todos los frames → `tests/golden/`
      (referencia actual: `tools/verify_paperdoll.py idle|death` →
      `docs/evidencia/*.png/.txt`).
- [ ] Comparación pixel-diff automatizada contra:
      - `tools/verify_paperdoll.py` (referencia Python),
      - capturas del juego real vía Frida (`hook.js`, `tools/run_frida.py`)
        en el Redmi Note 11,
      - `tools/visor_paperdoll.html`.
- [ ] Criterio de "hecho": test verde = el port replica el original frame a frame.

## Fase 5 — Pendientes técnicos concretos (atacar con el mismo loop)

- [x] **movimiento del líder** — PORTADO (Sesion 7): `port/src/move.{h,c}`
      (unitWarMove @0x64808 + moveMap @0x69cc8 + checkNextFieldMovePos
      @0x2452c + checkPositionMove @0x2369c) con la velocidad REAL u[0x83]
      (héroes = 8 via setMyStat; enemigos = CHAR_DATA[charIdx*0x1a+6]; se
      eliminó el HERO_BASE_SPEED 9 inventado), intercambio con unidades
      nuestras, parada en NPC (checkNpcBox), rotación-búsqueda lateral y
      centering vertical. CLI `move` + `tests/move_test.py`. Contrato:
      docs/contract_move.md. Queda: combate (searchSwordUnitAttack),
      caseD_4 y moveFieldUnitToTarget @0x6a2b4 (seguidores fieles).
- [x] **Ancla (sx,sy) del header de atlas** — RESUELTO Sesión 2: el par es el
      **tamaño (w,h)** del sprite; contenido anclado a la esquina sup-izq de la
      celda (`createNewUnitImage` @0x534e4).
- [x] **`defineRealCount`** — RESUELTO Sesión 2: son tablas en .rodata del ELF
      (direcciones por slot en README_HECHO.md Sesión 2); visibilidad:
      frame ≥ realCount[slot][imgID] → slot oculto; body ≥ → unidad sin dibujar.
- [x] **`animDataDefine`: formato** — RESUELTO Sesión 2:
      `[flag=0][count=149] + 149 × [n][n × [len][len B]]`; entry0 = 20 bloques.
- [x] **Renderizar walk y attack (bloques 4-11) y las 4 direcciones** —
      hecho (Sesión 3); golden C pixel-perfect en idle/walk/attack × 4 dirs.
      Los records con zconfig=70 NO se usan en walk/attack de Allen.
      En walk dirs 1/3 etclayer queda oculto (f=70 = sentinela "sin frame").
- [x] **etclayer id<14 carga bootsData/bootsImage** (Sesión 3,
      `checkAndCreateEtclayer` @0x54874): era la capa trasera de
      pierna/brazo que faltaba; paperdoll completo verificado con analyzer
      (2 brazos, 2 piernas).
- [x] **Contrato del subsistema mapa** — RESUELTO Sesión 4:
      `docs/contract_map.md` (parseo exacto, createFullMap, colisión,
      capa3, offsets del struct) + `tools/render_map.py` + evidencia PNG
      de mapData_0/1/3 (suelos coherentes: pueblo, mazmorra, paso de
      montaña).
- [x] **Variantes 0-4 de cada héroe** — RESUELTO Sesión 5: la variante es el
      par (fileId, paleta) de las tablas de pares del ELF; `setUnitImageNumber`
      @0x69290 resuelve (orig, variante de `charImageDefine`) -> id de traje;
      `atlas_load_variant` aplica la paleta. Golden en verde.
- [x] **UNITPOOL (spawn de unidades)** — RESUELTO Sesion 5e-2 (hallazgos
      §20.10, `docs/contract_unit.md` §9): `spawnMonster @0x4926c`,
      `addNewUnit @0x46df8`, `getUnitFromPool @0x46dc0` (pool 0x28 x stride
      0x1E0, byte 0xD8 = used), `dropUnit @0x238cc` (espiral de 4 bordes,
      radios 1..4), `checkPositionMoveO @0x23728` (layout del board: flag
      `+0xD+x*0x33+y`, ocupante `+0x4728+x*0x33+y`, w/h @+0x5155/56),
      `setEnemyUnitType @0x596f4` (CHAR_DATA stride 0x1A), `getEnemyType
      @0x5b44c` (tabla @0x778E7). Port `port/src/unitpool.{h,c}` + CLI
      `unitpool` + golden `tests/unitpool_test.py` **1729/0**. Hooks aun
      no-op: setMyStat @0x5fda8 (desde Sesion 5e-2 real en mystat.c;
      queda el hook de inyeccion). setUnitImageNumber @0x59290 y
      setNpcUnitType/setOurUnitType ya son reales (Sesion 8/8b).
- [x] **setMyStat @0x5fda8** — RESUELTO Sesion 5e-2 (commit 0fc0e7a,
      hallazgos §20.11): portado a `port/src/mystat.{h,c}` + CLI `mystat` +
      golden `tests/mystat_test.py` **120/0**. Slots GOT resueltos (CHAR_DATA
      @0x10049c, MAP_DATA @0xbe2d6 278x0x24, hardcoreMode, currentFieldMap,
      nextFieldMap, tmpElement, 10 globals u16 de party exp). **Bug critico
      documentado**: .got/.data tienen `file_off = vaddr - 0x1000` (leer
      vaddr como offset da basura; §20.11).
- [x] **resetMyStat @0x5d174 fase A** — RESUELTO Sesion 5e-2 (commit
      d8e2049, hallazgos §20.11): preambulo + nivel por maptype del mapa
      SIGUIENTE + check maptype 6 del mapa ACTUAL + exp por kind + bloque
      de elemento + formulas de clase (jumptable uhi @0x5d424, cases
      0/8/9,1,2,3,4/7,5,6,10 verificados contra asm). Port
      `port/src/resetstat.{h,c}` + CLI `resetstat` + golden
      `tests/resetstat_test.py` **82/0**. Pendiente: tail LAB_0006d91e
      (equipo/inventario con getItemWeaponStyle + ITEM_DATA) y FUN_0006d95e
      (hooks inyectables ya en el port).
- [ ] **resetMyStat fase B (tail LAB_0006d91e @0x5d91e)**: check de
      CHAR_DATA u16@rec+2 != 1 -> FUN_0006f832; hp/def*4/5 via
      div(v,-5); agregacion de equipo (struct heroe 0x11e872: weapon
      @0x9f, shield @0xd4) + getItemWeaponStyle + ITEM_DATA + inventario
      y cristales.
- [ ] **FUN_0006d95e @0x5d95e** (subrutina del preambulo de resetMyStat;
      escribe 0x20/0x28/0x2c/0x2d y globals; devuelve r2 via
      extraout_r2).
- [ ] **Tablas de stats de clase**: CLASS_BASE_STAT_DATA @0x100460 (36 B) y
      CLASS_LEVEL_UP_STAT_DATA @0x100454 (12 B) volcadas en gamedata.h.
      Consumidor de CLASS_BASE_STAT_DATA localizado: el TAIL de resetMyStat
      (literal 0xfffffbe8 @0x5dbdc, slot 0x79a9c -> 0x100460; zona >
      0x5d91e = fase B). Falta el de CLASS_LEVEL_UP_STAT_DATA.
- [ ] **Writer de ocupantes solidos `idx|0x80`** del board (abierto en
      hallazgos §20.10.3): quien escribe esos bytes y con que semantica.
- [ ] Bloques 16-19 de entry0: son ANIMACIONES DE SKILL (Sesión 5, §6 de
      `docs/Aurum.md` corregido; indexadas por getHero/BossSkillMotionAnimNumber);
      falta clasificar los records individuales y portar los skills.
- [ ] Estados de `getSetNameDefineIdx` truncados (3, 5+; especiales 11/12/14/45).
- [ ] Zona no verificada del block de unidad: `0x7a8..0x8af` (264 B).
- [x] `unit[0xc9]` (modos 0-10 de `drawUnitImg`) y `unit[0xcc]` — RESUELTO
      Sesión 5 (hallazgos §17): modos 1/2/9 = drawScalingUnit (escala), 3/10 =
      alpha (0xcc = alpha 0-255), 4/5/6 = tinte por color, resto = blit plano;
      `drawUnitImg` @0x70730 mapeado por completo.
- [x] `drawScalingUnit` (unidades escaladas) — RESUELTO Sesión 5: portado
      (`paperdoll_draw_frame_scaling`), semántica verificada en el motor
      (factor 1+S/10; enemigos tipo 1/4 = modo 9 escala 5; flash = modo 2
      escala 10); golden `tests/scaled_test.py` 9/9 pixel-exacto.
- [x] Flip del paperdoll — RESUELTO Sesion 5 (hallazgos §17.5): NO EXISTE.
      `getMiniDirectionOld @0x70d20` (tabla ELF 0x778f4 [1,2,2,2,3]; dirs
      {0,1,7}→0, {2}→1, {3,4,5}→2, {6}→3; diagonales reusan arte
      frontal/trasero). `GRP_SetFlipType` jamás se llama en la ruta de
      unidades. Portado como `paperdoll_mini_dir`.
- [x] Flip del lefthand — RESUELTO por la misma vía (no hay espejado;
      lefthand usa su propio arte).
- [x] `createChangePaletteImage` (paletas por ID) — RESUELTO Sesion 5d noche
      (hallazgos §19): swap de PLTE sobre el PNG indexado con la paleta del
      `<slot>Data_<id>.dat` (tabla: byte@4 = nº de paletas, entradas 5 B
      [id][offset BE32] desde +5; sin match -> paleta 0); `palette_id < 0` ->
      PNG plano (JNI_CreateImage con el nombre, verificado en desensamblado).
      Ya estaba porteado de alto nivel en `atlas_load_variant`; auditoria
      659/659 pares resuelven a archivos existentes. Queda: uso de los
      strings del cache (nombres de items, no afecta al render).
- [x] Corregir `docs/Aurum.md` §3.1 (5 columnas + par = tamaño (w,h)), §6
      (bloques 16-19 = skills) y §7.2 (formato u16 LE real) — Sesión 5.
- [x] Cámara/viewport y ROI de render del motor — RESUELTO Sesion 5 noche
      (hallazgos §18): struct board 0x5155-0x51a6 decodificado; cOtP @0x70d04
      = tile*18+9; setCamera @0x33fe4 (modos 0/1/2); updateCamera @0x34098
      (18 px/frame, snap <18, clamps, centrado >>1, shake con cap 2);
      setDrawLimit @0x33e78 (ventanas de tiles con márgenes 5/1/+18);
      drawMap @0x33b3c = UNA imagen precompuesta + unidades en
      `unit[0x92]-camX_draw` (board+0x472c celdas, stride 0x33/fila) y
      objetos (board+0x32da, stride 0x66). Port `port/src/camera.{h,c}` +
      modo CLI `camera` + `tests/camera_test.py` 7/7.
- [x] Grid de celdas de unidades — RESUELTO Sesion 5 noche (hallazgos §18.9):
      escritores `setUnitMapObjPosition @0x335d0` / `removeUnitPosition
      @0x33598` (base board+0x4728, id en +4, sentinelas 0x7f/0xff),
      `cPtO @0x70d10` = px/18, protocolo de setAllUnitPosition/movimiento.
      **Frame end-to-end**: modo CLI `frame` (mapa precompuesto + camara +
      grid + paperdoll en la posición exacta de drawMap) con golden
      `tests/frame_test.py` 5/5 maxdiff=0. **drawMapObject @0x46094 CERRADO**
      (Sesion 5e: port/src/objdraw.{h,c} + golden 4856/0 a nivel de ops de
      render; pendiente solo identificar los PNG de overlays, contract_map
      §6.4). El ORIGEN de la textura
      precompuesta quedo cerrado en §18.10: createFullMap @0x49aa4 es un
      render-a-textura 1024x1024 (capa1 siempre + capa2 si v!=-1) y el
      layout del board es capa1 0xA36 / capa2 0x1E88 / capa3 0x32DA
      (u16 column-major, 51 columnas fijas).

## Definition of Done por módulo

1. Existe contrato documentado con direcciones del binario.
2. Existe C limpio en `port/` compilable.
3. Existe test golden que lo compara contra el original.
4. `README_HECHO.md` actualizado con la evidencia.
