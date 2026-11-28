# HECHO — Registro de trabajo completado

Log de avances del port de AurumBladeEX. Cada entrada lleva evidencia verificable
(dirección del binario, script, o imagen).

---
## Sesion 13: UI COMPLETA (nombres NPC + minimapa + drawWarStat) + AUDIO + TITULO/SELECCION DE HEROE

### 1. Tabla de strings del arsc — strtable (getLocalizedString @0x2cc74)

- `tools/extract_strings.py` extrae 2059 strings del resources.arsc
  (clave NUMERO -> texto, idioma psh) y genera `port/src/strtable_data.h`.
- `port/src/strtable.{h,c}`: `strtable_get_key` resuelve `KEY_STR_N` y
  claves crudas (`CHAR_NAME`, `MAP_NAME`); `strtable_get_map_name`
  resuelve MAP_NAME @0xbad9f (278 x 0x31, termino confirmado justo antes
  de MAP_DATA @0xbe2d6) con KEY_STR o texto UTF-8 crudo.
- Fix del extractor: escapado de `\n`/`\r`/`\t` (antes inyectaba saltos
  literales en el header generado).

### 2. Placas de nombre de NPC (drawNPCName @0x57eb0)

- `port/src/npcname.{h,c}`: filtro dist^2 < 0x1901 al lider; focused =
  tile lateral del NPC (DIRVEC[0,2,4,6]) ocupa al lider Y tile frontal
  del lider (DIRVEC[u[0x97]]) ocupa al NPC; nombre =
  CHAR_NAME[charIdx*0x39+8] via strtable; caja FillBox negro α0x99 +
  DrawBox 0x63d2:0x5e5e5e + texto centrado 0xd1b0ff:0xababab.
- Integrado en rayapp: las placas se encolan por UiTextList y el marco
  dibuja caja+texto tras UpdateTexture.

### 3. Minimapa (drawMiniMap @0x51098 HUD + createDetailMiniMap @0x494e0 /
###    drawDetailMiniMap @0x4d30c overlay)

- `port/src/minimap.{h,c}`: textura 2x2 px por tile del mapa (mapData_0
  50x50 -> 100x100), HUD con marco/clip 45x45 y marcador del lider
  (u+0x92/0x94 escalado a w*0x12), overlay centrado con caja 0x1a del
  mapa actual + nombre del mapa + prompt KEY_STR_192 ("Switch to Detail
  Map"); tecla M alterna el overlay. Icono de flag del overlay: deuda
  (flag==0).

### 4. drawWarStat @0x5bfd4 PORTADO COMPLETO (`hud_draw_war_stat`)

- Caja del lider (sw-0x87, 0x34, 0x87, 0x19) borde 0x71717f fill
  0x25252f α0x96; nombre color u[0x6c]?0xc083ff:0xb3b3c4; cara
  playing_15; Lv 0xff9c00 desde u[0x90] (nivel real, confirmado por el
  asm; u[0x70] NO es el nivel); barra compacta de HP (sw-0x5f, 0x45,
  0x5a, 3) fill hp*0x59/hpmax rojo 0xf32f06; retrato playing_64 α200 en
  (2,2) con parpadeo triangulo tick%12 si HP<30%; barras right-aligned
  desde playing_65 (HP 0x1f,5 / MP 0x1f,0xe / 3a u+0x88 0x1f,0x16) con
  srcx = barW - fill; buffs 8x8 playing_63 blink tick%6.
- Reemplaza a los gauges de la Sesion 12 en el rayapp (el gage CLI/golden
  queda como verificacion del primitivo).
- Texto: `port/src/uitext.{h,c}` — UiTextReq encoladas (max 24) y
  rasterizadas por el front-end (raylib DrawText x2); el canvas CPU se
  queda sin texto (igual que los dialogos).

### 5. Audio (`port/src/audio.{h,c}`)

- InitAudioDevice + BGM (LoadMusicStream/PlayMusicStream +
  `audio_update()` con UpdateMusicStream en el loop) + SFX `play(id)
  @0x68a20` (ids <12 = BGM, 12..31 = SFX; 0x1b=27 select, 0x1c=28
  confirm). Pausa automatica del BGM mientras hay dialogo abierto
  (audio_set_paused(g_audio, g_dlg_open)).
- Deuda: productor BGM real por mapa (jumptable de updateGamePlaying
  @0x65718 no recuperada del pdc); hoy track 0 provisional para el grupo
  1000 exterior.

### 6. Pantalla principal y seleccion de heroe (M4)

- Maquina de estados en rayapp: APP_TITLE → APP_SELECT_HERO →
  APP_PLAYING (world_setup ahora es `world_setup(int leader_char)` y
  todo el init vive ahi).
- Titulo (drawMainMenu @0x39338 + mainMenuKey @0x3a324): logo open_0
  (322x216) + 4 entradas KEY_STR_0..3; el layout original ancla a
  screenW-0xe2 / screenH-0x5b y desborda 480x320 -> adaptacion centrada
  documentada (logo (79,10), cajas 200px x=140, y0=150, spacing 0x32).
  Solo NEW GAME activo (como mainMenuKey con la tabla [77,72,1,33,73,
  66,120,68]); SFX 0x1b/0x1c en navegacion/confirm.
- Seleccion (drawSelectHero @0x50adc + selectHeroTouch @0x4a7b0):
  CHARACTER=KEY_STR_5, nombre CHAR_NAME, preview paperdoll del heroe en
  (240,230), 3 dots, "Select"=KEY_STR_6; confirm -> charIdx = sel*6 que
  alimenta world_setup (heroes sel*6, sel*6+1, sel*6+2; companeros aun
  de demo) + BGM.

### 7. Verificacion

- `tests/ui_test.py` NUEVO: 20 checks (strtable 3, npcname 5, minimap 4,
  warstat 8) con referencia Python independiente; warstat incluye
  recompute pixel-exacto de TODA la cobertura del canvas (caja+cara+
  retrato+barras+cajaLv, union exacta) y sondas de color por run
  (ROW y x0 x1 rrggbb) para la barra compacta solapada por la caja:
  **20/20**.
- Suite completa regresion: 21/21 archivos de test verdes.
- Smoke del rayapp con dump de frames (stub): titulo (f001) →
  seleccion (f003) → juego (f010+: minimapa HUD blanco, retrato,
  warstat blend sobre el mundo) → overlay M oscurece fondo y el
  minimapa pasa bajo el overlay → hold RIGHT anima el mundo frame a
  frame.

### Deuda nueva documentada

- Marco gauge real (caller corrompido en el pdc), drawImageNumber,
  quick-slots, jumptable de updateGamePlaying (estados 12+ y productor
  BGM), icono flag==0 del overlay, dirty-rect del UpdateTexture.

---
## Sesion 12: RENDER DE UNIDADES DESDE EL POOL + CADENA DE SEGUIDORES + HUD (drawHPMPGage @0x37de2)

### 1. NPCs/objetos que desaparecian al acercarse — dos causas de raiz

1. **`npc_register_occ` leia la posicion como byte** (`u[0x92]` en vez del
   `short` de `u+0x92`): NPC en px 279 registraba `279&0xff=23` -> tile 1.
   Los NPC quedaban fuera del grid de ocupantes. FIX en `port/src/npc.c`
   (cast `(const short *)(u + 0x92)`, verificado con harness propio).
2. **El render leia las unidades del grid de ocupantes** en vez de las listas
   del pool (arquitectura infiel): los triggers legitimos del motor
   (`eventGateCheck` sub==2 escribe 0x7f en las celdas del trigger;
   `eventGateCheck` sub==0 escribe 200 en la copia capa3) borraban al NPC del
   render al acercarse. FIX: el render de unidades de `rayapp.c` ahora itera
   el pool activo (byte 0xd8) fila por fila con z-order por Y, igual que
   `drawUnit @0x31991` via unit_index/unit_counts; el grid queda SOLO para
   colision/intercambio (unitWarMove). Verificado: las 16 unidades activas
   (3 heroes, 10 NPC, 3 enemigos) se dibujan cuando su fila entra en el
   viewport (copia instrumentada, trace DRAW).

### 2. Enemigos

Los 3 sinteticos (charIdx 1/2/3, tiles (14,9)/(16,10)/(18,11), d9=1) ya
spawneaban pero el render-from-grid los ocultaba; con el FIX 2 se dibujan
con su paperdoll real (sin fallos de carga en el smoke).

### 3. Cadena de seguidores (mejora pedida, desviacion consciente)

El original solo soporta 1 seguidor (`updateOurUnit @0x6bacc` sigue SIEMPRE
al lider de la entrada [0]) y con 2 el de atras se trababa contra el de
adelante. `follow_leader` ahora recibe el pool idx del objetivo: f1 sigue al
lider, f2 sigue a f1. La mecanica (radio^2 2916, copia u[0x83], slide por
ejes, rotacion contra pared) es la del original. Smoke: tras caminar, f2
queda a 47px de f1 sin bloquearse.

### 4. HUD: drawHPMPGage @0x37de2 (Ghidra 0x47de2) PORTADO

- `port/src/hud.{h,c}`: fill = `value*width/max` (idiv) con width 0x43 (HP)
  / 0x4a (MP); slices de 2x6 px desde el tile `(0x15, 0xb|5)` de
  `gamePlayingImg[0xfc]` = **playing_63.png** (indice 0xfc/4 = 63;
  `loadPlayingImgs @0x603d6` carga `playing_%d.png` por indice, array de 74
  punteros); slice impar de 1px + cap final de 2px desde `(0x17, srcy)`.
  Quirk del asm preservado: fill 1..2 pinta SOLO el cap en x+2.
- Marco del gauge: el asm del caller esta corrompido en el pdc
  (fcn.000568f8, XREFS(32) sin cuerpo); marco vectorial al estilo del motor
  (drawGage @0x39d64 usa GRP_FillBorderBox/GL_FillRect). Deuda: localizar el
  sprite del marco real.
- Integrado en rayapp: gauges HP/MP del lider (stats reales u+0x1c/0x20 y
  u+0x24/0x28, nivel u+0x70) + texto Lv/HP/MP en la capa ventana (misma
  tecnica que los dialogos).
- CLI `gage <value> <max> <type>` + `tests/hud_test.py` (10 casos, la
  geometria recomputada en Python independiente): **10/10**.

### Verificacion

- `make -C port` limpio (sin warnings).
- Suite completa: **20/20** tests Python en verde.
- Smoke headless (stub raylib): caminata RIGHT+DOWN 240 ticks; cadena
  f1->f2 sin trabas; NPC 0 (15,17) y enemigos visibles en viewport.

---
## Sesion 10: DEMO INTERACTIVA ARREGLADA (tick 20Hz real del motor, camara al lider, anim fiel)

### Diagnostico con evidencia (pdc + asm capstone + classes.dex con androguard)
Tres causas de raiz, todas en `rayapp.c` (el nucleo move/combat/camera era fiel al asm):

1. **Ritmo de ticks: el original corre a 20Hz, no 30 ni 60.** El `onDrawFrame`
   del GLSurfaceView (classes.dex, clase ofuscada `w`; decompilado con
   androguard) mide el dt de `ndkOpenGLDraw` y hace `Thread.sleep(50 - dt)`:
   frame minimo 50ms -> 20 ticks/s (GLSurfaceView sin `setRenderMode`:
   CONTINUOUSLY, pero el sleep del GL thread manda). `updateGame` ->
   `updateGamePlaying` -> `updateOurLeader` (asm 0x55b6e) corre 1 vez por
   frame, sin divisor: `unitWarMove` mueve 8px por tick -> 160 px/s reales.
   FIX: `SetTargetFPS(20)` (antes 30 -> todo 1.5x rapido).
2. **Camara siguiendo al NPC equivocado.** `camera_set(&cam, 2, g_upx[0], 0, ...)`
   sigue la unidad pool idx 0, pero los NPCs de capa3 spawnean ANTES que los
   heroes (loadMap capa3) -> idx 0 = NPC y la camara quedaba clavada en el
   (el lider se salia de pantalla = "controles invertidos" percibidos).
   Evidencia: `runCutScene` case 1 sub-caso 1 -> `setCamera(board, 2, -1,
   unit_idx_lider)`; `updateCamera` @0x34098 corre cada tick en juego
   (asm 0x55b9c, justo tras updateOurLeader). FIX: seguir `g_hero[0].pool_idx`.
3. **Frame de animacion inventado (`frame_ac/6`).** El asm real:
   `drawMap` pasa `param_4 = -1` a `drawUnit` -> `getSetNameDefineIdx`
   case -1: bloque por `u[0x96]` (0/1=andar base+dir*... via fallbacks,
   2=ataque, 4=muerte) y **frame = `frame_ac % nf`, +1 por tick**
   (`updateUnitActionCount` @0x68ecc; `setUnitStatus` @0x68df0 solo lo
   resetea si el status CAMBIA — el port ya lo replicaba asi). El `/6`
   hacia el sprite patinar 48px por frame de anim (sensacion de velocidad
   sobrehumana) y estiraba el ataque a 6*nf ticks. FIX: `frame_ac % nf`;
   fin de ataque = bloque completo `frame_ac >= nf` (aproximacion
   documentada hasta M2b/commonAct).

### Extra
- Facing de NPCs: `paperdoll_mini_dir(u[0x96])` (status) -> `u[0x97]` (dir;
  `setUnitDirection` @0x58de8).
- Verificacion: suite 19/19 verde; move CLI 8px/tick (dir 6 = +x) sin
  ASan findings; `make` sin warnings; syntax check rayapp ok.

---
## Sesion 9: COMBATE NUCLEO MELEE PORTADO (normalHitUnit @0x61634 end-to-end, M2a)

### combat.c: orbita completa de normalHitUnit
- `port/src/combat.{h,c}` (M2a): elementDamage @0x575e0 (divisor -300,
  clamp x & ~(x>>31)), withinRange, closeUnitBetweenPoint (replica literal
  del truco de signo), closeUnitBetween, setHitNewPos @0x673e8 (dirs 2/6
  intercambian w/h), getTargetDirectionU @0x70d3c, isBoss/canBossDamage,
  checkActivatedSkillBuff + getUnitUse/AffectedBuffIndex (tablas NULL ->
  neutro), decideRunByRandomRate @0x7bb80 (consume rand_less(10000)
  SIEMPRE), searchCloseTargetInsideRange @0x5bbe8, setUnitAttackDirection
  @0x5bd34 (gate 0x89354 = 0 en fichero -> no-op fiel), searchSwordUnitAttack
  @0x5bef0, hitSwordAttack @0x63f04, normalHitUnit @0x61634 completo
  (gates, esquiva, punteria con level-diff del heroe, stats/defensa/
  critico/elementos, prints de dano, proteccion kind-10, muerte con
  put_event(2,0xb,7,charIdx) + set_status(4), flinch u16@0xb8/0xbe),
  ACTION_ATTACK_commonAct @0x64070, addHit @0x6afa4 y addKill @0x6af28
  (combo/kill_streak init 1).
- Bloque terminal del pdc resuelto: leader_count > 0 -> print(7) + RETURN
  (asm 0x516d2 -> 0x524de -> epilogo; Ghidra perdia el retorno).
- Retorno divergente documentado: salidas tempranas devuelven 0 (el
  original 1 por epilogo compartido; los llamadores ignoran el valor).
- Cableado: rayapp (g_cenv + hooks cenv_*, on_attack_action/on_sword_attack
  en g_moveenv, kill_streak = 1 init) y move.c (hooks on_attack_action /
  on_sword_attack llamados desde unitWarMove case 2 / attack_pending).
- Rama lider de commonAct y addHit cableado: deuda M2b (sin arma
  weapon-s16 0x899a8 < 0 el original no hace nada; rayapp init -1).

### Fix de layout REAL: UnitStat tenia offsets desplazados
- `UnitStat` (unitstat.h) declaraba campos contiguos pero los offsets del
  record de 0x1e0 son dispersos (flag_12 @0x12, field_14 @0x14, status_96
  @0x96, s16_a6 @0xa6, frame_ac @0xac, timer_ae @0xae, timer_b8 @0xb8,
  mode_c9 @0xc9, tint_cc @0xcc...): todo cast `(UnitStat *)record`
  escribia status @+0x08 (slot body del paperdoll) y frame_ac @+0x0c.
  Detectado con el golden de combate (el enemigo moria cada tick sin
  quedar muerto: status 4 se escribia en el byte equivocado). Ahora
  padding explicito + asserts de compilacion en unitstat.c (offsetof ==
  offsets ELF, sizeof == 0xd4). Corrige unitpool (dropUnit/status 10),
  rayapp (sync de muerte/anim por status_96 y frame_ac) y todos los hooks.

### CLI melee + test golden
- CLI `melee <mapId> [att=X:Y] [tgt=X:Y] [mid=N] [n=TICKS] [hp=N] [seed=S]
  [set=IDX:OFF:VAL[:2],...] [find=0|1] [direct=ATT:TGT[:N]] [hit=N]
  [kill=N]` (renombrado de `attack`: colisionaba con el modo paperdoll
  del golden_test). Hooks de salida: DMG/STATUS/DEAD/EVENT + FOUND/DIR +
  HIT + HP/COMBO/KILLSTREAK final.
- `tests/attack_test.py`: modelo Python independiente (setMyStat desde
  CHAR_DATA/MAP_DATA del ELF + normalHitUnit/orbita replicada) contra el
  binario, 9 escenarios: A dano-muerte (48 lineas), B esquiva (dodge
  200), C gate status 4, D gate NPC, E heroe con critico 50% + mult 150 +
  level-diff, F elementos (232 + 232*100/-300 = 155 -> muerte de un
  golpe), G counters (COMBO 3 / KILLSTREAK 3), H find caja/radio (DIR 6).
  **9/9 verde**. Suite completa: **19/19 suites** (incluido golden_test
  del paperdoll, que obligo a renombrar el CLI).
- ASan/UBSan limpio en melee/npc/move/unitstat.
- Contrato: `docs/contract_combat.md` (globals GOT 0x89eb4, campos del
  record, orden de prints, deuda M2b/M2c/M2d/skills).

---
## Sesion 8: NPCs PORTADOS (spawn de capa3, setNpcUnitType, hoja de ruta M0-M9)

### Tabla de triples de spawn RESUELTA (contrato contract_map §6 cerrado)
- La tabla vive en **.data @ELF 0xc2f5c (Ghidra 0xd2f5c)**: 0x101 records de
  3 shorts `[id_capa3, charIdx, type]`; el puntero llega por el slot GOT
  ELF 0x7951c (R_ARM_RELATIVE → la propia .data). El bloqueo anterior venía
  de dos errores de direccionamiento: la base de loadMap es
  `DAT_00035e70 (0x54338) + 0x35b7c = 0x89eb4` (Ghidra) y **los valores de
  los slots ya son vaddrs ELF** (restarles 0x10000 da basura).
- Contenido: 80 ids reales únicos (188-190 enemigos tipo 1; 191-267 NPCs
  tipo 2) + 177 records muertos (id -1). Cobertura verificada con script
  contra los 278 mapData: 60 ids capa3 reales usados, TODOS en tabla (los
  únicos ≥0x91 sin registro son 0xb4/0xb5/0xb6/0xb7 especiales).

### npc.c: loop de capa3 de loadMap @0x35b6c + setAllUnitPosition (parcial)
- `port/src/npc.{h,c}`: `npc_load_layer3` (loop de spawn fiel: ≥0x91 →
  tabla → addNewUnit + setUnitObjPosition + celda→0xFFFF; 0xb7 → spawn
  points cap 20; stride configurable 0x33 board / h denso;
  spawn_units = param_3) y `npc_register_occ` (setAllUnitPosition @0x574a0
  loop de la lista tipo 2: registra los NPCs en el grid de ocupantes con
  force=1, como el original al arrancar el mapa).
- `unitpool.c`: setNpcUnitType @0x69724 y setOurUnitType @0x6975c REALES
  (antes hooks no-op; addNewUnit los llama directo, verificado en asm
  ELF 0x46e38/0x46e4a/0x46e9c). Los NPCs quedan estáticos (u[0x83]=0, sin
  setMyStat) como en el original. setOurUnitType ahora completo (faltaban
  u[0x96]/u[0x97]=0, u[0x90]=1, u[0xc9]/u[0x82]=0).
- rayapp: spawn de capa3 sobre la copia del board (+0x32da) ANTES de
  eventGateCheck (ese escribe 200 en celdas de trigger que la tabla
  podría consumir como id 0xc8); pool wiring + memset de unidades
  adelantados (orden fiel: loadMap spawnea NPCs → luego héroes).
- **Fix de overflow real** (ASan): `unit_counts[2]`/`unit_index[0x140]` del
  rayapp y del CLI eran demasiado pequeños con el tipo 2 (NPC) → ahora
  `[4]`/`[0x1e0]` (3 tipos × 0x28 slots).
- CLI `npc <mapId>` (SPAWNP/SP/NPC con pool_idx, tipo a6, charIdx, kind,
  px/py) + `tests/npc_test.py` (referencia Python independiente que parsea
  mapData + tabla del ELF): **28/28 verde** (mapas 0/1/5/19/227, cobertura
  de 278 mapas, posiciones centro de tile, kinds de CHAR_DATA). Suite
  completa 18/18 suites en verde.
- Mapa 0 (pueblo) real: 10 NPCs (charIdx 30/31/32/33/35/42/43/73/74/258,
  todos tipo 2, kind 255 = trunc de CHAR_DATA kind 0xffff) + 2 spawn
  points (15,28) y (41,10).

### Visual de NPCs CERRADO: setUnitImageNumber @0x69290 (Sesion 8b)
- `paperdoll_set_unit_image_number(u)` (paperdoll.c): port completo sobre
  el unit struct. u[4..5] = arch (charImageDefine[charIdx].u16[0]);
  u[6..0x10] = traje por slot: orig = setPartyDefine[arch].u16[slot],
  variante = charImageDefine[charIdx].u16[1+slot], busqueda en pairs[slot]
  (counts 0x28/0x37/0xac u16/0x3d/0x2f/0x53/0x3f/0x30/0x2e/0x2c, verificados
  contra tables.h); sin match -> orig. Se llama desde addNewUnit via los
  tres set*UnitType (hook `set_unit_image_number` eliminado de UnitPoolEnv).
- Rama monstruo: checkMonsterCostumeStatus @0x68d1c -> `paperdoll_monster_
  costume()`; kind = u16 @CHAR_DATA[charIdx*0x1a], 1 iff kind <= 10 y
  `(1 << kind) & 0x7bf` (literal @ELF 0x58d44; kind 2 exento; 0xffff -> 0).
  Activa: head/sword/shield = byte bajo de CHAR_DATA rec+0x14/0x16/0x18
  DIRECTO (sin pairs); 0xff -> -1 = slot oculto.
- Hallazgo clave (asm loadMyHead @ELF 0x58fc8): el original pasa
  `(signed char)u[7]` a checkAndCreateHead TAMBIEN en la rama monstruo ->
  el valor del unit es siempre un indice de traje; paperdoll_load no
  necesita caso especial para monstruos.
- Render rayapp: el rombo de NPC/enemigo se sustituye por paperdolls reales;
  cache `UnitVis` por slot de pool con snapshot de u[4..0x10] (recarga si
  el pool recicla), arch -1 -> no dibuja (fiel: el original salta
  loadMyAnim), fallo de carga -> rombo. STATE_IDLE + dir u[0x96] via
  paperdoll_mini_dir.
- tests/npc_test.py ampliada: comparacion de arch + 10 slots por unidad
  (mapas 0/1/5/19/227) contra referencia Python que relee charImageDefine
  0x7a00c, setPartyDefine 0x7b8f8, pairs y CHAR_DATA del ELF; rama monstruo
  ejercitada con enemigos reales del mapa 5 (chars 117/118/119, kind 0xa ->
  head/sword/shield 255 -> ocultos). Suite completa 18/18 en verde.

### Hoja de ruta (README_TAREAS)
- Añadida sección "Hoja de ruta — milestones M0-M9" con el modelo de
  proyectos de decompilación serios (Cannonball, DevilutionX, sm64decomp,
  OpenGOAL, EasyRPG): M0 cimientos [x], M1 NPCs [x], M2 combate, M3 UI,
  M4 pantalla principal/flujo, M5 efectos, M6 audio, M7 zonas 278 mapas,
  M8 persistencia, M9 validación Frida. Contrato nuevo:
  docs/contract_npc.md.

---
## Sesion 7: movimiento del líder PORTADO (unitWarMove/moveMap, velocidad real)

### move.c: unitWarMove @0x64808 + moveMap @0x69cc8 (contract_move.md)
- `port/src/move.{h,c}` + modo CLI `move <mapId> <dirstring>` (traza px,py
  por frame con putEvent(2,0)) + `tests/move_test.py` (10 invariantes en
  verde: 8 px/frame recto, diagonal trunc 5, centering vertical 184→186,
  ida/vuelta sin drift, parada en borde sin EV).
- **Velocidad real `u[0x83]` px/frame** (el port anterior inventaba
  `HERO_BASE_SPEED 9`, literal de newGameUnit @0x68c80 que no aplica a
  héroes): setMyStat @0x5fda8 rama héroe → 8; rama enemigo →
  CHAR_DATA[charIdx*0x1a+6] (héroes 0/6/12 → 8; 120 records con 1, 82 con
  4, 36 con 3, 23 con 2...). El módulo lee u[0x83]; nunca la inventa.
- unitWarMove completo: switch por u[0x96], input con byte bufferizado de
  respaldo (se consume y resetea a 8), rama directa con intercambio de
  unidades nuestras (dropUnit detrás, dir+4), STOP sin putEvent ante
  enemigo/NPC, rama bloqueada con checkNpcBox + rotación-búsqueda lateral
  (k=1..7, esquinas hacia dir, last_both) + pick del slide (dir±1 si la
  esquina es transitable a strict=0, si no el lateral d±2).
  putEvent(2,0) CADA frame con movimiento real (el port anterior solo lo
  disparaba al cambiar de tile).
- moveMap completo: diagonal speed*7/10 trunc ANTES del probe, gate de
  ocupación (setUnitMapObjPosition falla → no se mueve), centering vertical
  (dir 0/4: x en banda [tile*18+6, tile*18+12]) y tail de micro-nudgeo
  lateral con repos. Hallazgo clave: el avance corre también con
  changed==0 (LAB_00069de6 es el else del `if changed`); el `<<0x18 >>0x17`
  del pdc es el *2 del byte-pair del dirvec (asm 0x5a0c4).
- Fixes colaterales en rayapp.c: `pool_set_my_stat` pasaba el type de
  addNewUnit @0x56df8 INVERTIDO a setMyStat (los enemigos del demo recibían
  rama de héroe y los héroes la de enemigo); board sin pixelW/H
  (resetMapBoard @0x2366c: +0x5158/0x515a = w*18/h*18, los usa la cota de
  la rama bloqueada); borrar step_hero/HERO_BASE_SPEED; guard anti-reapertura
  en eh_on_dialog (putEvent por frame).
- Suite completa: 16/16 tests en verde + move_test.

---
## Sesion 6: sistema de eventos PORTADO (loadEvent/putEvent/runEvent/checkEvent/runResult)

### event.c: disparador de eventos (contract_events.md)
- `port/src/event.{h,c}` + modo CLI `events`/`eventsim` en main.c + golden
  `tests/event_test.py` (referencia Python independiente): **OK getStatusValue
  (0..0x40) + 556/556 volcados identicos** (278 mapas x {dump records,
  eventsim de gate}) a la primera ejecucion; 2374 records / 278 mapas,
  consumo exacto a EOF.
- Portado: loadEvent @0x34584 (parseo, raw 0x100 B/record), putEvent @0x345dc
  (ring 40x6 shorts, wrap 0x27), checkHaveEvent @0x34640, runEvent @0x376e0,
  runEventOneLine @0x375b8, checkEvent @0x34890 (tipos 3/4/6/8/0x11/0x12/
  0x16/0x19/0x1a/0x1b/0x22, ops uniformes de la jumptable @0x34c4a),
  getStatusValue @0x3471c, runResult @0x362ec (jumptable de 31 entradas:
  handlers 0 quest, 1 flag, 3 item, 5 oro, 7 dialogo/UI, 8 grupo,
  11 teleport, 15 var, 19/22/25 alertas; 26/27/30 como log; resto no-op),
  searchDialogCheck @0x34d40 (tal cual: quirk del scan desde ncond*10+15),
  eventGateCheck @0x34658 (warp capa3=200 / celdas gate 0x7f, con guarda
  max_idx que el motor no tiene) y checkNpcBox @0x3447c.
- El estado del juego (oro/flags/items) vive fuera via EventHooks (estilo
  boss.h); sin hook = binario con globals a cero.
- Wiring en rayapp.c: capa3 del board (+0x32DA) + gate check al cargar el
  mapa; paso a tile nuevo -> putEvent(2,0)+runEvent; E -> checkAndDo
  @0x5ea18 (NPC status==2 -> putEvent(2,1); capa3 != 0xFFFF ->
  putEvent(2,2)+runEvent); fin de dialogo -> dialogKeyPressed @0x5abac
  (putEvent(2,6,9,escena)+runEvent); handlers de accion via hooks
  (dialogo ES por SDIADATA, teleport con occupy+cOtP, alerts a g_item_msg).

---
## 2026-11-29 — Sesion 5e-3 (noche): setMyStat + resetMyStat fase A PORTADOS

### MYSTAT: setMyStat @0x5fda8 (commit 0fc0e7a, hallazgos §20.11)
- `port/src/mystat.{h,c}` + CLI `mystat` + golden `tests/mystat_test.py`:
  **120 checks, 0 fallas** (kinds 0-11 x param2 {0,1} + 16 casos dirigidos;
  compara buffer completo 0x1e0 + 10 party globals + contador del hook).
- **Bug critico de lectura**: `.got`/`.data`/`.bss` tienen
  `file_off = vaddr - 0x1000` (sh_addr 0x791ec vs sh_offset 0x781ec).
  Leer la vaddr como file offset da 0xffffffff; con el mapeo correcto
  todos los slots resolvieron.
- Slots resueltos: CHAR_DATA @0x10049c (stride 0x1a), MAP_DATA @0xbe2d6
  (278 x 0x24: +0 maptype, +8 nivel, +0x16/+0x18 elemento), hardcoreMode
  @0x1164fc, currentFieldMap @0x110efe, nextFieldMap @0x110efc,
  tmpElement @0x10fdcd, 10 globals u16 de party exp @0x11c570..
  MAP_DATA/WEAPON_DETAIL_ABILITY/ITEM_EQUIP_DETAIL añadidas al dumper
  (**58 tablas**, golden gamedata 58/0).
- exp con rama cubica para nivel >= 30 (setMyStat SI la tiene:
  t=lvl^2*(lvl+1)/3, den=lvl*5-0x3a, constantes 4000, x4/x10).

### RESETSTAT: resetMyStat @0x5d174 fase A (commit d8e2049, hallazgos §20.11)
- `port/src/resetstat.{h,c}` + CLI `resetstat` + golden
  `tests/resetstat_test.py`: **82 checks, 0 fallas**. Portado 0x5d174-
  0x5d91c; tail (equipo/inventario) y FUN_0006d95e como hooks.
- Jumptable UHI nuevo decodificado (`__gnu_thumb1_case_uhi @0x6e9a4`):
  tabla de clases @0x5d424 = halfwords {36,94,149,196,291,392,466,291,
  36,36,582} -> cases 0/8/9, 1, 2, 3, 4/7, 5, 6, 10; tabla de elemento
  @0x5d368 = bytes {2,0x12,0x24,0x36}; tabla de exp @0x5d32c.
- **Hallazgo**: el switch de maptype usa el mapa SIGUIENTE; el nivel base
  y el check maptype==6 usan el mapa ACTUAL. Cap 199 solo en la rama
  comun (maptype 1/2/5) y maptype 4; maptype 0/3/6 sin cap. La exp usa
  (s16) leido de memoria; las formulas de clase y el elemento usan el
  registro r4 (version u16 sin sign-extend).
- Formulas de clase 0-10 completas (hp/def/mp/atk por clase con div(...,
  10), constantes 1500 y 7500, cuarteto de elementos /100).
- CLASS_BASE_STAT_DATA @0x100460: consumidor localizado en el TAIL de
  resetMyStat (literal 0xfffffbe8 @0x5dbdc -> slot 0x79a9c).
- Regresion: **14/14 goldens verdes** (boss 217352, bossanim 25640,
  camera 7/7, dialog 1256/1257, frame 5, gamedata 58, golden, item 8680,
  mystat 120, objdraw 5808, resetstat 82, scaled 9, unitpool 1729,
  unitstat 8642).

---
## 2026-11-29 — Sesion 5e-2 (noche): gamedata (55 tablas) + item + unitpool PORTADOS

### GAMEDATA: 55 tablas exportadas (hallazgos §20.9)
- `tools/dump_gamedata.py` extrae los simbolos `*_DATA`/`*_NAME` a
  `port/src/gamedata.h`. **Bug corregido**: el parser leia `sh_addr` como
  offset (tupla cruda ELF: `sh_offset=s[4]`, `sh_size=s[5]`, strtab via
  `sh_link=s[6]`, entsize `s[9]`). Golden `tests/gamedata_test.py`
  (re-parseo ELF independiente): **55/0**.
- Tablas clave volcadas: ITEM_DATA @0xEEAF0 (868 x 9 B), ITEM_PRICE_DATA
  @0xED414 (868 x u32), CHAR_DATA @0x10049C (290 x 0x1A), CHAR_NAME
  @0x102210, CLASS_BASE_STAT_DATA, CLASS_LEVEL_UP_STAT_DATA,
  ACTIVE_SKILL_DETAIL_DATA @0xDD19E (882 B), COMBO_ATTACK/MOVE_DATA
  (1320 B c/u), KAPRA_SERVICE_DATA @0xC3562 (27 B), BOSS_PATTERN_*,
  EQUIP_ITEM_DROPRATE_FOR_*. `COMBO_EFFECT_DATA` no existe como simbolo.
- Capstone instalado (5.0.7). Los simbolos ELF llevan **bit Thumb**
  (direccion impar); entrada real = `sym & ~1`.

### ITEM: checkEquipItem @0x63b3c + getItemSellPrice @0x63b4c
- `port/src/item.{h,c}` + CLI `item <count> <plus>` + golden
  `tests/item_test.py`: **8680 checks, 0 fallas** (10 combinaciones x
  868 ids contra referencia Python que re-parsea el ELF).
- checkEquipItem: `(u8)type <= 0x10` (trick `lsls/lsrs/cmp/adcs`).
- getItemSellPrice: stride ITEM_DATA = 9, offset 0 = byte de tipo; equip
  `plus>4 -> 0`, jumptable @0x6e990 (plus 0->10, 1->20, 2..4->50) x
  count; no-equip `*(u32*)&ITEM_PRICE_DATA[id*4] / 10` (uidiv @0x6e9b8).
  Slots GOT: 0x792E0 (ITEM_DATA), 0x79640 (ITEM_PRICE_DATA).

### UNITPOOL: spawnMonster + addNewUnit + dropUnit + checkPositionMoveO + pool
- `port/src/unitpool.{h,c}` + CLI `unitpool <W> <H> <seed> <evX> <evY>
  <monsterId> <count> <maxEnemySpawn> <nPre>` + golden
  `tests/unitpool_test.py`: **1729 checks, 0 fallas** (12 casos).
- Funciones: cPtO @0x60d10, cOtP @0x60d04, getUnitFromPool @0x46dc0
  (pool 0x28 x stride 0x1E0, byte 0xD8 = used), addNewUnit @0x46df8,
  setEnemyUnitType @0x596f4 (CHAR_DATA stride 0x1A), getEnemyType
  @0x5b44c (tabla @0x778E7 = {0,0,0,1,1,1,2,4,0,3,3}),
  checkPositionMoveO @0x23728, setUnitObjPosition @0x58d94,
  setUnitMapObjPosition @0x235d0, dropUnit @0x238cc (espiral de 4 bordes,
  radios 1..4), spawnMonster @0x4926c (cap contra conteo INICIAL, asm
  0x492c4).
- Bugs corregidos con ASan: punteros de 8 bytes en slots de 4 (el port
  guarda indices de unidad u32), condicion bit7 invertida (asm
  0x23770 `mvns/lsls/bpl`), harness con flags/ocupantes mal
  inicializados. ABIERTO: writer de ocupantes solidos `idx|0x80`.
- Hooks aun no-op (historico Sesion 5e-2; desde Sesion 8/8b solo queda
  el de setMyStat): setMyStat @0x5fda8, setUnitImageNumber @0x59290,
  setNpcUnitType @0x59724, setOurUnitType @0x5975c (contrato en
  `docs/contract_unit.md` §9; evidencia en hallazgos §20.10).


## 2026-11-29 — Sesion 5e (noche): subsistema BOSS completo (datos + AI) y drawMapObject (casos especiales)

- **CONVENCION DE DIRECCIONES descubierta (critica)**: las cabeceras de
  `extracted/pdc/*.c` (Ghidra) apuntan a **ELF + 0x10000** (image base).
  Todo lo citado en docs es ELF real. Hasta ahora las coincidencias fueron
  casuales (funciones pequeñas); `drawMapObject` pdc `@0x56094` = ELF
  `0x46094` lo confirmo. Regla anotada en hallazgos §20.1.
- **tools/elfread.py**: lectura cruda del ELF sin Ghidra (PT_LOAD
  vaddr->offset; `.word()`, `.sbyte()`, `.cstr()`, volcado de tablas).
  Resolucion estatica de slots GOT via `.rel.dyn` R_ARM_RELATIVE y literal
  pools (los offsets de pool pueden ser **negativos**, unpack s32).
- **tools/bossdump.py -> port/src/bossanim_tables.h**: resuelve desde el
  ELF las tablas de 6 bosses (ids 0x6F-0x74): filas de datos por fase de
  19 B (umbrales 70%/30%), maquina de 2 contadores de patron (movimiento
  @0x11C44C, ataque @0x11C444), tablas de anim skill/ready/motion por boss
  y la tabla de skill-anim del heroe (63x35).
- **port/src/bossanim.{h,c}**: `boss_phase_of`, `boss_data_value`,
  `boss_next_pattern_and_skill` (patrones nuevos + skill + guard 64),
  `skill_desc_duration`. Golden `tests/bossanim_test.py` (referencia Python
  independiente que re-deriva las tablas del ELF): **25640 checks, 0
  fallas**. CLI: `bossanim <bossId>`, `heroskill <skillId> <animId>`.
- **port/src/boss.{h,c}**: maquina de estados `updateBossUnit @0x5cd68`
  portada completa (estados 0,1,3,0xB,0xC,0xD,0xE y muerte=4; hooks
  inyectables para rng/movimiento/skill/eventos porque dependen del resto
  del motor). Correcciones verificadas contra asm durante la sesion:
  - `setBossDifficultiy @0x5c078` escribe timer=5 **incondicional**
    (`str r2,#5 @0x5c0b0`) -> `boss_refresh_phase` sin branch.
  - Case 1 compara frame >= **0x11C470** (timer universal, slot GOT
    0x79CA0, pool word @0x5D068 = -532), NO 0x11C440 como decia el
    contrato. `0x11C440` es el contador de repeticiones (slot 0x79D08,
    pool @0x5D074 = -428), escrito por `setBossNextPattern` con
    data[idx2]. Contrato corregido (docs/contract_boss.md §2/§4/§7).
  - Teleport del caso 0xB con skill 0x23: solo actua en frames pares
    (`frame & 1` @0x5CE42); impares caen al camino de persecucion.
  - `decideRunByRandomRate @0x6bb80` (caso 0xE, rate 0x32): si 100%n==0 ->
    `getRandom(0x2710) % (100/n) == 0`; si no -> `getRandom(0x2710) % 100 < n`.
  - `getRandom @0x6baf4` es **NO determinista** (lagged xorshift de 16
    palabras + `srand48(time(NULL)+resultado)` cuando n>0). El port
    mantiene el RNG inyectable; los goldens usan un LCG identico en C y
    en Python (seed*1103515245+12345 mod 2^32, resultado=(state>>16)%n).
    Port exacto del RNG quedo como item abierto (no afecta parity
    estructural).
- Golden `tests/boss_test.py`: **217352 checks, 0 fallas** (81 casos: 6
  bosses x 4 niveles de HP (100%, 50%, 10%, 0) x 3 seeds x 3000 ticks +
  muerte y guard_off para 0x6F/0x72/0x74). CLI `bossai <bossId> <hp>
  <hpMax> <nTicks> [seed] [estadoInicial] [guardOff]` con traza completa
  por tick.
- **port/src/objdraw.{h,c}**: `drawMapObject @ELF 0x46094` (casos
  especiales del render de mapa): condicion de sombra (exclusiones
  0x15/0x2E-0x30, byte shadow_type @0x106730 < 2), pulso de fuego 0x2E
  (`v=(ca+cb)%24/3`, alpha=255-v*26), 0x2F/0x30 (gate @0x106980 id 0x30),
  variante 0x84/0x85 (tab85={0,1,2,1,0,-1} @0x7d900, alpha=200-v*5, SCALE(-3),
  overlay a18 x+9,y+14), 0x18 (mod-4 firmado via mask 0x80000003, 3->1,
  alpha 255-v*50, overlay dc x+6,y+13), 0x19/0x15, overlays por defecto
  para ids 5/10/0x35/0x4E/0x4F (alpha_pulse_12), 0x58 (doble draw de e0
  con alpha antes de cada uno), humo (0x5A x+86; 0x61-0x62 x+38; signed
  div-4; 5 fases; SUBIMGEX 62x52), id 99 (ca%42>5 -> return sin tick; 6
  fases de sub-imagen). Contadores globales: `counter_a`=0x1EA100,
  `counter_b`=0x10FDB0 (+1 al final de CADA drawMapObject completado;
  los early-return no incrementan), par aux 0x1EA100/0x10FDB0 para
  animacion/humo. El port emite **ops de render como traza**
  (SHADOWIMG/ALPHA/SCALE/IMG/IMGEX/SUBIMGEX/SUBIMG9) en vez de
  rasterizar, porque los PNG de overlays estan sin identificar (item
  abierto §6.4 de contract_map).
- Golden `tests/objdraw_test.py`: **4856 checks, 0 fallas** (238 casos:
  barrido de 36 ids x 6 pares de contadores x 8 ticks + barridos de humo
  + shadow_type 0/2 + gate 0/1). CLI `objanim <id> <n_ticks> [ca] [cb]
  [auxA] [auxB] [shadowType] [gate] [imgw] [imgh]`.
- **contract_map.md**: §6.3 nuevo (despacho por id, tabla de globals,
  auxiliares, humo), §6.4 items abiertos (identificacion de PNGs de
  overlays, incrementadores de contadores, semantica de flags GRP),
  loadEvent renombrado a §6.5.
- Regresion completa verde: golden (pixel), camera 7/7, dialog 1256/1257,
  frame 5/5 maxdiff=0, scaled, bossanim 25640, boss 217352, objdraw 4856.

---

## 2026-11-29 — Sesion 5d (noche): cadena de creacion de imagen por slot (hallazgos §19) + fix de 33 escudos invisibles

- **Convencion de recursos de los 10 slots resuelta con strings exactas**
  (resueltas por literal-pool + offset, verificadas byte a byte en .rodata;
  el calculo de la sesion previa tenia un error aritmetico 0x863CE ->
  0x869CE): `res/specialSave/<slot>DefineData.dat` +
  `res/<slot>Data/<slot>Data_<id>.dat` + `res/<slot>Image/<slot>Image_<id>.png`.
  Tabla completa de direcciones en §19.1.
- **REGLA DE ALIAS (§19.2)**: tres slots reusan recursos del hermano por
  umbral literal — shield id<33 -> sword (checkAndCreateShield @0x53d94,
  `id < 0x21`), lefthand id<14 -> righthand, etclayer id<14 -> boots.
  Confirmado contra assets (shieldImage solo 33..46, lefthandImage solo
  14..19, etclayerImage solo 14..15).
- **BUG del port corregido**: `image_slot_name()` no tenia el alias de
  shield -> 33 escudos (fileIds 0x00-0x20 de shield_pairs) se buscaban en
  shieldImage (no existen) y quedaban ocultos. Auditoria de las 10 tablas
  de pares: **659/659 pares resuelven a archivos existentes** (antes
  fallaban 61, todos de shield).
- **createChangePaletteImage @0x701d4 semantica completa (§19.3)**:
  swap del chunk PLTE del PNG indexado con la paleta seleccionada del
  `<slot>Data_%d.dat` (tabla de paletas: byte@4 = nº de paletas, entradas
  5 B [id][offset BE32] desde +5; no-match -> paleta 0), PNG_Write_CRC,
  `palette_id < 0` -> **PNG plano sin cambio** (verificado en
  desensamblado ELF 0x601e8: `JNI_CreateImage(r0=png_name)`; Ghidra
  oculta el argumento). El port ya lo implementaba de alto nivel
  (`atlas_load_variant`, noches 1-2) — esta pasada cierra el circuito.
- **createNewUnitImage @0x534e4 confirmado (§19.4)**: el mismo
  `<slot>Data_%d.dat` lleva la seccion de ATLAS en el offset i32 BE de los
  bytes 0..3 (`[count u16][cellW u16][cellH u16] + count x [w u16][h u16]`,
  grid de 5 columnas, `GL_CreateSubTextureByImage(tex+4*i, (i%5)*cellW,
  (i/5)*cellH, w, h)`) — exactamente lo que parsea atlas.c.
- **checkAndCreate* cache por slot (§19.5)**: array de punteros via GOT;
  malloc por slot (Body 0x764, Shield 0x154), contador de nombres en
  offset 0 y strings del registro DefineData copiadas al cache
  (Body: 19 B c/u desde +0x14C; Shield: 3 B desde +0xC4; uso pendiente,
  no afecta al render). El id/variante actuales vienen de charImageDefine
  (stride 4 con i16 para body/head/armor; stride 2 con i8 para el resto).
- Goldens re-verificados en verde tras el fix: golden 21, scaled 9+1,
  dialogos 1256/1257, camera 7/7, frame 5/5.

## 2026-11-29 — Sesion 5c (noche): subsistema de CAMARA cerrado + FRAME end-to-end (hallazgos §18)

- **FRAME end-to-end del juego por primera vez** (mapa + objetos + camara +
  3 heroes en un solo render pixel-exacto):
  - Grid de celdas de unidades decodificado del lado ESCRITOR:
    `setUnitMapObjPosition @0x335d0` (force=1 escribe siempre; force=0 solo
    celda vacia), `removeUnitPosition @0x33598` (0xff si coincide), base
    board+0x4728 con id en +4 (= 0x472c + col*0x33 + row), limites con los
    bytes 0x5155/0x5156, sentinelas 0x7f/0xff; `cPtO @0x70d10` = px/18.
    Protocolo: setAllUnitPosition @0x574a0 registra a todos al cargar;
    movimiento = set+remove; checkPositionMove @0x3369c / checkAndDo
    @0x5ea18 leen colision/eventos.
  - `board_set_unit_cell` / `board_remove_unit_cell` / `board_cpto` y
    `canvas_copy_rect` añadidos al port (raster.c).
  - Modo CLI `frame <mapId> <out.ppm> <camTileX> <camTileY> <units>`:
    replica el bucle REAL de drawMap (ventana de setDrawLimit, fila a fila).
  - Golden `tests/frame_test.py`: **5/5 casos maxdiff=0** (incluye mapa
    menor que viewport con draw negativo = camino de recorte GL).
  - Evidencia: `docs/evidencia/frame_mapa0_centro.png` y
    `frame_mapa0_borde.png`.
- **Camara cerrada** (§18.1-18.8): initScreenSize @0x2b1f4 (aspect 3:2,
  letterbox flag, off = render/2), cOtP @0x70d04 = tile*18+9, setCamera
  @0x33fe4 (modos 0/1/2; runCutScene y createEventBoss), updateCamera
  @0x34098 (18 px/frame, snap <18, clamps, centrado >>1, shake cap 2),
  setDrawLimit @0x33e78 (márgenes 5/1/+18). Port `port/src/camera.{h,c}`
  + modo CLI `camera` + `tests/camera_test.py` 7/7. Evidencia:
  `docs/evidencia/camera_trace_paneo.png`.
- drawMap @0x33b3c: el suelo es UNA imagen precompuesta bliteada con un
  solo GL_DrawSubImage con recorte manual (globals ELF 0x1dc1b8/0x1dc1b4
  publican la camara al resto del motor). Pendiente: origen de esa textura
  en runtime y drawMapObject con casos especiales.
- Goldens re-verificados en verde: frame 5/5, camera 7/7, paperdoll 21/21,
  scaled 9+1, dialogos 1256/1257.

- **Contrato completo verificado por relocations R_ARM_RELATIVE** (dos pasadas
  independientes sobre el ELF):
  - `initScreenSize @0x2b1f4` (JNI nativeStart, w/h de surface): corrige el
    render al aspect 3:2 (480×h·480/w o w·320/h×320), flag letterbox
    @ELF 0x1dc180, y screen_offX/offY @0x1dc188/0x1dc184 = **render/2**
    (camara centrada, no barras).
  - `cOtP @0x70d04` = tile*18+9 (el *0x10000>>0x10 es identidad).
  - `setCamera @0x33fe4` modos 0 (snap cOtP), 1 (paneo de cutscene;
    runCutScene caso 1), 2 (foco a unidad; createEventBoss).
  - `updateCamera @0x34098`: transito 18 px/frame (0x12) con snap <18,
    llegada→mode 0 (coords) o mode 2 (unidad), clamps de bordes,
    centrado `(map-view)>>1` si el mapa es menor, shake con cap 2
    (ELF 0x100a0e/0x100a0f/0x1da100), flag 0x51a6 de borde.
  - `setDrawLimit @0x33e78`: ventanas de tiles col0-5..col1+18 /
    row0-1..row1+18 (márgenes asimétricos literales), offsets px
    `-(cam % 18)`, origen px para drawMapObject en 0x5188/0x518c.
  - `drawMap @0x33b3c`: el suelo es UNA imagen precompuesta bliteada con un
    solo `GL_DrawSubImage` (recorte manual); unidades en
    `unit[0x92]-camX_draw` (fórmula que conecta paperdoll y camara), celdas
    en board+0x472c (stride 0x33 por columna) y objetos en board+0x32da
    (stride 0x66).
- **Port**: `port/src/camera.{h,c}` (camera_ctop, screen_size_init,
  camera_set, camera_update, camera_draw_limits, paperdoll_screen_pos) +
  modo CLI `camera <mapW> <mapH> <frames> <tx> <ty> [shake] [dir]`.
- **Golden**: `tests/camera_test.py` — 7 escenarios × 21 campos/frame,
  C vs referencia Python independiente → **7/7 identicos**. Escenarios:
  paneo largo, snap <18, mapa menor que viewport (centrado), clamps de
  borde, shake ±, target origen.
- **Evidencia**: `docs/evidencia/camera_trace_paneo.png` (recorrido del
  viewport, curvas draw_x/draw_y y ventana de tiles, generado desde el trace
  del binario C).
- Item de flip en README_TAREAS corregido (ya estaba resuelto en §17.5).
- Goldens previos re-verificados en verde: 21/21, 9+1, 1256/1257.

## 2026-11-29 — Sesion 5b (noche): objetos capa3 del mapa RESUELTOS

- **Tabla `tileInfo` RESUELTA**: puntero estático @ELF `0x79510`
  (Ghidra `0x89510`) → tabla @ELF **`0xbaaca`** (Ghidra `0xcaaca`,
  en `.data`), 0x91 entradas × 5 B =
  `[fp i8][b1 i8][xoff i8][yoff i8][solid u8]`. Nunca se reescribe en
  runtime (únicas xrefs = lecturas en loadMap/loadImageGameObject).
  Todos los ids de capa3 presentes en mapData_0/1/3 tienen `fp >= 1`
  → todos crean imagen ✓.
- **`loadImageGameObject` @0x55d4c decodificado**: imagen = PNG COMPLETO
  `res/objImage/objImage_%d.png` (no atlas); offsets px:
  `xoff = (adj>>1)*18 + tileInfo[v*5+2]`,
  `yoff = tileInfo[v*5+3] - imgH + 18`; objlist indexada POR ID
  (`base + v*0x10`), structs `[id][handle][xoff][yoff]`.
- **`drawMap` @0x33b3c decodificado completo** (pool 0x33e0c): suelo con
  cámara (GL_DrawSubImage), luego POR FILAS unidades (grid +0x472C,
  stride 0x33 column-major, unidad = `*(0x89424) + id*0x1E0` = 480 B,
  pixel pos +0x92/0x94) y objetos capa3 (column-major stride 0x66 =
  51 shorts, SOLO id < 0x91 con imagen). Ancla de globals = 0x89EB4.
- **Semántica de capa3 confirmada con bytes reales**: mapData_0 = 141
  objetos (26 ids), mapData_1 = 53 (19 ids), mapData_3 = 6 (5 ids);
  spawns de unidad ≥0x91 y celdas 0xB4/0xB5/0xB7 reseteadas a 0xFFFF.
  `solid=1` en tileInfo = decoración que NO bloquea (copas de árboles).
- **`loadEvent` @0x34584 parser RESUELTO**: `[count u8]` → records de
  0x100 B (`*(ELF 0x89494)`): `+0xC` = nº de condiciones, condiciones
  desde `+0x10` (20 B c/u: type@+0x10, B@+0x12, op@+0x18, A@+0x1e;
  ops 0-5 = `==,!=,<,<=,>,>=`), la entrada count = la ACCIÓN
  (`runResult` @0x362ec: campo B − 3 = id de acción). Verificado con
  mapData_1: 6 eventos, 343 B consumidos exactos, acciones [0,6,6,6,6,6].
- **Evidencia**: `docs/evidencia/map_{0,1,3}_full.png` — map 0 = pueblo
  (casas, pozo, farolas, árboles), map 1 = plaza con fuente/estatuas/
  edificios/cofres, map 3 = INTERIOR (escritorio, estantería, sofá azul).
  Todo anclado sin sprites flotantes (analyzer).
- **Port C**: `map_compose_objects()` en `port/src/map.c` + modo
  `mapfull`; `tileinfo_bytes` añadida a `tables.h`
  (`tools/extract_tables.py` @ELF 0xbaaca).
- **Golden ampliado a 22/22 VERDES** (14 paperdoll + 2 héroes + 3 mapas
  floor + 3 mapas full), maxdiff=0.
- `tools/dump_pdc.py` formalizado (antes /tmp/scripts/dumpall.py).

---

## 2026-11-29 — Sesion 5 (noche): paperdoll generalizado a los 3 heroes

- **`tools/verify_paperdoll.py` acepta charIdx** (argv[5], default 0):
  lee `charImageDefine[charIdx]` (ELF 0x7a00c, entrada 22 B, u16 LE =
  arquetipo) y `setPartyDefine[arquetipo]` (ELF 0x7b8f8, 20 B = 10 u16 LE,
  un ID de imagen por slot), replica `setUnitImageNumber` @0x69290.
- **Héroes 1/2 verificados** (evidencia `docs/evidencia/idle_{simurg,enoshu}_dir0.png/.txt`):
  - Simurg (arquetipo 1): 9 sprites; escudo OCULTO porque
    `setPartyDefine[1]` tiene shield = -1 (sin imagen) — fiel al binario.
  - Enoshu (arquetipo 2): 8 sprites; espada OCULTA porque el frame del
    record (10) >= realCount de su imagen (sword 33, 6 sprites) — la regla
    de visibilidad del motor, y escudo OCULTO (-1).
  - Descripción visual (analyzer): Simurg = guerrero azul/rosa/blanco
    coherente con espada grande; Enoshu = guerrero naranja/marrón con
    yelmo grande, coherente. Sin sprites desconectados.
- **Port C generalizado**: `port/src/main.c` acepta `[charIdx]` (argv[6]):
  arquetipo desde `charImageDefine_bytes` y partes desde
  `setPartyDefine_bytes` (ya en `tables.h`). Compila y renderiza los 3.
- **Golden ampliado a 19/19 VERDES** (14 paperdoll Allen + idle Simurg +
  idle Enoshu + 3 mapas), maxdiff=0.

---

## 2026-11-29 — Sesion 4 (noche): subsistema MAPA resuelto (contrato + render)

Objetivo del plan: contrato y render del mapa (Fase 2->3). Todo verificado
contra `extracted/pdc/*.c` (volcado Ghidra) y los bytes reales de los assets.
Contrato completo: **`docs/contract_map.md`**.

### Como quedo resuelto el mapa

- **Parseo exacto de `mapData_N.dat`** (`loadMap` @0x35b6c, releido linea a
  linea): `[id=4][w][h]` -> `resetMapBoard` -> skip 3 -> `VV` -> capa1
  (w*h bytes) -> skip 3 -> `id2` -> capa2 (w*h) -> limpia flags -> skip 3 ->
  capa3 (w*h SHORTS LE) -> skip 3 -> `loadEvent`. Verificado byte a byte:
  mapData_1 consume 4113 de 4456 B (343 = eventos); igual en mapData_0
  (10017/20230) y mapData_3 (1553/2946).
- **Offsets del struct de mapa** resueltos desde los literal pools
  (0x35e70/0x36158/0x334d8/0x3368c/0x33e0c/0x49bc4): capa1 +0xA36, capa2
  +0x1E88, capa3 +0x32DA, flags +0xD, w/h +0x5155/56, pixelW/H +0x5158/5A,
  camara +0x519E/51A0, grid de unidades +0x472C, lista objetos/portales
  +0x5238/+0x523A (0xB4 y 0xB5 COMPARTEN lista, tipo 1/2).
- **DESCUBIERTO `createFullMap` @0x49aa4** (el eslabon que faltaba): es el
  compositor del suelo. Por cada celda dibuja el tile de capa1 desde
  `resultimage_VV.png` y ENCIMA el de capa2 desde `resultimage_id2.png`
  (tile v -> `(v%10*18, v/10*18)`, atlas de 10 columnas, tiles 18x18,
  buffer 1024x1024). `drawMap` @0x33b3c pinta ese resultado 1:1 con la
  camara y encima unidades/objetos por filas (z-order por Y).
- **REFUTADA la proyeccion isometrica** de `docs/hallazgos.md`
  11.5/11.11: tiles cuadrados 18x18 top-down (`resetMapBoard` @0x3366c:
  `pixelW = w*18`). Documentado como correccion en el propio hallazgos.md.
- **Colision resuelta**: `tileSet_%d.dat` = 2 B `[n][x]`; `loadTile`
  @0x33358 marca flags=1 si `capa1 >= n(VV)` o `capa2 >= n(id2)`, y se
  ejecuta DESPUES de loadMap (orden confirmado en la maquina de carga de
  `updateGamePlaying` @0x65718, casos leidos del desensamblado porque
  Ghidra no recupero la jumptable). `checkPositionMove` @0x3369c devuelve
  1 (paso OK) solo si `flags == 0`; flags=2 = footprint de capa3.
- **Capa3 = capa de logica** (no tejados): 0xFFFF vacio; <0x91 objeto
  (tileInfo 5 B/tile: [+0] footprint, [+4] solido); 0xB4 objeto de lista;
  0xB5 portal; 0xB7 spawn de coordenadas (arrays globales, max 20);
  >=0x91 spawn de unidad via tabla de triples (addNewUnit +
  setUnitObjPosition).

### Anadido al repo

- `docs/contract_map.md` — contrato completo con direcciones.
- `tools/render_map.py` — referencia Python: parseo + compositor de suelo +
  overlay de transitabilidad (uso: `python3 tools/render_map.py <mapId>
  [outdir]`).
- `docs/evidencia/map_{0,1,3}_floor.png`, `map_{0,1,3}_walk.png` y `.txt` —
  evidencia visual + textual. Descripcion para revision humana (sin ver la
  imagen): **map_0** (900x900): aspecto de pueblo/campo — hierba, caminos de
  tierra, flores y muros que delimitan zonas; distribucion coherente, sin
  ruido. **map_1** (576x576): mazmorra con paredes de roca, salas
  rectangulares y corredores. **map_3** (432x288): paso de montana, camino
  en diagonal entre paredes. Transitabilidad: 48% / 13% / 3% de celdas
  libres respectivamente.
- `docs/hallazgos.md`: 11.5, 11.11, 11.12 y 12 corregidos (refutada la
  isometria; capa2 = overlay visual desde resultimage_id2; capa3 = logica).

### Pendiente del subsistema mapa

`loadEvent`, `drawMapObject` @0x56094 + `loadImageGameObject` @0x55d4c,
origen de `tileInfo`, port C del loader/compositor, validacion Frida.
---

## 2026-11-28 — Sesión 3 (noche): Fase 1 completa + port C pixel-perfect

### Fase 1: volcado masivo de pseudocódigo

`extracted/pdc/` — **1492 funciones decompiladas, 0 fallos** (todas las con
nombre de `.dynsym`, incluidas libc/binding GL) + `INDEX.txt`
(`addr nombre líneas`). Generador: `/tmp/scripts/dumpall.py` (portar a
`tools/dump_pdc.py`).

### Port C99 del paperdoll (`port/`) — PIXEL-PERFECT

- Módulos: `datfile.c` (parsers con EOF exacto), `atlas.c`
  (`createNewUnitImage` grid 5 col), `raster.c` (mezcla alpha entera
  **idéntica a PIL**, `SHIFTFORDIV255`), `paperdoll.c` (cadena
  drawUnit → getSetNameDefineIdx → drawNormalSizeUnit), `tables.h`
  (tablas extraídas del ELF por `tools/extract_tables.py`: realCount ×10,
  zorder 24×4, `setPartyDefine` @0x7b8f8, `charImageDefine` @0x7a00c).
- **Golden test `tests/golden_test.py`: 14/14 casos VERDES con maxdiff=0**
  (idle/walk/attack × dirs 0-3 + muerte; C vs referencia Python).
- Corrección importante descubierta por el test: el bloque del estado 4
  (muerte) es **12+dir, no 16+dir** (getSetNameDefineIdx @0x6c258).
- Detalle de la referencia: cada frame se dibuja en su celda 80×80 y un
  sprite que sangra a la celda vecina se recorta (replicado en el C).

### Paperdoll: bugs del usuario resueltos

1. **Pierna y brazo que faltaban**: era el slot **etclayer**.
   `checkAndCreateEtclayer` @0x54874: para id<14 carga **`bootsImage_%d.png`**
   (¡no `etclayerImage`!) — es la **capa trasera de pierna/brazo**. Con el fix
   el personaje tiene 2 brazos y 2 piernas (verificado visualmente).
   Mapa completo de rutas de assets por slot leído de las strings del ELF
   (@0x868e3..0x86cd6).
2. **Muerte**: espada y escudo visibles durante la caída = **dropeo** (el
   juego simula que se le caen al suelo junto al cadáver); confirmado por el
   usuario contra el juego real.

### Walk/attack verificados (evidencia nueva)

- `docs/evidencia/{idle,walk,attack}_allen_dir{0..3}.png/.txt` + muerte dir 0.
- Los records con zconfig=70 (recs 25-27, 44-46, 64-66, "frames invisibles")
  **NO aparecen en el walk/attack de Allen** (walk usa recs 16-18, attack
  otros): siguen como comportamiento raro de otros entries [PEND].
- En walk dirs 1 y 3 el motor oculta etclayer (f=70 = sentinela "sin frame",
  ≥ realCount). En dirs 0/2 sí dibuja la capa trasera.

---

## 2026-11-28 — Sesión 2: causa raíz del paperdoll (desfase de 1 byte) + evidencia corregida

### Causa raíz de TODAS las anomalías anteriores

Los parsers viejos de `setNameDefine` y `animDataDefine` **no consumían el byte
COUNT** que el motor sí salta tras leer la cabecera (`iVar5 = iVar5 + 1` en el
decompilado de la carga). Con el parse corregido, todo cuadra y desaparecen los
artefactos que motivaban desconfianza: `b3 == k` en los records, "records ≥82
sobrescritos", "entry0 tiene 149 records", y tomar el bloque incorrecto de cada
imagen (p. ej. la pechera en idle usaba el sprite 0 cuando es el **sprite 1**).

### Formatos reales (EOF exacto verificado)

- `setNameDefine.dat`: `[flag=1][mult=11:u16 LE][count=149:u8] + 149 × [n:u8][n × 11 B]`.
  **entry0 (Allen) = 74 records** (74×11+2 = 816 < 0x388: nada sobrescrito).
- `animDataDefine.dat`: `[flag=0][count=149:u8] + 149 × [n:u8][n × [len:u8][len B]]`.
  **entry0 = 20 bloques** (0x388 + 20×0x42 = 0x8a8 ≈ malloc 0x8b0 exacto).
- rec0 de Allen = `[0,0,0,10,0,1,4,1,1,2,16]` → helmet=0 head=0 body=0 sword=10
  shield=0 armor=1 rh=4 lh=1 boots=1 etc=2 zorder=16.
- rec72/73 (muerte) = `[12,12,72|73,0,0,21,50,50,70,70,0]`.

### Bloques de entry0 (Allen) — qué sección de qué PNG se usa en qué estado

| Bloques | Estado | Frames | Contenido |
|---|---|---|---|
| 0-3 | idle dirs 0-3 | 8 | `[0,0,1,1,2,2,3,3]`, `[12..15]`, `[8..11]`, `[4..7]` |
| 4-7 | walk dirs 0-3 | 8 | `[16,16,17,17,18,18,17,17]`… |
| 8-11 | attack dirs 0-3 | 33 | golpe con espada |
| 12 | **muerte** dir 0 | 30 | `72×3, 73×27` |
| 13-15 | muerte dirs 1-3 | 0 | vacíos (solo hay muerte dir 0) |
| 16-19 | estado extra | 12 | sin identificar [PEND] |

### Correcciones al modelo (confirmadas con render)

1. **El par del header del atlas es TAMAÑO (w,h), no ancla.** Contenido anclado
   a la esquina sup-izq de la celda. (Corrige la Sesión 1.)
2. **Pechera idle = sprite 1**, celda (19,0) de `armorImage_13.png` — el
   "segundo bloque" (el desfase hacía tomar el sprite 0).
3. **Espada pegada al cuerpo**: pos = `body_rec[4,5] + sword_rec[0,1]`;
   idle f0 = (−28,−26) con sprite 21×22, solapa la mano derecha (rh 9×14 en
   (−11,−18)). El render viejo la descolgaba por no usar el esqueleto del body.
4. **El body no se ve con el personaje vivo**: se dibuja (piezas 9×11 en
   (−4,−17)) pero la pechera 19×14 en (−8,−17) lo cubre; el 1 px que sobresale
   por arriba lo tapa la cabeza. Explicación exacta del efecto que veía el usuario.
5. **Muerte = estado 4 → bloque 12.** rec72 = cuerpo completo de pie (sprite 7,
   27×32) ×3 frames; rec73 = **cadáver tendido** (sprite 8, 36×22, cabeza a la
   izquierda) ×27 frames. Todo el equipamiento queda OCULTO porque su frame ≥
   realCount (helmet 12≥12, head 12≥12, armor 21≥21, rh/lh 50≥50, boots/etc
   70≥70); solo **sword f0 (<48) y shield f0 (<6)** siguen visibles: es el
   **dropeo** — el juego simula que la espada y el escudo se le caen al suelo
   junto al cadáver (confirmado por el usuario en el juego real).
6. **`bodyImage_0..14` = 3 héroes × 5 variantes** (hipótesis del usuario
   confirmada): realCount de body = `[74,54,46,82,82 | 75,66,46,82,82 |
   58,54,46,82,82]`. Cada sheet incluye las piezas de vida + los sprites de
   muerte (7/8 en body_0). Qué variante (0-4) se usa por paleta/daño: [PEND].
7. **etclayer id < 14 usa `bootsData/bootsImage`** (CORRECCIÓN: antes se
   creía que el slot se omitía porque `etclayerImage_13.png` no existe).
   `checkAndCreateEtclayer` @0x54874: define propio `etclayerDefineData.dat`,
   pero imagen `bootsImage_%d.png` para id<14 y `etclayerImage_%d.png` para
   id≥14. En Allen es la **capa trasera de pierna/brazo** (11×11 en (0,−8) en
   idle): sin ella el personaje pierde una pierna y un brazo — confirmado
   visualmente tras el fix.
   (Mapa completo de rutas de assets por slot: strings @0x868e3..0x86cd6.)
8. `lefthand` con id < 14 usa `righthandData/righthandImage`
   (`loadMyLefthand` @0x691d8); `lefthandImage` empieza en 14.
9. **Zorder: 24 configs × 4 stages** @ELF 0x7cfac (96 B); grupos: stage 0 =
   head+helmet, 1 = body+boots+etclayer+armor, 2 = righthand+sword,
   3 = lefthand+shield. Valor con signo > 3 → el stage no dibuja nada.
   Config 16 (idle Allen) → stages `[2,1,3,0]`. Los records con config 70
   (recs 25-27, 44-46, 64-66) leen fuera de la tabla → 4 stages vacíos →
   **frames invisibles reales** del binario [PEND: confirmar que walk no parpadea].

### realCount (visibilidad) — tablas leídas del ELF

| Slot | Tabla @ELF | Allen (id) | realCount |
|---|---|---|---|
| helmet | 0x7cc67 | 2 | 12 |
| head | 0x7cbc2 | 0 | 12 |
| body | 0x7c89e | 0 | 74 |
| sword | 0x7c7e7 | 0 | 48 |
| shield | 0x7c75a | 34 | 6 |
| armor | 0x7c67d | 13 | 21 |
| righthand/lefthand | 0x7c5e6 / 0x7c572 | 13 | 50 |
| boots | 0x7c504 | 13 | 70 |
| etclayer | 0x7c49c | 13 | (imagen no existe) |

Body especial: si el frame del body ≥ realCount → **unidad entera sin dibujar**
(return temprano, epílogo 0x554ae).

### Evidencia regenerada (la anterior estaba basada en el parse desfasado)

- `docs/evidencia/idle_allen_dir0.png` + `.txt` — 8 frames idle dir 0:
  caballero coherente (casco con cuernos arriba, cabeza, pechera cubriendo el
  torso, espada en la mano derecha pegada al cuerpo, escudo a la izquierda).
  Verificado con análisis de imagen 4x.
- `docs/evidencia/death_allen_dir0.png` + `.txt` — 4 frames de la animación de
  muerte: frames 0-2 cuerpo de pie completo con espada y escudo (pose de
  impacto), frame 3 **cadáver tendido horizontal** (cabeza azul a la izquierda)
  con espada caída a su izquierda y escudo en el suelo. Verificado con
  análisis de imagen 4x/6x.
- Eliminada `docs/evidencia/allen_idle_dir0_f0-7.png` (incorrecta).
- `tools/verify_paperdoll.py` reescrito: parsers corregidos, esqueleto de 19 B,
  realCount desde el ELF, zorder por configs, render idle/muerte y salida
  textual por frame (`idle`/`death`). Uso: `python3 tools/verify_paperdoll.py idle [outdir] [n]`.

### Estado honesto del modelo paperdoll (tras Sesión 2)

| Elemento | Estado |
|---|---|
| Atlas: grid 5 col; par = tamaño (w,h) | CONFIRMADO (binario + 8/8 atlas + render) |
| DefineData: formato, offsets i8, sprite_src | CONFIRMADO (binario + EOF 10/10) |
| SetName 11 B: qué PNG es qué y qué frame usa cada slot | CONFIRMADO (binario + render idle/muerte) |
| Esqueleto body 19 B (anclas por slot) | CONFIRMADO (espada pegada, head/helmet cuadrados) |
| Zorder 24 configs × 4 stages | CONFIRMADO (@0x7cfac + render) |
| Visibilidad por realCount (incl. ocultado en muerte) | CONFIRMADO (bloque 12: solo sword+shield) |
| Cadena animDataDefine → record → poses | CONFIRMADO (idle + muerte dir 0; walk/attack render [PEND]) |
| Variantes 0-4 de cada héroe (paleta/daño) | [PEND] |
| Bloques 16-19 y states truncados de getSetNameDefineIdx | [PEND] |
| Flip de lefthand | [PEND] |
| `drawScalingUnit` y modos `unit[0xc9]` 0-10 | [PEND] |
| Corregir `docs/Aurum.md` §3.1 y §6 | [PEND] |

---

## 2026-11-28 — Sesión 1: toolchain + verificación del paperdoll

### Toolchain de decompilación instalado y validado

| Herramienta | Ubicación | Notas |
|---|---|---|
| Ghidra 12.2 (headless) | `~/opt/ghidra_12.2_PUBLIC` | Requiere JDK 25 |
| JDK Temurin 25.0.5 | `~/opt/jdk-25.0.5+8` | jdk4py solo trae JRE; se necesitó JDK completo |
| PyGhidra | pip | scripting Python headless |
| capstone 5.0.7, pyelftools, Pillow | pip | desensamblado / ELF / render |

- Proyecto Ghidra persistente: `~/ghidra_proj/AurumProj` con `libGameNDKLIB.so`
  analizado (ARM:LE:32:v8, Thumb). Entorno: `source ~/opt/env.sh`.
- Análisis: **1716 funciones, 1473 con nombre** (la `.dynsym` sobrevivió al strip:
  2505 símbolos dinámicos).
- **Ojo:** Ghidra carga el ELF con base +0x10000 respecto a las direcciones de
  objdump que usa `docs/Aurum.md`. Ej.: `drawNormalSizeUnit` = `0x44fe6` en el doc
  = `0x54d50` en Ghidra.

### Paperdoll: verificado END-TO-END (no ya "sustancial")

Cadena decompilada y contrastada con assets reales:

1. **`createNewUnitImage` @0x534e4 (Ghidra)** —
   **CORRECCIÓN al doc:** el grid del atlas es de **5 columnas** (`i%5`, `i/5`
   en el decompilado), no 7 como decía `Aurum.md` §3.1.
   **CORRECCIÓN 2 (Sesión 2):** el recorte es la subtextura
   `(i%5*fw, i/5*fh, w_i, h_i)`; el par del header es el **tamaño (w,h) del
   sprite**, con el contenido anclado a la esquina sup-izq de la celda
   (`GL_CreateSubTextureByImage(img, dst, i%5*fw, i/5*fh, w, h)`).
   Validado 8/8 atlas: el PNG mide exactamente `5*fw` de ancho (body_0: 180=5×36,
   head_0: 95=5×19, boots_13: 105=5×21, sword_0: 140=5×28…).
2. **`drawUnit` @0x6c83c** — record SetName de 11 bytes; slots en
   `[helmet, head, body, sword, shield, armor, righthand, lefthand, boots,
   etclayer]` y **zorder en el byte 10**. Confirmado por render (ver abajo).
3. **`drawNormalSizeUnit` @0x54d50** —
   - record body de 19 B: offsets literales `+0x14c/+0x14d` (pos body),
     `+0x14e..+0x15d` (8 pares dx/dy: head, sword, shield, armor, righthand,
     lefthand, boots, etclayer), `+0x15e` (sprite_src). Coincide 1:1 con §4.5.
   - posición: `X = x + body_rec[dx] + slot_rec[0]`, `Y = y + body_rec[dy] + slot_rec[1]` (§4.6 ✓).
   - visibilidad: `pose >= defineRealCount[b0]` → **el slot no se dibuja** (no es error) (§4.8 ✓).
   - cases de zorder 0-3 y orden interno idénticos a §4.7.
   - offsets **i8 con signo** (252→-4, 239→-17, 255→-1, 232→-24 = los valores de §4.6 ✓).
4. **`*DefineData.dat`** — formato exacto: `[flag][mult:u16 LE si flag==1][count:u8]`
   y luego `count × ([n_frames:u8] + n_frames × mult)`; `bpf = mult` (19 body,
   5 head, 3 resto). Consumo exacto hasta EOF en **10/10 archivos**.
5. **`getSetNameDefineIdx` @0x6c258** — `animDataDefine[(state,dir)][counter]`
   → índice de record; bloques de 66 B en block+0x388 (idle), +0x490 (walk),
   +0x598 (attack), +0x6a0 (state4).
6. **Block por slot** — `malloc(0x764)` (body): `[0]`=n_frames, `+4`=array de
   texturas (4 B por sprite_src), `+0x14c`=frames.

### Prueba visual

SUPERADA por la Sesión 2 (la evidencia de esta sesión usaba un parse desfasado
en 1 byte; los records `[20, 8, 0, 0, 1, 1, 2, 2]` citados aquí eran un
artefacto). Ver `docs/evidencia/idle_allen_dir0.png` y
death_allen_dir0.png + sus `.txt`.

### PNGs usados por el personaje principal (Allen, charIdx=0)

8 archivos PNG de atlas:

| Slot | PNG | Atlas | Sprites |
|---|---|---|---|
| body | `bodyImage_0.png` | `bodyData_0.dat` | 9 (celda 36×32) |
| head | `headImage_0.png` | `headData_0.dat` | 12 (19×19) |
| helmet | `helmetImage_2.png` | `helmetData_2.dat` | 4 (25×24) |
| armor | `armorImage_13.png` | `armorData_13.dat` | 14 (19×14) |
| boots | `bootsImage_13.png` | `bootsData_13.dat` | 33 (21×14) |
| sword | `swordImage_0.png` | `swordData_0.dat` | 12 (28×26) |
| shield | `shieldImage_34.png` | `shieldData_34.dat` | 6 (21×23) |
| righthand | `righthandImage_13.png` | `righthandData_13.dat` | 34 (16×17) |

`lefthand` **reutiliza el atlas de righthand** cuando id < 14
(`loadMyLefthand` @0x691d8; `lefthandImage` empieza en 14). `etclayer=13` no
tiene PNG en el APK → el motor lo omite.
Los IDs salen de las tablas `charImageDefine`/`setPartyDefine` del binario
indexadas por `charIdx` (unit[2..3]).

### Añadido al repo

- `tools/verify_paperdoll.py` — renderer de prueba del paperdoll (reescrito en
  la Sesión 2; uso: `python3 tools/verify_paperdoll.py idle|death [outdir] [n]`).
- `docs/evidencia/idle_allen_dir0.png` + `.txt`,
  `docs/evidencia/death_allen_dir0.png` + `.txt` — evidencia visual y textual.

### Correcciones pendientes de aplicar a `docs/Aurum.md`

- §3.1: grid 7 → **5 columnas**; aclarar que el recorte es la subtextura
  `(i%5*fw, i/5*fh, w_i, h_i)` y el par es **tamaño (w,h)**.
- §6: block por slot = `malloc(0x764)`; `[0]`=n_frames, `+4`=texturas,
  `+0x14c`=frames (el doc mezclaba esto con el layout del bloque de unidad 0x8b0).

### Estado honesto del modelo paperdoll (según Sesión 1 — SUPERADO por Sesión 2)

| Elemento | Estado |
|---|---|
| Atlas: grid 5 col, celda completa | CONFIRMADO (datos + binario) |
| DefineData: formato, offsets i8, sprite_src | CONFIRMADO (binario + EOF 10/10) |
| Record SetName 11 B + orden de slots | CONFIRMADO (binario + render coherente) |
| body frame = esqueleto de 8 pares dx/dy | CONFIRMADO (binario, offsets literales) |
| Cadena animDataDefine → record → poses | CONFIRMADO (idle dir 0; resto de bloques [PEND]) |
| Uso real del ancla (sx,sy) en el draw | [PEND] |
| `defineRealCount` ≠ n_frames? origen exacto | [PEND] |
| Flip de lefthand (¿global o por slot?) | [PEND] |
| `drawScalingUnit` y modos `unit[0xc9]` 0-10 | mapeados en `drawUnitImg` @0x70730, semántica exacta [PEND] |
